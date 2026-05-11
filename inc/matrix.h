#ifndef MATRIX_H_
#define MATRIX_H_

#include "vector.h"

typedef struct {
    float m[4][4];
} matrix4_t;

/* Matrix creation */
matrix4_t matrix_identity();
matrix4_t matrix_translation(float x, float y, float z);
matrix4_t matrix_rotation_x(float angle);
matrix4_t matrix_rotation_y(float angle);
matrix4_t matrix_rotation_z(float angle);
matrix4_t matrix_scale(float x, float y, float z);
matrix4_t matrix_perspective(float fov, float aspect, float near, float far);

/* Matrix operations */
matrix4_t matrix_multiply(matrix4_t a, matrix4_t b);
vector3_t matrix_transform_vector3(matrix4_t m, vector3_t v);
vector3_t matrix_transform_vector3_homogeneous(matrix4_t m, vector3_t v);

#endif /* MATRIX_H_ */
