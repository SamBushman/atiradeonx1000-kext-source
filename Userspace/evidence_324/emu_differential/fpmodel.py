import struct, math
from fractions import Fraction as Fr
def dbl(b): return struct.unpack('>d',struct.pack('>Q',b))[0]
def bits(d): return struct.unpack('>Q',struct.pack('>d',d))[0]
def cls(b):
    e=(b>>52)&0x7ff; m=b&0xfffffffffffff
    if e==0x7ff: return 'nan' if m else 'inf'
    return 'fin'
def to_fr(b):
    s=-1 if b>>63 else 1; e=(b>>52)&0x7ff; m=b&0xfffffffffffff
    if e==0: return s*Fr(m,1)*Fr(2)**(-1074)
    return s*(Fr(m|(1<<52)))*Fr(2)**(e-1075)
def round_fr(x, mant, emin, emax, rm, sign_zero=1):
    """round rational x to binary float with `mant` bits, min normal exponent emin (value 2^emin), max exponent emax; rm 0 nearest-even,1 zero,2 +inf,3 -inf. returns (kind,value) value as Fraction or 'inf'"""
    if x==0: return Fr(0)
    s=-1 if x<0 else 1; a=abs(x)
    e=0
    # find e with 2^e <= a < 2^(e+1)
    n=a.numerator; d=a.denominator
    e=n.bit_length()-d.bit_length()
    if Fr(2)**e>a: e-=1
    if Fr(2)**(e+1)<=a: e+=1
    if e<emin: e=emin
    q=Fr(2)**(e-(mant-1))   # ulp
    k=a/q; fl=k.numerator//k.denominator; rem=k-fl
    if rm==0:
        up = rem>Fr(1,2) or (rem==Fr(1,2) and fl%2==1)
    elif rm==1: up=False
    elif rm==2: up=(s>0 and rem>0)
    else: up=(s<0 and rem>0)
    v=(fl+(1 if up else 0))*q
    if v>=Fr(2)**(emax+1): return s*Fr('inf') if False else ('inf',s)
    return s*v
def fr_to_bits(v, dbl_out=True):
    if isinstance(v,tuple): return 0x7ff0000000000000 | ((1<<63) if v[1]<0 else 0)
    if v==0: return 0
    s=1 if v<0 else 0; a=abs(v)
    n=a.numerator; d=a.denominator; e=n.bit_length()-d.bit_length()
    if Fr(2)**e>a: e-=1
    if Fr(2)**(e+1)<=a: e+=1
    if e<-1022:
        m=int(a/Fr(2)**(-1074)); return (s<<63)|m
    m=int((a/Fr(2)**e-1)*(1<<52)); return (s<<63)|((e+1023)<<52)|m
def single_round(x, rm):
    """round exact rational to a float32-representable value, return double bits"""
    return fr_to_bits(round_fr(x,24,-126,127,rm))
