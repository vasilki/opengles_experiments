
#ifndef GGLIB_PRIVATE_H_
#define GGLIB_PRIVATE_H_
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include "types.h"

#define K_MAX_VERTICIES 10000
#define K_MAX_INDICIES (2*K_MAX_VERTICIES)
#define K_MIN_CIRCLE_SEGMENTS 6
#define K_MAX_CIRCLE_SEGMENTS 256
#define K_MAX_CLIPPING_STACK_SIZE 32
#define K_MAX_STIPPLE_BIT_PATTERN 0xFFFF

typedef struct 
{
    float_t position[2]; //x,y
    float_t rotate_angle; //grad
    float_t scale[2]; //x,y
    float_t translate[2]; //x,y
    uint8_t color[4]; //rgba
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
    float_t dash_lenght;
    float_t gap_lenght;
    uint16_t bit_pattern;
    uint32_t pixels_per_bit;
}T_STIPPLE_PATTERN;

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
    uint8_t color[4]; //rgba
    uint32_t line_width; //толщина линии
    T_CLIPPING_STACK clipping_stack; //стек прямоугольников отсечения
    T_STIPPLE_PATTERN stipple_pattern; //шаблон штриховки
}T_GGLIB_CONTEXT;

#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define MIN(a,b) ((a) < (b) ? (a) : (b))


extern T_GGLIB_CONTEXT gg_context;

extern void ggAddVerticiesAndIndicies(T_VERTEX *par_vertex, uint32_t par_verticies_number, uint16_t *par_indicies, uint32_t par_indicies_number);

extern float_t ggGradToRad(float_t par_angle);

extern float_t ggRadToGrad(float_t par_angle);

extern float_t ggNormalizeAngle(float_t par_angle);


// par_radius - радиус в пикселях
// par_accuracy - желаемая точность в пикселях (например, 1.0)
extern int32_t ggCalculateCircleSegments(float_t par_radius, float_t par_accuracy);


extern T_CLIPPING_RECTANGLE ggClippingRectangleIntersection(T_CLIPPING_RECTANGLE par_rect1, T_CLIPPING_RECTANGLE par_rect2);

extern T_CLIPPING_RECTANGLE ggGetClippingRectangleForScissor(T_CLIPPING_RECTANGLE par_rect);

extern void ggLineBase(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2);

//extern uint32_t ggGetNumberOfConsecutiveBits(uint32_t par_value, uint32_t par_start_bit, uint32_t par_max_bits);

extern uint32_t ggGetBitPattern(uint32_t par_dash_length, uint32_t par_gap_length, uint32_t par_max_bits);

//extern uint32_t ggGetNumberOfCurrentBit(uint32_t par_length, uint32_t par_pixels_per_bit, uint32_t par_max_bits);

#endif /* GGLIB_PRIVATE_H_ */

