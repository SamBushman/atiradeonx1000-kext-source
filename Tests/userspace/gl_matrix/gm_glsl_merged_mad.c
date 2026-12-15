/* gm_glsl_merged_mad.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #318 merged MAD constant lanes */
#include "gm_common.h"
GM_BEGIN("gm_glsl_merged_mad", "#318 merged MAD constant lanes")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec3 a=vec3(0.5,0.5,0.125); vec3 b=a.xyz; gl_FragColor=vec4(b.zxy*2.0+vec3(0.0),1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
