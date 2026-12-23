#include <stdio.h>
#include "types.h"
#include "gles2_loader.h"
#include "types.h"
#include <SDL.h>
#include "gglib.h"

void draw_pfd();

void draw(T_CONTEXT *par_context) {

    int32_t i;
    float_t loc_x[5] = {0.0f, 0.0f, 20.0f, 50.0f, 60.0f};
    float_t loc_y[5] = {0.0f, 50.0f, 50.0f, 30.0f, 20.0f};
    
    draw_pfd();
    return;

    ggInitScene();

    ggSetWidth (2);
 
    for (i=0; i < 10; i++)
    {
        ggColor(255, 128 +10*i, 0, 255);
        ggLine(10 + i*10, 10, 50 + i*10, 50);
    }
    ggColor(50, 128, 0, 255);
//    ggSetStipple(10, 5);    
//    ggSetStipple(10, 5);    
//    ggSetStippleBitPattern(0x1BA7, 10);
 //   ggSetStippleBitPattern(0x0F0F, 10);
  //  ggLine(0,200,400,200);

 //   ggPolyline(loc_x, loc_y, 5);
    ggRectangle(-100,-100,-50,-50);

    ggColor(35, 255, 255, 255);


    ggColor(50, 20, 70, 255);
    ggRectangleFilled(100,100,150,150);

    ggColor(255, 255, 255, 255);

    ggSetStippleBitPattern(0, 0);
//    ggSetStippleBitPattern(0x0F0F, 10);
    ggSetStippleBitPattern(0xd6b, 10);
    ggCircle(-200, 0, 200);

   // ggPolygonFan(loc_x, loc_y, 5);

    ggPushClipping(200, 0, 50, 50);

    ggCircleFilled(300, 0, 100);
    ggPopClipping();
    ggSetStippleBitPattern(0, 0);
    ggArc(200,200,100,0,180);


    ggPartialCircleFilled(50, 0, 100, 0, 90);



    ggColor(255, 255, 255, 255);
    /*
    ggRingFilled(0,0,50,100);

    ggPartialRing(-250,0,50,100,0,330);
    ggPartialRingFilled(200,0,50,100,0,350);
*/
    ggSetRelativeAngle(45);
    ggEllipse(0,200,100,50);

    ggSetRelativeAngle(90);
    ggSetAbsoluteOffset(-200,-100);
    ggEllipseFilled(0,-200,100,50);


    ggSetRelativeAngle(45);
    ggRectangleFilled(100,100,150,300);

    ggDrawScene();

    return;
}

void draw_pfd()
{
    float_t loc_pitch = 45.0;
    int32_t loc_radius_pfd = 250;
    float_t loc_x[100];
    float_t loc_y[100];
    float_t loc_length;
    float_t loc_kat_a;
    float_t loc_kat_b;
    static uint32_t loc_start = 1;


    ggInitScene();
    ggSetWidth(2);
    ggPushClipping(-200, -250, 400, 500);

    ggColor(19, 146, 240, 255);
    ggPartialCircleFilled(0, 0, loc_radius_pfd, 0, 180);

    ggColor(227, 124, 32, 255);
    ggPartialCircleFilled(0, 0, loc_radius_pfd, 180, 360);

    ggColor(255, 255, 255, 255);
    ggLine(250, 3 * loc_pitch,-250, 3 * loc_pitch);


    loc_x[0] = -250 + 250;
    loc_y[0] = 3 * loc_pitch + 3;
    loc_x[1] = -30 - loc_pitch/10;
    loc_y[1] = (float_t)-loc_radius_pfd;
    loc_x[2] = 30 + loc_pitch/10;
    loc_y[2] = (float_t)-loc_radius_pfd;

    ggColor(158, 86, 22, 255);
    ggPolygonStrip(loc_x, loc_y, 3);

    loc_x[0] = -250 + 250;
    loc_y[0] = 3 * loc_pitch - 2;
    loc_x[1] = -30 - loc_pitch/10;
    loc_y[1] = (float_t)loc_radius_pfd;
    loc_x[2] = 30 + loc_pitch/10;
    loc_y[2] = (float_t)loc_radius_pfd;

    ggColor(14, 11, 242, 255);
    ggPolygonStrip(loc_x, loc_y, 3);

    ggPopClipping();    
    ggDrawScene();

    return;
}


/*
    loc_x[1] = loc_x[0] + loc_radius_pfd * cosf((270-15) * M_PI / 180);
    loc_y[1] = loc_y[0] + loc_radius_pfd * sinf((270-15) * M_PI / 180);

    loc_x[2] = loc_x[0] + loc_radius_pfd * cosf((270+15) * M_PI / 180);
    loc_y[2] = loc_y[0] + loc_radius_pfd * sinf((270+15) * M_PI / 180);
   
    loc_length = sqrtf(0 + (loc_radius_pfd - loc_y[0])*(loc_radius_pfd - loc_y[0]));
    loc_kat_b = loc_length;
    loc_kat_a = loc_kat_b * tanf(15 * M_PI / 180);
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