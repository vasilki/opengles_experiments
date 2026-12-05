#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include "types.h"
#include "gles2_loader.h"
#include <SDL.h>
#include <math.h>
#include "matrix.h"


#define K_MAX_VERTICIES 10000
#define K_MAX_INDICIES (2*K_MAX_VERTICIES)
#define K_MIN_CIRCLE_SEGMENTS 6
#define K_MAX_CIRCLE_SEGMENTS 256
#define K_MAX_CLIPPING_STACK_SIZE 32

typedef struct 
{
    float_t position[2]; //x,y
    float_t rotate_angle; //grad
    float_t scale[2]; //x,y
    float_t translate[2]; //x,y
    GLubyte color[4]; //rgba
}T_VERTEX;

typedef struct 
{
    float_t x;
    float_t y;
}T_PRIMITIVE_VERTEX;

typedef struct
{
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
}T_CLIPPING_RECTANGLE;

typedef struct
{
    T_CLIPPING_RECTANGLE rectangle[K_MAX_CLIPPING_STACK_SIZE];
    int32_t size;
}T_CLIPPING_STACK;



typedef struct
{
    T_CONTEXT global_context;
    float_t current_matrix[4]; //текущая матрица масштабирования, вращения
    float_t scale_vector[2]; //вектор масштабирования
    float_t translate_vector[2]; //вектор перемещения
    float_t rotate_angle;
    float_t NDC_matrix[9]; //матрица преобразования координат в нормализованные координаты устройства
    T_VERTEX verticies[K_MAX_VERTICIES]; //массив вершин
    uint16_t indicies[K_MAX_INDICIES]; //массив индексов вершин
    uint32_t verticies_number; //количество вершин
    uint32_t indicies_number; //количество вершин
    GLubyte color[4]; //rgba
    uint32_t line_width; //толщина линии
    T_CLIPPING_STACK clipping_stack; //стек прямоугольников отсечения
}T_GGLIB_CONTEXT;


static T_GGLIB_CONTEXT gg_context;

/*
 M — Model matrix — матрица модели: масштабирование, вращение и перемещение объекта.
 S — Scale: масштабирование.
 R — Rotation: вращение.
 T — Translation: перемещение.
 M = T*R*S

 V — View matrix — матрица вида (камера): положение и ориентация камеры. Не используется
 P — Projection matrix — матрица проекции, в нашем случае перевод координат в NDC.
 MVP — итоговая комбинированная матрица преобразования (combined transformation matrix, иногда MVP matrix) с учетом NDC.

 MVP = P*V*M

 вектор вершины умножается на матрицы справа: pNDC = MVP * p - координаты вершины в NDC; 
        p' = M * p - координаты вершины после масштабирования, вращения и перемещения.

 */


void ggDrawArrays();

static float_t ggGradToRad(float_t par_angle)
{
    return par_angle * 3.1415926f / 180.0f;
}

static float_t ggRadToGrad(float_t par_angle)
{
    return par_angle * 180.0f / 3.1415926f;
}

static float_t ggNormalizeAngle(float_t par_angle)
{
    while(par_angle < 0.0f)
    {
        par_angle += 360.0f;
    }
    while(par_angle >= 360.0f)
    {
        par_angle -= 360.0f;
    }
    
    return par_angle;
}

#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define MIN(a,b) ((a) < (b) ? (a) : (b))



static void ggAddVerticiesAndIndicies(T_VERTEX *par_vertex, uint32_t par_verticies_number, uint16_t *par_indicies, uint32_t par_indicies_number)
{
    uint32_t loc_verticies_base_number = gg_context.verticies_number;
    if(gg_context.verticies_number + par_verticies_number < K_MAX_VERTICIES)
    {
        memcpy(&gg_context.verticies[gg_context.verticies_number], par_vertex, sizeof(T_VERTEX) * par_verticies_number);
        gg_context.verticies_number += par_verticies_number;

        for(uint32_t i = 0; i < par_indicies_number; i++)
        {
            gg_context.indicies[gg_context.indicies_number + i] = par_indicies[i] + loc_verticies_base_number;
        }
        gg_context.indicies_number += par_indicies_number;

    }
    else
    {
        /*nothing to do*/
    }

    return;
}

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

    //SDL_GetWindowSize(gg_context.global_context.window, &loc_screensize[0], &loc_screensize[1]);

    p_glViewport(0, 0, gg_context.global_context.windowWidth, gg_context.global_context.windowHeight);

    p_glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    p_glClear(GL_COLOR_BUFFER_BIT);


    return;
}

