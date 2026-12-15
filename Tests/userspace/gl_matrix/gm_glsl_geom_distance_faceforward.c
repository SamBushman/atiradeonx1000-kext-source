/* gm_glsl_geom_distance_faceforward.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_geom_distance_faceforward", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec3 a=vec3(gl_TexCoord[0].xy,0.5); gl_FragColor = vec4(distance(a,vec3(0.5))*0.7, faceforward(vec3(0,0,1),a,vec3(0,0,1)).z*0.5+0.5, 0.2, 1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
