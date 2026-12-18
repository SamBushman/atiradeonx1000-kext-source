# ppc_incoming_arg_check results (Dec 18, fork F)
Rule and limits: see the docstring of Tests/userspace/ppc_incoming_arg_check.py. One `.txt` per image (`--all`: every judged/not-judged function; last line = summary, then exit code).
Images: stock = /Library/ATIRadeonX1000-Rebuilt/stock; head = ~/rung3/swap_head/head (ea5fcb98); e444195c / 9b2501ba / 11fe9981 = G's #351/#352 builds (md5 56f07a9f..., f19015b7..., 3b8fd502...).
Known limitations (follow-up): stores through registers other than r1/r30/r31 are not seen; frame-pointer aliases only survive joins when defined in the prologue; the caller-reservation proxy for head-only functions is the passed-argument high-water of each caller; 1206 GLDriver, 378 GLEngine, 406 glprog functions have neither twin nor direct caller (NOT-JUDGED).
