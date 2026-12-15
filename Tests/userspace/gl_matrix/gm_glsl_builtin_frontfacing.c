/* gm_glsl_builtin_frontfacing.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_builtin_frontfacing", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ gl_FragColor=gl_FrontFacing?vec4(0.2,0.8,0.2,1.0):vec4(0.8,0.2,0.2,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
