/* gm_caps_extension_flags.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #8 #9 #16 advertisement */
#include "gm_common.h"
GM_BEGIN("gm_caps_extension_flags", "#8 #9 #16 advertisement")
    {const char *e=(const char*)glGetString(GL_EXTENSIONS); gm_mix_int(strstr(e,"GL_ARB_texture_non_power_of_two")!=0); gm_mix_int(strstr(e,"GL_ARB_draw_buffers")!=0); gm_mix_int(strstr(e,"GL_EXT_texture_sRGB")!=0);} gm_dst();
GM_END(0, 0)
