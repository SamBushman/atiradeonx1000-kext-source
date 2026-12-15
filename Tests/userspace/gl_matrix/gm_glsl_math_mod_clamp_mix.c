/* gm_glsl_math_mod_clamp_mix.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_math_mod_clamp_mix", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec2 t=gl_TexCoord[0].xy; gl_FragColor = vec4(mod(t.x*3.0,1.0), clamp(t.y*2.0-0.5,0.0,1.0), mix(t.x,t.y,0.3), 1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
