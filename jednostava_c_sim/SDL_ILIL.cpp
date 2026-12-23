/*
    Basic inter-layer SDL interfacing library (ILIL) (c++ file)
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

#include "SDL_ILIL.h"

window::window(int width, int height, int scale, const char* title,  SDL_Color background, int sprite_array_len)
{
    window_obj = SDL_CreateWindow(title, width * scale, height * scale, 0);
    renderer = SDL_CreateRenderer(window_obj, NULL);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    this->sprite_array_len = sprite_array_len;
    this->sprite_array = new sprite_obj_t[sprite_array_len]{};

    this->scale = scale;
    this->width = width;
    this->height = height;

    this->background = background;
    this->title = title;
}

void window::add_obj(sprite_obj_t object)
{
    int id = object.id;

    if(id<0 || id>=sprite_array_len) return;

    sprite_array[id] = object;
}

void window::remove_obj(int id)
{
    if(id<0 || id>=sprite_array_len) return;

    sprite_array[id] = sprite_obj_t{};
}

void window::render_update()
{
    SDL_SetRenderDrawColor(renderer, background.r, background.g, background.b, background.a);
    SDL_RenderClear(renderer);

    sprite_obj_t* p_object;

    SDL_Rect rect;
    SDL_FRect frect;

    SDL_FRect text_frect;
    TTF_Font* font;
    SDL_Surface* surface;
    SDL_Texture* texture;

    int x;
    int y;
    int w;
    int h;

    for(int i=0; i<sprite_array_len; i++)
    {
        p_object = &sprite_array[i];

        x = (*p_object).rectangle.x * scale;
        y = (*p_object).rectangle.y * scale;
        w = (*p_object).rectangle.w * scale;
        h = (*p_object).rectangle.h * scale;

        rect = {x, y, w, h};

        frect = {(float)x, (float)y, (float)w, (float)h};

        if((*p_object).fill.a)
        {
            SDL_SetRenderDrawColor
            (
                renderer,
                (*p_object).fill.r,
                (*p_object).fill.g,
                (*p_object).fill.b,
                (*p_object).fill.a
            );

            SDL_RenderFillRect(renderer, &frect);
        }


        if((*p_object).border.a)
        {
            SDL_SetRenderDrawColor
            (
                renderer,
                (*p_object).border.r,
                (*p_object).border.g,
                (*p_object).border.b,
                (*p_object).border.a
            );

            SDL_RenderRect(renderer, &frect);
        }

        if((*p_object).gradient.a)
        {
            SDL_Vertex vertices[4] = {
                {
                    {frect.x, frect.y},
                    {
                        (float)(*p_object).gradient.r /255.0f,
                        (float)(*p_object).gradient.g /255.0f,
                        (float)(*p_object).gradient.b /255.0f,
                        (float)(*p_object).gradient.a /255.0f,
                    },
                    {0, 0}
                },
                {
                    {frect.x+frect.w, frect.y},
                    {
                        (float)(*p_object).gradient.r /255.0f,
                        (float)(*p_object).gradient.g /255.0f,
                        (float)(*p_object).gradient.b /255.0f,
                        (float)(*p_object).gradient.a /255.0f,
                    },
                    {0, 0}
                },
                {
                    {frect.x+frect.w, frect.y+frect.h},
                    {
                        0.0f,
                        0.0f,
                        0.0f,
                        0.0f,
                    },
                    {0, 0}
                },
                {
                    {frect.x, frect.y+frect.h},
                    {
                        0.0f,
                        0.0f,
                        0.0f,
                        0.0f,
                    },
                    {0, 0}
                },
            };

            int indices[] = {
                0, 1, 2,
                0, 2, 3
            };


            SDL_RenderGeometry
            (
                renderer,
                NULL,
                vertices,
                4,
                indices,
                6
            );
        }


        if((*p_object).text != NULL)
        {
            font = TTF_OpenFont("font.ttf", (*p_object).text_size);
            surface = TTF_RenderText_Solid(font, (*p_object).text, 0, (*p_object).text_color);
            texture = SDL_CreateTextureFromSurface(renderer, surface);

            text_frect = {
                ((*p_object).rectangle.x + (*p_object).rectangle.w/2 - (*surface).w/2) * (float)scale,
                ((*p_object).rectangle.y + (*p_object).rectangle.h/2 - (*surface).h/2) * (float)scale,
                (*surface).w * (float)scale,
                (*surface).h * (float)scale
            };

            SDL_RenderTexture(renderer, texture, NULL, &text_frect);

            TTF_CloseFont(font);
            SDL_DestroySurface(surface);
            SDL_DestroyTexture(texture);
        }
    }

    SDL_RenderPresent(renderer);
}

void window::event_update()
{
    SDL_Event event;

    sprite_obj_t* p_object;

    float mouse_x;
    float mouse_y;
    SDL_Point mouse;

    while(SDL_PollEvent(&event))
    {
        SDL_GetMouseState(&mouse_x, &mouse_y);

        mouse = {(int)mouse_x, (int)mouse_y};

        switch(event.type)
        {
            case SDL_EVENT_QUIT:
                TTF_Quit();
                SDL_Quit();
                exit(0);
            break;

            case SDL_EVENT_KEY_DOWN:
                for(int i=0; i<sprite_array_len; i++)
                {
                    p_object = &sprite_array[i];
                    if((*p_object).key_cmd == NULL) continue;
                    if(!SDL_PointInRect(&mouse, &(*p_object).rectangle)) continue;
                    (*p_object).key_cmd((*p_object).id, event.key.key);
                }
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                if(event.button.button == SDL_BUTTON_LEFT)
                {
                    for(int i=0; i<sprite_array_len; i++)
                    {
                        p_object = &sprite_array[i];
                        if((*p_object).lmb_cmd == NULL) continue;
                        if(!SDL_PointInRect(&mouse, &(*p_object).rectangle)) continue;
                        (*p_object).lmb_cmd((*p_object).id); 
                    }
                }
                if(event.button.button == SDL_BUTTON_RIGHT)
                {
                    for(int i=0; i<sprite_array_len; i++)
                    {
                        p_object = &sprite_array[i];
                        if((*p_object).rmb_cmd == NULL) continue;
                        if(!SDL_PointInRect(&mouse, &(*p_object).rectangle)) continue;
                        (*p_object).rmb_cmd((*p_object).id); 
                    }
                }
            break;

            case SDL_EVENT_MOUSE_WHEEL:
                for(int i=0; i<sprite_array_len; i++)
                {
                    p_object = &sprite_array[i];
                    if(!(*p_object).scroll) continue;
                    if(!SDL_PointInRect(&mouse, &(*p_object).rectangle)) continue;
                    (*p_object).scroll += event.wheel.y;
                }
            break;
        }
    }
}

window::~window()
{
    delete[] sprite_array;

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window_obj);
}

