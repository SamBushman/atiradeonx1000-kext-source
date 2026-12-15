/* gm_caps_version_strings.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #17/#18 version strings */
#include "gm_common.h"
GM_BEGIN("gm_caps_version_strings", "#17/#18 version strings")
    gm_mix_str((const char*)glGetString(GL_VERSION)); gm_mix_str((const char*)glGetString(0x8B8C)); gm_mix_str((const char*)glGetString(GL_RENDERER)); gm_mix_str((const char*)glGetString(GL_VENDOR)); gm_dst();
GM_END(0, 0)
