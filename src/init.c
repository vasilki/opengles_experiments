#define SDL_MAIN_HANDLED /*меняем точку входа с SDL_main на наш main*/

#include <SDL.h>
#include <SDL_opengles2.h>
#include <windows.h>
#include "stdio.h"
#include "gles2_loader.h"
#include "types.h"
#include "shader.h"
#include "gglib.h"
#include <GL/gl.h>

int init(T_CONTEXT *par_context) {
    GLuint loc_SDL_error = 0;
    SDL_Event loc_event;
    GLuint loc_i;
    char *loc_base_path;

    par_context->windowWidth = 1400;
    par_context->windowHeight = 1050;
    par_context->windowOrigin = K_WINDOW_ORIGIN_CENTER;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    loc_SDL_error = SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    if (loc_SDL_error != 0) {
        printf("SDL_GL_SetAttribute: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    loc_SDL_error = SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    if (loc_SDL_error != 0) {
        printf("SDL_GL_SetAttribute: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    loc_SDL_error = SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    if (loc_SDL_error != 0) {
        printf("SDL_GL_SetAttribute: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window* loc_window = SDL_CreateWindow(
        "OpenGL ES 2.0",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        par_context->windowWidth,
        par_context->windowHeight,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN
    );

    if (!loc_window) {
        printf("SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_GLContext loc_context = SDL_GL_CreateContext(loc_window);

    if (!loc_context) {
        printf("SDL_GL_CreateContext: %s\n", SDL_GetError());
        SDL_DestroyWindow(loc_window);
        SDL_Quit();
        return 1;
    }

   SDL_GL_SetSwapInterval(1);

    // Настройка области отображения
    glViewport(0, 0, par_context->windowWidth, par_context->windowHeight);

    // Ортографическая проекция.
    // Центр координат находится в центре окна.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(
        -par_context->windowWidth / 2.0,
         par_context->windowWidth / 2.0,
        -par_context->windowHeight / 2.0,
         par_context->windowHeight / 2.0,
        -1.0, 1.0
    );

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    par_context->window = loc_window;
    par_context->context = loc_context;
    par_context->shaderPrograms = g_shader_programs;
    par_context->shaderProgramsNumber = g_shader_progrmams_number;

    return 0;
}

