/* gm_misc_sample_alpha_to_coverage.c - GL state matrix, category misc. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_misc_sample_alpha_to_coverage", "none")
    glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE_ARB); gm_dst(); gm_src(0.0f);
GM_END(0, 0)
