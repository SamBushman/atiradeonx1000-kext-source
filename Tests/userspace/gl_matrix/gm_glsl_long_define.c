/* gm_glsl_long_define.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #305 long macro text (stock overruns >= 260 bytes) */
#include "gm_common.h"
GM_BEGIN("gm_glsl_long_define", "#305 long macro text (stock overruns >= 260 bytes)")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#define V (1.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0+0.0)\nvoid main(){ gl_FragColor=vec4(V,0.2,0.2,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
