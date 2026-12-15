/* gm_pixels_bitmap.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_bitmap", "none")
    {GLubyte bm[16]={0xff,0x00,0xaa,0x55,0xff,0x00,0xaa,0x55,0xff,0x00,0xaa,0x55,0xff,0x00,0xaa,0x55}; glPixelStorei(GL_UNPACK_ALIGNMENT,1); glColor3f(0.8f,0.4f,0.2f); glRasterPos2f(-0.5f,-0.5f); glBitmap(8,16,0,0,0,0,bm); glPixelStorei(GL_UNPACK_ALIGNMENT,4);}
GM_END(0, 0)