void ggColor(GLubyte par_red, GLubyte par_green, GLubyte par_blue, GLubyte par_alpha)
{
    gg_context.color[0] = par_red;
    gg_context.color[1] = par_green;
    gg_context.color[2] = par_blue;
    gg_context.color[3] = par_alpha;

    return;
}

void ggSetWidth(uint32_t par_width)
{
    gg_context.line_width = par_width;
    return;
}


void ggSetRelativeOffset(float_t par_x, float_t par_y)
{
    gg_context.translate_vector[0] += par_x;
    gg_context.translate_vector[1] += par_y;

    return;
}

void ggSetAbsoluteOffset(float_t par_x, float_t par_y)
{
    gg_context.translate_vector[0] = par_x;
    gg_context.translate_vector[1] = par_y;
    
    return;
}

void ggSetRelativeAngle(float_t par_angle)
{
    gg_context.rotate_angle += par_angle;

    return;
}

void ggSetAbsoluteAngle(float_t par_angle)
{  
    gg_context.rotate_angle = par_angle;

    return;
}



void ggLine(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2)
{
    T_VERTEX loc_vertex[4];
    uint16_t loc_indicies[6] = {0,1,2,2,1,3};

    // Вычисляем вектор направления отрезка.
    float_t loc_dx = par_x2 - par_x1;
    float_t loc_dy = par_y2 - par_y1;

    float_t loc_length = sqrtf(loc_dx * loc_dx + loc_dy * loc_dy);

    if (loc_length < 1e-6f || gg_context.line_width <= 0.0f)
        return ;

    // Единичный перпендикуляр к отрезку.
    float_t loc_nx = -loc_dy / loc_length;
    float_t loc_ny =  loc_dx / loc_length;

    // Смещение на половину толщины.
    float_t loc_ox = loc_nx * gg_context.line_width * 0.5f;
    float_t loc_oy = loc_ny * gg_context.line_width * 0.5f;

    // Порядок вершин для GL_TRIANGLE_STRIP.
    loc_vertex[0].position[0] = par_x1 - loc_ox;  // P0
    loc_vertex[0].position[1] = par_y1 - loc_oy;
 
    loc_vertex[1].position[0] = par_x1 + loc_ox;  // P1
    loc_vertex[1].position[1] = par_y1 + loc_oy;

    loc_vertex[2].position[0] = par_x2 - loc_ox;  // P2
    loc_vertex[2].position[1] = par_y2 - loc_oy;

    loc_vertex[3].position[0] = par_x2 + loc_ox;  // P3
    loc_vertex[3].position[1] = par_y2 + loc_oy;

    for(int32_t loc_i = 0; loc_i < sizeof(loc_vertex)/sizeof(loc_vertex[0]); loc_i++)
    {
        loc_vertex[loc_i].rotate_angle = gg_context.rotate_angle;
        loc_vertex[loc_i].scale[0] = gg_context.scale_vector[0];
        loc_vertex[loc_i].scale[1] = gg_context.scale_vector[1];
        loc_vertex[loc_i].translate[0] = gg_context.translate_vector[0];
        loc_vertex[loc_i].translate[1] = gg_context.translate_vector[1];
        memcpy(&loc_vertex[loc_i].color[0], &gg_context.color[0], sizeof(gg_context.color));
    }

    ggAddVerticiesAndIndicies(loc_vertex, sizeof(loc_vertex)/sizeof(loc_vertex[0]), loc_indicies, sizeof(loc_indicies)/sizeof(loc_indicies[0]));    
   
    return ;
}

