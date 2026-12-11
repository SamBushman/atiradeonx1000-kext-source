import collections,sys
D=collections.defaultdict(set)
for l in open('d2.txt'):
    c,d,rest=l.rstrip('\n').split('|',2); k,n=rest.split(' ')[0],rest.split(' ')[1].rstrip(':')
    D[(c,d)].add(n)
fv={}
for l in open('head_firstvar.txt'):
    d,n,sec=l.rstrip('\n').split('|',2); fv[(d,n)]=sec.replace('== ','')
res=collections.Counter(); rows=[]
for (c,d),names in sorted(D.items()):
    if c!='head': continue
    for n in sorted(names):
        in_=lambda x:(x,d) in D and n in D[(x,d)]
        if not in_('c1'):
            a,b=in_('c2'),in_('c3')
            cause='#23+#26 jointly (neither alone)' if not a and not b else '#26 (with #23 reverted still differs; with #26 reverted identical)' if a and not b else '#23 (with #26 reverted still differs; with #23 reverted identical)' if b and not a else '#23 and #26 each sufficient'
            ev='control c1 (#23+#26 reverted) identical'
        elif not in_('c4'):
            cause='#15/#24 members of uniform structures are uniforms (157e1347, a61388b1)'; ev='control c4 (c1 + that reverted) identical'
        else:
            cause='UNEXPLAINED (differs in c4)'; ev='c4 differs'
        res[cause]+=1; rows.append((d,n,fv.get((d,n),'?'),cause,ev))
with open('table.tsv','w') as f:
    f.write('level/corpus\tshader\tfirst differing section (stock vs head)\tcause\tevidence\n')
    for r in rows: f.write('\t'.join(r)+'\n')
for k,v in sorted(res.items()): print(v,k)
print(len(rows))
