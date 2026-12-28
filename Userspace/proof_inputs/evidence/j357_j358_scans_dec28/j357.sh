export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; H=$U/fnf_F/h7; P=$U/proof_h; C=$P/cov; O=$U/gld6/scan357; mkdir -p $O
HD=$U/gld_78b9ceda/gld_link/ATIRadeonX1000GLDriver_renamed; ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
[ "$(md5 -q $HD)" = 20782dd9f79c8d4312cc3d0e5a267a35 ] || { echo wrong-image > $O/INVALID; exit 1; }
[ "$(md5 -q $C/fnfuzz_cov)" = 2c4b2106c50718079fe2c91e2dec3631 ] || { echo wrong-bin > $O/INVALID; exit 1; }
cp $P/stockcopy_gld $O/stockcopy
echo "$(date "+%b %d %H:%M:%S") pid=$$ j357 empirical STACKFILL exposure scan GLDriver j123 family (coordinator Dec 28): stock-vs-stockcopy, plain, STACKFILL=0 vs a5a5a5a5, j123 env (SEEDOFF 5000 LISTCTX) rows credited by gld_h7_f123_b0..b5, 100 trials (fork H)" >> $U/inflight.txt
one() { # TAG CHUNK ROWS
  T=$1; D=$H/gldbulk$2; ROWS=$3; Q=$O/$T; mkdir -p $Q
  [ -f $D/ledger.tsv ] || { echo "no ledger in $D" > $Q/SKIP; touch $Q/DONE; return; }
  awk -F'\t' -v rows=",$ROWS," '/^#/{print;next} index(rows, ","$2",")>0{print}' $D/ledger.tsv > $Q/ledger.tsv
  awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next}{$4=$3; print}' $Q/ledger.tsv > $Q/same.tsv
  awk -F'\t' '/^#anchor/{if($3!=$4)bad=1;next} /^#/{next}{if($3!=$4)bad=1} END{exit bad}' $Q/same.tsv || { echo same-addr-assert-failed > $Q/INVALID; return; }
  echo "rows=$ROWS trials=100 src=$D" > $Q/info.txt
  for f in 0 5; do if [ $f = 0 ]; then FF="FNFUZZ_STACKFILL=0"; else FF="FNFUZZ_STACKFILL=a5a5a5a5"; fi
    env FNFUZZ_STACKFILL2=a5a5a5a5 FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=50 FNFUZZ_SEEDOFF=9000 FNFUZZ_LISTCTX=1 FNFUZZ_LISTDIFFS=2 $FF IMG=$HD $U/fnf_F/legrun.sh $Q/F$f.legs $C/fnfuzz_cov $Q/same.tsv $ST $O/stockcopy 100 > $Q/F$f.out 2> $Q/F$f.err; echo $? > $Q/F$f.rc
  done
  touch $Q/DONE
}
one s00 0 textPrintSignedDecimal,gld_drawPixelsDispatch,gldTrimVertexCountToPrimitive,gldRendererFamilyString,gldLodBiasToFixed,gld_storeConstantVec4
one s01 1 psnDecHasFreeAddressSlot,scCallbackFopen,ilFreeRecordList,ilSelectorOneToThreeOrZero,ilStoreFloat4Constant,scDumpShaderToString,psnFormatRegister,ildisPrintNegateComponents,ildisComponentSelectChar,ildisPrintSwizzle,ildisModComponentChar,ildisPrintCmpVal,ildisPrintUsage,ildisPrintTexelOffsets,ildisPrintSignedField,ildisPrintResourceSampler,ildisPrintFilterName,ildisPrintFilterModes,ildisPrintShadowMode,ildisPrintBoundComponent,ildisPrintDclpiOperands,ildisPrintDclptCoordMode,ildisPrintDcldefComponent,ildisPrintDcldefComponents,ildisPrintCentroidFlag,Compiler__applyRequestFlags,noop_e0ea0,Compiler__timerOutputFileName,SelectWord__compose,SelectWord__markLanesWhereSecondIsOne,SelectWord__mergeWrittenLanes,SelectWord__fillUnusedLanes,SelectWord__markEqualLanes,SelectWord__firstUnwrittenComponent,SelectWord__clearReadComponents,SelectWord__clearReferencedLanes,SelectWord__readMask,WriteMask__fromUsedComponents,SelectWord__splatComponent,IRInst__countWrittenComponents,floatLess,floatToFixedSaturate,IROperand__copyFrom
one s02 2 isOutputScaleValue,outputScaleExponent,HwLimits__dtor_10db58,RegKind__laneSourceCount
one s03 3 Table1ea904__hasFlag0x11,KhanVs__getOpcodeTraits,KhanVs__vslot22_appendRegisterBindingWithLaneArrays,KhanPs__vslot56_scaleFloat,PackState__copy,R520SchedModel__vslot2_reset,isLiteralZeroHalfOrOne
one s04 4 IRPseudo__getKindName,IRInst__dtor_1cdba4,IRLoopStart__getKindName,HwLimits__deleting_dtor,HwLimits__vslot7_initInterpolatorTypeDescriptor,HwLimits__vslot40_initTypeDescriptorB,HwLimits__vslot70_initExportValueTypeDescriptor,HwChip__deleting_dtor
one s05 5 IrRet__deleting_dtor,KhanPs__dtor,KhanVs__dtor_1d8548,ThreadModel__deleting_dtor,ResourceModel__dtor,R300SchedModel__dtor,R300VSchedModel__deleting_dtor,FudoPs__dtor,R520SchedModel__dtor
echo "$(date "+%b %d %H:%M:%S") j357 done" >> $U/inflight.txt
touch $O/DONE
