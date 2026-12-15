/* gm_misc_fbo_color.c - GL state matrix, category misc. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_misc_fbo_color", "none")
    {GLuint fb,t; glGenFramebuffersEXT(1,&fb); glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,32,32,0,GL_RGBA,GL_UNSIGNED_BYTE,0); glBindFramebufferEXT(GL_FRAMEBUFFER_EXT,fb); glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT,GL_COLOR_ATTACHMENT0_EXT,GL_TEXTURE_2D,t,0); glViewport(0,0,32,32); glClearColor(0.1f,0.8f,0.3f,1); glClear(GL_COLOR_BUFFER_BIT); gm_src(0.0f); glBindFramebufferEXT(GL_FRAMEBUFFER_EXT,0); glViewport(0,0,64,64); glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT); glEnable(GL_TEXTURE_2D); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); gm_texquad(0.0f,1.0f);}
GM_END(0, 0)
