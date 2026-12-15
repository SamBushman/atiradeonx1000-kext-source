/* gm_glsl_loop_nested.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_loop_nested", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ float s=0.0; for(int i=0;i<4;i++) for(int j=0;j<4;j++) s+=float(i*j)*0.01; gl_FragColor = vec4(s,gl_TexCoord[0].xy,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
