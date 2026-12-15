/* gm_light_two_side.c - GL state matrix, category light. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_light_two_side", "none")
    {GLfloat p[4]={0,0,1,0},bm[4]={0.9f,0.1f,0.1f,1}; glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); glLightfv(GL_LIGHT0,GL_POSITION,p); glLightModeli(GL_LIGHT_MODEL_TWO_SIDE,1); glMaterialfv(GL_BACK,GL_DIFFUSE,bm); glFrontFace(GL_CW); glNormal3f(0,0,1); glColor3f(0.8f,0.6f,0.4f); glBegin(GL_QUADS); glVertex3f(-0.9f,-0.9f,0); glVertex3f(0.9f,-0.9f,0); glVertex3f(0.9f,0.9f,0); glVertex3f(-0.9f,0.9f,0); glEnd();}
GM_END(0, 0)
