/* gm_glsl_geom_len_dot_cross.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_geom_len_dot_cross", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec3 a=vec3(gl_TexCoord[0].xy,0.5), b=vec3(0.2,0.7,0.1); gl_FragColor = vec4(length(a)*0.5, dot(a,b), cross(a,b).z+0.5, 1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
