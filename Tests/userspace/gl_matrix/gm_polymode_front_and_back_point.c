/* gm_polymode_front_and_back_point.c - GL state matrix, category polymode. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_polymode_front_and_back_point", "none")
    glPolygonMode(GL_FRONT_AND_BACK,GL_POINT); glPointSize(3.0f); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_TRIANGLES); glVertex2f(-0.9f,-0.9f); glVertex2f(0.5f,-0.9f); glVertex2f(-0.2f,0.6f); glEnd();
GM_END(0, 0)
