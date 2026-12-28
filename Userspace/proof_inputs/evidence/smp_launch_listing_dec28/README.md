# ga_h7_smp / va_h7_smp launch-time listing (fork H, Dec 28)
Job: ~/rung3/gld6/jobs/j227_smp_gava.sh (G5). The job writes its own listing `$D/smp_{ga,va}/led.tsv` (retchk --fix output)
and runs fnfuzz_cov/F344b on it; per-run dir, never rewritten by another job (no shared-listing race).
G5 files: ~/rung3/fnf_F/h7/smp_ga/led.tsv md5 537f4ed91be0f39ddb84ee3eaa52e4ed, smp_va/led.tsv md5 e3a932dc09ed875694e86d2297d45adf
(the md5 values printed on G5 for led.tsv are ed0a6ac9.../5c294bcf... for the files themselves; head.out md5 537f4ed9... / e3a932dc... match runs/{ga,va}_h7_smp/head.out.txt).
Correction of the above: led.tsv md5 = ed0a6ac93de4bc31364a1eed00d123b2 (ga), 5c294bcfd4d6ceceb40dbc71e7e2f259 (va); head.out md5 = 537f4ed9... (ga), e3a932dc... (va), both equal to the repo copies.
Concatenated listings: G5_smp_ga_va_led_tsv_concat.tsv. All 9 ledger rows of the two runs are typed `i` in the launch listing (9/9 row+type match).
Rows whose credit rests ONLY on these runs (no other typed-i run in runs/): GA __GetBeamPosition; VA ava_delete_image, ava_queue_display.
Rows also in other typed-i runs: GA __AddRef, __Probe (ga_h7_j223_cov, vaga_retype_dec19); VA _AVACreateRendererDVDExt, ava_emit_register_data, ava_set_macrovision, ava_wait_for_stamps (vaga_retype_dec19, j290sib).
Result: no rerun needed.
