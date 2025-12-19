#include <stdio.h>
#include <SDL2/SDL.h>
#define true 1
#define false 0

#define szerokoscPlanszyX  100
#define wysokoscPlanszyY  100


int plansza[wysokoscPlanszyY][szerokoscPlanszyX];
int renderowanaGra[3];
int playerPosition[4] = {50,50,1,0}; // y, x, r

SDL_Keycode meow[4] = {SDLK_w,SDLK_s,SDLK_a,SDLK_d};

int strony[4][2] = {
{1,0 },
{-1,0},
{0, -1},
{0, 1}
};

int main()
{
    for (int y = 0; y < 100; y++) {
        for (int x = 0; x < 100; x++) {
            plansza[y][x] = 0;
        }}

    plansza[40][50] = 1;
    plansza[60][50] = 1;

    plansza[50][40] = 1;
    plansza[50][60] = 1;

    int turnOn = true;
    SDL_Window* meowOkno = SDL_CreateWindow (
        "FajneOkno",
        100,
        70,
        1000,
        700,
        SDL_WINDOW_SHOWN);
    SDL_Renderer* meowRender = SDL_CreateRenderer (meowOkno, -1, SDL_RENDERER_ACCELERATED);
    SDL_Event meowEvent;
    SDL_RenderSetLogicalSize(meowRender,3,10);

    while (turnOn) {

        //przenoszenie na tablice
        for (int x = 0; x < 3; x++)
        {
            int ySprawdzany = playerPosition[0] - (3/2) + x;
            int xSprawdzany = playerPosition[1];
            if (playerPosition[0] != 0)
            {
                ySprawdzany = playerPosition[0];
                xSprawdzany = playerPosition[1] - (3/2) + x;;
            }

            int licznikNyger = 255;

            while (true)
            {
                xSprawdzany = xSprawdzany + playerPosition[3];
                ySprawdzany = ySprawdzany + playerPosition[2];
                licznikNyger--;
                if (!(ySprawdzany < wysokoscPlanszyY && ySprawdzany > 0 &&  xSprawdzany > 0  &&  xSprawdzany < szerokoscPlanszyX && licznikNyger >= 0
                && plansza[ySprawdzany][xSprawdzany] == 0 )) {break;}
                renderowanaGra[x] = licznikNyger;
            }
        }

        //tablica na render
        for (int x = 0; x < 4; x++)
        {
            SDL_SetRenderDrawColor(meowRender, renderowanaGra[x], 255, 255, 0);

            for (int y = 0; y < 10; y++)
            {SDL_RenderDrawPoint(meowRender, x, y);}
        }
        //koniec
        while (SDL_PollEvent(&meowEvent)) {
            if (meowEvent.type == SDL_QUIT ) { turnOn = false; }
            else if (meowEvent.type == SDL_KEYDOWN)
            {
                for (int i = 0; i < 3; i++)
                {
                    if (meowEvent.key.keysym.sym == meow[i] ) {
                        playerPosition[2] = strony[i][0];
                        playerPosition[3] = strony[i][1];

                        playerPosition[0] += playerPosition[2];
                        playerPosition[1] += playerPosition[3];}
                }
            }
        }
        SDL_RenderPresent(meowRender);
        SDL_Delay(500);}

    SDL_DestroyRenderer (meowRender);
    SDL_DestroyWindow (meowOkno);
}