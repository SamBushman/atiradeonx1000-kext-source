/* gm_caps_drawbuffers_four_status.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #8 4 draw buffers accepted (stock: error) */
#include "gm_common.h"
GM_BEGIN("gm_caps_drawbuffers_four_status", "#8 4 draw buffers accepted (stock: error)")
    {GLuint fb,t[4]; int i; GLenum bufs[4]={GL_COLOR_ATTACHMENT0_EXT,GL_COLOR_ATTACHMENT1_EXT,GL_COLOR_ATTACHMENT2_EXT,GL_COLOR_ATTACHMENT3_EXT}; glGenFramebuffersEXT(1,&fb); glGenTextures(4,t); glBindFramebufferEXT(GL_FRAMEBUFFER_EXT,fb); for(i=0;i<4;i++){ glBindTexture(GL_TEXTURE_2D,t[i]); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,16,16,0,GL_RGBA,GL_UNSIGNED_BYTE,gm_zero); glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT,bufs[i],GL_TEXTURE_2D,t[i],0);} gm_mix_int((int)glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT)); glGetError(); glDrawBuffers(4,bufs); gm_mix_int((int)glGetError()); glBindFramebufferEXT(GL_FRAMEBUFFER_EXT,0);} gm_dst();
GM_END(0, 0)
