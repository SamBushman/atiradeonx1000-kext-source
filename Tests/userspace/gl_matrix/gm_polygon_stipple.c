/* gm_polygon_stipple.c - GL state matrix, category polygon. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_polygon_stipple", "none")
    {GLubyte pat[128]; int i; for(i=0;i<128;i++) pat[i]=(i&4)?0xaa:0x55; glEnable(GL_POLYGON_STIPPLE); glPolygonStipple(pat); gm_quad(-0.9f,-0.9f,0.9f,0.9f,0.8f,0.4f,0.2f,1.0f);}
GM_END(0, 0)
