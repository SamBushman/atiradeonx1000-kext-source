/* gm_fog_mode_linear.c - GL state matrix, category fog. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_fog_mode_linear", "none")
    {GLfloat fc[4]={0.9f,0.8f,0.1f,1.0f}; glEnable(GL_FOG); glFogi(GL_FOG_MODE,GL_LINEAR); glFogfv(GL_FOG_COLOR,fc); glFogf(GL_FOG_START,0.0f); glFogf(GL_FOG_END,2.0f); glMatrixMode(GL_PROJECTION); glOrtho(-1,1,-1,1,0.0,2.0); glMatrixMode(GL_MODELVIEW); glTranslatef(0,0,-1.0f); glColor3f(0.2f,0.3f,0.8f); glBegin(GL_QUADS); glVertex3f(-0.9f,-0.9f,0.5f); glVertex3f(0.9f,-0.9f,-0.5f); glVertex3f(0.9f,0.9f,-0.5f); glVertex3f(-0.9f,0.9f,0.5f); glEnd();}
GM_END(0, 0)
