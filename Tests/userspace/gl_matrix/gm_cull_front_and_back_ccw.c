/* gm_cull_front_and_back_ccw.c - GL state matrix, category cull. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_cull_front_and_back_ccw", "none")
    glEnable(GL_CULL_FACE); glCullFace(GL_FRONT_AND_BACK); glFrontFace(GL_CCW); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_TRIANGLES); glVertex2f(-0.9f,-0.9f); glVertex2f(0.0f,-0.9f); glVertex2f(-0.45f,0.0f); glEnd(); glColor3f(0.3f,0.6f,0.9f); glBegin(GL_TRIANGLES); glVertex2f(0.0f,0.1f); glVertex2f(-0.45f,0.9f); glVertex2f(0.9f,0.5f); glEnd();
GM_END(0, 0)
