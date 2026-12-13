#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include "private.h"
#include "gles2_loader.h"
#include <SDL.h> //?
#include <math.h>
#include "matrix.h"//?


void ggInit(T_CONTEXT *par_context) 
{
    float_t loc_NDC_matrix[9] = {0};
    switch(par_context->windowOrigin)
    {
        case K_WINDOW_ORIGIN_TOP_LEFT:
            ggGetNDCTopLeftMatrix3(par_context->windowWidth, par_context->windowHeight, loc_NDC_matrix);
        break;
        case K_WINDOW_ORIGIN_BOTTOM_LEFT:
            ggGetNDCBottomLeftMatrix3(par_context->windowWidth, par_context->windowHeight, loc_NDC_matrix);
        break;
        case K_WINDOW_ORIGIN_CENTER:
        default:
            ggGetNDCCenterMatrix3(par_context->windowWidth, par_context->windowHeight, loc_NDC_matrix);
        break;
    }    

    gg_context.global_context = *par_context;

    memcpy(gg_context.NDC_matrix, loc_NDC_matrix, sizeof(gg_context.NDC_matrix));

    gg_context.scale_vector[0] = 1.0f;
    gg_context.scale_vector[1] = 1.0f;
    gg_context.translate_vector[0] = 0.0f;
    gg_context.translate_vector[1] = 0.0f;
    gg_context.rotate_angle = 0.0f;
    gg_context.line_width = 1;
    gg_context.verticies_number = 0;
    gg_context.indicies_number = 0;
    gg_context.clipping_stack.size = 0;
    gg_context.stipple_pattern.dash_lenght = 0;
    gg_context.stipple_pattern.gap_lenght = 0;
    gg_context.stipple_pattern.bit_pattern = 0;
    gg_context.stipple_pattern.pixels_per_bit = 0;

    return;
}

void ggInitScene(void) 
{
    //int32_t loc_screensize[2];

    gg_context.scale_vector[0] = 1.0f;
    gg_context.scale_vector[1] = 1.0f;
    gg_context.translate_vector[0] = 0.0f;
    gg_context.translate_vector[1] = 0.0f;
    gg_context.rotate_angle = 0.0f;
    gg_context.line_width = 1;
    gg_context.verticies_number = 0;
    gg_context.indicies_number = 0;
    gg_context.clipping_stack.size = 0;
    gg_context.stipple_pattern.dash_lenght = 0;
    gg_context.stipple_pattern.gap_lenght = 0;
    gg_context.stipple_pattern.bit_pattern = 0;
    gg_context.stipple_pattern.pixels_per_bit = 0;


    //SDL_GetWindowSize(gg_context.global_context.window, &loc_screensize[0], &loc_screensize[1]);

    p_glViewport(0, 0, gg_context.global_context.windowWidth, gg_context.global_context.windowHeight);

    p_glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    p_glClear(GL_COLOR_BUFFER_BIT);


    return;
}

