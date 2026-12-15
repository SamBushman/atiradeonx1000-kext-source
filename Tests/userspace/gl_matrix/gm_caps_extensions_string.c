/* gm_caps_extensions_string.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #19 extension advertisement (#8 #9 #16) */
#include "gm_common.h"
GM_BEGIN("gm_caps_extensions_string", "#19 extension advertisement (#8 #9 #16)")
    gm_mix_str((const char*)glGetString(GL_EXTENSIONS)); gm_dst();
GM_END(0, 0)
