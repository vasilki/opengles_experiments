#ifndef GGLIB_H_
#define GGLIB_H_
#include <stdint.h>
#include "types.h"

extern void ggInit(T_CONTEXT *par_context);
extern void ggInitScene(void);

extern void ggLine(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2);
extern void ggDashedLine(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2,
                         float_t par_dash_length, float_t par_gap_length);
extern void ggColor(GLubyte par_red, GLubyte par_green, GLubyte par_blue, GLubyte par_alpha);
extern void ggRectangle(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2);
extern void ggRectangleFilled(float_t par_x1, float_t par_y1, float_t par_x2, float_t par_y2);
extern void ggSetWidth(uint32_t par_width);
extern void ggCircle(float_t par_x, float_t par_y, float_t par_radius);
extern void ggPolygonFan(float_t *par_x, float_t *par_y, uint32_t par_number);
extern void ggCircleFilled(float_t par_x, float_t par_y, float_t par_radius);
extern void ggArc(float_t par_x, float_t par_y, float_t par_radius, float_t par_start_angle, float_t par_end_angle);
extern void ggPolyline(float_t *par_x, float_t *par_y, uint32_t par_number);
extern void ggPartialCircle(float_t par_x, float_t par_y, float_t par_radius, float_t par_start_angle, float_t par_end_angle);
extern void ggPartialCircleFilled(float_t par_x, float_t par_y, float_t par_radius, float_t par_start_angle, float_t par_end_angle);
extern void ggPolygonStrip(float_t *par_x, float_t *par_y, uint32_t par_number);
extern void ggRingFilled(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius);
extern void ggRing(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius);
extern void ggPartialRing(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius, float_t par_start_angle, float_t par_end_angle);
extern void ggPartialRingFilled(float_t par_x, float_t par_y, float_t par_inner_radius, float_t par_outer_radius, float_t par_start_angle, float_t par_end_angle);
extern void ggEllipse(float_t par_x, float_t par_y, float_t par_semi_a, float_t par_semi_b);
extern void ggEllipseFilled(float_t par_x, float_t par_y, float_t par_semi_a, float_t par_semi_b);
extern void ggSetRelativeOffset(float_t par_x, float_t par_y);
extern void ggSetAbsoluteOffset(float_t par_x, float_t par_y);
extern void ggSetRelativeAngle(float_t par_angle);
extern void ggSetAbsoluteAngle(float_t par_angle);
extern void ggPushClipping(int32_t par_x, int32_t par_y, int32_t par_width, int32_t par_height);
extern void ggPopClipping(void);
extern void ggSetStipple(uint32_t par_dash_length, uint32_t par_gap_length);
extern void ggSetStippleBitPattern(uint16_t par_bit_pattern, uint32_t par_pixels_per_bit);


extern void ggDrawScene(void);


#endif /* GGLIB_H_ */


