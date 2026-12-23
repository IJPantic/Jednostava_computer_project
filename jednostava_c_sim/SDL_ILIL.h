/*
    Basic inter-layer SDL interfacing library (ILIL) (header file)
    By Ivan Jonjic (IJPantic on github), 10. December, 2026.
    GPL-V3
*/

/*
    Updated on:
    12. December, 2026.
    13. December, 2026.
    14. December, 2026.
    18. December, 2026.
    19. December, 2026.
    20. December, 2026.
    21. December, 2026.
    22. December, 2026.
*/

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>

typedef struct
{
    int id = -1;

    SDL_Rect rectangle = {0, 0, 100, 100};

    SDL_Color fill = {0, 0, 0, 0};
    SDL_Color border = {0, 0, 0, 0};
    SDL_Color gradient = {0, 0, 0, 0};

    const char* text = NULL;
    int text_size = 16;
    SDL_Color text_color = {0, 0, 0, 0};

    void (*key_cmd)(int id, char key) = NULL;
    void (*lmb_cmd)(int id) = NULL;
    void (*rmb_cmd)(int id) = NULL;
    int scroll = 0;

} sprite_obj_t;

class window
{
    SDL_Window* window_obj;
    SDL_Renderer* renderer;

    public:

    sprite_obj_t* sprite_array;

    int scale = 1;
    int width = 640;
    int height = 480;

    SDL_Color background;
    const char* title = NULL;
    int sprite_array_len;

    window(int width, int height, int scale, const char* title,  SDL_Color background, int sprite_array_len);

    void add_obj(sprite_obj_t object);

    void remove_obj(int id);

    void render_update();

    void event_update();

    ~window();
};