void ggRectangle(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2)
{
    float_t loc_half_width = gg_context.line_width * 0.5f; //pseudo miter

    ggLine(par_x1 - loc_half_width, par_y1, par_x2 + loc_half_width, par_y1);
    ggLine(par_x2, par_y1 - loc_half_width, par_x2, par_y2 + loc_half_width);
    ggLine(par_x2 + loc_half_width, par_y2, par_x1 - loc_half_width, par_y2);
    ggLine(par_x1, par_y2 + loc_half_width, par_x1, par_y1 - loc_half_width);
    
    return ;
}


// par_radius - радиус в пикселях
// par_accuracy - желаемая точность в пикселях (например, 1.0)
static int32_t ggCalculateCircleSegments(float_t par_radius, float_t par_accuracy) {
    uint32_t loc_segments_number = 6;
    
    // Защита от деления на ноль и микро-объектов
    if ((par_radius <= 0.1f) || (par_radius < par_accuracy)) {
        return loc_segments_number;
    }
    else
    {
        /*nothin to do*/
    }

    /*
        Расстояние до хорды H = R * cos(tetta/2), где theta - угол между радиусами, проведенными к концам хорды.
        Нас интересует минимизация расстояния от дуги до хорды.
        Расстояние от центра до дуги равно R, а до хорды H. Разница S (par_accuracy) между ними и есть максимальное отклонение дуги от хорды.
        S = R - H = R - R * cos(tetta/2) = R * (1 - cos(tetta/2))
        Полный радиус круга 2pi. Угол одного сегмента равен 2pi/N, где N - количество сегментов. Тогда tetta = 2pi/N.
        Тогда S = R * (1 - cos(pi/N))
        отсюда cos(pi/N) = 1 - S/R
        pi/N = acos(1 - S/R)
        N = pi / acos(1 - S/R)
    */

    float_t loc_temp = 1.0f - par_accuracy / par_radius;

    if((loc_temp <= 1.02f) && (loc_temp >= 0.98f)) 
    {
        loc_segments_number = K_MAX_CIRCLE_SEGMENTS;
    }
    else
    {
        loc_temp = 3.1415926f / acosf(loc_temp);
        loc_segments_number = (uint32_t)round(loc_temp);
        // Ограничиваем диапазон
        if (loc_segments_number < K_MIN_CIRCLE_SEGMENTS) loc_segments_number = K_MIN_CIRCLE_SEGMENTS;
        if (loc_segments_number > K_MAX_CIRCLE_SEGMENTS) loc_segments_number = K_MAX_CIRCLE_SEGMENTS;
    }

    return loc_segments_number;
}

void ggCircle(float_t par_x, float_t par_y, float_t par_radius)
{
    uint32_t loc_segments_number;
    float_t loc_x;
    float_t loc_y;
    float_t loc_angle;

    loc_segments_number = ggCalculateCircleSegments(par_radius, 1.0f);

    loc_angle = 2.0f * 3.1415926f / loc_segments_number;

    for(uint32_t i = 0; i < loc_segments_number; i++)
    {
        loc_x = par_x + par_radius * cosf(loc_angle * i);
        loc_y = par_y + par_radius * sinf(loc_angle * i);

        if(i > 0)
        {
            ggLine(loc_x, loc_y, par_x + par_radius * cosf(loc_angle * (i - 1)), par_y + par_radius * sinf(loc_angle * (i - 1)));
        }
        else
        {
            /*nothing to do*/
        }
    }
    ggLine(par_x + par_radius, par_y, loc_x, loc_y);

    return;
}

void ggArc(float_t par_x, float_t par_y, float_t par_radius, float_t par_start_angle, float_t par_end_angle)
{
    uint32_t loc_segments_number;
    float_t loc_x;
    float_t loc_y;
    float_t loc_angle;
    
    if((par_end_angle >= 360.0f)&& (par_end_angle <= -360.0f))
    {
        ggCircle(par_x, par_y, par_radius);
    }
    else
    {
        loc_angle = ggNormalizeAngle(par_start_angle);
        loc_angle = fabs(par_end_angle - loc_angle);
        loc_angle = ggGradToRad(loc_angle);
   
        loc_segments_number = ggCalculateCircleSegments(par_radius, 1.0f);

        loc_angle = loc_angle / loc_segments_number;

        for(uint32_t i = 0; i < loc_segments_number + 1; i++)
        {
            loc_x = par_x + par_radius * cosf(loc_angle * i);
            loc_y = par_y + par_radius * sinf(loc_angle * i);

            if(i > 0)
            {
                ggLine(loc_x, loc_y, par_x + par_radius * cosf(loc_angle * (i - 1)), par_y + par_radius * sinf(loc_angle * (i - 1)));
            }
            else
            {
                /*nothing to do*/
            }
        }
    }

    return;
}

