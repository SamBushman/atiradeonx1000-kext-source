/* gm_glsl_struct_local.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_struct_local", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","struct S { float a; vec3 b; }; void main(){ S s; s.a=gl_TexCoord[0].x; s.b=vec3(0.2,gl_TexCoord[0].y,0.4); gl_FragColor=vec4(s.a,s.b.y,s.b.z,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
