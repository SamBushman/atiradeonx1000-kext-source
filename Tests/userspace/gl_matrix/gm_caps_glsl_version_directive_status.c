/* gm_caps_glsl_version_directive_status.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #12 #version 120 (stock rejects) */
#include "gm_common.h"
GM_BEGIN("gm_caps_glsl_version_directive_status", "#12 #version 120 (stock rejects)")
    {static const char *v[]={"#version 100\nvoid main(){gl_FragColor=vec4(1.0);}","#version 110\nvoid main(){gl_FragColor=vec4(1.0);}","#version 120\nvoid main(){gl_FragColor=vec4(1.0);}","#version 130\nvoid main(){gl_FragColor=vec4(1.0);}"}; int i; for(i=0;i<4;i++){ GLuint s=glCreateShader(GL_FRAGMENT_SHADER); GLint st=0; glShaderSource(s,1,&v[i],NULL); glCompileShader(s); glGetShaderiv(s,GL_COMPILE_STATUS,&st); gm_mix_int(st);} } gm_dst();
GM_END(0, 0)
