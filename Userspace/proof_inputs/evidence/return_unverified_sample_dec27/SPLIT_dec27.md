# RETURN-UNVERIFIED sample three-way split (fork H, G5 22:50 Dec 27; GLDriver rot leg still running)
Sample 147 runnable rows of the 1077. Counts per corpus (sample / population):
| corpus | sample | pass all gates (rot pending for GLDriver) | r3-only | other real diff | uninformative (control/coverage) | no row |
| GLEngine | 60/561 | 43 | 1 | 0 | 16 | 0 |
| glprog | 40/395 | 12 | 1 | 0 | 14 | 13 |
| GLDriver | 30/103 | 9 (head-side; rot pending) | 1 | 0 | 15 | 5 unrunnable |
| GA | 7/7 | 3 | 0 | 0 | 4 | 0 |
| VA | 10/11 | 6 | 0 | 0 | 4 | 0 |
Extrapolation to the 1077 (point estimates, small samples): r3-only ~9 GLEngine + ~10 glprog + ~3 GLDriver = ~22 (2%); other real differences 0 of 147 sampled; re-creditable by typed-i rerun alone ~30-70% by corpus (GLEngine 72%, glprog 30%, GLDriver ~30%, GA/VA ~50%); the rest need specs/partners or have no ledger row.