void ggPartialCircle(float_t par_x, float_t par_y, float_t par_radius, float_t par_start_angle, float_t par_end_angle)
{
    float_t loc_angle;

    if((par_end_angle < 360.0f)&& (par_end_angle > -360.0f))
    {
        float_t loc_radius = par_radius + gg_context.line_width * 0.5f; //pseudo miter
        ggArc(par_x, par_y, par_radius, par_start_angle, par_end_angle);
        loc_angle = ggGradToRad(ggNormalizeAngle(par_start_angle));
        ggLine(par_x, par_y, par_x + loc_radius * cosf(loc_angle), par_y + loc_radius * sinf(loc_angle));
        loc_angle = ggGradToRad(ggNormalizeAngle(par_end_angle));
        ggLine(par_x, par_y, par_x + loc_radius * cosf(loc_angle), par_y + loc_radius * sinf(loc_angle));
    }
    else
    {
        /*nothing to do*/
    }

    return;
}



void ggRing(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius)
{
    float_t loc_angle;

    ggCircle(par_x, par_y, par_outer_radius);
    ggCircle(par_x, par_y, par_inner_radius);

    return;
}

void ggPartialRing(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius, float_t par_start_angle, float_t par_end_angle)
{
    float_t loc_angle;

    if((par_end_angle < 360.0f)&& (par_end_angle > -360.0f))
    {
        float_t loc_inner_radius = par_inner_radius - gg_context.line_width * 0.5f; //pseudo miter
        float_t loc_outer_radius = par_outer_radius + gg_context.line_width * 0.5f; //pseudo miter
        ggArc(par_x, par_y, par_inner_radius, par_start_angle, par_end_angle);
        ggArc(par_x, par_y, par_outer_radius, par_start_angle, par_end_angle);

        loc_angle = ggGradToRad(ggNormalizeAngle(par_start_angle));
        ggLine(par_x + loc_outer_radius * cosf(loc_angle), 
                par_y + loc_outer_radius * sinf(loc_angle), 
                par_x + loc_inner_radius * cosf(loc_angle), 
                par_y + loc_inner_radius * sinf(loc_angle));
        loc_angle = ggGradToRad(ggNormalizeAngle(par_end_angle));
        ggLine(par_x + loc_outer_radius * cosf(loc_angle), 
                par_y + loc_outer_radius * sinf(loc_angle), 
                par_x + loc_inner_radius * cosf(loc_angle), 
                par_y + loc_inner_radius * sinf(loc_angle));
    }
    else
    {
        /*nothing to do*/
    }

    return;
}



void ggPolyline(float_t *par_x, float_t *par_y, uint32_t par_number)
{
    for(uint32_t loc_i = 0; loc_i < par_number - 1; loc_i++)
    {
        ggLine(par_x[loc_i], par_y[loc_i], par_x[loc_i + 1], par_y[loc_i + 1]);
    }
    
    return;
}



