#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include "app.h"
#include "mesh.h"
#include "matrix.h"

static mesh_t cube;
static float rotation_x = 0.0f;
static float rotation_y = 0.0f;
static float rotation_z = 0.0f;

void app_draw(app_t* app)
{
    draw_background(app);
    
    /* Update cube rotation */
    rotation_x += 0.01f;
    rotation_y += 0.015f;
    rotation_z += 0.008f;
    
    /* Build transformation matrix: translate away from camera, then rotate */
    matrix4_t translation = matrix_translation(0.0f, 0.0f, 500.0f);
    matrix4_t rotation_matrix_x = matrix_rotation_x(rotation_x);
    matrix4_t rotation_matrix_y = matrix_rotation_y(rotation_y);
    matrix4_t rotation_matrix_z = matrix_rotation_z(rotation_z);
    
    /* First apply rotations, then translate away from camera */
    matrix4_t rotation = matrix_multiply(rotation_matrix_z, matrix_multiply(rotation_matrix_y, rotation_matrix_x));
    matrix4_t combined = matrix_multiply(translation, rotation);
    
    /* Transform and draw cube */
    mesh_transform(&cube, combined);
    mesh_draw(app, &cube, 500.0f);
}

int main( void )
{
    app_t app = {
        .width = 640,
        .height = 480,
        .title = "NJinn",
        .background_colour = COLOUR_BLACK
    };

    if ( !app_init( &app ) ) {
        fprintf( stderr, "Failed to initialize app.\n" );
        return 1;
    }

    /* Create and initialize cube */
    cube = mesh_create_cube(150.0f);

    // Main event loop
    while (1) {
        if (!app_handle_events(&app)) {
            break;  // Exit if handle_events returns false
        }

        app_draw(&app);
        app_update(&app);

        // Limit to ~60 FPS
        usleep(16667);  // 1000000 / 60 = 16666.67 microseconds
    }

    mesh_free(&cube);
    app_free(&app);
    return 0;
}