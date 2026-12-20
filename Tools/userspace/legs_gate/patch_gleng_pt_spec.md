# Deploying the legs.env gate in the wrappers (H deploys; do not edit a running script)
In gleng_pt_spec.sh / gleng_pt_real.sh / gleng_pt_rot.sh / gld spec runners (j135 style) / sup5.sh job lines, replace each leg's binary by `legrun.sh $O/<leg>.legs <binary>`:
  env $ENV FNFUZZ_LISTDIFFS=2 FNFUZZ_COVBLOCKS=$BL FNFUZZ_COVOUT=$O/covout.txt $C/fnfuzz_cov $O/ledger.tsv ...
becomes
  env $ENV FNFUZZ_LISTDIFFS=2 FNFUZZ_COVBLOCKS=$BL FNFUZZ_COVOUT=$O/covout.txt $U/fnf_F/legrun.sh $O/head.legs $C/fnfuzz_cov $O/ledger.tsv ...
(same for same.legs / rot.legs). Copy legrun.sh to $HOME/rung3/fnf_F/. The three .legs files are copied with the run's evidence (proof_inputs/runs/<run>/).
Gate: python3 Tools/userspace/legenv.py check <rundir> [--proven proof_inputs/legs_proven.tsv]; proof_ledger.py applies it in run_cur_ok when proof_inputs/legs_proven.tsv exists.
legs_proven.tsv: `<run dir name>\t<proof: job script + inflight line showing one invocation produced all legs>`; runs absent from it and without .legs files are HELD.
