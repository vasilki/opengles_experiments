
#include "private.h"
#include <stdio.h>
#include <math.h>


T_GGLIB_CONTEXT gg_context;

void ggAddVerticiesAndIndicies(T_VERTEX *par_vertex, uint32_t par_verticies_number, uint16_t *par_indicies, uint32_t par_indicies_number)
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

float_t ggGradToRad(float_t par_angle)
{
    return par_angle * 3.1415926f / 180.0f;
}

float_t ggRadToGrad(float_t par_angle)
{
    return par_angle * 180.0f / 3.1415926f;
}

float_t ggNormalizeAngle(float_t par_angle)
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


// par_radius - радиус в пикселях
// par_accuracy - желаемая точность в пикселях (например, 1.0)
int32_t ggCalculateCircleSegments(float_t par_radius, float_t par_accuracy) {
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


T_CLIPPING_RECTANGLE ggClippingRectangleIntersection(T_CLIPPING_RECTANGLE par_rect1, T_CLIPPING_RECTANGLE par_rect2)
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

T_CLIPPING_RECTANGLE ggGetClippingRectangleForScissor(T_CLIPPING_RECTANGLE par_rect)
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

void ggLineBase(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2)
{
    T_VERTEX loc_vertex[4];
    uint16_t loc_indicies[6] = {0,1,2,2,1,3};

    // Вычисляем вектор направления отрезка.
    float_t loc_dx = par_x2 - par_x1;
    float_t loc_dy = par_y2 - par_y1;

    float_t loc_length = sqrtf(loc_dx * loc_dx + loc_dy * loc_dy);

    if (loc_length < 1e-6f || gg_context.line_width <= 0.0f)
    {
        return ;
    }
    else
    {
        /*nothing to do*/
    }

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



uint32_t ggGetNumberOfConsecutiveBits(uint32_t par_value, uint32_t par_start_bit, uint32_t par_max_bits)
{
    uint32_t loc_count = 0;
    uint32_t loc_bits_number = 0;
    uint32_t loc_value = 1;

    while((loc_count < par_max_bits) && (loc_value != 0))
    {
        loc_value = par_value & (1 << (par_start_bit + loc_count));
        if(loc_value != 0)
        {
            loc_bits_number++;
        }
        else
        {
            /*nothing to do*/
        }

        loc_count++;
    }

    return loc_bits_number;
}
/*
uint32_t ggGetNumberOfCurrentBit(uint32_t par_length, uint32_t par_pixels_per_bit, uint32_t par_max_bits)
{
    uint32_t loc_value;

    loc_value = par_length % (par_pixels_per_bit * par_max_bits);
    loc_value = loc_value / par_pixels_per_bit;

    return loc_value;
}
*/

uint32_t ggGetBitPattern(uint32_t par_dash_length, uint32_t par_gap_length, uint32_t par_max_bits)
{
    uint32_t loc_value;
    uint32_t loc_pixels_per_bit;

    if(par_dash_length == 0 || par_gap_length == 0 || par_max_bits == 0 || par_max_bits > 32)
    {
        loc_value = 0xFFFFFFFF;
    }
    else
    {
        loc_value = 0;
        loc_pixels_per_bit = (par_dash_length + par_gap_length) / par_max_bits;
        for(uint32_t loc_i = 0; loc_i < par_dash_length / loc_pixels_per_bit; loc_i++)
        {
            loc_value = loc_value | (1 << loc_i);
        }
    }

    return loc_value;
}




