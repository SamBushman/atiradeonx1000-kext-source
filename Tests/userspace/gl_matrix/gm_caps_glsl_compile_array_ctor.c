/* gm_caps_glsl_compile_array_ctor.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #20 array constructor */
#include "gm_common.h"
GM_BEGIN("gm_caps_glsl_compile_array_ctor", "#20 array constructor")
    {const char *v[1]={"#version 120\nvoid main(){ float k[2]=float[2](0.1,0.2); gl_FragColor=vec4(k[0]); }"}; GLuint s=glCreateShader(GL_FRAGMENT_SHADER); GLint st=0; glShaderSource(s,1,v,NULL); glCompileShader(s); glGetShaderiv(s,GL_COMPILE_STATUS,&st); gm_mix_int(st);} gm_dst();
GM_END(0, 0)
