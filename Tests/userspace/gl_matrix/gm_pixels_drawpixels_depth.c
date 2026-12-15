/* gm_pixels_drawpixels_depth.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_drawpixels_depth", "none")
    {float d[16*16]; int i; for(i=0;i<256;i++) d[i]=i/255.0f; glEnable(GL_DEPTH_TEST); glDepthFunc(GL_ALWAYS); glColorMask(0,0,0,0); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_DEPTH_COMPONENT,GL_FLOAT,d); glColorMask(1,1,1,1);}
GM_END(1, 0)
