/* gm_misc_occlusion_query.c - GL state matrix, category misc. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_misc_occlusion_query", "none")
    {GLuint q,n=0,ok=0; glGenQueries(1,&q); glBeginQuery(GL_SAMPLES_PASSED_ARB,q); gm_quad(-0.5f,-0.5f,0.5f,0.5f,0.8f,0.4f,0.2f,1.0f); glEndQuery(GL_SAMPLES_PASSED_ARB); glGetQueryObjectuivARB(q,GL_QUERY_RESULT_ARB,&n); glClearColor((n>0)?1.0f:0.0f,(n==1024)?1.0f:0.0f,0,1); glClear(GL_COLOR_BUFFER_BIT);}
GM_END(0, 0)
