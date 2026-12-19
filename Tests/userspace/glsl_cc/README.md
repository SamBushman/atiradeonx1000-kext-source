# GLSL whole-stack compile comparison (fork G, Dec 19)
glslcc.c: for every corpus file (F's Tests/userspace/glsl_corpus on perf-p2 a2a55bf1: 155 .frag + 17 .vert) runs glCreateShaderObjectARB/glShaderSourceARB/glCompileShaderARB/glGetInfoLogARB, links against a trivial partner shader, prints link status + info log + active uniforms/attributes (name,size,type,location) + validate status + glGetError. Deterministic text, one block per file; diff two runs.
Build (G5): `gcc-7 -O1 -w -o glslcc glslcc.c -framework OpenGL -framework ApplicationServices` (ld64 PATH prereq). Runs over plain ssh (CGL context on the main display); full corpus takes < 100 s.
baseline_gl2_installed.txt = run on the currently installed GL 2.1 backport set (GL_VERSION 2.1 ATI-1.4.19, GLSL 1.20): 172 files, 97 compile OK / 75 ERROR.
us_swap.sh = USERSPACE-ONLY reversible swap (no kext, no reboot), see header. Plan: backup once -> stock -> run -> rebuilt -> run -> restore -> verify md5 == backup.
