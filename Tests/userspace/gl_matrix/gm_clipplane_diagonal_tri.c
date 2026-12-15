/* gm_clipplane_diagonal_tri.c - GL state matrix, category clipplane. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_clipplane_diagonal_tri", "none")
    {GLdouble pl[4]={1,1,0,0.0}; glClipPlane(GL_CLIP_PLANE0,pl); glEnable(GL_CLIP_PLANE0); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_TRIANGLES); glVertex2f(-0.9f,-0.9f); glVertex2f(0.9f,-0.9f); glVertex2f(0.0f,0.9f); glEnd();}
GM_END(0, 0)
