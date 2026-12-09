#include <stdio.h>
#include "types.h"
#include "gles2_loader.h"
#include "types.h"
#include <SDL.h>
#include "gglib.h"
#include <GL/gl.h>

void draw(T_CONTEXT *par_context) {
    GLfloat vertices[] =
    {
        -1000.0f, -1000.0f,
        -1000.0f, -999.0f,
         1000.0f,  1000.0f,

         1000.0f,  1000.0f,
         1000.0f,  999.0f,
        -1000.0f, -1000.0f
    };
  
    int32_t par_x1, par_x2, par_y1, par_y2, line_width;

    par_x1 = -1000;
    par_y1 = -1000;
    par_x2 = 1000;
    par_y2 = 1000;
    line_width = 1;

    // Вычисляем вектор направления отрезка.
    float_t loc_dx = par_x2 - par_x1;
    float_t loc_dy = par_y2 - par_y1;

    float_t loc_length = sqrtf(loc_dx * loc_dx + loc_dy * loc_dy);

    // Единичный перпендикуляр к отрезку.
    float_t loc_nx = -loc_dy / loc_length;
    float_t loc_ny =  loc_dx / loc_length;

    // Смещение на половину толщины.
    float_t loc_ox = loc_nx * line_width * 0.5f;
    float_t loc_oy = loc_ny * line_width * 0.5f;
/*
    // Порядок вершин для GL_TRIANGLE_STRIP.
    vertices[0] = par_x1 - loc_ox;  // P0
    vertices[1] = par_y1 - loc_oy;
 
    vertices[2] = par_x1 + loc_ox;  // P1
    vertices[3] = par_y1 + loc_oy;

    vertices[4] = par_x2 - loc_ox;  // P2
    vertices[5] = par_y2 - loc_oy;

    vertices[6] = par_x2 - loc_ox;  // P2
    vertices[7] = par_y2 - loc_oy;

    vertices[8] = par_x1 + loc_ox;  // P1
    vertices[9] = par_y1 + loc_oy;


    vertices[10] = par_x2 + loc_ox;  // P3
    vertices[11] = par_y2 + loc_oy;

*/

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Цвет линии: зелёный
        glColor3f(0.0f, 1.0f, 0.0f);

        // Передаём массив вершин
        glEnableClientState(GL_VERTEX_ARRAY);

        glVertexPointer(
            2,
            GL_FLOAT,
            0,
            vertices
        );

        // Рисуем два треугольника
        glDrawArrays(
            GL_TRIANGLES,
            0,
            6
        );

        glDisableClientState(GL_VERTEX_ARRAY);

    return;
}

void draw2(T_CONTEXT *par_context) {
    const GLfloat vertices[] = {
        -1000.0f, -1000.0f,
         1000.0f,  1000.0f
    };

    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0f, 1.0f, 0.0f);
    glLineWidth(1.0f);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(2, GL_FLOAT, 0, vertices);
    glDrawArrays(GL_LINES, 0, 2);
    glDisableClientState(GL_VERTEX_ARRAY);

    (void)par_context;
}

/*

#include <SDL2/SDL.h>
#include <GL/gl.h>
#include <stdio.h>

#define WINDOW_WIDTH  1400
#define WINDOW_HEIGHT 1050

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL_Init error: %s\n", SDL_GetError());
        return 1;
    }

    // Запрашиваем классический OpenGL 2.1
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_Window* window = SDL_CreateWindow(
        "OpenGL line test",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN
    );

    if (!window)
    {
        printf("SDL_CreateWindow error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_GLContext context = SDL_GL_CreateContext(window);

    if (!context)
    {
        printf("SDL_GL_CreateContext error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_GL_SetSwapInterval(1);

    // Настройка области отображения
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // Ортографическая проекция.
    // Центр координат находится в центре окна.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(
        -WINDOW_WIDTH / 2.0,
         WINDOW_WIDTH / 2.0,
        -WINDOW_HEIGHT / 2.0,
         WINDOW_HEIGHT / 2.0,
        -1.0, 1.0
    );

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Вершины двух треугольников
    // Толщина полосы пока задаётся смещением на 1 единицу по Y.
    const GLfloat vertices[] =
    {
        -600.0f, -400.0f,
        -600.0f, -399.0f,
         600.0f,  400.0f,

         600.0f,  400.0f,
         600.0f,  401.0f,
        -600.0f, -400.0f
    };

    GLboolean running = GL_TRUE;

    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = GL_FALSE;

            if (event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE)
                running = GL_FALSE;
        }

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Цвет линии: зелёный
        glColor3f(0.0f, 1.0f, 0.0f);

        // Передаём массив вершин
        glEnableClientState(GL_VERTEX_ARRAY);

        glVertexPointer(
            2,
            GL_FLOAT,
            0,
            vertices
        );

        // Рисуем два треугольника
        glDrawArrays(
            GL_TRIANGLES,
            0,
            6
        );

        glDisableClientState(GL_VERTEX_ARRAY);

        SDL_GL_SwapWindow(window);
    }

    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

*/





/*





void draw2(T_CONTEXT *par_context) {

    const GLfloat loc_vertices[] = {
        0.0f,  0.5f, 0.0f,  // верхняя вершина
        -0.5f, -0.5f, 0.0f,  // нижняя левая
        0.5f, -0.5f, 0.0f   // нижняя правая
    };
    GLint loc_position;
    GLuint loc_width, loc_height;

    SDL_GetWindowSize(par_context->window, &loc_width, &loc_height);

    p_glViewport(0, 0, loc_width, loc_height);

    p_glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    p_glClear(GL_COLOR_BUFFER_BIT);

    p_glUseProgram(par_context->shaderPrograms[0].shaderProgramID);

    loc_position = p_glGetAttribLocation(par_context->shaderPrograms[0].shaderProgramID, "position");

    if (loc_position < 0) {
        printf("Attribute 'position' not found\n");
        return;
    }

    p_glEnableVertexAttribArray((GLuint)loc_position);

    p_glVertexAttribPointer(
        (GLuint)loc_position, // индекс атрибута
        3,                   // три компонента: x, y, z
        GL_FLOAT,            // тип каждой компоненты
        GL_FALSE,            // не нормализовать
        0,                   // шаг между вершинами
        loc_vertices             // адрес данных
    );    

    p_glDrawArrays(GL_TRIANGLES, 0, 3);

    return;
}

*/