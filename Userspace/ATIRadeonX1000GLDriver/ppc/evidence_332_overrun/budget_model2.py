import itertools
exec(open('budget_model.py').read().split('bad=0')[0])   # emit(), budget() from the ilEmit model
def pro_emit(fs,isF,u16):      # rebuilt ilEmitPrologue (stock 0xc8110: same blocks): 22fc 2w, 21d0 3w, 0x4c 18w, 21d0 3w
    return (2 if fs else 0)+3*isF+18*u16+3*isF
worst=-99; bad=0; tot=0
for fs in range(0,5):
  for fl in itertools.product((0,1),repeat=4):
    for isF,A,B,one0,D,F,C,E,I,u16 in itertools.product((0,1),repeat=10):
        tot+=1
        e=emit(fs,fl,isF,A,B,one0,D,F,C,E,I)+pro_emit(fs,isF,u16)
        b=budget(fs,fl,isF,A,B,one0,D,F,C,E,I)+18*u16   # +0x48 for usesOutputKind16 (0x4c) as in the sizing pass
        d=e-b; worst=max(worst,d)
        if d>4: bad+=1
print("states",tot,"max(emit-budget) words",worst,"states beyond the 4-word slack",bad)
