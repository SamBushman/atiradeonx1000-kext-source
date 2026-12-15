/* gm_line_width_1.c - GL state matrix, category line. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_line_width_1", "none")
    glLineWidth(1.0f); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_LINES); glVertex2f(-0.9f,-0.5f); glVertex2f(0.9f,0.5f); glVertex2f(-0.9f,0.5f); glVertex2f(0.9f,-0.2f); glEnd();
GM_END(0, 0)
