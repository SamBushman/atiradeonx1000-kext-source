import struct,sys
for tag in sys.argv[1:]:
    a=open(tag+".S","rb").read(); b=open(tag+".R","rb").read(); n=min(len(a),len(b))//4
    A=struct.unpack(">%dI"%n,a[:n*4]); B=struct.unpack(">%dI"%n,b[:n*4])
    d=[i for i in range(n) if A[i]!=B[i]]
    print(tag.split("/")[-1],"size",len(a),len(b),"words differ",len(d))
    for i in d[:40]: print("  %05x: stock %08x rebuilt %08x"%(i*4,A[i],B[i]))
