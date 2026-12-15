# GL state matrix: notes (fork G, Dec 15 2026)

## Layout
`gen_matrix.py` writes `gm_<category>_<case>.c` (432 programs) + `programs.tsv`; `gm_common.h` is the shared harness (CGL pbuffer 64x64, depth 24, stencil 8; prints `GMRESULT name color=.. [depth=..] [stencil=..] [aux=..] err=.. glsl=.. devs=..`).
`run_matrix.sh [-b] [-n PATTERN] OUTDIR` builds into OUTDIR/bin and runs each program with a watchdog (kill by PID). **Stability gate**: pass 1 in name order, pass 2 in reverse order (other GL work in between); a program counts only if both give the same hash, otherwise `results.tsv` shows `UNSTABLE:<h1>/<h2>` and the name is listed in `unstable.txt`.
`results.tsv` columns: name, hash (`color[:depth][:stencil][:aux]:err:glsl`), rc.

## Undefined-data findings (why 4 programs changed between sessions)
1. **glClear into a freshly attached FBO colour texture is ignored** (`tool_decode_fbo1 0`): the texture keeps the data of an earlier process (stale video memory), although glTexImage2D uploaded zeros. A full-viewport fixed-function quad (`tool_decode_fbo1 1`) or shader draw (`3`) defines every texel. With 4 attachments (`tool_decode_mrt`) neither the first clear nor a fixed-function prime quad reached the edge texels; only the MRT shader draw did.
2. **Delete + recreate FBO/texture in one process** (`tool_decode_fbo1 3 2 1 0`): the second and later FBOs show the first one's content; nothing drawn into them is visible. 
3. A texture left with the default mipmapped MIN_FILTER (no mipmap levels) used as a colour attachment made `gm_misc_fbo_color` nondeterministic (UNSTABLE every run); setting NEAREST/NEAREST at creation makes it stable (3 sessions, same hash).
4. `gm_pixels_bitmap` read 64 bytes from a 16-byte bitmap (UNPACK_ALIGNMENT 4, 8-pixel rows); now alignment 1. `gm_array_interleaved` passed 5 floats per vertex to `GL_C3F_V3F` (6 needed); fixed.
Not established: whether 1-2 are also in the Apple stock driver (the stock set has not been run on these decode programs). They are present in the installed gl2 set.

## Sensitivity (control)
The older `gl2/pre_dec10` set matches the gl2 set on all 416 original programs: the deviations D01-D31 are all present in both sets, so no program can tell them apart. Differences exist only against the stock set (strings, caps, error codes, GLSL 1.20 compile status: `gm_caps_*` programs, hashed through `aux=`) and against a mutated driver. A trustworthy zero-diff needs one of those two controls.

## Known UNSTABLE programs (installed gl2 set, Dec 15) and the runner source list
- `gm_glsl_mrt_fragdata` and `gm_misc_fbo_mrt_four` are reported UNSTABLE by the stability gate on every run (two passes, opposite order). Cause (shown with `tool_decode_mrt` / `tool_decode_fbo1`, see items 1-2 above): clears and draws into freshly attached FBO colour textures are not reliably taken, so an attachment shows the content of an earlier process. This cannot be removed by changing the program (all defined-data fixes are in); the instability IS the driver result and is kept in the matrix as UNSTABLE, not hidden. Not established whether stock/head show it too (coordinator: head == gl2 on all stable programs).
- `tool_decode_mrt` and `tool_decode_fbo1` are analysis tools, not matrix programs (renamed from gm_decode_*, which had made a second runner tree count 434 instead of 432 and left them NORESULT). `run_matrix.sh` now refuses to run when the number of gm_*.c differs from the lines of programs.tsv (432), so every set is run from the same list. The G5 directory ~/g5logs/dev15/gl_matrix was an older 416-program tree; use a fresh checkout of this directory.
