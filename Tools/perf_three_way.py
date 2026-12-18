#!/usr/bin/env python3
"""perf_three_way.py OUTDIR [-o REPORT] | --self-test  - three-set (stock / gl2 / head) performance verdict with an A/A noise rule (PERF_PLAN).

Input: OUTDIR/{stock,gl2,head,stock_aa}/run<k>_methods.txt (+ run<k>_gl.txt) as written by Tools/perf_gl_userspace_compare.sh (same METRIC format as perf_compare.py;
each run contributes p10 when present else median, glcycle.* from perf_baseline in us).  stock_aa = the stock set measured again at another time slot: the A/A control.
Per metric and set: median / min / max / IQR / relative spread = (max-min)/median over the runs.  Lower is better (times), so a LOSS of X is head/ref - 1 = +X.

A/A rule (per metric): aa = |median(stock_aa)/median(stock) - 1|, spread = max of the stock and stock_aa relative spreads.
   aa > 2.5 %  or  spread > 5 %   -> NEED_MORE_RUNS (the machine is too noisy for this metric to decide; add runs).
Verdict per metric, for ref in {stock, gl2}, loss = median(head)/median(ref) - 1 (only a loss counts; a gain is fine):
   FAIL      loss > 5 %  and loss > aa  and (median(head) - median(ref)) > floor   (floor 0.15 us methods / 50 us glcycle: below it the timer resolves nothing)
   FLAG      3 % < loss <= 5 %  and loss > aa  and above the floor  -> rerun with 20 runs
   OK        otherwise.   PASS overall = no FAIL, no FLAG, no NEED_MORE_RUNS, >= 10 runs per set.  Pass condition = head within 5 % of BOTH stock and gl2 and any loss above the A/A noise.
Exit 0 pass; 1 any FAIL; 3 FLAG/NEED_MORE_RUNS/too few runs; 2 usage/parse.
"""
import os, sys, statistics, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from perf_compare import load_dir, FLOOR_GL, FLOOR_METHODS

SETS = ("stock", "gl2", "head", "stock_aa")


def stats(v):
    s = sorted(v); med = statistics.median(s)
    if len(s) >= 4:
        q = statistics.quantiles(s, n=4, method="inclusive"); iqr = q[2] - q[0]
    else:
        iqr = s[-1] - s[0]
    return dict(n=len(s), med=med, min=s[0], max=s[-1], iqr=iqr, spread=(s[-1] - s[0]) / med if med else 0.0)


def judge(data, min_runs=10):
    rows = []
    for name in sorted(data["head"]):
        st = {k: stats(data[k][name]) for k in SETS if name in data[k]}
        if len(st) < len(SETS):
            rows.append((name, st, None, "MISSING", "")); continue
        floor = FLOOR_GL if name.startswith("glcycle.") else FLOOR_METHODS
        aa = abs(st["stock_aa"]["med"] / st["stock"]["med"] - 1) if st["stock"]["med"] else 0.0
        sp = max(st["stock"]["spread"], st["stock_aa"]["spread"])
        nmin = min(s["n"] for s in st.values())
        if aa > 0.025 or sp > 0.05:
            rows.append((name, st, aa, "NEED_MORE_RUNS", "A/A %.1f%% spread %.1f%%" % (aa * 100, sp * 100))); continue
        worst = ("OK", ""); order = {"OK": 0, "FLAG": 1, "FAIL": 2}
        for ref in ("stock", "gl2"):
            loss = st["head"]["med"] / st[ref]["med"] - 1 if st[ref]["med"] else 0.0
            ab = st["head"]["med"] - st[ref]["med"]
            v = "OK"
            if loss > 0.05 and loss > aa and ab > floor: v = "FAIL"
            elif loss > 0.03 and loss > aa and ab > floor: v = "FLAG"
            if order[v] > order[worst[0]]: worst = (v, "vs %s %+.1f%%" % (ref, loss * 100))
        if nmin < min_runs and worst[0] == "OK": worst = ("TOO_FEW_RUNS", "n=%d" % nmin)
        rows.append((name, st, aa, worst[0], worst[1]))
    return rows


def render(rows):
    o = ["# Three-set performance (head vs stock and gl2; A/A = stock vs stock again)", "",
         "| metric | stock med | gl2 med | head med | stock_aa med | head/stock | head/gl2 | A/A | spread s/g/h/aa % | IQR h | n | verdict |", "|---|---:|---:|---:|---:|---:|---:|---:|---|---:|---:|---|"]
    cnt = {}
    for name, st, aa, v, note in rows:
        cnt[v] = cnt.get(v, 0) + 1
        if aa is None:
            o.append("| %s | - | - | - | - | - | - | - | - | - | - | MISSING |" % name); continue
        m = lambda k: st[k]["med"]
        o.append("| %s | %.2f | %.2f | %.2f | %.2f | %.3f | %.3f | %.1f%% | %.1f/%.1f/%.1f/%.1f | %.2f | %d | %s %s |" % (
            name, m("stock"), m("gl2"), m("head"), m("stock_aa"), m("head") / m("stock"), m("head") / m("gl2"), aa * 100,
            *(st[k]["spread"] * 100 for k in SETS), st["head"]["iqr"], min(s["n"] for s in st.values()), v, note))
    o += ["", "Totals: " + ", ".join("%s %d" % kv for kv in sorted(cnt.items()))]
    return "\n".join(o) + "\n", cnt


def rc_of(cnt):
    if cnt.get("FAIL"): return 1
    if any(cnt.get(k) for k in ("FLAG", "NEED_MORE_RUNS", "TOO_FEW_RUNS", "MISSING")): return 3
    return 0


def self_test():
    import random
    random.seed(7)
    def mk(scale_head, n=12, noise=0.01):
        d = {}
        for k in SETS:
            sc = scale_head if k == "head" else 1.0
            d[k] = {"m1": [100 * sc * (1 + random.uniform(-noise, noise)) for _ in range(n)]}
        return d
    ok = True
    for sc, noise, want in ((1.00, 0.01, 0), (1.04, 0.003, 3), (1.08, 0.003, 1), (1.00, 0.04, 3), (0.9, 0.01, 0)):
        _, cnt = render(judge(mk(sc, noise=noise)))
        got = rc_of(cnt); good = got == want; ok &= good
        print("self-test head x%.2f noise %.1f%%: rc %d (want %d) %s" % (sc, noise * 100, got, want, "ok" if good else "WRONG"))
    return 0 if ok else 1


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("outdir", nargs="?"); ap.add_argument("-o"); ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args()
    if a.self_test: sys.exit(self_test())
    if not a.outdir: ap.error("OUTDIR required")
    data = {k: load_dir(os.path.join(a.outdir, k)) for k in SETS}
    txt, cnt = render(judge(data))
    open(a.o, "w").write(txt) if a.o else sys.stdout.write(txt)
    sys.exit(rc_of(cnt))
