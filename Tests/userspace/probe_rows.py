#!/usr/bin/env python3
"""probe_rows.py PROBE OUTA OUTB > rows.tsv   (fork G, Dec 15)
Row-by-row verdict of a GL probe output on two driver sets (A = rebuilt/gl2, B = stock).
RESULT lines: '  RESULT <tag>: ... OK' or '... expect ... OK' = PASS; tags containing 'must-fail' PASS when 'compile failed'; anything else FAIL.
Prints: tag, A verdict, B verdict, A text, B text.  A row is DISCRIMINATING when verdicts differ."""
import re,sys
def load(fn):
    d={}
    for l in open(fn,errors="replace"):
        m=re.match(r"\s*RESULT ([^:]+): (.*)",l)
        if not m: continue
        tag,txt=m.group(1).strip(),m.group(2).strip()
        if "must-fail" in tag: v="PASS" if "compile failed" in txt else "FAIL"
        else: v="PASS" if re.search(r"\bOK\b",txt) and not re.search(r"WRONG|MISMATCH|FAIL",txt) else "FAIL"
        d[tag]=(v,txt)
    return d
A=load(sys.argv[2]); B=load(sys.argv[3])
print("tag\tA\tB\tdiscriminating\tA_text\tB_text")
for t in sorted(set(A)|set(B)):
    a=A.get(t,("-","")); b=B.get(t,("-",""))
    print("\t".join([t,a[0],b[0],"YES" if a[0]!=b[0] else "",a[1][:80],b[1][:80]]))
