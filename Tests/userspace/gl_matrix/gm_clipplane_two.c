/* gm_clipplane_two.c - GL state matrix, category clipplane. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clipplane_two", "none")
    {GLdouble p0[4]={1,0,0,0.2},p1[4]={0,-1,0,0.3}; glClipPlane(GL_CLIP_PLANE0,p0); glClipPlane(GL_CLIP_PLANE1,p1); glEnable(GL_CLIP_PLANE0); glEnable(GL_CLIP_PLANE1); gm_quad(-0.9f,-0.9f,0.9f,0.9f,0.8f,0.4f,0.2f,1.0f);}
GM_END(0, 0)