void ggPolygonFan(float_t *par_x, float_t *par_y, uint32_t par_number)
{
    T_VERTEX loc_vertex;
    uint16_t loc_indicies[3];
    uint32_t loc_count = 0;

    loc_indicies[0] = (uint16_t)gg_context.verticies_number;
    loc_indicies[1] = loc_indicies[0] + 1;
    loc_indicies[2] = loc_indicies[1] + 1;

    loc_vertex.rotate_angle = gg_context.rotate_angle;
    loc_vertex.scale[0] = gg_context.scale_vector[0];
    loc_vertex.scale[1] = gg_context.scale_vector[1];
    loc_vertex.translate[0] = gg_context.translate_vector[0];
    loc_vertex.translate[1] = gg_context.translate_vector[1];
    memcpy(&loc_vertex.color[0], &gg_context.color[0], sizeof(gg_context.color));

    while(loc_count < par_number)
    {    
        loc_vertex.position[0] = par_x[loc_count];
        loc_vertex.position[1] = par_y[loc_count];

        if(gg_context.verticies_number + par_number < K_MAX_VERTICIES)
        {
            memcpy(&gg_context.verticies[gg_context.verticies_number], &loc_vertex, sizeof(loc_vertex));
            gg_context.verticies_number++;
            if(loc_count < 3)
            {
                gg_context.indicies[gg_context.indicies_number] = loc_indicies[loc_count % 3];
                gg_context.indicies_number++;
            }
            else
            {
                gg_context.indicies[gg_context.indicies_number] = loc_indicies[0];
                gg_context.indicies_number++;
                gg_context.indicies[gg_context.indicies_number] = loc_indicies[1];
                gg_context.indicies_number++;
                gg_context.indicies[gg_context.indicies_number] = loc_indicies[2];
                gg_context.indicies_number++;
            }
        }
        else
        {
            /*nothing to do*/
        }
        loc_count++;

        if(loc_count >= 3)
        {
            loc_indicies[1]++;
            loc_indicies[2]++;
        }
        else
        {
            /*nothing to do*/
        }
    }

    return;
}

void ggPolygonStrip(float_t *par_x, float_t *par_y, uint32_t par_number)
{
    T_VERTEX loc_vertex;
    uint16_t loc_indicies[3];
    uint32_t loc_count = 0;

    loc_indicies[0] = (uint16_t)gg_context.verticies_number;
    loc_indicies[1] = loc_indicies[0] + 1;
    loc_indicies[2] = loc_indicies[1] + 1;

    loc_vertex.rotate_angle = gg_context.rotate_angle;
    loc_vertex.scale[0] = gg_context.scale_vector[0];
    loc_vertex.scale[1] = gg_context.scale_vector[1];
    loc_vertex.translate[0] = gg_context.translate_vector[0];
    loc_vertex.translate[1] = gg_context.translate_vector[1];
    memcpy(&loc_vertex.color[0], &gg_context.color[0], sizeof(gg_context.color));

    while(loc_count < par_number)
    {    
        loc_vertex.position[0] = par_x[loc_count];
        loc_vertex.position[1] = par_y[loc_count];

        if(gg_context.verticies_number + par_number < K_MAX_VERTICIES)
        {
            memcpy(&gg_context.verticies[gg_context.verticies_number], &loc_vertex, sizeof(loc_vertex));
            gg_context.verticies_number++;
            if(loc_count < 3)
            {
                gg_context.indicies[gg_context.indicies_number] = loc_indicies[loc_count % 3];
                gg_context.indicies_number++;
            }
            else
            {
                loc_indicies[0] = loc_indicies[1];
                loc_indicies[1] = loc_indicies[2];
                loc_indicies[2]++;
                gg_context.indicies[gg_context.indicies_number] = loc_indicies[0];
                gg_context.indicies_number++;
                gg_context.indicies[gg_context.indicies_number] = loc_indicies[1];
                gg_context.indicies_number++;
                gg_context.indicies[gg_context.indicies_number] = loc_indicies[2];
                gg_context.indicies_number++;
            }
        }
        else
        {
            /*nothing to do*/
        }
        loc_count++;
    }

    return;
}

void ggCircleFilled(float_t par_x, float_t par_y, float_t par_radius)
{
    uint32_t loc_segments_number;
    static float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    static float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_angle;
    uint32_t i;

    loc_segments_number = ggCalculateCircleSegments(par_radius, 1.0f);

    loc_angle = 2.0f * 3.1415926f / loc_segments_number;

    loc_x[0] = par_x;
    loc_y[0] = par_y;
    for(i = 0; i < loc_segments_number; i++)
    {
        loc_x[i + 1] = par_x + par_radius * cosf(loc_angle * i);
        loc_y[i + 1] = par_y + par_radius * sinf(loc_angle * i);
    }
    loc_x[i] = par_x + par_radius;
    loc_y[i] = par_y;

    ggPolygonFan(loc_x, loc_y, loc_segments_number + 1);

    return;
}

