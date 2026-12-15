/* gm_depth_poly_offset_2.c - GL state matrix, category depth. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_depth_poly_offset_2", "none")
    glEnable(GL_DEPTH_TEST); gm_quadz(-0.9f,-0.9f,0.9f,0.9f,0.0f,0.8f,0.4f,0.2f,1.0f); glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(-1.0f,-1.0f); glDepthFunc(GL_LEQUAL); gm_quadz(-0.5f,-0.5f,0.5f,0.5f,0.0f,0.3f,0.6f,0.9f,1.0f);
GM_END(1, 0)
