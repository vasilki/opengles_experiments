#define SDL_MAIN_HANDLED /*меняем точку входа с SDL_main на наш main*/

#include <SDL.h>
#include <SDL_opengles2.h>
#include <windows.h>
#include "stdio.h"
#include "gles2_loader.h"
#include "types.h"
#include "shader.h"
#include "gglib.h"
#include <ft2build.h>
#include FT_FREETYPE_H

FT_Error init_freetype();

int init(T_CONTEXT *par_context) {
    GLuint loc_SDL_error = 0;
    SDL_Event loc_event;
    GLuint loc_i;
    char *loc_base_path;

    par_context->windowWidth = 800;
    par_context->windowHeight = 600;
    par_context->windowOrigin = K_WINDOW_ORIGIN_CENTER;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    loc_SDL_error = SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_PROFILE_MASK,
        SDL_GL_CONTEXT_PROFILE_ES
    );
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

    if (gles2_load_functions() != 1) {
        printf("OpenGL ES function loading failed\n");
        SDL_GL_DeleteContext(loc_context);
        SDL_DestroyWindow(loc_window);
        SDL_Quit();
        return 1;
    }

    par_context->window = loc_window;
    par_context->context = loc_context;
    par_context->shaderPrograms = g_shader_programs;
    par_context->shaderProgramsNumber = g_shader_progrmams_number;

    loc_base_path = SDL_GetBasePath();

    for(loc_i = 0; loc_i < par_context->shaderProgramsNumber; loc_i++)
    {
        createProgramsAndCompileShaders(&par_context->shaderPrograms[loc_i], (const char*)loc_base_path);
    }

    ggInit(par_context);





    loc_SDL_error = init_freetype();

    return 0;
}


FT_Error init_freetype()
{
    FT_Library loc_library;
    FT_Face loc_face;

    // Инициализация FreeType.
    FT_Error loc_error = FT_Init_FreeType(&loc_library);

    if (loc_error)
    {
        printf("FT_Init_FreeType failed: %d\n", loc_error);
        return 1;
    }

    // Открываем файл шрифта.
    loc_error = FT_New_Face(
        loc_library,
        "C:/Windows/Fonts/LiberationMono-Regular.ttf",
        0,
        &loc_face
    );

    if (loc_error)
    {
        printf("FT_New_Face failed: %d\n", loc_error);
        FT_Done_FreeType(loc_library);
        return 1;
    }

    // Устанавливаем размер символов: 24 пикселя.
    loc_error = FT_Set_Pixel_Sizes(loc_face, 0, 24);

    if (loc_error)
    {
        printf("FT_Set_Pixel_Sizes failed: %d\n", loc_error);
        FT_Done_Face(loc_face);
        FT_Done_FreeType(loc_library);
        return 1;
    }

    // Загружаем символ A и выполняем растеризацию.
    loc_error = FT_Load_Char(loc_face, 'A', FT_LOAD_RENDER);

    if (loc_error)
    {
        printf("FT_Load_Char failed: %d\n", loc_error);
    }
    else
    {
        FT_GlyphSlot glyph = loc_face->glyph;

        printf("Bitmap: %d x %d\n",
               glyph->bitmap.width,
               glyph->bitmap.rows);

        printf("Advance: %ld\n",
               glyph->advance.x);

        printf("Bearing X: %d\n",
               glyph->bitmap_left);

        printf("Bearing Y: %d\n",
               glyph->bitmap_top);
    }

    FT_Done_Face(loc_face);
    FT_Done_FreeType(loc_library);

    return loc_error ? 1 : 0;
}


