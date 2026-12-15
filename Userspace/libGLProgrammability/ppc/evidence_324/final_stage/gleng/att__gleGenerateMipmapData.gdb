
warning: --arch option not supported in this gdb.
/Volumes/Test HD/rung3/wi_g324/f7ee837fgh/25729: No such file or directory.
Attaching to process 25729.















































































































































............. done
0x9456067c in glgProcessColor ()
PC=9456067c LR=9455fe00 CTR=945605c4
r0             0xc1f8836e	3254289262
r1             0xbfffc6a0	3221210784
r2             0x2	2
r3             0x500041a8	1342194088
r4             0xbfffc9f8	3221211640
r5             0x0	0
r6             0x0	0
r7             0x0	0
r8             0x0	0
r9             0x0	0
r10            0x0	0
r11            0x0	0
r12            0x9455fdd8	2488663512
r13            0x0	0
r14            0x0	0
r15            0x1b00fa0	28315552
r16            0xa0	160
r17            0x0	0
r18            0xbfffc9f8	3221211640
r19            0xbfffd110	3221213456
r20            0x280965c	41981532
r21            0x1de08	122376
r22            0x1fff	8191
r23            0x10	16
r24            0x4	4
r25            0x0	0
r26            0x0	0
r27            0x500041a8	1342194088
r28            0xbfffc9f8	3221211640
r29            0xa8090000	2819162112
r30            0x1b00fa0	28315552
r31            0x9455fe00	2488663552
pc             0x9456067c	2488665724
ps             0x100000000000d930	1152921504606902576
cr             0x84022284	2214732420
lr             0x9455fe00	2488663552
ctr            0x945605c4	2488665540
xer            0x20000000	536870912
mq             0x0	0
fpscr          0x82004000	2181054464
vscr           0x10000	65536
vrsave         0x0	0
0x9456063c <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2148>:	stfs    f0,236(r1)
0x94560640 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2152>:	beq-    cr7,0x94560650 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2168>
0x94560644 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2156>:	addis   r2,r31,2
0x94560648 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2160>:	lfs     f0,12324(r2)
0x9456064c <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2164>:	stfs    f0,236(r1)
0x94560650 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2168>:	mr      r3,r24
0x94560654 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2172>:	mr      r4,r23
0x94560658 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2176>:	fmr     f25,f13
0x9456065c <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2180>:	fmr     f24,f3
0x94560660 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2184>:	bl      0x94581b60 <dyld_stub_glgGetPixelSize>
0x94560664 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2188>:	addis   r2,r31,2
0x94560668 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2192>:	stw     r3,128(r1)
0x9456066c <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2196>:	lfs     f0,12320(r2)
0x94560670 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2200>:	stfs    f0,196(r1)
0x94560674 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2204>:	rlwinm  r0,r17,0,19,19
0x94560678 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2208>:	stw     r0,300(r1)
0x9456067c <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2212>:	lwz     r2,300(r1)
0x94560680 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2216>:	mr      r30,r15
0x94560684 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2220>:	lwz     r25,248(r1)
0x94560688 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2224>:	cmpwi   cr7,r2,0
0x9456068c <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2228>:	beq-    cr7,0x94560698 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2240>
0x94560690 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2232>:	addis   r9,r31,2
0x94560694 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2236>:	lfs     f31,12320(r9)
0x94560698 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2240>:	lwz     r0,264(r1)
0x9456069c <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2244>:	li      r11,0
0x945606a0 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2248>:	stw     r11,272(r1)
0x945606a4 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2252>:	cmplw   cr7,r11,r0
0x945606a8 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2256>:	bge-    cr7,0x94565ae4 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+23820>
0x945606ac <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2260>:	xori    r2,r17,1
0x945606b0 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2264>:	stw     r2,304(r1)
0x945606b4 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2268>:	lwz     r9,304(r1)
0x945606b8 <_Z15glgProcessColorPK12GLDPixelModePK12GLGOperationm+2272>:	andi.   r9,r9,1
0xbfffc6a0:	0xbfffc8d0	0x7c03412e	0x39080004	0x4200ffc4
0xbfffc6b0:	0x00000000	0x00000000	0x00000000	0x00000000
0xbfffc6c0:	0x00000000	0xbfffd478	0x00011b10	0xbfffcca8
0xbfffc6d0:	0xbfffd118	0xbffffb22	0x8fe5c568	0xbfffcca8
#0  0x9456067c in glgProcessColor ()
#1  0x9455e3f8 in glgProcessPixels ()
#2  0x0292678c in gleGenerateMipmapData ()
#3  0x0000f284 in child ()
#4  0x0000fe64 in run_one ()
#5  0x0001665c in main ()
