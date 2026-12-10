/*
 * SPDX-FileCopyrightText: 2021 Samuel Cuella <samuel.cuella@gmail.com>
 *
 * This file is part of SoFIS - an open source EFIS
 *
 * SPDX-License-Identifier: GPL-2.0-only
 */
#ifndef TERRAIN_VIEWER_H
#define TERRAIN_VIEWER_H

#include <cglm/cglm.h>

#include "basic-shader.h"
#include "cglm/types.h"
#include "mesh.h"
#include "plane.h"
#include "skybox.h"

#if ENABLE_DEBUG_TRIANGLE
#include "debug-triangle.h"
#elif ENABLE_DEBUG_CUBE
#include "debug-cube.h"
#endif


typedef struct{
    BasicShader *shader;
    Plane *plane; /*This is more a camera*/

    Skybox *skybox; /*Might get rid of it*/

    bool dirty;
    /*TODO: Put that in  plane/camera class?*/
    float fov_rad;
    float near_plane;
    /*Matrices*/
    mat4d projection;
    mat4d projection_view;

    /*TODO: Look into using doubles*/
    vec4 fplanes[6]; /*frustrum planes*/
    vec4 frustrum_bs; /*frustrum bounding sphere*/

#if ENABLE_DEBUG_TRIANGLE
    DebugTriangle *triangle;
#elif ENABLE_DEBUG_CUBE
    DebugCube *cube;
#endif
}TerrainViewer;


TerrainViewer *terrain_viewer_new(float aspect, float obliqueness);
TerrainViewer *terrain_viewer_init(TerrainViewer *self, float aspect, float obliqueness);
TerrainViewer *terrain_viewer_dispose(TerrainViewer *self);
TerrainViewer *terrain_viewer_free(TerrainViewer *self);

void terrain_viewer_update_plane(TerrainViewer *self, double lat, double lon, double alt, double roll, double pitch, double heading);
void terrain_viewer_frame(TerrainViewer *self);

bool terrain_viewer_get_debug_horizon(TerrainViewer *self, int width, int height, vec2 first, vec2 second);
#endif /* TERRAIN_VIEWER_H */
