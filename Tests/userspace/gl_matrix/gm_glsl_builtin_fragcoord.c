/* gm_glsl_builtin_fragcoord.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_builtin_fragcoord", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ gl_FragColor=vec4(gl_FragCoord.xy/64.0,0.3,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
