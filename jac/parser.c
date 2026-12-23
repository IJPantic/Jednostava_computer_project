
/*
definition
label
variable
operation
include
macro
comment
*/

/* definition
jedan izraz (listu tokena) zamjenimo na mjestu te rijeci
*/

/* label
mjesto u memoriji od koje pocinje dio koda
*/

/* variable
mjesto u memoriji koja sadrži vrijednost
*/

/* expresion
bilo kakav izraz (compiler time)
*/

/* include
kompajla jos jedan file posebno
*/

/* macro
kao da kompajla jos jedan file posebno ali je unutar file-a
*/

/* comment
komentar
*/

/*
nemoj korisiti nikoje libs nego sve svoje napravi i bit ce ti tako lakse prenjeti za jednbnostava arhitecture
raylib interfacaj preko vlastitih funckija koje ces implementirat u c na jednostavi na svoj nacin


*/



/*napravi svoj lib za
queue -> enqueue, dequeue
stack -> push, pop
graph ->
map
table

tree

*/

/*
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//DATA STRUCTURES TYPES

//string array
typedef struct{
    char* string;
    int len;
}string_t;

//vector array
typedef struct{
    string_t* string;
    int len;
}vector_t;

//hash table
typedef struct{
    string_t* key;
    void* value;
}table_t;

//MAIN

int main(){

    string_t ime1;
    string_t = malloc(sizeof("Marko"));


    return 0;
}
*/

/* TODO (sta sve triba od programa)
X -> PRENOSIVO NA JEDNOSTAVU
X jac
X jcc
- jednostava c simulation (jednostavan cpu i memorija, bez io, sa gui i mos otvorit memoriju i imas prikaz registara i toggle viewing mode)
*/

#include "raylib.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
