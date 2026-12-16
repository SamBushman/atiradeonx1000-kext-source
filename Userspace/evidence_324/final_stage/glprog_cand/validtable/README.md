# D15/D16 valid-table probe (run on G5, Dec 16)
`validtable_probe.c` builds a REAL BindingTable (image's own ctor, Binding setters, InsertAttribBinding / InsertClientAttribBinding / InsertSingleUniform) with N=1,4,64 buckets,
10 attribute and 13 uniform bindings (hits, same-char-sum chain collisions ab/ba, abc/bca/cab, arrays, matrix columns m._bk2c0/c1, n._bk2c1, p[0]._bk3c0/c1, a _bka attribute),
and queries FindAttribBindingLocationByName / FindClientUniformBindingLocationByName for 28 names, plus TGenericLinker::getActiveAttrib / getActiveUniform for index -1..8
(the callers of gl2_reportedAttribAt / gl2_reportedUniformAt, which are not exported). One process per image: stock, head (b3f46dfb), stock copy (control). `validtable_run.sh` runs all three.
Result (stock.out / head.out / ctl.out, 298 lines each): control == stock byte for byte. 78 diff lines, all documented:
- 12 lookups: stock -1, head the column-search result, only for m, n, p (names whose columns m._bk2c0.. exist) = D16. 156 lookups identical (all stock-found names, misses, collisions, gl_ name).
- 15 getActive lines (uniform index 5..8 for N=1,4,64; attrib index 7): head reports the matrix as one uniform of type 0x8b66/0x8b68 / the _bka attribute as `m` (D15), later indexes shift by the collapsed columns. 45 identical.
- 0 undocumented diffs. Not covered: empty-string query (stock itself faults on "", not compared).
