import sys
def w0(src,opc,idx): return '0x%08x'%((src<<29)|(opc<<18)|idx)
OPS=[w0(1,0x10,0),w0(2,0x4f,0x11),w0(2,0x42,0),w0(3,0x20,0),w0(1,0x4f,0),w0(3,0x10,0x11),w0(1,0x20,0x11),w0(2,0x10,0)]
KILL=[w0(1,0x4f,0),w0(2,0x4f,0x11),w0(3,0x4f,0),w0(1,0x4f,0x11)]
U=['0x%08x'%((p<<29)|(t<<26)|(z<<24)|0x00110001) for p,t,z in ((0,1,0),(1,1,3),(2,2,0),(3,2,3),(1,3,0),(2,3,3),(0,2,3),(3,1,0))]
HDR='''# glp_flattenif_spec.txt - _FlattenIf(stream, ifChunk, elseChunk, endifChunk) (libGLProgrammability, #322).  A valid PP stream: stream+4 = temp-usage chunk list, stream+0x20 = operation chunk list
# (head = ifChunk), stream+0x24 = label list, stream+0x10 / +0x2c = register-bank-2 usage list / constant list, +0x18 another; chunks {+0 kind byte (0 usage/constant, 8 operation), +4 prev, +8 next, +0xc word0,
# +0x10.. the operation record: +0x10 precision/type, +0x14 destination word (mask 0x1e000 = has destination, bank >>0x11, index half at +0x1a), +0x1c + 8*i source words (bank >>0x17, index half at +0x22 + 8*i), +0x3c line}.
# Every operand register is bank 2 (constant) / index 1: the stream+0x10 chunk (code 0x11 in word0 >>0x10) names a constant chunk of stream+0x2c, so _GetRegisterTypeInfo defines ALL TEN words of the 0x28-byte key
# object (bank 1 leaves words 6..9 undefined in BOTH images, and the function copies them into heap blocks).  The chain is ifChunk -> two body operations -> elseChunk -> one body operation -> endifChunk (shared
# instances, so arguments 2 and 3 are the very chunks the chain reaches; elseChunk is NULL in 15 percent of the trials, then the chain still runs to endifChunk).  The real callees (_PPStreamInsertOperation*,
# _AddTempRegister, the hash tables) run with the interposed malloc family (FNFUZZ_INTERPOSE=1), so the 0x38-byte operation records the function builds in its frame are copied into digested heap chunks.
# NB: `pick` takes at most 8 values.  Regenerate with gen_flattenif_spec.py (body = normal | kill).
'''
def gen(ops):
    L=[HDR+'''type LHU 0x10
  list 0x00 UCH 3 5 8
  u32 0x08 0 200
type UCH 0x20
  u8 0x00 0 0
  bits 0x0c 0xffffffff
  u16 0x12 1 1
type LHO 0x10
  ptr 0x00 IFC
  u32 0x08 0 200
type LHU2 0x10
  list 0x00 UCH2 3 5 8
  u32 0x08 0 200
type UCH2 0x20
  u8 0x00 0 0
  pick 0x0c '''+' '.join(U)+'''
  u16 0x12 1 1
type LHC 0x10
  list 0x00 CCH 3 5 8
  u32 0x08 0 200
type CCH 0x20
  u8 0x00 0 0
  rand 0x0c
  rand 0x10
  rand 0x14
  rand 0x18
  u16 0x12 1 1
type LHL 0x10
type STR 0x40
  ptr 0x04 LHU
  ptr 0x10 LHU2
  ptr 0x18 LHU
  ptr 0x20 LHO
  ptr 0x24 LHL
  ptr 0x2c LHC
''']
    def op(name,nextt,share,words):
        s='type %s 0x44%s\n  u8 0x00 8 8\n'%(name,' share' if share else '')
        if nextt: s+='  ptr 0x08 %s\n'%nextt
        s+='  pick 0x0c %s\n  bits 0x10 0x038c0000\n  pick 0x14 0x00000000 0x00042000 0x00044000 0x00042400\n  u16 0x1a 1 1\n'%' '.join(words)
        for i in range(3):
            s+='  pick 0x%x 0x01000000 0x01200000 0x09000000 0x01400000\n  u16 0x%x 1 1\n'%(0x1c+8*i,0x22+8*i)
        return s+'  rand 0x3c\n'
    L.append(op('IFC','B1',True,OPS)); L.append(op('B1','B2',False,ops)); L.append(op('B2','ELSEC',False,ops))
    L.append(op('ELSEC','C1',True,OPS)); L.append(op('C1','ENDC',False,ops)); L.append(op('ENDC',None,True,OPS))
    L.append('func _FlattenIf\n  arg 0 ptr STR\n  arg 1 ptr IFC\n  arg 2 ptr ELSEC 85\n  arg 3 ptr ENDC\n')
    return '\n'.join(L)
open(sys.argv[1],'w').write(gen(OPS)); open(sys.argv[2],'w').write(gen(KILL))
