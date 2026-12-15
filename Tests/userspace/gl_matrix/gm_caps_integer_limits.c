/* gm_caps_integer_limits.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #8 (MAX_DRAW_BUFFERS) others expected equal */
#include "gm_common.h"
GM_BEGIN("gm_caps_integer_limits", "#8 (MAX_DRAW_BUFFERS) others expected equal")
    {GLint v; int i; static const GLenum q[]={GL_MAX_TEXTURE_SIZE,GL_MAX_3D_TEXTURE_SIZE,GL_MAX_CUBE_MAP_TEXTURE_SIZE,GL_MAX_TEXTURE_UNITS,GL_MAX_TEXTURE_IMAGE_UNITS_ARB,GL_MAX_VERTEX_ATTRIBS_ARB,GL_MAX_DRAW_BUFFERS_ARB,GL_MAX_COLOR_ATTACHMENTS_EXT,GL_MAX_VARYING_FLOATS_ARB,GL_MAX_TEXTURE_COORDS_ARB,GL_MAX_VERTEX_UNIFORM_COMPONENTS_ARB,GL_MAX_FRAGMENT_UNIFORM_COMPONENTS_ARB,GL_MAX_RENDERBUFFER_SIZE_EXT,GL_MAX_LIGHTS,GL_MAX_CLIP_PLANES}; for(i=0;i<(int)(sizeof q/sizeof q[0]);i++){ v=-1; glGetIntegerv(q[i],&v); gm_mix_int(v);} glGetError();} gm_dst();
GM_END(0, 0)
