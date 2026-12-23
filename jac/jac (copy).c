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
*/

/*
TODO's

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//STRUCTURES
typedef struct
{
    char* pointer;
    int size;
} token;

typedef struct
{
    token* pointer;
    int size;
} instruction;

//GLOBAL VARIABLES
char* input_file_path;
char* output_file_path;
char* input_flag;

char* input_text_buffer;

token* token_list;
int token_list_len;

instruction* inst_list;
int inst_list_len;

//UTILITY FUNCTIONS DECLARATION
void insert_token(token** p_inst, int index, token** p_token);
void insert_inst(instruction** p_inst_list, int index, instruction** p_inst);

void delete_token(token** p_inst, int index);
void delete_inst(instruction** p_inst_list, int index);

//COMPILING FUNCTIONS DECLARATION
void user_input(int argc, char** argv, char** p_input_file_path, char** p_output_file_path, char** p_input_flag);

void input_file_manipulation(char* input_file_path, char** p_input_text_buffer);

void tokenizer(char* input_text_buffer, token** p_token_list, int* p_token_list_len);

void lexer(token* token_list, int token_list_len, instruction** p_inst_list, int* p_inst_list_len);

void parser(instruction** p_inst_list, int* p_inst_list_len);

void generator(instruction** p_inst_list, int* p_inst_list_len);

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

    tokenizer(input_text_buffer, &token_list, &token_list_len);

    printf("TEST (tokenizer)\n");
    printf("token_list_len:\n%d\n", token_list_len);
    printf("\n");
    for(int i=0; i<token_list_len; i++)
    {
        for(int j=0; j<token_list[i].size; j++)
            printf("%c", token_list[i].pointer[j]);
        printf("\n");
    }
    printf("\n");

    //lexer(token_list, token_num, &instruction_list, &instruction_len_list, &instruction_num);

    //parser(&instruction_list, &instruction_len_list, &instruction_num);

    //generator(&instruction_list, &instruction_len_list, &instruction_num);

    //output_file_manipulation(output_file_path, input_flag);

    return 0;
}
/*
//UTILITY FUNCTIONS DEFINITIONS
void insert_p_element(int insert_index, char*** p_element_list, int** p_element_len_list, char* element)
{
    //Creating temporay memory block
    char** tmp_element_list = malloc(sizeof(char*) * (+1));
    int* tmp_element_len_list = malloc(sizeof(int) * (+1));

    //Copying from current to temporay
    int element_i = 0;
    int tmp_element_i = 0;
    
    for(element_i; element_i<1; element_i++)
    {
        if(element_i==insert_index) //shift everthing by 1
        {
            tmp_element_list[tmp_element_i] = element;
            tmp_element_len_list[tmp_element_i] = 3;
            tmp_element_i++;
        }

        tmp_element_list[tmp_element_i] = (*p_element_list)[element_i];
        tmp_element_len_list[tmp_element_i] = (*p_element_len_list)[element_i];

        tmp_element_i++;
    }

    //Cleaning up old memory block
    free(*p_element_list);
    free(*p_element_len_list);

    //(*p_element_num)++;

    //Creating new memory block
    (*p_element_list) =  malloc(sizeof(char*) * 1);
    memcpy((*p_element_list), tmp_element_list, sizeof(char*) * 1);

    (*p_element_len_list) = malloc(sizeof(int) * 1);
    memcpy((*p_element_len_list), tmp_element_len_list, sizeof(int) * 1);
}

void insert_p2_element(int insert_index, char**** p_element_list, int** p_element_len_list, int* p_element_num, char** element)
{
    //Creating temporay memory block
    char*** tmp_element_list = malloc(sizeof(char**) * ((*p_element_num)+1));
    int* tmp_element_len_list = malloc(sizeof(int) * ((*p_element_num)+1));

    //Copying from current to temporay
    int element_i = 0;
    int tmp_element_i = 0;
    
    for(element_i; element_i<(*p_element_num); element_i++)
    {
        if(element_i==insert_index) //shift everthing by 1
        {
            tmp_element_list[tmp_element_i] = element;
            tmp_element_len_list[tmp_element_i] = 3;
            tmp_element_i++;
        }

        tmp_element_list[tmp_element_i] = (*p_element_list)[element_i];
        tmp_element_len_list[tmp_element_i] = (*p_element_len_list)[element_i];

        tmp_element_i++;
    }

    //Cleaning up old memory block
    free(*p_element_list);
    free(*p_element_len_list);

    (*p_element_num)++;

    //Creating new memory block
    (*p_element_list) =  malloc(sizeof(char**) * (*p_element_num));
    memcpy((*p_element_list), tmp_element_list, sizeof(char**) * (*p_element_num));

    (*p_element_len_list) = malloc(sizeof(int) * (*p_element_num));
    memcpy((*p_element_len_list), tmp_element_len_list, sizeof(int) * (*p_element_num));
}
*/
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

