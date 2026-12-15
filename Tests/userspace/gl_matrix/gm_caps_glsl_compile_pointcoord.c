/* gm_caps_glsl_compile_pointcoord.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #14 gl_PointCoord */
#include "gm_common.h"
GM_BEGIN("gm_caps_glsl_compile_pointcoord", "#14 gl_PointCoord")
    {const char *v[1]={"#version 120\nvoid main(){ gl_FragColor=vec4(gl_PointCoord,0.0,1.0); }"}; GLuint s=glCreateShader(GL_FRAGMENT_SHADER); GLint st=0; glShaderSource(s,1,v,NULL); glCompileShader(s); glGetShaderiv(s,GL_COMPILE_STATUS,&st); gm_mix_int(st);} gm_dst();
GM_END(0, 0)
