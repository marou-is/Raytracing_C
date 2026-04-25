#include <stdio.h>
#include <SDL2/SDL.h>
#include <string.h>
#include <math.h>

#define WIDTH 900
#define HEIGHT 600
#define COLOR_WHITE 0xffffffff
#define COLOR_BLACK 0x00000000
#define RAYS_NUMBER 250
#define COLOR_YELLOW 0xFFFFFF00

struct Circle {
    double x;
    double y;
    double r;
};

struct Ray {
    double x_start;
    double y_start;
    double angle;
};

int point_in_circle(double x, double y, struct Circle c) {
    return (x - c.x)*(x - c.x) + (y - c.y)*(y - c.y) <= c.r * c.r;
}

void FillCircle(SDL_Surface* surface, struct Circle circle, Uint32 color) {
    for (double x = circle.x - circle.r; x <= circle.x + circle.r; x++) {
        for (double y = circle.y - circle.r; y <= circle.y + circle.r; y++) {
            double dist_squared = pow(x - circle.x, 2) + pow(y - circle.y, 2);
            double r_squared = pow(circle.r, 2);
            if (dist_squared <= r_squared) {
                SDL_Rect pixel = (SDL_Rect){x, y, 1, 1};
                SDL_FillRect(surface, &pixel, color);
            }
        }
    }
}

void generate_rays(struct Circle circle, struct Ray rays[RAYS_NUMBER]) {
    for (int i = 0; i < RAYS_NUMBER; i++) {
        double angle = ((double)i / RAYS_NUMBER) * 2 * M_PI;
        struct Ray ray = {circle.x + circle.r * cos(angle), circle.y + circle.r * sin(angle), angle};
        rays[i] = ray;
    }
}

void FillRays(SDL_Surface* surface, struct Ray rays[RAYS_NUMBER], Uint32 color, struct Circle obstacle) {
    for (int i = 0; i < RAYS_NUMBER; i++) {
        struct Ray ray = rays[i];
        int end_of_screen = 0;
        int object_hit = 0;
        double step = 1;
        double x_draw = ray.x_start;
        double y_draw = ray.y_start;
        while (!end_of_screen && !object_hit) {
            x_draw += step * cos(ray.angle) ;
            y_draw += step * sin(ray.angle) ;
            // stop ray if it hits the obstacle circle
            if (point_in_circle(x_draw, y_draw, obstacle)) {
                object_hit = 1;
                break;
            }
            SDL_Rect pixel = (SDL_Rect){x_draw, y_draw, 1, 1};
            SDL_FillRect(surface, &pixel, color);
            if (x_draw < 0 || x_draw > WIDTH)
                end_of_screen = 1;
            if (y_draw < 0 || y_draw > HEIGHT)
                end_of_screen = 1;
        }
    }
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Raytracing",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Surface* surface = SDL_GetWindowSurface(window);

    struct Circle circle = {200, 200, 80};
    struct Circle shadow_circle = {650, 300, 140};
    SDL_Rect erase_rect = {0, 0, WIDTH, HEIGHT};
    struct Ray rays[RAYS_NUMBER];
    generate_rays(circle, rays);

    int simulation_running = 1;
    SDL_Event event;
    while (simulation_running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                simulation_running = 0;
            if (event.type == SDL_MOUSEMOTION && event.motion.state != 0) {
                circle.x = event.motion.x;
                circle.y = event.motion.y;
                generate_rays(circle, rays);
            }
        }
        SDL_FillRect(surface, &erase_rect, COLOR_BLACK);
        FillCircle(surface, circle, COLOR_WHITE);
        FillCircle(surface, shadow_circle, COLOR_WHITE);
        FillRays(surface, rays, COLOR_YELLOW, shadow_circle);
        SDL_UpdateWindowSurface(window);
        SDL_Delay(10);
    }
    return 0;
}

