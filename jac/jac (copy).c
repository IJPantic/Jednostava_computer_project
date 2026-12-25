//Jednostava assembly C compiler, version beta, GPL-V3
//Created by Ivan Jonjic (IJPantic on github)

/*
7. November, 2026.
8. November, 2026.
10. November, 2026.
11. November, 2026.
12. November, 2026.
30. November, 2026.
1. December, 2026.
23. December, 2026.
24. December, 2026.
*/

/*
TODO's

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//GLOBAL VARIABLES
char* input_file_path;
char* output_file_path;
char* input_flag;

char* input_text_buffer;
char** token_list;
char*** instruction_list;

//UTILITY FUNCTIONS DECLARATION

//COMPILING FUNCTIONS DECLARATION
void user_input(int argc, char** argv, char** p_input_file_path, char** p_output_file_path, char** p_input_flag);

void input_file_manipulation(char* input_file_path, char** p_input_text_buffer);

void tokenizer(char* input_text_buffer, char*** p_token_list);

void lexer(char*** p_token_list, char**** p_instruction_list);

void parser(char**** p_instruction_list);

void generator(char**** p_instruction_list, char** p_output_text_buffer);

void output_file_manipulation(char* output_file_path, char* input_flag);

//PARSER FUNCTIONS DECLARATION
void comment_parser();

void stack_parser();

void heap_parser();

void include_parser();

void macrodef_parser();

void macro_parser();

void define_parser();

void label_parser();

void variable_parser();

void base_parser();

void operation_parser();

//MAIN
int main(int argc, char** argv)
{
    //USER INPUT
    user_input(argc, argv, &input_file_path, &output_file_path, &input_flag);
    printf("TEST (user_input)\n");
    printf("input_file_path: %s\noutput_file_path: %s\ninput_flag: %s\n", input_file_path, output_file_path, input_flag);
    printf("\n");

    //INPUT FILE MANIPULATION
    input_file_manipulation(input_file_path, &input_text_buffer);
    printf("TEST (input_file_manipulation)\n");
    printf("input_text_buffer:\n%s\n", input_text_buffer);
    printf("\n");

    //TOKENIZER
    tokenizer(input_text_buffer, &token_list);
    printf("TEST (tokenizer)\n");
    int token_i = 0;
    while(token_list[token_i] != NULL)
    {
        printf("%s\n", token_list[token_i]);
        token_i++;
    }
    printf("\n");

    //LEXER
    lexer(&token_list, &instruction_list);
    printf("TEST (lexer)\n");
    int instruction_i = 0;
    int i;
    while(instruction_list[instruction_i] != NULL)
    {
        i = 0;

        while(strcmp(instruction_list[instruction_i][i], "\n\0"))
        {
            printf("\"%s\" ", instruction_list[instruction_i][i]);
            i++;
        }
        printf("\n");

        instruction_i++;
    }
    printf("\n");

    return 0;
}

//COMPILING FUNCTIONS DEFINITIONS
void user_input(int argc, char** argv, char** p_input_file_path, char** p_output_file_path, char** p_input_flag)
{
    int arg_num = --argc; //Number of arguments, -1 because first token is just a command (jacc)

    //Number of args check
    if(arg_num>3) //Too many arguments
    {
        printf("ERROR: There are too many arguments! (%d)\n\n", arg_num);
        exit(1);

    }else if(!arg_num) //No arguments
    {
        printf("ERROR: There are too few arguments! (%d)\n\n", arg_num);
        exit(1);

    }else if(argc==1) //Only one argument
    {
        //Acceptable only if the argument is 'help'
        if(!strcmp(argv[1], "help")) //Prints how to use jacc
        {
            printf("jacc [Assembly_input_filepath] [Output_filepath] [Flag (Optional)]\n\n");
            exit(0);

        }else //Too many arguments
        {
            printf("ERROR: There are too few arguments! (%d)\n\n", arg_num);
            exit(1);
        }
    }

    //Jacc flag check
    if(arg_num==3)
    {
        *p_input_flag = argv[3]; //There is a flag

    }else
    {
        *p_input_flag = NULL; //There isn't a flag
    }

    //Assembly file path check
    char* input_file_path = argv[1];
    int input_file_path_len = strlen(input_file_path);

    if(input_file_path_len<5) //.asm can't even fit in this string then
    {
        printf("ERROR: Assembly input filepath is too short! (%d)\n\n", input_file_path_len);
        exit(1);
    }

    //Checking assembly input file's extension
    char input_file_path_extension[5];
    memcpy(input_file_path_extension, input_file_path + input_file_path_len-4, 5); //Extracting extesnion

    if(strcmp(input_file_path_extension, ".asm")) //Comparing extension
    {
        printf("ERROR: Assembly input file's extesnsion is wrong! (%s)\n\n", input_file_path_extension);
        exit(1);
    }

    *p_input_file_path = input_file_path; //Passing input file path
    *p_output_file_path = argv[2]; //Passing output file path

    return;
}

void input_file_manipulation(char* input_file_path, char** p_input_text_buffer)
{
    //Opening file
    FILE* input_file = fopen(input_file_path, "r");

    //Checking if the file exists
    if(input_file==NULL)
    {
        printf("ERROR: Assembly input file does not exist! (%s)\n\n", input_file_path);
        exit(1);
    }

    //Reading input file
    fseek(input_file, 0, SEEK_END); //Setting file's pointer to the end of a file
    int input_text_len = ftell(input_file); //Extracting file size

    //Checking if the input file is empty
    if(input_text_len==0)
    {
        printf("ERROR: Assembly input file is empty! (%s)\n\n", input_file_path);
        exit(1);
    }

    //Creating assembly file buffer
    *p_input_text_buffer = malloc(input_text_len+1); //+1 for null terminator

    fseek(input_file, 0, SEEK_SET); //Setting file's pointer to the start of a file
    fread(*p_input_text_buffer, 1, input_text_len, input_file); //Writing from a file to the text buffer
    (*p_input_text_buffer)[input_text_len] = '\0'; //Adding null terminator

    fclose(input_file); //Closing file

    return;
}

void tokenizer(char* input_text_buffer, char*** p_token_list)
{
    int token_i = 0;

    int char_i = 0;
    char current_char;

    int string_start_i = 0;
    int string_end_i = 0;
    int string_len = 0;

    char last_delimiter = 'x';
    char current_delimiter;
    char delimiter;

    do
    {
        current_char = input_text_buffer[char_i];
        char_i++;

        switch(current_char)
        {
            case '\n': delimiter = 1; break;
            case '.': delimiter = 1; break;
            case ':': delimiter = 1; break;
            case ',': delimiter = 1; break;
            case ';': delimiter = 1; break;
            case '[': delimiter = 1; break;
            case ']': delimiter = 1; break;
            case '(': delimiter = 1; break;
            case ')': delimiter = 1; break;
            case ' ': delimiter = 1; break;
            case '\t': delimiter = 1; break;
            case '+': delimiter = 1; break;
            case '-': delimiter = 1; break;
            case '*': delimiter = 1; break;
            case '/': delimiter = 1; break;
            case '<': delimiter = 1; break;
            case '>': delimiter = 1; break;
            case '&': delimiter = 1; break;
            case '|': delimiter = 1; break;
            case '^': delimiter = 1; break;
            case '!': delimiter = 1; break;
            case '\'': delimiter = 1; break;
            case '\"': delimiter = 1; break;
            case '$': delimiter = 1; break;
            case '#': delimiter = 1; break;
            case '%': delimiter = 1; break;

            default: delimiter = 0;
        }

        if(delimiter)
        {
            current_delimiter = current_char;

            if(current_delimiter == last_delimiter)
            {
                string_end_i++;
                string_start_i = string_end_i;

            }else
            {
                last_delimiter = current_delimiter;
                string_len = string_end_i - string_start_i;

                if(!string_len)
                {
                    //delimiter
                    token_i++;

                    string_end_i++;
                    string_start_i = string_end_i;

                }else
                {
                    token_i++;

                    string_end_i++;
                    string_start_i = string_end_i;

                    //delimiter
                    token_i++;
                }
            }

        }else
        {
            string_end_i++;
            last_delimiter = 'x';
        }

    }while(current_char != '\0');

    //SECOND PASS
    (*p_token_list) = malloc(sizeof(char*) * (++token_i));

    token_i = 0;
    char_i = 0;

    string_start_i = 0;
    string_end_i = 0;
    string_len = 0;

    last_delimiter = 'x';

    do
    {
        current_char = input_text_buffer[char_i];
        char_i++;

        switch(current_char)
        {
            case '\n': delimiter = 1; break;
            case '.': delimiter = 1; break;
            case ':': delimiter = 1; break;
            case ',': delimiter = 1; break;
            case ';': delimiter = 1; break;
            case '[': delimiter = 1; break;
            case ']': delimiter = 1; break;
            case '(': delimiter = 1; break;
            case ')': delimiter = 1; break;
            case ' ': delimiter = 1; break;
            case '\t': delimiter = 1; break;
            case '+': delimiter = 1; break;
            case '-': delimiter = 1; break;
            case '*': delimiter = 1; break;
            case '/': delimiter = 1; break;
            case '<': delimiter = 1; break;
            case '>': delimiter = 1; break;
            case '&': delimiter = 1; break;
            case '|': delimiter = 1; break;
            case '^': delimiter = 1; break;
            case '!': delimiter = 1; break;
            case '\'': delimiter = 1; break;
            case '\"': delimiter = 1; break;
            case '$': delimiter = 1; break;
            case '#': delimiter = 1; break;
            case '%': delimiter = 1; break;

            default: delimiter = 0;
        }

        if(delimiter)
        {
            current_delimiter = current_char;

            if(current_delimiter == last_delimiter)
            {
                string_end_i++;
                string_start_i = string_end_i;

            }else
            {
                last_delimiter = current_delimiter;
                string_len = string_end_i - string_start_i;

                if(!string_len)
                {
                    //delimiter
                    (*p_token_list)[token_i] = malloc(sizeof(char*) * 2);
                    (*p_token_list)[token_i][0] = current_delimiter;
                    (*p_token_list)[token_i][1] = '\0';

                    token_i++;

                    string_end_i++;
                    string_start_i = string_end_i;

                }else
                {
                    (*p_token_list)[token_i] = malloc(string_len+1);
                    memcpy((*p_token_list)[token_i], input_text_buffer + string_start_i, string_len);
                    (*p_token_list)[token_i][string_len] = '\0';

                    token_i++;

                    string_end_i++;
                    string_start_i = string_end_i;

                    //delimiter
                    (*p_token_list)[token_i] = malloc(2);
                    (*p_token_list)[token_i][0] = current_delimiter;
                    (*p_token_list)[token_i][1] = '\0';

                    token_i++;
                }
            }

        }else
        {
            string_end_i++;
            last_delimiter = 'x';
        }

    }while(current_char != '\0');

    (*p_token_list)[token_i] = NULL;
}

void lexer(char*** p_token_list, char**** p_instruction_list)
{
    char** p_current_token;

    int instruction_i;
    int token_i;

    int instruction_start_i;
    int instruction_end_i;
    int instruction_len;

    for(int pass=0; pass < 3; pass++)
    {
        instruction_i = 0;
        token_i = 0;

        instruction_start_i = 0;
        instruction_end_i = 0;
        instruction_len = 0;

        while(1)
        {
            p_current_token = &(*p_token_list)[token_i];

            if((*p_current_token) == NULL)
            {
                switch(pass)
                {
                    case 0: break;
                    case 1: (*p_instruction_list)[instruction_i] = malloc(sizeof(char**)); break;
                    case 2: (*p_instruction_list)[instruction_i] = NULL; break;
                }

                break;
            }

            if((*p_current_token) == NULL) break;

            if(pass) instruction_len++;
            token_i++;

            if(!strcmp((*p_current_token), "\n\0"))
            {
                switch(pass)
                {
                    case 0:
                        instruction_end_i++;
                        instruction_start_i = instruction_end_i;
                    break;

                    case 1:
                        (*p_instruction_list)[instruction_i] = malloc(sizeof(char**) * instruction_len);
                        instruction_len = 0;
                    break;

                    case 2:
                        for(int i=0; i<instruction_len; i++)
                            (*p_instruction_list)[instruction_i][i] = (*p_token_list)[token_i - instruction_len + i];
                        instruction_len = 0;
                    break;
                }

                instruction_i++;

            }else{if(!pass) instruction_end_i++;}

            if(!pass)
            {
                instruction_i++;
                (*p_instruction_list) = malloc(sizeof(char***) * (++instruction_i));
            }
        }
    }
}

