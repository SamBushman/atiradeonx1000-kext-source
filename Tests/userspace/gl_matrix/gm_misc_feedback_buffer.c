/* gm_misc_feedback_buffer.c - GL state matrix, category misc. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_misc_feedback_buffer", "none")
    {GLfloat fb[64]; int i,n; glFeedbackBuffer(64,GL_3D_COLOR,fb); glRenderMode(GL_FEEDBACK); gm_quad(-0.5f,-0.5f,0.5f,0.5f,0.8f,0.4f,0.2f,1.0f); n=glRenderMode(GL_RENDER); glClearColor(n/32.0f,0,0,1); glClear(GL_COLOR_BUFFER_BIT); for(i=0;i<n&&i<8;i++) { glRasterPos2f(-0.9f+i*0.2f,0.0f); }}
GM_END(0, 0)
