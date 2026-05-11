#ifndef VECTOR_H_
#define VECTOR_H_

#include <math.h>

typedef struct {
    float x;
    float y;
    float z;
} vector3_t;

typedef struct {
    float x;
    float y; 
} vector2_t;

/* Vector3 operations */
vector3_t vec3_add(vector3_t a, vector3_t b);
vector3_t vec3_subtract(vector3_t a, vector3_t b);
vector3_t vec3_multiply(vector3_t v, float scalar);
float vec3_dot(vector3_t a, vector3_t b);
vector3_t vec3_cross(vector3_t a, vector3_t b);
float vec3_length(vector3_t v);
vector3_t vec3_normalize(vector3_t v);

#endif /* VECTOR_H_ */
