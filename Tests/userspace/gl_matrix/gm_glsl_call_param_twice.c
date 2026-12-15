/* gm_glsl_call_param_twice.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #23/#26 calls in one expression */
#include "gm_common.h"
GM_BEGIN("gm_glsl_call_param_twice", "#23/#26 calls in one expression")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","float h(float x){ float y=x*0.4; return y+0.05; } void main(){ float a=h(0.0)+h(1.0); gl_FragColor=vec4(a,h(gl_TexCoord[0].x),h(gl_TexCoord[0].y),1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
