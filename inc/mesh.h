#ifndef MESH_H_
#define MESH_H_

#include "vector.h"
#include "matrix.h"
#include "app.h"

typedef struct {
    vector3_t position;
    vector3_t normal;
    colour_t colour;
} vertex_t;

typedef struct {
    int v1, v2, v3;  /* Indices into vertex array */
    colour_t color;
} face_t;

typedef struct {
    vertex_t* vertices;
    int vertex_count;
    vector3_t* transformed_vertices;  /* Cached transformed vertices */
    face_t* faces;
    int face_count;
    vector3_t position;
    vector3_t rotation;
    vector3_t scale;
} mesh_t;

/* Mesh creation */
mesh_t mesh_create_cube(float size);
mesh_t mesh_create_empty(int vertex_count, int face_count);

/* Mesh operations */
void mesh_free(mesh_t* mesh);
void mesh_transform(mesh_t* mesh, matrix4_t transform);
void mesh_draw(app_t* app, mesh_t* mesh, float distance);

#endif /* MESH_H_ */
