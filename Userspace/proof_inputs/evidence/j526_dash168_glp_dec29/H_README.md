# j526 glprog dash168 batch: image-of-record check and a/b rule (fork H, G5 Dec 29 ~07:20)
## Image check, done by H (not cited from G's README)
Run image (G5 ~/rung3/us_f7e3be71/sbs/libGLProgrammability.dylib) md5 17b6fbb0583d1ae108e00a0e9f4421c4; head of record (G5 ~/rung3/us_f7e3be71/glprog/libGLProgrammability.dylib) md5 076704cfcf75f51640eee95f7fe2d8c8; both read byte for byte (copied to the dev box and re-md5ed there), size 1169280 each.
Mach-O header: magic/cpu/filetype/flags equal, ncmds 7 in both; only sizeofcmds differs (head 1324, run 1296). Load commands: 6 of 7 byte-identical (3 LC_SEGMENT, SYMTAB, DYSYMTAB, another); LC_ID_DYLIB (cmd 0xd) differs (head 116 bytes, install name /System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries/libGLProgrammability.dylib; run 88 bytes, /Users/bushmas/rung3/us_f7e3be71/sbs/libGLProgrammability.dylib), so later commands sit 28 bytes earlier in the run image.
Byte compare over the whole file: 202 differing bytes, ALL at file offsets 0x17..0x545 (the sizeofcmds word and the shifted load commands); from 0x548 to the end of file 0 differing bytes (the __TEXT code, __DATA and __LINKEDIT are byte-identical; the first non-zero byte after the load commands is at 0x1150 in both). The whole-segment __TEXT compare shows DIFFER only because __TEXT spans the file header at offset 0. __DATA and __LINKEDIT segment bytes are identical.
Conclusion: code/data identical, header differs only by the LC_ID_DYLIB install name; matches G's report (also 202 bytes).
## a/b byte-identity rule (per row)
a and b outputs are not identical at file level: 10 differing lines on head, 10 on same, 18 on rot, all mode-0 AT lines (SIGALRM st=14 vs SIGSEGV st=11, or one digest 00000000). They belong to 5 rows (trial numbers):
- TIntermediate__postProcess: rot 255
- TPPStreamCompiler__AddOperation: head 209, same 87, rot 87
- _PPParserMacroSetSearchString: head 27, 127; same 6, 127
- _PPParserScopeRemoveIdentifier: rot 117
- _PPParserScopeRemoveMacro: head 42, 108; same 119, 245; rot 36, 119, 163, 167, 168, 245
The 22 credited rows have ZERO lines in the a-vs-b diff on head, same and rot (checked by row name). _PPParserScopeRemoveIdentifier passed every other gate and was excluded for this reason. The 5 rows are not credited. (j526 eval: 55 rows, 22 PASS and identical, 1 excluded, 32 fail.)
## Real-DT row
_BlockAddPredecessor (real DT 2, same DT 0, rot both-normal 2): both DT trials are st=0 both sides, equal digest, only r3 differs (heap-pointer-like values 01b008c4 vs 01b00810, 01b00784 vs 01b00780). Sent to G for classification. Not credited.
