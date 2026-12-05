#ifndef TYPES_H
#define TYPES_H
#include "shader.h"
#include <SDL.h>

typedef enum
{
    K_WINDOW_ORIGIN_TOP_LEFT = 0,
    K_WINDOW_ORIGIN_BOTTOM_LEFT = 1,
    K_WINDOW_ORIGIN_CENTER = 2
}T_WINDOW_ORIGIN;

typedef struct
{
    SDL_Window *window;
    SDL_GLContext context;
    T_SHADER_PROGRAM *shaderPrograms;
    int32_t windowWidth;
    int32_t windowHeight;
    T_WINDOW_ORIGIN windowOrigin;
    unsigned int shaderProgramsNumber;
}T_CONTEXT;

#endif /* TYPES_H */


