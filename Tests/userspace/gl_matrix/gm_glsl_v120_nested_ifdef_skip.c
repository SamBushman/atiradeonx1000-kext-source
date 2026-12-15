/* gm_glsl_v120_nested_ifdef_skip.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #10 nested #if in skipped regions */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_nested_ifdef_skip", "#10 nested #if in skipped regions")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){\n#ifdef OUTER\n#ifdef INNER\n vec4 c=vec4(0.0);\n#else\n vec4 c=vec4(0.1);\n#endif\n#else\n#ifdef OTHER\n vec4 c=vec4(0.2);\n#else\n vec4 c=vec4(1.0,0.0,1.0,1.0);\n#endif\n#endif\n gl_FragColor=c; }"); gm_glsl_fullquad();
GM_END(0, 0)
