/* gm_depth_test_off_order.c - GL state matrix, category depth. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_depth_test_off_order", "none")
    gm_quadz(-0.9f,-0.9f,0.3f,0.3f,0.5f,0.8f,0.4f,0.2f,1.0f); gm_quadz(-0.3f,-0.3f,0.9f,0.9f,-0.5f,0.3f,0.6f,0.9f,1.0f);
GM_END(1, 0)
