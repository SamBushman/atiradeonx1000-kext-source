# final_b7f2a7aa status (dev clock Dec 13 ~20:50)
- G5 went down during the F24/F23 long-name chain (not an image fault). Partial G5-side logs long338.log / ll_*.txt / led_*_long.tsv from that chain are VOID (incomplete); the earlier F22 run is void for truncation at 95 chars (long338_TRUNCATED_95chars_void.log).
- Valid so far on us_b7f2a7aa (complete runs, short names <=9 chars or u8 specs): image diff, trap count 0, nm -u, g336/g336_controls, mlog (gl_x 0/0), g338, mlog338, returns338, benches.
- Pending after G5 returns: restart chain from first unfinished spec: gate_long.sh (F23), longctl24.sh, mlogLong24.sh, long2_v6_24.sh (F24). Nothing is posted on #336/#338 until it completes.
