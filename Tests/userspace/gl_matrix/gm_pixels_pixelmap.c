/* gm_pixels_pixelmap.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_pixelmap", "none")
    {unsigned char *d=gm_pattern(16,16); GLfloat m[4]={1.0f,0.66f,0.33f,0.0f}; glPixelMapfv(GL_PIXEL_MAP_R_TO_R,4,m); glPixelTransferi(GL_MAP_COLOR,1); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_RGBA,GL_UNSIGNED_BYTE,d); glPixelTransferi(GL_MAP_COLOR,0);}
GM_END(0, 0)
