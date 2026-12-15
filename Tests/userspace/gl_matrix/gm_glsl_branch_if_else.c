/* gm_glsl_branch_if_else.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_branch_if_else", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec2 t=gl_TexCoord[0].xy; vec4 c; if(t.x>0.5) c=vec4(1.0,0.0,0.0,1.0); else if(t.y>0.5) c=vec4(0.0,1.0,0.0,1.0); else c=vec4(0.0,0.0,1.0,1.0); gl_FragColor=c; }"); gm_glsl_fullquad();
GM_END(0, 0)
