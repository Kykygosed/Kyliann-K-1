#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 800

typedef struct {
    float pitch;   // degrés
    float roll;    // degrés
    float heading; // degrés
    float ias;     // kt
    float alt;     // ft
    float vsi;     // fpm
} FlightData;

FlightData fd = {0};

void read_sensors() {
    // SIMULATION (à remplacer par IMU réelle)
    static float t = 0;
    t += 0.02f;

    fd.pitch = sin(t) * 10.0f;
    fd.roll  = cos(t * 0.7f) * 20.0f;
    fd.heading += 0.1f;
    if (fd.heading > 360) fd.heading -= 360;

    fd.ias = 120 + fd.pitch;
    fd.alt += fd.pitch * 5;
    fd.vsi = fd.pitch * 100;
}

void draw_horizon(SDL_Renderer *r) {
    float pitch_px = fd.pitch * 4;
    float roll_rad = fd.roll * M_PI / 180.0f;

    SDL_SetRenderDrawColor(r, 0, 180, 220, 255);

    SDL_Rect sky = {0, 0, WIDTH, HEIGHT / 2 + pitch_px};
    SDL_RenderFillRect(r, &sky);

    SDL_SetRenderDrawColor(r, 120, 70, 10, 255);
    SDL_Rect ground = {0, HEIGHT / 2 + pitch_px, WIDTH, HEIGHT};
    SDL_RenderFillRect(r, &ground);

    // Ligne d'horizon
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    int cx = WIDTH / 2;
    int cy = HEIGHT / 2 + pitch_px;

    int len = 300;
    int x1 = cx - len * cos(roll_rad);
    int y1 = cy - len * sin(roll_rad);
    int x2 = cx + len * cos(roll_rad);
    int y2 = cy + len * sin(roll_rad);

    SDL_RenderDrawLine(r, x1, y1, x2, y2);
}

void draw_aircraft(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, 255, 255, 0, 255);
    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;

    SDL_RenderDrawLine(r, cx - 40, cy, cx + 40, cy);
    SDL_RenderDrawLine(r, cx, cy - 5, cx, cy + 5);
}

void draw_tapes(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, 40, 40, 40, 255);

    SDL_Rect speed = {0, 100, 80, HEIGHT - 200};
    SDL_Rect alt   = {WIDTH - 80, 100, 80, HEIGHT - 200};

    SDL_RenderFillRect(r, &speed);
    SDL_RenderFillRect(r, &alt);
}

void draw_heading(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_Rect box = {WIDTH / 2 - 60, HEIGHT - 60, 120, 40};
    SDL_RenderDrawRect(r, &box);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *win = SDL_CreateWindow(
        "PFD",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer *r = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    int running = 1;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = 0;
        }

        read_sensors();

        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        SDL_RenderClear(r);

        draw_horizon(r);
        draw_tapes(r);
        draw_aircraft(r);
        draw_heading(r);

        SDL_RenderPresent(r);
        SDL_Delay(20); // 50 Hz
    }

    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