static void ggDrawArrays()
{
    GLint loc_position;

    p_glUseProgram(gg_context.global_context.shaderPrograms[0].shaderProgramID);  

    loc_position = p_glGetUniformLocation(gg_context.global_context.shaderPrograms[0].shaderProgramID, "ndc_matrix");

    if (loc_position < 0) {
        printf("Uniform 'ndc_matrix' not found\n");
        return;
    }

    p_glUniformMatrix3fv((GLuint)loc_position, 1, GL_FALSE, gg_context.NDC_matrix);    

    loc_position = p_glGetAttribLocation(gg_context.global_context.shaderPrograms[0].shaderProgramID, "position");

    if (loc_position < 0) {
        printf("Attribute 'position' not found\n");
        return;
    }

    p_glEnableVertexAttribArray((GLuint)loc_position);

    p_glVertexAttribPointer(
        (GLuint)loc_position, // индекс атрибута
        2,                   // два компонента: x, y
        GL_FLOAT,            // тип каждой компоненты
        GL_FALSE,            // не нормализовать
        sizeof(T_VERTEX),                   // шаг между вершинами
        &gg_context.verticies[0].position[0]             // адрес данных
    );    

    loc_position = p_glGetAttribLocation(gg_context.global_context.shaderPrograms[0].shaderProgramID, "rotate_angle");

    if (loc_position < 0) {
        printf("Attribute 'rotate_angle' not found\n");
        return;
    }

    p_glEnableVertexAttribArray((GLuint)loc_position);
    p_glVertexAttribPointer(
        (GLuint)loc_position, // индекс атрибута
        1,                   //
        GL_FLOAT,            // тип каждой компоненты
        GL_FALSE,            // не нормализовать
        sizeof(T_VERTEX),                   // шаг между вершинами
        (const void *)((const unsigned char *)&gg_context.verticies[0] + offsetof(T_VERTEX, rotate_angle))             // адрес данных
    );    


    loc_position = p_glGetAttribLocation(gg_context.global_context.shaderPrograms[0].shaderProgramID, "scale");

    if (loc_position < 0) {
        printf("Attribute 'scale' not found\n");
        return;
    }

    p_glEnableVertexAttribArray((GLuint)loc_position);
    p_glVertexAttribPointer(
        (GLuint)loc_position, // индекс атрибута
        2,                   //
        GL_FLOAT,            // тип каждой компоненты
        GL_FALSE,            // не нормализовать
        sizeof(T_VERTEX),                   // шаг между вершинами
        (const void *)((const unsigned char *)&gg_context.verticies[0] + offsetof(T_VERTEX, scale))             // адрес данных
    );    


    loc_position = p_glGetAttribLocation(gg_context.global_context.shaderPrograms[0].shaderProgramID, "translate");

    if (loc_position < 0) {
        printf("Attribute 'translate' not found\n");
        return;
    }

    p_glEnableVertexAttribArray((GLuint)loc_position);
    p_glVertexAttribPointer(
        (GLuint)loc_position, // индекс атрибута
        2,                   //
        GL_FLOAT,            // тип каждой компоненты
        GL_FALSE,            // не нормализовать
        sizeof(T_VERTEX),                   // шаг между вершинами
        (const void *)((const unsigned char *)&gg_context.verticies[0] + offsetof(T_VERTEX, translate))             // адрес данных
    );
   
    loc_position = p_glGetAttribLocation(gg_context.global_context.shaderPrograms[0].shaderProgramID, "color");

    if (loc_position < 0) {
        printf("Attribute 'translate_y' not found\n");
        return;
    }

    p_glEnableVertexAttribArray((GLuint)loc_position);
    p_glVertexAttribPointer(
        (GLuint)loc_position, // индекс атрибута
        4,                   // 4 компонента
        GL_UNSIGNED_BYTE,            // тип каждой компоненты
        GL_TRUE,            // нормализовать
        sizeof(T_VERTEX),                   // шаг между вершинами
        (const void *)((const unsigned char *)&gg_context.verticies[0] + offsetof(T_VERTEX, color))             // адрес данных
    );    

    p_glDrawElements(GL_TRIANGLES, gg_context.indicies_number, GL_UNSIGNED_SHORT, &gg_context.indicies[0]);

    
    gg_context.indicies_number = 0;
    gg_context.verticies_number = 0;

    return;
}

void ggDrawScene()
{
    ggDrawArrays();

    return;
}


void ggPushClipping(int32_t par_x, int32_t par_y, int32_t par_width, int32_t par_height)
{
    T_CLIPPING_RECTANGLE loc_rect;

    if(gg_context.clipping_stack.size == 0)
    {
        gg_context.clipping_stack.rectangle[0].x = par_x;
        gg_context.clipping_stack.rectangle[0].y = par_y;
        gg_context.clipping_stack.rectangle[0].width = par_width;
        gg_context.clipping_stack.rectangle[0].height = par_height;
        gg_context.clipping_stack.size++;
        /* Draw previous content */
        ggDrawScene();
        /* Start new clipping area */
        p_glEnable(GL_SCISSOR_TEST);
        loc_rect = ggGetClippingRectangleForScissor(gg_context.clipping_stack.rectangle[0]);
        p_glScissor((GLint)loc_rect.x, (GLint)loc_rect.y, (GLsizei)loc_rect.width, (GLsizei)loc_rect.height);
    }
    else if (gg_context.clipping_stack.size < K_MAX_CLIPPING_STACK_SIZE)
    {
        loc_rect.x = par_x;
        loc_rect.y = par_y;
        loc_rect.width = par_width;
        loc_rect.height = par_height;
        loc_rect = ggClippingRectangleIntersection(gg_context.clipping_stack.rectangle[gg_context.clipping_stack.size - 1], loc_rect);
        /* Check if the intersection is valid */
        if((loc_rect.height > 0) && (loc_rect.width > 0))
        {
            memcpy(&gg_context.clipping_stack.rectangle[gg_context.clipping_stack.size], &loc_rect, sizeof(loc_rect));
            /* Draw previous content */
            ggDrawScene();
            /* Start new clipping area */
            loc_rect = ggGetClippingRectangleForScissor(loc_rect);
            p_glScissor((GLint)loc_rect.x, (GLint)loc_rect.y, (GLsizei)loc_rect.width, (GLsizei)loc_rect.height);
        }
        else
        {
            memcpy(&gg_context.clipping_stack.rectangle[gg_context.clipping_stack.size], &gg_context.clipping_stack.rectangle[gg_context.clipping_stack.size - 1], sizeof(T_CLIPPING_RECTANGLE));
            /*nothing to do - keep previous clipping area*/
        }
        gg_context.clipping_stack.size++;
    }
    else
    {
        /*nothing to do*/
    }


    return;
}

void ggPopClipping()
{
    ggDrawScene();
    if (gg_context.clipping_stack.size > 0)
    {
         gg_context.clipping_stack.size--;
         if(gg_context.clipping_stack.size == 0)
         {
             p_glDisable(GL_SCISSOR_TEST);
         }
         else
         {
            /*nothing to do*/
         }
    }
    else
    {
        /*nothing to do*/
    }

    return;
}


