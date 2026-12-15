/* gm_caps_glsl_compile_matN_matM.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #13 matN(matM) */
#include "gm_common.h"
GM_BEGIN("gm_caps_glsl_compile_matN_matM", "#13 matN(matM)")
    {const char *v[1]={"#version 120\nvoid main(){ mat3 m=mat3(mat4(1.0)); gl_FragColor=vec4(m[0][0]); }"}; GLuint s=glCreateShader(GL_FRAGMENT_SHADER); GLint st=0; glShaderSource(s,1,v,NULL); glCompileShader(s); glGetShaderiv(s,GL_COMPILE_STATUS,&st); gm_mix_int(st);} gm_dst();
GM_END(0, 0)
