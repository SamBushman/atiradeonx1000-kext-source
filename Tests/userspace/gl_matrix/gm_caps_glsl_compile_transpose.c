/* gm_caps_glsl_compile_transpose.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #22 transpose */
#include "gm_common.h"
GM_BEGIN("gm_caps_glsl_compile_transpose", "#22 transpose")
    {const char *v[1]={"#version 120\nvoid main(){ mat2 m=transpose(mat2(1.0,2.0,3.0,4.0)); gl_FragColor=vec4(m[0][1]); }"}; GLuint s=glCreateShader(GL_FRAGMENT_SHADER); GLint st=0; glShaderSource(s,1,v,NULL); glCompileShader(s); glGetShaderiv(s,GL_COMPILE_STATUS,&st); gm_mix_int(st);} gm_dst();
GM_END(0, 0)
