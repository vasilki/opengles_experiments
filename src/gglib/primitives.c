#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include "private.h"
#include <math.h>


void ggPolyline(float_t *par_x, float_t *par_y, uint32_t par_segments_number);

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

void ggSetStipple(uint32_t par_dash_length, uint32_t par_gap_length)
{
    gg_context.stipple_pattern.dash_lenght = par_dash_length;
    gg_context.stipple_pattern.gap_lenght = par_gap_length;
    gg_context.stipple_pattern.bit_pattern = 0x0000;
    gg_context.stipple_pattern.pixels_per_bit = 0;

    return;
}

void ggSetStippleBitPattern(uint16_t par_bit_pattern, uint32_t par_pixels_per_bit)
{
    gg_context.stipple_pattern.bit_pattern = par_bit_pattern;
    gg_context.stipple_pattern.pixels_per_bit = par_pixels_per_bit;
    gg_context.stipple_pattern.dash_lenght = 0;
    gg_context.stipple_pattern.gap_lenght = 0;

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


void ggDashedLine(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2,
                  float_t par_dash_length, float_t par_gap_length)
{
    float_t loc_dx;
    float_t loc_dy;
    float_t loc_length;
    float_t loc_unit_x;
    float_t loc_unit_y;
    float_t loc_position;    
    float_t loc_dash_end;
    float_t loc_x1;
    float_t loc_y1;
    float_t loc_x2;
    float_t loc_y2;

    loc_dx = par_x2 - par_x1;
    loc_dy = par_y2 - par_y1;
    loc_length = sqrtf(loc_dx * loc_dx + loc_dy * loc_dy);

    if (loc_length < 1e-6f)
    {
        /*length is too small*/
        return;
    }
    else
    {
        /*nothing to do*/
    }

    if ((par_dash_length <= 0.0f) || (par_gap_length <= 0.0f))
    {
        /*pattern is invalid, so draw straight line*/
        ggLineBase(par_x1, par_y1, par_x2, par_y2);
        return;
    }
    else
    {
        /*nothing to do*/
    }

    /*calculate unit vector */
    loc_unit_x = loc_dx / loc_length;
    loc_unit_y = loc_dy / loc_length;
    loc_position = 0.0f;

    while (loc_position < loc_length)
    {
        loc_dash_end = loc_position + par_dash_length;
        if (loc_dash_end > loc_length)
        {
            loc_dash_end = loc_length;
        }
        else
        {
            /*nothing to do*/
        }

        loc_x1 = par_x1 + loc_unit_x * loc_position;
        loc_y1 = par_y1 + loc_unit_y * loc_position;
        loc_x2 = par_x1 + loc_unit_x * loc_dash_end;
        loc_y2 = par_y1 + loc_unit_y * loc_dash_end;

        ggLineBase(loc_x1, loc_y1, loc_x2, loc_y2);
        loc_position = loc_dash_end + par_gap_length;
    }

    return;
}

uint32_t ggDashedLineByBitPattern(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2,
                  uint16_t par_bitpattern, uint32_t par_pixels_per_bit, uint32_t par_start_bit)
{
    float_t loc_dx;
    float_t loc_dy;
    float_t loc_length;
    float_t loc_unit_x;
    float_t loc_unit_y;
    float_t loc_position;    
    float_t loc_dash_end;
    float_t loc_x1;
    float_t loc_y1;
    float_t loc_x2;
    float_t loc_y2;
    uint32_t loc_bit_number;

    loc_dx = par_x2 - par_x1;
    loc_dy = par_y2 - par_y1;
    loc_length = sqrtf(loc_dx * loc_dx + loc_dy * loc_dy);

    if (loc_length < 1e-6f)
    {
        /*length is too small*/
        return 0;
    }
    else
    {
        /*nothing to do*/
    }

    if ((par_bitpattern == 0) || (par_bitpattern == K_MAX_STIPPLE_BIT_PATTERN) || (par_start_bit >= sizeof(par_bitpattern) * 8))
    {
        /*pattern is invalid, so draw straight line*/
        ggLineBase(par_x1, par_y1, par_x2, par_y2);
        return 0;
    }
    else
    {
        /*nothing to do*/
    }

    /*calculate unit vector */
    loc_unit_x = loc_dx / loc_length;
    loc_unit_y = loc_dy / loc_length;
    loc_position = 0.0f;
    loc_bit_number = par_start_bit;

    while (loc_position < loc_length)
    {
        loc_bit_number = loc_bit_number % (sizeof(par_bitpattern) * 8);

        if(par_bitpattern & (1 << loc_bit_number))
        {
            loc_dash_end = loc_position + par_pixels_per_bit;
            if (loc_dash_end > loc_length)
            {
                loc_dash_end = loc_length;
            }
            else
            {
                /*nothing to do*/
            }

            loc_x1 = par_x1 + loc_unit_x * loc_position;
            loc_y1 = par_y1 + loc_unit_y * loc_position;
            loc_x2 = par_x1 + loc_unit_x * loc_dash_end;
            loc_y2 = par_y1 + loc_unit_y * loc_dash_end;

            ggLineBase(loc_x1, loc_y1, loc_x2, loc_y2);
            loc_position = loc_dash_end;
        }
        else
        {
            loc_position += par_pixels_per_bit;
        }
        loc_bit_number++;
    }

    return loc_bit_number = loc_bit_number % (sizeof(par_bitpattern) * 8);;
}


void ggLine(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2)
{
    if(gg_context.stipple_pattern.dash_lenght > 0 && gg_context.stipple_pattern.gap_lenght > 0)
    {
        ggDashedLine(par_x1, par_y1, par_x2, par_y2, gg_context.stipple_pattern.dash_lenght, gg_context.stipple_pattern.gap_lenght);
    }
    else if(gg_context.stipple_pattern.bit_pattern > 0 && gg_context.stipple_pattern.pixels_per_bit > 0)
    {
        ggDashedLineByBitPattern(par_x1, par_y1, par_x2, par_y2, gg_context.stipple_pattern.bit_pattern, gg_context.stipple_pattern.pixels_per_bit, 0);
    }
    else
    {
        ggLineBase(par_x1, par_y1, par_x2, par_y2);
    }


    return ;
}


void ggRectangle(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2)
{
    float_t loc_half_width = gg_context.line_width * 0.5f; //pseudo miter
    uint32_t loc_bit_number = 0;
    uint32_t loc_bit_pattern;

    /*Draw a rectanagle as a series of dashed lines because there is a pseudo miter and baseline cannot accomulate dash intervals*/
    if(gg_context.stipple_pattern.dash_lenght > 0 && gg_context.stipple_pattern.gap_lenght > 0)
    {
        loc_bit_pattern = ggGetBitPattern(gg_context.stipple_pattern.dash_lenght, gg_context.stipple_pattern.gap_lenght, 16);
        /*using dash_length as pixels_per_bit*/
        loc_bit_number = ggDashedLineByBitPattern(par_x1, par_y1, par_x2 + loc_half_width, par_y1, loc_bit_pattern, gg_context.stipple_pattern.dash_lenght, loc_bit_number);
        loc_bit_number = ggDashedLineByBitPattern(par_x2, par_y1, par_x2, par_y2 + loc_half_width, loc_bit_pattern, gg_context.stipple_pattern.dash_lenght, loc_bit_number);
        loc_bit_number = ggDashedLineByBitPattern(par_x2, par_y2, par_x1 - loc_half_width, par_y2, loc_bit_pattern, gg_context.stipple_pattern.dash_lenght, loc_bit_number);
        loc_bit_number = ggDashedLineByBitPattern(par_x1, par_y2, par_x1, par_y1 - loc_half_width, loc_bit_pattern, gg_context.stipple_pattern.dash_lenght, loc_bit_number);
    }
    else if(gg_context.stipple_pattern.bit_pattern > 0 && gg_context.stipple_pattern.pixels_per_bit > 0)
    {
        loc_bit_number = ggDashedLineByBitPattern(par_x1, par_y1, par_x2 + loc_half_width, par_y1, gg_context.stipple_pattern.bit_pattern, gg_context.stipple_pattern.pixels_per_bit, loc_bit_number);
        loc_bit_number = ggDashedLineByBitPattern(par_x2, par_y1, par_x2, par_y2 + loc_half_width, gg_context.stipple_pattern.bit_pattern, gg_context.stipple_pattern.pixels_per_bit, loc_bit_number);
        loc_bit_number = ggDashedLineByBitPattern(par_x2, par_y2, par_x1 - loc_half_width, par_y2, gg_context.stipple_pattern.bit_pattern, gg_context.stipple_pattern.pixels_per_bit, loc_bit_number);
        loc_bit_number = ggDashedLineByBitPattern(par_x1, par_y2, par_x1, par_y1 - loc_half_width, gg_context.stipple_pattern.bit_pattern, gg_context.stipple_pattern.pixels_per_bit, loc_bit_number);
    }
    else
    {
        ggLine(par_x1, par_y1, par_x2 + loc_half_width, par_y1);
        ggLine(par_x2, par_y1, par_x2, par_y2 + loc_half_width);
        ggLine(par_x2, par_y2, par_x1 - loc_half_width, par_y2);
        ggLine(par_x1, par_y2, par_x1, par_y1 - loc_half_width);
    }

    return ;
}


void ggCircle(float_t par_x, float_t par_y, float_t par_radius)
{
    uint32_t loc_segments_number;
    uint32_t loc_i;
    float_t loc_angle;
    float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];    

    loc_segments_number = ggCalculateCircleSegments(par_radius, 1.0f);

    loc_angle = 2.0f * 3.1415926f / loc_segments_number;

    for(loc_i = 0; loc_i < loc_segments_number; loc_i++)
    {
        loc_x[loc_i] = par_x + par_radius * cosf(loc_angle * loc_i);
        loc_y[loc_i] = par_y + par_radius * sinf(loc_angle * loc_i);
    }
    loc_x[loc_i] = loc_x[0];
    loc_y[loc_i] = loc_y[0];
    loc_i++;

    ggPolyline(loc_x, loc_y, loc_i);

    return;
}

