/* gm_pixels_drawpixels_565.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_drawpixels_565", "none")
    {unsigned short d[16*16]; int i; for(i=0;i<256;i++) d[i]=(unsigned short)(i*257); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_RGB,GL_UNSIGNED_SHORT_5_6_5,d);}
GM_END(0, 0)
