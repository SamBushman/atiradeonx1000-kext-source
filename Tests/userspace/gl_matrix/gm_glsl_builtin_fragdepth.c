/* gm_glsl_builtin_fragdepth.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_builtin_fragdepth", "none")
    glEnable(GL_DEPTH_TEST); gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ gl_FragColor=vec4(0.2,0.4,0.8,1.0); gl_FragDepth=gl_FragCoord.x/64.0; }"); gm_glsl_fullquad();
GM_END(0, 0)
