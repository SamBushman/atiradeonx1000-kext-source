/* gm_pixels_drawpixels_lum.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_drawpixels_lum", "none")
    {unsigned char d[16*16]; int i; for(i=0;i<256;i++) d[i]=(unsigned char)i; glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_LUMINANCE,GL_UNSIGNED_BYTE,d);}
GM_END(0, 0)
