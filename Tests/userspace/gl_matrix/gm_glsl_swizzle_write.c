/* gm_glsl_swizzle_write.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_swizzle_write", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec4 c=vec4(0.1,0.2,0.3,1.0); c.xz=gl_TexCoord[0].yx; c.w=1.0; gl_FragColor=c; }"); gm_glsl_fullquad();
GM_END(0, 0)
