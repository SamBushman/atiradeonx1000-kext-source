/* gm_glsl_math_step_smooth.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_math_step_smooth", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec2 t=gl_TexCoord[0].xy; gl_FragColor = vec4(step(0.5,t.x), smoothstep(0.2,0.8,t.y), sign(t.x-0.5)*0.5+0.5, 1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