void ggArc(float_t par_x, float_t par_y, float_t par_radius, float_t par_start_angle, float_t par_end_angle)
{
    uint32_t loc_segments_number;
    float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_angle;
    uint32_t loc_i;

    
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

        for(loc_i = 0; loc_i < loc_segments_number + 1; loc_i++)
        {
            loc_x[loc_i] = par_x + par_radius * cosf(loc_angle * loc_i);
            loc_y[loc_i] = par_y + par_radius * sinf(loc_angle * loc_i);
        }
        ggPolyline(loc_x, loc_y, loc_i);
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

void ggDashedPolylineByPattern(float_t *par_x, float_t *par_y, uint32_t par_number, uint16_t par_bitpattern, uint32_t par_pixels_per_bit)
{
    uint32_t loc_bit_number = 0;
 
    for(uint32_t loc_i = 0; loc_i < par_number - 1; loc_i++)
    {
        loc_bit_number = ggDashedLineByBitPattern(par_x[loc_i], par_y[loc_i], par_x[loc_i + 1], par_y[loc_i + 1], par_bitpattern, par_pixels_per_bit, loc_bit_number);
    }
    
    return;
}


void ggPolyline(float_t *par_x, float_t *par_y, uint32_t par_number)
{
    uint32_t loc_bit_pattern;

    if(gg_context.stipple_pattern.dash_lenght > 0 && gg_context.stipple_pattern.gap_lenght > 0)
    {
        loc_bit_pattern = ggGetBitPattern(gg_context.stipple_pattern.dash_lenght, gg_context.stipple_pattern.gap_lenght, 16);
        /*using dash_length as pixels_per_bit*/
        ggDashedPolylineByPattern(par_x, par_y, par_number, loc_bit_pattern, gg_context.stipple_pattern.dash_lenght);    
    }
    else if(gg_context.stipple_pattern.bit_pattern > 0 && gg_context.stipple_pattern.pixels_per_bit > 0)
    {
        ggDashedPolylineByPattern(par_x, par_y, par_number, gg_context.stipple_pattern.bit_pattern, gg_context.stipple_pattern.pixels_per_bit);    
    }
    else
    {
        for(uint32_t loc_i = 0; loc_i < par_number - 1; loc_i++)
        {
            ggLine(par_x[loc_i], par_y[loc_i], par_x[loc_i + 1], par_y[loc_i + 1]);
        }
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
    float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];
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
    float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];    
    float_t loc_start_angle;
    float_t loc_angle;
    uint32_t i;
    
    loc_start_angle = ggNormalizeAngle(par_start_angle);
    loc_angle = ggNormalizeAngle(par_end_angle);
    loc_angle = fabs(loc_angle - loc_start_angle);

    if(loc_angle >= 360.0f)
    {
        ggCircleFilled(par_x, par_y, par_radius);
    }
    else
    {

        loc_start_angle = ggGradToRad(loc_start_angle);
        loc_angle = ggGradToRad(loc_angle);
        loc_segments_number = ggCalculateCircleSegments(par_radius, 1.0f);
        loc_angle = loc_angle / loc_segments_number;

        loc_x[0] = par_x;
        loc_y[0] = par_y;
        for(i = 0; i < loc_segments_number + 1; i++)
        {
            loc_x[i + 1] = par_x + par_radius * cosf(loc_angle * i + loc_start_angle);
            loc_y[i + 1] = par_y + par_radius * sinf(loc_angle * i + loc_start_angle);
        }

        ggPolygonFan(loc_x, loc_y, loc_segments_number + 2);
    }

    return;
}

