/* gm_line_smooth.c - GL state matrix, category line. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_line_smooth", "none")
    glEnable(GL_LINE_SMOOTH); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); glLineWidth(2.0f); glColor4f(0.8f,0.4f,0.2f,1.0f); glBegin(GL_LINES); glVertex2f(-0.9f,-0.5f); glVertex2f(0.9f,0.5f); glEnd();
GM_END(0, 0)
