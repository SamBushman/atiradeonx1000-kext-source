/* gm_glsl_dfdx_dfdy.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_dfdx_dfdy", "none")
    {gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ float x=gl_TexCoord[0].x*8.0; gl_FragColor=vec4(abs(dFdx(x)),abs(dFdy(x)),fwidth(x)*0.5,1.0); }"); gm_glsl_fullquad();}
GM_END(0, 0)
