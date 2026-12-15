/* gm_point_smooth_min_max.c - GL state matrix, category point. Expected to differ stock vs rebuilt on deviation: #132 point size min/max */
#include "gm_common.h"
GM_BEGIN("gm_point_smooth_min_max", "#132 point size min/max")
    {GLfloat a[3]={1,0,0}; glEnable(GL_POINT_SMOOTH); glPointParameterfv(GL_POINT_DISTANCE_ATTENUATION,a); glPointParameterf(GL_POINT_SIZE_MIN,6.0f); glPointParameterf(GL_POINT_SIZE_MAX,8.0f); glPointSize(2.0f); glColor3f(0.8f,0.4f,0.2f); glBegin(GL_POINTS); glVertex2f(-0.5f,-0.5f); glVertex2f(0.5f,0.0f); glEnd();}
GM_END(0, 0)
