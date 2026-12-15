/* gm_logicop_op_copy_inverted.c - GL state matrix, category logicop. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_logicop_op_copy_inverted", "none")
    gm_dst(); glEnable(GL_COLOR_LOGIC_OP); glLogicOp(GL_COPY_INVERTED); gm_src(0.0f);
GM_END(0, 0)
