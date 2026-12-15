/* gm_caps_glsl_compile_int_to_float_arg.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #20 implicit int->float */
#include "gm_common.h"
GM_BEGIN("gm_caps_glsl_compile_int_to_float_arg", "#20 implicit int->float")
    {const char *v[1]={"#version 120\nfloat f(float x){ return x; } void main(){ gl_FragColor=vec4(f(1)); }"}; GLuint s=glCreateShader(GL_FRAGMENT_SHADER); GLint st=0; glShaderSource(s,1,v,NULL); glCompileShader(s); glGetShaderiv(s,GL_COMPILE_STATUS,&st); gm_mix_int(st);} gm_dst();
GM_END(0, 0)
