/* gm_light_colormaterial.c - GL state matrix, category light. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_light_colormaterial", "none")
    {GLfloat p[4]={0,0,1,0}; glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); glLightfv(GL_LIGHT0,GL_POSITION,p); glEnable(GL_COLOR_MATERIAL); glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE); glNormal3f(0,0,1); glColor3f(0.8f,0.6f,0.4f); glBegin(GL_QUADS); glVertex3f(-0.9f,-0.9f,0); glVertex3f(0.9f,-0.9f,0); glVertex3f(0.9f,0.9f,0); glVertex3f(-0.9f,0.9f,0); glEnd();}
GM_END(0, 0)
