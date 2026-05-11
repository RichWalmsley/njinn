#include <math.h>
#include "vector.h"

vector3_t vec3_add(vector3_t a, vector3_t b)
{
    return (vector3_t){a.x + b.x, a.y + b.y, a.z + b.z};
}

vector3_t vec3_subtract(vector3_t a, vector3_t b)
{
    return (vector3_t){a.x - b.x, a.y - b.y, a.z - b.z};
}

vector3_t vec3_multiply(vector3_t v, float scalar)
{
    return (vector3_t){v.x * scalar, v.y * scalar, v.z * scalar};
}

float vec3_dot(vector3_t a, vector3_t b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

vector3_t vec3_cross(vector3_t a, vector3_t b)
{
    return (vector3_t){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

float vec3_length(vector3_t v)
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

vector3_t vec3_normalize(vector3_t v)
{
    float len = vec3_length(v);
    if (len == 0.0f) return v;
    return vec3_multiply(v, 1.0f / len);
}
