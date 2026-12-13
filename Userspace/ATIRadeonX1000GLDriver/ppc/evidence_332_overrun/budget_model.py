import itertools
# Emission words of ilEmitShadowStateTokens (rebuilt part_018.c:193-410, block by block; stock 0xc7930 counts checked equal)
def emit(fs,fl,isF,A,B,one0,D,F,C,E,I):
    w=0; n=sum(1 for f in fl if f)
    if fs!=0:
        w+=4*n
        w+={2:12,3:16,1:9}.get(fs,0)
        w+=7*n
    if isF: w+=6*n
    w+=3*n
    if B and A and one0: w+=5
    if D or F or one0:
        if (not C) and E: w+=3
        if one0:
            w+=3
            if I: w+=3
    return w
# Budget in words from the sizing tail (part_018.c:2992-3046); one0 means oneWord(0x2234)==0
def budget(fs,fl,isF,A,B,one0,D,F,C,E,I):
    b=0
    if isF: b+=5          # +0x14 (prologue; not ilEmit's, counted as slack here)
    for f in fl:
        if f: b+= 9 if isF else 3
    if B and A and one0: b+=5
    if fs==1: b+=9
    elif fs==2: b+=12
    elif fs==3: b+=16
    if fs!=0:
        b+=2
        b+=11*sum(1 for f in fl if f)
    if D or F or one0:
        if (not C) and E: b+=3
        if one0:
            b+=3
            if I: b+=3
    return b
bad=0;tot=0;worst=0
for fs in range(0,5):
  for fl in itertools.product((0,1),repeat=4):
    for isF,A,B,one0,D,F,C,E,I in itertools.product((0,1),repeat=9):
        tot+=1; e=emit(fs,fl,isF,A,B,one0,D,F,C,E,I); b=budget(fs,fl,isF,A,B,one0,D,F,C,E,I)
        if e>b+4:  # +4 words = the malloc's +0x10 slack
            bad+=1
            if bad<=8: print("over:",fs,fl,isF,A,B,one0,D,F,C,E,I,"emit",e,"budget",b)
        worst=max(worst,e-b)
print("states",tot,"states with emit > budget+slack:",bad,"max(emit-budget)",worst)
