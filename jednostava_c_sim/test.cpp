/*
    Jednostava8 arhitecture simulator (JAS)
    By Ivan Jonjic (IJPantic on github), 18. December, 2026.
    GPL-V3
*/

/*
    Updated on:
    19. December, 2026.
    20. December, 2026.
    21. December, 2026.
    22. December, 2026.
*/

#include "SDL_draw.h"
#include <stdio.h>

void init();

void shutdown();

void key_cmd(int id, char key);
void lmb_cmd(int id);
void rmb_cmd(int id);

window main_menu(160, 160, 1, "JAS - Buzzer", {0xD2, 0xD2, 0xD2, 0xFF}, 16);

int main()
{
    //Init
    init();

    //Window
    main_menu.add_obj
    ({
        .id = 0,
        .rectangle = {10, 10,  140, 140},
        .fill = {0x55, 0x55, 0x55, 0xFF},
        .border = {0xFF, 0xFF, 0xFF, 0xFF},
        .gradient = {0xFF, 0xFF, 0xFF, 0xAA},
        .text = "Hello",
        .text_size = 32,
        .text_color = {0x0, 0x0, 0x0, 0xFF},
        .key_cmd = key_cmd,
        .lmb_cmd = lmb_cmd,
        .rmb_cmd = rmb_cmd,
        .scroll = 10,
    });

    //running
    SDL_Event event;
    bool running = true;

    while(1)
    {
        main_menu.render_update();
        main_menu.event_update();

        main_menu.sprite_array[0].rectangle.y = main_menu.sprite_array[0].scroll;
    }

    //Exit
    shutdown();
}

void key_cmd(int id, char key)
{
    printf("%c\n", key);
}

void lmb_cmd(int id)
{
    main_menu.sprite_array[0].rectangle.x -= 1;
}

void rmb_cmd(int id)
{
    main_menu.sprite_array[0].rectangle.x += 1;
}

void init()
{
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
}

void shutdown()
{
    TTF_Quit();
    SDL_Quit();

    exit(0);
}