void ggRingFilled(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius)
{
    uint32_t loc_segments_number;
    float_t loc_x[2 * (K_MAX_CIRCLE_SEGMENTS + 2)];
    float_t loc_y[2 * (K_MAX_CIRCLE_SEGMENTS + 2)];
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
    float_t loc_x[2 * (K_MAX_CIRCLE_SEGMENTS + 2)];
    float_t loc_y[2 * (K_MAX_CIRCLE_SEGMENTS + 2)];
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
    uint32_t loc_i;
    float_t loc_angle;
    float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];    

    loc_segments_number = ggCalculateCircleSegments((par_semi_a > par_semi_b) ? (2.0 *par_semi_a) : (2.0 * par_semi_b), 1.0f);

    loc_angle = 2.0f * 3.1415926f / loc_segments_number;

    for(loc_i = 0; loc_i < loc_segments_number; loc_i++)
    {
        loc_x[loc_i] = par_x + par_semi_a * cosf(loc_angle * loc_i);
        loc_y[loc_i] = par_y + par_semi_b * sinf(loc_angle * loc_i);
    }

    ggPolyline(loc_x, loc_y, loc_i);

    return;
}


void ggEllipseFilled(float_t par_x, float_t par_y, float_t par_semi_a, float_t par_semi_b)
{
    uint32_t loc_segments_number;
    float_t loc_x[K_MAX_CIRCLE_SEGMENTS + 2];
    float_t loc_y[K_MAX_CIRCLE_SEGMENTS + 2];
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


