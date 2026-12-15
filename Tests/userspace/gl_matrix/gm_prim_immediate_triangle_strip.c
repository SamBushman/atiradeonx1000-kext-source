/* gm_prim_immediate_triangle_strip.c - GL state matrix, category prim. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_prim_immediate_triangle_strip", "none")
    glPointSize(3.0f); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_TRIANGLE_STRIP); glVertex2f(-0.8f,-0.8f); glVertex2f(-0.2f,-0.8f); glVertex2f(-0.2f,-0.2f); glVertex2f(-0.8f,-0.2f); glVertex2f(0.2f,0.3f); glVertex2f(0.8f,0.5f); glVertex2f(0.4f,0.9f); glVertex2f(-0.4f,0.7f); glEnd();
GM_END(0, 0)