void ggPartialCircleFilled(float_t par_x, float_t par_y, float_t par_radius, float_t par_start_angle, float_t par_end_angle)
{
    uint32_t loc_segments_number;
    static float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    static float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];    
    float_t loc_angle;
    uint32_t i;
    
    if((par_end_angle >= 360.0f)&& (par_end_angle <= -360.0f))
    {
        ggCircleFilled(par_x, par_y, par_radius);
    }
    else
    {
        loc_angle = ggNormalizeAngle(par_start_angle);
        loc_angle = fabs(par_end_angle - loc_angle);
        loc_angle = ggGradToRad(loc_angle);
        loc_segments_number = ggCalculateCircleSegments(par_radius, 1.0f);
        loc_angle = loc_angle / loc_segments_number;

        loc_x[0] = par_x;
        loc_y[0] = par_y;
        for(i = 0; i < loc_segments_number; i++)
        {
            loc_x[i + 1] = par_x + par_radius * cosf(loc_angle * i);
            loc_y[i + 1] = par_y + par_radius * sinf(loc_angle * i);
        }
        loc_x[i] = par_x + par_radius;
        loc_y[i] = par_y;

        ggPolygonFan(loc_x, loc_y, loc_segments_number + 1);
    }

    return;
}

void ggRingFilled(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius)
{
    uint32_t loc_segments_number;
    static float_t loc_x[2 * (K_MAX_CIRCLE_SEGMENTS + 2)];
    static float_t loc_y[2 * (K_MAX_CIRCLE_SEGMENTS + 2)];
    float_t loc_angle;
    uint32_t i,j;

    loc_segments_number = ggCalculateCircleSegments(par_outer_radius, 1.0f);

    loc_angle = 2.0f * 3.1415926f / loc_segments_number;

    i = 0;
    j = 0;
    while(i < loc_segments_number + 1) /* +1 for finished segment */
    {
        if(j % 2 != 0)
        {
            loc_x[j] = par_x + par_inner_radius * cosf(loc_angle * i);
            loc_y[j] = par_y + par_inner_radius * sinf(loc_angle * i);
            i++;
        }
        else
        {
            loc_x[j] = par_x + par_outer_radius * cosf(loc_angle * i);
            loc_y[j] = par_y + par_outer_radius * sinf(loc_angle * i);
        }
        j++;
    }

    ggPolygonStrip(loc_x, loc_y, j);

    return;
}


void ggPartialRingFilled(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius, float_t par_start_angle, float_t par_end_angle)
{
    float_t loc_angle;
    uint32_t loc_segments_number;
    static float_t loc_x[2 * (K_MAX_CIRCLE_SEGMENTS + 2)];
    static float_t loc_y[2 * (K_MAX_CIRCLE_SEGMENTS + 2)];
    uint32_t i,j;


    if((par_end_angle >= 360.0f)&& (par_end_angle <= -360.0f))
    {
        ggRingFilled(par_x, par_y, par_inner_radius, par_outer_radius);
    }
    else
    {
        loc_angle = ggNormalizeAngle(par_start_angle);
        loc_angle = fabs(par_end_angle - loc_angle);
        loc_angle = ggGradToRad(loc_angle);
        loc_segments_number = ggCalculateCircleSegments(par_outer_radius, 1.0f);
        loc_angle = loc_angle / loc_segments_number;

        i = 0;
        j = 0;
        while(i < loc_segments_number + 1) /* +1 for finished segment */
        {
            if(j % 2 != 0)
            {
                loc_x[j] = par_x + par_inner_radius * cosf(loc_angle * i);
                loc_y[j] = par_y + par_inner_radius * sinf(loc_angle * i);
                i++;
            }
            else
            {
                loc_x[j] = par_x + par_outer_radius * cosf(loc_angle * i);
                loc_y[j] = par_y + par_outer_radius * sinf(loc_angle * i);
            }
            j++;
        }
        ggPolygonStrip(loc_x, loc_y, j);
    }

    return;
}

