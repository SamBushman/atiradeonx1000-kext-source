/* gm_point_attenuation.c - GL state matrix, category point. Expected to differ stock vs rebuilt on deviation: #216/#132 attenuated point size */
#include "gm_common.h"
GM_BEGIN("gm_point_attenuation", "#216/#132 attenuated point size")
    {GLfloat a[3]={0,0,1}; glPointParameterfv(GL_POINT_DISTANCE_ATTENUATION,a); glPointParameterf(GL_POINT_SIZE_MIN,1.0f); glPointParameterf(GL_POINT_SIZE_MAX,32.0f); glPointSize(8.0f); glMatrixMode(GL_PROJECTION); glOrtho(-1,1,-1,1,0.0,10.0); glMatrixMode(GL_MODELVIEW); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_POINTS); glVertex3f(-0.5f,-0.5f,-2.0f); glVertex3f(0.5f,0.0f,-4.0f); glEnd();}
GM_END(0, 0)
