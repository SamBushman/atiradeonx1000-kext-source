/* gm_glsl_call_in_expr.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #23/#26 calls in one expression (stock: all return last) */
#include "gm_common.h"
GM_BEGIN("gm_glsl_call_in_expr", "#23/#26 calls in one expression (stock: all return last)")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","float h(float x){ return x*0.5+0.1; } void main(){ gl_FragColor=vec4(h(0.0),h(1.0),h(0.5),1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
