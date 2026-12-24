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


#define K_MAX_PFD_ARC_VERTICIES 200

void draw_get_pfd_arc_verticies(float_t par_x, float_t par_y, float_t par_radius, float_t par_sweep_angle, float_t *par_top_x, float_t *par_top_y, float_t *par_bottom_x, float_t *par_bottom_y, uint32_t par_segments_number, uint32_t *par_verticies_number)
{
    float_t loc_angle, loc_angle_finish, loc_delta;
    uint32_t loc_i;

    /*start angle in radians*/
    loc_angle = (180.0 - par_sweep_angle) / 2.0;
    loc_angle_finish = loc_angle + par_sweep_angle;
    loc_angle = loc_angle * M_PI / 180.0;
    loc_angle_finish = loc_angle_finish * M_PI / 180.0;
    loc_delta = (par_sweep_angle / par_segments_number) * M_PI / 180.0;

    loc_i = 0;
    while(loc_angle < loc_angle_finish)
    {
        par_top_x[loc_i] = par_x + par_radius * cosf(loc_angle);
        par_top_y[loc_i] = par_y + par_radius * sinf(loc_angle);
        par_bottom_x[loc_i] = par_x + par_radius * cosf(2*M_PI - loc_angle);
        par_bottom_y[loc_i] = par_y + par_radius * sinf(2*M_PI - loc_angle);
        loc_angle = loc_angle + loc_delta;
        loc_i++;
    }

    *par_verticies_number = loc_i;
    return;
}

void draw_pfd_arc_cover_zone(float_t par_center_fan_x, float_t par_center_fan_y, float_t *par_x, float_t *par_y, uint32_t par_verticies_number)
{
    /*+3: center of fan, top/bottom left pointer, top/bottom right pointer */
    float_t loc_x[K_MAX_PFD_ARC_VERTICIES + 3]; 
    float_t loc_y[K_MAX_PFD_ARC_VERTICIES + 3];

    loc_x[0] = par_center_fan_x;
    loc_y[0] = par_center_fan_y;
    loc_x[1] = par_x[0];
    loc_y[1] = par_center_fan_y;
    memcpy(&loc_x[2], par_x, par_verticies_number * sizeof(float_t));
    memcpy(&loc_y[2], par_y, par_verticies_number * sizeof(float_t));
    loc_x[2 + par_verticies_number] = par_x[par_verticies_number - 1];
    loc_y[2 + par_verticies_number] = par_center_fan_y;

    ggPolygonFan(loc_x, loc_y, par_verticies_number + 3);


    return;
}

void draw_pfd_semi_sphere(float_t par_center_x, float_t par_center_y, float_t par_pitch, float_t par_radius_pfd, uint32_t par_up_down)
{
    if(par_up_down == 0)
    {
        ggPartialCircleFilled(par_center_x, par_center_y, par_radius_pfd, 0, 180);
        if(par_pitch < 0)
        {
            ggRectangleFilled(par_center_x - par_radius_pfd,
                        par_center_y, 
                        par_center_x + par_radius_pfd, 
                        par_center_y - par_pitch);
        }
        else
        {
            /*nothing to do*/
        }
    }
    else
    {
        ggPartialCircleFilled(par_center_x, par_center_y, par_radius_pfd, 180, 360);
        if(par_pitch > 0)
        {
            ggRectangleFilled(par_center_x - par_radius_pfd,
                        par_center_y, 
                        par_center_x + par_radius_pfd, 
                        par_center_y - par_pitch);
        }
        else
        {
            /*nothing to do*/
        }
    }

    return;
}

void draw_pfd()
{
    static float_t loc_pitch = -90.0;
    static float_t loc_roll = -45.0;
    int32_t loc_radius_pfd = 250;
    float_t loc_x[K_MAX_PFD_ARC_VERTICIES];
    float_t loc_y[K_MAX_PFD_ARC_VERTICIES];
    float_t loc_top_x[K_MAX_PFD_ARC_VERTICIES];
    float_t loc_top_y[K_MAX_PFD_ARC_VERTICIES];
    float_t loc_bottom_x[K_MAX_PFD_ARC_VERTICIES];
    float_t loc_bottom_y[K_MAX_PFD_ARC_VERTICIES];
    uint32_t loc_verticies_number = 0;

    float_t loc_length;
    float_t loc_kat_a;
    float_t loc_kat_b;
    static uint32_t loc_start = 1;

    draw_get_pfd_arc_verticies(0,0,loc_radius_pfd,110,loc_top_x,loc_top_y,loc_bottom_x,loc_bottom_y,120, &loc_verticies_number);

    ggInitScene();
    ggSetWidth(2);
    ggPushClipping(-200, -250, 400, 500);

    ggSetAbsoluteAngle(loc_roll);

    if(loc_pitch < 0)
    {
        ggColor(227, 124, 32, 255);    
        draw_pfd_semi_sphere(0,0,loc_pitch, (float_t)loc_radius_pfd, 1);    
        ggColor(19, 146, 240, 255);
        draw_pfd_semi_sphere(0,0,loc_pitch, (float_t)loc_radius_pfd, 0);    
    }
    else
    {
        ggColor(19, 146, 240, 255);
        draw_pfd_semi_sphere(0,0,loc_pitch, (float_t)loc_radius_pfd, 0);    
        ggColor(227, 124, 32, 255);    
        draw_pfd_semi_sphere(0,0,loc_pitch, (float_t)loc_radius_pfd, 1);    
    }
    ggColor(255, 255, 255, 255);
    ggLine(250, -loc_pitch,-250, -loc_pitch);

    loc_x[0] = -250 + 250;
    loc_y[0] = -loc_pitch;
    loc_x[1] = -30 - (-loc_pitch)/10;
    loc_y[1] = (float_t)-loc_radius_pfd;
    loc_x[2] = 30 + (-loc_pitch)/10;
    loc_y[2] = (float_t)-loc_radius_pfd;

    ggColor(158, 86, 22, 255);
    ggPolygonStrip(loc_x, loc_y, 3);

    loc_x[0] = -250 + 250;
    loc_y[0] = -loc_pitch;
    loc_x[1] = -30 - (-loc_pitch)/10;
    loc_y[1] = (float_t)loc_radius_pfd;
    loc_x[2] = 30 + (-loc_pitch)/10;
    loc_y[2] = (float_t)loc_radius_pfd;

    ggColor(14, 11, 242, 255);
    ggPolygonStrip(loc_x, loc_y, 3);

    ggSetAbsoluteAngle(0);


//    draw_get_pfd_arc_verticies(0,0,loc_radius_pfd,110,loc_top_x,loc_top_y,loc_bottom_x,loc_bottom_y,120, &loc_verticies_number);

    ggColor(255, 255, 255, 255);
    ggPolyline(loc_top_x, loc_top_y, loc_verticies_number);
    ggPolyline(loc_bottom_x, loc_bottom_y, loc_verticies_number);

    draw_pfd_arc_cover_zone(0, 500, loc_top_x, loc_top_y, loc_verticies_number);
    draw_pfd_arc_cover_zone(0, -500, loc_bottom_x, loc_bottom_y, loc_verticies_number);

    ggPopClipping();    
    ggDrawScene();

    if(loc_pitch < 70)
    {
        //loc_pitch++;
    }
    else
    {
       // loc_pitch = -50;
    }
/*
    if(loc_roll < 70)
    {
        loc_roll++;
    }
    else
    {
        loc_roll = -50;
    }    
    loc_roll++;*/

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