s=open('spec_fpil.spec').read()
a=s.index('func regBindingSetFixedRegister'); b=s.index('type A17_0')
b2=s.index('func gld_roundUpToPowerOfTwo')
new='''func regBindingSetFixedRegister
  arg 0 ptr A17_9
  arg 1 pick 0 1 2 3
  arg 2 pick 0 1 2 3 4 5 8 0xf
  arg 3 pick 0 1
type A17_9 0x31000
  randfill 0 0x1000 0x40000000
  pick 0x30b8c 0 1 2 3
  pick 0x30b90 0 1 2 3
  pick 0x30b94 0 1 2 3
  pick 0x30b98 0 1 2 3
  u8 0x30b9c 0 15
'''
s=s[:a]+new+s[b:] if False else s[:a]+new.split('type A17_9')[0]+s[b:b2].replace('','') +s[b2:]
# append the type before first func (types must precede use): put at top of A17_0 location
t=new[new.index('type A17_9'):]
s=s.replace('type A17_0',t+'type A17_0',1)
open('spec_reg.spec','w').write(s)
