/* gm_caps_glsl_compile_array_length.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #20 length() */
#include "gm_common.h"
GM_BEGIN("gm_caps_glsl_compile_array_length", "#20 length()")
    {const char *v[1]={"#version 120\nvoid main(){ float k[2]; k[0]=0.0; k[1]=1.0; gl_FragColor=vec4(float(k.length())); }"}; GLuint s=glCreateShader(GL_FRAGMENT_SHADER); GLint st=0; glShaderSource(s,1,v,NULL); glCompileShader(s); glGetShaderiv(s,GL_COMPILE_STATUS,&st); gm_mix_int(st);} gm_dst();
GM_END(0, 0)
