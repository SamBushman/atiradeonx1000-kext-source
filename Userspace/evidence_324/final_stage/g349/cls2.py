import re,sys
rows={}
for l in open(sys.argv[1],errors="replace"):
    m=re.match(r"(DT|AT) \S+\s+trial (\d+) mode \d+: stock st=(\d+) r3=(\w+) dg=(\w+) \| rebuilt st=(\d+) r3=(\w+) dg=(\w+) \| args (\w+) (\w+) (\w+)",l)
    if m and m.group(2) not in rows: rows[m.group(2)]=(int(m.group(3)),int(m.group(4),16),m.group(5),int(m.group(6)),int(m.group(7),16),m.group(8),int(m.group(11),16))
d=[k for k,v in rows.items() if v[2]!=v[5] or v[0]!=v[3]]
cat={"r3 delta==count*0x10":[],"both-fault/other digest":[],"signal differs":[],"agree-r3 digest differs":[]}
for k in d:
    st,r3s,dgs,rst,r3r,dgr,cnt=rows[k]
    if st!=rst: cat["signal differs"].append(k)
    elif r3s!=0 and (r3r-r3s)%2**32==(cnt*16)%2**32: cat["r3 delta==count*0x10"].append(k)
    elif r3s==r3r: cat["agree-r3 digest differs"].append(k)
    else: cat["both-fault/other digest"].append(k)
print(sys.argv[1],"trials",len(rows),"differ",len(d)); [print(" ",c,len(v),sorted(v,key=int)[:10]) for c,v in cat.items()]
