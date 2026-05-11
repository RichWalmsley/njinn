#include <stdlib.h>
#include <math.h>
#include "colour.h"
#include "mesh.h"
#include "vector.h"
#include "matrix.h"

mesh_t mesh_create_empty(int vertex_count, int face_count)
{
    mesh_t mesh;
    mesh.vertices = malloc(sizeof(vertex_t) * vertex_count);
    mesh.transformed_vertices = malloc(sizeof(vector3_t) * vertex_count);
    mesh.faces = malloc(sizeof(face_t) * face_count);
    mesh.vertex_count = vertex_count;
    mesh.face_count = face_count;
    mesh.position = (vector3_t){0, 0, 0};
    mesh.rotation = (vector3_t){0, 0, 0};
    mesh.scale = (vector3_t){1, 1, 1};
    return mesh;
}

mesh_t mesh_create_cube(float size)
{
    mesh_t mesh = mesh_create_empty(8, 12);
    float s = size / 2.0f;
    
    /* Create cube vertices */
    mesh.vertices[0] = (vertex_t){(vector3_t){-s, -s, -s}, (vector3_t){0, 0, 0}, COLOUR_WHITE};
    mesh.vertices[1] = (vertex_t){(vector3_t){s, -s, -s}, (vector3_t){0, 0, 0}, COLOUR_WHITE};
    mesh.vertices[2] = (vertex_t){(vector3_t){s, s, -s}, (vector3_t){0, 0, 0}, COLOUR_WHITE};
    mesh.vertices[3] = (vertex_t){(vector3_t){-s, s, -s}, (vector3_t){0, 0, 0}, COLOUR_WHITE};
    mesh.vertices[4] = (vertex_t){(vector3_t){-s, -s, s}, (vector3_t){0, 0, 0}, COLOUR_WHITE};
    mesh.vertices[5] = (vertex_t){(vector3_t){s, -s, s}, (vector3_t){0, 0, 0}, COLOUR_WHITE};
    mesh.vertices[6] = (vertex_t){(vector3_t){s, s, s}, (vector3_t){0, 0, 0}, COLOUR_WHITE};
    mesh.vertices[7] = (vertex_t){(vector3_t){-s, s, s}, (vector3_t){0, 0, 0}, COLOUR_WHITE};
    
    /* Create cube faces (triangles) */
    colour_t colours[] = {COLOUR_RED, COLOUR_GREEN, COLOUR_BLUE, COLOUR_YELLOW, COLOUR_CYAN, COLOUR_MAGENTA};
    int face_idx = 0;
    
    /* Front */
    mesh.faces[face_idx++] = (face_t){0, 1, 2, colours[0]};
    mesh.faces[face_idx++] = (face_t){0, 2, 3, colours[0]};
    
    /* Back */
    mesh.faces[face_idx++] = (face_t){5, 4, 7, colours[1]};
    mesh.faces[face_idx++] = (face_t){5, 7, 6, colours[1]};
    
    /* Top */
    mesh.faces[face_idx++] = (face_t){3, 2, 6, colours[2]};
    mesh.faces[face_idx++] = (face_t){3, 6, 7, colours[2]};
    
    /* Bottom */
    mesh.faces[face_idx++] = (face_t){4, 5, 1, colours[3]};
    mesh.faces[face_idx++] = (face_t){4, 1, 0, colours[3]};
    
    /* Left */
    mesh.faces[face_idx++] = (face_t){4, 0, 3, colours[4]};
    mesh.faces[face_idx++] = (face_t){4, 3, 7, colours[4]};
    
    /* Right */
    mesh.faces[face_idx++] = (face_t){1, 5, 6, colours[5]};
    mesh.faces[face_idx++] = (face_t){1, 6, 2, colours[5]};
    
    return mesh;
}

void mesh_free(mesh_t* mesh)
{
    free(mesh->vertices);
    free(mesh->transformed_vertices);
    free(mesh->faces);
}

void mesh_transform(mesh_t* mesh, matrix4_t transform)
{
    for (int i = 0; i < mesh->vertex_count; i++) {
        mesh->transformed_vertices[i] = matrix_transform_vector3(transform, mesh->vertices[i].position);
    }
}

void mesh_draw(app_t* app, mesh_t* mesh, float distance)
{
    /* Draw wireframe edges */
    for (int i = 0; i < mesh->face_count; i++) {
        face_t* face = &mesh->faces[i];
        vector3_t v1 = mesh->transformed_vertices[face->v1];
        vector3_t v2 = mesh->transformed_vertices[face->v2];
        vector3_t v3 = mesh->transformed_vertices[face->v3];
        
        /* Perspective projection with clipping */
        float z1 = v1.z > 10.0f ? v1.z : 10.0f;  /* Clamp to avoid division issues */
        float scale1 = distance / z1;
        float x1 = app->width / 2 + v1.x * scale1;
        float y1 = app->height / 2 - v1.y * scale1;
        
        float z2 = v2.z > 10.0f ? v2.z : 10.0f;
        float scale2 = distance / z2;
        float x2 = app->width / 2 + v2.x * scale2;
        float y2 = app->height / 2 - v2.y * scale2;
        
        float z3 = v3.z > 10.0f ? v3.z : 10.0f;
        float scale3 = distance / z3;
        float x3 = app->width / 2 + v3.x * scale3;
        float y3 = app->height / 2 - v3.y * scale3;
        
        /* Draw triangle edges */
        draw_line(app, x1, y1, x2, y2, face->color);
        draw_line(app, x2, y2, x3, y3, face->color);
        draw_line(app, x3, y3, x1, y1, face->color);
    }
}
