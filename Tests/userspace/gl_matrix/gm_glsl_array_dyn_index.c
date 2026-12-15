/* gm_glsl_array_dyn_index.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #23 defect 1 (stock: black next draw; #27 fix applies) */
#include "gm_common.h"
GM_BEGIN("gm_glsl_array_dyn_index", "#23 defect 1 (stock: black next draw; #27 fix applies)")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ float k[4]; k[0]=0.1; k[1]=0.3; k[2]=0.6; k[3]=0.9; int i=int(gl_TexCoord[0].x*3.0); gl_FragColor=vec4(k[i],0.2,0.2,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
