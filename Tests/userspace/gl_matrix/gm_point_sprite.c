/* gm_point_sprite.c - GL state matrix, category point. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_point_sprite", "none")
    glEnable(GL_POINT_SPRITE_ARB); glTexEnvi(GL_POINT_SPRITE_ARB,GL_COORD_REPLACE_ARB,GL_TRUE); glPointSize(24.0f); glDisable(GL_TEXTURE_2D); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_POINTS); glVertex2f(0.0f,0.0f); glEnd();
GM_END(0, 0)
