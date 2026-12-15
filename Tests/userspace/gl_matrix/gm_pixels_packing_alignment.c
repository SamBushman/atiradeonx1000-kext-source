/* gm_pixels_packing_alignment.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_packing_alignment", "none")
    {unsigned char d[14*5*3]; int i; for(i=0;i<14*5*3;i++) d[i]=(unsigned char)(i*3); glPixelStorei(GL_UNPACK_ALIGNMENT,1); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(14,5,GL_RGB,GL_UNSIGNED_BYTE,d); glPixelStorei(GL_UNPACK_ALIGNMENT,4);}
GM_END(0, 0)
