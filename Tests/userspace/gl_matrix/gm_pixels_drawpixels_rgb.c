/* gm_pixels_drawpixels_rgb.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_drawpixels_rgb", "none")
    {unsigned char d[16*16*3]; int i; for(i=0;i<16*16*3;i++) d[i]=(unsigned char)(i*7); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_RGB,GL_UNSIGNED_BYTE,d);}
GM_END(0, 0)
