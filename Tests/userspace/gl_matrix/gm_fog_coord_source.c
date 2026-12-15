/* gm_fog_coord_source.c - GL state matrix, category fog. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_fog_coord_source", "none")
    {GLfloat fc[4]={0.9f,0.8f,0.1f,1.0f}; glEnable(GL_FOG); glFogi(GL_FOG_MODE,GL_LINEAR); glFogf(GL_FOG_START,0.0f); glFogf(GL_FOG_END,1.0f); glFogfv(GL_FOG_COLOR,fc); glFogi(GL_FOG_COORD_SRC,GL_FOG_COORD); glColor3f(0.2f,0.3f,0.8f); glBegin(GL_QUADS); glFogCoordf(0.0f); glVertex2f(-0.9f,-0.9f); glFogCoordf(1.0f); glVertex2f(0.9f,-0.9f); glFogCoordf(1.0f); glVertex2f(0.9f,0.9f); glFogCoordf(0.0f); glVertex2f(-0.9f,0.9f); glEnd();}
GM_END(0, 0)
