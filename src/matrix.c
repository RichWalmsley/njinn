#include <math.h>
#include "matrix.h"

matrix4_t matrix_identity()
{
    matrix4_t m = {0};
    m.m[0][0] = 1.0f;
    m.m[1][1] = 1.0f;
    m.m[2][2] = 1.0f;
    m.m[3][3] = 1.0f;
    return m;
}

matrix4_t matrix_translation(float x, float y, float z)
{
    matrix4_t m = matrix_identity();
    m.m[0][3] = x;
    m.m[1][3] = y;
    m.m[2][3] = z;
    return m;
}

matrix4_t matrix_rotation_x(float angle)
{
    matrix4_t m = matrix_identity();
    float c = cosf(angle);
    float s = sinf(angle);
    
    m.m[1][1] = c;
    m.m[1][2] = -s;
    m.m[2][1] = s;
    m.m[2][2] = c;
    
    return m;
}

matrix4_t matrix_rotation_y(float angle)
{
    matrix4_t m = matrix_identity();
    float c = cosf(angle);
    float s = sinf(angle);
    
    m.m[0][0] = c;
    m.m[0][2] = s;
    m.m[2][0] = -s;
    m.m[2][2] = c;
    
    return m;
}

matrix4_t matrix_rotation_z(float angle)
{
    matrix4_t m = matrix_identity();
    float c = cosf(angle);
    float s = sinf(angle);
    
    m.m[0][0] = c;
    m.m[0][1] = -s;
    m.m[1][0] = s;
    m.m[1][1] = c;
    
    return m;
}

matrix4_t matrix_scale(float x, float y, float z)
{
    matrix4_t m = matrix_identity();
    m.m[0][0] = x;
    m.m[1][1] = y;
    m.m[2][2] = z;
    return m;
}

matrix4_t matrix_perspective(float fov, float aspect, float near, float far)
{
    matrix4_t m = {0};
    float f = 1.0f / tanf(fov / 2.0f);
    
    m.m[0][0] = f / aspect;
    m.m[1][1] = f;
    m.m[2][2] = (far + near) / (near - far);
    m.m[2][3] = (2.0f * far * near) / (near - far);
    m.m[3][2] = -1.0f;
    
    return m;
}

matrix4_t matrix_multiply(matrix4_t a, matrix4_t b)
{
    matrix4_t result = {0};
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 4; k++) {
                result.m[i][j] += a.m[i][k] * b.m[k][j];
            }
        }
    }
    
    return result;
}

vector3_t matrix_transform_vector3(matrix4_t m, vector3_t v)
{
    vector3_t result;
    result.x = m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3];
    result.y = m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3];
    result.z = m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3];
    return result;
}

vector3_t matrix_transform_vector3_homogeneous(matrix4_t m, vector3_t v)
{
    float w = m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3];
    
    vector3_t result;
    result.x = (m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3]) / w;
    result.y = (m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3]) / w;
    result.z = (m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3]) / w;
    
    return result;
}