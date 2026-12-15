/* gm_clipplane_one.c - GL state matrix, category clipplane. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clipplane_one", "none")
    {GLdouble pl[4]={1,0,0,0.2}; glClipPlane(GL_CLIP_PLANE0,pl); glEnable(GL_CLIP_PLANE0); gm_quad(-0.9f,-0.9f,0.9f,0.9f,0.8f,0.4f,0.2f,1.0f);}
GM_END(0, 0)
