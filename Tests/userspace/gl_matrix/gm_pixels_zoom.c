/* gm_pixels_zoom.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_zoom", "none")
    {unsigned char *d=gm_pattern(8,8); glPixelZoom(3.0f,2.0f); glRasterPos2f(-0.8f,-0.8f); glDrawPixels(8,8,GL_RGBA,GL_UNSIGNED_BYTE,d);}
GM_END(0, 0)