void ggEllipse(float_t par_x, float_t par_y, float_t par_semi_a, float_t par_semi_b)
{
    uint32_t loc_segments_number;
    float_t loc_angle;

    loc_segments_number = ggCalculateCircleSegments((par_semi_a > par_semi_b) ? (2.0 *par_semi_a) : (2.0 * par_semi_b), 1.0f);

    loc_angle = 2.0f * 3.1415926f / loc_segments_number;

    for(uint32_t i = 1; i < loc_segments_number + 1; i++)
    {
        ggLine(par_x + par_semi_a * cosf(loc_angle * (i - 1)), 
               par_y + par_semi_b * sinf(loc_angle * (i - 1)),
               par_x + par_semi_a * cosf(loc_angle * i), 
               par_y + par_semi_b * sinf(loc_angle * i));
    }

    return;
}


void ggEllipseFilled(float_t par_x, float_t par_y, float_t par_semi_a, float_t par_semi_b)
{
    uint32_t loc_segments_number;
    static float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    static float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_angle;
    uint32_t i;

    loc_segments_number = ggCalculateCircleSegments((par_semi_a > par_semi_b) ? (2.0 *par_semi_a) : (2.0 * par_semi_b), 1.0f);

    loc_angle = 2.0f * 3.1415926f / loc_segments_number;

    loc_x[0] = par_x;
    loc_y[0] = par_y;
    for(i = 0; i < loc_segments_number; i++)
    {
        loc_x[i + 1] = par_x + par_semi_a * cosf(loc_angle * i);
        loc_y[i + 1] = par_y + par_semi_b * sinf(loc_angle * i);
    }
    loc_x[i] = par_x + par_semi_a;
    loc_y[i] = par_y;

    ggPolygonFan(loc_x, loc_y, loc_segments_number + 1);


    return;
}


void ggRectangleFilled(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2)
{
    float_t loc_x[4] = {par_x1, par_x1, par_x2, par_x2};
    float_t loc_y[4] = {par_y1, par_y2, par_y2, par_y1};
    
    ggPolygonFan(loc_x, loc_y, 4);


    return;
}

static T_CLIPPING_RECTANGLE ggClippingRectangleIntersection(T_CLIPPING_RECTANGLE par_rect1, T_CLIPPING_RECTANGLE par_rect2)
{
    T_CLIPPING_RECTANGLE loc_rect;
    int32_t loc_x1,loc_x2,loc_y1,loc_y2;

    loc_x1 = MAX(par_rect1.x, par_rect2.x);
    loc_y1 = MAX(par_rect1.y, par_rect2.y);
    loc_x2 = MIN(par_rect1.x + par_rect1.width, par_rect2.x + par_rect2.width);
    loc_y2 = MIN(par_rect1.y + par_rect1.height, par_rect2.y + par_rect2.height);

    loc_rect.x = loc_x1;
    loc_rect.y = loc_y1;
    loc_rect.width = (loc_x2 > loc_x1) ? (loc_x2 - loc_x1) : 0;
    loc_rect.height = (loc_y2 > loc_y1) ? (loc_y2 - loc_y1) : 0;

    return loc_rect;
}

static T_CLIPPING_RECTANGLE ggGetClippingRectangleForScissor(T_CLIPPING_RECTANGLE par_rect)
{
    T_CLIPPING_RECTANGLE loc_rect = par_rect;
    switch(gg_context.global_context.windowOrigin)
    {
        case K_WINDOW_ORIGIN_TOP_LEFT:
            loc_rect.y = gg_context.global_context.windowHeight - (loc_rect.y + loc_rect.height);
        break;
        case K_WINDOW_ORIGIN_BOTTOM_LEFT:
            /*nothing to do */
        break;
        case K_WINDOW_ORIGIN_CENTER:
        default:
            loc_rect.x += gg_context.global_context.windowWidth / 2;
            loc_rect.y += gg_context.global_context.windowHeight / 2;

        break;
    }    

    return loc_rect;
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
        ggDrawArrays();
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
            ggDrawArrays();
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
    ggDrawArrays();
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


void ggDrawArrays()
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

