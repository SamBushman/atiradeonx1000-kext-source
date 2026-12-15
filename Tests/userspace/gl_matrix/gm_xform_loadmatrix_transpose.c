/* gm_xform_loadmatrix_transpose.c - GL state matrix, category xform. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_xform_loadmatrix_transpose", "none")
    {GLfloat m[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 0.4f,0.2f,0,1}; glLoadTransposeMatrixf(m); gm_dst();}
GM_END(0, 0)
