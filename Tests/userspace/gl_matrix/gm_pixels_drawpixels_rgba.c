/* gm_pixels_drawpixels_rgba.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_drawpixels_rgba", "none")
    {unsigned char *d=gm_pattern(16,16); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_RGBA,GL_UNSIGNED_BYTE,d);}
GM_END(0, 0)
