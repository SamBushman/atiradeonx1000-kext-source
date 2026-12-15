/* gm_pixels_pbo_unpack.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_pbo_unpack", "none")
    {unsigned char *d=gm_pattern(16,16); GLuint b; glGenBuffers(1,&b); glBindBuffer(GL_PIXEL_UNPACK_BUFFER_ARB,b); glBufferData(GL_PIXEL_UNPACK_BUFFER_ARB,16*16*4,d,GL_STATIC_DRAW); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_RGBA,GL_UNSIGNED_BYTE,0); glBindBuffer(GL_PIXEL_UNPACK_BUFFER_ARB,0);}
GM_END(0, 0)
