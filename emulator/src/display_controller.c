#include "./include/display_controller.h"
#include "./vram.h"



void push_pixel(DISPLAY_CONTROLLER* display_controller, VRAM* vram,uint8_t sdl_frame[Y_PIXEL_NUM][X_PIXEL_NUM]){
    bool frame = display_controller->frame;
    uint16_t x_counter = display_controller->x_counter;
    int16_t y_counter = display_controller->y_counter;


    sdl_frame[y_counter][x_counter] = vram->frame[frame][y_counter][x_counter];




}










Think of it as three things: the window is the frame on your desktop, the renderer draws into it, and the texture is an image the renderer can draw.

Setup

c
#include <SDL3/SDL.h>        // SDL's functions and types
#include <SDL3/SDL_main.h>   // lets SDL handle main() correctly on every OS
#include <stdint.h>          // uint8_t

int main(int argc, char* argv[]) {   // SDL wants this form of main
    SDL_Window* window;              // empty handles, filled in below
    SDL_Renderer* renderer;

    // start SDL's video system, then make a 960x720 window and its renderer
    // (the 0 means no special window options)
    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("CPU display", 960, 720, 0, &window, &renderer)) {
        SDL_Log("%s", SDL_GetError());   // if either failed, print why
        return 1;                        // and quit
        }

        // a 320x240 RGB332 image that we'll update often (STREAMING)
        SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB332,
                                                 SDL_TEXTUREACCESS_STREAMING, 320, 240);
        // when stretching it 3x, keep pixels blocky instead of blurry
        SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    Test picture

    c
    static uint8_t pixels[240][320];   // stand-in for one VRAM frame
    for (int y = 0; y < 240; y++)      // every row
        for (int x = 0; x < 320; x++)  // every column in that row
            pixels[y][x] = (uint8_t)(x ^ y);   // XOR makes a colorful pattern

            Main loop, once per screen refresh:

            c
            bool running = true;
        while (running) {
            SDL_Event event;
            while (SDL_PollEvent(&event))           // handle each waiting input
                if (event.type == SDL_EVENT_QUIT)   // did you close the window?
                    running = false;

            SDL_UpdateTexture(texture, NULL, pixels, 320); // copy pixels into the image
            SDL_RenderClear(renderer);                     // wipe the drawing area
            SDL_RenderTexture(renderer, texture, NULL, NULL); // stretch image over it
            SDL_RenderPresent(renderer);                   // show it on screen
            SDL_Delay(16);                                 // wait 16 ms, about 60 FPS
        }

        NULL means "the whole thing", and 320 is the number of bytes in one row.

        Cleanup

        c
        SDL_DestroyTexture(texture);     // free in reverse order of creation
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();                      // shut SDL down
        return 0;                        // success
}

For your CPU, the main change is that pixels gets replaced by your VRAM frame.

