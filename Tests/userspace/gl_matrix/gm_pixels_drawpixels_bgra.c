/* gm_pixels_drawpixels_bgra.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_drawpixels_bgra", "none")
    {unsigned char *d=gm_pattern(16,16); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_BGRA,GL_UNSIGNED_INT_8_8_8_8_REV,d);}
GM_END(0, 0)
