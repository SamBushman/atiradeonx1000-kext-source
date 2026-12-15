/* gm_pixels_copypixels.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_copypixels", "none")
    gm_dst(); glRasterPos2f(0.0f,0.0f); glCopyPixels(0,0,24,24,GL_COLOR);
GM_END(0, 0)
