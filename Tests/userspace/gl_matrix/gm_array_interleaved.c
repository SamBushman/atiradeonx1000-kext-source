/* gm_array_interleaved.c - GL state matrix, category array. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_array_interleaved", "none")
    {GLfloat v[15]={-0.8f,-0.8f,1,0,0, 0.8f,-0.8f,0,1,0, 0.0f,0.8f,0,0,1}; glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_COLOR_ARRAY); glInterleavedArrays(GL_C3F_V3F,0,v); glDrawArrays(GL_TRIANGLES,0,3);}
GM_END(0, 0)
