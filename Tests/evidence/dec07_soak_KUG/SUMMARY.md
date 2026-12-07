# Phase 5 soak, KUG arm (rebuilt kext 9e87623c + userspace image set 2593a8cd + GLEngine gleng_p315b), Dec 7
- 2026-12-07 03:23:48 -> 07:24:03, `SOAK DONE rounds=842 elapsed=14415s transients_recovered=0`
- STEP-DIFF/TRANSIENT lines: 0
- Redirect proof: `ok rN perf_baseline` 842, `GLEngine_rebuilt` lines 842, `gld_2593a8cd` lines 842 (every round loaded the rebuilt GLDriver and GLEngine)
- Watchdog (30 s, 473 samples): all ok; kext constant 0x6a8a5000, 0 crashdumps, panic.log constant 243419 bytes
- Display 1920x1080@60 at start (fingerprint) and end; hwup heartbeats state=UP, down_samples=0, changes=1 (the start baseline)
- Files: soak_ku2.log, .hwup, soak_ku2_redirect.log, soak_ku2.out, ws_ku_redirect_kug_dec07.log, watch_soak_kug.tsv
