/*
    Jednostava8 arhitecture simulator (JAS)
    By Ivan Jonjic (IJPantic on github), 22. December, 2026.
    GPL-V3
*/

/*
    Updated on:
*/

/* TODO
sam alociraj tekst za svaki string a ne koristit const

*/

#include "SDL_ILIL.h"
#include <stdio.h>

#define BACKGROUND {0xD2, 0xD2, 0xD2, 0xFF}
#define GRAY {0xB3, 0xB3, 0xB3, 0xFF}
#define BLACK {0x0, 0x0, 0x0, 0xFF}
#define WHITE {0xFF, 0xFF, 0xFF, 0xFF}
#define RED {0xFF, 0x33, 0x33, 0xFF}

window main_menu(1260, 800, 1, "JAS - Main menu", BACKGROUND, 256);

void init();

void shutdown();

void set_freq(char key);

int main()
{
    //Init
    init();

    main_menu.add_obj
    ({
        .id = 0,
        .rectangle = {0, 0,  200, 70},
        .fill = GRAY,
        .border = BLACK,
        .gradient = WHITE,
        .text = "TICK",
        .text_color = RED,
        .lmb_cmd = NULL,
    });

    main_menu.add_obj
    ({
        .id = 1,
        .rectangle = {200, 0,  330, 70},
        .fill = GRAY,
        .border = BLACK,
        .gradient = WHITE,
        .text = "TICK TIMES - 8",
        .text_color = RED,
        .key_cmd = NULL,
    });

    main_menu.add_obj
    ({
        .id = 2,
        .rectangle = {530, 0,  200, 70},
        .fill = GRAY,
        .border = BLACK,
        .gradient = WHITE,
        .text = "AUTO TICK - OFF",
        .text_color = RED,
        .lmb_cmd = NULL,
    });

    main_menu.add_obj
    ({
        .id = 3,
        .rectangle = {730, 0,  330, 70},
        .fill = GRAY,
        .border = BLACK,
        .gradient = WHITE,
        .text = "TICK FREQUENCY - 8Hz",
        .text_color = RED,
        .key_cmd = set_freq,
    });

    main_menu.add_obj
    ({
        .id = 4,
        .rectangle = {1060, 0,  200, 70},
        .fill = GRAY,
        .border = BLACK,
        .gradient = WHITE,
        .text = "RESET",
        .text_color = RED,
        .lmb_cmd = NULL,
    });

    main_menu.add_obj
    ({
        .id = 5,
        .rectangle = {20, 90,  500, 530},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 6,
        .rectangle = {20, 640,  130, 140},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 7,
        .rectangle = {170, 640,  210, 140},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 8,
        .rectangle = {400, 640,  120, 140},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 9,
        .rectangle = {540, 90,  340, 220},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 10,
        .rectangle = {540, 330,  340, 290},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 11,
        .rectangle = {540, 640,  340, 140},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 12,
        .rectangle = {900, 90,  340, 260},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 13,
        .rectangle = {900, 370,  340, 150},
        .border = BLACK,
    });

    main_menu.add_obj
    ({
        .id = 14,
        .rectangle = {900, 540,  340, 240},
        .border = BLACK,
    });

    while(1)
    {
        main_menu.render_update();
        main_menu.event_update();
        
    }

    //Exit
    shutdown();
}

void set_freq(int id, char key)
{
    main_menu.sprite_array[id].text[18] = key;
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

