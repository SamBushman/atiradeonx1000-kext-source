/* gm_line_stipple.c - GL state matrix, category line. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_line_stipple", "none")
    glEnable(GL_LINE_STIPPLE); glLineStipple(2,0x0f0f); glLineWidth(2.0f); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_LINES); glVertex2f(-0.9f,-0.5f); glVertex2f(0.9f,0.5f); glEnd();
GM_END(0, 0)
