/* gm_glsl_v120_pointcoord.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #14 gl_PointCoord */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_pointcoord", "#14 gl_PointCoord")
    glEnable(GL_POINT_SPRITE_ARB); glTexEnvi(GL_POINT_SPRITE_ARB,GL_COORD_REPLACE_ARB,GL_TRUE); glPointSize(32.0f); gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nvoid main(){ gl_FragColor=vec4(gl_PointCoord,0.0,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
