/* gm_pixels_readpixels_bgra_roundtrip.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_readpixels_bgra_roundtrip", "none")
    {unsigned char *d=gm_pattern(16,16); static unsigned char r[16*16*4]; glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_RGBA,GL_UNSIGNED_BYTE,d); glReadPixels(16,16,16,16,GL_BGRA,GL_UNSIGNED_BYTE,r); glRasterPos2f(0.0f,0.0f); glDrawPixels(16,16,GL_BGRA,GL_UNSIGNED_BYTE,r);}
GM_END(0, 0)
