/* gm_polyoffset_enable_point.c - GL state matrix, category polyoffset. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_polyoffset_enable_point", "none")
    glEnable(GL_DEPTH_TEST); gm_quadz(-0.9f,-0.9f,0.9f,0.9f,0.0f,0.8f,0.4f,0.2f,1.0f); glEnable(GL_POLYGON_OFFSET_POINT); glPolygonOffset(-1.0f,-1.0f); glPolygonMode(GL_FRONT_AND_BACK,GL_POINT); glDepthFunc(GL_LEQUAL); glColor3f(0.3f,0.6f,0.9f); glBegin(GL_TRIANGLES); glVertex3f(-0.9f,-0.9f,0.0f); glVertex3f(0.9f,-0.9f,0.0f); glVertex3f(0.0f,0.9f,0.0f); glEnd();
GM_END(1, 0)
