/* gm_fog_hint_nicest.c - GL state matrix, category fog. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_fog_hint_nicest", "none")
    {GLfloat fc[4]={0.9f,0.8f,0.1f,1.0f}; glHint(GL_FOG_HINT,GL_NICEST); glEnable(GL_FOG); glFogi(GL_FOG_MODE,GL_LINEAR); glFogf(GL_FOG_START,0.0f); glFogf(GL_FOG_END,2.0f); glFogfv(GL_FOG_COLOR,fc); glMatrixMode(GL_PROJECTION); glOrtho(-1,1,-1,1,0.0,2.0); glMatrixMode(GL_MODELVIEW); glTranslatef(0,0,-1.0f); gm_quadz(-0.9f,-0.9f,0.9f,0.9f,0.5f,0.2f,0.3f,0.8f,1.0f);}
GM_END(0, 0)
