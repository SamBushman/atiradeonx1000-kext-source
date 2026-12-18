# Head image set (built from branch tips, not a merge) - Dec 18 2026, installed copy: G5 ~/rung3/swap_head/head/ (previous set kept in head_dec15_old/)

| file | md5 | source image / commit |
|---|---|---|
| gleng_GLEngine | ea5fcb98939e5a1fb6f04c77a482ce71 | ~/rung3/gleng_final1/gleng_link/GLEngine_rebuilt (built Dec 15 16:31, branch gleng-final1 tip 0fa1741a = convert-4args + #349; size 1820196 = 8998cb83gc 1820164 + 32 for #349; the build log is empty, so the match to the tip is by build time (after the tip commit 16:19), not by a recorded commit id) |
| libGLProgrammability.dylib | d485e1f5bd846dce2abeface7363b7b2 | ~/rung3/us_d230ada0/glprog/ (install-name build, not sbs/); d230ada0 contains 2cd07dc7 and the _lAddToTree restoration, equal to the g324-fix-lAddToTree tip for Userspace/libGLProgrammability |
| gld_ATIRadeonX1000GLDriver | bb5744bd26f772082a7071faca75f7e5 | unchanged from the Dec 15 head set; no source change in Userspace/ATIRadeonX1000GLDriver since f7ee837f |
| ga_ATIRadeonX1000GA | 82bb02313825fcbdada4cb72bccb5d6c | same (equals the gl2 GA) |
| va_ATIRadeonX1000VADriver | 76ef8913c42097a402cbe7a4896743c3 | same |
| libGL.dylib | 6b3df3d64ef030118eefdd23db4f2a9d | same (equals gl2) |

Scripts (Tools/): swap_us3.sh (gl2|stock|head, six userspace files only, DRY=1), loaded_check.sh (installed set by md5 + mapped images of a pid), perf_gl_userspace_compare.sh + perf_three_way.py, soak_head_run.sh, gamefps/s4_loops.sh, kdp_armed_check.sh; Tests/g5_precheck.sh.
Dry runs done Dec 18 (no file replaced): `sudo env DRY=1 sh swap_us3.sh head|gl2|stock` all 6 md5 verified; `sudo env DRY=1 sh swap_head.sh head|gl2|stock` all dry ok; sh -n on every script. Installed now: gl2 (loaded_check SET=gl2).
Not established: that gleng_final1 was built from exactly 0fa1741a (rebuild at the tip would settle it; costs a G5 build).
