/* gm_glsl_func_out_param.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_func_out_param", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void g(in float x, out float y){ y = x*0.5; } void main(){ float y; g(gl_TexCoord[0].x,y); gl_FragColor=vec4(y,gl_TexCoord[0].y,0.2,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
