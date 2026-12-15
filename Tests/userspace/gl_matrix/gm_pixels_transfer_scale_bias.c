/* gm_pixels_transfer_scale_bias.c - GL state matrix, category pixels. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_pixels_transfer_scale_bias", "none")
    {unsigned char *d=gm_pattern(16,16); glPixelTransferf(GL_RED_SCALE,0.5f); glPixelTransferf(GL_GREEN_BIAS,0.25f); glRasterPos2f(-0.5f,-0.5f); glDrawPixels(16,16,GL_RGBA,GL_UNSIGNED_BYTE,d); glPixelTransferf(GL_RED_SCALE,1.0f); glPixelTransferf(GL_GREEN_BIAS,0.0f);}
GM_END(0, 0)