void tokenizer(char* input_text_buffer, token** p_token_list, int* p_token_list_len)
{
    int text_len = strlen(input_text_buffer);

    int token_start_pnt;
    int token_end_pnt;
    int token_len;

    int token_i;
    *p_token_list_len = 0;

    char current_char;
    int delimiter;
    char last_delimiter = 'x';

    int round = 0;
    for(round; round<2; round++)
    {
        if(round) *p_token_list = malloc(sizeof(token)* (*p_token_list_len));

        //Extracting tokens
        token_i = 0;
        token_start_pnt = 0;
        token_end_pnt = 0;

        for(int char_i=0; char_i<text_len; char_i++)
        {
            current_char = input_text_buffer[char_i];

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

            //Count tokens
            if(delimiter)
            {
                if(current_char==last_delimiter)
                {
                    token_end_pnt++;
                    token_start_pnt = token_end_pnt;
                    continue;
                }
                last_delimiter = current_char;

                //Adding delimter also as a token
                if(!round)
                {
                    (*p_token_list_len)++;

                }else
                {
                    (*p_token_list)[token_i].pointer = malloc(1);
                    memcpy((*p_token_list)[token_i].pointer, input_text_buffer+char_i, 1);
                    (*p_token_list)[token_i].size = 1;
                    token_i++;
                }

                //extract token
                token_len = token_end_pnt-token_start_pnt;
                if(!token_len)
                {
                    token_end_pnt++;
                    token_start_pnt = token_end_pnt;
                    continue;
                }

                if(!round)
                {
                    (*p_token_list_len)++;

                }else
                {
                    (*p_token_list)[token_i].pointer = malloc(token_len);
                    memcpy((*p_token_list)[token_i].pointer, input_text_buffer+token_start_pnt, token_len);
                    (*p_token_list)[token_i].size = token_len;
                    token_i++;
                }

                token_start_pnt = token_end_pnt+1;
                token_end_pnt++;

            }else
            {
                token_end_pnt++;
                last_delimiter = 'x';
            }
        }
    }
}
/*
void lexer(token** p_token_list, int* p_token_list_len, instruction** p_instruction_list, int* p_instruction_list_len)
{
    int token_start_pnt;
    int token_end_pnt;
    int token_len;

    int token_i;
    *p_token_list_len = 0;

    char current_char;
    int delimiter;
    char last_delimiter = 'x';

    int round = 0;
    for(round; round<2; round++)
    {
        if(round) *p_token_list = malloc(sizeof(token) * (*p_token_list_len));

        //Extracting tokens
        token_i = 0;
        token_start_pnt = 0;
        token_end_pnt = 0;

        for(int char_i=0; char_i<text_len; char_i++)
        {
            current_char = input_text_buffer[char_i];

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

            //Count tokens
            if(delimiter)
            {
                
                //printf(" -> usporedba: %c %c\n", current_char, last_delimiter);
                if(current_char==last_delimiter){token_end_pnt++;token_start_pnt = token_end_pnt;continue;}

                //extract token
                token_len = token_end_pnt-token_start_pnt;
                if(!token_len){token_end_pnt++;token_start_pnt = token_end_pnt;continue;}
                memset(tmp_token, 0, 256);
                
                memcpy(tmp_token, input_text_buffer+token_start_pnt, token_len);
                token_start_pnt = token_end_pnt+1;
                printf("%s", tmp_token);
                printf(";len:%d\n", token_len);

                if(!round)
                {
                    (*p_token_list_len)++;

                }else
                {
                    (*p_token_list)[token_i] = (token){tmp_token, 2};
                }

                last_delimiter = current_char;
                token_end_pnt++;

            }else
            {
                token_end_pnt++;
                last_delimiter = 'x';
            }
        }
    }
}
/*
void parser(instruction** p_instruction_list, int* p_instruction_list_len)
{
    comment_parser();

    stack_parser();

    heap_parser();

    include_parser();

    macrodef_parser();

    macro_parser();

    define_parser();

    label_parser();

    variable_parser();

    base_parser();

    operation_parser();

    return;
}

void generator(char**** p_instruction_list, int** p_instruction_len_list, int* p_instruction_num)
{

}

void output_file_manipulation(char* output_file_path, char* input_flag)
{

}

//PARSER FUNCTIONS DEFINITIONS
void comment_parser()
{

}

void stack_parser()
{

}

void heap_parser()
{

}

void include_parser()
{

}

void macrodef_parser()
{

}

void macro_parser()
{

}

void define_parser()
{

}

void label_parser()
{

}

void variable_parser()
{

}

void base_parser()
{

}

void operation_parser()
{

}

void tokenizer(char* input_text_buffer, token** p_token_list, int* p_token_list_len)
{
    int text_len = strlen(input_text_buffer);

    int token_start_pnt;
    int token_end_pnt;
    int token_len;

    int token_i;
    *p_token_list_len = 0;

    char current_char;
    int delimiter;
    char last_delimiter = 'x';

    int round = 0;
    for(round; round<2; round++)
    {
        if(round) *p_token_list = malloc(sizeof(token)* (*p_token_list_len));

        //Extracting tokens
        token_i = 0;
        token_start_pnt = 0;
        token_end_pnt = 0;

        for(int char_i=0; char_i<text_len; char_i++)
        {
            current_char = input_text_buffer[char_i];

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

            //Count tokens
            if(delimiter)
            {
                if(current_char==last_delimiter){token_end_pnt++;token_start_pnt = token_end_pnt;continue;}

                //extract token
                token_len = token_end_pnt-token_start_pnt;
                if(!token_len){token_end_pnt++;token_start_pnt = token_end_pnt;continue;}

                if(!round)
                {
                    (*p_token_list_len)++;

                }else
                {
                    (*p_token_list)[token_i].pointer = malloc(token_len);
                    memcpy((*p_token_list)[token_i].pointer, input_text_buffer+token_start_pnt, token_len);
                    (*p_token_list)[token_i].size = token_len;
                    token_i++;
                }

                token_start_pnt = token_end_pnt+1;
                last_delimiter = current_char;
                token_end_pnt++;

            }else
            {
                token_end_pnt++;
                last_delimiter = 'x';
            }
        }
    }
}

*/

