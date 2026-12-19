# GLDriver `vsDisassemble` stock 0xd002c (728 B) vs head 0xdaa60 (0xdae70 end, 1040 B): arm-by-arm site comparison (fork F, Dec 19, static, hand-verified on the Capstone disassembly)
Files: stock_vsDisassemble_d002c.dis, head_vsDisassemble_daa60.dis (callee names from the ledger / head symbols; format strings read from the images).
**Result: every merged or renumbered printf site passes, in r5..r9, exactly the values the stock arm passes. The only differences are extra varargs registers (r8..r10) nothing consumes, and the frame size. No defect found.**

## Why 11 vs 10 `scDisasmPrintf` sites
The stock math-engine arm's 2nd printf (d02a8, fmt `%s %-10s%-15s`, r5=partBuf r6=dest r7=src1) and the `sourceCount==1` arm's printf (d01d0, same fmt, same three args) are ONE site in the head: shared tail 0xdadc0 (`mr r6,r30; mr r7,r31; ...; bl scDisasmPrintf`), entered by fall-through from the math arm (dadb0: r4=fmt `%s %-10s%-15s`, r5=partBuf, r3=ctx) and by `b 0xdadc0` from the `==1` arm (dabc4..dabe0: strlen(dest) + comma, r4=same fmt, r5=partBuf, r3=ctx). Same fmt string address (0x1cd91c) in both entries. 11 - 1 = 10.

## Register map (stock -> head) of the locals, identical stack offsets in both frames
flag word sp+0x38 (stock operand `addi r6,r1,0x38`, head r27) | type sp+0x3c (r18 / r21) | src1 text sp+0x40 (r21 / r31 = r27+8) | partBuf sp+0x56 (r27 / r23) | src3 sp+0x6c (r15 / r16) | src2 sp+0x82 (r19 / r17 = r27+0x4a) | dest sp+0x98 (r23 = r24 / r30 = r27+0x60) | instruction ptr (r30 / r26) | count (r20 / r18).

## Site table (fmt = what the format string consumes; args r5.. as passed)
| arm | stock site | head site | fmt (both) | stock args | head args | same? |
|---|---|---|---|---|---|---|
| banner 1/3 | d0060, d007c | daaa4, daaf0 | `;*****...` | none | extras only (fmt has no conversion) | yes |
| title | d0070 | daacc | `; VS Disassembly` | none | extras only | yes |
| line-decode failed (r3!=0 from vsDisassembleLine) | d02c4 (r30 += 0x10) | dae0c (r26 += 0x10) | `%s` | r5=partBuf | r5=r23=partBuf | yes |
| flag==0, type==0 | d01a8 | dac20 | `%s %-10s` | partBuf, dest | r5=r23, r6=r30 | yes |
| flag==0, type==1 | d01d0 (comma on dest) | dabc4..dabe0 -> tail dadd4 (comma on dest at +0x60) | `%s %-10s%-15s` | partBuf, dest, src1 | r5=r23, r6=r30, r7=r31 | yes (merged) |
| flag==0, type==2 | d0208 (commas dest, src1) | dac7c (commas dest +0x60, src1 +8) | `%s %-10s%-15s%-15s` | partBuf, dest, src1, src2(r19) | r5..r8 = r23,r30,r31,r17 | yes |
| flag==0, type other (3, <0, >2) | d018c (commas dest, src1, src2) | dacec (commas +0x60, +8, +0x4a) | `%s %-10s%-15s%-15s%s` | partBuf, dest, src1, src2, src3(r15) | r5..r9 = r23,r30,r31,r17,r16 | yes |
| flag!=0 math, 1st | d0274 (commas dest, src1) | dad94 (commas dest, src1) | `%s %-10s%-15s%-15s` | partBuf, dest(r24), src1(r25), src2(r17) | r5..r8 = r23,r30,r31,r28(=r27+0x4a) | yes |
| flag!=0 math, 2nd | d02a8 | dadd4 (shared tail) | `%s %-10s%-15s` | partBuf, dest, src1 | r5,r6,r7 = r23,r30,r31 | yes (merged) |
| final | d02e0 | dae50 | `` (empty) | none | extras only | yes |
Type dispatch is equivalent: stock `cmpwi 1; beq; cmplwi 1; blt (==0); cmpwi 2; beq; else`, head `==1; ==0; ==2; else`. Comma stores are `sth 0x2c00` at strlen(buf) of the same buffers in the same arms (counts: stock 8 strlen, head 8). Operand-decode calls identical in both paths: DestOperand(ctx, ip, destbuf); SourceOperand x3 (flag==0) or x2 (math, then MathOpcode(ctx, ip, partBuf, dest, src1) whose result is the new ip); instruction pointer update after the standard arms = the 3rd SourceOperand result in both. The `type` word is read after the operand decodes in both.
Counts: vsDisassembleLine 1/1, DestOperand 2/2, SourceOperand 5/5, MathOpcode 1/1, strlen 8/8.

## Extra arguments (head only): all benign
Head `vsDisassemble` carries 8 incoming register args (corpus signature argR10 etc.) and forwards r6..r10 junk to printf / DestOperand / vsDisassembleLine as extra varargs; stock passes whatever its registers hold. Checked consumers:
* `scDisasmPrintf`: every format above consumes at most r5..r9 (the 5-conversion fmt uses r5..r9); r10 and the extra r8/r9 of the shorter formats are never consumed.
* `vsDisasmDestOperand` r6..r10: only forwarded to `printf("%d", value, ...)` - one conversion.
* `vsDisassembleLine` r8..r10: stock never reads incoming r8..r10 (disassembly of 0xcff30: only a fresh `lwz r9`); head forwards them (da93c/da940, da9a8..da9f0) into `vsdisPrintFlowInstruction` and `printf("%3d:")`. `vsdisPrintFlowInstruction(.., argR8, argR9, argR10)`: argR8 is overwritten (`argR8 = labelEntry[3]`, corpus part_018.c) before it is a printf value, argR9/argR10 are trailing extras of formats that consume <= 4 values. No format consumes an incoming junk register.

## callflow rev10 DIFFERENT rows for this row = site-pairing artefacts
callflow pairs sites in address order; stock has 11 sites and head 10 because of the merge above, so rows `d02a8/dae0c`, `d02c4/dae50`, `d02e0 stock-only` are mis-pairings (e.g. stock d02a8 is paired to the head `%s` site dae0c). The two `EXTRA:r8/r9` rows at vsDisassembleLine are the junk-forwarding above. Per the hand comparison the row has no real divergence; callflow needs site pairing by (callee, format string / reaching path) instead of ordinal for merged tails - noted for rev11 (tail-merge aware pairing).
UNKNOWN: runtime confirmation beyond the existing VERIFIED-DIFFERENTIAL evidence (gldptr_rz solo 43/43 blocks, plain rerun 0/150) - this is a static review only.
