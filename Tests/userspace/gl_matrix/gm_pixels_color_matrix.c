/* gm_pixels_color_matrix.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: #137 (colour matrix double application: tests documents it as stock behaviour) */
#include "gm_common.h"
GM_BEGIN("gm_pixels_color_matrix", "#137 (colour matrix double application: tests documents it as stock behaviour)")
    {unsigned char *d=gm_pattern(16,16); GLfloat m[16]={0,1,0,0, 1,0,0,0, 0,0,1,0, 0,0,0,1}; glMatrixMode(GL_COLOR); glLoadMatrixf(m); glMatrixMode(GL_MODELVIEW); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_RGBA,GL_UNSIGNED_BYTE,d);}
GM_END(0, 0)
