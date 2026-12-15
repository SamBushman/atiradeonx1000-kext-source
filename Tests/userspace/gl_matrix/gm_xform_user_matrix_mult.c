/* gm_xform_user_matrix_mult.c - GL state matrix, category xform. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_xform_user_matrix_mult", "none")
    {GLfloat m[16]={0.8f,0.2f,0,0, -0.2f,0.8f,0,0, 0,0,1,0, 0.1f,0.1f,0,1}; glMultMatrixf(m); gm_dst(); gm_src(0.0f);}
GM_END(0, 0)
