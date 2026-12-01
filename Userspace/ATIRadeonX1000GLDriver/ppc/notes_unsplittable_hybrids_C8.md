# Round 8, agent C: proposed source fixes (not applied)

## proposed source fixes

1. `RegAlloc__buildClassTables` (part_041.c line ~585): the format string reads `"Register puVar7 : Repartition -> %d physical + %d virtual = %d regs\n"`.
   The stock string (data/cstrings.c `cstr_1a9e2c`, 0x1a9e2c, 73 bytes) is `"Register allocation : Repartition -> %d physical + %d virtual = %d regs\n"`.
   Root cause: commit 0206740d (revert of the multi-role `arena`/`allocation` rows of names_W5.tsv) replaced the identifier `allocation` by the placeholder `puVar7` also INSIDE this string literal.
   Fix: put `allocation` back in the literal (source change; the rebuilt driver currently logs a different text from stock). This is the only placeholder text left in the 16 functions of list C.
