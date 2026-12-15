/* gm_glsl_two_programs_switch.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_two_programs_switch", "none")
    {GLuint a=gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ gl_FragColor=vec4(1,0,0,1); }"); GLuint b=gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ gl_FragColor=vec4(0,1,0,1); }"); glUseProgram(a); gm_quad(-0.9f,-0.9f,0.0f,0.9f,1,1,1,1); glUseProgram(b); gm_quad(0.0f,-0.9f,0.9f,0.9f,1,1,1,1);}
GM_END(0, 0)
