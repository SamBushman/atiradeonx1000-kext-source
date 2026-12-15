/* gm_caps_glsl_compile_invariant.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #21 invariant */
#include "gm_common.h"
GM_BEGIN("gm_caps_glsl_compile_invariant", "#21 invariant")
    {const char *v[1]={"#version 120\ninvariant gl_FragColor;\nvoid main(){ gl_FragColor=vec4(1.0); }"}; GLuint s=glCreateShader(GL_FRAGMENT_SHADER); GLint st=0; glShaderSource(s,1,v,NULL); glCompileShader(s); glGetShaderiv(s,GL_COMPILE_STATUS,&st); gm_mix_int(st);} gm_dst();
GM_END(0, 0)
