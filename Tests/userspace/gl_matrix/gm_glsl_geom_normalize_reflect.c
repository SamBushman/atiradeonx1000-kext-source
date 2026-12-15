/* gm_glsl_geom_normalize_reflect.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_geom_normalize_reflect", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec3 a=normalize(vec3(gl_TexCoord[0].xy,0.5)); vec3 r=reflect(a,vec3(0.0,0.0,1.0)); gl_FragColor = vec4(r*0.5+0.5, 1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
