/* gm_pixels_drawpixels_float.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_drawpixels_float", "none")
    {float d[8*8*4]; int i; for(i=0;i<8*8*4;i++) d[i]=(i%7)/6.0f; glRasterPos2f(-0.5f,-0.5f); glDrawPixels(8,8,GL_RGBA,GL_FLOAT,d);}
GM_END(0, 0)
