/* gm_light_spot.c - GL state matrix, category light. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_light_spot", "none")
    {GLfloat p[4]={0,0,2,1},d[3]={0,0,-1}; glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); glLightfv(GL_LIGHT0,GL_POSITION,p); glLightfv(GL_LIGHT0,GL_SPOT_DIRECTION,d); glLightf(GL_LIGHT0,GL_SPOT_CUTOFF,30.0f); glLightf(GL_LIGHT0,GL_SPOT_EXPONENT,4.0f); glNormal3f(0,0,1); glColor3f(0.8f,0.6f,0.4f); glBegin(GL_QUADS); glVertex3f(-0.9f,-0.9f,0); glVertex3f(0.9f,-0.9f,0); glVertex3f(0.9f,0.9f,0); glVertex3f(-0.9f,0.9f,0); glEnd();}
GM_END(0, 0)
