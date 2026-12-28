#!/usr/bin/env python3
"""Classify every NOCALL (non-call) residual row of sites_*.tsv by the origin of its base register (evidence cited). Unknown function => hard error."""
import sys, re, collections
CLS = {
 'gldGrowProgramHashTable': ('PROGRAM-CACHE-ENTRY', 'base = *(ctx+0x1e60) + idx*0x3754 (decompile part_006.c:8705+: programEntries = *(glContext+0x1e60); entryPtr = programEntries + entryIndex*0x3754; fields 0x1544..0x15c8 are the 0x84-byte hash key); values only xor/rotate-hashed or sthx-stored as bucket indexes; head origin addi@0x4d6d4; bctrl@0x4d86c is (**(ctx+0xc)) the allocator'),
 'gldLookupProgramVariant': ('PROGRAM-CACHE-ENTRY', 'base = entries + idx*0x3754 (head 0x4dac0 mulli r0,r11,0x3754; add r9,r6,r0; lwz r2,0x1544(r9); stock 0x4be1c..0x4be28); fields compared with ctx+0x18a8..0x18b4 (cmpw); the bl rows are _memcpy(entry+0x1544, ctx+0x18a4, 0x84) (decompile part_006.c:8986; stock 0x4c0c8 lwz r3,0x1e5c(r30); 0x4c0cc addi r3,r3,0x1544)'),
 'gldInitProgramCacheEntry': ('PROGRAM-CACHE-ENTRY', 'r9 = lwz 0x1e60(r31) (head chain base r31=r3 arg): read-modify-write of entry+0x1544 (rlwimi/stw same field, part_006.c:8091)'),
 'gldValidateAlphaBlendEarlyZ': ('PROGRAM-CACHE-ENTRY', 'head base r8 = lwz 0x1e5c(r3) (entries array); andi. 0x10 / rlwinm bit tests of entry field 0x1544'),
 'gldUploadProgramState': ('PROGRAM-CACHE-ENTRY', 'head r27 = lwz 0x1e5c(r3) @0x4df7c, addi r31,r27,0x1318 @0x4e268 (entry+0x1318); stock addi r30,r26,0x1318 @0x4afa0 with r26 = entry (lwz r29,0x36bc(r26) = field inside the 0x3754 entry)'),
 'gld_compileILProgram': ('PROGRAM-CACHE-ENTRY', '*compileRecord = glContextWord1e5c (= *(ctx+0x1e5c), entries base): compileRecord[1] = *compileRecord + 0x10ec|0x1318 (part_016.c:7626+174/+265; head 0xba1b8 lwz r2,0(r27); 0xba1c4 addi r2,r2,0x1318; stock 0xb48cc/0xb48d8): address of an entry field stored into the record, never called'),
 'Compiler__initStaticLocals': ('STATIC-DATA-ADDRESS', 'function takes no argument (part_036.c:396 Compiler__initStaticLocals()); r31 = lis r21,0x20; addi r31,r21,-0x3cf0 @0x129bf0..0x129bf8 = image data address of the static IrXxx__opcodeInfo objects; stored addresses (stw r28,-0x2400(r2) etc., r2=lis 0x20) go into static pointer tables opcodeInfoTable_opNN'),
 'ilRewriteForTextureState': ('STACK-FRAME-LOCAL', 'head addi r24,r1,0x38 @0xd3ce0; addi r17,r24,0x1314 @0xd4ecc: offset inside a large stack local; fields tested with and./clrlwi (bit ops)'),
 'gld_emitPrimitiveVertices': ('ATTRIB-ARRAY-PARAM', 'base = parameter vertexAttribs (decompile part_003.c:6209+76..79: gldEmitCurrentAttributeRegisters(ctx, 0x1200|0x1300|0x1500 + vertexAttribs, cursor)); head addi r4,r28,0x1300 @0x21008; stock addi @0x23ce8/0x24028 (r29): passed as data pointer'),
 'extvsAppendSymbol': ('ALLOC-SIZE-ARITHMETIC', 'head 0x58744 mulli r3,r28,0x54; 0x5874c addi r3,r3,0x1500; bctrl@0x58754 = allocator (*(r25+0xc)) with SIZE n*0x54+0x1500; stock 0x54e04'),
 'extvsCreateSymbol': ('ALLOC-SIZE-ARITHMETIC', 'head 0x588d8 mulli r3,r26,0x54; 0x588e0 addi r3,r3,0x1500; bctrl@0x588e8 allocator call with that size; stock 0x55668'),
 'glCopyPixels_impl': ('COMMAND-BUFFER-PTR', 'head r29 = r3 returned by the packet-allocator bctrl @0x18f90 (mr r29,r3 @0x18f9c; addi r29,r3,8 @0x18fb0); addi r31,r29,0x12c4 @0x19164 = address inside the command packet; bctr@0x19c04 is the epilogue tail jump via mtctr r0 @0x19bc8 with r0 = lwz 0x299c(r30) (ctx+0x299c callback), not a table slot'),
 'evsFoldConstantMoves': ('PIC-JUMP-TABLE', 'stock addis r2,r31,0; addi r2,r2,<disp>; lwzx r0,r9,r2; add r0,r0,r2; mtctr r0; bctr (switch jump table, PIC offsets) @0x7f0c4..0x7f0d4, 0x7f31c..0x7f32c: disp is a table address, not a slot'),
 'extvsOptimizeProgram': ('PIC-JUMP-TABLE', 'stock addis r2,r31,0; addi r2,r2,<disp>; lwzx; add; mtctr; bctr at 0xbb1e8, 0xbb244, 0xbb440 (switch jump tables)'),
 'gld_emitFormatConvertTokens': ('PIC-JUMP-TABLE', 'stock addis r2,r31,0; addi r2,r2,0x12f8; lwzx r0,r9,r2 @0xada10..0xada1c (switch jump table)'),
}
for f in sys.argv[2:]:
    pass
out = ['image\tslot\taddr\tfunction\tclass\tevidence\tscan_detail']
cnt = collections.Counter()
for img, path in (('stock', 'sites_stock.tsv'), ('head', 'sites_head20782dd9.tsv')):
    for l in open(path).read().split('\n')[1:]:
        if not l: continue
        r = l.split('\t')
        if r[5] != 'NOCALL': continue
        fn = r[3]
        if fn not in CLS: raise SystemExit('UNCLASSIFIED residual row: %s' % l)
        c, ev = CLS[fn]; cnt[(img, c)] += 1
        out.append('\t'.join([img, r[0], r[2], fn, c, ev, r[6]]))
open('residual_classification.tsv', 'w').write('\n'.join(out) + '\n')
for k, v in sorted(cnt.items()): print(k, v)
