/* gm_pixels_copypixels_depth.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_copypixels_depth", "none")
    glEnable(GL_DEPTH_TEST); gm_quadz(-0.9f,-0.9f,0.3f,0.3f,0.0f,0.8f,0.4f,0.2f,1.0f); glRasterPos2f(0.0f,0.0f); glCopyPixels(0,0,24,24,GL_DEPTH);
GM_END(1, 0)
