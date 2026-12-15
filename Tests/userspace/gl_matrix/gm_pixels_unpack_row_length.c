/* gm_pixels_unpack_row_length.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_unpack_row_length", "none")
    {unsigned char *d=gm_pattern(16,16); glPixelStorei(GL_UNPACK_ROW_LENGTH,16); glPixelStorei(GL_UNPACK_SKIP_PIXELS,4); glPixelStorei(GL_UNPACK_SKIP_ROWS,4); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(8,8,GL_RGBA,GL_UNSIGNED_BYTE,d); glPixelStorei(GL_UNPACK_ROW_LENGTH,0); glPixelStorei(GL_UNPACK_SKIP_PIXELS,0); glPixelStorei(GL_UNPACK_SKIP_ROWS,0);}
GM_END(0, 0)
