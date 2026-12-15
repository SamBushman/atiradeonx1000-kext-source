/* gm_glsl_fog_builtin.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_fog_builtin", "none")
    {GLfloat fc[4]={0.9f,0.8f,0.1f,1.0f}; glFogfv(GL_FOG_COLOR,fc); glFogf(GL_FOG_START,0.0f); glFogf(GL_FOG_END,2.0f); gm_prog("void main(){ gl_Position=ftransform(); gl_FogFragCoord=gl_Vertex.x+1.0; gl_FrontColor=gl_Color; }","void main(){ float f=clamp((gl_Fog.end-gl_FogFragCoord)*gl_Fog.scale,0.0,1.0); gl_FragColor=mix(gl_Fog.color,gl_Color,f); }");} gm_glsl_fullquad();
GM_END(0, 0)
