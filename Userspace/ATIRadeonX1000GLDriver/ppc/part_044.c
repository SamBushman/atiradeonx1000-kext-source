#include "decls.h"

/* Inst__shiftTargetField @ 0x158988 (496 bytes) */
int Inst__shiftTargetField(ctx, inst, targetFieldDelta, unusedArg4, laneMask, pass)
  undefined4 ctx;
  int *inst;
  int targetFieldDelta;
  undefined4 unusedArg4;
  uint laneMask;
  int pass;
{
  int operandKindClassResult;
  int vcall64Result;
  int countdown;
  int operandRecord;
  uint instFlags;
  int targetField;
  int operandIndex;
  int operandCountResult;
  int *laneByteCursor;
  uint writeMaskOut [5];
  
  *(int *)(pass + 0x1ac) = *(int *)(pass + 0x1ac) + 1;
shiftLoop:
  do {
    vcall64Result = (**(code **)(*inst + 100))(inst);
    if (vcall64Result == 0) {
loopSetTargetField:
      targetField = inst[0x49];
loopSetInstFlags:
      instFlags = inst[5];
    }
    else {
      for (operandIndex = 1; operandCountResult = (**(code **)(*inst + 0x14))(inst), operandIndex <= operandCountResult;
          operandIndex = operandIndex + 1) {
        if ((inst[operandIndex * 6 + 0x28] & 1U) != 0) goto loopSetTargetField;
        if (((inst[operandIndex * 6 + 0x28] & 2U) != 0) ||
           (operandCountResult = IRInst__isSourceSelectIdentity(inst,operandIndex), operandCountResult == 0)) goto setTargetField;
      }
      if (inst[0x48] == 0) {
        targetField = inst[0x49];
        if (targetField != 0) goto loopSetInstFlags;
        if ((((inst[0x20] != 0) && (targetField = RegKind__flagBit0(inst[0x26]), targetField != 0)) &&
            ((inst[5] & 2U) == 0)) &&
           (targetField = (**(code **)(*inst + 0x50))(inst), targetField == 0)) {
          countdown = 4;
          laneByteCursor = inst;
          do {
            if ((uint)(*(byte *)(laneByteCursor + 0x27) - 2) < 2) goto loopSetTargetField;
            laneByteCursor = (int *)((int)laneByteCursor + 1);
            countdown = countdown + -1;
          } while (countdown != 0);
        }
        IRInst__getOperandRecord(inst,0);
        operandKindClassResult = IRInst__operandKindClass(inst,0);
        if (operandKindClassResult != 0) goto loopSetTargetField;
        instFlags = inst[5];
        if (((instFlags & 2) == 0) && ((instFlags & 0x200) == 0)) {
          inst = (int *)IRInst__getOperandSource(inst,1);
          goto shiftLoop;
        }
        targetField = inst[0x49];
      }
      else {
setTargetField:
        targetField = inst[0x49];
        instFlags = inst[5];
      }
    }
    inst[0x49] = targetFieldDelta + targetField;
    while( true ) {
      if ((instFlags & 0x200) == 0) {
        return;
      }
      inst = (int *)IRInst__getOperandSource(inst,inst[0x21]);
      operandRecord = IRInst__getOperandRecord(inst,0);
      WriteMask__fromSelectWord(writeMaskOut,*(undefined4 *)(operandRecord + 0x10));
      if ((laneMask & writeMaskOut[0]) != 0) break;
      instFlags = inst[5];
    }
  } while( true );
}

/* Inst__shiftTargetFieldFromProducer @ 0x158b78 (196 bytes) */
int Inst__shiftTargetFieldFromProducer(ctx, producer, inst, program, unusedArg, laneMask)
  undefined4 ctx;
  int *producer;
  undefined4 inst;
  undefined4 program;
  undefined4 unusedArg;
  undefined4 laneMask;
{
  int vcall64OrDelta;
  int callResult;
  
  vcall64OrDelta = (**(code **)(*producer + 100))(producer,producer,inst,program,unusedArg,laneMask);
  if ((((vcall64OrDelta != 0) && (producer[0x48] == 0)) && ((producer[5] & 0x200U) == 0)) &&
     ((vcall64OrDelta = producer[0x49], vcall64OrDelta != 0 &&
      (callResult = Inst__canShiftTargetField(ctx,inst,vcall64OrDelta,unusedArg,laneMask,program), callResult != 0)))) {
    ((int (*)())Inst__shiftTargetField)(producer,inst,vcall64OrDelta,unusedArg,laneMask,program);
    producer[0x49] = 0;
  }
  return;
}

/* Inst__distributeResultScale @ 0x158c3c (2424 bytes) */
int Inst__distributeResultScale(rootInst, program)
  int rootInst;
  int program;
{
  int pushByteOffset4;
  int canApply3;
  int pushByteOffset3;
  int pushByteOffset2;
  int canApply2;
  int addrMode2;
  int lanesLeft2;
  int flagResult2;
  int srcIndex2;
  int isMov2;
  int addrMode;
  int lanesLeft;
  int flagResult;
  int srcIndex;
  int isMov;
  int singleUse2;
  int canApply;
  int singleUse1;
  int scale;
  uint operandFlags2;
  uint operandFlags;
  uint topIndex;
  int *topSlot;
  undefined4 sourceDef2;
  int operandRecord2;
  int sourceDef;
  int *operandVReg;
  undefined4 src1ReadMaskCopy;
  undefined4 src2ReadMaskCopy;
  int *pushSlot;
  int operandRecord;
  int *callResult;
  undefined4 *pushedSlot;
  undefined4 src3ReadMaskCopy;
  undefined4 operandVReg2;
  uint pushIndex;
  int *laneByteCursor;
  undefined4 changedRoot;
  undefined4 destSelect;
  int pushByteOffset;
  int opcode;
  uint *operandFlagsPtr;
  int curInst;
  /* NOTE (issue #64): the worklist vector words (capacity, count, data) are passed by address (&worklistCapacity) to Arena__alloc/
   * Vector__removeAt/Vector__elementRefGrow as one contiguous 3-word vector struct (capacity, count, data-ptr).
   * Ghidra split it into 3 separate scalar locals, which -O0 does NOT lay out contiguously (confirmed
   * live: real stack deltas were 0x44/0x4 bytes, not 4/4) - forced into one array so the compiler
   * can't reorder/pad between them. */
  /* frame-address audit (Dec 19): the vector is FOUR words, {capacity, count, data, arena}; stock keeps the arena in the 4th word (Vector__elementRefGrow/Vector__removeAt read vector[3]); as a separate local the arena was not at &vector+12 in the rebuilt frame. */
  undefined4 worklistVector[4];
#define worklistCapacity worklistVector[0]
#define worklistCount worklistVector[1]
#define worklistData worklistVector[2]
#define worklistArena worklistVector[3]
  undefined4 src1ReadMask;
  undefined4 src2ReadMask;
  undefined4 src3ReadMask [6];
  
  worklistArena = *(undefined4 *)(*(int *)(program + 8) + 0x378);
  worklistCapacity = 2;
  worklistCount = 0;
  worklistData = Arena__alloc(worklistArena,8);
  pushIndex = worklistCount;
  if (worklistCount < worklistCapacity) {
    pushByteOffset = worklistCount * 4;
    _memset(worklistData + pushByteOffset,0,4);
    worklistCount = pushIndex + 1;
    pushSlot = (int *)(pushByteOffset + worklistData);
  }
  else {
    pushSlot = (int *)Vector__elementRefGrow(&worklistCapacity,worklistCount);
  }
  *pushSlot = rootInst;
  changedRoot = 0;
  do {
    topIndex = worklistCount - 1;
    topSlot = (int *)0x0;
    if (topIndex < worklistCount) {
      topSlot = (int *)(topIndex * 4 + worklistData);
    }
    curInst = *topSlot;
    Vector__removeAt(&worklistCapacity,topIndex);
    scale = *(int *)(curInst + 0x124);
    opcode = *(int *)(*(int *)(curInst + 0x88) + 8);
    if (opcode - 0x12U < 3) {
      operandRecord = IRInst__getOperandRecord(curInst,0);
      destSelect = *(undefined4 *)(operandRecord + 0x10);
      operandRecord = IRInst__getOperandRecord(curInst,1);
      SelectWord__readMask(&src1ReadMask,*(undefined4 *)(operandRecord + 0x10));
      src1ReadMaskCopy = src1ReadMask;
      operandRecord = IRInst__getOperandRecord(curInst,2);
      SelectWord__readMask(&src2ReadMask,*(undefined4 *)(operandRecord + 0x10));
      src2ReadMaskCopy = src2ReadMask;
      operandVReg = (int *)IRInst__getOperandSource(curInst,1);
      callResult = (int *)IRInst__getOperandSource(curInst,2);
      if (opcode == 0x13) {
        singleUse1 = IRInst__hasSingleUse(operandVReg,program);
        if ((singleUse1 != 0) && (singleUse1 = IRInst__hasSingleUse(callResult,program), singleUse1 != 0)) {
          ((int (*)())Inst__shiftTargetFieldFromProducer)(curInst,operandVReg,callResult,program,destSelect,src2ReadMaskCopy);
          ((int (*)())Inst__shiftTargetFieldFromProducer)(curInst,callResult,operandVReg,program,destSelect,src1ReadMaskCopy);
        }
        if (scale != 0) {
          canApply = Inst__canShiftTargetField(curInst,operandVReg,scale,destSelect,src1ReadMaskCopy,program);
          if (canApply == 0) {
            canApply = Inst__canShiftTargetField(curInst,callResult,scale,destSelect,src2ReadMaskCopy,program);
            if (canApply != 0) {
              ((int (*)())Inst__shiftTargetField)(curInst,callResult,scale,destSelect,src2ReadMaskCopy,program);
              *(undefined4 *)(curInst + 0x124) = 0;
              goto setPushIndex;
            }
          }
          else {
            ((int (*)())Inst__shiftTargetField)(curInst,operandVReg,scale,destSelect,src1ReadMaskCopy,program);
            pushIndex = worklistCount;
            *(undefined4 *)(curInst + 0x124) = 0;
            if (worklistCount < worklistCapacity) {
              pushByteOffset = worklistCount * 4;
              _memset(pushByteOffset + worklistData,0,4);
              worklistCount = pushIndex + 1;
              pushedSlot = (undefined4 *)(pushByteOffset + worklistData);
            }
            else {
              pushedSlot = (undefined4 *)Vector__elementRefGrow(&worklistCapacity,worklistCount);
            }
            *pushedSlot = operandVReg;
          }
        }
      }
      else if (opcode == 0x14) {
        singleUse2 = IRInst__hasSingleUse(operandVReg,program);
        if ((singleUse2 != 0) && (singleUse2 = IRInst__hasSingleUse(callResult,program), singleUse2 != 0)) {
          ((int (*)())Inst__shiftTargetFieldFromProducer)(curInst,operandVReg,callResult,program,destSelect,src2ReadMaskCopy);
          ((int (*)())Inst__shiftTargetFieldFromProducer)(curInst,callResult,operandVReg,program,destSelect,src1ReadMaskCopy);
          isMov = (**(code **)(*operandVReg + 100))(operandVReg);
          if (isMov != 0) {
            operandFlagsPtr = (uint *)(operandVReg + 0x2e);
            for (srcIndex = 1; operandRecord = (**(code **)(*operandVReg + 0x14))(operandVReg), srcIndex <= operandRecord;
                srcIndex = srcIndex + 1) {
              operandFlags = *operandFlagsPtr;
              operandFlagsPtr = operandFlagsPtr + 6;
              if ((((operandFlags & 1) != 0) || ((operandFlags & 2) != 0)) ||
                 (operandRecord = IRInst__isSourceSelectIdentity(operandVReg,srcIndex), operandRecord == 0)) goto setIsMov2;
            }
            if ((operandVReg[0x48] == 0) && (operandVReg[0x49] == 0)) {
              if (((operandVReg[0x20] != 0) &&
                  ((flagResult = RegKind__flagBit0(operandVReg[0x26]), flagResult != 0 && ((operandVReg[5] & 2U) == 0))))
                 && (flagResult = (**(code **)(*operandVReg + 0x50))(operandVReg), flagResult == 0)) {
                lanesLeft = 4;
                laneByteCursor = operandVReg;
                do {
                  if ((uint)(*(byte *)(laneByteCursor + 0x27) - 2) < 2) goto setIsMov2;
                  laneByteCursor = (int *)((int)laneByteCursor + 1);
                  lanesLeft = lanesLeft + -1;
                } while (lanesLeft != 0);
              }
              IRInst__getOperandRecord(operandVReg,0);
              addrMode = IRInst__operandKindClass(operandVReg,0);
              if (((addrMode == 0) && ((operandVReg[5] & 2U) == 0)) && ((operandVReg[5] & 0x200U) == 0)) {
                *(int *)(program + 0x17c) = *(int *)(program + 0x17c) + 1;
                sourceDef2 = IRInst__getOperandSource(operandVReg,1);
                IRInst__setOperandSource(curInst,1,sourceDef2,0,*(undefined4 *)(program + 8));
                sourceDef = IRInst__getOperandSource(operandVReg,1);
                if (*(int *)(program + 0x478) < *(int *)(sourceDef + 0x160)) {
                  *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
                }
                else {
                  *(int *)(sourceDef + 0x160) = *(int *)(program + 0x478) + 1;
                }
                IRInst__dropCounterAndDeleteIfUnused(operandVReg,*(undefined4 *)(program + 8));
              }
            }
          }
setIsMov2:
          isMov2 = (**(code **)(*callResult + 100))(callResult);
          if (isMov2 != 0) {
            operandFlagsPtr = (uint *)(callResult + 0x2e);
            for (srcIndex2 = 1; operandRecord = (**(code **)(*callResult + 0x14))(callResult), srcIndex2 <= operandRecord;
                srcIndex2 = srcIndex2 + 1) {
              operandFlags2 = *operandFlagsPtr;
              operandFlagsPtr = operandFlagsPtr + 6;
              if ((((operandFlags2 & 1) != 0) || ((operandFlags2 & 2) != 0)) ||
                 (operandRecord = IRInst__isSourceSelectIdentity(callResult,srcIndex2), operandRecord == 0)) goto checkScale;
            }
            if ((callResult[0x48] == 0) && (callResult[0x49] == 0)) {
              if ((callResult[0x20] != 0) &&
                 (((flagResult2 = RegKind__flagBit0(callResult[0x26]), flagResult2 != 0 && ((callResult[5] & 2U) == 0)) &&
                  (flagResult2 = (**(code **)(*callResult + 0x50))(callResult), flagResult2 == 0)))) {
                lanesLeft2 = 4;
                laneByteCursor = callResult;
                do {
                  if ((uint)(*(byte *)(laneByteCursor + 0x27) - 2) < 2) goto checkScale;
                  laneByteCursor = (int *)((int)laneByteCursor + 1);
                  lanesLeft2 = lanesLeft2 + -1;
                } while (lanesLeft2 != 0);
              }
              IRInst__getOperandRecord(callResult,0);
              addrMode2 = IRInst__operandKindClass(callResult,0);
              if (((addrMode2 == 0) && ((callResult[5] & 2U) == 0)) && ((callResult[5] & 0x200U) == 0)) {
                *(int *)(program + 0x17c) = *(int *)(program + 0x17c) + 1;
                sourceDef2 = IRInst__getOperandSource(callResult,1);
                IRInst__setOperandSource(curInst,2,sourceDef2,0,*(undefined4 *)(program + 8));
                sourceDef = IRInst__getOperandSource(callResult,1);
                if (*(int *)(program + 0x478) < *(int *)(sourceDef + 0x160)) {
                  *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
                }
                else {
                  *(int *)(sourceDef + 0x160) = *(int *)(program + 0x478) + 1;
                }
                IRInst__dropCounterAndDeleteIfUnused(callResult,*(undefined4 *)(program + 8));
              }
            }
          }
        }
checkScale:
        if (scale != 0) {
          operandVReg2 = IRInst__getOperandSource(curInst,3);
          operandRecord2 = IRInst__getOperandRecord(curInst,3);
          SelectWord__readMask(src3ReadMask,*(undefined4 *)(operandRecord2 + 0x10));
          src3ReadMaskCopy = src3ReadMask[0];
          canApply2 = Inst__canShiftTargetField(curInst,operandVReg2,scale,destSelect,src3ReadMask[0],program);
          if (canApply2 != 0) {
            canApply2 = Inst__canShiftTargetField(curInst,operandVReg,scale,destSelect,src1ReadMaskCopy,program);
            if (canApply2 == 0) {
              canApply2 = Inst__canShiftTargetField(curInst,callResult,scale,destSelect,src2ReadMaskCopy,program);
              if (canApply2 == 0) break;
              ((int (*)())Inst__shiftTargetField)(curInst,callResult,scale,destSelect,src2ReadMaskCopy,program);
              pushIndex = worklistCount;
              *(undefined4 *)(curInst + 0x124) = 0;
              if (worklistCount < worklistCapacity) {
                pushByteOffset2 = worklistCount * 4;
                _memset(pushByteOffset2 + worklistData,0,4);
                worklistCount = pushIndex + 1;
                pushedSlot = (undefined4 *)(pushByteOffset2 + worklistData);
              }
              else {
                pushedSlot = (undefined4 *)Vector__elementRefGrow(&worklistCapacity,worklistCount);
              }
              *pushedSlot = callResult;
            }
            else {
              ((int (*)())Inst__shiftTargetField)(curInst,operandVReg,scale,destSelect,src1ReadMaskCopy,program);
              pushIndex = worklistCount;
              *(undefined4 *)(curInst + 0x124) = 0;
              if (worklistCount < worklistCapacity) {
                pushByteOffset3 = worklistCount * 4;
                _memset(pushByteOffset3 + worklistData,0,4);
                worklistCount = pushIndex + 1;
                pushedSlot = (undefined4 *)(pushByteOffset3 + worklistData);
              }
              else {
                pushedSlot = (undefined4 *)Vector__elementRefGrow(&worklistCapacity,worklistCount);
              }
              *pushedSlot = operandVReg;
            }
            ((int (*)())Inst__shiftTargetField)(curInst,operandVReg2,scale,destSelect,src3ReadMaskCopy,program);
            pushIndex = worklistCount;
            if (worklistCount < worklistCapacity) {
              pushByteOffset = worklistCount * 4;
              _memset(pushByteOffset + worklistData,0,4);
              worklistCount = pushIndex + 1;
              pushedSlot = (undefined4 *)(pushByteOffset + worklistData);
            }
            else {
              pushedSlot = (undefined4 *)Vector__elementRefGrow(&worklistCapacity,worklistCount);
            }
            *pushedSlot = operandVReg2;
          }
        }
      }
      else if (((opcode == 0x12) && (scale != 0)) &&
              ((canApply3 = Inst__canShiftTargetField(curInst,operandVReg,scale,destSelect,src1ReadMaskCopy,program), canApply3 != 0 &&
               (canApply3 = Inst__canShiftTargetField(curInst,callResult,scale,destSelect,src2ReadMaskCopy,program), canApply3 != 0)))) {
        *(undefined4 *)(curInst + 0x124) = 0;
        if (rootInst == curInst) {
          changedRoot = 1;
        }
        ((int (*)())Inst__shiftTargetField)(curInst,operandVReg,scale,destSelect,src1ReadMaskCopy,program);
        pushIndex = worklistCount;
        if (worklistCount < worklistCapacity) {
          pushByteOffset4 = worklistCount * 4;
          _memset(pushByteOffset4 + worklistData,0,4);
          worklistCount = pushIndex + 1;
          pushedSlot = (undefined4 *)(pushByteOffset4 + worklistData);
        }
        else {
          pushedSlot = (undefined4 *)Vector__elementRefGrow(&worklistCapacity,worklistCount);
        }
        *pushedSlot = operandVReg;
        if (operandVReg != callResult) {
          ((int (*)())Inst__shiftTargetField)(curInst,callResult,scale,destSelect,src2ReadMaskCopy,program);
setPushIndex:
          pushIndex = worklistCount;
          if (worklistCount < worklistCapacity) {
            pushByteOffset = worklistCount * 4;
            _memset(pushByteOffset + worklistData,0,4);
            worklistCount = pushIndex + 1;
            pushedSlot = (undefined4 *)(pushByteOffset + worklistData);
          }
          else {
            pushedSlot = (undefined4 *)Vector__elementRefGrow(&worklistCapacity,worklistCount);
          }
          *pushedSlot = callResult;
        }
      }
    }
  } while (worklistCount != 0);
  Arena__free(worklistArena,worklistData);
  return changedRoot;
}

/* Inst__foldCndWithConstantCondition @ 0x1595f0 (420 bytes) */
int Inst__foldCndWithConstantCondition(inst, program)
  undefined4 inst;
  int program;
{
  bool moreLanes;
  undefined4 mixSourceIndex;
  int isMix;
  int prevChoice;
  int flagBit7Result;
  int operandRecord3;
  int operandRecord2;
  bool choiceMismatch;
  int isCndOp;
  int operandRecord;
  int *a0;
  int laneChoice;
  undefined4 result;
  int lane;
  uint laneComponent;
  undefined4 condSelectWord [4];
  undefined4 absValue;
  float modifiedValue;
  
  isCndOp = IRInst__isCndFloatOp(inst);
  if (isCndOp == 0) {
loopSetResult:
    result = 0;
  }
  else {
    operandRecord2 = IRInst__getOperandRecord(inst,1);
    condSelectWord[0] = *(undefined4 *)(operandRecord2 + 0x10);
    lane = 0;
    prevChoice = -1;
    do {
      operandRecord = IRInst__getOperandRecord(inst,0);
      laneChoice = prevChoice;
      if (*(char *)(lane + operandRecord + 0x10) != '\x01') {
        laneComponent = (uint)*(byte *)((int)condSelectWord + lane);
        a0 = (int *)IRInst__getOperandSource(inst,1);
        isMix = (**(code **)(*a0 + 0x60))(a0);
        if (isMix != 0) {
          mixSourceIndex = IRInst__firstOperandWithSelectNot4(a0,laneComponent);
          operandRecord3 = IRInst__getOperandRecord(a0,mixSourceIndex);
          laneComponent = (uint)*(byte *)(laneComponent + operandRecord3 + 0x10);
          a0 = (int *)IRInst__getOperandSource(a0,mixSourceIndex);
        }
        flagBit7Result = RegKind__flagBit7(a0[0x26]);
        if ((flagBit7Result == 0) || (((int)*(char *)(a0 + 0x57) >> (laneComponent & 0x3f) & 1U) == 0))
        goto loopSetResult;
        IRInst__applyAbsModifier(&absValue,inst,1,a0[laneComponent * 6 + 8]);
        IRInst__applyNegateModifier(&modifiedValue,inst,1,absValue);
        laneChoice = ((bool (*)())evaluateCompareFloats)(inst,(double)modifiedValue,0.0);
        laneChoice = (laneChoice == 0) + 2;
        if ((prevChoice != -1) && (choiceMismatch = laneChoice != prevChoice, laneChoice = prevChoice, choiceMismatch)) goto loopSetResult;
      }
      moreLanes = lane != 3;
      lane = lane + 1;
      prevChoice = laneChoice;
    } while (moreLanes);
    *(int *)(program + 0x1ec) = *(int *)(program + 0x1ec) + 1;
    IRInst__replaceWithMovOfSource(inst,laneChoice,0,*(undefined4 *)(program + 8));
    result = 1;
  }
  return result;
}

/* Inst__normalizeCompareOpcode @ 0x159794 (964 bytes) */
int Inst__normalizeCompareOpcode(inst, allowFold, pass)
  int inst;
  int allowFold;
  uint pass;
{
  undefined4 operandSelect;
  int cloneResult;
  undefined4 opcodeInfo;
  undefined4 opcodeInfo2;
  int sourceDef2;
  int operandRecord;
  int sourceDef;
  int loopIndex;
  uint negateBit;
  int opcodeInfo1;
  undefined4 changed;
  int checkResult;
  int singleUseCheck;
  int *operandVReg;
  int operandVReg2;
  undefined4 producerSourceRegKind;
  int passStamp;
  int program;
  undefined4 operandSelectB;
  undefined4 halfConstantX;
  undefined4 halfConstantY;
  undefined4 halfConstantZ;
  undefined4 halfConstantW;
  undefined4 composedSelectOut [2];
  
  opcodeInfo1 = *(int *)(inst + 0x88);
  halfConstantW = 0x3f000000;
  halfConstantX = 0x3f000000;
  halfConstantY = 0x3f000000;
  halfConstantZ = 0x3f000000;
  if (*(int *)(opcodeInfo1 + 8) == 0x24) {
    opcodeInfo = Opcode__getInfo(0x25);
    *(undefined4 *)(inst + 0x88) = opcodeInfo;
    IROperand__setModifierBits(inst + 0xa4,1,1);
    IROperand__setModifierBits(inst + 0xa4,2,1);
    opcodeInfo1 = *(int *)(inst + 0x88);
    changed = 1;
  }
  else {
    changed = 0;
    if (*(int *)(opcodeInfo1 + 8) == 0x26) {
      changed = 1;
      opcodeInfo2 = Opcode__getInfo(0x25);
      *(undefined4 *)(inst + 0x88) = opcodeInfo2;
      IROperand__setModifierBits(inst + 0xa4,1,*(uint *)(inst + 0xb8) & 1 ^ 1);
      IRInst__swapOperands(inst,2,3,pass);
      opcodeInfo1 = *(int *)(inst + 0x88);
    }
  }
  if (((*(int *)(opcodeInfo1 + 8) == 0x25) && ((*(uint *)(*(int *)(pass + 0x6c4) + 0x30) & 8) != 0)) &&
     (allowFold != 0)) {
    sourceDef = IRInst__getOperandSource(inst,1);
    operandRecord = IRInst__getOperandRecord(sourceDef,0);
    operandSelectB = *(undefined4 *)(operandRecord + 0x10);
    if ((((*(uint *)(inst + 0xb8) & 2) == 0) && (*(int *)(*(int *)(sourceDef + 0x88) + 8) == 0x12))
       && (((*(uint *)(sourceDef + 0x14) & 0x200) == 0 &&
           ((*(int *)(sourceDef + 0x120) == 0 && (*(int *)(sourceDef + 0x124) == 0)))))) {
      sourceDef2 = IRInst__getOperandSource(sourceDef,1);
      producerSourceRegKind = 0;
      if (sourceDef2 != 0) {
        sourceDef2 = IRInst__getOperandSource(sourceDef,1);
        producerSourceRegKind = *(undefined4 *)(sourceDef2 + 0x98);
      }
      checkResult = Table1ea904__hasFlag0x11(producerSourceRegKind);
      if (checkResult == 0) {
        operandVReg = (int *)IRInst__getOperandSource(sourceDef,1);
        checkResult = (**(code **)(*operandVReg + 0x5c))(operandVReg);
        if (checkResult == 0) {
          return changed;
        }
      }
      if (((((*(uint *)(sourceDef + 0xb8) & 2) == 0) &&
           (negateBit = *(uint *)(inst + 0xb8) & 1, negateBit == (*(uint *)(sourceDef + 0xd0) & 1))) &&
          (negateBit != (*(uint *)(sourceDef + 0xb8) & 1))) &&
         (checkResult = IRInst__sourceMatchesConstant(sourceDef,2,operandSelectB,&halfConstantX), checkResult != 0)) {
        opcodeInfo = Opcode__getInfo(0x9d);
        *(undefined4 *)(inst + 0x88) = opcodeInfo;
        operandRecord = IRInst__getOperandRecord(sourceDef,1);
        operandSelect = *(undefined4 *)(operandRecord + 0x10);
        operandRecord = IRInst__getOperandRecord(inst,1);
        SelectWord__compose(composedSelectOut,operandSelect,*(undefined4 *)(operandRecord + 0x10));
        operandRecord = IRInst__getOperandRecord(inst,1);
        *(undefined4 *)(operandRecord + 0x10) = composedSelectOut[0];
        IROperand__setModifierBits(inst + 0xa4,1,0);
        IRInst__swapOperands(inst,2,3,pass);
        program = *(int *)(pass + 0x6c4);
        passStamp = *(int *)(program + 0x478);
        operandVReg = (int *)IRInst__getOperandSource(sourceDef,1);
        singleUseCheck = (**(code **)(*operandVReg + 0x5c))(operandVReg);
        if ((singleUseCheck == 0) || (singleUseCheck = IRInst__hasSingleUse(operandVReg,program), singleUseCheck != 0)) {
          IRInst__setOperandSource(inst,1,operandVReg,0,pass);
          if (passStamp < operandVReg[0x58]) {
            operandVReg[0x58] = operandVReg[0x58] + 1;
          }
          else {
            operandVReg[0x58] = passStamp + 1;
          }
        }
        else {
          cloneResult = IRInst__clone(operandVReg,pass,0);
          *(undefined4 *)(cloneResult + 0x94) = *(undefined4 *)(cloneResult + 0x14c);
          Block__insertInstAfter(operandVReg[0x56],operandVReg,cloneResult);
          IRInst__setOperandSource(inst,1,cloneResult,0,pass);
          *(int *)(cloneResult + 0x160) = *(int *)(program + 0x478) + 1;
          if (0 < *(int *)(cloneResult + 0x84)) {
            loopIndex = 1;
            do {
              operandVReg2 = IRInst__getOperandSource(cloneResult,loopIndex);
              if (passStamp < *(int *)(operandVReg2 + 0x160)) {
                *(int *)(operandVReg2 + 0x160) = *(int *)(operandVReg2 + 0x160) + 1;
              }
              else {
                *(int *)(operandVReg2 + 0x160) = passStamp + 1;
              }
              loopIndex = loopIndex + 1;
            } while (loopIndex <= *(int *)(cloneResult + 0x84));
          }
        }
        IRInst__dropCounterAndDeleteIfUnused(sourceDef,pass);
        changed = 1;
      }
    }
  }
  return changed;
}

/* Inst__foldCompareChain_00159b58 @ 0x159b58 (2844 bytes) */
int Inst__foldCompareChain_00159b58(node, allowFold, pass)
  int node;
  undefined4 allowFold;
  int pass;
{
  uint compareResultA;
  int *resultSource;
  int useStampB;
  int compareKind;
  int vcall5cResultC;
  int useStampPlus1;
  int useStamp;
  undefined4 operandSelect;
  undefined4 dropCounterAndDeleteIfUnusedResult;
  int vcall5cResultB;
  int sourceLanesAllWrittenResult;
  uint source1Flags;
  uint negateFlag;
  int operandIndex3;
  int operandIndex2;
  int operandIndex;
  int inst;
  int uniformSourceConstant2;
  int uniformSourceConstant3;
  int hasSingleUse;
  int uniformSourceConstant;
  undefined4 sourceDef3;
  int sourceDef2;
  int operandRecord;
  int operandRecord3;
  int sourceDef4;
  int sourceDef;
  int operandRecord2;
  int *operandVReg;
  float compareLiteral;
  int vcall5cResult;
  int *sourceForNode;
  int *chainSource;
  undefined4 movSourceIndex;
  int checkResult;
  undefined4 a1;
  uint compareResultB;
  undefined4 staleArg4;
  undefined4 staleArg5;
  int opcodeDesc;
  undefined4 operandSelectB;
  int vregId;
  uint negateFlagB;
  uint compiler;
  double literalValue;
  undefined1 instSecondConstant [4];
  undefined4 param_3_w;
  undefined1 instThirdConstant [4];
  undefined4 param_3_w2;
  undefined1 nodeConstant [4];
  float constantC0;
  undefined1 nodeSecondConstant [4];
  float constantC1;
  undefined1 producerSecondConstant [4];
  float constantD0;
  undefined1 producerThirdConstant [4];
  float constantD1;
  undefined4 scaledConst2;
  undefined4 scaledConst3;
  undefined4 clampedConst2;
  undefined4 clampedConst3;
  undefined4 absConst2;
  undefined4 absConst3;
  float foldedConst2;
  float foldedConst3;
  undefined4 composedSelectA;
  undefined4 composedSelectB;
  undefined4 composedSelectC;
  undefined4 composedSelectOut [3];
  float chosenConst;
  
  compiler = *(uint *)(pass + 8);
  if ((((*(int *)(*(int *)(compiler + 0x6c4) + 0x214) + *(int *)(*(int *)(compiler + 0x6c4) + 0x218) <
         *(int *)(compiler + 0x6a0)) && (node != 0)) && (0 < *(int *)(node + 0x84))) &&
     (inst = IRInst__getOperandSource(node,1), inst != 0)) {
    ((int (*)())Inst__normalizeCompareOpcode)(node,allowFold,compiler);
    ((int (*)())Inst__normalizeCompareOpcode)(inst,allowFold,compiler);
    opcodeDesc = *(int *)(node + 0x88);
    if ((*(int *)(opcodeDesc + 8) == 0x25) && (*(int *)(*(int *)(inst + 0x88) + 8) == 0x25)) {
      sourceLanesAllWrittenResult = IRInst__sourceLanesAllWritten(node,1);
      if (sourceLanesAllWrittenResult != 0) {
        operandRecord = IRInst__getOperandRecord(inst,0);
        uniformSourceConstant2 = IRInst__getUniformSourceConstant(inst,2,*(undefined4 *)(operandRecord + 0x10),instSecondConstant);
        if (uniformSourceConstant2 != 0) {
          operandRecord = IRInst__getOperandRecord(inst,0);
          uniformSourceConstant2 = IRInst__getUniformSourceConstant(inst,3,*(undefined4 *)(operandRecord + 0x10),instThirdConstant);
          if (uniformSourceConstant2 != 0) {
            *(int *)(pass + 0x214) = *(int *)(pass + 0x214) + 1;
            operandVReg = (int *)IRInst__getOperandSource(inst,1);
            vcall5cResultC = (**(code **)(*operandVReg + 0x5c))(operandVReg);
            chainSource = operandVReg;
            if ((vcall5cResultC != 0) && (vcall5cResultC = IRInst__hasSingleUse(operandVReg,pass), vcall5cResultC == 0)) {
              chainSource = (int *)IRInst__clone(operandVReg,compiler,0);
              chainSource[0x25] = chainSource[0x53];
              Block__insertInstAfter(operandVReg[0x56],operandVReg,chainSource);
              chainSource[0x58] = *(int *)(pass + 0x478);
              if (0 < chainSource[0x21]) {
                operandIndex2 = 1;
                do {
                  sourceDef4 = IRInst__getOperandSource(chainSource,operandIndex2);
                  if (*(int *)(pass + 0x478) < *(int *)(sourceDef4 + 0x160)) {
                    *(int *)(sourceDef4 + 0x160) = *(int *)(sourceDef4 + 0x160) + 1;
                  }
                  else {
                    *(int *)(sourceDef4 + 0x160) = *(int *)(pass + 0x478) + 1;
                  }
                  operandIndex2 = operandIndex2 + 1;
                } while (operandIndex2 <= chainSource[0x21]);
              }
            }
            IRInst__scaleByOutputScale(&scaledConst2,inst,param_3_w);
            IRInst__scaleByOutputScale(&scaledConst3,inst,param_3_w2);
            IRInst__clampOutputValue(&clampedConst2,inst,scaledConst2);
            IRInst__clampOutputValue(&clampedConst3,inst,scaledConst3);
            IRInst__applyAbsModifier(&absConst2,node,1,clampedConst2);
            IRInst__applyAbsModifier(&absConst3,node,1,clampedConst3);
            IRInst__applyNegateModifier(&foldedConst2,node,1,absConst2);
            movSourceIndex = 1;
            IRInst__applyNegateModifier(&foldedConst3,node,1,absConst3);
            chosenConst = foldedConst2;
            if ((!(foldedConst2 < 0.0)) || (chosenConst = foldedConst3,!(foldedConst3 < 0.0))) {
              if ((!(0.0 <= foldedConst2)) || (chosenConst = foldedConst3,!(0.0 <= foldedConst3))) {
                source1Flags = *(uint *)(inst + 0xb8);
                vcall5cResultB = (**(code **)(*chainSource + 0x5c))
                                  (chainSource,a1,movSourceIndex,absConst3,staleArg4,staleArg5,*(code **)(*chainSource + 0x5c));
                sourceForNode = chainSource;
                if (vcall5cResultB != 0) {
                  useStamp = *(int *)(pass + 0x478);
                  sourceForNode = (int *)IRInst__clone(chainSource,*(undefined4 *)(pass + 8),0);
                  vregId = sourceForNode[0x53];
                  operandRecord = IRInst__getOperandRecord(sourceForNode,0);
                  *(int *)(operandRecord + 8) = vregId;
                  sourceForNode[0x58] = useStamp;
                  for (operandIndex3 = 1; vregId = (**(code **)(*sourceForNode + 0x14))(sourceForNode), operandIndex3 <= vregId;
                      operandIndex3 = operandIndex3 + 1) {
                    vregId = IRInst__getOperandSource(sourceForNode,operandIndex3);
                    if (useStamp < *(int *)(vregId + 0x160)) {
                      *(int *)(vregId + 0x160) = *(int *)(vregId + 0x160) + 1;
                    }
                    else {
                      *(int *)(vregId + 0x160) = useStamp + 1;
                    }
                  }
                  Block__insertInstBefore(chainSource[0x56],chainSource,sourceForNode);
                }
                IRInst__setOperandSource(node,1,sourceForNode,0,compiler);
                if (*(int *)(pass + 0x478) < sourceForNode[0x58]) {
                  sourceForNode[0x58] = sourceForNode[0x58] + 1;
                }
                else {
                  sourceForNode[0x58] = *(int *)(pass + 0x478) + 1;
                }
                IROperand__setModifierBits(node + 0xa4,1,source1Flags & 1);
                IROperand__setModifierBits(node + 0xa4,2,source1Flags >> 1 & 1);
                operandRecord = IRInst__getOperandRecord(inst,1);
                operandSelect = *(undefined4 *)(operandRecord + 0x10);
                operandRecord = IRInst__getOperandRecord(node,1);
                SelectWord__compose(&composedSelectA,operandSelect,*(undefined4 *)(operandRecord + 0x10));
                operandRecord = IRInst__getOperandRecord(node,1);
                *(undefined4 *)(operandRecord + 0x10) = composedSelectA;
                if ((!(0.0 <= foldedConst2)) || (chosenConst = foldedConst3,!(foldedConst3 < 0.0))) {
                  IRInst__swapOperands(node,2,3,compiler);
                }
                dropCounterAndDeleteIfUnusedResult = IRInst__dropCounterAndDeleteIfUnused(inst,compiler);
                return dropCounterAndDeleteIfUnusedResult;
              }
              movSourceIndex = 2;
            }
            else {
              movSourceIndex = 3;
            }
            IRInst__replaceWithMovOfSource(node,movSourceIndex,0,compiler);
            return 0;
          }
        }
      }
      opcodeDesc = *(int *)(node + 0x88);
    }
    if (*(int *)(opcodeDesc + 8) == 0x8b) {
      compareKind = *(int *)(node + 300);
      operandRecord2 = IRInst__getOperandRecord(node,0);
      uniformSourceConstant = IRInst__getUniformSourceConstant(node,2,*(undefined4 *)(operandRecord2 + 0x10),nodeConstant);
      if (uniformSourceConstant == 0) {
        operandRecord2 = IRInst__getOperandRecord(node,0);
        uniformSourceConstant = IRInst__getUniformSourceConstant(node,1,*(undefined4 *)(operandRecord2 + 0x10),nodeConstant);
        if (uniformSourceConstant == 0) {
          return 0;
        }
        IRInst__swapOperands(node,1,2,compiler);
        compareKind = *(int *)(ptrTo_compareConditionMapTable_001e90f8 + compareKind * 4);
        *(int *)(node + 300) = compareKind;
      }
      sourceDef = IRInst__getOperandSource(node,1);
      if (((*(uint *)(node + 0xb8) & 2) == 0) && ((*(uint *)(node + 0xd0) & 2) == 0)) {
        if ((*(int *)(*(int *)(sourceDef + 0x88) + 8) == 0x12) &&
           (((constantC0 == 0.0 && (*(int *)(sourceDef + 0x120) == 0)) &&
            ((*(uint *)(sourceDef + 0x14) & 0x200) == 0)))) {
          operandRecord = IRInst__getOperandRecord(node,1);
          operandSelectB = *(undefined4 *)(operandRecord + 0x10);
          *(int *)(pass + 0x218) = *(int *)(pass + 0x218) + 1;
          sourceDef3 = IRInst__getOperandSource(node,2);
          IRInst__dropCounterAndDeleteIfUnused(sourceDef3,compiler);
          sourceDef3 = IRInst__getOperandSource(sourceDef,1);
          IRInst__setOperandSource(node,1,sourceDef3,0,compiler);
          operandRecord = IRInst__getOperandRecord(sourceDef,1);
          SelectWord__compose(&composedSelectB,*(undefined4 *)(operandRecord + 0x10),operandSelectB);
          operandRecord = IRInst__getOperandRecord(node,1);
          *(undefined4 *)(operandRecord + 0x10) = composedSelectB;
          sourceDef2 = IRInst__getOperandSource(sourceDef,1);
          if (*(int *)(pass + 0x478) < *(int *)(sourceDef2 + 0x160)) {
            *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + 1;
          }
          else {
            *(int *)(sourceDef2 + 0x160) = *(int *)(pass + 0x478) + 1;
          }
          IROperand__setModifierBits(node + 0xa4,2,*(uint *)(sourceDef + 0xb8) >> 1 & 1);
          sourceDef3 = IRInst__getOperandSource(sourceDef,2);
          IRInst__setOperandSource(node,2,sourceDef3,0,compiler);
          operandRecord = IRInst__getOperandRecord(sourceDef,2);
          SelectWord__compose(&composedSelectC,*(undefined4 *)(operandRecord + 0x10),operandSelectB);
          operandRecord = IRInst__getOperandRecord(node,2);
          *(undefined4 *)(operandRecord + 0x10) = composedSelectC;
          sourceDef2 = IRInst__getOperandSource(sourceDef,2);
          if (*(int *)(pass + 0x478) < *(int *)(sourceDef2 + 0x160)) {
            *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + 1;
          }
          else {
            *(int *)(sourceDef2 + 0x160) = *(int *)(pass + 0x478) + 1;
          }
          IROperand__setModifierBits(node + 0xbc,2,*(uint *)(sourceDef + 0xd0) >> 1 & 1);
          negateFlagB = *(uint *)(node + 0xb8) & 1;
          negateFlag = negateFlagB;
          if ((*(uint *)(sourceDef + 0xb8) & 1) != 0) {
            negateFlag = negateFlagB ^ 1;
          }
          if ((*(uint *)(sourceDef + 0xd0) & 1) != 0) {
            negateFlagB = negateFlagB ^ 1;
          }
          IROperand__setModifierBits(node + 0xa4,1,negateFlag);
          IROperand__setModifierBits(node + 0xbc,1,negateFlagB ^ 1);
          dropCounterAndDeleteIfUnusedResult = IRInst__dropCounterAndDeleteIfUnused(sourceDef,compiler);
          return dropCounterAndDeleteIfUnusedResult;
        }
        operandRecord3 = IRInst__getOperandRecord(node,0);
        checkResult = IRInst__getUniformSourceConstant(node,2,*(undefined4 *)(operandRecord3 + 0x10),nodeSecondConstant);
        if (((*(int *)(*(int *)(sourceDef + 0x88) + 8) == 0x25) && (checkResult != 0)) &&
           ((constantC1 == 0.0 &&
            (((*(uint *)(sourceDef + 0x14) & 0x200) == 0 ||
             (checkResult = IRInst__sourceReadMaskAvoidsDestKind1(node,1,sourceDef,pass), checkResult != 0)))))) {
          operandRecord3 = IRInst__getOperandRecord(sourceDef,0);
          uniformSourceConstant3 = IRInst__getUniformSourceConstant(sourceDef,2,*(undefined4 *)(operandRecord3 + 0x10),producerSecondConstant);
          if (uniformSourceConstant3 != 0) {
            operandRecord3 = IRInst__getOperandRecord(sourceDef,0);
            uniformSourceConstant3 = IRInst__getUniformSourceConstant(sourceDef,3,*(undefined4 *)(operandRecord3 + 0x10),producerThirdConstant);
            if (uniformSourceConstant3 != 0) {
              *(int *)(pass + 0x218) = *(int *)(pass + 0x218) + 1;
              switch(compareKind) {
              case 0:
                compareResultA = (uint)(constantC0 == constantD1);
                compareResultB = (uint)(constantC0 == constantD0);
                break;
              case 1:
                compareResultA = (uint)(constantC0 != constantD1);
                compareResultB = (uint)(constantC0 != constantD0);
                break;
              case 2:
                compareResultA = (uint)(constantC0 < constantD1);
                compareResultB = (uint)(constantC0 < constantD0);
                break;
              case 3:
                compareResultA = (uint)(constantC0 <= constantD1);
                compareResultB = (uint)(constantC0 <= constantD0);
                break;
              case 4:
                compareResultA = (uint)(constantD1 < constantC0);
                compareResultB = (uint)(constantD0 < constantC0);
                break;
              case 5:
                compareResultA = (uint)(constantD1 <= constantC0);
                compareResultB = (uint)(constantD0 <= constantC0);
                break;
              default:
                goto returnZero;
              }
              operandRecord = IRInst__getOperandRecord(sourceDef,1);
              operandSelect = *(undefined4 *)(operandRecord + 0x10);
              operandRecord = IRInst__getOperandRecord(node,1);
              SelectWord__compose(composedSelectOut,operandSelect,*(undefined4 *)(operandRecord + 0x10));
              IRInst__copyOperandFrom(node,1,sourceDef,1);
              operandRecord = IRInst__getOperandRecord(node,1);
              *(undefined4 *)(operandRecord + 0x10) = composedSelectOut[0];
              if (compareResultB == compareResultA) {
                if (compareResultB == 0) {
                  compareLiteral = 1.0;
                }
                else {
                  compareLiteral = 0.0;
                }
                literalValue = (double)compareLiteral;
                resultSource = (int *)0x0;
                ((void (*)())IRInst__makeLiteralVec4Float)(node,pass,1,literalValue,literalValue,literalValue,literalValue);
              }
              else {
                resultSource = (int *)IRInst__getOperandSource(sourceDef,1);
                if (*(int *)(pass + 0x478) < resultSource[0x58]) {
                  resultSource[0x58] = resultSource[0x58] + 1;
                }
                else {
                  resultSource[0x58] = *(int *)(pass + 0x478) + 1;
                }
                *(uint *)(node + 300) = (compareResultB ^ 1) + 3;
              }
              dropCounterAndDeleteIfUnusedResult = IRInst__dropCounterAndDeleteIfUnused(sourceDef,compiler);
              if (resultSource == (int *)0x0) {
                return dropCounterAndDeleteIfUnusedResult;
              }
              vcall5cResult = (**(code **)(*resultSource + 0x5c))(resultSource);
              if (vcall5cResult == 0) {
                return dropCounterAndDeleteIfUnusedResult;
              }
              hasSingleUse = IRInst__hasSingleUse(resultSource,pass);
              if (hasSingleUse == 0) {
                useStampB = *(int *)(pass + 0x478);
                resultSource[0x58] = resultSource[0x58] + -1;
                useStampPlus1 = useStampB + 1;
                resultSource = (int *)IRInst__clone(resultSource,*(undefined4 *)(pass + 8),0);
                vregId = resultSource[0x53];
                operandRecord2 = IRInst__getOperandRecord(resultSource,0);
                *(int *)(operandRecord2 + 8) = vregId;
                resultSource[0x58] = useStampPlus1;
                for (operandIndex = 1; vregId = (**(code **)(*resultSource + 0x14))(resultSource), operandIndex <= vregId;
                    operandIndex = operandIndex + 1) {
                  vregId = IRInst__getOperandSource(resultSource,operandIndex);
                  if (useStampB < *(int *)(vregId + 0x160)) {
                    *(int *)(vregId + 0x160) = *(int *)(vregId + 0x160) + 1;
                  }
                  else {
                    *(int *)(vregId + 0x160) = useStampPlus1;
                  }
                }
                IRInst__setOperandSource(node,1,resultSource,0,compiler);
                Block__insertInstBefore(*(undefined4 *)(node + 0x158),node,resultSource);
                return dropCounterAndDeleteIfUnusedResult;
              }
              return dropCounterAndDeleteIfUnusedResult;
            }
          }
        }
      }
    }
  }
returnZero:
  return 0;
}

/* Inst__takeOutCommonFactor @ 0x15a68c (3608 bytes) */
int Inst__takeOutCommonFactor(commonInst, pass)
  int commonInst;
  int pass;
{
  int loopIndex2;
  uint userSlotDown;
  uint userIndex;
  uint operandModifiers;
  int *elementPtr;
  int *newMul;
  int *userInst;
  int slotOffset;
  int producerInst;
  int slotByteOffsetB;
  uint vectorFilledCount2;
  uint vectorFilledCount;
  undefined4 operandIndex11;
  uint *vector6;
  uint *vector5;
  int *inst9;
  int *inst7;
  int *newSource3;
  int *vector4;
  int *vector3;
  int *vector2;
  int *inst6;
  int *vector;
  int operandIndex9;
  int operandIndex8;
  int operandIndex7;
  int operandIndex6;
  int operandIndex5;
  int operandIndex3;
  int inst5;
  int inst4;
  int inst3;
  int inst2;
  int inst1;
  int operandIndex2;
  int allocation;
  int hasSingleUse;
  undefined4 operandRecord3;
  undefined4 sourceDef;
  int operandRecord2;
  int operandRecord;
  int sourceDef2;
  int *operandVReg2;
  int *operandVReg;
  bool foundNonIdentity;
  bool foundNonIdentityB;
  int allocation2;
  int allocation3;
  int userBytes;
  uint otherAbsOperand;
  undefined4 *elementPtrB;
  int operandCountOrResult;
  int scanIndex;
  int *operandSlotC;
  int *scanHeadInst;
  int operandLimit;
  int *operandModPtr;
  int operandIndex;
  int operandVReg3;
  void *inst;
  undefined4 staleArg4;
  undefined4 compilerCtx;
  undefined4 staleArg6;
  code *a7;
  int chainPairCursor;
  int scanOperandRecord;
  int headOperandRecord;
  uint userCount;
  int byteOffset;
  int *chainHeadSlotC;
  int *chainHeadSlotB;
  int *chainEndSlotC;
  undefined4 maskedSelect;
  uint pairAbsOperand;
  uint newInstFlags;
  uint chainAbsBitB;
  uint chainAbsBitA;
  uint *modPtr;
  int *inst8;
  int operandIndex4;
  int iStack00000018;
  undefined4 writeMaskOut;
  undefined4 maskedSelectOut;
  int loopIndex;
  undefined4 newSource2;
  undefined4 newSource;
  int otherOperandIdx;
  int nextIndex;
  uint absOperand1;
  int commonOperandIdx;
  int operandIndex10;
  int *chainEndSlotA;
  int commonSelect;
  int otherSelect;
  int otherOperandOffset;
  
  userCount = *(uint *)(*(int *)(commonInst + 0x10) + 4);
  userBytes = userCount << 2;
  iStack00000018 = commonInst;
  allocation2 = Arena__alloc(*(undefined4 *)(*(int *)(pass + 8) + 0x378),userBytes);
  allocation3 = Arena__alloc(*(undefined4 *)(*(int *)(pass + 8) + 0x378),userBytes);
  allocation = Arena__alloc(*(undefined4 *)(*(int *)(pass + 8) + 0x378),userBytes);
  if (0 < (int)userCount) {
    userIndex = 0;
    loopIndex2 = 0;
    byteOffset = 0;
    do {
      vector5 = *(uint **)(iStack00000018 + 0x10);
      if (userIndex < *vector5) {
        vectorFilledCount = vector5[1];
        if (vectorFilledCount <= userIndex) {
          _memset(vectorFilledCount * 4 + vector5[2],0,(userIndex - vectorFilledCount) * 4 + 4);
          vector5[1] = userIndex + 1;
        }
        elementPtrB = (undefined4 *)(byteOffset + vector5[2]);
      }
      else {
        elementPtrB = (undefined4 *)Vector__elementRefGrow(vector5,userIndex);
      }
      userIndex = userIndex + 1;
      inst7 = (int *)*elementPtrB;
      foundNonIdentityB = false;
      *(int **)(byteOffset + allocation2) = inst7;
      *(undefined4 *)(byteOffset + allocation3) = 0;
      *(undefined4 *)(byteOffset + allocation) = 0;
      while ((((*(int *)(inst7[0x22] + 8) == 0x13 && ((inst7[5] & 0x200U) == 0)) &&
              (operandIndex8 = IRInst__hasSingleUse(inst7,pass), operandIndex8 != 0)) && (inst7[0x48] == 0))) {
        vector = (int *)inst7[4];
        if (*vector == 0) {
          elementPtrB = (undefined4 *)Vector__elementRefGrow(vector,0);
        }
        else {
          if (vector[1] == 0) {
            *(undefined4 *)vector[2] = 0;
            vector[1] = 1;
          }
          elementPtrB = (undefined4 *)vector[2];
        }
        inst6 = (int *)*elementPtrB;
        foundNonIdentity = false;
        modPtr = (uint *)(inst6 + 0x2e);
        for (operandIndex8 = 1; operandCountOrResult = (**(code **)(*inst6 + 0x14))(inst6), operandIndex8 <= operandCountOrResult;
            operandIndex8 = operandIndex8 + 1) {
          operandVReg = (int *)IRInst__getOperandSource(inst6,operandIndex8);
          if (inst7 == operandVReg) {
            operandRecord2 = IRInst__getOperandRecord(inst6,operandIndex8);
            operandCountOrResult = SelectWord__isIdentity(*(undefined4 *)(operandRecord2 + 0x10));
            if ((operandCountOrResult == 0) || ((*modPtr & 2) != 0)) {
              foundNonIdentity = true;
            }
            *(int *)(byteOffset + allocation) = operandIndex8;
          }
          modPtr = modPtr + 6;
        }
        if (foundNonIdentity) break;
        foundNonIdentityB = true;
        inst7 = inst6;
      }
      if (foundNonIdentityB) {
        if (((inst7[5] & 0x200U) != 0) ||
           ((*(int *)(inst7[0x22] + 8) != 0x12 && (*(int *)(inst7[0x22] + 8) != 0x14))))
        goto storeByteOffset;
        *(undefined4 *)(byteOffset + allocation3) = inst7;
        loopIndex2 = loopIndex2 + 1;
      }
      else if (((*(int *)(inst7[0x22] + 8) == 0x14) && ((inst7[5] & 0x200U) == 0)) &&
              ((operandIndex8 = IRInst__getOperandSource(inst7,1), iStack00000018 == operandIndex8 ||
               (operandIndex8 = IRInst__getOperandSource(inst7,2), iStack00000018 == operandIndex8)))) {
        *(undefined4 *)(byteOffset + allocation3) = inst7;
        operandCountOrResult = IRInst__getOperandSource(inst7,1);
        operandIndex8 = 2;
        if (iStack00000018 == operandCountOrResult) {
          operandIndex8 = 1;
        }
        loopIndex2 = loopIndex2 + 1;
        *(int *)(byteOffset + allocation) = operandIndex8;
      }
      else {
storeByteOffset:
        *(undefined4 *)(byteOffset + allocation2) = 0;
      }
      byteOffset = byteOffset + 4;
    } while (userCount != userIndex);
    if (1 < loopIndex2) {
      chainPairCursor = 0;
      maskedSelect = 0;
      do {
        slotOffset = chainPairCursor * 4;
        chainHeadSlotB = (int *)(allocation2 + slotOffset);
        if ((*(int *)(allocation2 + slotOffset) == 0) ||
           ((*(uint *)(*(int *)(allocation2 + slotOffset) + 0x14) & 1) == 0)) {
loopSetChainPairCursor:
          chainPairCursor = chainPairCursor + 1;
        }
        else {
          chainEndSlotA = (int *)(allocation3 + slotOffset);
          operandIndex9 = 1;
          if ((*(uint *)(*(int *)(allocation3 + slotOffset) + 0x14) & 1) == 0) goto loopSetChainPairCursor;
          for (; operandCountOrResult = (**(code **)(*(int *)*chainHeadSlotB + 0x14))((int *)*chainHeadSlotB), operandIndex9 <= operandCountOrResult;
              operandIndex9 = operandIndex9 + 1) {
            operandCountOrResult = IRInst__getOperandSource(*chainHeadSlotB,operandIndex9);
            if (iStack00000018 == operandCountOrResult) {
              operandCountOrResult = IRInst__getOperandRecord(*chainHeadSlotB,operandIndex9);
              commonSelect = *(int *)(operandCountOrResult + 0x10);
              absOperand1 = *(uint *)(operandIndex9 * 0x18 + *chainHeadSlotB + 0xa0) >> 1 & 1;
              commonOperandIdx = operandIndex9;
              goto setNextIndex;
            }
          }
          commonOperandIdx = 0;
          absOperand1 = 0;
setNextIndex:
          nextIndex = chainPairCursor + 1;
          chainPairCursor = nextIndex;
          if (nextIndex < (int)userCount) {
            slotByteOffsetB = nextIndex * 4;
            chainEndSlotC = (int *)(allocation3 + slotByteOffsetB);
            chainHeadSlotC = (int *)(allocation2 + slotByteOffsetB);
            operandIndex10 = 3 - commonOperandIdx;
            operandSlotC = (int *)(allocation + slotByteOffsetB);
            scanIndex = 0;
            otherOperandOffset = operandIndex10 * 0x18 + 0x80;
            do {
              scanHeadInst = (int *)*chainHeadSlotC;
              if ((((scanHeadInst != (int *)0x0) && ((scanHeadInst[5] & 1U) != 0)) &&
                  ((*(uint *)(*chainEndSlotC + 0x14) & 1) != 0)) &&
                 ((scanHeadInst != (int *)*chainHeadSlotB && (*chainEndSlotA == *chainEndSlotC)))) {
                if ((*(int *)(allocation + slotOffset) != *operandSlotC) &&
                   (((*(int *)(*(int *)(*chainEndSlotA + 0x88) + 8) != 0x14 ||
                     (*(int *)(allocation + slotOffset) == 3)) || (*operandSlotC == 3)))) {
                  pairAbsOperand = 0;
                  for (operandIndex2 = 1; operandCountOrResult = (**(code **)(*scanHeadInst + 0x14))(scanHeadInst), operandIndex2 <= operandCountOrResult;
                      operandIndex2 = operandIndex2 + 1) {
                    operandCountOrResult = IRInst__getOperandSource(*chainHeadSlotC,operandIndex2);
                    if (iStack00000018 == operandCountOrResult) {
                      operandCountOrResult = IRInst__getOperandRecord(*chainHeadSlotC,operandIndex2);
                      otherSelect = *(int *)(operandCountOrResult + 0x10);
                      scanHeadInst = (int *)*chainHeadSlotC;
                      pairAbsOperand = (uint)scanHeadInst[operandIndex2 * 6 + 0x28] >> 1 & 1;
                      if ((otherSelect == commonSelect) && (otherAbsOperand = absOperand1, absOperand1 == pairAbsOperand))
                      goto setOtherOperandIdx;
                    }
                    else {
                      scanHeadInst = (int *)*chainHeadSlotC;
                    }
                  }
                  otherOperandIdx = 0;
                  otherAbsOperand = pairAbsOperand;
                  operandIndex2 = otherOperandIdx;
setOtherOperandIdx:
                  otherOperandIdx = operandIndex2;
                  if ((otherSelect == commonSelect) && (absOperand1 == otherAbsOperand)) {
                    *(int *)(pass + 0x1cc) = *(int *)(pass + 0x1cc) + 1;
                    inst1 = *chainHeadSlotB;
                    if (inst1 != *chainEndSlotA) {
                      vector2 = *(int **)(inst1 + 0x10);
                      if (*vector2 == 0) {
                        elementPtrB = (undefined4 *)Vector__elementRefGrow(vector2,0);
                        inst1 = *chainHeadSlotB;
                      }
                      else {
                        if (vector2[1] == 0) {
                          *(undefined4 *)vector2[2] = 0;
                          vector2[1] = 1;
                          inst1 = *chainHeadSlotB;
                        }
                        elementPtrB = (undefined4 *)vector2[2];
                      }
                      inst8 = (int *)*elementPtrB;
                      operandModPtr = inst8 + 0x26;
                      newSource = IRInst__getOperandSource(inst1,operandIndex10);
                      operandRecord = IRInst__getOperandRecord(*chainHeadSlotB,operandIndex10);
                      userInst = (int *)*chainHeadSlotB;
                      headOperandRecord = *(int *)(operandRecord + 0x10);
                      operandModifiers = *(uint *)((int)userInst + otherOperandOffset + 0x20);
                      chainAbsBitA = userInst[commonOperandIdx * 6 + 0x28];
                      (**(code **)(*userInst + 0xc))
                                (userInst,1,*(undefined4 *)(pass + 8),staleArg4,compilerCtx,staleArg6,operandModifiers,
                                 *(code **)(*userInst + 0xc));
                      for (operandIndex5 = 1; operandLimit = (**(code **)(*inst8 + 0x14))(inst8),
                          operandIndex5 <= operandLimit; operandIndex5 = operandIndex5 + 1) {
                        operandLimit = IRInst__getOperandSource(inst8,operandIndex5);
                        if (operandLimit == *chainHeadSlotB) {
                          compilerCtx = *(undefined4 *)(pass + 8);
                          staleArg4 = 1;
                          IRInst__setOperandSource(inst8,operandIndex5,newSource,1,compilerCtx);
                          if (operandIndex5 == 0) {
                            inst8[0x27] = headOperandRecord;
                          }
                          else {
                            operandLimit = IRInst__getOperandRecord(inst8,operandIndex5);
                            *(int *)(operandLimit + 0x10) = headOperandRecord;
                          }
                          IROperand__setModifierBits(operandModPtr + 3,2,operandModifiers >> 1 & 1);
                          IROperand__setModifierBits(operandModPtr + 3,1,(chainAbsBitA ^ operandModifiers) & 1 ^ operandModPtr[8] & 1U);
                        }
                        operandModPtr = operandModPtr + 6;
                      }
                    }
                    inst2 = *chainHeadSlotC;
                    if (inst2 != *chainEndSlotC) {
                      vector3 = *(int **)(inst2 + 0x10);
                      if (*vector3 == 0) {
                        elementPtrB = (undefined4 *)Vector__elementRefGrow(vector3,0);
                        inst2 = *chainHeadSlotC;
                      }
                      else {
                        if (vector3[1] == 0) {
                          *(undefined4 *)vector3[2] = 0;
                          vector3[1] = 1;
                          inst2 = *chainHeadSlotC;
                        }
                        elementPtrB = (undefined4 *)vector3[2];
                      }
                      inst9 = (int *)*elementPtrB;
                      operandIndex6 = 3 - otherOperandIdx;
                      operandModPtr = inst9 + 0x26;
                      newSource2 = IRInst__getOperandSource(inst2,operandIndex6);
                      operandRecord = IRInst__getOperandRecord(*chainHeadSlotC,operandIndex6);
                      userInst = (int *)*chainHeadSlotC;
                      scanOperandRecord = *(int *)(operandRecord + 0x10);
                      a7 = *(code **)(*userInst + 0xc);
                      operandModifiers = userInst[operandIndex6 * 6 + 0x28];
                      chainAbsBitB = userInst[otherOperandIdx * 6 + 0x28];
                      (*a7)(userInst,1,*(undefined4 *)(pass + 8),staleArg4,compilerCtx,staleArg6,*userInst,a7);
                      for (operandIndex7 = 1; operandLimit = (**(code **)(*inst9 + 0x14))(inst9),
                          operandIndex7 <= operandLimit; operandIndex7 = operandIndex7 + 1) {
                        operandLimit = IRInst__getOperandSource(inst9,operandIndex7);
                        if (operandLimit == *chainHeadSlotC) {
                          IRInst__setOperandSource(inst9,operandIndex7,newSource2,1,*(undefined4 *)(pass + 8));
                          if (operandIndex7 == 0) {
                            inst9[0x27] = scanOperandRecord;
                          }
                          else {
                            operandLimit = IRInst__getOperandRecord(inst9,operandIndex7);
                            *(int *)(operandLimit + 0x10) = scanOperandRecord;
                          }
                          IROperand__setModifierBits(operandModPtr + 3,2,operandModifiers >> 1 & 1);
                          IROperand__setModifierBits(operandModPtr + 3,1,(chainAbsBitB ^ operandModifiers) & 1 ^ operandModPtr[8] & 1U);
                        }
                        operandModPtr = operandModPtr + 6;
                      }
                    }
                    newMul = IRInst__create(0x13,*(undefined4 *)(pass + 8));
                    IRInst__setOperandSource(newMul,1,iStack00000018,1,*(undefined4 *)(pass + 8));
                    operandRecord = IRInst__getOperandRecord(newMul,1);
                    *(int *)(operandRecord + 0x10) = commonSelect;
                    IROperand__setModifierBits(newMul + 0x29,2,absOperand1);
                    newMul[0x26] = 0;
                    newMul[0x25] = newMul[0x53];
                    operandRecord = IRInst__getOperandRecord(*chainEndSlotC,0);
                    newMul[0x27] = *(int *)(operandRecord + 0x10);
                    newMul[0x48] = *(int *)(*chainEndSlotC + 0x120);
                    newMul[0x49] = *(int *)(*chainEndSlotC + 0x124);
                    producerInst = *chainEndSlotC;
                    operandCountOrResult = *(int *)(*(int *)(producerInst + 0x10) + 4);
                    userSlotDown = operandCountOrResult - 1;
                    if (-1 < (int)userSlotDown) {
                      operandLimit = userSlotDown * 4;
                      loopIndex = 0;
                      do {
                        vector6 = *(uint **)(producerInst + 0x10);
                        if (userSlotDown < *vector6) {
                          vectorFilledCount2 = vector6[1];
                          if (vectorFilledCount2 <= userSlotDown) {
                            _memset(vectorFilledCount2 * 4 + vector6[2],0,(userSlotDown - vectorFilledCount2) * 4 + 4);
                            vector6[1] = userSlotDown + 1;
                          }
                          elementPtr = (int *)(operandLimit + vector6[2]);
                        }
                        else {
                          elementPtr = (int *)Vector__elementRefGrow(vector6,userSlotDown);
                        }
                        inst3 = *elementPtr;
                        operandIndex4 = *(int *)(inst3 + 0x84);
                        if ((*(uint *)(inst3 + 0x14) & 0x200) == 0) {
loopCheckOperandIndex4:
                          if (0 < operandIndex4) {
                            operandIndex = 1;
                            do {
                              operandVReg3 = IRInst__getOperandSource(inst3,operandIndex);
                              if (operandVReg3 == *chainEndSlotC) {
                                IRInst__setOperandSource(inst3,operandIndex,newMul,1,*(undefined4 *)(pass + 8));
                                break;
                              }
                              operandIndex = operandIndex + 1;
                            } while (operandIndex <= operandIndex4);
                          }
                        }
                        else {
                          sourceDef2 = IRInst__getOperandSource(inst3,operandIndex4);
                          operandIndex4 = operandIndex4 + -1;
                          if (sourceDef2 != *chainEndSlotC) goto loopCheckOperandIndex4;
                          IRInst__setExtraOperandSource(inst3,newMul,1,*(undefined4 *)(pass + 8));
                        }
                        userSlotDown = userSlotDown - 1;
                        operandLimit = operandLimit + -4;
                        loopIndex = loopIndex + 1;
                        if (operandCountOrResult == loopIndex) break;
                        producerInst = *chainEndSlotC;
                      } while( true );
                    }
                    operandRecord = IRInst__getOperandRecord(newMul,0);
                    WriteMask__fromSelectWord(&writeMaskOut,*(undefined4 *)(operandRecord + 0x10));
                    SelectWord__maskUnused(&maskedSelectOut,0x10203,writeMaskOut);
                    maskedSelect = maskedSelectOut;
                    operandRecord = IRInst__getOperandRecord(newMul,2);
                    *(undefined4 *)(operandRecord + 0x10) = maskedSelect;
                    Block__insertInstAfter(*(undefined4 *)(*chainEndSlotC + 0x158),*chainEndSlotC,newMul);
                    if (*chainHeadSlotB == *chainEndSlotA) {
                      newSource3 = (int *)*chainEndSlotC;
callNewSourceVfnC:
                      (**(code **)(*newSource3 + 0xc))(newSource3,1,*(undefined4 *)(pass + 8));
                      inst = IRInst__create(0x12,*(undefined4 *)(pass + 8));
                      sourceDef = IRInst__getOperandSource(*chainEndSlotC,3);
                      IRInst__setOperandSource(inst,2,sourceDef,1,*(undefined4 *)(pass + 8));
                      operandRecord3 = IRInst__getOperandRecord(*chainEndSlotC,3);
                      IRInst__getOrCreateOperandRecord(inst,2,operandRecord3,*(undefined4 *)(pass + 8));
                      if ((*chainHeadSlotB == *chainEndSlotA) && (commonOperandIdx == 1)) {
                        inst4 = *chainEndSlotC;
loopSetSourceDef:
                        sourceDef = IRInst__getOperandSource(inst4,2);
                        IRInst__setOperandSource(inst,1,sourceDef,1,*(undefined4 *)(pass + 8));
                        inst5 = *chainEndSlotC;
                        operandIndex11 = 2;
                      }
                      else {
                        inst4 = *chainEndSlotC;
                        if ((*chainHeadSlotC == inst4) && (otherOperandIdx == 1)) goto loopSetSourceDef;
                        sourceDef = IRInst__getOperandSource(inst4,1);
                        IRInst__setOperandSource(inst,1,sourceDef,1,*(undefined4 *)(pass + 8));
                        inst5 = *chainEndSlotC;
                        operandIndex11 = 1;
                      }
                      operandRecord3 = IRInst__getOperandRecord(inst5,operandIndex11);
                      IRInst__getOrCreateOperandRecord(inst,1,operandRecord3,*(undefined4 *)(pass + 8));
                      IROperand__setModifierBits((int)inst + 0xa4,1,
                                   (*(uint *)(*chainEndSlotC + 0xd0) ^ *(uint *)(*chainEndSlotC + 0xb8)) & 1);
                      *(undefined4 *)((int)inst + 0x98) = 0;
                      *(undefined4 *)((int)inst + 0x94) = *(undefined4 *)((int)inst + 0x14c);
                      operandRecord = IRInst__getOperandRecord(*chainEndSlotC,0);
                      staleArg4 = 1;
                      *(undefined4 *)((int)inst + 0x9c) = *(undefined4 *)(operandRecord + 0x10);
                      compilerCtx = *(undefined4 *)(pass + 8);
                      IRInst__setOperandSource(newMul,2,inst,1,compilerCtx);
                      Block__insertInstBefore(newMul[0x56],newMul,inst);
                    }
                    else {
                      newSource3 = (int *)*chainEndSlotC;
                      if ((int *)*chainHeadSlotC == newSource3) goto callNewSourceVfnC;
                      compilerCtx = *(undefined4 *)(pass + 8);
                      staleArg4 = 1;
                      IRInst__setOperandSource(newMul,2,newSource3,1,compilerCtx);
                      *(undefined4 *)(*chainEndSlotC + 0x120) = 0;
                      *(undefined4 *)(*chainEndSlotC + 0x124) = 0;
                    }
                    *chainHeadSlotC = (int)newMul;
                    *chainEndSlotC = 0;
                    *operandSlotC = 0;
                    while (newSource3 = newMul, *(int *)(newSource3[0x22] + 8) == 0x13) {
                      newInstFlags = newSource3[5];
                      if ((newInstFlags & 0x200) != 0) goto checkNewInstFlags;
                      hasSingleUse = IRInst__hasSingleUse(newSource3,pass);
                      if ((hasSingleUse == 0) || (newSource3[0x48] != 0)) break;
                      vector4 = (int *)newSource3[4];
                      if (*vector4 == 0) {
                        elementPtrB = (undefined4 *)Vector__elementRefGrow(vector4,0);
                      }
                      else {
                        if (vector4[1] == 0) {
                          *(undefined4 *)vector4[2] = 0;
                          vector4[1] = 1;
                        }
                        elementPtrB = (undefined4 *)vector4[2];
                      }
                      newMul = (int *)*elementPtrB;
                      foundNonIdentityB = false;
                      modPtr = (uint *)(newMul + 0x2e);
                      for (operandIndex3 = 1; operandCountOrResult = (**(code **)(*newMul + 0x14))(newMul),
                          operandIndex3 <= operandCountOrResult; operandIndex3 = operandIndex3 + 1) {
                        operandVReg2 = (int *)IRInst__getOperandSource(newMul,operandIndex3);
                        if (operandVReg2 == newSource3) {
                          operandRecord2 = IRInst__getOperandRecord(newMul,operandIndex3);
                          operandCountOrResult = SelectWord__isIdentity(*(undefined4 *)(operandRecord2 + 0x10));
                          if ((operandCountOrResult == 0) || ((*modPtr & 2) != 0)) {
                            foundNonIdentityB = true;
                          }
                          *operandSlotC = operandIndex3;
                        }
                        modPtr = modPtr + 6;
                      }
                      if (foundNonIdentityB) break;
                    }
                    newInstFlags = newSource3[5];
checkNewInstFlags:
                    if (((newInstFlags & 0x200) == 0) &&
                       ((*(int *)(newSource3[0x22] + 8) == 0x12 ||
                        (*(int *)(newSource3[0x22] + 8) == 0x14)))) {
                      *chainEndSlotC = (int)newSource3;
                    }
                    else {
                      *chainHeadSlotC = 0;
                    }
                    if ((*(uint *)(*chainHeadSlotB + 0x14) & 1) == 0) {
                      maskedSelect = 1;
                      chainPairCursor = nextIndex;
                      break;
                    }
                    maskedSelect = 1;
                  }
                }
              }
              scanIndex = scanIndex + 1;
              chainHeadSlotC = chainHeadSlotC + 1;
              operandSlotC = operandSlotC + 1;
              chainEndSlotC = chainEndSlotC + 1;
              chainPairCursor = nextIndex;
            } while (userCount - nextIndex != scanIndex);
          }
        }
        if ((int)userCount <= chainPairCursor) {
          Arena__free(*(undefined4 *)(*(int *)(pass + 8) + 0x378),allocation);
          Arena__free(*(undefined4 *)(*(int *)(pass + 8) + 0x378),allocation3);
          Arena__free(*(undefined4 *)(*(int *)(pass + 8) + 0x378),allocation2);
          return maskedSelect;
        }
      } while( true );
    }
  }
  return 0;
}

/* Inst__foldMovIntoProducer @ 0x15b4a4 (1044 bytes) */
int Inst__foldMovIntoProducer(inst, pass)
  int inst;
  int pass;
{
  uint vectorFilledCount2;
  uint loopIndex2;
  uint vectorFilledCount;
  uint loopIndex;
  uint loopIndex3;
  int operandRecord3;
  uint *vector2;
  int *inst2;
  int operandIndex;
  int inst1;
  int isIdentity;
  int operandRecord2;
  bool moreComponents;
  byte remapLaneByte;
  int vcall5cResult;
  int fun11379cResult;
  int *sourceInst;
  int *userSlot;
  int *sourceInstLaneBase;
  undefined4 *userSlotB;
  int *operandVReg;
  int operandRecord;
  int operandIndex2;
  uint remapLaneCheck;
  uint remapLane;
  uint *vector;
  int countdown;
  undefined4 operandSelect;
  byte laneRemapBytes [24];
  
  if (*(int *)(*(int *)(inst + 0x88) + 8) == 0x31) {
    operandRecord2 = IRInst__getOperandRecord(inst,1);
    isIdentity = SelectWord__isIdentity(*(undefined4 *)(operandRecord2 + 0x10));
    if (isIdentity == 0) {
      sourceInst = (int *)IRInst__getOperandSource(inst,1);
      vcall5cResult = (**(code **)(*sourceInst + 0x5c))(sourceInst);
      if (((vcall5cResult == 0) && ((sourceInst[5] & 0x200U) == 0)) &&
         ((vcall5cResult = OpcodeTraits__flag1WithoutFlag7(*(undefined4 *)(pass + 8),sourceInst), vcall5cResult != 0 ||
          (vcall5cResult = OpcodeTraits__flagBit8(*(undefined4 *)(sourceInst[0x22] + 8),*(undefined4 *)(pass + 8)),
          vcall5cResult != 0)))) {
        operandRecord2 = IRInst__getOperandRecord(inst,1);
        loopIndex = 0;
        operandSelect = *(undefined4 *)(operandRecord2 + 0x10);
        do {
          operandRecord3 = IRInst__getOperandRecord(inst,0);
          if ((((*(char *)(loopIndex + operandRecord3 + 0x10) != '\x01') &&
               (remapLaneCheck = (uint)((byte *)&operandSelect)[loopIndex], remapLaneCheck != 4)) && (loopIndex != remapLaneCheck)) &&
             (operandRecord3 = IRInst__getOperandRecord(sourceInst,0), *(char *)(remapLaneCheck + operandRecord3 + 0x10) != '\x01')) {
            return;
          }
          moreComponents = loopIndex != 3;
          loopIndex = loopIndex + 1;
        } while (moreComponents);
        vector = (uint *)sourceInst[4];
        loopIndex3 = 0;
        vectorFilledCount = vector[1];
        if (vectorFilledCount != 0) {
          do {
            if (loopIndex3 < *vector) {
              if (vectorFilledCount <= loopIndex3) {
                _memset(vectorFilledCount * 4 + vector[2],0,(loopIndex3 - vectorFilledCount) * 4 + 4);
                vector[1] = loopIndex3 + 1;
              }
              userSlot = (int *)(loopIndex3 * 4 + vector[2]);
            }
            else {
              userSlot = (int *)Vector__elementRefGrow(vector,loopIndex3);
            }
            inst1 = *userSlot;
            if (((*(uint *)(inst1 + 0x14) & 0x200) != 0) &&
               (userSlot = (int *)IRInst__getOperandSource(inst1,*(undefined4 *)(inst1 + 0x84)), sourceInst == userSlot)) {
              return;
            }
            vector = (uint *)sourceInst[4];
            loopIndex3 = loopIndex3 + 1;
            vectorFilledCount = vector[1];
          } while (loopIndex3 < vectorFilledCount);
        }
        *(int *)(pass + 0x164) = *(int *)(pass + 0x164) + 1;
        laneRemapBytes[0] = 4;
        laneRemapBytes[1] = 4;
        laneRemapBytes[2] = 4;
        laneRemapBytes[3] = 4;
        loopIndex2 = 0;
        IRInst__getOperandRecord(sourceInst,0);
        sourceInstLaneBase = sourceInst;
        do {
          operandRecord2 = IRInst__getOperandRecord(inst,0);
          if (*(char *)(loopIndex2 + operandRecord2 + 0x10) != '\x01') {
            remapLaneByte = ((byte *)&operandSelect)[loopIndex2];
            remapLane = (uint)remapLaneByte;
            if ((remapLane != 4) && (remapLane != loopIndex2)) {
              operandIndex2 = 1;
              fun11379cResult = OpcodeTraits__flag1WithoutFlag7(*(undefined4 *)(pass + 8),sourceInst);
              if (fun11379cResult != 0) {
                for (; fun11379cResult = (**(code **)(*sourceInst + 0x14))(sourceInst), operandIndex2 <= fun11379cResult; operandIndex2 = operandIndex2 + 1) {
                  fun11379cResult = IRInst__getOperandRecord(sourceInst,operandIndex2);
                  (**(code **)(*sourceInst + 0x88))(sourceInst,operandIndex2,loopIndex2,*(undefined1 *)(remapLane + fun11379cResult + 0x10));
                }
              }
              operandRecord2 = IRInst__getOperandRecord(sourceInst,0);
              if (*(char *)(loopIndex2 + operandRecord2 + 0x10) != '\0') {
                *(undefined1 *)(sourceInstLaneBase + 0x27) = 0;
              }
              laneRemapBytes[loopIndex2] = remapLaneByte;
            }
          }
          moreComponents = loopIndex2 != 3;
          sourceInstLaneBase = (int *)((int)sourceInstLaneBase + 1);
          loopIndex2 = loopIndex2 + 1;
        } while (moreComponents);
        vector2 = (uint *)sourceInst[4];
        loopIndex3 = 0;
        vectorFilledCount2 = vector2[1];
        if (vectorFilledCount2 != 0) {
          do {
            if (loopIndex3 < *vector2) {
              if (vectorFilledCount2 <= loopIndex3) {
                _memset(vectorFilledCount2 * 4 + vector2[2],0,(loopIndex3 - vectorFilledCount2) * 4 + 4);
                vector2[1] = loopIndex3 + 1;
              }
              userSlotB = (undefined4 *)(loopIndex3 * 4 + vector2[2]);
            }
            else {
              userSlotB = (undefined4 *)Vector__elementRefGrow(vector2,loopIndex3);
            }
            loopIndex3 = loopIndex3 + 1;
            inst2 = (int *)*userSlotB;
            for (operandIndex = 1; operandIndex2 = (**(code **)(*inst2 + 0x14))(inst2), operandIndex <= operandIndex2;
                operandIndex = operandIndex + 1) {
              operandVReg = (int *)IRInst__getOperandSource(inst2,operandIndex);
              if (sourceInst == operandVReg) {
                operandIndex2 = 0;
                do {
                  operandRecord = IRInst__getOperandRecord(inst2,operandIndex);
                  countdown = 3;
                  if (*(byte *)(operandIndex2 + operandRecord + 0x10) == laneRemapBytes[operandIndex2]) {
                    (**(code **)(*inst2 + 0x88))(inst2,operandIndex,operandIndex2,operandIndex2);
                  }
                  else {
                    do {
                      countdown = countdown + -1;
                    } while (countdown != 0);
                  }
                  moreComponents = operandIndex2 != 3;
                  operandIndex2 = operandIndex2 + 1;
                } while (moreComponents);
              }
            }
            vector2 = (uint *)sourceInst[4];
            vectorFilledCount2 = vector2[1];
          } while (loopIndex3 < vectorFilledCount2);
        }
      }
    }
  }
  return;
}

/* Inst__skipSplatChain @ 0x15b8b8 (188 bytes) */
int Inst__skipSplatChain(instRef, lane)
  int *instRef;
  int lane;
{
  int operandRecord;
  int opcodeOrSplatLane;
  int inst;
  
  inst = *instRef;
  while( true ) {
    if (((inst == 0) ||
        (((opcodeOrSplatLane = *(int *)(*(int *)(inst + 0x88) + 8), opcodeOrSplatLane != 0x3a && (opcodeOrSplatLane != 0x3b)) ||
         ((*(uint *)(inst + 0xb8) & 1) != 0)))) || (*(int *)(inst + 0x120) != 0)) {
      return 0;
    }
    operandRecord = IRInst__getOperandRecord(inst,0);
    opcodeOrSplatLane = SelectWord__splatComponent(*(undefined4 *)(operandRecord + 0x10));
    if (opcodeOrSplatLane < 0) {
      return 0;
    }
    if (opcodeOrSplatLane == lane) break;
    if ((*(uint *)(inst + 0x14) & 0x200) == 0) {
      return 0;
    }
    inst = IRInst__getOperandSource(inst,*(undefined4 *)(inst + 0x84));
  }
  *instRef = inst;
  return 1;
}

/* Inst__matchScaledSource @ 0x15b974 (972 bytes) */
int Inst__matchScaledSource(inst, outSourceDef, outAddendSource, outScale, outSourceSelect)
  int inst;
  undefined4 *outSourceDef;
  undefined4 *outAddendSource;
  uint *outScale;
  uint *outSourceSelect;
{
  int operandSelect;
  int vcall48Result;
  int vcall64Result;
  int *inst2;
  int uniformSourceConstant;
  undefined4 sourceDef;
  int operandRecord;
  int *operandVReg;
  int destSplatLane;
  int operandRecordB;
  int sourceScaleCheck;
  int callResult;
  undefined4 operandIndex;
  int *inst1;
  undefined4 srcIndex;
  uint sourceSelectByte;
  uint scaleValue;
  uint constantIntValue;
  int *addendSource;
  int sourceOpcode;
  int *sourceInst;
  int *innerSource;
  struct { int header; float value; } uniformConstant;
  longlong constantAsLongLong;
  undefined4 doubleHighWord;
  uint doubleLowWord;
  
  if (*(int *)(*(int *)(inst + 0x88) + 8) == 0x37) {
    operandRecord = IRInst__getOperandRecord(inst,0);
    destSplatLane = SelectWord__splatComponent(*(undefined4 *)(operandRecord + 0x10));
    if ((((-1 < destSplatLane) && (sourceInst = (int *)IRInst__getOperandSource(inst,1), sourceInst[0x48] == 0)) &&
        ((*(uint *)(inst + 0xb8) & 1) == 0)) && ((*(uint *)(inst + 0xb8) & 2) == 0)) {
      operandRecord = IRInst__getOperandRecord(inst,1);
      sourceSelectByte = (uint)*(byte *)(operandRecord + 0x13);
      sourceOpcode = *(int *)(sourceInst[0x22] + 8);
      callResult = ((int (*)())Inst__skipSplatChain)(&sourceInst,sourceSelectByte);
      if (callResult == 0) {
        vcall64Result = (**(code **)(*sourceInst + 100))(sourceInst);
        if (vcall64Result == 0) {
          if (sourceOpcode == 0x13) {
            if ((sourceInst[0x2e] & 1U) != 0) {
              return 0;
            }
            if ((sourceInst[0x2e] & 2U) != 0) {
              return 0;
            }
            if ((sourceInst[0x34] & 1U) != 0) {
              return 0;
            }
            if ((sourceInst[0x34] & 2U) != 0) {
              return 0;
            }
            innerSource = (int *)IRInst__getOperandSource(sourceInst,1);
            operandVReg = (int *)IRInst__getOperandSource(sourceInst,2);
            vcall48Result = (**(code **)(*operandVReg + 0x48))(operandVReg);
            if (vcall48Result == 0) {
              vcall48Result = (**(code **)(*innerSource + 0x48))(innerSource);
              if (vcall48Result == 0) {
                return 0;
              }
              operandIndex = 2;
              srcIndex = 1;
              addendSource = innerSource;
              innerSource = operandVReg;
            }
            else {
              operandIndex = 1;
              srcIndex = 2;
              addendSource = operandVReg;
            }
            operandRecord = IRInst__getOperandRecord(sourceInst,operandIndex);
            operandRecordB = ((int (*)())Inst__skipSplatChain)(&innerSource,(uint)*(byte *)(sourceSelectByte + operandRecord + 0x10));
            inst1 = sourceInst;
            if (operandRecordB == 0) {
              return 0;
            }
            operandRecord = IRInst__getOperandRecord(sourceInst,0);
            uniformSourceConstant = IRInst__getUniformSourceConstant(inst1,srcIndex,*(undefined4 *)(operandRecord + 0x10),(&uniformConstant.header));
            if (uniformSourceConstant == 0) {
              *outAddendSource = addendSource;
            }
            else {
              doubleHighWord = 0x43300000;
              constantIntValue = (uint)(int)uniformConstant.value;
              constantAsLongLong = (longlong)(int)constantIntValue;
              doubleLowWord = constantIntValue ^ 0x80000000;
              if (uniformConstant.value != (float)((double)CONCAT44(0x43300000,doubleLowWord) - 4503601774854144.0))
              {
                return 0;
              }
              *outScale = constantIntValue;
              *outAddendSource = 0;
            }
            sourceDef = IRInst__getOperandSource(innerSource,1);
            *outSourceDef = sourceDef;
            inst2 = innerSource;
            goto setOperandRecord;
          }
          if ((sourceOpcode != 0x12) && (sourceOpcode != 0x9b)) {
            return 0;
          }
          innerSource = (int *)IRInst__getOperandSource(sourceInst,1);
          operandVReg = (int *)IRInst__getOperandSource(sourceInst,2);
          if (operandVReg != innerSource) {
            return 0;
          }
          if ((sourceInst[0x2e] & 1U) != 0) {
            return 0;
          }
          if ((sourceInst[0x2e] & 2U) != 0) {
            return 0;
          }
          if ((sourceInst[0x34] & 1U) != 0) {
            return 0;
          }
          if ((sourceInst[0x34] & 2U) != 0) {
            return 0;
          }
          operandRecord = IRInst__getOperandRecord(sourceInst,1);
          operandSelect = *(int *)(operandRecord + 0x10);
          operandRecord = IRInst__getOperandRecord(sourceInst,2);
          if (operandSelect != *(int *)(operandRecord + 0x10)) {
            return 0;
          }
          operandRecord = IRInst__getOperandRecord(sourceInst,1);
          sourceScaleCheck = ((int (*)())Inst__skipSplatChain)(&innerSource,(uint)*(byte *)(sourceSelectByte + operandRecord + 0x10));
          if (sourceScaleCheck == 0) {
            return 0;
          }
          scaleValue = 2;
        }
        else {
          innerSource = (int *)IRInst__getOperandSource(sourceInst,1);
          if ((sourceInst[0x2e] & 1U) != 0) {
            return 0;
          }
          if ((sourceInst[0x2e] & 2U) != 0) {
            return 0;
          }
          callResult = ((int (*)())Inst__skipSplatChain)(&innerSource,sourceSelectByte);
          if (callResult == 0) {
            return 0;
          }
          scaleValue = 1 << (innerSource[0x49] + sourceInst[0x49] & 0x3fU);
        }
        *outScale = scaleValue;
        *outAddendSource = 0;
        sourceDef = IRInst__getOperandSource(innerSource,1);
        *outSourceDef = sourceDef;
        inst2 = innerSource;
      }
      else {
        *outScale = 1 << (sourceInst[0x49] & 0x3fU);
        *outAddendSource = 0;
        sourceDef = IRInst__getOperandSource(sourceInst,1);
        *outSourceDef = sourceDef;
        inst2 = sourceInst;
      }
setOperandRecord:
      operandRecord = IRInst__getOperandRecord(inst2,1);
      *outSourceSelect = (uint)*(byte *)(operandRecord + 0x13);
      return 1;
    }
  }
  return 0;
}

/* Inst__mergeAddAndMadSharedOperands @ 0x15bd40 (2452 bytes) */
int Inst__mergeAddAndMadSharedOperands(node, pass)
  int node;
  int pass;
{
  int isMixResult4;
  int isMixResult3;
  int srcCount;
  int prevNode;
  int lanesLeft2;
  int allocatedRegister;
  int laneIdx;
  int addSrc2Resolved;
  int depthAboveBase;
  int addSrc1Resolved;
  int isMixResult2;
  int isMixResult1;
  int laneScan;
  int laneD;
  int laneC;
  int laneB;
  int laneA;
  int isMixResult;
  int madInst;
  int firstUnwrittenComponentResult;
  int operandRecord3;
  int sourceDef;
  int operandRecord2;
  int sourceDef2;
  int operandRecord;
  int *operandVReg;
  int *operandVReg4;
  bool moreLanes;
  uint madSrc2Negate;
  uint madSrc3Negate;
  uint madSrc1Negate;
  uint addSrc1Negate;
  uint addSrc2Negate;
  int nodeOpcode;
  uint madSrc1Abs;
  int otherOpcode;
  uint addSrc2Abs;
  int operandVReg5;
  int lanesLeft;
  int *mergedInst;
  int madSrc1Resolved;
  int madSrc2Resolved;
  int madSrc3Resolved;
  int addInst;
  int *operandVReg2;
  int *operandVReg3;
  int *literalInst;
  uint madSrc3Abs;
  uint addSrc1Abs;
  undefined4 madIndexForAddSrc1;
  undefined4 madIndexForAddSrc2;
  undefined4 freeMadIndex;
  uint madSrc2Abs;
  int *lanePtr;
  /* the stock frame slots of this function as ONE object (#323), members at their stock offsets (struct offset = stock distance below the caller r1 + 136; base -136); size, alignment and place as the link step's ghidra_frame array. The names below are views of the object (rewrites.mirror_frame writes the same expressions): */
  struct {
    int mergedDestSelectSlot;   /* -0x88 */
    undefined4 madDestSelectSlot;   /* -0x84 */
    undefined4 addDestSelectSlot;   /* -0x80 */
    int addDestSelectCopySlot;   /* -0x7c */
    undefined4 addSrc1SelectSlot;   /* -0x78 */
    undefined4 addSrc2SelectSlot;   /* -0x74 */
    undefined4 madFreeSelectSlot;   /* -0x70 */
    undefined4 lastOperandRecordSlot;   /* -0x6c */
    int lastOperandSourceSlot;   /* -0x68 */
    undefined1 pad_24 [12];
    undefined4 lastOperandRecord5Slot;   /* -0x58 */
    undefined1 tail_pad [68];
  } fr __attribute__((aligned(8)));
  #define mergedDestSelect (*((int *)((char *)&fr + 0)))
  #define madDestSelect (*((unsigned int *)((char *)&fr + 4)))
  #define addDestSelect (*((unsigned int *)((char *)&fr + 8)))
  #define addDestSelectCopy (*((int *)((char *)&fr + 12)))
  #define addSrc1Select (*((unsigned int *)((char *)&fr + 16)))
  #define addSrc2Select (*((unsigned int *)((char *)&fr + 20)))
  #define madFreeSelect (*((unsigned int *)((char *)&fr + 24)))
  #define lastOperandRecord (*((unsigned int *)((char *)&fr + 28)))
  #define lastOperandSource (*((int *)((char *)&fr + 32)))
  #define lastOperandRecord5 (*((unsigned int *)((char *)&fr + 48)))
  
  if ((*(uint *)(node + 0x14) & 0x200) == 0) {
    return 0;
  }
  operandVReg5 = IRInst__getOperandSource(node,*(undefined4 *)(node + 0x84));
  if (operandVReg5 == 0) {
    return 0;
  }
  if ((*(uint *)(*(int *)(*(int *)(pass + 8) + 0x30c) + 8) & 0x100) == 0) {
    return 0;
  }
  nodeOpcode = *(int *)(*(int *)(node + 0x88) + 8);
  otherOpcode = *(int *)(*(int *)(operandVReg5 + 0x88) + 8);
  if (nodeOpcode == 0x12) {
    madInst = operandVReg5;
    addInst = node;
    if (otherOpcode != 0x14) {
      return 0;
    }
  }
  else {
    if (nodeOpcode != 0x14) {
      return 0;
    }
    madInst = node;
    addInst = operandVReg5;
    if (otherOpcode != 0x12) {
      return 0;
    }
  }
  if (*(int *)(addInst + 0x120) != *(int *)(madInst + 0x120)) {
    return 0;
  }
  if (*(int *)(addInst + 0x124) != *(int *)(madInst + 0x124)) {
    return 0;
  }
  operandRecord3 = IRInst__getOperandRecord(addInst,0);
  addDestSelect = *(undefined4 *)(operandRecord3 + 0x10);
  operandRecord = IRInst__getOperandRecord(madInst,0);
  laneScan = 0;
  madDestSelect = *(undefined4 *)(operandRecord + 0x10);
  lanesLeft = 4;
  do {
    if ((*(char *)((int)&addDestSelect + laneScan) != '\x01') &&
       (*(char *)((int)&madDestSelect + laneScan) != '\x01')) {
      return 0;
    }
    laneScan = laneScan + 1;
    lanesLeft = lanesLeft + -1;
  } while (lanesLeft != 0);
  operandVReg4 = (int *)IRInst__getOperandSource(addInst,1);
  isMixResult1 = (**(code **)(*operandVReg4 + 0x60))(operandVReg4);
  if (isMixResult1 != 0) {
    return 0;
  }
  operandVReg4 = (int *)IRInst__getOperandSource(addInst,2);
  isMixResult2 = (**(code **)(*operandVReg4 + 0x60))(operandVReg4);
  if (isMixResult2 != 0) {
    return 0;
  }
  addSrc1Resolved = IRInst__getOperandSourceThroughMix(addInst,1);
  addSrc2Resolved = IRInst__getOperandSourceThroughMix(addInst,2);
  madSrc1Resolved = IRInst__getOperandSourceThroughMix(madInst,1);
  madSrc2Resolved = IRInst__getOperandSourceThroughMix(madInst,2);
  madSrc3Resolved = IRInst__getOperandSourceThroughMix(madInst,3);
  madSrc2Negate = *(uint *)(madInst + 0xd0) & 1;
  madSrc3Negate = *(uint *)(madInst + 0xe8) & 1;
  madSrc1Negate = *(uint *)(madInst + 0xb8) & 1;
  madSrc2Abs = *(uint *)(madInst + 0xd0) >> 1 & 1;
  madSrc3Abs = *(uint *)(madInst + 0xe8) >> 1 & 1;
  addSrc1Negate = *(uint *)(addInst + 0xb8) & 1;
  addSrc2Negate = *(uint *)(addInst + 0xd0) & 1;
  madSrc1Abs = *(uint *)(madInst + 0xb8) >> 1 & 1;
  addSrc1Abs = *(uint *)(addInst + 0xb8) >> 1 & 1;
  addSrc2Abs = *(uint *)(addInst + 0xd0) >> 1 & 1;
  if ((((addSrc1Resolved == madSrc1Resolved) && (addSrc2Resolved == madSrc3Resolved)) && (madSrc1Abs == addSrc1Abs)) &&
     ((madSrc3Abs == addSrc2Abs && (madSrc3Negate == addSrc2Negate)))) {
    if (madSrc2Negate == 0) {
      if (madSrc1Negate != addSrc1Negate) goto checkAddSrc1Resolved;
    }
    else if (madSrc1Negate == addSrc1Negate) goto checkAddSrc1Resolved;
    madIndexForAddSrc1 = 1;
    madIndexForAddSrc2 = 3;
    freeMadIndex = 2;
    goto setLastOperandRecord5;
  }
checkAddSrc1Resolved:
  if (((addSrc1Resolved == madSrc2Resolved) && (addSrc2Resolved == madSrc3Resolved)) &&
     ((madSrc2Abs == addSrc1Abs && ((madSrc3Abs == addSrc2Abs && (madSrc3Negate == addSrc2Negate)))))) {
    if (madSrc1Negate == 0) {
      if (madSrc2Negate != addSrc1Negate) goto checkAddSrc2Resolved;
    }
    else if (madSrc2Negate == addSrc1Negate) goto checkAddSrc2Resolved;
    madIndexForAddSrc1 = 2;
    madIndexForAddSrc2 = 3;
    freeMadIndex = 1;
    goto setLastOperandRecord5;
  }
checkAddSrc2Resolved:
  if ((((addSrc2Resolved == madSrc1Resolved) && (addSrc1Resolved == madSrc3Resolved)) && (madSrc1Abs == addSrc2Abs)) &&
     ((madSrc3Abs == addSrc1Abs && (madSrc3Negate == addSrc1Negate)))) {
    if (madSrc2Negate == 0) {
      if (madSrc1Negate != addSrc2Negate) goto checkAddSrc2Resolved2;
    }
    else if (madSrc1Negate == addSrc2Negate) goto checkAddSrc2Resolved2;
    madIndexForAddSrc1 = 3;
    madIndexForAddSrc2 = 1;
    freeMadIndex = 2;
  }
  else {
checkAddSrc2Resolved2:
    if (addSrc2Resolved != madSrc2Resolved) {
      return 0;
    }
    if (addSrc1Resolved != madSrc3Resolved) {
      return 0;
    }
    if (madSrc2Abs != addSrc2Abs) {
      return 0;
    }
    if (madSrc3Abs != addSrc1Abs) {
      return 0;
    }
    if (madSrc3Negate != addSrc1Negate) {
      return 0;
    }
    if (madSrc1Negate == 0) {
      if (madSrc2Negate != addSrc2Negate) {
        return 0;
      }
    }
    else if (madSrc2Negate == addSrc2Negate) {
      return 0;
    }
    madIndexForAddSrc1 = 3;
    madIndexForAddSrc2 = 2;
    freeMadIndex = 1;
  }
setLastOperandRecord5:
  lastOperandRecord5 = 0;
  lastOperandRecord = 0;
  lastOperandSource = 0;
  if ((*(uint *)(operandVReg5 + 0x14) & 0x200) != 0) {
    IRInst__readLastOperand(operandVReg5,&lastOperandRecord);
  }
  depthAboveBase = *(int *)(addInst + 0x160) - *(int *)(pass + 0x478);
  if (depthAboveBase < 0) {
    depthAboveBase = 0;
  }
  if (addInst == node) {
    operandRecord = IRInst__getOperandRecord(addInst,0);
    addDestSelectCopy = *(int *)(operandRecord + 0x10);
    operandRecord = IRInst__getOperandRecord(addInst,1);
    addSrc1Select = *(undefined4 *)(operandRecord + 0x10);
    operandRecord = IRInst__getOperandRecord(addInst,2);
    addSrc2Select = *(undefined4 *)(operandRecord + 0x10);
    operandRecord = IRInst__getOperandRecord(madInst,freeMadIndex);
    madFreeSelect = *(undefined4 *)(operandRecord + 0x10);
    lanesLeft2 = 4;
    mergedDestSelect = addDestSelectCopy;
    laneIdx = 0;
    do {
      if (*(char *)((int)&madDestSelect + laneIdx) != '\x01') {
        *(char *)((int)&mergedDestSelect + laneIdx) = *(char *)((int)&madDestSelect + laneIdx);
      }
      laneIdx = laneIdx + 1;
      lanesLeft2 = lanesLeft2 + -1;
    } while (lanesLeft2 != 0);
    sourceDef2 = IRInst__getOperandSource(addInst,1);
    *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + -1;
    sourceDef2 = IRInst__getOperandSource(addInst,2);
    prevNode = *(int *)(addInst + 4);
    *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + -1;
    DList__unlink(addInst);
    mergedInst = (int *)IRInst__cloneInto(madInst,addInst,*(undefined4 *)(pass + 8),0);
    Block__insertInstAfter(*(undefined4 *)(prevNode + 0x158),prevNode,mergedInst);
    allocatedRegister = mergedInst[0x53];
    mergedInst[0x27] = mergedDestSelect;
    operandRecord2 = IRInst__getOperandRecord(mergedInst,0);
    *(int *)(operandRecord2 + 8) = allocatedRegister;
    operandVReg2 = (int *)IRInst__getOperandSource(madInst,madIndexForAddSrc1);
    operandVReg3 = (int *)IRInst__getOperandSource(madInst,madIndexForAddSrc2);
    operandVReg = (int *)IRInst__getOperandSource(madInst,freeMadIndex);
    isMixResult = (**(code **)(*operandVReg + 0x60))(operandVReg);
    if (isMixResult == 0) {
      literalInst = (int *)IRLoadConst__vslot73(0xa2,*(undefined4 *)(pass + 8));
      Block__insertInstBefore(mergedInst[0x56],mergedInst,literalInst);
      literalInst[0x21] = 1;
      literalInst[0x25] = literalInst[0x53];
      literalInst[0x26] = 0x36;
      literalInst[0x27] = mergedDestSelect;
      sourceDef = IRInst__getOperandSource(mergedInst,freeMadIndex);
      IRInst__setOperandSource(literalInst,1,sourceDef,0,*(undefined4 *)(pass + 8));
      if (*(int *)(pass + 0x478) < *(int *)(sourceDef + 0x160)) {
        *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
      }
      else {
        *(int *)(sourceDef + 0x160) = *(int *)(pass + 0x478) + 1;
      }
      laneA = 0;
      do {
        if (*(char *)((int)&madDestSelect + laneA) != '\x01') {
          (**(code **)(*literalInst + 0x88))(literalInst,1,laneA,*(undefined1 *)((int)&madFreeSelect + laneA));
          (**(code **)(*mergedInst + 0x88))(mergedInst,freeMadIndex,laneA,laneA);
        }
        moreLanes = laneA != 3;
        laneA = laneA + 1;
      } while (moreLanes);
      literalInst[0x21] = 2;
      laneB = 0;
      ((void (*)())IRInst__makeLiteralVec4Float)(literalInst,pass,2,1.0,1.0,1.0,1.0);
      do {
        if (*(char *)((int)&addDestSelectCopy + laneB) != '\x01') {
          (**(code **)(*literalInst + 0x88))(literalInst,1,laneB,4);
          (**(code **)(*literalInst + 0x88))(literalInst,2,laneB,laneB);
        }
        moreLanes = laneB != 3;
        laneB = laneB + 1;
      } while (moreLanes);
      IRInst__setOperandSource(mergedInst,freeMadIndex,literalInst,0,*(undefined4 *)(pass + 8));
      literalInst[0x58] = *(int *)(pass + 0x478) + 1;
    }
    else {
      srcCount = operandVReg[0x21];
      laneC = 0;
      lanePtr = operandVReg;
      do {
        if (*(char *)((int)&addDestSelectCopy + laneC) != '\x01') {
          srcCount = srcCount + 1;
          operandVReg[0x21] = srcCount;
          ((void (*)())IRInst__makeLiteralVec4Float)(operandVReg,pass,srcCount,1.0,1.0,1.0,1.0);
          (**(code **)(*operandVReg + 0x88))(operandVReg,srcCount,laneC,laneC);
          *(undefined1 *)(lanePtr + 0x27) = 0;
        }
        moreLanes = laneC != 3;
        lanePtr = (int *)((int)lanePtr + 1);
        laneC = laneC + 1;
      } while (moreLanes);
      if (*(int *)(pass + 0x478) < operandVReg[0x58]) {
        operandVReg[0x58] = operandVReg[0x58] + 1;
      }
      else {
        operandVReg[0x58] = *(int *)(pass + 0x478) + 1;
      }
    }
    laneD = 0;
    do {
      if (*(char *)((int)&addDestSelectCopy + laneD) != '\x01') {
        isMixResult3 = (**(code **)(*operandVReg2 + 0x60))(operandVReg2);
        if (isMixResult3 == 0) {
          (**(code **)(*mergedInst + 0x88))
                    (mergedInst,madIndexForAddSrc1,laneD,*(undefined1 *)((int)&addSrc1Select + laneD));
        }
        else {
          operandRecord2 = IRInst__getOperandRecord(operandVReg2,0);
          firstUnwrittenComponentResult = SelectWord__firstUnwrittenComponent(*(undefined4 *)(operandRecord2 + 0x10));
          (**(code **)(*operandVReg2 + 0x88))(operandVReg2,1,firstUnwrittenComponentResult,*(undefined1 *)((int)&addSrc1Select + laneD));
          (**(code **)(*mergedInst + 0x88))(mergedInst,madIndexForAddSrc1,laneD,firstUnwrittenComponentResult);
          *(undefined1 *)((int)operandVReg2 + firstUnwrittenComponentResult + 0x9c) = 0;
        }
        isMixResult4 = (**(code **)(*operandVReg3 + 0x60))(operandVReg3);
        if (isMixResult4 == 0) {
          (**(code **)(*mergedInst + 0x88))
                    (mergedInst,madIndexForAddSrc2,laneD,*(undefined1 *)((int)&addSrc2Select + laneD));
        }
        else {
          operandRecord2 = IRInst__getOperandRecord(operandVReg3,0);
          firstUnwrittenComponentResult = SelectWord__firstUnwrittenComponent(*(undefined4 *)(operandRecord2 + 0x10));
          (**(code **)(*operandVReg3 + 0x88))(operandVReg3,1,firstUnwrittenComponentResult,*(undefined1 *)((int)&addSrc2Select + laneD));
          (**(code **)(*mergedInst + 0x88))(mergedInst,madIndexForAddSrc2,laneD,firstUnwrittenComponentResult);
          *(undefined1 *)((int)operandVReg3 + firstUnwrittenComponentResult + 0x9c) = 0;
        }
        (**(code **)(*mergedInst + 0x88))(mergedInst,freeMadIndex,laneD,laneD);
      }
      moreLanes = laneD != 3;
      laneD = laneD + 1;
    } while (moreLanes);
    if (*(int *)(pass + 0x478) < operandVReg2[0x58]) {
      operandVReg2[0x58] = operandVReg2[0x58] + 1;
    }
    else {
      operandVReg2[0x58] = *(int *)(pass + 0x478) + 1;
    }
    if (*(int *)(pass + 0x478) < operandVReg3[0x58]) {
      operandVReg3[0x58] = operandVReg3[0x58] + 1;
    }
    else {
      operandVReg3[0x58] = *(int *)(pass + 0x478) + 1;
    }
    if (lastOperandSource != 0) {
      IRInst__setLastOperandFromRecord(mergedInst,&lastOperandRecord,0,*(undefined4 *)(pass + 8));
      if (*(int *)(pass + 0x478) < *(int *)(lastOperandSource + 0x160)) {
        *(int *)(lastOperandSource + 0x160) = *(int *)(lastOperandSource + 0x160) + 1;
      }
      else {
        *(int *)(lastOperandSource + 0x160) = *(int *)(pass + 0x478) + 1;
      }
    }
    mergedInst[0x58] = depthAboveBase + *(int *)(pass + 0x478);
    IRInst__dropCounterAndDeleteIfUnused(operandVReg5,*(undefined4 *)(pass + 8));
  }
  return 0;
}
#undef mergedDestSelect
#undef madDestSelect
#undef addDestSelect
#undef addDestSelectCopy
#undef addSrc1Select
#undef addSrc2Select
#undef madFreeSelect
#undef lastOperandRecord
#undef lastOperandSource
#undef lastOperandRecord5

/* Inst__collapseAlgebraic_0015c6d4 @ 0x15c6d4 (2012 bytes) */
int Inst__collapseAlgebraic_0015c6d4(inst, program)
  int *inst;
  int program;
{
  int vcall60Result;
  int loopIndexB;
  int loopIndex3;
  bool moreComponents;
  undefined4 compilerCtx;
  int operandIndex;
  int uniformSourceConstant;
  int hasSingleUse;
  int splitRgbAlphaEnabled;
  int operandRecord5;
  int sourceDef2;
  int sourceDef;
  int operandRecord3;
  int instOpcode;
  int fillLane;
  int operandRecord4;
  int operandScanIdx;
  int countdownLanes;
  uint loopIndex;
  bool foundUniform;
  bool moreComponentsB;
  float literalValue;
  code *setLaneFn;
  int operandCountA;
  int vcall14Result;
  uint vectorFilledCount;
  int *literalSource;
  int *userSlot;
  int *vslot73Result;
  int operandRecord;
  undefined4 staleArg5;
  undefined4 staleArg6;
  undefined4 staleArg7;
  undefined4 staleArg8;
  uint zeroOperandIdxA;
  uint zeroOperandIdxB;
  uint oneOperandIdx;
  undefined4 selectWordOut;
  undefined4 setLaneOperandIdx;
  uint loopIndex2;
  uint operandScanIdxOrTrackUses;
  uint *vector;
  float literalValueD;
  undefined8 operandRecord2;
  undefined4 operandSelectB;
  undefined4 selectWordTmp;
  undefined4 operandSelect;
  undefined4 operandSelectC;
  undefined1 uniformConstOut [4];
  float uniformConstValue;
  
  if ((inst[5] & 0x200U) == 0) {
    return 0;
  }
  operandIndex = IRInst__getOperandSource(inst,inst[0x21]);
  if (operandIndex == 0) {
    return 0;
  }
  if ((*(uint *)(*(int *)(*(int *)(program + 8) + 0x30c) + 8) & 0x100) == 0) {
    return 0;
  }
  instOpcode = *(int *)(inst[0x22] + 8);
  if (2 < instOpcode - 0x12U) {
    return 0;
  }
  if (inst[0x48] != 0) {
    return 0;
  }
  operandScanIdxOrTrackUses = 1;
  if (inst[0x49] != 0) {
    return 0;
  }
loopSetVcall14Result:
  vcall14Result = (**(code **)(*inst + 0x14))(inst);
  if (vcall14Result < (int)operandScanIdxOrTrackUses) {
    return 0;
  }
  sourceDef2 = IRInst__getOperandSource(inst,operandScanIdxOrTrackUses);
  if ((sourceDef2 == operandIndex) && ((inst[operandScanIdxOrTrackUses * 6 + 0x28] & 2U) == 0)) {
    if (instOpcode == 0x12) {
      if ((inst[operandScanIdxOrTrackUses * 6 + 0x28] & 1U) == 0) {
        zeroOperandIdxA = operandScanIdxOrTrackUses ^ 3;
        oneOperandIdx = 0xffffffff;
loopCheckOperandScanIdxOrTrackUses:
        if ((int)operandScanIdxOrTrackUses < 0) {
          return 0;
        }
        zeroOperandIdxB = 0xffffffff;
loopSetOperandRecord3:
        operandRecord3 = IRInst__getOperandRecord(inst,0);
        operandSelectB = *(int *)(operandRecord3 + 0x10);
        operandRecord2 = IRInst__getOperandRecord(inst,operandScanIdxOrTrackUses);
        selectWordTmp = *(undefined4 *)((int)((ulonglong)operandRecord2 >> 0x20) + 0x10);
        operandCountA = (**(code **)(*inst + 0x14))
                          (inst,(int)operandRecord2,staleArg5,staleArg6,staleArg7,staleArg8,*(code **)(*inst + 0x14));
        operandRecord3 = IRInst__getOperandRecord(inst,operandCountA + 1);
        operandSelect = *(undefined4 *)(operandRecord3 + 0x10);
        splitRgbAlphaEnabled = Compiler__isOptionEnabled(*(undefined4 *)(program + 8),0x30);
        if (splitRgbAlphaEnabled != 0) {
          if ((char)operandSelectB == '\0') {
            return 0;
          }
          if ((char)operandSelect != '\x04') {
            return 0;
          }
        }
        loopIndex3 = 0;
        countdownLanes = 4;
        do {
          if (*(char *)((int)&operandSelectB + loopIndex3) == '\0') {
            if (*(char *)((int)&operandSelect + loopIndex3) != '\x04') {
              return 0;
            }
          }
          else if (*(char *)((int)&operandSelect + loopIndex3) != '\x04') {
            *(undefined1 *)((int)&operandSelectB + loopIndex3) = 0;
            *(char *)((int)&selectWordTmp + loopIndex3) = (char)loopIndex3;
          }
          selectWordOut = selectWordTmp;
          loopIndex3 = loopIndex3 + 1;
          countdownLanes = countdownLanes + -1;
        } while (countdownLanes != 0);
        operandRecord3 = IRInst__getOperandRecord(inst,operandScanIdxOrTrackUses);
        *(undefined4 *)(operandRecord3 + 0x10) = selectWordOut;
        inst[0x27] = operandSelectB;
        sourceDef = IRInst__getOperandSource(inst,operandScanIdxOrTrackUses);
        *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + -1;
        compilerCtx = *(undefined4 *)(program + 8);
        operandScanIdxOrTrackUses = *(uint *)(program + 0x30) >> 7 & 1;
        if (operandScanIdxOrTrackUses != 0) {
          sourceDef = IRInst__getOperandSource(inst,inst[0x21]);
          vector = *(uint **)(sourceDef + 0x10);
          vectorFilledCount = vector[1];
          if (0 < (int)vectorFilledCount) {
            loopIndex2 = 0;
            do {
              if (loopIndex2 < *vector) {
                if (vectorFilledCount <= loopIndex2) {
                  _memset(vectorFilledCount * 4 + vector[2],0,(loopIndex2 - vectorFilledCount) * 4 + 4);
                  vector[1] = loopIndex2 + 1;
                }
                userSlot = (int *)(loopIndex2 * 4 + vector[2]);
              }
              else {
                userSlot = (int *)Vector__elementRefGrow(vector,loopIndex2);
              }
              if (inst == (int *)*userSlot) {
                Vector__removeAt(vector,loopIndex2);
                sourceDef = IRInst__getOperandSource(inst,inst[0x21]);
                *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + -1;
                break;
              }
              vectorFilledCount = vector[1];
              loopIndex2 = loopIndex2 + 1;
            } while ((int)loopIndex2 < (int)vectorFilledCount);
          }
        }
        loopIndex = 1;
        IRInst__setOperandSource(inst,inst[0x21],0,operandScanIdxOrTrackUses,compilerCtx);
        inst[0x21] = inst[0x21] + -1;
        inst[5] = inst[5] & 0xfffffdff;
        do {
          operandIndex = (**(code **)(*inst + 0x14))(inst);
          if (operandIndex < (int)loopIndex) {
            return 0;
          }
          if (loopIndex == oneOperandIdx) {
            literalValue = 1.0;
loopSetLiteralValueD:
            literalValueD = literalValue;
            literalSource = (int *)IRInst__getOperandSource(inst,loopIndex);
            operandRecord3 = IRInst__getOperandRecord(inst,loopIndex);
            operandSelectC = *(undefined4 *)(operandRecord3 + 0x10);
            vcall60Result = (**(code **)(*literalSource + 0x60))(literalSource);
            if (vcall60Result == 0) {
              operandIndex = 0;
              vslot73Result = (int *)IRLoadConst__vslot73(0xa2,*(undefined4 *)(program + 8));
              Block__insertInstBefore(inst[0x56],inst,vslot73Result);
              vslot73Result[0x21] = 1;
              vslot73Result[0x25] = vslot73Result[0x53];
              vslot73Result[0x26] = 0x36;
              vslot73Result[0x27] = operandSelectB;
              IRInst__setOperandSource(vslot73Result,1,literalSource,0,*(undefined4 *)(program + 8));
              vslot73Result[0x21] = 2;
              ((void (*)())IRInst__makeLiteralVec4Float)(vslot73Result,program,2,literalValueD,literalValueD,literalValueD,literalValueD);
              do {
                if (*(char *)((int)&operandSelectB + operandIndex) != '\x01') {
                  if (*(char *)((int)&operandSelect + operandIndex) == '\x04') {
                    (**(code **)(*vslot73Result + 0x88))(vslot73Result,1,operandIndex,((char *)&operandSelectC)[operandIndex]);
                    setLaneOperandIdx = 2;
                    setLaneFn = *(code **)(*vslot73Result + 0x88);
                  }
                  else {
                    (**(code **)(*vslot73Result + 0x88))(vslot73Result,2,operandIndex,operandIndex);
                    setLaneOperandIdx = 1;
                    setLaneFn = *(code **)(*vslot73Result + 0x88);
                  }
                  (*setLaneFn)(vslot73Result,setLaneOperandIdx,operandIndex,4);
                  (**(code **)(*inst + 0x88))(inst,loopIndex,operandIndex,operandIndex);
                }
                moreComponents = operandIndex != 3;
                operandIndex = operandIndex + 1;
              } while (moreComponents);
              IRInst__setOperandSource(inst,loopIndex,vslot73Result,0,*(undefined4 *)(program + 8));
              vslot73Result[0x58] = *(int *)(program + 0x478) + 1;
            }
            else {
              hasSingleUse = IRInst__hasSingleUse(literalSource,program);
              if (hasSingleUse == 0) {
                literalSource = (int *)IRInst__clone(literalSource,*(undefined4 *)(program + 8),0);
                Block__insertInstBefore(inst[0x56],inst,literalSource);
                literalSource[0x58] = *(int *)(program + 0x478) + 1;
              }
              operandIndex = literalSource[0x21];
              if (1 < operandIndex) {
                foundUniform = false;
                operandScanIdx = 2;
                do {
                  operandRecord3 = IRInst__getOperandRecord(literalSource,0);
                  uniformSourceConstant = IRInst__getUniformSourceConstant(literalSource,operandScanIdx,*(undefined4 *)(operandRecord3 + 0x10),uniformConstOut);
                  if ((uniformSourceConstant != 0) && (literalValueD == uniformConstValue)) {
                    operandIndex = -1;
                    loopIndexB = 0;
                    do {
                      operandRecord = IRInst__getOperandRecord(literalSource,operandScanIdx);
                      if (*(char *)(loopIndexB + operandRecord + 0x10) != '\x04') {
                        operandIndex = loopIndexB;
                      }
                      moreComponentsB = loopIndexB != 3;
                      loopIndexB = loopIndexB + 1;
                    } while (moreComponentsB);
                    loopIndexB = 0;
                    do {
                      if (*(char *)((int)&operandSelect + loopIndexB) != '\x04') {
                        foundUniform = true;
                        (**(code **)(*inst + 0x88))(inst,loopIndex,loopIndexB,operandIndex);
                      }
                      moreComponentsB = loopIndexB != 3;
                      loopIndexB = loopIndexB + 1;
                    } while (moreComponentsB);
                    if (foundUniform) goto setLoopIndex;
                  }
                  operandIndex = literalSource[0x21];
                  operandScanIdx = operandScanIdx + 1;
                } while (operandScanIdx <= operandIndex);
                if (foundUniform) goto setLoopIndex;
              }
              operandIndex = operandIndex + 1;
              literalSource[0x21] = operandIndex;
              ((void (*)())IRInst__makeLiteralVec4Float)(literalSource,program,operandIndex,literalValueD,literalValueD,literalValueD,literalValueD);
              operandRecord4 = IRInst__getOperandRecord(literalSource,operandIndex);
              *(undefined4 *)(operandRecord4 + 0x10) = 0x4040404;
              fillLane = 0;
              do {
                operandRecord5 = IRInst__getOperandRecord(literalSource,0);
                if (*(char *)(fillLane + operandRecord5 + 0x10) != '\0') {
                  (**(code **)(*literalSource + 0x88))(literalSource,operandIndex,fillLane,fillLane);
                  *(undefined1 *)((int)literalSource + fillLane + 0x9c) = 0;
                  goto setOperandIndex;
                }
                moreComponents = fillLane != 3;
                fillLane = fillLane + 1;
              } while (moreComponents);
              fillLane = -1;
setOperandIndex:
              operandIndex = 0;
              do {
                if (*(char *)((int)&operandSelect + operandIndex) != '\x04') {
                  (**(code **)(*inst + 0x88))(inst,loopIndex,operandIndex,fillLane);
                }
                moreComponents = operandIndex != 3;
                operandIndex = operandIndex + 1;
              } while (moreComponents);
            }
          }
          else if ((loopIndex == zeroOperandIdxA) || (loopIndex == zeroOperandIdxB)) {
            literalValue = 0.0;
            goto loopSetLiteralValueD;
          }
setLoopIndex:
          loopIndex = loopIndex + 1;
        } while( true );
      }
    }
    else if (instOpcode == 0x13) {
      if ((inst[0x2e] & 1U) == (inst[0x34] & 1U)) {
        oneOperandIdx = operandScanIdxOrTrackUses ^ 3;
        zeroOperandIdxA = 0xffffffff;
        goto loopCheckOperandScanIdxOrTrackUses;
      }
    }
    else if (instOpcode == 0x14) {
      if (operandScanIdxOrTrackUses == 3) {
        if ((inst[0x3a] & 1U) == 0) {
          operandScanIdxOrTrackUses = 3;
          zeroOperandIdxA = 1;
          zeroOperandIdxB = 2;
          oneOperandIdx = 0xffffffff;
          goto loopSetOperandRecord3;
        }
      }
      else if (((int)operandScanIdxOrTrackUses < 3) && ((inst[0x2e] & 1U) == (inst[0x34] & 1U))) {
        oneOperandIdx = operandScanIdxOrTrackUses ^ 3;
        zeroOperandIdxA = 3;
        goto loopCheckOperandScanIdxOrTrackUses;
      }
    }
  }
  operandScanIdxOrTrackUses = operandScanIdxOrTrackUses + 1;
  goto loopSetVcall14Result;
}

#define partnerOperand1Copy_IDX 0
#define partnerOperand1Copy1_IDX 1
#define partnerOperand1CopyEnd_IDX 5
#define partnerOperand2CopyEnd_IDX 5
#define nodeOperand1Copy_IDX 0
#define nodeOperand1Copy1_IDX 1
#define nodeOperand1CopyEnd_IDX 5
#define nodeOperand2Copy_IDX 0
#define nodeOperand2Copy1_IDX 1
#define nodeOperand2CopyEnd_IDX 5
/* Inst__collapseAlgebraic_0015ceb0 @ 0x15ceb0 (3720 bytes) */
int Inst__collapseAlgebraic_0015ceb0(node, pass)
  int *node;
  int pass;
{
  int vcall60ResultB;
  int vcall64Result;
  int loopIndexC;
  int loopIndexB;
  int loopIndex;
  bool isLast;
  uint trackUses;
  int *inst2;
  int *inst;
  int operandIndex4;
  int newSource3;
  int newSource2;
  int newSource;
  int operandIndex3;
  int operandIndex2;
  int afterInst2;
  int afterInst;
  int operandIndex;
  undefined4 sourceDef;
  undefined4 operandRecord;
  int sourceDef6;
  int operandRecord3;
  int sourceDef3;
  int operandRecord4;
  int sourceDef2;
  int operandRecord6;
  int sourceDef5;
  int operandRecord2;
  int sourceDef4;
  int operandRecord8;
  int operandRecord7;
  int operandRecord5;
  int *operandVReg3;
  int *operandVReg;
  int *operandVReg4;
  bool sourcesCrossMatch;
  bool notTrackingUses;
  char laneSelectByteB;
  bool nodeSwapped;
  bool partnerSwapped;
  code *setLaneFn;
  int vcall60Result;
  int *a0;
  int selectWordCopy;
  int *selectWordPtr;
  int *nodeSource2;
  int *newConstInstA;
  int *operandVReg2;
  int nodeUseCount;
  int destSelectSaved;
  undefined4 operandSelectB;
  int vslot73Result;
  int passStampD;
  int *partnerSource2;
  int *newConstInstB;
  int countdown;
  uint trackUsesB;
  int savedNodeField4;
  int savedNodeField53;
  int savedNodeField26;
  int savedNodeField48;
  int savedNodeField49;
  int *sharedSource;
  int partnerOpcode;
  int restoredSelectWord;
  int partnerOutputScale;
  int opcodeOrSourcesDifferResult;
  int laneIdx;
  int countdownB;
  /* the stock frame slots of this function as ONE object (#323), members at their stock offsets (struct offset = stock distance below the caller r1 + 264; base -264); size, alignment and place as the link step's ghidra_frame array. The names below are views of the object (rewrites.mirror_frame writes the same expressions): */
  struct {
    int partnerOperand1SelectSlot;   /* -0x108 */
    int mergedDestSelectASlot;   /* -0x104 */
    int combinedDestSelectSlot;   /* -0x100 */
    int operandSelectSlot;   /* -0xfc */
    int nodeOperand1SelectSlot;   /* -0xf8 */
    int counterSaveSlot [3];   /* -0xf4 */
    int partnerOperand2CopySlot [6];   /* -0xe8 */
    undefined4 nodeOperand2CopySlot [6];   /* -0xd0 */
    undefined4 nodeOperand1CopySlot [6];   /* -0xb8 */
    undefined4 partnerOperand1CopySlot [6];   /* -0xa0 */
    undefined4 lastOperandBuf0Slot;   /* -0x88 */
    int lastOperandSourceSaveSlot;   /* -0x84 */
    undefined1 pad_88 [12];
    undefined4 lastOperandBuf2Slot;   /* -0x74 */
    undefined1 pad_98 [8];
    int mergedWrittenLanesSlot;   /* -0x68 */
    int *combinedDestSelectPtrSlot;   /* -0x64 */
    undefined *constTablePtrSlot;   /* -0x60 */
    undefined1 tail_pad [68];
  } fr __attribute__((aligned(8)));
  #define partnerOperand1Select (*((int *)((char *)&fr + 0)))
  #define mergedDestSelectA (*((int *)((char *)&fr + 4)))
  #define combinedDestSelect (*((int *)((char *)&fr + 8)))
  #define operandSelect (*((int *)((char *)&fr + 12)))
  #define nodeOperand1Select (*((int *)((char *)&fr + 16)))
  #define counterSave ((int *)((char *)&fr + 20))
  #define partnerOperand2Copy ((int *)((char *)&fr + 32))
  #define nodeOperand2Copy ((unsigned int *)((char *)&fr + 56))
  #define nodeOperand1Copy ((unsigned int *)((char *)&fr + 80))
  #define partnerOperand1Copy ((unsigned int *)((char *)&fr + 104))
  #define lastOperandBuf0 (*((unsigned int *)((char *)&fr + 128)))
  #define lastOperandSourceSave (*((int *)((char *)&fr + 132)))
  #define lastOperandBuf2 (*((unsigned int *)((char *)&fr + 148)))
  #define mergedWrittenLanes (*((int *)((char *)&fr + 160)))
  #define combinedDestSelectPtr (*((int * *)((char *)&fr + 164)))
  #define constTablePtr (*((undefined * *)((char *)&fr + 168)))
  
  if ((node[5] & 0x200U) == 0) {
    return 0;
  }
  a0 = (int *)IRInst__getOperandSource(node,node[0x21]);
  if (a0 == (int *)0x0) {
    return 0;
  }
  if ((*(uint *)(*(int *)(*(int *)(pass + 8) + 0x30c) + 8) & 0x100) == 0) {
    return 0;
  }
  partnerOpcode = *(int *)(a0[0x22] + 8);
  if (*(int *)(node[0x22] + 8) == 0x12) {
    if (partnerOpcode == 0x12) {
      operandVReg = (int *)IRInst__getOperandSource(node,1);
      nodeSource2 = (int *)IRInst__getOperandSource(node,2);
      operandVReg2 = (int *)IRInst__getOperandSource(a0,1);
      partnerSource2 = (int *)IRInst__getOperandSource(a0,2);
      sourcesCrossMatch = operandVReg == partnerSource2;
      if (sourcesCrossMatch) {
        sourcesCrossMatch = nodeSource2 == operandVReg2;
        IRInst__swapOperands(a0,1,2,*(uint *)(pass + 8));
        partnerSwapped = true;
        nodeSwapped = false;
        sharedSource = operandVReg;
        partnerSource2 = operandVReg2;
      }
      else {
        sharedSource = nodeSource2;
        if (nodeSource2 == operandVReg2) {
          IRInst__swapOperands(node,1,2,*(uint *)(pass + 8));
          partnerSwapped = false;
          nodeSwapped = true;
          nodeSource2 = operandVReg;
        }
        else {
          sourcesCrossMatch = nodeSource2 == partnerSource2;
          if (sourcesCrossMatch) {
            sourcesCrossMatch = operandVReg == operandVReg2;
            IRInst__swapOperands(a0,1,2,*(uint *)(pass + 8));
            IRInst__swapOperands(node,1,2,*(uint *)(pass + 8));
            partnerSwapped = true;
            nodeSwapped = true;
            partnerSource2 = operandVReg2;
            nodeSource2 = operandVReg;
          }
          else {
            if (operandVReg != operandVReg2) {
              return 0;
            }
            partnerSwapped = false;
            nodeSwapped = false;
            sharedSource = operandVReg2;
          }
        }
      }
      operandRecord2 = IRInst__getOperandRecord(node,0);
      operandSelect = *(int *)(operandRecord2 + 0x10);
      operandRecord2 = IRInst__getOperandRecord(a0,0);
      combinedDestSelect = *(int *)(operandRecord2 + 0x10);
      if ((((!sourcesCrossMatch) && (a0[0x49] == node[0x49])) && (a0[0x48] == node[0x48])) &&
         ((operandSelect != 0x1010100 && (*(int *)(operandRecord2 + 0x10) != 0x1010100)))) {
        newSource3 = 4;
        combinedDestSelectPtr = &combinedDestSelect;
        laneIdx = 0;
        do {
          if ((*(char *)(laneIdx + (int)&combinedDestSelect) != '\x01') &&
             (*(char *)((int)&operandSelect + laneIdx) != '\x01')) goto checkPartnerSwapped;
          laneIdx = laneIdx + 1;
          newSource3 = newSource3 + -1;
        } while (newSource3 != 0);
        if (((((a0[0x2e] & 1U) == (node[0x2e] & 1U)) && ((a0[0x34] & 1U) == (node[0x34] & 1U))
             ) && (((uint)a0[0x2e] >> 1 & 1) == ((uint)node[0x2e] >> 1 & 1))) &&
           (opcodeOrSourcesDifferResult = Inst__opcodeOrSourcesDiffer(partnerSource2,nodeSource2), opcodeOrSourcesDifferResult == 0)) {
          *(int *)(pass + 0x280) = *(int *)(pass + 0x280) + 1;
          SelectWord__mergeWrittenLanes(&mergedWrittenLanes,combinedDestSelect,operandSelect);
          mergedDestSelectA = mergedWrittenLanes;
          newConstInstA = (int *)((int (*)())IRInst__createWithConstantOperands)(2,mergedWrittenLanes,nodeSource2,pass,*(undefined4 *)(pass + 8),1.0);
          if (*(int *)(pass + 0x478) < partnerSource2[0x58]) {
            partnerSource2[0x58] = partnerSource2[0x58] + 1;
          }
          else {
            partnerSource2[0x58] = *(int *)(pass + 0x478) + 1;
          }
          newConstInstB = (int *)((int (*)())IRInst__createWithConstantOperands)(2,mergedDestSelectA,partnerSource2,pass,*(undefined4 *)(pass + 8),1.0
                                       );
          operandRecord2 = IRInst__getOperandRecord(node,2);
          operandSelectB = *(undefined4 *)(operandRecord2 + 0x10);
          operandRecord2 = IRInst__getOperandRecord(newConstInstA,1);
          *(undefined4 *)(operandRecord2 + 0x10) = operandSelectB;
          operandRecord2 = IRInst__getOperandRecord(a0,2);
          operandSelectB = *(undefined4 *)(operandRecord2 + 0x10);
          operandRecord2 = IRInst__getOperandRecord(newConstInstB,1);
          *(undefined4 *)(operandRecord2 + 0x10) = operandSelectB;
          partnerOperand1Copy[partnerOperand1Copy_IDX] = 0;
          partnerOperand1Copy[partnerOperand1Copy1_IDX] = 0;
          partnerOperand1Copy[partnerOperand1CopyEnd_IDX] = 0;
          partnerOperand2Copy[0] = 0;
          partnerOperand2Copy[1] = 0;
          partnerOperand2Copy[partnerOperand2CopyEnd_IDX] = 0;
          nodeOperand1Copy[nodeOperand1Copy_IDX] = 0;
          nodeOperand1Copy[nodeOperand1Copy1_IDX] = 0;
          nodeOperand1Copy[nodeOperand1CopyEnd_IDX] = 0;
          nodeOperand2Copy[nodeOperand2Copy_IDX] = 0;
          nodeOperand2Copy[nodeOperand2Copy1_IDX] = 0;
          nodeOperand2Copy[nodeOperand2CopyEnd_IDX] = 0;
          operandRecord = IRInst__getOperandRecord(a0,1);
          IROperand__copyFrom(&partnerOperand1Copy[partnerOperand1Copy_IDX],operandRecord);
          operandRecord = IRInst__getOperandRecord(a0,2);
          IROperand__copyFrom(partnerOperand2Copy,operandRecord);
          operandRecord = IRInst__getOperandRecord(node,1);
          IROperand__copyFrom(&nodeOperand1Copy[nodeOperand1Copy_IDX],operandRecord);
          operandRecord = IRInst__getOperandRecord(node,2);
          IROperand__copyFrom(&nodeOperand2Copy[nodeOperand2Copy_IDX],operandRecord);
          operandRecord2 = IRInst__getOperandRecord(node,1);
          nodeOperand1Select = *(int *)(operandRecord2 + 0x10);
          operandRecord2 = IRInst__getOperandRecord(a0,1);
          partnerOperand1Select = *(int *)(operandRecord2 + 0x10);
          counterSave[0] = 0;
          counterSave[1] = 0;
          counterSave[2] = 0;
          IRInst__saveCounters(node,counterSave,0xffffffff);
          lastOperandBuf0 = 0;
          lastOperandSourceSave = 0;
          lastOperandBuf2 = 0;
          if ((a0[5] & 0x200U) != 0) {
            IRInst__readLastOperand(a0,&lastOperandBuf0);
          }
          afterInst2 = node[1];
          DList__unlink(node);
          IRInst__reinitAsTrinary(node,0x14,*(undefined4 *)(pass + 8));
          Block__insertInstAfter(*(undefined4 *)(afterInst2 + 0x158),afterInst2,node);
          IRInst__restoreCounters(node,counterSave);
          partnerOutputScale = a0[0x49];
          node[0x48] = a0[0x48];
          node[0x49] = partnerOutputScale;
          operandRecord = IRInst__getOperandRecord(node,3);
          IROperand__copyFrom(operandRecord,&nodeOperand1Copy[nodeOperand1Copy_IDX]);
          operandRecord = IRInst__getOperandRecord(node,1);
          IROperand__copyFrom(operandRecord,&nodeOperand2Copy[nodeOperand2Copy_IDX]);
          operandRecord = IRInst__getOperandRecord(node,2);
          IROperand__copyFrom(operandRecord,partnerOperand2Copy);
          IRInst__setOperandSource(node,1,newConstInstA,0,*(undefined4 *)(pass + 8));
          IRInst__setOperandSource(node,2,newConstInstB,0,*(undefined4 *)(pass + 8));
          IROperand__setModifierBits(node + 0x29,1,0);
          node[0x26] = 0;
          loopIndexC = 0;
          node[0x25] = node[0x53];
          node[0x27] = mergedDestSelectA;
          do {
            if (*(char *)((int)&mergedDestSelectA + loopIndexC) == '\0') {
              (**(code **)(*node + 0x88))(node,1,loopIndexC,loopIndexC);
              (**(code **)(*node + 0x88))(node,2,loopIndexC,loopIndexC);
              operandRecord3 = IRInst__getOperandRecord(newConstInstB,1);
              laneSelectByteB = *(char *)(loopIndexC + operandRecord3 + 0x10);
              newSource3 = IRInst__getOperandRecord(newConstInstA,1);
              if (laneSelectByteB == '\x04') {
                if (*(char *)(loopIndexC + newSource3 + 0x10) == '\x04') goto setIsLast;
                (**(code **)(*newConstInstB + 0x88))(newConstInstB,2,loopIndexC,loopIndexC);
                selectWordPtr = &nodeOperand1Select;
                setLaneFn = *(code **)(*node + 0x88);
              }
              else {
                (**(code **)(*newConstInstA + 0x88))(newConstInstA,2,loopIndexC,loopIndexC);
                selectWordPtr = &partnerOperand1Select;
                setLaneFn = *(code **)(*node + 0x88);
              }
              (*setLaneFn)(node,3,loopIndexC,*(undefined1 *)(loopIndexC + (int)selectWordPtr));
            }
            else {
              (**(code **)(*node + 0x88))(node,1,loopIndexC,4);
              (**(code **)(*node + 0x88))(node,2,loopIndexC,4);
              (**(code **)(*node + 0x88))(node,3,loopIndexC,4);
            }
setIsLast:
            isLast = loopIndexC == 3;
            loopIndexC = loopIndexC + 1;
            if (isLast) {
              Block__insertInstBefore(node[0x56],node,newConstInstB);
              Block__insertInstBefore(node[0x56],node,newConstInstA);
              if (lastOperandSourceSave != 0) {
                IRInst__setLastOperandFromRecord(node,&lastOperandBuf0,0,*(undefined4 *)(pass + 8));
                if (*(int *)(pass + 0x478) < *(int *)(lastOperandSourceSave + 0x160)) {
                  *(int *)(lastOperandSourceSave + 0x160) = *(int *)(lastOperandSourceSave + 0x160) + 1;
                }
                else {
                  *(int *)(lastOperandSourceSave + 0x160) = *(int *)(pass + 0x478) + 1;
                }
              }
              for (operandIndex2 = 1; newSource3 = (**(code **)(*a0 + 0x14))(a0), operandIndex2 <= newSource3;
                  operandIndex2 = operandIndex2 + 1) {
                operandVReg = (int *)IRInst__getOperandSource(a0,operandIndex2);
                if ((((a0[5] & 1U) == 0) ||
                    (newSource3 = (**(code **)(*operandVReg + 0x5c))(operandVReg), newSource3 == 0)) ||
                   (newSource3 = IRInst__hasSingleUse(operandVReg,pass), newSource3 != 0)) {
                  newSource3 = (**(code **)(*operandVReg + 0x60))(operandVReg);
                  if (((newSource3 != 0) && ((a0[5] & 1U) == 0)) && (sharedSource != operandVReg)) {
                    IRInst__dropCounterAndDeleteIfUnused(operandVReg,*(undefined4 *)(pass + 8));
                  }
                }
                else {
                  IRInst__hasTwoUses(operandVReg,pass);
                  trackUsesB = *(uint *)(pass + 0x30) >> 7 & 1;
                  newSource3 = IRInst__cloneIfPresub(operandVReg,pass,trackUsesB);
                  IRInst__setOperandSource(a0,operandIndex2,newSource3,0,*(undefined4 *)(pass + 8));
                  if (trackUsesB == 0) {
                    if (*(int *)(pass + 0x478) < *(int *)(newSource3 + 0x160)) {
                      *(int *)(newSource3 + 0x160) = *(int *)(newSource3 + 0x160) + 1;
                    }
                    else {
                      *(int *)(newSource3 + 0x160) = *(int *)(pass + 0x478) + 1;
                    }
                  }
                  operandVReg[0x58] = operandVReg[0x58] + -1;
                }
              }
              operandVReg = (int *)IRInst__getOperandSource(newConstInstA,1);
              vcall60ResultB = (**(code **)(*operandVReg + 0x60))(operandVReg);
              if (vcall60ResultB != 0) {
                sourceDef = IRInst__getOperandSource(newConstInstA,1);
                IRInst__foldConstantSourcesIntoClone(sourceDef,newConstInstA,*(undefined4 *)(pass + 8));
              }
              operandVReg3 = (int *)IRInst__getOperandSource(newConstInstB,1);
              vcall60ResultB = (**(code **)(*operandVReg3 + 0x60))(operandVReg3);
              if (vcall60ResultB != 0) {
                sourceDef = IRInst__getOperandSource(newConstInstB,1);
                IRInst__foldConstantSourcesIntoClone(sourceDef,newConstInstB,*(undefined4 *)(pass + 8));
              }
              IRInst__dropCounterAndDeleteIfUnused(a0,*(undefined4 *)(pass + 8));
              if (partnerSwapped) {
                IRInst__swapOperands(a0,1,2,*(uint *)(pass + 8));
                return 1;
              }
              return 1;
            }
          } while( true );
        }
      }
checkPartnerSwapped:
      if (partnerSwapped) {
        IRInst__swapOperands(a0,1,2,*(uint *)(pass + 8));
      }
      if (!nodeSwapped) {
        return 0;
      }
      IRInst__swapOperands(node,1,2,*(uint *)(pass + 8));
      return 0;
    }
    vcall64Result = (**(code **)(*a0 + 100))(a0);
    inst = a0;
    inst2 = node;
    if (vcall64Result != 0) goto setSourceDef5;
  }
  vcall64Result = (**(code **)(*node + 100))(node);
  if (vcall64Result == 0) {
    return 0;
  }
  inst = node;
  inst2 = a0;
  if (partnerOpcode != 0x12) {
    return 0;
  }
setSourceDef5:
  sourceDef5 = IRInst__getOperandSource(inst,1);
  sourceDef6 = IRInst__getOperandSource(inst2,1);
  if (sourceDef5 == sourceDef6) {
    operandIndex3 = 1;
    operandIndex4 = 2;
  }
  else {
    sourceDef5 = IRInst__getOperandSource(inst,1);
    sourceDef6 = IRInst__getOperandSource(inst2,2);
    if (sourceDef5 != sourceDef6) {
      return 0;
    }
    operandIndex3 = 2;
    operandIndex4 = 1;
  }
  operandRecord5 = IRInst__getOperandRecord(node,0);
  partnerOperand1Select = *(int *)(operandRecord5 + 0x10);
  operandRecord5 = IRInst__getOperandRecord(a0,0);
  mergedDestSelectA = *(int *)(operandRecord5 + 0x10);
  if ((a0[0x49] == node[0x49]) && (a0[0x48] == node[0x48])) {
    if (((inst[0x2e] & 1U) == (inst2[operandIndex3 * 6 + 0x28] & 1U)) &&
       (((uint)inst[0x2e] >> 1 & 1) == ((uint)inst2[operandIndex3 * 6 + 0x28] >> 1 & 1))) {
      loopIndex = 0;
      countdownB = 4;
      do {
        if ((*(char *)((int)&mergedDestSelectA + loopIndex) != '\x01') &&
           (*(char *)((int)&partnerOperand1Select + loopIndex) != '\x01')) {
          return 0;
        }
        loopIndex = loopIndex + 1;
        countdownB = countdownB + -1;
      } while (countdownB != 0);
      if ((partnerOperand1Select != 0x1010100) && (*(int *)(operandRecord5 + 0x10) != 0x1010100)) {
        *(int *)(pass + 0x280) = *(int *)(pass + 0x280) + 1;
        nodeUseCount = node[0x58] - *(int *)(pass + 0x478);
        trackUses = *(uint *)(pass + 0x30) >> 7 & 1;
        if (nodeUseCount < 0) {
          nodeUseCount = 0;
        }
        countdownB = 4;
        savedNodeField4 = node[4];
        savedNodeField53 = node[0x53];
        savedNodeField26 = node[0x26];
        savedNodeField48 = node[0x48];
        loopIndex = 0;
        savedNodeField49 = node[0x49];
        combinedDestSelectPtr = &combinedDestSelect;
        combinedDestSelect = partnerOperand1Select;
        do {
          if (*(char *)((int)&mergedDestSelectA + loopIndex) != '\x01') {
            *(char *)(loopIndex + (int)&combinedDestSelect) = *(char *)((int)&mergedDestSelectA + loopIndex);
          }
          loopIndex = loopIndex + 1;
          countdownB = countdownB + -1;
        } while (countdownB != 0);
        operandRecord6 = IRInst__getOperandRecord(inst2,operandIndex4);
        loopIndex = 0;
        operandSelect = *(int *)(operandRecord6 + 0x10);
        countdownB = 4;
        do {
          if (*(char *)(loopIndex + (int)combinedDestSelectPtr) == '\0') {
            *(char *)((int)&operandSelect + loopIndex) = (char)loopIndex;
          }
          loopIndex = loopIndex + 1;
          countdownB = countdownB + -1;
        } while (countdownB != 0);
        operandRecord4 = IRInst__getOperandRecord(inst2,operandIndex3);
        partnerOperand2Copy[0] = *(int *)(operandRecord4 + 0x10);
        operandRecord6 = IRInst__getOperandRecord(inst,1);
        loopIndex = 0;
        nodeOperand1Select = *(int *)(operandRecord6 + 0x10);
        countdownB = 4;
        do {
          if (*(char *)((int)partnerOperand2Copy + loopIndex) == '\x04') {
            *(undefined1 *)((int)partnerOperand2Copy + loopIndex) = *(undefined1 *)((int)&nodeOperand1Select + loopIndex);
          }
          loopIndex = loopIndex + 1;
          countdownB = countdownB + -1;
        } while (countdownB != 0);
        sourceDef = IRInst__getOperandSource(inst2,operandIndex4);
        newSource = IRInst__cloneIfPresub(sourceDef,pass,trackUses);
        sourceDef2 = IRInst__getOperandSource(inst2,operandIndex3);
        vslot73Result = IRLoadConst__vslot73(0xa2,*(undefined4 *)(pass + 8));
        Block__insertInstBefore(node[0x56],node,vslot73Result);
        *(undefined4 *)(vslot73Result + 0x84) = 1;
        *(undefined4 *)(vslot73Result + 0x94) = *(undefined4 *)(vslot73Result + 0x14c);
        *(undefined4 *)(vslot73Result + 0x98) = 0x36;
        *(int *)(vslot73Result + 0x9c) = combinedDestSelect;
        IRInst__setOperandSource(vslot73Result,1,newSource,0,*(undefined4 *)(pass + 8));
        operandRecord7 = IRInst__getOperandRecord(inst2,operandIndex4);
        operandSelectB = *(undefined4 *)(operandRecord7 + 0x10);
        operandRecord7 = IRInst__getOperandRecord(vslot73Result,1);
        *(undefined4 *)(operandRecord7 + 0x10) = operandSelectB;
        if (*(int *)(pass + 0x478) < *(int *)(newSource + 0x160)) {
          *(int *)(newSource + 0x160) = *(int *)(newSource + 0x160) + 1;
        }
        else {
          *(int *)(newSource + 0x160) = *(int *)(pass + 0x478) + 1;
        }
        *(undefined4 *)(vslot73Result + 0x84) = 2;
        ((void (*)())IRInst__makeLiteralVec4Float)(vslot73Result,pass,2,0.0,0.0,0.0,0.0);
        operandRecord4 = IRInst__getOperandRecord(inst,1);
        operandSelectB = *(undefined4 *)(operandRecord4 + 0x10);
        operandRecord4 = IRInst__getOperandRecord(vslot73Result,2);
        *(undefined4 *)(operandRecord4 + 0x10) = operandSelectB;
        sourceDef3 = IRInst__getOperandSource(vslot73Result,2);
        if (*(int *)(pass + 0x478) < *(int *)(sourceDef3 + 0x160)) {
          *(int *)(sourceDef3 + 0x160) = *(int *)(sourceDef3 + 0x160) + 1;
        }
        else {
          *(int *)(sourceDef3 + 0x160) = *(int *)(pass + 0x478) + 1;
        }
        *(undefined4 *)(vslot73Result + 0x160) = *(undefined4 *)(pass + 0x478);
        operandVReg4 = (int *)IRInst__getOperandSource(vslot73Result,1);
        vcall60Result = (**(code **)(*operandVReg4 + 0x60))(operandVReg4);
        if (vcall60Result != 0) {
          sourceDef = IRInst__getOperandSource(vslot73Result,1);
          IRInst__foldConstantSourcesIntoClone(sourceDef,vslot73Result,*(undefined4 *)(pass + 8));
        }
        newSource2 = 0;
        constTablePtr = &constPoolAnchor_001acec0;
        counterSave[0] = 0x4040404;
        if (((a0[5] & 0x200U) != 0) && (newSource2 = IRInst__getOperandSource(a0,a0[0x21]), newSource2 != 0)) {
          operandRecord8 = IRInst__getOperandRecord(node,node[0x21]);
          loopIndexB = 0;
          counterSave[0] = *(int *)(operandRecord8 + 0x10);
          countdown = 4;
          do {
            if (*(char *)(loopIndexB + (int)combinedDestSelectPtr) == '\0') {
              *(undefined1 *)((int)counterSave + loopIndexB) = 4;
            }
            loopIndexB = loopIndexB + 1;
            countdown = countdown + -1;
          } while (countdown != 0);
        }
        if (0 < node[0x21]) {
          operandIndex = 1;
          do {
            sourceDef4 = IRInst__getOperandSource(node,operandIndex);
            *(int *)(sourceDef4 + 0x160) = *(int *)(sourceDef4 + 0x160) + -1;
            if (trackUses != 0) {
              sourceDef4 = IRInst__getOperandSource(node,operandIndex);
              Vector__removeValue(*(undefined4 *)(sourceDef4 + 0x10),node);
            }
            operandIndex = operandIndex + 1;
          } while (operandIndex <= node[0x21]);
        }
        nodeOperand1Copy[nodeOperand1CopyEnd_IDX] = 0;
        nodeOperand2Copy[nodeOperand2Copy_IDX] = 0;
        nodeOperand2Copy[nodeOperand2Copy1_IDX] = 0;
        nodeOperand2Copy[nodeOperand2CopyEnd_IDX] = 0;
        nodeOperand1Copy[nodeOperand1Copy_IDX] = 0;
        nodeOperand1Copy[nodeOperand1Copy1_IDX] = 0;
        operandRecord = IRInst__getOperandRecord(inst2,operandIndex4);
        IROperand__copyFrom(&nodeOperand2Copy[nodeOperand2Copy_IDX],operandRecord);
        operandRecord = IRInst__getOperandRecord(inst2,operandIndex3);
        IROperand__copyFrom(&nodeOperand1Copy[nodeOperand1Copy_IDX],operandRecord);
        afterInst = node[1];
        DList__unlink(node);
        IRInst__reinitAsBinary(node,0x12,*(undefined4 *)(pass + 8));
        notTrackingUses = trackUses == 0;
        Block__insertInstAfter(*(undefined4 *)(afterInst + 0x158),afterInst,node);
        passStampD = *(int *)(pass + 0x478);
        node[4] = savedNodeField4;
        node[0x58] = nodeUseCount + passStampD;
        node[0x27] = combinedDestSelect;
        node[0x48] = savedNodeField48;
        node[0x49] = savedNodeField49;
        node[0x25] = savedNodeField53;
        node[0x26] = savedNodeField26;
        operandRecord = IRInst__getOperandRecord(node,operandIndex4);
        IROperand__copyModifiersAndSelect(operandRecord,&nodeOperand2Copy[nodeOperand2Copy_IDX]);
        IRInst__setOperandSource(node,operandIndex4,vslot73Result,0,*(undefined4 *)(pass + 8));
        destSelectSaved = operandSelect;
        if (notTrackingUses) {
          if (*(int *)(pass + 0x478) < *(int *)(vslot73Result + 0x160)) {
            *(int *)(vslot73Result + 0x160) = *(int *)(vslot73Result + 0x160) + 1;
          }
          else {
            *(int *)(vslot73Result + 0x160) = *(int *)(pass + 0x478) + 1;
          }
        }
        if (operandIndex4 == 0) {
          node[0x27] = operandSelect;
        }
        else {
          operandRecord3 = IRInst__getOperandRecord(node,operandIndex4);
          *(int *)(operandRecord3 + 0x10) = destSelectSaved;
        }
        operandRecord = IRInst__getOperandRecord(node,operandIndex3);
        IROperand__copyModifiersAndSelect(operandRecord,&nodeOperand1Copy[nodeOperand1Copy_IDX]);
        IRInst__setOperandSource(node,operandIndex3,sourceDef2,0,*(undefined4 *)(pass + 8));
        selectWordCopy = partnerOperand2Copy[0];
        if (notTrackingUses) {
          if (*(int *)(pass + 0x478) < *(int *)(sourceDef2 + 0x160)) {
            *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + 1;
          }
          else {
            *(int *)(sourceDef2 + 0x160) = *(int *)(pass + 0x478) + 1;
          }
        }
        if (operandIndex3 == 0) {
          node[0x27] = partnerOperand2Copy[0];
        }
        else {
          operandRecord2 = IRInst__getOperandRecord(node,operandIndex3);
          *(int *)(operandRecord2 + 0x10) = selectWordCopy;
        }
        if ((newSource2 != 0) && (counterSave[0] != *(int *)(((unsigned char *)0x00003190U) + (int)constTablePtr))) {
          IRInst__setExtraOperandSource(node,newSource2,trackUses,*(undefined4 *)(pass + 8));
          restoredSelectWord = counterSave[0];
          operandRecord3 = IRInst__getOperandRecord(node,3);
          *(int *)(operandRecord3 + 0x10) = restoredSelectWord;
          if (notTrackingUses) {
            if (*(int *)(pass + 0x478) < *(int *)(newSource2 + 0x160)) {
              *(int *)(newSource2 + 0x160) = *(int *)(newSource2 + 0x160) + 1;
            }
            else {
              *(int *)(newSource2 + 0x160) = *(int *)(pass + 0x478) + 1;
            }
          }
        }
        IRInst__deleteIfUnused(a0,*(undefined4 *)(pass + 8),0);
        return 0;
      }
    }
  }
  return 0;
}

#undef partnerOperand1Copy_IDX
#undef partnerOperand1Copy1_IDX
#undef partnerOperand1CopyEnd_IDX
#undef partnerOperand2CopyEnd_IDX
#undef nodeOperand1Copy_IDX
#undef nodeOperand1Copy1_IDX
#undef nodeOperand1CopyEnd_IDX
#undef nodeOperand2Copy_IDX
#undef nodeOperand2Copy1_IDX
#undef nodeOperand2CopyEnd_IDX
#undef partnerOperand1Select
#undef mergedDestSelectA
#undef combinedDestSelect
#undef operandSelect
#undef nodeOperand1Select
#undef counterSave
#undef partnerOperand2Copy
#undef nodeOperand2Copy
#undef nodeOperand1Copy
#undef partnerOperand1Copy
#undef lastOperandBuf0
#undef lastOperandSourceSave
#undef lastOperandBuf2
#undef mergedWrittenLanes
#undef combinedDestSelectPtr
#undef constTablePtr

/* Inst__collapseMulOfExps @ 0x15df44 (600 bytes) */
int Inst__collapseMulOfExps(inst, program)
  int *inst;
  int program;
{
  bool moreLanes;
  int lane;
  int saturate;
  int operandRecord;
  int operandRecord2;
  int operandRecord3;
  bool signsDiffer;
  undefined4 sourceSelect;
  int depthBase;
  int *operandVReg;
  int *operandVReg2;
  int hasSingleUse;
  int *inst2;
  int addDestSelect;
  int inst3;
  int parentBlock;
  int resultScale;
  int allocatedRegister;
  int depthAboveBase;
  int destRegister;
  int destRegisterOffset;
  int destSelect;
  
  if (*(int *)(inst[0x22] + 8) == 0x13) {
    operandVReg = (int *)IRInst__getOperandSource(inst,1);
    operandVReg2 = (int *)IRInst__getOperandSource(inst,2);
    if ((((((*(int *)(operandVReg[0x22] + 8) == 0x37) &&
           (hasSingleUse = IRInst__hasSingleUse(operandVReg,program), hasSingleUse != 0)) && ((operandVReg[5] & 0x200U) == 0)) &&
         ((operandVReg[0x48] == 0 && (operandVReg[0x49] == 0)))) &&
        ((*(int *)(operandVReg2[0x22] + 8) == 0x37 &&
         ((hasSingleUse = IRInst__hasSingleUse(operandVReg2,program), hasSingleUse != 0 && ((operandVReg2[5] & 0x200U) == 0)))))) &&
       ((operandVReg2[0x48] == 0 && (operandVReg2[0x49] == 0)))) {
      depthAboveBase = inst[0x58] - *(int *)(program + 0x478);
      saturate = inst[0x48];
      resultScale = inst[0x49];
      allocatedRegister = inst[0x53];
      if (depthAboveBase < 0) {
        depthAboveBase = 0;
      }
      destRegister = inst[0x25];
      signsDiffer = ((inst[0x34] ^ inst[0x2e]) & 1U) != 0;
      destRegisterOffset = inst[0x26];
      operandRecord = IRInst__getOperandRecord(inst,0);
      destSelect = *(int *)(operandRecord + 0x10);
      inst3 = IRInst__create(0x12,*(undefined4 *)(program + 8));
      IRInst__copyOperandFrom(inst3,1,operandVReg,1);
      IRInst__copyOperandFrom(inst3,2,operandVReg2,1);
      addDestSelect = swizzleYYYX_001b0054;
      depthBase = *(int *)(program + 0x478);
      *(undefined4 *)(inst3 + 0x94) = *(undefined4 *)(inst3 + 0x14c);
      *(undefined4 *)(inst3 + 0x98) = 0;
      *(int *)(inst3 + 0x9c) = addDestSelect;
      parentBlock = inst[0x56];
      *(int *)(inst3 + 0x160) = depthBase + 1;
      Block__insertInstBefore(parentBlock,inst,inst3);
      if (signsDiffer) {
        inst2 = (int *)IRInst__create(0x37,*(undefined4 *)(program + 8));
        depthBase = *(int *)(program + 0x478);
        inst2[0x27] = addDestSelect;
        inst2[0x58] = depthBase + 1;
        inst2[0x25] = inst2[0x53];
        sourceSelect = swizzleAllUnused_001b0050;
        inst2[0x26] = 0;
        operandRecord = IRInst__getOperandRecord(inst2,1);
        *(undefined4 *)(operandRecord + 0x10) = sourceSelect;
        (**(code **)(*inst2 + 0x88))(inst2,1,3,3);
        Block__insertInstBefore(inst[0x56],inst,inst2);
        DList__unlink(inst);
        IRInst__reinitAsMov(inst,0x31,*(undefined4 *)(program + 8));
        IRInst__setOperandSource(inst,1,inst2,0,*(undefined4 *)(program + 8));
        Block__insertInstAfter(inst2[0x56],inst2,inst);
        IROperand__setModifierBits(inst + 0x29,1,1);
      }
      else {
        DList__unlink(inst);
        IRInst__reinitAsUnary(inst,0x37,*(undefined4 *)(program + 8));
        Block__insertInstAfter(*(undefined4 *)(inst3 + 0x158),inst3,inst);
        inst2 = inst;
      }
      IRInst__setOperandSource(inst2,1,inst3,0,*(undefined4 *)(program + 8));
      inst[0x48] = saturate;
      inst[0x49] = resultScale;
      inst[0x53] = allocatedRegister;
      inst[0x58] = depthAboveBase + *(int *)(program + 0x478);
      operandRecord2 = IRInst__getOperandRecord(inst,0);
      inst[0x27] = destSelect;
      *(int *)(operandRecord2 + 0xc) = destRegisterOffset;
      *(int *)(operandRecord2 + 8) = destRegister;
      if (signsDiffer) {
        lane = 0;
        do {
          operandRecord3 = IRInst__getOperandRecord(inst,0);
          if (*(char *)(lane + operandRecord3 + 0x10) != '\x01') {
            (**(code **)(*inst + 0x88))(inst,1,lane,3);
          }
          moreLanes = lane != 3;
          lane = lane + 1;
        } while (moreLanes);
      }
      (**(code **)(*operandVReg + 0xc))(operandVReg,0,*(undefined4 *)(program + 8));
      (**(code **)(*operandVReg2 + 0xc))(operandVReg2,0,*(undefined4 *)(program + 8));
      return 1;
    }
  }
  return 0;
}

/* IRInst__getOtherOperandIfConstant @ 0x15e2f4 (416 bytes) */
undefined4 IRInst__getOtherOperandIfConstant(int inst,int opcode,undefined4 unusedArg3,undefined4 compilerCtx,double expectedValue)
{
  undefined4 sourceDef;
  int operandRecord;
  int uniformSourceConstant;
  undefined4 operandVReg;
  undefined4 operandSelect;
  undefined4 operandSelectB;
  struct { int header; float value; } constant;
  
  if (((((*(int *)(inst + 0x120) == 0) && (*(int *)(inst + 0x124) == 0)) &&
       ((*(uint *)(inst + 0xb8) & 1) == 0)) &&
      (((*(uint *)(inst + 0xb8) & 2) == 0 && ((*(uint *)(inst + 0xd0) & 1) == 0)))) &&
     (((*(uint *)(inst + 0xd0) & 2) == 0 && (*(int *)(*(int *)(inst + 0x88) + 8) == opcode)))
     ) {
    operandRecord = IRInst__getOperandRecord(inst,0);
    uniformSourceConstant = IRInst__getUniformSourceConstant(inst,1,*(undefined4 *)(operandRecord + 0x10),(&constant.header));
    if ((uniformSourceConstant != 0) && (expectedValue == (double)constant.value)) {
      operandVReg = IRInst__getOperandSource(inst,2);
      operandRecord = IRInst__getOperandRecord(inst,2);
      operandSelectB = *(undefined4 *)(operandRecord + 0x10);
      sourceDef = IRInst__getOperandSource(inst,1);
      IRInst__setOperandSource(inst,2,sourceDef,0,compilerCtx);
      operandRecord = IRInst__getOperandRecord(inst,1);
      operandSelect = *(undefined4 *)(operandRecord + 0x10);
      operandRecord = IRInst__getOperandRecord(inst,2);
      *(undefined4 *)(operandRecord + 0x10) = operandSelect;
      IRInst__setOperandSource(inst,1,operandVReg,0,compilerCtx);
      operandRecord = IRInst__getOperandRecord(inst,1);
      *(undefined4 *)(operandRecord + 0x10) = operandSelectB;
      return operandVReg;
    }
    operandRecord = IRInst__getOperandRecord(inst,0);
    uniformSourceConstant = IRInst__getUniformSourceConstant(inst,2,*(undefined4 *)(operandRecord + 0x10),(&constant.header));
    if ((uniformSourceConstant != 0) && ((double)constant.value == expectedValue)) {
      operandVReg = IRInst__getOperandSource(inst,1);
      return operandVReg;
    }
  }
  return 0;
}

/* Inst__collapseClampToSaturate @ 0x15e494 (772 bytes) */
int Inst__collapseClampToSaturate(inst, program)
  int *inst;
  int program;
{
  int depthBase;
  undefined4 parentBlock;
  undefined4 remappedSelect;
  int lane;
  int srcIndexOut;
  int srcIndexInst;
  int srcIndexProducer;
  int producerCheck;
  int middleInst;
  bool identitySwizzle;
  int outRecord;
  int lanesLeft;
  int sourceCountLimit;
  int cloneResult;
  int isSourceSelectIdentity2;
  int isSourceSelectIdentity;
  undefined4 operandRecord5;
  undefined4 operandRecord7;
  int sourceDef;
  int operandRecord6;
  int operandRecord2;
  int operandRecord3;
  int operandRecord4;
  int loopIndex;
  bool moreLanes;
  byte srcSelectByte;
  int hwSupport;
  int *clampedValue;
  int depthAboveBase;
  undefined4 extraSelect;
  int producerResultMode;
  int isPresub;
  int *operandVReg;
  int operandRecord;
  int operandVReg2;
  undefined4 allocatedRegister;
  undefined4 staleArg5;
  int nextNode;
  int extraSource;
  int depthBasePlusOne;
  int compiler;
  int lane2;
  /* the stock frame slots of this function as ONE object (#323), members at their stock offsets (struct offset = stock distance below the caller r1 + 136; base -136); size, alignment and place as the link step's ghidra_frame array. The names below are views of the object (rewrites.mirror_frame writes the same expressions): */
  struct {
    undefined4 destSelectWordSlot;   /* -0x88 */
    byte remapSelectSlot [4];   /* -0x84 */
    undefined4 srcSelectWordSlot;   /* -0x80 */
    undefined4 newSelectWordSlot;   /* -0x7c */
    undefined4 savedDestRecordSlot;   /* -0x78 */
    undefined4 savedDestRecord1Slot;   /* -0x74 */
    undefined1 pad_18 [12];
    undefined4 savedDestRecord5Slot;   /* -0x64 */
    undefined1 tail_pad [64];
  } fr __attribute__((aligned(8)));
  #define destSelectWord (*((unsigned int *)((char *)&fr + 0)))
  #define remapSelect ((unsigned char *)((char *)&fr + 4))
  #define srcSelectWord (*((unsigned int *)((char *)&fr + 8)))
  #define newSelectWord (*((unsigned int *)((char *)&fr + 12)))
  #define savedDestRecord (*((unsigned int *)((char *)&fr + 16)))
  #define savedDestRecord1 (*((unsigned int *)((char *)&fr + 20)))
  #define savedDestRecord5 (*((unsigned int *)((char *)&fr + 36)))
  
  compiler = *(int *)(program + 8);
  hwSupport = (**(code **)(**(int **)(compiler + 0x30c) + 0x80))(*(int **)(compiler + 0x30c),program);
  if (hwSupport == 0) {
    return 0;
  }
  middleInst = ((undefined4 (*)())IRInst__getOtherOperandIfConstant)(inst,0x17,staleArg5,compiler,0.0);
  if (middleInst == 0) {
    middleInst = ((undefined4 (*)())IRInst__getOtherOperandIfConstant)(inst,0x19,staleArg5,compiler,1.0);
    if (middleInst == 0) {
      return 0;
    }
    clampedValue = (int *)((undefined4 (*)())IRInst__getOtherOperandIfConstant)(middleInst,0x17,staleArg5,compiler,0.0);
  }
  else {
    clampedValue = (int *)((undefined4 (*)())IRInst__getOtherOperandIfConstant)(middleInst,0x19,staleArg5,compiler,1.0);
  }
  if (clampedValue == (int *)0x0) {
    return 0;
  }
  if ((*(uint *)(middleInst + 0x14) & 0x200) != 0) {
    return 0;
  }
  if ((clampedValue[5] & 0x200U) != 0) {
    return 0;
  }
  *(int *)(program + 0x1a8) = *(int *)(program + 0x1a8) + 1;
  operandRecord2 = IRInst__getOperandRecord(inst,0);
  lane2 = 0;
  remapSelect[0] = 4;
  remapSelect[1] = 4;
  remapSelect[2] = 4;
  remapSelect[3] = 4;
  destSelectWord = *(undefined4 *)(operandRecord2 + 0x10);
  do {
    if (*(char *)((int)&destSelectWord + lane2) != '\x01') {
      operandRecord2 = IRInst__getOperandRecord(inst,1);
      srcSelectByte = *(byte *)(lane2 + operandRecord2 + 0x10);
      operandRecord2 = IRInst__getOperandRecord(middleInst,1);
      remapSelect[lane2] = *(byte *)((uint)srcSelectByte + operandRecord2 + 0x10);
    }
    moreLanes = lane2 != 3;
    lane2 = lane2 + 1;
  } while (moreLanes);
  depthBase = *(int *)(program + 0x478);
  depthAboveBase = inst[0x58] - depthBase;
  if (depthAboveBase < 0) {
    depthAboveBase = 0;
  }
  savedDestRecord5 = 0;
  savedDestRecord = 0;
  savedDestRecord1 = 0;
  operandRecord5 = IRInst__getOperandRecord(inst,0);
  IROperand__copyFrom(&savedDestRecord,operandRecord5);
  nextNode = inst[2];
  if (depthBase < clampedValue[0x58]) {
    clampedValue[0x58] = clampedValue[0x58] + 1;
  }
  else {
    clampedValue[0x58] = depthBase + 1;
  }
  IRInst__dropCounterAndDeleteIfUnused(middleInst,compiler);
  extraSource = 0;
  if ((inst[5] & 0x200U) != 0) {
    extraSource = IRInst__getOperandSource(inst,inst[0x21]);
  }
  extraSelect = 0x10203;
  if (extraSource != 0) {
    operandRecord6 = IRInst__getOperandRecord(inst,inst[0x21]);
    extraSelect = *(undefined4 *)(operandRecord6 + 0x10);
  }
  DList__unlink(inst);
  producerResultMode = OpcodeInfo__getResultMode(clampedValue[0x22],clampedValue,program);
  isSourceSelectIdentity2 = IRInst__isSourceSelectIdentity(inst,1);
  if (isSourceSelectIdentity2 != 0) {
    isSourceSelectIdentity = IRInst__isSourceSelectIdentity(middleInst,1);
    identitySwizzle = true;
    if (isSourceSelectIdentity != 0) goto setProducerCheck;
  }
  identitySwizzle = false;
setProducerCheck:
  producerCheck = (**(code **)(*clampedValue + 0x24))(clampedValue);
  if (((producerCheck == 0) || (producerCheck = IRInst__hasSingleUse(clampedValue,program), producerCheck == 0)) ||
     ((identitySwizzle = !identitySwizzle, identitySwizzle &&
      ((((producerResultMode != 0 && (producerResultMode != 3)) && (producerResultMode != 4)) && ((producerResultMode != 5 && (producerResultMode != 7)))))))) {
    IRInst__reinitAsMov(inst,0x31,compiler);
    producerResultMode = 0;
    identitySwizzle = true;
    IRInst__setOperandSource(inst,1,clampedValue,0,compiler);
    operandRecord3 = IRInst__getOperandRecord(inst,1);
    *(undefined4 *)(operandRecord3 + 0x10) = 0x10203;
  }
  else {
    srcIndexProducer = 1;
    if (0 < clampedValue[0x21]) {
      do {
        sourceDef = IRInst__getOperandSource(clampedValue,srcIndexProducer);
        if (depthBase < *(int *)(sourceDef + 0x160)) {
          *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
        }
        else {
          *(int *)(sourceDef + 0x160) = depthBase + 1;
        }
        srcIndexProducer = srcIndexProducer + 1;
      } while (srcIndexProducer <= clampedValue[0x21]);
    }
    inst = (int *)IRInst__cloneInto(clampedValue,inst,compiler,0);
    IRInst__dropCounterAndDeleteIfUnused(clampedValue,compiler);
    if (((clampedValue[5] & 1U) != 0) && (srcIndexInst = 1, 0 < clampedValue[0x21])) {
      do {
        operandVReg = (int *)IRInst__getOperandSource(inst,srcIndexInst);
        isPresub = (**(code **)(*operandVReg + 0x5c))(operandVReg);
        if (isPresub != 0) {
          depthBasePlusOne = depthBase + 1;
          operandVReg[0x58] = depthBasePlusOne;
          cloneResult = IRInst__clone(operandVReg,compiler,0);
          IRInst__setOperandSource(inst,srcIndexInst,cloneResult,0,compiler);
          Block__insertInstAfter(operandVReg[0x56],operandVReg,cloneResult);
          allocatedRegister = *(undefined4 *)(cloneResult + 0x14c);
          *(int *)(cloneResult + 0x160) = depthBasePlusOne;
          operandRecord = IRInst__getOperandRecord(cloneResult,0);
          *(undefined4 *)(operandRecord + 8) = allocatedRegister;
          if (0 < *(int *)(cloneResult + 0x84)) {
            loopIndex = 1;
            do {
              operandVReg2 = IRInst__getOperandSource(cloneResult,loopIndex);
              if (depthBase < *(int *)(operandVReg2 + 0x160)) {
                *(int *)(operandVReg2 + 0x160) = *(int *)(operandVReg2 + 0x160) + 1;
              }
              else {
                *(int *)(operandVReg2 + 0x160) = depthBasePlusOne;
              }
              loopIndex = loopIndex + 1;
            } while (loopIndex <= *(int *)(cloneResult + 0x84));
          }
        }
        srcIndexInst = srcIndexInst + 1;
      } while (srcIndexInst <= clampedValue[0x21]);
    }
  }
  inst[0x58] = depthBase + depthAboveBase;
  operandRecord7 = IRInst__getOperandRecord(inst,0);
  IROperand__copyFrom(operandRecord7,&savedDestRecord);
  parentBlock = *(undefined4 *)(nextNode + 0x158);
  inst[0x48] = 1;
  Block__insertInstBefore(parentBlock,nextNode,inst);
  if (extraSource != 0) {
    IRInst__setExtraOperandSource(inst,extraSource,0,compiler);
    operandRecord3 = IRInst__getOperandRecord(inst,inst[0x21]);
    *(undefined4 *)(operandRecord3 + 0x10) = extraSelect;
  }
  if ((identitySwizzle) && (producerResultMode == 0)) {
    for (srcIndexOut = 1; sourceCountLimit = (**(code **)(*inst + 0x14))(inst), srcIndexOut <= sourceCountLimit;
        srcIndexOut = srcIndexOut + 1) {
      operandRecord4 = IRInst__getOperandRecord(inst,srcIndexOut);
      lane = 0;
      newSelectWord = 0x4040404;
      srcSelectWord = *(undefined4 *)(operandRecord4 + 0x10);
      lanesLeft = 4;
      do {
        if (*(char *)((int)&destSelectWord + lane) == '\0') {
          *(undefined1 *)((int)&newSelectWord + lane) =
               *(undefined1 *)((int)&srcSelectWord + (uint)remapSelect[lane]);
        }
        remappedSelect = newSelectWord;
        lane = lane + 1;
        lanesLeft = lanesLeft + -1;
      } while (lanesLeft != 0);
      outRecord = IRInst__getOperandRecord(inst,srcIndexOut);
      *(undefined4 *)(outRecord + 0x10) = remappedSelect;
    }
  }
  return 1;
}
#undef destSelectWord
#undef remapSelect
#undef srcSelectWord
#undef newSelectWord
#undef savedDestRecord
#undef savedDestRecord1
#undef savedDestRecord5

/* Inst__tryMix @ 0x15ea3c (696 bytes) */
int Inst__tryMix(consumer, consumerSrcIndex, node, pass)
  int consumer;
  undefined4 consumerSrcIndex;
  int *node;
  int pass;
{
  undefined4 src1Select;
  undefined4 compilerArg;
  undefined4 src2Select;
  undefined4 mixSrc2Select;
  undefined4 cloneDestSelect;
  int laneIndex8;
  int srcSelect;
  int lanesLeft5;
  int lanesLeft4;
  int lanesLeft3;
  int prevNode3;
  int laneIndex6;
  int laneIndex5;
  int laneIndex4;
  int prevNode2;
  int lanesLeft2;
  int lanesLeft;
  int availableResult;
  int destRecord;
  int laneIndex9;
  int isMovResult;
  int srcSelectOut;
  int srcCount;
  int srcIndex;
  int src2SelectOut;
  int isMixResult;
  int laneIndex3;
  int laneIndex2;
  int checkResult3;
  int checkResult2;
  int passArgCopy;
  int laneIndex;
  bool noLaneOverlap;
  int cloneResult;
  undefined4 sourceDef3;
  undefined4 sourceDef;
  int operandRecord4;
  int operandRecord3;
  int operandRecord2;
  int sourceDef2;
  int operandRecord;
  bool moreLanes;
  bool moreLanes2;
  int checkResult;
  int *operandVReg;
  int prevNode;
  undefined4 prevBlock;
  int laneIndex7;
  int clearIndex;
  undefined4 a1;
  undefined4 nodeSrc1Select;
  undefined4 staleArg7;
  undefined4 staleArg8;
  int nextIndex;
  uint zeroWord;
  undefined4 operandSelectD;
  undefined4 operandSelectC;
  undefined4 foldStatus;
  undefined4 srcDestSelect;
  int operandSelectB;
  undefined4 selectBytes;
  int operandSelect;
  uint savedCounters[3];
  undefined4 destWriteMask1;
  undefined4 maskedSelect1;
  undefined4 destWriteMask2;
  undefined4 maskedSelect2 [3];
  
  foldStatus = 0;
  if ((((consumer != 0) && (*(int *)(*(int *)(consumer + 0x88) + 8) != 0x8e)) &&
      ((node[5] & 0x200U) != 0)) && (checkResult = RegKind__flagBit0(node[0x26]), checkResult != 0)) {
    checkResult = (**(code **)(*node + 100))(node);
    if (((checkResult == 0) || (node[0x48] != 0)) ||
       ((node[0x49] != 0 || (((node[0x2e] & 1U) != 0 || ((node[0x2e] & 2U) != 0)))))) {
      checkResult = (**(code **)(*node + 100))(node);
      if (checkResult == 0) {
        operandVReg = (int *)IRInst__getOperandSource(node,node[0x21]);
        checkResult = (**(code **)(*operandVReg + 100))(operandVReg);
        if ((((checkResult != 0) && ((operandVReg[5] & 0x200U) == 0)) && (operandVReg[0x48] == 0)) &&
           (((operandVReg[0x49] == 0 && ((operandVReg[0x2e] & 1U) == 0)) &&
            ((zeroWord = operandVReg[0x2e] & 2, zeroWord == 0 &&
             (checkResult = IRInst__canFoldConstantSource(operandVReg,1,operandVReg,pass), checkResult != 0)))))) {
          *(int *)(pass + 0x228) = *(int *)(pass + 0x228) + 1;
          prevNode = node[1];
          DList__unlink(node);
          savedCounters[0] = zeroWord;
          savedCounters[1] = zeroWord;
          savedCounters[2] = zeroWord;
          IRInst__saveCounters(node,&savedCounters[0],0xffffffff);
          cloneResult = IRInst__clone(node,*(undefined4 *)(pass + 8),0);
          *(int *)(cloneResult + 0x160) = *(int *)(pass + 0x478) + 1;
          *(undefined4 *)(cloneResult + 0x94) = *(undefined4 *)(cloneResult + 0x14c);
          IRInst__setOperandSource(cloneResult,*(undefined4 *)(cloneResult + 0x84),0,0,*(undefined4 *)(pass + 8));
          prevBlock = *(undefined4 *)(prevNode + 0x158);
          *(int *)(cloneResult + 0x84) = *(int *)(cloneResult + 0x84) + -1;
          *(uint *)(cloneResult + 0x14) = *(uint *)(cloneResult + 0x14) & 0xfffffdff;
          Block__insertInstAfter(prevBlock,prevNode,cloneResult);
          IRMix__ctor_10a1c0(node,0xa2,*(undefined4 *)(pass + 8));
          laneIndex7 = 0;
          Block__insertInstAfter(*(undefined4 *)(cloneResult + 0x158),cloneResult,node);
          operandRecord2 = IRInst__getOperandRecord(cloneResult,0);
          cloneDestSelect = *(undefined4 *)(operandRecord2 + 0x10);
          operandRecord2 = IRInst__getOperandRecord(cloneResult,0);
          operandSelectB = *(int *)(operandRecord2 + 0x10);
          operandRecord2 = IRInst__getOperandRecord(operandVReg,0);
          selectBytes = *(undefined4 *)(operandRecord2 + 0x10);
          do {
            operandRecord2 = IRInst__getOperandRecord(cloneResult,0);
            if (*(char *)(laneIndex7 + operandRecord2 + 0x10) != '\x01') {
              *(undefined1 *)((int)&selectBytes + laneIndex7) = 1;
            }
            moreLanes2 = laneIndex7 != 3;
            laneIndex7 = laneIndex7 + 1;
          } while (moreLanes2);
          operandRecord3 = IRInst__getOperandRecord(operandVReg,0);
          laneIndex9 = 0;
          srcDestSelect = *(undefined4 *)(operandRecord3 + 0x10);
          lanesLeft3 = 4;
          do {
            if (*(char *)((int)&srcDestSelect + laneIndex9) != '\x01') {
              *(char *)((int)&operandSelectB + laneIndex9) = *(char *)((int)&srcDestSelect + laneIndex9);
            }
            laneIndex9 = laneIndex9 + 1;
            lanesLeft3 = lanesLeft3 + -1;
          } while (lanesLeft3 != 0);
          node[0x27] = operandSelectB;
          node[0x25] = node[0x53];
          node[0x26] = 0x36;
          IRInst__restoreCounters(node,&savedCounters[0]);
          node[0x21] = 2;
          IRInst__setOperandSource(node,1,cloneResult,0,*(undefined4 *)(pass + 8));
          WriteMask__fromSelectWord(&destWriteMask1,cloneDestSelect);
          SelectWord__maskUnused(&maskedSelect1,0x10203,destWriteMask1);
          operandRecord = IRInst__getOperandRecord(node,1);
          *(undefined4 *)(operandRecord + 0x10) = maskedSelect1;
          sourceDef = IRInst__getOperandSource(operandVReg,1);
          IRInst__setOperandSource(node,2,sourceDef,0,*(undefined4 *)(pass + 8));
          operandRecord = IRInst__getOperandRecord(operandVReg,1);
          mixSrc2Select = *(undefined4 *)(operandRecord + 0x10);
          WriteMask__fromSelectWord(&destWriteMask2,selectBytes);
          SelectWord__maskUnused(maskedSelect2,mixSrc2Select,destWriteMask2);
          operandRecord = IRInst__getOperandRecord(node,2);
          *(undefined4 *)(operandRecord + 0x10) = maskedSelect2[0];
          IRInst__dropCounterAndDeleteIfUnused(operandVReg,*(undefined4 *)(pass + 8));
          ((int (*)())Inst__foldProducerIntoConsumer)(consumer,consumerSrcIndex,node,pass,&foldStatus);
          return 1;
        }
      }
    }
    else {
      noLaneOverlap = true;
      laneIndex = 0;
      operandVReg = (int *)IRInst__getOperandSource(node,node[0x21]);
      do {
        destRecord = IRInst__getOperandRecord(node,0);
        if (((*(char *)(laneIndex + destRecord + 0x10) == '\x01') &&
            (destRecord = IRInst__getOperandRecord(operandVReg,0), *(char *)(laneIndex + destRecord + 0x10) == '\x01')) &&
           ((operandVReg[5] & 0x200U) != 0)) {
          noLaneOverlap = false;
        }
        moreLanes = laneIndex != 3;
        laneIndex = laneIndex + 1;
      } while (moreLanes);
      if (noLaneOverlap) {
        passArgCopy = pass;
        availableResult = IRInst__canFoldConstantSource(node,1,node,pass);
        if (availableResult == 0) {
          checkResult2 = (**(code **)(*operandVReg + 100))(operandVReg);
          if (checkResult2 == 0) {
            return 0;
          }
          zeroWord = operandVReg[5] & 0x200;
          if (zeroWord != 0) {
            return 0;
          }
          checkResult3 = IRInst__canFoldConstantSource(operandVReg,1,operandVReg,pass);
          if (checkResult3 == 0) {
            return 0;
          }
          *(int *)(pass + 0x228) = *(int *)(pass + 0x228) + 1;
          savedCounters[0] = zeroWord;
          savedCounters[1] = zeroWord;
          savedCounters[2] = zeroWord;
          IRInst__saveCounters(node,&savedCounters[0],0xffffffff);
          sourceDef = IRInst__getOperandSource(node,1);
          operandRecord = IRInst__getOperandRecord(node,0);
          operandSelect = *(int *)(operandRecord + 0x10);
          operandRecord2 = IRInst__getOperandRecord(operandVReg,1);
          laneIndex2 = 0;
          selectBytes = *(undefined4 *)(operandRecord2 + 0x10);
          lanesLeft = 4;
          do {
            if (*(char *)((int)&operandSelect + laneIndex2) != '\x01') {
              *(undefined1 *)((int)&selectBytes + laneIndex2) = 4;
            }
            laneIndex2 = laneIndex2 + 1;
            lanesLeft = lanesLeft + -1;
          } while (lanesLeft != 0);
          operandRecord2 = IRInst__getOperandRecord(operandVReg,0);
          laneIndex3 = 0;
          operandSelectD = *(undefined4 *)(operandRecord2 + 0x10);
          lanesLeft2 = 4;
          do {
            if (*(char *)((int)&operandSelectD + laneIndex3) != '\x01') {
              *(char *)((int)&operandSelect + laneIndex3) = *(char *)((int)&operandSelectD + laneIndex3);
            }
            laneIndex3 = laneIndex3 + 1;
            lanesLeft2 = lanesLeft2 + -1;
          } while (lanesLeft2 != 0);
          operandRecord = IRInst__getOperandRecord(node,1);
          prevNode2 = node[1];
          nodeSrc1Select = *(undefined4 *)(operandRecord + 0x10);
          DList__unlink(node);
          IRMix__ctor_10a1c0(node,0xa2,*(undefined4 *)(pass + 8));
          IRInst__restoreCounters(node,&savedCounters[0]);
          node[0x26] = 0x36;
          node[0x25] = node[0x53];
          node[0x27] = operandSelect;
          node[0x21] = 2;
          IRInst__setOperandSource(node,1,sourceDef,0,*(undefined4 *)(pass + 8));
          operandRecord = IRInst__getOperandRecord(node,1);
          *(undefined4 *)(operandRecord + 0x10) = nodeSrc1Select;
          sourceDef = IRInst__getOperandSource(operandVReg,1);
          IRInst__setOperandSource(node,2,sourceDef,0,*(undefined4 *)(pass + 8));
          src2Select = selectBytes;
          operandRecord = IRInst__getOperandRecord(node,2);
          *(undefined4 *)(operandRecord + 0x10) = src2Select;
          Block__insertInstAfter(*(undefined4 *)(prevNode2 + 0x158),prevNode2,node);
          IRInst__dropCounterAndDeleteIfUnused(operandVReg,*(undefined4 *)(pass + 8));
        }
        else {
          *(int *)(pass + 0x228) = *(int *)(pass + 0x228) + 1;
          savedCounters[2] = 0;
          savedCounters[0] = 0;
          savedCounters[1] = 0;
          IRInst__saveCounters(node,&savedCounters[0],0xffffffff);
          sourceDef = IRInst__getOperandSource(node,1);
          operandRecord2 = IRInst__getOperandRecord(node,0);
          operandSelectB = *(int *)(operandRecord2 + 0x10);
          operandRecord3 = IRInst__getOperandRecord(operandVReg,0);
          laneIndex4 = 0;
          operandSelectC = *(undefined4 *)(operandRecord3 + 0x10);
          lanesLeft4 = 4;
          do {
            if (*(char *)((int)&operandSelectC + laneIndex4) != '\x01') {
              *(char *)((int)&operandSelectB + laneIndex4) = *(char *)((int)&operandSelectC + laneIndex4);
            }
            laneIndex4 = laneIndex4 + 1;
            lanesLeft4 = lanesLeft4 + -1;
          } while (lanesLeft4 != 0);
          laneIndex5 = 0;
          selectBytes = 0x10203;
          do {
            operandRecord3 = IRInst__getOperandRecord(node,0);
            if (*(char *)(laneIndex5 + operandRecord3 + 0x10) != '\x01') {
              *(undefined1 *)((int)&selectBytes + laneIndex5) = 4;
            }
            moreLanes2 = laneIndex5 != 3;
            laneIndex5 = laneIndex5 + 1;
          } while (moreLanes2);
          laneIndex6 = 0;
          lanesLeft5 = 4;
          do {
            if (*(char *)((int)&operandSelectB + laneIndex6) == '\x01') {
              *(undefined1 *)((int)&selectBytes + laneIndex6) = 4;
            }
            laneIndex6 = laneIndex6 + 1;
            lanesLeft5 = lanesLeft5 + -1;
          } while (lanesLeft5 != 0);
          operandRecord2 = IRInst__getOperandRecord(node,1);
          operandSelect = *(int *)(operandRecord2 + 0x10);
          prevNode3 = node[1];
          DList__unlink(node);
          compilerArg = *(undefined4 *)(pass + 8);
          IRMix__ctor_10a1c0(node,0xa2,compilerArg);
          IRInst__restoreCounters(node,&savedCounters[0]);
          node[0x26] = 0x36;
          node[0x25] = node[0x53];
          node[0x27] = operandSelectB;
          isMixResult = (**(code **)(*operandVReg + 0x60))(operandVReg,a1,compilerArg,passArgCopy,staleArg7,staleArg8,operandSelectB);
          if (isMixResult == 0) {
            node[0x21] = 2;
            IRInst__setOperandSource(node,1,operandVReg,0,*(undefined4 *)(pass + 8));
            src1Select = selectBytes;
            operandRecord = IRInst__getOperandRecord(node,1);
            *(undefined4 *)(operandRecord + 0x10) = src1Select;
            IRInst__setOperandSource(node,2,sourceDef,0,*(undefined4 *)(pass + 8));
            src2SelectOut = operandSelect;
            operandRecord3 = IRInst__getOperandRecord(node,2);
            *(int *)(operandRecord3 + 0x10) = src2SelectOut;
          }
          else {
            node[0x21] = operandVReg[0x21] + 1;
            if (0 < operandVReg[0x21]) {
              srcIndex = 1;
              do {
                sourceDef3 = IRInst__getOperandSource(operandVReg,srcIndex);
                IRInst__setOperandSource(node,srcIndex,sourceDef3,0,*(undefined4 *)(pass + 8));
                operandRecord3 = IRInst__getOperandRecord(operandVReg,srcIndex);
                srcSelect = *(int *)(operandRecord3 + 0x10);
                if (srcIndex == 0) {
                  node[0x27] = srcSelect;
                }
                else {
                  operandRecord4 = IRInst__getOperandRecord(node,srcIndex);
                  *(int *)(operandRecord4 + 0x10) = srcSelect;
                }
                srcIndex = srcIndex + 1;
              } while (srcIndex <= operandVReg[0x21]);
            }
            operandVReg[0x58] = operandVReg[0x58] + -1;
            sourceDef2 = IRInst__getOperandSource(operandVReg,1);
            if (*(int *)(pass + 0x478) < *(int *)(sourceDef2 + 0x160)) {
              *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + 1;
            }
            else {
              *(int *)(sourceDef2 + 0x160) = *(int *)(pass + 0x478) + 1;
            }
            srcCount = node[0x21];
            laneIndex8 = 0;
            do {
              if ((*(char *)((int)&operandSelect + laneIndex8) != '\x04') && (0 < srcCount)) {
                clearIndex = 1;
                do {
                  nextIndex = clearIndex + 1;
                  (**(code **)(*node + 0x88))(node,clearIndex,laneIndex8,4);
                  srcCount = node[0x21];
                  clearIndex = nextIndex;
                } while (nextIndex <= srcCount);
              }
              moreLanes2 = laneIndex8 != 3;
              laneIndex8 = laneIndex8 + 1;
            } while (moreLanes2);
            IRInst__setOperandSource(node,srcCount,sourceDef,0,*(undefined4 *)(pass + 8));
            srcSelectOut = operandSelect;
            if (node[0x21] == 0) {
              node[0x27] = operandSelect;
            }
            else {
              operandRecord3 = IRInst__getOperandRecord(node,node[0x21]);
              *(int *)(operandRecord3 + 0x10) = srcSelectOut;
            }
          }
          Block__insertInstAfter(*(undefined4 *)(prevNode3 + 0x158),prevNode3,node);
          IRInst__deleteIfUnused(operandVReg,*(undefined4 *)(pass + 8),0);
          isMovResult = (**(code **)(*operandVReg + 100))(operandVReg);
          if (isMovResult == 0) {
            return 1;
          }
        }
        ((int (*)())Inst__foldProducerIntoConsumer)(consumer,consumerSrcIndex,node,pass,&foldStatus);
        return 1;
      }
    }
  }
  return 0;
}

/* Inst__insertMovForExtraSource_0015f44c @ 0x15f44c (2576 bytes) */
int Inst__insertMovForExtraSource_0015f44c(inst, operandIndex7, node, pass)
  int inst;
  undefined4 operandIndex7;
  int *node;
  int pass;
{
  int operandRecord7;
  int operandCount;
  uint loopIndexG;
  int countdownC;
  int loopIndexD;
  int countdownB;
  int loopIndexB;
  int loopIndex;
  int countdown;
  bool moreComponentsC;
  bool moreComponents;
  undefined4 block2;
  undefined4 compilerCtx2;
  undefined4 inst1;
  undefined4 compilerCtx;
  undefined4 block;
  int operandIndex6;
  int operandIndex5;
  int operandIndex4;
  int operandIndex3;
  int operandIndex2;
  int operandIndex;
  int cloneResult;
  undefined4 sourceDef3;
  int operandRecord4;
  int sourceDef;
  int sourceDef4;
  int operandRecord3;
  int operandRecord5;
  int operandRecord6;
  int sourceDef2;
  int operandRecord2;
  int *operandVReg;
  bool hasNonConstSource;
  bool producerUnused;
  bool noOneLanes;
  bool moreComponentsB;
  bool hasZeroLanes;
  byte constSelectByte;
  float constantValue;
  int nodeOpcode;
  int hasNoUsesResult;
  int producerRefCount;
  int lastOperandSource;
  int passStamp;
  int vcall60Result;
  int *selectByteCursor;
  int *nodeLaneCursor;
  int *newInstLaneCursor;
  int *newConstInst;
  int copiedSelectWord;
  int firstSplatLane;
  int operandRecord;
  int operandSourceScan;
  int compatResult;
  int flagResult;
  int vcall60ResultB;
  int newInstOperandCount;
  int newMovInst;
  undefined4 operandSelectD;
  undefined4 staleArg8;
  undefined4 zeroArgB;
  uint nonConstLanes;
  uint slotIdx;
  undefined4 restoredSelectWord;
  undefined4 producerDestSelectCopy;
  undefined4 zeroArg;
  int loopIndexC;
  int *producer;
  int secondSplatLane;
  int loopIndexE;
  uint loopIndexF;
  uint nodeSrcModifierBits;
  uint slotBits;
  double selectConstant;
  /* the stock frame slots of this function as ONE object (#323), members at their stock offsets (struct offset = stock distance below the caller r1 + 200; base -200); size, alignment and place as the link step's ghidra_frame array. The names below are views of the object (rewrites.mirror_frame writes the same expressions): */
  struct {
    undefined4 producerDestSelectSlot;   /* -0xc8 */
    undefined4 copyPropagateOutSlot;   /* -0xc4 */
    undefined4 operandSelectCSlot;   /* -0xc0 */
    undefined4 nodeDestSelectSlot;   /* -0xbc */
    int operandSelectBSlot;   /* -0xb8 */
    undefined4 operandSelectSlot;   /* -0xb4 */
    undefined4 lastOperandRecordBufSlot;   /* -0xb0 */
    int lastOperandSourceSaveSlot;   /* -0xac */
    undefined4 counterSaveWord2Slot;   /* -0xa8 */
    undefined1 pad_24 [4];
    int foldInfoSlot [5];   /* -0xa0 */
    undefined4 *nodeDestSelectPtrSlot;   /* -0x8c */
    undefined4 *producerDestSelectPtrSlot;   /* -0x88 */
    undefined4 *nodeDestSelectPtrBSlot;   /* -0x84 */
    undefined4 *producerDestSelectPtrBSlot;   /* -0x80 */
    undefined4 *nodeDestSelectPtrCSlot;   /* -0x7c */
    undefined1 pad_50 [8];
    undefined4 constBitsSlot;   /* -0x70 */
    undefined1 tail_pad [68];
  } fr __attribute__((aligned(8)));
  #define producerDestSelect (*((unsigned int *)((char *)&fr + 0)))
  #define copyPropagateOut (*((unsigned int *)((char *)&fr + 4)))
  #define operandSelectC (*((unsigned int *)((char *)&fr + 8)))
  #define nodeDestSelect (*((unsigned int *)((char *)&fr + 12)))
  #define operandSelectB (*((int *)((char *)&fr + 16)))
  #define operandSelect (*((unsigned int *)((char *)&fr + 20)))
  #define lastOperandRecordBuf (*((unsigned int *)((char *)&fr + 24)))
  #define lastOperandSourceSave (*((int *)((char *)&fr + 28)))
  #define counterSaveWord2 (*((unsigned int *)((char *)&fr + 32)))
  #define foldInfo ((int *)((char *)&fr + 40))
  #define nodeDestSelectPtr (*((undefined4 * *)((char *)&fr + 60)))
  #define producerDestSelectPtr (*((undefined4 * *)((char *)&fr + 64)))
  #define nodeDestSelectPtrB (*((undefined4 * *)((char *)&fr + 68)))
  #define producerDestSelectPtrB (*((undefined4 * *)((char *)&fr + 72)))
  #define nodeDestSelectPtrC (*((undefined4 * *)((char *)&fr + 76)))
  #define constBits (*((unsigned int *)((char *)&fr + 88)))
  
  producer = (int *)0x0;
  if ((node[5] & 0x200U) != 0) {
    producer = (int *)IRInst__getOperandSource(node,node[0x21]);
  }
  compilerCtx2 = *(undefined4 *)(pass + 8);
  if ((producer == (int *)0x0) || (vcall60Result = (**(code **)(*producer + 0x60))(producer), vcall60Result == 0)) {
    if ((inst != 0) &&
       (((node != (int *)0x0 && (*(int *)(*(int *)(inst + 0x88) + 8) == 0x8e)) &&
        (vcall60Result = (**(code **)(*node + 0x60))(node), vcall60Result != 0)))) {
      newMovInst = IRMov__new_1084b8(0x31,*(undefined4 *)(pass + 8));
      passStamp = *(int *)(pass + 0x478);
      *(undefined4 *)(newMovInst + 0x98) = 0;
      *(int *)(newMovInst + 0x160) = passStamp + 1;
      *(undefined4 *)(newMovInst + 0x94) = *(undefined4 *)(newMovInst + 0x14c);
      IRInst__setOperandSource(newMovInst,1,node,0,*(undefined4 *)(pass + 8));
      operandRecord3 = IRInst__getOperandRecord(node,0);
      *(undefined4 *)(newMovInst + 0x9c) = *(undefined4 *)(operandRecord3 + 0x10);
      IRInst__maskUnusedLanesOfOperand(newMovInst,1,pass);
      Block__insertInstAfter(node[0x56],node,newMovInst);
      *(uint *)(newMovInst + 0x14) = *(uint *)(newMovInst + 0x14) | 0x80000000;
      IRInst__setOperandSource(inst,operandIndex7,newMovInst,0,*(undefined4 *)(pass + 8));
      return 0;
    }
    return 0;
  }
  operandRecord3 = IRInst__getOperandRecord(node,node[0x21]);
  inst1 = *(undefined4 *)(operandRecord3 + 0x10);
  operandRecord3 = IRInst__getOperandRecord(producer,0);
  producerDestSelect = *(undefined4 *)(operandRecord3 + 0x10);
  if (0 < node[0x21]) {
    operandIndex5 = 1;
    do {
      operandSourceScan = IRInst__getOperandSource(node,operandIndex5);
      if ((*(int *)(operandSourceScan + 0x98) != 0x33) ||
         (operandSourceScan = IRInst__getOperandSource(node,operandIndex5), *(int *)(operandSourceScan + 300) == 3)) {
        hasNonConstSource = true;
        goto setNodeOpcode;
      }
      operandIndex5 = operandIndex5 + 1;
    } while (operandIndex5 <= node[0x21]);
  }
  hasNonConstSource = false;
setNodeOpcode:
  nodeOpcode = *(int *)(node[0x22] + 8);
  if (!hasNonConstSource) goto setCompilerCtx;
  operandVReg = (int *)IRInst__getOperandSource(producer,1);
  if (((operandVReg[0x20] == 0) || (flagResult = RegKind__flagBit0(operandVReg[0x26]), flagResult == 0)) ||
     (((operandVReg[5] & 2U) != 0 || (flagResult = (**(code **)(*operandVReg + 0x50))(operandVReg), flagResult != 0)))) {
    operandRecord2 = IRInst__getOperandRecord(producer,1);
    operandSelectD = *(undefined4 *)(operandRecord2 + 0x10);
    operandRecord2 = IRInst__getOperandRecord(node,0);
    compatResult = SelectWord__writtenLanesCoverRead(operandSelectD,*(undefined4 *)(operandRecord2 + 0x10));
    if (compatResult != 0) goto checkNodeOpcode;
  }
  else {
checkNodeOpcode:
    if (nodeOpcode - 0x12U < 3) {
      operandCount = (**(code **)(*producer + 0x14))(producer);
      foldInfo[1] = 0;
      lastOperandRecordBuf = 0;
      lastOperandSourceSave = 0;
      if (operandCount < 1) {
        foldInfo[2] = 0;
        foldInfo[4] = 0;
        foldInfo[3] = 0;
        goto setSlotIdx;
      }
      operandIndex2 = 1;
      foldInfo[4] = 0;
      nonConstLanes = 0;
      foldInfo[3] = 0;
      do {
        sourceDef = IRInst__getOperandSource(producer,operandIndex2);
        if (*(int *)(sourceDef + 0x98) == 0x33) {
          operandRecord7 = IRInst__getOperandRecord(producer,operandIndex2);
          loopIndexG = 0;
          nodeDestSelect = *(undefined4 *)(operandRecord7 + 0x10);
          do {
            constSelectByte = *(byte *)((int)&nodeDestSelect + loopIndexG);
            if ((constSelectByte != 4) &&
               (operandRecord7 = IRInst__getOperandRecord(node,0), *(char *)(loopIndexG + operandRecord7 + 0x10) == '\x01')) {
              constantValue = *(float *)((uint)constSelectByte * 0x18 + sourceDef + 0x20);
              constBits = 0;
              if (constantValue == 0.0) {
                foldInfo[3] = foldInfo[3] | 1 << (loopIndexG & 0x3f);
              }
              else {
                constBits = 0x3f800000;
                if (constantValue == 1.0) {
                  foldInfo[4] = foldInfo[4] | 1 << (loopIndexG & 0x3f);
                }
                else {
                  nonConstLanes = nonConstLanes | 1 << (loopIndexG & 0x3f);
                }
              }
            }
            moreComponents = loopIndexG != 3;
            loopIndexG = loopIndexG + 1;
          } while (moreComponents);
        }
        else {
          IRInst__readLastOperand(node,&lastOperandRecordBuf);
          lastOperandSourceSave = sourceDef;
        }
        operandIndex2 = operandIndex2 + 1;
      } while (operandIndex2 <= operandCount);
      foldInfo[2] = 0;
      if ((foldInfo[4] != 0) &&
         ((1 < nodeOpcode - 0x13U || (foldInfo[2] = 6, (node[0x2e] & 1U) != (node[0x34] & 1U))))) {
        if (nodeOpcode == 0x12) {
          foldInfo[2] = 2;
          if ((node[0x34] & 1U) != 0) {
            nodeSrcModifierBits = node[0x2e];
            foldInfo[2] = 4;
            goto joined_r0x0015f784;
          }
        }
        else {
          if (nodeOpcode == 0x14) {
            nodeSrcModifierBits = node[0x3a];
            foldInfo[2] = 1;
joined_r0x0015f784:
            if ((nodeSrcModifierBits & 1) == 0) goto checkNonConstLanes;
          }
          foldInfo[2] = -1;
        }
      }
checkNonConstLanes:
      if ((nonConstLanes == 0) && (-1 < foldInfo[2])) {
setSlotIdx:
        slotIdx = 2;
        noOneLanes = foldInfo[4] == 0;
        operandRecord2 = IRInst__getOperandRecord(node,0);
        nodeDestSelectPtr = &nodeDestSelect;
        producerDestSelectPtr = &producerDestSelect;
        nodeDestSelect = *(undefined4 *)(operandRecord2 + 0x10);
        nodeDestSelectPtrB = nodeDestSelectPtr;
        producerDestSelectPtrB = producerDestSelectPtr;
        nodeDestSelectPtrC = nodeDestSelectPtr;
        do {
          operandIndex3 = 3 - slotIdx;
          operandCount = (**(code **)(*node + 0x14))(node);
          if (operandCount < operandIndex3) {
            IRInst__setOperandSource(node,node[0x21],0,0,compilerCtx2);
            node[0x21] = node[0x21] + -1;
            node[5] = node[5] & 0xfffffdff;
            if (lastOperandSourceSave != 0) {
              operandRecord3 = IRInst__getOperandRecord(node,0);
              loopIndexB = 0;
              selectByteCursor = foldInfo;
              operandSelectB = *(int *)(operandRecord3 + 0x10);
              countdown = 4;
              do {
                if (*(char *)((int)&operandSelectB + loopIndexB) != '\x01') {
                  *(undefined1 *)selectByteCursor = 4;
                }
                loopIndexB = loopIndexB + 1;
                selectByteCursor = (int *)((int)selectByteCursor + 1);
                countdown = countdown + -1;
              } while (countdown != 0);
              if (foldInfo[0] != 0x4040404) {
                IRInst__setLastOperandFromRecord(node,&lastOperandRecordBuf,0,compilerCtx2);
                if (*(int *)(pass + 0x478) < *(int *)(lastOperandSourceSave + 0x160)) {
                  *(int *)(lastOperandSourceSave + 0x160) = *(int *)(lastOperandSourceSave + 0x160) + 1;
                }
                else {
                  *(int *)(lastOperandSourceSave + 0x160) = *(int *)(pass + 0x478) + 1;
                }
              }
            }
            (**(code **)(*node + 0x14))(node);
            IRInst__dropCounterAndDeleteIfUnused(producer,compilerCtx2);
            return 1;
          }
          inst1 = IRInst__getOperandSource(node,operandIndex3);
          if ((noOneLanes) || ((foldInfo[3] == 0 && (nodeOpcode == 0x13)))) {
            slotBits = foldInfo[2] >> (slotIdx & 0x3f);
            if ((slotBits & 1) == 0) goto setNewInstOperandCount;
            newInstOperandCount = 2;
            selectConstant = 1.0;
          }
          else {
            slotBits = foldInfo[2] >> (slotIdx & 0x3f);
            if ((slotBits & 1) == 0) {
setNewInstOperandCount:
              newInstOperandCount = 2;
              selectConstant = 0.0;
            }
            else {
              newInstOperandCount = 3;
              selectConstant = 1.0;
            }
          }
          hasZeroLanes = foldInfo[3] != 0;
          loopIndexD = 0;
          newConstInst = (int *)((int (*)())IRInst__createWithConstantOperands)(newInstOperandCount,0x1010101,inst1,pass,compilerCtx2,selectConstant);
          operandRecord4 = IRInst__getOperandRecord(node,operandIndex3);
          operandSelectB = *(int *)(operandRecord4 + 0x10);
          newInstLaneCursor = newConstInst;
          do {
            if (*(char *)((int)&operandSelectB + loopIndexD) != '\x04') {
              (**(code **)(*newConstInst + 0x88))(newConstInst,1,loopIndexD,*(undefined1 *)((int)&operandSelectB + loopIndexD));
              *(undefined1 *)(newInstLaneCursor + 0x27) = 0;
              (**(code **)(*node + 0x88))(node,operandIndex3,loopIndexD,loopIndexD);
            }
            moreComponentsB = loopIndexD != 3;
            newInstLaneCursor = (int *)((int)newInstLaneCursor + 1);
            loopIndexD = loopIndexD + 1;
          } while (moreComponentsB);
          firstSplatLane = -1;
          secondSplatLane = -1;
          loopIndexE = 0;
          newInstLaneCursor = newConstInst;
          do {
            operandRecord = IRInst__getOperandRecord(newConstInst,1);
            if ((*(char *)(loopIndexE + operandRecord + 0x10) == '\x04') &&
               (*(char *)(loopIndexE + (int)nodeDestSelectPtr) == '\x01')) {
              if ((newInstOperandCount == 3) || (selectConstant == 1.0)) {
                if (firstSplatLane < 0) {
                  (**(code **)(*newConstInst + 0x88))(newConstInst,2,loopIndexE,loopIndexE);
                  *(undefined1 *)(newInstLaneCursor + 0x27) = 0;
                  firstSplatLane = loopIndexE;
                  goto setMoreComponentsB;
                }
                if (newInstOperandCount != 3) goto checkSelectConstant;
              }
              else {
checkSelectConstant:
                if (selectConstant != 0.0) break;
              }
              if (-1 < secondSplatLane) break;
              (**(code **)(*newConstInst + 0x88))(newConstInst,newInstOperandCount,loopIndexE,loopIndexE);
              *(undefined1 *)(newInstLaneCursor + 0x27) = 0;
              secondSplatLane = loopIndexE;
            }
setMoreComponentsB:
            moreComponentsB = loopIndexE != 3;
            newInstLaneCursor = (int *)((int)newInstLaneCursor + 1);
            loopIndexE = loopIndexE + 1;
          } while (moreComponentsB);
          if (!noOneLanes) {
            loopIndexF = 0;
            nodeLaneCursor = node;
            do {
              if ((((foldInfo[4] >> (loopIndexF & 0x3f) & 1U) != 0) &&
                  (*(char *)(loopIndexF + (int)producerDestSelectPtr) != '\x01')) &&
                 (*(char *)(loopIndexF + (int)nodeDestSelectPtrB) == '\x01')) {
                if ((slotBits & 1) == 0) {
                  (**(code **)(*node + 0x88))(node,operandIndex3,loopIndexF,secondSplatLane);
                }
                else {
                  (**(code **)(*node + 0x88))(node,operandIndex3,loopIndexF,firstSplatLane);
                }
                *(undefined1 *)(nodeLaneCursor + 0x27) = 0;
              }
              moreComponentsB = loopIndexF != 3;
              nodeLaneCursor = (int *)((int)nodeLaneCursor + 1);
              loopIndexF = loopIndexF + 1;
            } while (moreComponentsB);
          }
          if (hasZeroLanes) {
            loopIndexG = 0;
            nodeLaneCursor = node;
            do {
              if ((((foldInfo[3] >> (loopIndexG & 0x3f) & 1U) != 0) &&
                  (*(char *)(loopIndexG + (int)producerDestSelectPtrB) != '\x01')) &&
                 (*(char *)(loopIndexG + (int)nodeDestSelectPtrC) == '\x01')) {
                (**(code **)(*node + 0x88))(node,operandIndex3,loopIndexG,secondSplatLane);
                *(undefined1 *)(nodeLaneCursor + 0x27) = 0;
              }
              moreComponentsC = loopIndexG != 3;
              nodeLaneCursor = (int *)((int)nodeLaneCursor + 1);
              loopIndexG = loopIndexG + 1;
            } while (moreComponentsC);
          }
          operandVReg = (int *)IRInst__getOperandSource(newConstInst,1);
          vcall60ResultB = (**(code **)(*operandVReg + 0x60))(operandVReg);
          if (vcall60ResultB != 0) {
            inst1 = IRInst__getOperandSource(newConstInst,1);
            IRInst__foldConstantSourcesIntoClone(inst1,newConstInst,compilerCtx2);
          }
          slotIdx = slotIdx - 1;
          Block__insertInstBefore(node[0x56],node,newConstInst);
          IRInst__setOperandSource(node,operandIndex3,newConstInst,0,compilerCtx2);
        } while( true );
      }
    }
  }
  if ((producer[0x26] != 0x33) ||
     (lastOperandSource = IRInst__getOperandSource(node,node[0x21]), *(int *)(lastOperandSource + 300) == 3)) {
    newMovInst = IRMov__new_1084b8(0x31,*(undefined4 *)(pass + 8));
    passStamp = *(int *)(pass + 0x478);
    *(undefined4 *)(newMovInst + 0x98) = 0;
    *(int *)(newMovInst + 0x160) = passStamp + 1;
    *(undefined4 *)(newMovInst + 0x94) = *(undefined4 *)(newMovInst + 0x14c);
    IRInst__setOperandSource(newMovInst,1,producer,0,*(undefined4 *)(pass + 8));
    sourceDef3 = IRInst__getOperandSource(node,node[0x21]);
    operandRecord3 = IRInst__getOperandRecord(sourceDef3,0);
    *(undefined4 *)(newMovInst + 0x9c) = *(undefined4 *)(operandRecord3 + 0x10);
    IRInst__maskUnusedLanesOfOperand(newMovInst,1,pass);
    operandIndex6 = node[0x21];
    *(uint *)(newMovInst + 0x14) = *(uint *)(newMovInst + 0x14) | 0x80000000;
    sourceDef4 = IRInst__getOperandSource(node,operandIndex6);
    block = *(undefined4 *)(sourceDef4 + 0x158);
    sourceDef3 = IRInst__getOperandSource(node,node[0x21]);
    Block__insertInstAfter(block,sourceDef3,newMovInst);
    IRInst__setExtraOperandSource(node,newMovInst,0,*(undefined4 *)(pass + 8));
    operandRecord3 = IRInst__getOperandRecord(node,node[0x21]);
    *(undefined4 *)(operandRecord3 + 0x10) = inst1;
    return 1;
  }
setCompilerCtx:
  compilerCtx = *(undefined4 *)(pass + 8);
  zeroArg = 0;
  zeroArgB = 0;
  IRInst__setOperandSource(node,node[0x21],0,0,compilerCtx);
  producerRefCount = producer[0x58];
  node[0x21] = node[0x21] + -1;
  node[5] = node[5] & 0xfffffdff;
  producer[0x58] = producerRefCount + -1;
  hasNoUsesResult = IRInst__hasNoUses(producer,pass);
  producerUnused = hasNoUsesResult != 0;
  if (producerUnused) {
    (**(code **)(*producer + 0xc))(producer,0,*(undefined4 *)(pass + 8));
  }
  counterSaveWord2 = 0;
  lastOperandRecordBuf = 0;
  lastOperandSourceSave = 0;
  IRInst__saveCounters(node,&lastOperandRecordBuf,0xffffffff);
  cloneResult = IRInst__clone(node,*(undefined4 *)(pass + 8),0);
  Block__insertInstAfter(*(undefined4 *)(node[1] + 0x158),node[1],cloneResult);
  *(int *)(cloneResult + 0x160) = *(int *)(pass + 0x478) + 1;
  *(undefined4 *)(cloneResult + 0x94) = *(undefined4 *)(cloneResult + 0x14c);
  IRMix__ctor_10a1c0(node,0xa2,*(undefined4 *)(pass + 8));
  block2 = *(undefined4 *)(cloneResult + 0x158);
  node[0x21] = producer[0x21] + 1;
  Block__insertInstAfter(block2,cloneResult,node);
  operandRecord2 = IRInst__getOperandRecord(cloneResult,0);
  operandSelectB = *(int *)(operandRecord2 + 0x10);
  operandRecord2 = IRInst__getOperandRecord(producer,0);
  loopIndexC = 0;
  operandSelectC = *(undefined4 *)(operandRecord2 + 0x10);
  countdownB = 4;
  do {
    if (*(char *)((int)&operandSelectC + loopIndexC) != '\x01') {
      *(char *)((int)&operandSelectB + loopIndexC) = *(char *)((int)&operandSelectC + loopIndexC);
    }
    loopIndexC = loopIndexC + 1;
    countdownB = countdownB + -1;
  } while (countdownB != 0);
  sourceDef2 = IRInst__getOperandSource(producer,1);
  if (*(int *)(sourceDef2 + 0x98) == 0) {
    IRInst__setExtraOperandSource(cloneResult,sourceDef2,0,*(undefined4 *)(pass + 8));
    if (!producerUnused) {
      if (*(int *)(pass + 0x478) < *(int *)(sourceDef2 + 0x160)) {
        *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + 1;
      }
      else {
        *(int *)(sourceDef2 + 0x160) = *(int *)(pass + 0x478) + 1;
      }
    }
    node[0x21] = node[0x21] + -1;
    IRInst__setOperandSource(node,1,cloneResult,0,*(undefined4 *)(pass + 8));
    operandRecord2 = IRInst__getOperandRecord(node,1);
    operandIndex4 = 2;
    *(undefined4 *)(operandRecord2 + 0x10) = 0x10203;
  }
  else {
    IRInst__setOperandSource(node,2,cloneResult,0,*(undefined4 *)(pass + 8));
    operandRecord6 = IRInst__getOperandRecord(node,2);
    *(undefined4 *)(operandRecord6 + 0x10) = 0x10203;
    IRInst__setOperandSource(node,1,sourceDef2,0,*(undefined4 *)(pass + 8));
    operandRecord2 = IRInst__getOperandRecord(producer,1);
    producerDestSelectCopy = *(undefined4 *)(operandRecord2 + 0x10);
    operandRecord2 = IRInst__getOperandRecord(node,1);
    operandIndex4 = 3;
    *(undefined4 *)(operandRecord2 + 0x10) = producerDestSelectCopy;
  }
  operandRecord2 = IRInst__getOperandRecord(cloneResult,0);
  operandSelect = *(undefined4 *)(operandRecord2 + 0x10);
  if (1 < producer[0x21]) {
    operandIndex = 2;
    do {
      sourceDef3 = IRInst__getOperandSource(producer,operandIndex);
      IRInst__setOperandSource(node,operandIndex4,sourceDef3,0,*(undefined4 *)(pass + 8));
      if (!producerUnused) {
        sourceDef = IRInst__getOperandSource(producer,operandIndex);
        if (*(int *)(pass + 0x478) < *(int *)(sourceDef + 0x160)) {
          *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
        }
        else {
          *(int *)(sourceDef + 0x160) = *(int *)(pass + 0x478) + 1;
        }
      }
      operandRecord4 = IRInst__getOperandRecord(producer,operandIndex);
      copiedSelectWord = *(int *)(operandRecord4 + 0x10);
      if (operandIndex4 == 0) {
        node[0x27] = copiedSelectWord;
      }
      else {
        operandRecord5 = IRInst__getOperandRecord(node,operandIndex4);
        *(int *)(operandRecord5 + 0x10) = copiedSelectWord;
      }
      operandRecord5 = IRInst__getOperandRecord(producer,operandIndex);
      loopIndex = 0;
      nodeDestSelect = *(undefined4 *)(operandRecord5 + 0x10);
      countdownC = 4;
      do {
        if (*(char *)((int)&operandSelect + loopIndex) != '\x04') {
          *(undefined1 *)((int)&nodeDestSelect + loopIndex) = 4;
        }
        restoredSelectWord = nodeDestSelect;
        loopIndex = loopIndex + 1;
        countdownC = countdownC + -1;
      } while (countdownC != 0);
      operandIndex = operandIndex + 1;
      operandRecord4 = IRInst__getOperandRecord(node,operandIndex4);
      operandIndex4 = operandIndex4 + 1;
      *(undefined4 *)(operandRecord4 + 0x10) = restoredSelectWord;
    } while (operandIndex <= producer[0x21]);
  }
  node[0x27] = operandSelectB;
  node[0x25] = node[0x53];
  node[0x26] = 0x36;
  IRInst__restoreCounters(node,&lastOperandRecordBuf);
  node[0x56] = *(int *)(cloneResult + 0x158);
  copyPropagateOut = 0;
  Inst__tryCopyPropagate(node,pass,&copyPropagateOut);
  ((int (*)())Inst__foldProducerIntoConsumer)(inst,operandIndex7,node,pass,&copyPropagateOut);
  return 1;
}
#undef producerDestSelect
#undef copyPropagateOut
#undef operandSelectC
#undef nodeDestSelect
#undef operandSelectB
#undef operandSelect
#undef lastOperandRecordBuf
#undef lastOperandSourceSave
#undef counterSaveWord2
#undef foldInfo
#undef nodeDestSelectPtr
#undef producerDestSelectPtr
#undef nodeDestSelectPtrB
#undef producerDestSelectPtrB
#undef nodeDestSelectPtrC
#undef constBits

/* Inst__foldProducerIntoConsumer @ 0x160320 (2960 bytes) */
int Inst__foldProducerIntoConsumer(node, operandIndex, inst, pass, changedOut)
  int *node;
  int operandIndex;
  int *inst;
  int pass;
  undefined4 *changedOut;
{
  int vcall50Result;
  int operandKindClassResult;
  int vcall5cResult;
  int vcall28Result;
  int vcall14Result;
  int vcall64Result;
  int vcall60Result;
  int countdownB;
  int loopIndex;
  int countdown;
  int hasSingleUse;
  int isSourceSelectIdentity;
  int flagBit0Result;
  int flagBit7Result;
  undefined4 sourceDef4;
  int *sourceDef;
  int operandRecord3;
  int operandRecord2;
  int sourceDef3;
  int sourceDef2;
  int operandRecord;
  uint selectWordSwapped;
  int predicateResultG;
  int destRegisterArg;
  int passStampF;
  int laneIdxS;
  int predicateResultF;
  int callResult;
  int passStampG;
  int operandVReg2;
  int countdownC;
  undefined4 selectWordMerged;
  int *operandVReg;
  int *laneByteCursorS;
  undefined4 operandSelectD;
  undefined4 operandSelectC;
  uint maskOrSelectA;
  undefined4 composedSelect;
  uint readMaskOrSelectB;
  undefined4 operandSelectB;
  undefined4 readMaskC;
  uint operandSelect;
  undefined1 lastOperandBuf0 [4];
  undefined1 lastOperandBuf1 [4];
  uint writeMaskOutA;
  uint writeMaskOutB;
  uint readMaskOutA;
  undefined4 readMaskOutB;
  
  vcall60Result = (**(code **)(*inst + 0x60))(inst,operandIndex,inst,pass,changedOut);
  if (vcall60Result != 0) {
    inst = (int *)IRInst__getOperandSource(inst,1);
  }
  vcall64Result = (**(code **)(*inst + 100))(inst);
  if (vcall64Result == 0) {
    return 0;
  }
  predicateResultF = RegKind__flagBit0(inst[0x26]);
  if (predicateResultF == 0) {
    return 0;
  }
  if (((((inst[5] & 0x200U) != 0) && (predicateResultF = IRInst__isSourceSelectIdentity(inst,1), predicateResultF != 0)) &&
      (inst[0x48] == 0)) &&
     (((inst[0x49] == 0 && ((inst[0x2e] & 1U) == 0)) && ((inst[0x2e] & 2U) == 0)))) {
    if (((inst[0x20] != 0) && (predicateResultF = RegKind__flagBit0(inst[0x26]), predicateResultF != 0)) &&
       (((inst[5] & 2U) == 0 && (predicateResultF = (**(code **)(*inst + 0x50))(inst), predicateResultF == 0))))
    {
      countdown = 4;
      laneByteCursorS = inst;
      do {
        if ((uint)(*(byte *)(laneByteCursorS + 0x27) - 2) < 2) goto setPredicateResultF;
        laneByteCursorS = (int *)((int)laneByteCursorS + 1);
        countdown = countdown + -1;
      } while (countdown != 0);
    }
    if (*(int *)(pass + 0x17c) < *(int *)(*(int *)(pass + 8) + 0x660)) {
      sourceDef3 = IRInst__getOperandSource(inst,1);
      operandVReg2 = IRInst__getOperandSource(inst,inst[0x21]);
      operandRecord = IRInst__getOperandRecord(inst,0);
      operandSelectC = *(undefined4 *)(operandRecord + 0x10);
      operandRecord3 = IRInst__getOperandRecord(operandVReg2,0);
      laneIdxS = 0;
      operandSelectD = *(undefined4 *)(operandRecord3 + 0x10);
      countdownC = 4;
      do {
        if ((*(char *)((int)&operandSelectC + laneIdxS) != '\x01') &&
           (*(char *)((int)&operandSelectD + laneIdxS) != '\x01')) goto setPredicateResultF;
        laneIdxS = laneIdxS + 1;
        countdownC = countdownC + -1;
      } while (countdownC != 0);
      if (((*(uint *)(operandVReg2 + 0x14) & 0x200) != 0) &&
         (laneIdxS = IRInst__getOperandSource(operandVReg2,*(undefined4 *)(operandVReg2 + 0x84)), sourceDef3 == laneIdxS)) {
        *(int *)(pass + 0x17c) = *(int *)(pass + 0x17c) + 1;
        vcall14Result = (**(code **)(*node + 0x14))(node);
        if ((vcall14Result < operandIndex) &&
           (((node[5] & 0x200U) != 0 &&
            (laneByteCursorS = (int *)IRInst__getOperandSource(node,node[0x21]), inst == laneByteCursorS)))) {
          IRInst__setExtraOperandSource(node,operandVReg2,0,*(undefined4 *)(pass + 8));
          passStampG = *(int *)(pass + 0x478);
          passStampF = *(int *)(operandVReg2 + 0x160);
          if (passStampG < passStampF) {
loopStoreOperandVReg2:
            *(int *)(operandVReg2 + 0x160) = passStampF + 1;
            goto callIRInst_dropCounterAndDeleteIfUnused;
          }
        }
        else {
          IRInst__setOperandSource(node,operandIndex,operandVReg2,0,*(undefined4 *)(pass + 8));
          passStampG = *(int *)(pass + 0x478);
          passStampF = *(int *)(operandVReg2 + 0x160);
          if (passStampG < passStampF) goto loopStoreOperandVReg2;
        }
        *(int *)(operandVReg2 + 0x160) = passStampG + 1;
callIRInst_dropCounterAndDeleteIfUnused:
        IRInst__dropCounterAndDeleteIfUnused(inst,*(undefined4 *)(pass + 8));
        *changedOut = 1;
        return 1;
      }
    }
  }
setPredicateResultF:
  predicateResultF = (**(code **)(*node + 0x14))(node);
  if (operandIndex <= predicateResultF) {
    predicateResultF = (**(code **)(*node + 0x14))(node);
    if (((operandIndex <= predicateResultF) && (inst[0x48] == 0)) && (inst[0x49] == 0)) {
      if (((inst[0x20] != 0) && (predicateResultF = RegKind__flagBit0(inst[0x26]), predicateResultF != 0)) &&
         (((inst[5] & 2U) == 0 && (predicateResultF = (**(code **)(*inst + 0x50))(inst), predicateResultF == 0)))
         ) {
        countdown = 4;
        laneByteCursorS = inst;
        do {
          if ((uint)(*(byte *)(laneByteCursorS + 0x27) - 2) < 2) {
            return 0;
          }
          laneByteCursorS = (int *)((int)laneByteCursorS + 1);
          countdown = countdown + -1;
        } while (countdown != 0);
      }
      IRInst__getOperandRecord(inst,0);
      predicateResultG = IRInst__operandKindClass(inst,0);
      if (((predicateResultG == 0) && (*(int *)(node[0x22] + 8) != 0x8e)) &&
         (predicateResultG = (**(code **)(*node + 0x60))(node), predicateResultG == 0)) {
        vcall28Result = (**(code **)(*node + 0x28))(node);
        if (vcall28Result != 0) {
          sourceDef = (int *)IRInst__getOperandSource(inst,1);
          vcall5cResult = (**(code **)(*sourceDef + 0x5c))(sourceDef);
          if (vcall5cResult != 0) {
            return 0;
          }
        }
        vcall28Result = (**(code **)(*node + 0x28))(node);
        if (vcall28Result != 0) {
          sourceDef2 = IRInst__getOperandSource(inst,1);
          if (sourceDef2 == 0) {
            destRegisterArg = inst[0x2c];
          }
          else {
            sourceDef2 = IRInst__getOperandSource(inst,1);
            destRegisterArg = *(int *)(sourceDef2 + 0x98);
          }
          flagBit7Result = RegKind__flagBit7(destRegisterArg);
          if (flagBit7Result != 0) {
            return 0;
          }
        }
        if (*(int *)(pass + 0x17c) < *(int *)(*(int *)(pass + 8) + 0x660)) {
          sourceDef = (int *)IRInst__getOperandSource(node,operandIndex);
          if (inst == sourceDef) {
            operandRecord = IRInst__getOperandRecord(sourceDef,0);
            WriteMask__fromSelectWord(&writeMaskOutA,*(undefined4 *)(operandRecord + 0x10));
            maskOrSelectA = writeMaskOutA;
          }
          else {
            vcall60Result = (**(code **)(*sourceDef + 0x60))(sourceDef);
            if (vcall60Result == 0) {
              return 0;
            }
            operandVReg = (int *)IRInst__getOperandSource(sourceDef,1);
            if (inst != operandVReg) {
              return 0;
            }
            operandRecord = IRInst__getOperandRecord(sourceDef,0);
            WriteMask__fromSelectWord(&writeMaskOutB,*(undefined4 *)(operandRecord + 0x10));
            maskOrSelectA = writeMaskOutB;
          }
          operandRecord = IRInst__getOperandRecord(inst,1);
          composedSelect = *(undefined4 *)(operandRecord + 0x10);
          if ((inst[5] & 0x200U) == 0) {
            operandRecord = IRInst__getOperandRecord(node,operandIndex);
            SelectWord__readMask(&readMaskOutA,*(undefined4 *)(operandRecord + 0x10));
            readMaskOrSelectB = readMaskOutA;
            if (((maskOrSelectA << 0x18 | (maskOrSelectA >> 8 & 0xff) << 0x10 | (maskOrSelectA >> 0x10 & 0xff) << 8
                 | maskOrSelectA >> 0x18) <
                 (readMaskOutA << 0x18 | (readMaskOutA >> 8 & 0xff) << 0x10 | (readMaskOutA >> 0x10 & 0xff) << 8
                 | readMaskOutA >> 0x18)) && ((node[5] & 2U) != 0)) {
              operandRecord = IRInst__getOperandRecord(inst,0);
              node[0x27] = *(int *)(operandRecord + 0x10);
            }
          }
          else {
            sourceDef = (int *)IRInst__getOperandSource(inst,inst[0x21]);
            operandVReg = (int *)IRInst__getOperandSource(inst,1);
            if (((sourceDef == operandVReg) && ((inst[0x2e] & 2U) == 0)) && ((inst[0x2e] & 1U) == 0))
            {
              loopIndex = 0;
              countdownB = 4;
              do {
                if (*(char *)((int)&maskOrSelectA + loopIndex) == '\0') {
                  *(undefined1 *)((int)&composedSelect + loopIndex) =
                       *(undefined1 *)((int)&laneByteTable_001b004c + loopIndex);
                }
                loopIndex = loopIndex + 1;
                countdownB = countdownB + -1;
              } while (countdownB != 0);
            }
            else {
              vcall64Result = (**(code **)(*sourceDef + 100))(sourceDef);
              if (vcall64Result == 0) {
                return 0;
              }
              sourceDef2 = IRInst__getOperandSource(inst,1);
              sourceDef3 = IRInst__getOperandSource(sourceDef,1);
              if (sourceDef2 != sourceDef3) {
                return 0;
              }
              if (((uint)inst[0x2e] >> 1 & 1) != ((uint)sourceDef[0x2e] >> 1 & 1)) {
                return 0;
              }
              if ((inst[0x2e] & 1U) != (sourceDef[0x2e] & 1U)) {
                return 0;
              }
              if (sourceDef[0x48] != 0) {
                return 0;
              }
              if (sourceDef[0x49] != 0) {
                return 0;
              }
              operandRecord = IRInst__getOperandRecord(sourceDef,0);
              readMaskOrSelectB = *(uint *)(operandRecord + 0x10);
              operandRecord = IRInst__getOperandRecord(sourceDef,1);
              operandSelectB = *(undefined4 *)(operandRecord + 0x10);
              operandRecord = IRInst__getOperandRecord(node,operandIndex);
              SelectWord__readMask(&readMaskOutB,*(undefined4 *)(operandRecord + 0x10));
              loopIndex = 0;
              readMaskC = readMaskOutB;
              countdownB = 4;
              do {
                if ((*(char *)((int)&readMaskC + loopIndex) != '\0') &&
                   (*(char *)((int)&maskOrSelectA + loopIndex) == '\0')) {
                  if (*(char *)((int)&readMaskOrSelectB + loopIndex) != '\0') {
                    return 0;
                  }
                  *(undefined1 *)((int)&composedSelect + loopIndex) = *(undefined1 *)((int)&operandSelectB + loopIndex);
                }
                loopIndex = loopIndex + 1;
                countdownB = countdownB + -1;
              } while (countdownB != 0);
            }
          }
          callResult = Inst__tryComposeSelectWithProducer_00149de4(node,operandIndex,inst,&composedSelect,*(undefined4 *)(pass + 8));
          if (callResult != 0) goto storeChangedOut;
        }
      }
    }
    return 0;
  }
  if ((node[5] & 0x200U) == 0) {
    return 0;
  }
  sourceDef = (int *)IRInst__getOperandSource(node,node[0x21]);
  if (inst != sourceDef) {
    return 0;
  }
  if ((inst[5] & 0x200U) != 0) {
    return 0;
  }
  if (inst[0x48] != 0) {
    return 0;
  }
  if (inst[0x49] != 0) {
    return 0;
  }
  if ((inst[0x2e] & 1U) != 0) {
    return 0;
  }
  if ((inst[0x2e] & 2U) != 0) {
    return 0;
  }
  if (((inst[0x20] != 0) && (predicateResultF = RegKind__flagBit0(inst[0x26]), predicateResultF != 0)) &&
     (((inst[5] & 2U) == 0 && (predicateResultF = (**(code **)(*inst + 0x50))(inst), predicateResultF == 0)))) {
    countdown = 4;
    laneByteCursorS = inst;
    do {
      if ((uint)(*(byte *)(laneByteCursorS + 0x27) - 2) < 2) {
        return 0;
      }
      laneByteCursorS = (int *)((int)laneByteCursorS + 1);
      countdown = countdown + -1;
    } while (countdown != 0);
  }
  IRInst__getOperandRecord(inst,0);
  operandKindClassResult = IRInst__operandKindClass(inst,0);
  if (operandKindClassResult != 0) {
    return 0;
  }
  sourceDef = (int *)IRInst__getOperandSource(inst,1);
  if (sourceDef[0x20] == 0) {
    return 0;
  }
  flagBit0Result = RegKind__flagBit0(sourceDef[0x26]);
  if (flagBit0Result == 0) {
    return 0;
  }
  if ((sourceDef[5] & 2U) != 0) {
    return 0;
  }
  vcall50Result = (**(code **)(*sourceDef + 0x50))(sourceDef);
  if (vcall50Result != 0) {
    return 0;
  }
  isSourceSelectIdentity = IRInst__isSourceSelectIdentity(inst,1);
  if (isSourceSelectIdentity == 0) {
    return 0;
  }
  sourceDef = (int *)IRInst__getOperandSource(inst,1);
  vcall5cResult = (**(code **)(*sourceDef + 0x5c))(sourceDef);
  if (vcall5cResult != 0) {
    return 0;
  }
  if (*(int *)(*(int *)(pass + 8) + 0x660) <= *(int *)(pass + 0x17c)) {
    return 0;
  }
  operandRecord = IRInst__getOperandRecord(inst,0);
  WriteMask__fromSelectWord(lastOperandBuf0,*(undefined4 *)(operandRecord + 0x10));
  operandRecord = IRInst__getOperandRecord(node,0);
  laneBytes__selectWhereFirstIsOne(lastOperandBuf1,*(undefined4 *)(operandRecord + 0x10),0x1010101);
  *(int *)(pass + 0x17c) = *(int *)(pass + 0x17c) + 1;
  hasSingleUse = IRInst__hasSingleUse(inst,pass);
  if (hasSingleUse == 0) {
    sourceDef4 = IRInst__getOperandSource(inst,1);
    IRInst__setExtraOperandSource(node,sourceDef4,0,*(undefined4 *)(pass + 8));
    inst[0x58] = inst[0x58] + -1;
    sourceDef2 = IRInst__getOperandSource(inst,1);
    if (*(int *)(pass + 0x478) < *(int *)(sourceDef2 + 0x160)) {
      *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + 1;
    }
    else {
      *(int *)(sourceDef2 + 0x160) = *(int *)(pass + 0x478) + 1;
    }
    goto storeChangedOut;
  }
  vcall64Result = (**(code **)(*node + 100))(node);
  if (vcall64Result == 0) {
loopSetSourceDef4:
    sourceDef4 = IRInst__getOperandSource(inst,1);
    IRInst__setExtraOperandSource(node,sourceDef4,0,*(undefined4 *)(pass + 8));
  }
  else {
    sourceDef2 = IRInst__getOperandSource(node,1);
    sourceDef3 = IRInst__getOperandSource(inst,1);
    if (((sourceDef2 != sourceDef3) || (node[0x48] != inst[0x48])) || (node[0x49] != inst[0x49]))
    goto loopSetSourceDef4;
    if (((node[0x2e] & 1U) != (inst[0x2e] & 1U)) ||
       (((uint)node[0x2e] >> 1 & 1) != ((uint)inst[0x2e] >> 1 & 1))) goto loopSetSourceDef4;
    operandRecord = IRInst__getOperandRecord(inst,0);
    selectWordSwapped = *(uint *)(operandRecord + 0x10);
    operandRecord = IRInst__getOperandRecord(node,0);
    operandSelect = *(uint *)(operandRecord + 0x10);
    selectWordSwapped = (selectWordSwapped << 0x18 | (selectWordSwapped >> 8 & 0xff) << 0x10 | (selectWordSwapped >> 0x10 & 0xff) << 8 |
            selectWordSwapped >> 0x18) &
            (operandSelect << 0x18 | (operandSelect >> 8 & 0xff) << 0x10 | (operandSelect >> 0x10 & 0xff) << 8 |
            operandSelect >> 0x18);
    readMaskOrSelectB = selectWordSwapped << 0x18 | (selectWordSwapped & 0xff00) << 8 | selectWordSwapped >> 8 & 0xff00 | selectWordSwapped >> 0x18;
    node[0x27] = readMaskOrSelectB;
    operandRecord = IRInst__getOperandRecord(node,1);
    composedSelect = *(undefined4 *)(operandRecord + 0x10);
    operandRecord2 = IRInst__getOperandRecord(inst,1);
    loopIndex = 0;
    maskOrSelectA = *(uint *)(operandRecord2 + 0x10);
    countdownB = 4;
    do {
      if (*(char *)((int)&composedSelect + loopIndex) == '\x04') {
        *(undefined1 *)((int)&composedSelect + loopIndex) = *(undefined1 *)((int)&maskOrSelectA + loopIndex);
      }
      selectWordMerged = composedSelect;
      loopIndex = loopIndex + 1;
      countdownB = countdownB + -1;
    } while (countdownB != 0);
    operandRecord = IRInst__getOperandRecord(node,1);
    *(undefined4 *)(operandRecord + 0x10) = selectWordMerged;
    IRInst__setOperandSource(node,node[0x21],0,0,*(undefined4 *)(pass + 8));
    node[0x21] = node[0x21] + -1;
    node[5] = node[5] & 0xfffffdff;
    sourceDef2 = IRInst__getOperandSource(node,1);
    *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + -1;
  }
  (**(code **)(*inst + 0xc))(inst,0,*(undefined4 *)(pass + 8));
storeChangedOut:
  *changedOut = 1;
  return 1;
}

/* Inst__foldPowOfConstant @ 0x160eb0 (2064 bytes) */
int Inst__foldPowOfConstant(foldCtxA, foldCtxB, inst, program)
  undefined4 foldCtxA;
  undefined4 foldCtxB;
  int inst;
  int program;
{
  int hasSingleUseB;
  int hasSingleUse;
  int analysisOk;
  int vcall5cResultB;
  int vcall14Result;
  int vcall5cResult;
  int afterInst;
  int powOfConstEnabled;
  int sourceDef;
  int operandRecord3;
  int operandRecord2;
  int operandRecord;
  int operandRecord4;
  int loopIndex;
  bool chainEndsAtFirst;
  undefined4 selectBytesValue;
  undefined4 selectBytesValueB;
  int selectWord;
  int splatLane;
  int secondSplat;
  int *inst1;
  int thirdSplat;
  int dropCount;
  int useStamp;
  int saturate;
  int *newSource;
  int *inst3;
  int *secondProducer;
  int useStampPlus1;
  undefined4 foldResult;
  int *baseInst2;
  int baseInst3;
  int chainKind;
  int chainKind2;
  int chainKind3;
  int chainComponent;
  int chainComponent2;
  int chainComponent3;
  undefined1 chainSourceSelect [3];
  undefined1 chainSourceSelectByte3;
  undefined4 chainSplat2;
  undefined4 chainSplat3;
  undefined4 selectBytes;
  int *baseInst;
  undefined4 counterSave[3];
  int mergedLanesOut;
  int mergedLanesOutB;
  
  powOfConstEnabled = Compiler__isOptionEnabled(*(undefined4 *)(program + 8),0x1e);
  if ((powOfConstEnabled != 0) && ((*(uint *)(inst + 0x14) & 0x400000) == 0)) {
    chainComponent3 = 0;
    chainSplat3 = 4;
    baseInst2 = (int *)0x0;
    baseInst3 = 0;
    chainKind2 = 0;
    chainKind3 = 0;
    chainComponent = 0;
    chainComponent2 = 0;
    chainSplat2 = 4;
    analysisOk = ((int (*)())Inst__matchScaledSource)(inst,&baseInst,&chainKind,&chainComponent,chainSourceSelect);
    if ((analysisOk != 0) && ((-1 < chainComponent && (chainComponent < 3)))) {
      operandRecord = IRInst__getOperandRecord(inst,0);
      selectWord = *(int *)(operandRecord + 0x10);
      operandRecord2 = IRInst__getOperandRecord(inst,0);
      secondProducer = (int *)0x0;
      splatLane = SelectWord__splatComponent(*(undefined4 *)(operandRecord2 + 0x10));
      if ((*(uint *)(inst + 0x14) & 0x200) != 0) {
        secondProducer = (int *)IRInst__getOperandSource(inst,*(undefined4 *)(inst + 0x84));
      }
      chainEndsAtFirst = secondProducer == (int *)0x0;
      saturate = *(int *)(inst + 0x120);
      if (chainEndsAtFirst) {
        inst3 = (int *)0x0;
        newSource = (int *)0x0;
        chainComponent3 = chainComponent;
        secondSplat = -1;
        chainComponent2 = chainComponent;
        thirdSplat = -1;
      }
      else {
        hasSingleUse = IRInst__hasSingleUse(secondProducer,program);
        if (((((hasSingleUse == 0) ||
              (hasSingleUse = ((int (*)())Inst__matchScaledSource)(secondProducer,&baseInst2,&chainKind2,&chainComponent2,&chainSplat2), hasSingleUse == 0))
             || (chainKind != chainKind2)) ||
            ((hasSingleUse = Inst__sameOrEquivalentSource(baseInst,baseInst2), hasSingleUse == 0 || (chainComponent != chainComponent2)))) ||
           (saturate != secondProducer[0x48])) {
          chainEndsAtFirst = true;
          inst3 = (int *)0x0;
          secondSplat = -1;
          thirdSplat = -1;
          baseInst2 = (int *)0x0;
          newSource = secondProducer;
          secondProducer = (int *)0x0;
          chainComponent2 = chainComponent;
          chainComponent3 = chainComponent;
        }
        else {
          operandRecord3 = IRInst__getOperandRecord(secondProducer,0);
          SelectWord__mergeWrittenLanes(&mergedLanesOut,selectWord,*(undefined4 *)(operandRecord3 + 0x10));
          operandRecord = IRInst__getOperandRecord(secondProducer,0);
          secondSplat = SelectWord__splatComponent(*(undefined4 *)(operandRecord + 0x10));
          selectWord = mergedLanesOut;
          if (((secondProducer[5] & 0x200U) == 0) ||
             (inst1 = (int *)IRInst__getOperandSource(secondProducer,secondProducer[0x21]), inst1 == (int *)0x0)) {
            inst3 = (int *)0x0;
            thirdSplat = -1;
            chainComponent3 = chainComponent;
            newSource = (int *)0x0;
          }
          else {
            hasSingleUseB = IRInst__hasSingleUse(inst1,program);
            if ((((hasSingleUseB == 0) ||
                 (hasSingleUseB = ((int (*)())Inst__matchScaledSource)(inst1,&baseInst3,&chainKind3,&chainComponent3,&chainSplat3), hasSingleUseB == 0))
                || (chainKind2 != chainKind3)) ||
               (((hasSingleUseB = Inst__sameOrEquivalentSource(baseInst2,baseInst3), hasSingleUseB == 0 || (chainComponent != chainComponent3)) ||
                (saturate != inst1[0x48])))) {
              inst3 = (int *)0x0;
              thirdSplat = -1;
              baseInst3 = 0;
              newSource = inst1;
              chainComponent3 = chainComponent;
            }
            else {
              operandRecord = IRInst__getOperandRecord(inst1,0);
              SelectWord__mergeWrittenLanes(&mergedLanesOutB,mergedLanesOut,*(undefined4 *)(operandRecord + 0x10));
              operandRecord = IRInst__getOperandRecord(inst1,0);
              thirdSplat = SelectWord__splatComponent(*(undefined4 *)(operandRecord + 0x10));
              selectWord = mergedLanesOutB;
              newSource = (int *)0x0;
              inst3 = inst1;
            }
          }
        }
      }
      if (chainKind == 0) {
        vcall5cResult = (**(code **)(*baseInst + 0x5c))(baseInst);
        if (vcall5cResult != 0) {
          baseInst[0x27] = selectWord;
          loopIndex = 1;
          while( true ) {
            vcall14Result = (**(code **)(*baseInst + 0x14))(baseInst);
            if (vcall14Result < loopIndex) break;
            operandRecord4 = IRInst__getOperandRecord(baseInst,loopIndex);
            *(undefined4 *)(operandRecord4 + 0x10) = 0x10203;
            (**(code **)(*baseInst + 0x88))(baseInst,loopIndex,3,4);
            loopIndex = loopIndex + 1;
          }
        }
        Inst__deleteMergedSources(inst,secondProducer,inst3,program);
        if (chainEndsAtFirst) {
          dropCount = 0;
        }
        else {
          dropCount = 1;
          (**(code **)(*secondProducer + 0xc))(secondProducer,0,*(undefined4 *)(program + 8));
          if (inst3 != (int *)0x0) {
            dropCount = 2;
            (**(code **)(*inst3 + 0xc))(inst3,0,*(undefined4 *)(program + 8));
          }
        }
        if (chainComponent == 2) {
          dropCount = dropCount + -1;
        }
        vcall5cResultB = (**(code **)(*baseInst + 0x5c))(baseInst);
        if (vcall5cResultB == 0) {
          if (baseInst2 == (int *)0x0) {
            baseInst2 = baseInst;
          }
          if (dropCount < 0) {
            if (*(int *)(program + 0x478) < baseInst[0x58]) {
              baseInst[0x58] = baseInst[0x58] + 1;
            }
            else {
              baseInst[0x58] = *(int *)(program + 0x478) + 1;
            }
          }
          else if (0 < dropCount) {
            do {
              baseInst[0x58] = baseInst[0x58] + -1;
              dropCount = dropCount + -1;
            } while (dropCount != 0);
          }
        }
        else if (baseInst2 == (int *)0x0) {
          if (dropCount < 0) {
            useStamp = *(int *)(program + 0x478);
            baseInst2 = (int *)IRInst__clone(baseInst,*(undefined4 *)(program + 8),0);
            useStampPlus1 = useStamp + 1;
            baseInst2[0x26] = 0x31;
            baseInst2[0x25] = baseInst2[0x53];
            Block__insertInstAfter(baseInst[0x56],baseInst,baseInst2);
            baseInst2[0x58] = useStampPlus1;
            sourceDef = IRInst__getOperandSource(baseInst2,1);
            if (useStamp < *(int *)(sourceDef + 0x160)) {
              *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
            }
            else {
              *(int *)(sourceDef + 0x160) = useStampPlus1;
            }
            if (1 < baseInst2[0x21]) {
              sourceDef = IRInst__getOperandSource(baseInst2,2);
              if (useStamp < *(int *)(sourceDef + 0x160)) {
                *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
              }
              else {
                *(int *)(sourceDef + 0x160) = useStampPlus1;
              }
            }
          }
        }
        else if ((0 < dropCount) &&
                ((baseInst3 == 0 ||
                 (IRInst__dropCounterAndDeleteIfUnused(baseInst3,*(undefined4 *)(program + 8)), 0 < dropCount + -1)))) {
          IRInst__dropCounterAndDeleteIfUnused(baseInst2,*(undefined4 *)(program + 8));
        }
        selectBytes = 0x4040404;
        *(undefined1 *)((int)&selectBytes + splatLane) = chainSourceSelectByte3;
        if (-1 < secondSplat) {
          *(char *)((int)&selectBytes + secondSplat) = (char)chainSplat2;
        }
        if (-1 < thirdSplat) {
          *(char *)((int)&selectBytes + thirdSplat) = (char)chainSplat3;
        }
        counterSave[0] = 0;
        counterSave[1] = 0;
        counterSave[2] = 0;
        afterInst = *(int *)(inst + 4);
        IRInst__saveCounters(inst,&counterSave[0],0xffffffff);
        DList__unlink(inst);
        foldResult = 0;
        if (chainComponent == 0) {
          IRInst__reinitAsMov(inst,0x31,*(undefined4 *)(program + 8));
          *(int *)(inst + 0x9c) = selectWord;
          Block__insertInstAfter(*(undefined4 *)(afterInst + 0x158),afterInst,inst);
          ((void (*)())IRInst__makeLiteralVec4Float)(inst,program,1,1.0,1.0,1.0,1.0);
          IRInst__restoreCounters(inst,&counterSave[0]);
          if (newSource != (int *)0x0) {
            IRInst__setExtraOperandSource(inst,newSource,0,*(undefined4 *)(program + 8));
          }
        }
        else {
          if (chainComponent != 1) {
            IRInst__reinitAsBinary(inst,0x13,*(undefined4 *)(program + 8));
            *(int *)(inst + 0x9c) = selectWord;
            IRInst__restoreCounters(inst,&counterSave[0]);
            Block__insertInstAfter(*(undefined4 *)(afterInst + 0x158),afterInst,inst);
            IRInst__setOperandSource(inst,1,baseInst,0,*(undefined4 *)(program + 8));
            IRInst__setOperandSource(inst,2,baseInst2,0,*(undefined4 *)(program + 8));
            selectBytesValue = selectBytes;
            operandRecord = IRInst__getOperandRecord(inst,1);
            selectBytesValueB = selectBytes;
            *(undefined4 *)(operandRecord + 0x10) = selectBytesValue;
            operandRecord = IRInst__getOperandRecord(inst,2);
            *(undefined4 *)(operandRecord + 0x10) = selectBytesValueB;
            if (newSource != (int *)0x0) {
              IRInst__setExtraOperandSource(inst,newSource,0,*(undefined4 *)(program + 8));
            }
            *(undefined4 *)(inst + 0x98) = 0;
            *(int *)(inst + 0x120) = saturate;
            *(undefined4 *)(inst + 0x94) = *(undefined4 *)(inst + 0x14c);
            return 1;
          }
          IRInst__reinitAsMov(inst,0x31,*(undefined4 *)(program + 8));
          IRInst__restoreCounters(inst,&counterSave[0]);
          *(int *)(inst + 0x9c) = selectWord;
          Block__insertInstAfter(*(undefined4 *)(afterInst + 0x158),afterInst,inst);
          IRInst__setOperandSource(inst,1,baseInst,0,*(undefined4 *)(program + 8));
          selectBytesValue = selectBytes;
          operandRecord = IRInst__getOperandRecord(inst,1);
          *(undefined4 *)(operandRecord + 0x10) = selectBytesValue;
          IROperand__setModifierBits(inst + 0xa4,2,1);
          *(undefined4 *)(inst + 0x98) = 0;
          *(undefined4 *)(inst + 0x94) = *(undefined4 *)(inst + 0x14c);
          if (newSource != (int *)0x0) {
            IRInst__setExtraOperandSource(inst,newSource,0,*(undefined4 *)(program + 8));
          }
          *(int *)(inst + 0x120) = saturate;
        }
        ((int (*)())Inst__foldProducerIntoConsumer)(foldCtxA,foldCtxB,inst,program,&foldResult);
        return 1;
      }
      if (!chainEndsAtFirst) {
        Compiler__bumpStatsCounter100(*(undefined4 *)(*(int *)(program + 8) + 0x398),*(uint *)(program + 0x30) & 1);
      }
      return 1;
    }
  }
  return 0;
}

/* Inst__mergeSplatSourceInsts_00161748 @ 0x161748 (2688 bytes) */
int Inst__mergeSplatSourceInsts_00161748(inst, inst2, pass)
  int *inst;
  int *inst2;
  int pass;
{
  int vcall5cResult;
  int vcall60Result;
  int opcodeOrSourcesDifferResult;
  int vcall64Result;
  int loopIndexB;
  int loopIndex;
  bool moreComponents;
  uint source1Flags;
  int saturate;
  int resultScaleCode;
  int cloneResult;
  int splitRgbAlphaEnabled;
  undefined4 sourceDef5;
  undefined4 sourceDef;
  int operandRecord2;
  int sourceDef4;
  int sourceDef3;
  int operandRecord;
  int sourceDef2;
  int operandRecord3;
  bool instSrcNotHwConst;
  bool isLast;
  undefined1 laneByte;
  bool inst2SrcNotHwConst;
  code *setLaneFn;
  uint laneBit;
  uint sourceLane;
  uint source1ModBit;
  int instSrcHwConst;
  int inst2SrcHwConst;
  int callResult2;
  undefined4 setOperandIdxB;
  undefined4 compilerForCalls;
  undefined4 blockOfSource;
  undefined4 setOperandIdxA;
  int inst2Source1B;
  int fun151318Result;
  int callResult;
  int countdownLanesB;
  int passStampE;
  int fun151318ResultB;
  int *vslot73Result;
  int destRecordInst;
  int passStampPlus1;
  int selectLane;
  int src1Record;
  int destRecordInst2;
  int *operandVReg;
  undefined4 staleArg6;
  undefined4 staleArg7;
  undefined4 staleArg8;
  undefined4 staleArg9;
  uint absModifier;
  uint negModifier;
  uint inst2Flags;
  uint instSrcFlags;
  uint usedLaneMask;
  undefined4 operandSelectC;
  undefined4 operandSelectB;
  undefined4 operandSelect;
  undefined4 operandSelectD;
  int mergedSelectBuf [6];
  undefined4 lastOperandBuf3;
  int mergedLanesOut [5];
  
  vcall64Result = (**(code **)(*inst + 100))(inst,inst2,pass);
  if ((vcall64Result != 0) && (vcall64Result = (**(code **)(*inst2 + 100))(inst2), vcall64Result != 0)) {
    sourceDef = IRInst__getOperandSource(inst,1);
    sourceDef5 = IRInst__getOperandSource(inst2,1);
    opcodeOrSourcesDifferResult = Inst__opcodeOrSourcesDiffer(sourceDef,sourceDef5);
    if (opcodeOrSourcesDifferResult == 0) {
      sourceDef4 = IRInst__getOperandSource(inst,1);
      inst2Source1B = IRInst__getOperandSource(inst2,1);
      if (sourceDef4 != inst2Source1B) {
        sourceDef = IRInst__getOperandSource(inst,1);
        compilerForCalls = *(undefined4 *)(pass + 8);
        operandRecord2 = IRInst__getOperandRecord(inst,1);
        instSrcHwConst = IRInst__allSelectsAreHwConstants(sourceDef,compilerForCalls,*(undefined4 *)(operandRecord2 + 0x10),staleArg6,staleArg7,staleArg8,staleArg9);
        sourceDef = IRInst__getOperandSource(inst2,1);
        compilerForCalls = *(undefined4 *)(pass + 8);
        instSrcNotHwConst = instSrcHwConst == 0;
        operandRecord2 = IRInst__getOperandRecord(inst2,1);
        inst2SrcHwConst = IRInst__allSelectsAreHwConstants(sourceDef,compilerForCalls,*(undefined4 *)(operandRecord2 + 0x10),staleArg6,staleArg7,staleArg8,staleArg9);
        if ((!instSrcNotHwConst) || (inst2SrcHwConst != 0)) {
          if (((inst[0x2e] & 1U) != (inst2[0x2e] & 1U)) &&
             ((inst2SrcHwConst == 0 || (fun151318Result = Inst__sourceOneMatchesConstant(inst2), fun151318Result == 0)))) {
            if (instSrcNotHwConst) {
              return 0;
            }
            fun151318Result = Inst__sourceOneMatchesConstant(inst);
            if (fun151318Result == 0) {
              return 0;
            }
            if ((((uint)inst[0x2e] >> 1 & 1) != ((uint)inst2[0x2e] >> 1 & 1)) &&
               ((((inst[0x2e] & 2U) == 0 || (inst2SrcHwConst == 0)) && ((inst2[0x2e] & 2U) == 0)))) {
              return 0;
            }
          }
          if ((((inst2[0x48] == inst[0x48]) || ((inst2[0x48] != 0 && (inst2SrcHwConst != 0)))) ||
              ((inst[0x48] != 0 && (!instSrcNotHwConst)))) &&
             (((inst[0x49] == inst2[0x49] ||
               ((inst2SrcHwConst != 0 && (fun151318Result = Inst__sourceOneMatchesConstant(inst2), fun151318Result != 0)))) ||
              ((!instSrcNotHwConst && (fun151318Result = Inst__sourceOneMatchesConstant(inst), fun151318Result != 0)))))) {
            operandRecord3 = IRInst__getOperandRecord(inst,0);
            operandSelectC = *(undefined4 *)(operandRecord3 + 0x10);
            operandRecord = IRInst__getOperandRecord(inst2,0);
            loopIndex = 0;
            operandSelectB = *(undefined4 *)(operandRecord + 0x10);
            countdownLanesB = 4;
            do {
              if ((*(char *)((int)&operandSelectC + loopIndex) != '\x01') &&
                 (*(char *)((int)&operandSelectB + loopIndex) != '\x01')) {
                return 0;
              }
              loopIndex = loopIndex + 1;
              countdownLanesB = countdownLanesB + -1;
            } while (countdownLanesB != 0);
            splitRgbAlphaEnabled = Compiler__isOptionEnabled(*(undefined4 *)(pass + 8),0x30);
            if ((splitRgbAlphaEnabled == 0) || (((char)operandSelectC != '\0' && ((char)operandSelectB != '\0')))) {
              resultScaleCode = inst2[0x49];
              if ((inst[0x49] != resultScaleCode) && (inst2SrcHwConst != 0)) {
                callResult = Inst__sourceOneMatchesConstant(inst2);
                if (callResult == 0) {
                  resultScaleCode = inst2[0x49];
                }
                else {
                  resultScaleCode = inst[0x49];
                }
              }
              inst2SrcNotHwConst = inst2SrcHwConst == 0;
              saturate = inst2[0x48];
              if ((inst[0x48] != saturate) && (!inst2SrcNotHwConst)) {
                callResult2 = Inst__sourceOneMatchesConstant(inst2);
                if (callResult2 == 0) {
                  saturate = inst2[0x48];
                }
                else {
                  saturate = inst[0x48];
                }
              }
              instSrcFlags = inst[0x2e];
              source1Flags = inst2[0x2e];
              negModifier = instSrcFlags & 1;
              if (negModifier != (source1Flags & 1)) {
                if ((inst2SrcNotHwConst) || (fun151318ResultB = Inst__sourceOneMatchesConstant(inst2), fun151318ResultB == 0)) {
                  if ((instSrcNotHwConst) || (fun151318ResultB = Inst__sourceOneMatchesConstant(inst), fun151318ResultB == 0)) {
                    instSrcFlags = inst[0x2e];
                    negModifier = 0;
                    source1Flags = inst2[0x2e];
                  }
                  else {
                    source1Flags = inst2[0x2e];
                    instSrcFlags = inst[0x2e];
                    negModifier = source1Flags & 1;
                  }
                }
                else {
                  instSrcFlags = inst[0x2e];
                  source1Flags = inst2[0x2e];
                  negModifier = instSrcFlags & 1;
                }
              }
              source1ModBit = source1Flags >> 1 & 1;
              instSrcFlags = instSrcFlags >> 1 & 1;
              absModifier = source1ModBit;
              if (((instSrcFlags != source1ModBit) && (absModifier = instSrcFlags, inst2SrcNotHwConst)) && (absModifier = source1ModBit, instSrcNotHwConst)) {
                absModifier = 0;
              }
              operandRecord = IRInst__getOperandRecord(inst,1);
              operandSelect = *(undefined4 *)(operandRecord + 0x10);
              operandRecord = IRInst__getOperandRecord(inst2,1);
              operandSelectD = *(undefined4 *)(operandRecord + 0x10);
              SelectWord__mergeWrittenLanes(mergedLanesOut,operandSelectB,operandSelectC);
              mergedSelectBuf[0] = mergedLanesOut[0];
              vslot73Result = (int *)IRLoadConst__vslot73(0xa2,*(undefined4 *)(pass + 8));
              vslot73Result[0x26] = 0x36;
              vslot73Result[0x25] = vslot73Result[0x53];
              vslot73Result[0x21] = 2;
              if (inst2SrcNotHwConst) {
                sourceDef = IRInst__getOperandSource(inst2,1);
              }
              else {
                sourceDef = IRInst__getOperandSource(inst,1);
              }
              IRInst__setOperandSource(vslot73Result,1,sourceDef,0,*(undefined4 *)(pass + 8));
              sourceDef3 = IRInst__getOperandSource(vslot73Result,1);
              if (*(int *)(pass + 0x478) < *(int *)(sourceDef3 + 0x160)) {
                *(int *)(sourceDef3 + 0x160) = *(int *)(sourceDef3 + 0x160) + 1;
              }
              else {
                *(int *)(sourceDef3 + 0x160) = *(int *)(pass + 0x478) + 1;
              }
              if (inst2SrcNotHwConst) {
                sourceDef = IRInst__getOperandSource(inst,1);
              }
              else {
                sourceDef = IRInst__getOperandSource(inst2,1);
              }
              IRInst__setOperandSource(vslot73Result,2,sourceDef,0,*(undefined4 *)(pass + 8));
              sourceDef3 = IRInst__getOperandSource(vslot73Result,2);
              if (*(int *)(pass + 0x478) < *(int *)(sourceDef3 + 0x160)) {
                *(int *)(sourceDef3 + 0x160) = *(int *)(sourceDef3 + 0x160) + 1;
              }
              else {
                *(int *)(sourceDef3 + 0x160) = *(int *)(pass + 0x478) + 1;
              }
              sourceDef3 = IRInst__getOperandSource(inst,1);
              *(int *)(sourceDef3 + 0x160) = *(int *)(sourceDef3 + 0x160) + -1;
              IRInst__setOperandSource(inst,1,vslot73Result,0,*(undefined4 *)(pass + 8));
              vslot73Result[0x58] = *(int *)(pass + 0x478) + 1;
              vslot73Result[0x27] = 0x1010101;
              operandRecord = IRInst__getOperandRecord(vslot73Result,1);
              *(undefined4 *)(operandRecord + 0x10) = 0x4040404;
              operandRecord = IRInst__getOperandRecord(vslot73Result,2);
              *(undefined4 *)(operandRecord + 0x10) = 0x10203;
              operandRecord = IRInst__getOperandRecord(inst,1);
              *(undefined4 *)(operandRecord + 0x10) = 0x4040404;
              if (inst2SrcNotHwConst) {
                setOperandIdxA = 1;
                setOperandIdxB = 2;
              }
              else {
                setOperandIdxA = 2;
                setOperandIdxB = 1;
              }
              usedLaneMask = 0;
              loopIndexB = 0;
              do {
                destRecordInst = IRInst__getOperandRecord(inst,0);
                if ((*(char *)(loopIndexB + destRecordInst + 0x10) != '\0') || ((!instSrcNotHwConst && (inst2SrcNotHwConst)))) {
                  destRecordInst2 = IRInst__getOperandRecord(inst2,0);
                  if ((*(char *)(loopIndexB + destRecordInst2 + 0x10) == '\0') && (inst2SrcNotHwConst)) {
                    sourceLane = (uint)*(byte *)((int)&operandSelectD + loopIndexB);
                    (**(code **)(*vslot73Result + 0x88))(vslot73Result,setOperandIdxA,sourceLane,sourceLane);
                    (**(code **)(*vslot73Result + 0x88))(vslot73Result,setOperandIdxB,sourceLane,4);
                    *(undefined1 *)((int)vslot73Result + sourceLane + 0x9c) = 0;
                    setLaneFn = *(code **)(*inst + 0x88);
                    goto setUsedLaneMask;
                  }
                  (**(code **)(*vslot73Result + 0x88))(vslot73Result,2,loopIndexB,4);
                }
                else {
                  IRInst__getOperandRecord(inst2,0);
                  sourceLane = (uint)*(byte *)((int)&operandSelect + loopIndexB);
                  (**(code **)(*vslot73Result + 0x88))(vslot73Result,setOperandIdxB,sourceLane,sourceLane);
                  *(undefined1 *)((int)vslot73Result + sourceLane + 0x9c) = 0;
                  (**(code **)(*vslot73Result + 0x88))(vslot73Result,setOperandIdxA,sourceLane,4);
                  setLaneFn = *(code **)(*inst + 0x88);
setUsedLaneMask:
                  usedLaneMask = usedLaneMask | 1 << (sourceLane & 0x3f);
                  (*setLaneFn)(inst,1,loopIndexB,sourceLane);
                }
                isLast = loopIndexB == 3;
                loopIndexB = loopIndexB + 1;
                if (isLast) {
                  loopIndexB = 0;
                  do {
                    if ((*(char *)((int)mergedSelectBuf + loopIndexB) == '\0') &&
                       (src1Record = IRInst__getOperandRecord(inst,1),
                       *(char *)(loopIndexB + src1Record + 0x10) == '\x04')) {
                      if ((usedLaneMask & 1) == 0) {
                        selectLane = 0;
                        laneBit = 1;
                      }
                      else if ((usedLaneMask & 2) == 0) {
                        selectLane = 1;
                        laneBit = 2;
                      }
                      else if ((usedLaneMask & 4) == 0) {
                        selectLane = 2;
                        laneBit = 4;
                      }
                      else {
                        selectLane = 3;
                        laneBit = 0;
                      }
                      usedLaneMask = usedLaneMask ^ laneBit;
                      (**(code **)(*inst + 0x88))(inst,1,loopIndexB,selectLane);
                      if (inst2SrcNotHwConst) {
                        laneByte = *(undefined1 *)((int)&operandSelect + loopIndexB);
                      }
                      else {
                        laneByte = *(undefined1 *)((int)&operandSelectD + loopIndexB);
                      }
                      (**(code **)(*vslot73Result + 0x88))(vslot73Result,2,selectLane,laneByte);
                      *(undefined1 *)((int)vslot73Result + selectLane + 0x9c) = 0;
                    }
                    moreComponents = loopIndexB != 3;
                    loopIndexB = loopIndexB + 1;
                  } while (moreComponents);
                  Block__insertInstBefore(inst[0x56],inst,vslot73Result);
                  inst[0x27] = mergedSelectBuf[0];
                  IROperand__setModifierBits(inst + 0x29,1,negModifier);
                  IROperand__setModifierBits(inst + 0x29,2,absModifier);
                  inst[0x49] = resultScaleCode;
                  inst[0x48] = saturate;
                  IRInst__setOperandSource(inst,inst[0x21],0,0,*(undefined4 *)(pass + 8));
                  inst[5] = inst[5] & 0xfffffdff;
                  inst2Flags = inst2[5];
                  inst[0x21] = inst[0x21] + -1;
                  if ((inst2Flags & 0x200) != 0) {
                    sourceDef4 = IRInst__getOperandSource(inst2,inst2[0x21]);
                    lastOperandBuf3 = 0;
                    mergedSelectBuf[1] = 0;
                    mergedSelectBuf[2] = 0;
                    IRInst__readLastOperand(inst2,mergedSelectBuf + 1);
                    IRInst__setLastOperandFromRecord(inst,mergedSelectBuf + 1,0,*(undefined4 *)(pass + 8));
                    if (*(int *)(pass + 0x478) < *(int *)(sourceDef4 + 0x160)) {
                      *(int *)(sourceDef4 + 0x160) = *(int *)(sourceDef4 + 0x160) + 1;
                    }
                    else {
                      *(int *)(sourceDef4 + 0x160) = *(int *)(pass + 0x478) + 1;
                    }
                  }
                  operandVReg = (int *)IRInst__getOperandSource(vslot73Result,1);
                  vcall60Result = (**(code **)(*operandVReg + 0x60))(operandVReg);
                  if (vcall60Result != 0) {
                    sourceDef = IRInst__getOperandSource(vslot73Result,1);
                    IRInst__foldConstantSourcesIntoClone(sourceDef,vslot73Result,*(undefined4 *)(pass + 8));
                  }
                  IRInst__dropCounterAndDeleteIfUnused(inst2,*(undefined4 *)(pass + 8));
                  if ((inst2[5] & 1U) != 0) {
                    operandVReg = (int *)IRInst__getOperandSource(vslot73Result,1);
                    vcall5cResult = (**(code **)(*operandVReg + 0x5c))(operandVReg);
                    if (vcall5cResult != 0) {
                      sourceDef = IRInst__getOperandSource(vslot73Result,1);
                      cloneResult = IRInst__clone(sourceDef,*(undefined4 *)(pass + 8),0);
                      passStampE = *(int *)(pass + 0x478);
                      *(undefined4 *)(cloneResult + 0x94) = *(undefined4 *)(cloneResult + 0x14c);
                      *(undefined4 *)(cloneResult + 0x98) = 0x31;
                      sourceDef2 = IRInst__getOperandSource(vslot73Result,1);
                      blockOfSource = *(undefined4 *)(sourceDef2 + 0x158);
                      sourceDef = IRInst__getOperandSource(vslot73Result,1);
                      passStampPlus1 = passStampE + 1;
                      Block__insertInstAfter(blockOfSource,sourceDef,cloneResult);
                      *(int *)(cloneResult + 0x160) = passStampPlus1;
                      sourceDef2 = IRInst__getOperandSource(vslot73Result,1);
                      *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + -1;
                      sourceDef2 = IRInst__getOperandSource(cloneResult,1);
                      if (passStampE < *(int *)(sourceDef2 + 0x160)) {
                        *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + 1;
                      }
                      else {
                        *(int *)(sourceDef2 + 0x160) = passStampPlus1;
                      }
                      if (1 < *(int *)(cloneResult + 0x84)) {
                        sourceDef2 = IRInst__getOperandSource(cloneResult,2);
                        if (passStampE < *(int *)(sourceDef2 + 0x160)) {
                          *(int *)(sourceDef2 + 0x160) = *(int *)(sourceDef2 + 0x160) + 1;
                        }
                        else {
                          *(int *)(sourceDef2 + 0x160) = passStampPlus1;
                        }
                      }
                      IRInst__setOperandSource(vslot73Result,1,cloneResult,0,*(undefined4 *)(pass + 8));
                      return 1;
                    }
                  }
                  return 1;
                }
              } while( true );
            }
          }
        }
      }
    }
  }
  return 0;
}

/* Inst__mergeSplatSourceInsts_001621c8 @ 0x1621c8 (2404 bytes) */
int Inst__mergeSplatSourceInsts_001621c8(inst, inst2, pass)
  int *inst;
  int *inst2;
  int pass;
{
  int operandRecord5;
  int countdownC;
  int loopIndexC;
  int loopIndexB;
  int countdownB;
  int countdown;
  int loopIndex;
  bool moreComponentsB;
  uint source1Flags2;
  uint source1Flags;
  int *afterInst;
  int newSource2;
  int newSource;
  int firstWrittenComponentResult;
  int definingField1282;
  int definingField128;
  int flagBit7Result;
  int splitRgbAlphaEnabled;
  undefined4 sourceDef4;
  int operandRecord3;
  int sourceDef3;
  int sourceDef;
  int operandRecord2;
  int operandRecord;
  int sourceDef2;
  int useCount;
  int operandRecord4;
  bool moreComponents;
  bool moreLanes;
  bool foundNonConstLane;
  undefined1 fillComponentByte;
  float *literalCursor;
  uint source1Flags3;
  int extraSourceA;
  int inst2OutputScale;
  int destRegisterArg;
  int vcall64Result;
  int laneIdx;
  int canFoldResult;
  int extraSourceB;
  int *target;
  undefined4 selectWordA;
  undefined4 selectWordD;
  undefined4 selectWordC;
  undefined4 selectWordB;
  int instWriteMask;
  float *literalCursorA;
  uint sourceComponentC;
  uint sourceComponentB;
  uint sourceComponent;
  uint inst2Flags;
  uint inst2FlagsB;
  uint instFlags;
  int saturate;
  int outputScaleA;
  int *inst1;
  int *inst3;
  int destRegisterOffset;
  int destRegister;
  float outputScaleFromExponentResult;
  undefined4 operandSelectD;
  undefined4 operandSelectC;
  undefined4 operandSelectB;
  undefined4 operandSelect;
  undefined4 mergedSelectWord;
  int mergedDestSelect;
  undefined4 newSelectA;
  undefined4 newSelectB;
  float literalVecB [4];
  float literalVecA [4];
  undefined4 lastOperandBuf[3];
  undefined4 writeMaskOutA;
  undefined4 maskedUnusedA;
  undefined4 writeMaskOutB;
  undefined4 maskedUnusedB;
  undefined4 *lastOperandBufPtr;
  
  vcall64Result = (**(code **)(*inst + 100))(inst,inst2,pass);
  if (vcall64Result == 0) {
    return 0;
  }
  vcall64Result = (**(code **)(*inst2 + 100))(inst2);
  if (vcall64Result == 0) {
    return 0;
  }
  sourceDef2 = IRInst__getOperandSource(inst2,1);
  if (sourceDef2 == 0) {
    destRegisterArg = inst2[0x2c];
  }
  else {
    sourceDef2 = IRInst__getOperandSource(inst2,1);
    destRegisterArg = *(int *)(sourceDef2 + 0x98);
  }
  flagBit7Result = RegKind__flagBit7(destRegisterArg);
  if (flagBit7Result == 0) {
    return 0;
  }
  operandRecord = IRInst__getOperandRecord(inst,0);
  operandSelectD = *(int *)(operandRecord + 0x10);
  operandRecord2 = IRInst__getOperandRecord(inst2,0);
  loopIndex = 0;
  operandSelectC = *(undefined4 *)(operandRecord2 + 0x10);
  countdownB = 4;
  do {
    if ((*(char *)((int)&operandSelectD + loopIndex) != '\x01') &&
       (*(char *)((int)&operandSelectC + loopIndex) != '\x01')) {
      return 0;
    }
    loopIndex = loopIndex + 1;
    countdownB = countdownB + -1;
  } while (countdownB != 0);
  splitRgbAlphaEnabled = Compiler__isOptionEnabled(*(undefined4 *)(pass + 8),0x30);
  if (splitRgbAlphaEnabled != 0) {
    if ((char)operandSelectD == '\0') {
      return 0;
    }
    if ((char)operandSelectC == '\0') {
      return 0;
    }
  }
  if (inst2[0x48] != 0) {
    return 0;
  }
  outputScaleA = inst[0x49];
  inst2OutputScale = inst2[0x49];
  sourceDef = IRInst__getOperandSource(inst,1);
  sourceDef3 = IRInst__getOperandSource(inst2,1);
  if (sourceDef == sourceDef3) {
    source1Flags = inst[0x2e];
    if (((inst2[0x2e] & 1U) == (source1Flags & 1)) &&
       (((uint)inst2[0x2e] >> 1 & 1) == (source1Flags >> 1 & 1))) {
      definingField128 = IRInst__getDefiningField128(inst2,1);
      definingField1282 = IRInst__getDefiningField128(inst,1);
      if ((definingField128 == definingField1282) && (outputScaleA == inst2OutputScale)) {
        operandRecord = IRInst__getOperandRecord(inst,1);
        operandSelectB = *(undefined4 *)(operandRecord + 0x10);
        operandRecord = IRInst__getOperandRecord(inst2,1);
        operandSelect = *(undefined4 *)(operandRecord + 0x10);
        mergedSelectWord = 0x4040404;
        loopIndex = 0;
        countdownB = 4;
        do {
          if (*(char *)((int)&operandSelectD + loopIndex) == '\0') {
            *(undefined1 *)((int)&mergedSelectWord + loopIndex) = *(undefined1 *)((int)&operandSelectB + loopIndex);
          }
          else if (*(char *)((int)&operandSelectC + loopIndex) == '\0') {
            *(undefined1 *)((int)&mergedSelectWord + loopIndex) = *(undefined1 *)((int)&operandSelect + loopIndex);
          }
          loopIndex = loopIndex + 1;
          countdownB = countdownB + -1;
        } while (countdownB != 0);
        loopIndex = 0;
        countdownB = 4;
        do {
          if (*(char *)((int)&operandSelectC + loopIndex) != '\x01') {
            *(char *)((int)&operandSelectD + loopIndex) = *(char *)((int)&operandSelectC + loopIndex);
          }
          selectWordA = mergedSelectWord;
          loopIndex = loopIndex + 1;
          countdownB = countdownB + -1;
        } while (countdownB != 0);
        inst[0x27] = operandSelectD;
        operandRecord = IRInst__getOperandRecord(inst,1);
        *(undefined4 *)(operandRecord + 0x10) = selectWordA;
        extraSourceA = 0;
        IRInst__setOperandSource(inst,inst[0x21],0,0,*(undefined4 *)(pass + 8));
        inst[5] = inst[5] & 0xfffffdff;
        inst2Flags = inst2[5];
        inst[0x21] = inst[0x21] + -1;
        if ((inst2Flags & 0x200) != 0) {
          extraSourceA = IRInst__getOperandSource(inst2,inst2[0x21]);
          inst2Flags = inst2[5];
        }
        lastOperandBuf[2] = 0;
        lastOperandBuf[0] = 0;
        lastOperandBuf[1] = 0;
        if ((inst2Flags & 0x200) != 0) {
          IRInst__readLastOperand(inst2,&lastOperandBuf[0]);
        }
        if (extraSourceA != 0) {
          IRInst__setLastOperandFromRecord(inst,&lastOperandBuf[0],0,*(undefined4 *)(pass + 8));
          if (*(int *)(pass + 0x478) < *(int *)(extraSourceA + 0x160)) {
            *(int *)(extraSourceA + 0x160) = *(int *)(extraSourceA + 0x160) + 1;
          }
          else {
            *(int *)(extraSourceA + 0x160) = *(int *)(pass + 0x478) + 1;
          }
        }
        IRInst__dropCounterAndDeleteIfUnused(inst2,*(undefined4 *)(pass + 8));
        return 1;
      }
      goto setSource1Flags;
    }
  }
  else {
setSource1Flags:
    source1Flags = inst[0x2e];
  }
  if (((((source1Flags & 1) == 0) && ((source1Flags & 2) == 0)) && (inst[0x48] == 0)) && (inst[0x49] == 0)
     ) {
    foundNonConstLane = true;
    laneIdx = 0;
    do {
      operandRecord5 = IRInst__getOperandRecord(inst,0);
      if ((*(char *)(laneIdx + operandRecord5 + 0x10) == '\x01') &&
         (operandRecord5 = IRInst__getOperandRecord(inst2,0), *(char *)(laneIdx + operandRecord5 + 0x10) == '\x01')) {
        foundNonConstLane = false;
      }
      moreComponents = laneIdx != 3;
      laneIdx = laneIdx + 1;
    } while (moreComponents);
    if ((foundNonConstLane) &&
       ((canFoldResult = IRInst__canFoldConstantSource(inst,1,inst,pass), canFoldResult != 0 ||
        (((inst2[5] & 0x200U) == 0 &&
         (canFoldResult = IRInst__canFoldConstantSource(inst2,1,inst2,pass), canFoldResult != 0)))))) {
      return 0;
    }
  }
  countdownB = 4;
  literalCursorA = literalVecA;
  literalCursor = literalVecB;
  do {
    *literalCursor = GH_U2F(0x7ffffffeU);
    literalCursor = literalCursor + 1;
    countdownB = countdownB + -1;
  } while (countdownB != 0);
  inst1 = inst;
  inst3 = inst2;
  if (inst2OutputScale == 0) {
    inst2OutputScale = outputScaleA;
    if (outputScaleA == 0) {
      loopIndex = 0;
      literalCursor = literalVecB;
      do {
        operandRecord2 = IRInst__getOperandRecord(inst2,0);
        if (*(char *)(loopIndex + operandRecord2 + 0x10) == '\x01') {
          *literalCursor = 0.0;
        }
        else {
          operandRecord2 = IRInst__getOperandRecord(inst2,1);
          sourceComponent = (uint)*(byte *)(loopIndex + operandRecord2 + 0x10);
          sourceDef = IRInst__getOperandSource(inst2,1);
          if (((int)*(char *)(sourceDef + 0x15c) >> (sourceComponent & 0x3f) & 1U) == 0) {
            return 0;
          }
          *literalCursor = *(float *)(sourceComponent * 0x18 + sourceDef + 0x20);
        }
        moreComponentsB = loopIndex != 3;
        literalCursor = literalCursor + 1;
        loopIndex = loopIndex + 1;
      } while (moreComponentsB);
      outputScaleA = 0;
      goto setLastOperandBufPtr;
    }
  }
  else {
    inst1 = inst2;
    inst3 = inst;
    if (outputScaleA != 0) {
      loopIndexB = 0;
      outputScaleFromExponentResult = ((float (*)())outputScaleFromExponent)(inst2OutputScale);
      literalCursor = literalVecB;
      do {
        operandRecord = IRInst__getOperandRecord(inst2,0);
        if (*(char *)(loopIndexB + operandRecord + 0x10) == '\x01') {
          *literalCursor = 0.0;
        }
        else {
          operandRecord = IRInst__getOperandRecord(inst2,1);
          sourceComponentB = (uint)*(byte *)(loopIndexB + operandRecord + 0x10);
          sourceDef2 = IRInst__getOperandSource(inst2,1);
          if (((int)*(char *)(sourceDef2 + 0x15c) >> (sourceComponentB & 0x3f) & 1U) == 0) {
            return 0;
          }
          *literalCursor = (outputScaleFromExponentResult * *(float *)(sourceComponentB * 0x18 + sourceDef2 + 0x20));
        }
        moreLanes = loopIndexB != 3;
        literalCursor = literalCursor + 1;
        loopIndexB = loopIndexB + 1;
        inst1 = inst;
        inst3 = inst2;
      } while (moreLanes);
      goto setLastOperandBufPtr;
    }
  }
  outputScaleA = inst2OutputScale;
  loopIndex = 0;
  outputScaleFromExponentResult = ((float (*)())outputScaleFromExponent)(outputScaleA);
  literalCursor = literalVecB;
  do {
    operandRecord2 = IRInst__getOperandRecord(inst3,0);
    if (*(char *)(loopIndex + operandRecord2 + 0x10) == '\x01') {
      *literalCursor = 0.0;
    }
    else {
      operandRecord2 = IRInst__getOperandRecord(inst3,1);
      sourceComponentC = (uint)*(byte *)(loopIndex + operandRecord2 + 0x10);
      sourceDef = IRInst__getOperandSource(inst3,1);
      if (((int)*(char *)(sourceDef + 0x15c) >> (sourceComponentC & 0x3f) & 1U) == 0) {
        return 0;
      }
      /* #318: inst3 is the instruction with no output scale (its scale code is 0 in both fall-through cases), so its constant lanes must be used unscaled. Scaling them by inst1's output scale halved/quartered lanes that never carried that scale. */
      *literalCursor = *(float *)(sourceComponentC * 0x18 + sourceDef + 0x20);
    }
    moreComponentsB = loopIndex != 3;
    literalCursor = literalCursor + 1;
    loopIndex = loopIndex + 1;
  } while (moreComponentsB);
setLastOperandBufPtr:
  lastOperandBufPtr = &lastOperandBuf[0];
  countdown = 4;
  literalCursor = literalCursorA;
  do {
    *literalCursor = GH_U2F(0x7ffffffeU);
    literalCursor = literalCursor + 1;
    countdown = countdown + -1;
  } while (countdown != 0);
  outputScaleFromExponentResult = ((float (*)())outputScaleFromExponent)(outputScaleA);
  loopIndex = 0;
  mergedDestSelect = operandSelectD;
  countdownB = 4;
  do {
    if (*(char *)((int)&operandSelectC + loopIndex) != '\x01') {
      *(char *)((int)&mergedDestSelect + loopIndex) = *(char *)((int)&operandSelectC + loopIndex);
    }
    loopIndex = loopIndex + 1;
    countdownB = countdownB + -1;
  } while (countdownB != 0);
  loopIndex = 0;
  literalCursor = literalCursorA;
  do {
    /* #318: the scale lanes belong to inst1, the instruction whose source operand feeds the merged MAD (inst1 == inst2 when only inst2 carries an output scale). */
    operandRecord2 = IRInst__getOperandRecord(inst1,0);
    if (*(char *)(loopIndex + operandRecord2 + 0x10) == '\0') {
      *literalCursor = outputScaleFromExponentResult;
    }
    else {
      IRInst__getOperandRecord(inst2,0);
      *literalCursor = 0.0;
    }
    moreComponentsB = loopIndex != 3;
    literalCursor = literalCursor + 1;
    loopIndex = loopIndex + 1;
  } while (moreComponentsB);
  WriteMask__fromSelectWord(&writeMaskOutA,mergedDestSelect);
  SelectWord__maskUnused(&maskedUnusedA,0x10203,writeMaskOutA);
  newSelectA = maskedUnusedA;
  target = *(int **)(*(int *)(pass + 8) + 0x30c);
  newSource = (**(code **)(*target + 0x154))(target,pass,literalCursorA,&newSelectA);
  WriteMask__fromSelectWord(&writeMaskOutB,mergedDestSelect);
  SelectWord__maskUnused(&maskedUnusedB,0x10203,writeMaskOutB);
  newSelectB = maskedUnusedB;
  target = *(int **)(*(int *)(pass + 8) + 0x30c);
  newSource2 = (**(code **)(*target + 0x154))(target,pass,literalVecB,&newSelectB);
  if ((newSource != 0) && (newSource2 != 0)) {
    if (*(int *)(pass + 0x478) < *(int *)(newSource + 0x160)) {
      *(int *)(newSource + 0x160) = *(int *)(newSource + 0x160) + 1;
    }
    else {
      *(int *)(newSource + 0x160) = *(int *)(pass + 0x478) + 1;
    }
    if (*(int *)(pass + 0x478) < *(int *)(newSource2 + 0x160)) {
      *(int *)(newSource2 + 0x160) = *(int *)(newSource2 + 0x160) + 1;
    }
    else {
      *(int *)(newSource2 + 0x160) = *(int *)(pass + 0x478) + 1;
    }
    *(undefined4 *)(newSource2 + 0x9c) = 0;
    saturate = inst1[0x48];
    useCount = IRInst__useCount(inst,pass);
    sourceDef4 = IRInst__getOperandSource(inst1,1);
    operandRecord3 = IRInst__getOperandRecord(inst1,1);
    mergedSelectWord = *(undefined4 *)(operandRecord3 + 0x10);
    operandRecord3 = IRInst__getOperandRecord(inst1,0);
    firstWrittenComponentResult = SelectWord__firstWrittenComponent(*(undefined4 *)(operandRecord3 + 0x10));
    operandRecord4 = IRInst__getOperandRecord(inst1,1);
    fillComponentByte = *(undefined1 *)(firstWrittenComponentResult + operandRecord4 + 0x10);
    countdownC = 4;
    loopIndexC = 0;
    do {
      if (*(char *)((int)&mergedDestSelect + loopIndexC) == '\0') {
        if (*literalCursorA == 0.0) {
          *(undefined1 *)((int)&mergedSelectWord + loopIndexC) = fillComponentByte;
        }
        else if (*(char *)((int)&mergedSelectWord + loopIndexC) == '\x04') {
          *(char *)((int)&mergedSelectWord + loopIndexC) = (char)loopIndexC;
        }
      }
      else {
        *(undefined1 *)((int)&mergedSelectWord + loopIndexC) = 4;
      }
      loopIndexC = loopIndexC + 1;
      literalCursorA = literalCursorA + 1;
      countdownC = countdownC + -1;
    } while (countdownC != 0);
    inst2FlagsB = inst2[5];
    extraSourceB = 0;
    source1Flags2 = inst1[0x2e];
    source1Flags3 = inst3[0x2e];
    if ((inst2FlagsB & 0x200) != 0) {
      extraSourceB = IRInst__getOperandSource(inst2,inst2[0x21]);
      inst2FlagsB = inst2[5];
    }
    lastOperandBuf[2] = 0;
    lastOperandBuf[0] = 0;
    lastOperandBuf[1] = 0;
    if ((inst2FlagsB & 0x200) != 0) {
      IRInst__readLastOperand(inst2,lastOperandBufPtr);
    }
    afterInst = (int *)inst[1];
    instFlags = inst[5];
    destRegisterOffset = inst[0x26];
    destRegister = inst[0x25];
    instWriteMask = inst[3];
    if (inst2 == afterInst) {
      afterInst = (int *)inst2[1];
    }
    DList__unlink(inst);
    IRInst__reinitAsTrinary(inst,0x14,*(undefined4 *)(pass + 8));
    inst[0x25] = destRegister;
    inst[0x26] = destRegisterOffset;
    if ((instFlags & 2) != 0) {
      inst[5] = inst[5] | 2;
    }
    inst[3] = instWriteMask;
    inst[0x27] = mergedDestSelect;
    inst[0x49] = 0;
    inst[0x48] = saturate;
    IRInst__setOperandSource(inst,1,sourceDef4,0,*(undefined4 *)(pass + 8));
    selectWordB = mergedSelectWord;
    operandRecord4 = IRInst__getOperandRecord(inst,1);
    *(undefined4 *)(operandRecord4 + 0x10) = selectWordB;
    IROperand__setModifierBits(inst + 0x29,1,source1Flags2 & 1);
    IROperand__setModifierBits(inst + 0x29,2,source1Flags2 >> 1 & 1);
    IRInst__setOperandSource(inst,2,newSource,0,*(undefined4 *)(pass + 8));
    selectWordC = newSelectA;
    operandRecord = IRInst__getOperandRecord(inst,2);
    *(undefined4 *)(operandRecord + 0x10) = selectWordC;
    IRInst__setOperandSource(inst,3,newSource2,0,*(undefined4 *)(pass + 8));
    selectWordD = newSelectB;
    operandRecord = IRInst__getOperandRecord(inst,3);
    *(undefined4 *)(operandRecord + 0x10) = selectWordD;
    IROperand__setModifierBits(inst + 0x35,1,source1Flags3 & 1);
    IROperand__setModifierBits(inst + 0x35,2,source1Flags3 >> 1 & 1);
    inst[0x58] = useCount + *(int *)(pass + 0x478);
    if (extraSourceB != 0) {
      IRInst__setLastOperandFromRecord(inst,lastOperandBufPtr,0,*(undefined4 *)(pass + 8));
      if (*(int *)(pass + 0x478) < *(int *)(extraSourceB + 0x160)) {
        *(int *)(extraSourceB + 0x160) = *(int *)(extraSourceB + 0x160) + 1;
      }
      else {
        *(int *)(extraSourceB + 0x160) = *(int *)(pass + 0x478) + 1;
      }
    }
    Block__insertInstAfter(afterInst[0x56],afterInst,inst);
    IRInst__dropCounterAndDeleteIfUnused(inst2,*(undefined4 *)(pass + 8));
    return 1;
  }
  return 1;
}

/* Inst__collapseIntoExtraSourceDispatch @ 0x162cc0 (316 bytes) */
int Inst__collapseIntoExtraSourceDispatch(inst, program)
  int *inst;
  int program;
{
  int collapseResult;
  undefined4 operandVReg;
  
  collapseResult = (**(code **)(*inst + 100))(inst,program);
  if ((((collapseResult != 0) || (*(int *)(inst[0x22] + 8) == 0x13)) && ((inst[5] & 0x200U) != 0)) &&
     ((*(uint *)(*(int *)(*(int *)(program + 8) + 0x30c) + 8) & 0x100) != 0)) {
    operandVReg = IRInst__getOperandSource(inst,inst[0x21]);
    collapseResult = ((int (*)())Inst__mergeSplatSourceInsts_00161748)(inst,operandVReg,program);
    if (((((collapseResult != 0) || (collapseResult = Inst__mergeSplatSourceInsts_00151a74(inst,operandVReg,program), collapseResult != 0)) ||
         ((collapseResult = Inst__mergeSplatSourceInsts_001524b8(inst,operandVReg,program), collapseResult != 0 ||
          ((collapseResult = Inst__mergeSplatSourceInsts_00151370(inst,operandVReg,program), collapseResult != 0 ||
           (collapseResult = Inst__mergeMulWithSharedConstant_001541f0(inst,operandVReg,program), collapseResult != 0)))))) ||
        (collapseResult = Inst__mergeAddWithSharedConstant_00152ea8(inst,operandVReg,program), collapseResult != 0)) ||
       (collapseResult = ((int (*)())Inst__mergeSplatSourceInsts_001621c8)(inst,operandVReg,program), collapseResult != 0)) {
      return 1;
    }
  }
  return 0;
}

/* Inst__collapseWithChainedSource @ 0x162dfc (1532 bytes) */
int Inst__collapseWithChainedSource(instSlot, skipCompatCheck, pass)
  int *instSlot;
  int skipCompatCheck;
  int pass;
{
  int inst4;
  int newSource;
  int inst3;
  int operandIndex3;
  int operandIndex2;
  int operandIndex;
  int inst2;
  int inst;
  int *operandVReg;
  bool moreComponents;
  int operandLoopIndexC;
  int sourceDef2;
  int loopIndex;
  int operandRecord;
  int *chainedSource;
  int initIndexOrResult;
  int vcall100Result;
  int operandCount;
  int loopIndex2;
  int sourceDef3;
  int countdown2;
  int operandRecord2;
  int *permutationOrSelectCursor;
  int *target;
  uint operandModifierBits;
  undefined4 selectWordToStore;
  int operandIndex4;
  undefined1 *newSelectBytePtr;
  undefined4 *newSelectCursor;
  int countdownOrIndex;
  undefined4 chainedDestSelect;
  undefined4 instDestSelect;
  undefined4 chainedOperandSelect;
  undefined4 mergedOperandSelect;
  undefined4 newDestSelect;
  undefined4 newExtraSelect;
  undefined4 instOperandSelect;
  int operandPermutation [6];
  undefined4 newOperandSelects [10];
  
  inst = OpcodeTraits__flag1WithoutFlag7(*(undefined4 *)(pass + 8),*instSlot);
  if ((inst != 0) && (inst = *instSlot, (*(uint *)(inst + 0x14) & 0x200) != 0)) {
    chainedSource = (int *)IRInst__getOperandSource(inst,*(undefined4 *)(inst + 0x84));
    if (*(int *)(*(int *)(*instSlot + 0x88) + 8) == *(int *)(chainedSource[0x22] + 8)) {
      operandRecord = IRInst__getOperandRecord(*instSlot,0);
      instDestSelect = *(undefined4 *)(operandRecord + 0x10);
      operandRecord2 = IRInst__getOperandRecord(chainedSource,0);
      loopIndex = 0;
      chainedDestSelect = *(undefined4 *)(operandRecord2 + 0x10);
      countdown2 = 4;
      do {
        if ((*(char *)((int)&instDestSelect + loopIndex) != '\x01') &&
           (*(char *)((int)&chainedDestSelect + loopIndex) != '\x01')) {
          return 0;
        }
        loopIndex = loopIndex + 1;
        countdown2 = countdown2 + -1;
      } while (countdown2 != 0);
      inst2 = *instSlot;
      if ((*(int *)(inst2 + 0x120) == chainedSource[0x48]) && (*(int *)(inst2 + 0x124) == chainedSource[0x49])) {
        if (skipCompatCheck == 0) {
          inst2 = Inst__destSelectsCompatible(inst2,chainedSource,pass);
          if (inst2 == 0) {
            return 0;
          }
          inst2 = *instSlot;
        }
        countdownOrIndex = 5;
        initIndexOrResult = 0;
        permutationOrSelectCursor = operandPermutation;
        do {
          *permutationOrSelectCursor = initIndexOrResult;
          permutationOrSelectCursor = permutationOrSelectCursor + 1;
          initIndexOrResult = initIndexOrResult + 1;
          countdownOrIndex = countdownOrIndex + -1;
        } while (countdownOrIndex != 0);
        inst2 = OpcodeTraits__flagBit0(*(undefined4 *)(*(int *)(inst2 + 0x88) + 8),
                             *(undefined4 *)(pass + 8));
        if (inst2 != 0) {
          sourceDef2 = IRInst__getOperandSource(*instSlot,1);
          initIndexOrResult = IRInst__getOperandSource(chainedSource,2);
          if (sourceDef2 == initIndexOrResult) {
            sourceDef2 = IRInst__getOperandSource(*instSlot,2);
            initIndexOrResult = IRInst__getOperandSource(chainedSource,1);
            if (sourceDef2 == initIndexOrResult) {
              operandPermutation[1] = 2;
              operandPermutation[2] = 1;
            }
          }
        }
        for (operandIndex = 1; initIndexOrResult = (**(code **)(*(int *)*instSlot + 0x14))((int *)*instSlot),
            operandIndex <= initIndexOrResult; operandIndex = operandIndex + 1) {
          sourceDef3 = IRInst__getOperandSource(*instSlot,operandIndex);
          operandIndex4 = operandPermutation[operandIndex];
          countdownOrIndex = IRInst__getOperandSource(chainedSource,operandIndex4);
          if (sourceDef3 != countdownOrIndex) {
            return 0;
          }
          operandModifierBits = *(uint *)(operandIndex * 0x18 + *instSlot + 0xa0);
          if ((operandModifierBits & 1) != (chainedSource[operandIndex4 * 6 + 0x28] & 1U)) {
            return 0;
          }
          if ((operandModifierBits >> 1 & 1) != ((uint)chainedSource[operandIndex4 * 6 + 0x28] >> 1 & 1)) {
            return 0;
          }
          operandVReg = (int *)IRInst__getOperandSource(*instSlot,operandIndex);
          initIndexOrResult = (**(code **)(*operandVReg + 0x48))(operandVReg);
          if (initIndexOrResult != 0) {
            operandRecord2 = IRInst__getOperandRecord(*instSlot,operandIndex);
            instOperandSelect = *(undefined4 *)(operandRecord2 + 0x10);
            operandRecord2 = IRInst__getOperandRecord(chainedSource,operandIndex4);
            chainedOperandSelect = *(undefined4 *)(operandRecord2 + 0x10);
            target = *(int **)(*(int *)(pass + 8) + 0x30c);
            initIndexOrResult = (**(code **)(*target + 0x100))(target,&instOperandSelect);
            if (initIndexOrResult != 0) {
              target = *(int **)(*(int *)(pass + 8) + 0x30c);
              initIndexOrResult = (**(code **)(*target + 0x100))(target,&chainedOperandSelect);
              if (initIndexOrResult != 0) {
                loopIndex2 = 0;
                mergedOperandSelect = instOperandSelect;
                countdownOrIndex = 4;
                do {
                  if (*(char *)(loopIndex2 + (int)&chainedOperandSelect) == '\x04') {
                    *(undefined1 *)(loopIndex2 + (int)&chainedOperandSelect) =
                         *(undefined1 *)((int)&mergedOperandSelect + loopIndex2);
                  }
                  loopIndex2 = loopIndex2 + 1;
                  countdownOrIndex = countdownOrIndex + -1;
                } while (countdownOrIndex != 0);
                target = *(int **)(*(int *)(pass + 8) + 0x30c);
                initIndexOrResult = (**(code **)(*target + 0x100))(target,&chainedOperandSelect);
                if (initIndexOrResult == 0) {
                  return 0;
                }
              }
            }
          }
        }
        operandRecord = IRInst__getOperandRecord(*instSlot,0);
        newSelectCursor = newOperandSelects;
        newDestSelect = *(undefined4 *)(operandRecord + 0x10);
        for (operandIndex2 = 1; initIndexOrResult = (**(code **)(*(int *)*instSlot + 0x14))((int *)*instSlot),
            operandIndex2 <= initIndexOrResult; operandIndex2 = operandIndex2 + 1) {
          initIndexOrResult = IRInst__getOperandRecord(*instSlot,operandIndex2);
          *newSelectCursor = *(undefined4 *)(initIndexOrResult + 0x10);
          newSelectCursor = newSelectCursor + 1;
        }
        loopIndex = 0;
        do {
          operandRecord2 = IRInst__getOperandRecord(chainedSource,0);
          if (*(char *)(loopIndex + operandRecord2 + 0x10) != '\x01') {
            operandRecord2 = IRInst__getOperandRecord(chainedSource,0);
            countdownOrIndex = 1;
            permutationOrSelectCursor = operandPermutation;
            *(undefined1 *)((int)&newDestSelect + loopIndex) = *(undefined1 *)(loopIndex + operandRecord2 + 0x10);
            newSelectBytePtr = (undefined1 *)((int)newOperandSelects + loopIndex);
            while( true ) {
              permutationOrSelectCursor = permutationOrSelectCursor + 1;
              operandCount = (**(code **)(*chainedSource + 0x14))(chainedSource);
              if (operandCount < countdownOrIndex) break;
              countdownOrIndex = countdownOrIndex + 1;
              operandRecord2 = IRInst__getOperandRecord(chainedSource,*permutationOrSelectCursor);
              *newSelectBytePtr = *(undefined1 *)(loopIndex + operandRecord2 + 0x10);
              newSelectBytePtr = newSelectBytePtr + 4;
            }
          }
          moreComponents = loopIndex != 3;
          loopIndex = loopIndex + 1;
        } while (moreComponents);
        loopIndex2 = 0;
        operandRecord = IRInst__getOperandRecord(*instSlot,*(undefined4 *)(*instSlot + 0x84));
        newExtraSelect = *(undefined4 *)(operandRecord + 0x10);
        do {
          operandRecord = IRInst__getOperandRecord(chainedSource,0);
          if (*(char *)(loopIndex2 + operandRecord + 0x10) != '\x01') {
            *(undefined1 *)((int)&newExtraSelect + loopIndex2) = 4;
          }
          moreComponents = loopIndex2 != 3;
          loopIndex2 = loopIndex2 + 1;
        } while (moreComponents);
        operandLoopIndexC = 1;
        newSelectCursor = newOperandSelects;
        while( true ) {
          initIndexOrResult = (**(code **)(*(int *)*instSlot + 0x14))((int *)*instSlot);
          if (initIndexOrResult < operandLoopIndexC) {
            newSelectCursor = newOperandSelects;
            *(undefined4 *)(*instSlot + 0x9c) = newDestSelect;
            for (operandIndex3 = 1; initIndexOrResult = (**(code **)(*(int *)*instSlot + 0x14))((int *)*instSlot),
                operandIndex3 <= initIndexOrResult; operandIndex3 = operandIndex3 + 1) {
              selectWordToStore = *newSelectCursor;
              initIndexOrResult = IRInst__getOperandRecord(*instSlot,operandIndex3);
              newSelectCursor = newSelectCursor + 1;
              *(undefined4 *)(initIndexOrResult + 0x10) = selectWordToStore;
            }
            if ((chainedSource[5] & 0x200U) == 0) {
              inst3 = *instSlot;
              IRInst__setOperandSource(inst3,*(undefined4 *)(inst3 + 0x84),0,0,*(undefined4 *)(pass + 8));
              *(int *)(inst3 + 0x84) = *(int *)(inst3 + 0x84) + -1;
              *(uint *)(inst3 + 0x14) = *(uint *)(inst3 + 0x14) & 0xfffffdff;
              return 1;
            }
            newSource = IRInst__getOperandSource(chainedSource,chainedSource[0x21]);
            IRInst__setExtraOperandSource(*instSlot,newSource,0,*(undefined4 *)(pass + 8));
            selectWordToStore = newExtraSelect;
            inst4 = *instSlot;
            if (*(int *)(inst4 + 0x84) == 0) {
              *(undefined4 *)(inst4 + 0x9c) = newExtraSelect;
            }
            else {
              inst4 = IRInst__getOperandRecord(inst4,*(int *)(inst4 + 0x84));
              *(undefined4 *)(inst4 + 0x10) = selectWordToStore;
            }
            if (*(int *)(newSource + 0x160) <= *(int *)(pass + 0x478)) {
              *(int *)(newSource + 0x160) = *(int *)(pass + 0x478) + 1;
              return 1;
            }
            *(int *)(newSource + 0x160) = *(int *)(newSource + 0x160) + 1;
            return 1;
          }
          target = *(int **)(*(int *)(pass + 8) + 0x30c);
          vcall100Result = (**(code **)(*target + 0x100))(target,newSelectCursor);
          if (vcall100Result == 0) break;
          operandLoopIndexC = operandLoopIndexC + 1;
          newSelectCursor = newSelectCursor + 1;
        }
      }
    }
  }
  return 0;
}

/* Inst__tryCollapseSimilar @ 0x1633f8 (128 bytes) */
int Inst__tryCollapseSimilar(inst, pass, staleArg3, staleArg4, staleArg5, staleArg6, staleArg7)
  int inst;
  int pass;
  undefined4 staleArg3;
  undefined4 staleArg4;
  undefined4 staleArg5;
  undefined4 staleArg6;
  undefined4 staleArg7;
{
  unsigned int ghidra_home[8] = { inst, pass, staleArg3, staleArg4, staleArg5, staleArg6, staleArg7, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  int callResult;
  undefined4 inst1;
  
  inst1 = 0;
  (*(int *)((unsigned char *)ghidra_home + 0)) = inst;
  if ((*(uint *)(inst + 0x14) & 0x200) != 0) {
    inst1 = IRInst__getOperandSource(inst,*(undefined4 *)(inst + 0x84));
  }
  callResult = ((int (*)())Inst__collapseWithChainedSource)(&(*(unsigned int *)((unsigned char *)ghidra_home + 0)),0,pass);
  if (callResult != 0) {
    *(int *)(pass + 0x1fc) = *(int *)(pass + 0x1fc) + 1;
    IRInst__dropCounterAndDeleteIfUnused(inst1,*(undefined4 *)(pass + 8));
  }
  return callResult != 0;
}

/* Inst__hoistScalarMulOutOfDot @ 0x163478 (1308 bytes) */
int Inst__hoistScalarMulOutOfDot(consumer, consumerSrcIndex, inst, program)
  undefined4 consumer;
  undefined4 consumerSrcIndex;
  int *inst;
  int program;
{
  undefined4 scalarOperandIndex;
  undefined4 vectorOperandIndex;
  int lanesLeft2;
  int newDot;
  int scalarDef;
  int isSplatResult;
  int mulSelectRecord;
  int savedSaturate;
  int savedResultScale;
  int mulOperandRecord;
  int laneIndex2;
  int newDotRecord;
  int laneIndex;
  int mulInst;
  int srcCountBound;
  bool moreLanes;
  int laneScan;
  int operandRecord;
  int singleUse;
  int vectorDef;
  int *newMul;
  undefined1 scalarSelectByte;
  undefined4 src2SelectWord;
  undefined4 src1SelectWord;
  undefined4 compiler;
  int dotOpcode;
  undefined4 result;
  int nextNode;
  int lanesLeft;
  /* the stock frame slots of this function as ONE object (#323), members at their stock offsets (struct offset = stock distance below the caller r1 + 152; base -152); size, alignment and place as the link step's ghidra_frame array. The names below are views of the object (rewrites.mirror_frame writes the same expressions): */
  struct {
    int destSelectWordSlot;   /* -0x98 */
    undefined4 scalarSelectSlot;   /* -0x94 */
    undefined4 mulVectorSelectSlot;   /* -0x90 */
    undefined4 dotOperandSelectSlot;   /* -0x8c */
    undefined1 pad_10 [12];
    undefined4 lastOperandRecordSlot;   /* -0x7c */
    int lastOperandSourceSlot;   /* -0x78 */
    undefined1 pad_24 [12];
    undefined4 lastOperandRecord5Slot;   /* -0x68 */
    undefined1 tail_pad [68];
  } fr __attribute__((aligned(8)));
  #define destSelectWord (*((int *)((char *)&fr + 0)))
  #define scalarSelect (*((unsigned int *)((char *)&fr + 4)))
  #define mulVectorSelect (*((unsigned int *)((char *)&fr + 8)))
  #define dotOperandSelect (*((unsigned int *)((char *)&fr + 12)))
  #define lastOperandRecord (*((unsigned int *)((char *)&fr + 28)))
  #define lastOperandSource (*((int *)((char *)&fr + 32)))
  #define lastOperandRecord5 (*((unsigned int *)((char *)&fr + 48)))
  undefined4 savedCounters[3];
  
  compiler = *(undefined4 *)(program + 8);
  dotOpcode = *(int *)(inst[0x22] + 8);
  operandRecord = IRInst__getOperandRecord(inst,0);
  destSelectWord = *(int *)(operandRecord + 0x10);
  if ((dotOpcode - 0x1cU < 2) && (operandRecord = SelectWord__isSingleComponentConstant(destSelectWord), operandRecord != 0)) {
    result = 0;
    for (operandRecord = 1; srcCountBound = (**(code **)(*inst + 0x14))(inst), operandRecord <= srcCountBound;
        operandRecord = operandRecord + 1) {
      mulInst = IRInst__getOperandSource(inst,operandRecord);
      if ((((*(int *)(*(int *)(mulInst + 0x88) + 8) == 0x13) &&
           (singleUse = IRInst__hasSingleUse(mulInst,program), singleUse != 0)) && (*(int *)(mulInst + 0x124) == 0))
         && ((*(int *)(mulInst + 0x120) == 0 && ((*(uint *)(mulInst + 0x14) & 0x200) == 0)))) {
        mulSelectRecord = IRInst__getOperandRecord(mulInst,1);
        src1SelectWord = *(undefined4 *)(mulSelectRecord + 0x10);
        mulSelectRecord = IRInst__getOperandRecord(mulInst,2);
        src2SelectWord = *(undefined4 *)(mulSelectRecord + 0x10);
        isSplatResult = SelectWord__isSplat(src1SelectWord);
        if ((isSplatResult == 0) || (isSplatResult = SelectWord__isSplat(src2SelectWord), isSplatResult == 0)) {
          isSplatResult = SelectWord__isSplat(src1SelectWord);
          if (isSplatResult == 0) {
            isSplatResult = SelectWord__isSplat(src2SelectWord);
            if (isSplatResult == 0) goto endOfLoopBody;
            scalarDef = IRInst__getOperandSource(mulInst,2);
            vectorDef = IRInst__getOperandSource(mulInst,1);
            scalarOperandIndex = 2;
            scalarSelect = src2SelectWord;
            vectorOperandIndex = 1;
          }
          else {
            scalarDef = IRInst__getOperandSource(mulInst,1);
            scalarSelect = src1SelectWord;
            vectorDef = IRInst__getOperandSource(mulInst,2);
            scalarOperandIndex = 1;
            vectorOperandIndex = 2;
          }
          laneScan = 0;
          lanesLeft = 4;
          do {
            if (*(char *)((int)&scalarSelect + laneScan) != '\x04') {
              scalarSelectByte = *(undefined1 *)((int)&scalarSelect + laneScan);
              goto setMulOperandRecord;
            }
            laneScan = laneScan + 1;
            lanesLeft = lanesLeft + -1;
          } while (lanesLeft != 0);
          scalarSelectByte = 0;
setMulOperandRecord:
          mulOperandRecord = IRInst__getOperandRecord(mulInst,vectorOperandIndex);
          mulVectorSelect = *(undefined4 *)(mulOperandRecord + 0x10);
          mulOperandRecord = IRInst__getOperandRecord(inst,operandRecord);
          dotOperandSelect = *(undefined4 *)(mulOperandRecord + 0x10);
          *(int *)(program + 0x284) = *(int *)(program + 0x284) + 1;
          if (*(int *)(program + 0x478) < *(int *)(vectorDef + 0x160)) {
            *(int *)(vectorDef + 0x160) = *(int *)(vectorDef + 0x160) + 1;
          }
          else {
            *(int *)(vectorDef + 0x160) = *(int *)(program + 0x478) + 1;
          }
          if (*(int *)(program + 0x478) < *(int *)(scalarDef + 0x160)) {
            *(int *)(scalarDef + 0x160) = *(int *)(scalarDef + 0x160) + 1;
          }
          else {
            *(int *)(scalarDef + 0x160) = *(int *)(program + 0x478) + 1;
          }
          lastOperandRecord = 0;
          lastOperandSource = 0;
          lastOperandRecord5 = 0;
          if ((inst[5] & 0x200U) != 0) {
            IRInst__readLastOperand(inst,&lastOperandRecord);
            IRInst__setOperandSource(inst,inst[0x21],0,0,compiler);
            inst[0x21] = inst[0x21] + -1;
            inst[5] = inst[5] & 0xfffffdff;
          }
          savedCounters[0] = 0;
          savedCounters[1] = 0;
          savedCounters[2] = 0;
          IRInst__saveCounters(inst,&savedCounters[0],0xffffffff);
          savedResultScale = inst[0x49];
          savedSaturate = inst[0x48];
          inst[0x49] = 0;
          inst[0x48] = 0;
          nextNode = inst[2];
          DList__unlink(inst);
          newDot = IRInst__clone(inst,compiler,0);
          *(undefined4 *)(newDot + 0x98) = 0;
          *(undefined4 *)(newDot + 0x94) = *(undefined4 *)(newDot + 0x14c);
          newMul = (int *)IRInst__cloneInto(mulInst,inst,compiler,0);
          newMul[0x26] = 0;
          newMul[0x25] = newMul[0x53];
          IRInst__setOperandSource(newMul,vectorOperandIndex,newDot,0,compiler);
          IRInst__dropCounterAndDeleteIfUnused(mulInst,compiler);
          Block__insertInstBefore(*(undefined4 *)(nextNode + 0x158),nextNode,newDot);
          Block__insertInstAfter(*(undefined4 *)(newDot + 0x158),newDot,newMul);
          if ((operandRecord == 1) && (nextNode = IRInst__getOperandSource(newDot,2), mulInst == nextNode)) {
            IRInst__setOperandSource(newDot,2,vectorDef,0,compiler);
          }
          IRInst__setOperandSource(newDot,operandRecord,vectorDef,0,compiler);
          lanesLeft2 = 4;
          laneIndex = 0;
          do {
            if (*(byte *)((int)&dotOperandSelect + laneIndex) != 4) {
              *(undefined1 *)((int)&dotOperandSelect + laneIndex) =
                   *(undefined1 *)((int)&mulVectorSelect + (uint)*(byte *)((int)&dotOperandSelect + laneIndex));
            }
            src1SelectWord = dotOperandSelect;
            laneIndex = laneIndex + 1;
            lanesLeft2 = lanesLeft2 + -1;
          } while (lanesLeft2 != 0);
          if (operandRecord == 0) {
            *(undefined4 *)(newDot + 0x9c) = dotOperandSelect;
          }
          else {
            newDotRecord = IRInst__getOperandRecord(newDot,operandRecord);
            *(undefined4 *)(newDotRecord + 0x10) = src1SelectWord;
          }
          *(int *)(newDot + 0x160) = *(int *)(program + 0x478) + 1;
          if (lastOperandSource != 0) {
            IRInst__setLastOperandFromRecord(newMul,&lastOperandRecord,0,compiler);
          }
          IRInst__restoreCounters(newMul,&savedCounters[0]);
          newMul[0x48] = savedSaturate;
          newMul[0x49] = savedResultScale;
          laneIndex2 = 0;
          newMul[0x27] = destSelectWord;
          do {
            if (*(char *)((int)&destSelectWord + laneIndex2) == '\x01') {
              (**(code **)(*newMul + 0x88))(newMul,1,laneIndex2,4);
              (**(code **)(*newMul + 0x88))(newMul,2,laneIndex2,4);
            }
            else {
              (**(code **)(*newMul + 0x88))(newMul,scalarOperandIndex,laneIndex2,scalarSelectByte);
              (**(code **)(*newMul + 0x88))(newMul,vectorOperandIndex,laneIndex2,laneIndex2);
            }
            moreLanes = laneIndex2 != 3;
            laneIndex2 = laneIndex2 + 1;
          } while (moreLanes);
          result = 1;
        }
      }
endOfLoopBody: ;
    }
  }
  else {
    result = 0;
  }
  return result;
}
#undef destSelectWord
#undef scalarSelect
#undef mulVectorSelect
#undef dotOperandSelect
#undef lastOperandRecord
#undef lastOperandSource
#undef lastOperandRecord5

/* Inst__mergeMovAndMadByLanes @ 0x163994 (3864 bytes) */
int Inst__mergeMovAndMadByLanes(node, pass)
  int node;
  int pass;
{
  int laneE;
  int laneD;
  int newSrcIndexB;
  int selectLaneB;
  int srcCountB;
  int laneC;
  int isMixB;
  int laneB;
  int newSrcIndexA;
  int selectLaneA;
  int srcCountA;
  int laneA;
  int isMixA;
  int *mergedInst;
  uint useIndex;
  uint useCount;
  uint trackUseLists;
  int lanesLeft3;
  int madSrc1Resolved;
  int lanesLeft2;
  int laneScan5;
  int laneScan4;
  int laneScan3;
  int movSrcResolved;
  int isMixResult2;
  int laneScan2;
  int laneScan;
  int isMixResult;
  int srcIndexB;
  int selectedLane;
  int srcIndexA;
  int allocatedRegister;
  int prevNode;
  int movInst;
  bool foundConstant;
  int uniformSourceConstant;
  int hasSingleUse;
  int firstUnwrittenComponentResult;
  int splitRgbAlphaEnabled;
  int sourceDef;
  int operandRecord2;
  int sourceDef2;
  int operandRecord4;
  int sourceDef3;
  int operandRecord;
  int operandRecord3;
  bool moreLanes;
  bool moreLanes2;
  int movDepthAboveBase;
  int madInst;
  int *operandVReg;
  int madSrc2Resolved;
  int madSrc3Resolved;
  int *madSrcA;
  int *madSrcB;
  uint madSrc2Negate;
  int *vectorSlot;
  uint movAbs;
  undefined4 matchedSrcIndex;
  undefined4 otherIndexA;
  undefined4 otherIndexB;
  undefined4 compilerArg;
  uint madSrc1Negate;
  uint movNegate;
  int nodeOpcode;
  uint *useVector;
  int extraOpcode;
  int lanesLeft;
  float literalValue;
  /* the stock frame slots of this function as ONE object (#323), members at their stock offsets (struct offset = stock distance below the caller r1 + 184; base -184); size, alignment and place as the link step's ghidra_frame array. The names below are views of the object (rewrites.mirror_frame writes the same expressions): */
  struct {
    undefined4 extraSourceSelectSlot;   /* -0xb8 */
    undefined4 movDestSelectSlot;   /* -0xb4 */
    undefined4 madDestSelectSlot;   /* -0xb0 */
    undefined4 madOtherSelectBSlot;   /* -0xac */
    int mergedDestSelectSlot;   /* -0xa8 */
    undefined4 movSrc1SelectSlot;   /* -0xa4 */
    undefined4 madOtherSelectASlot;   /* -0xa0 */
    undefined4 lastOperandRecordSlot;   /* -0x9c */
    int lastOperandSourceSlot;   /* -0x98 */
    undefined1 pad_24 [12];
    undefined4 lastOperandRecord5Slot;   /* -0x88 */
    undefined1 tail_pad [68];
  } fr __attribute__((aligned(8)));
  #define extraSourceSelect (*((unsigned int *)((char *)&fr + 0)))
  #define movDestSelect (*((unsigned int *)((char *)&fr + 4)))
  #define madDestSelect (*((unsigned int *)((char *)&fr + 8)))
  #define madOtherSelectB (*((unsigned int *)((char *)&fr + 12)))
  #define mergedDestSelect (*((int *)((char *)&fr + 16)))
  #define movSrc1Select (*((unsigned int *)((char *)&fr + 20)))
  #define madOtherSelectA (*((unsigned int *)((char *)&fr + 24)))
  #define lastOperandRecord (*((unsigned int *)((char *)&fr + 28)))
  #define lastOperandSource (*((int *)((char *)&fr + 32)))
  #define lastOperandRecord5 (*((unsigned int *)((char *)&fr + 48)))
  struct { int header; float value; } uniformConstant;
  
  if ((*(uint *)(node + 0x14) & 0x200) == 0) {
    return 0;
  }
  sourceDef2 = IRInst__getOperandSource(node,*(undefined4 *)(node + 0x84));
  if (sourceDef2 == 0) {
    return 0;
  }
  if ((*(uint *)(*(int *)(*(int *)(pass + 8) + 0x30c) + 8) & 0x100) == 0) {
    return 0;
  }
  nodeOpcode = *(int *)(*(int *)(node + 0x88) + 8);
  extraOpcode = *(int *)(*(int *)(sourceDef2 + 0x88) + 8);
  operandRecord2 = IRInst__getOperandRecord(node,*(undefined4 *)(node + 0x84));
  extraSourceSelect = *(undefined4 *)(operandRecord2 + 0x10);
  if (nodeOpcode == 0x31) {
    if (extraOpcode != 0x14) {
      return 0;
    }
    operandRecord2 = IRInst__getOperandRecord(node,0);
    laneScan = 0;
    uniformConstant.header = *(undefined4 *)(operandRecord2 + 0x10);
    lanesLeft = 4;
    do {
      if (*(char *)((int)&extraSourceSelect + laneScan) == '\x04') {
        if (*(char *)((int)&uniformConstant.header + laneScan) == '\0') {
          *(char *)((int)&extraSourceSelect + laneScan) = (char)laneScan;
        }
      }
      else {
        *(undefined1 *)((int)&extraSourceSelect + laneScan) = 4;
      }
      laneScan = laneScan + 1;
      lanesLeft = lanesLeft + -1;
      madInst = sourceDef2;
      movInst = node;
    } while (lanesLeft != 0);
  }
  else {
    if (nodeOpcode != 0x14) {
      return 0;
    }
    madInst = node;
    movInst = sourceDef2;
    if (extraOpcode != 0x31) {
      return 0;
    }
  }
  if (*(int *)(movInst + 0x120) != *(int *)(madInst + 0x120)) {
    return 0;
  }
  if (*(int *)(movInst + 0x124) != *(int *)(madInst + 0x124)) {
    return 0;
  }
  operandRecord = IRInst__getOperandRecord(movInst,0);
  movDestSelect = *(int *)(operandRecord + 0x10);
  operandRecord = IRInst__getOperandRecord(madInst,0);
  madDestSelect = *(undefined4 *)(operandRecord + 0x10);
  splitRgbAlphaEnabled = Compiler__isOptionEnabled(*(undefined4 *)(pass + 8),0x30);
  if (splitRgbAlphaEnabled != 0) {
    if ((char)movDestSelect == '\0') {
      return 0;
    }
    if ((char)madDestSelect == '\0') {
      return 0;
    }
  }
  laneScan2 = 0;
  lanesLeft2 = 4;
  do {
    if ((*(char *)((int)&movDestSelect + laneScan2) != '\x01') &&
       (*(char *)((int)&madDestSelect + laneScan2) != '\x01')) {
      return 0;
    }
    laneScan2 = laneScan2 + 1;
    lanesLeft2 = lanesLeft2 + -1;
  } while (lanesLeft2 != 0);
  operandVReg = (int *)IRInst__getOperandSource(movInst,1);
  isMixResult2 = (**(code **)(*operandVReg + 0x60))(operandVReg);
  if (isMixResult2 != 0) {
    return 0;
  }
  movSrcResolved = IRInst__getOperandSourceThroughMix(movInst,1);
  madSrc1Resolved = IRInst__getOperandSourceThroughMix(madInst,1);
  madSrc2Resolved = IRInst__getOperandSourceThroughMix(madInst,2);
  madSrc3Resolved = IRInst__getOperandSourceThroughMix(madInst,3);
  madSrc1Negate = *(uint *)(madInst + 0xb8) & 1;
  madSrc2Negate = *(uint *)(madInst + 0xd0) & 1;
  movNegate = *(uint *)(movInst + 0xb8) & 1;
  movAbs = *(uint *)(movInst + 0xb8) >> 1 & 1;
  if ((movSrcResolved == madSrc1Resolved) && ((*(uint *)(madInst + 0xb8) >> 1 & 1) == movAbs)) {
    if (movNegate == 0) {
      if (madSrc1Negate != madSrc2Negate) goto checkMovSrcResolved;
    }
    else if (madSrc1Negate == madSrc2Negate) goto checkMovSrcResolved;
    matchedSrcIndex = 1;
    literalValue = 1.0;
    otherIndexA = 2;
    otherIndexB = 3;
  }
  else {
checkMovSrcResolved:
    if ((movSrcResolved == madSrc2Resolved) && ((*(uint *)(madInst + 0xd0) >> 1 & 1) == movAbs)) {
      if (movNegate == 0) {
        if (madSrc1Negate != madSrc2Negate) goto checkMovSrcResolved2;
      }
      else if (madSrc1Negate == madSrc2Negate) goto checkMovSrcResolved2;
      matchedSrcIndex = 2;
      literalValue = 1.0;
      otherIndexA = 1;
      otherIndexB = 3;
    }
    else {
checkMovSrcResolved2:
      if (movSrcResolved != madSrc3Resolved) {
        return 0;
      }
      if ((*(uint *)(madInst + 0xe8) >> 1 & 1) != movAbs) {
        return 0;
      }
      if ((*(uint *)(madInst + 0xe8) & 1) != movNegate) {
        return 0;
      }
      matchedSrcIndex = 3;
      literalValue = 0.0;
      otherIndexA = 1;
      otherIndexB = 2;
    }
  }
  lastOperandRecord5 = 0;
  lastOperandRecord = 0;
  lastOperandSource = 0;
  if ((*(uint *)(sourceDef2 + 0x14) & 0x200) != 0) {
    IRInst__readLastOperand(sourceDef2,&lastOperandRecord);
  }
  movDepthAboveBase = *(int *)(movInst + 0x160) - *(int *)(pass + 0x478);
  if (movDepthAboveBase < 0) {
    movDepthAboveBase = 0;
  }
  operandRecord = IRInst__getOperandRecord(movInst,1);
  movSrc1Select = *(undefined4 *)(operandRecord + 0x10);
  operandRecord = IRInst__getOperandRecord(madInst,otherIndexA);
  madOtherSelectA = *(undefined4 *)(operandRecord + 0x10);
  operandRecord = IRInst__getOperandRecord(madInst,otherIndexB);
  madOtherSelectB = *(undefined4 *)(operandRecord + 0x10);
  lanesLeft3 = 4;
  mergedDestSelect = movDestSelect;
  laneScan3 = 0;
  do {
    if (*(char *)((int)&madDestSelect + laneScan3) != '\x01') {
      *(char *)((int)&mergedDestSelect + laneScan3) = *(char *)((int)&madDestSelect + laneScan3);
    }
    laneScan3 = laneScan3 + 1;
    lanesLeft3 = lanesLeft3 + -1;
  } while (lanesLeft3 != 0);
  IRInst__dropCounterAndDeleteIfUnused(movInst,*(undefined4 *)(pass + 8));
  operandVReg = (int *)IRInst__getOperandSource(madInst,matchedSrcIndex);
  madSrcA = (int *)IRInst__getOperandSource(madInst,otherIndexA);
  madSrcB = (int *)IRInst__getOperandSource(madInst,otherIndexB);
  prevNode = *(int *)(node + 4);
  DList__unlink(node);
  if ((*(uint *)(madInst + 0x14) & 0x200) != 0) {
    compilerArg = *(undefined4 *)(pass + 8);
    trackUseLists = *(uint *)(pass + 0x30) >> 7 & 1;
    if (trackUseLists != 0) {
      sourceDef3 = IRInst__getOperandSource(madInst,*(undefined4 *)(madInst + 0x84));
      useVector = *(uint **)(sourceDef3 + 0x10);
      useCount = useVector[1];
      if (0 < (int)useCount) {
        useIndex = 0;
        do {
          if (useIndex < *useVector) {
            if (useCount <= useIndex) {
              _memset(useCount * 4 + useVector[2],0,(useIndex - useCount) * 4 + 4);
              useVector[1] = useIndex + 1;
            }
            vectorSlot = (int *)(useIndex * 4 + useVector[2]);
          }
          else {
            vectorSlot = (int *)Vector__elementRefGrow(useVector,useIndex);
          }
          if (madInst == *vectorSlot) {
            Vector__removeAt(useVector,useIndex);
            sourceDef3 = IRInst__getOperandSource(madInst,*(undefined4 *)(madInst + 0x84));
            *(int *)(sourceDef3 + 0x160) = *(int *)(sourceDef3 + 0x160) + -1;
            break;
          }
          useCount = useVector[1];
          useIndex = useIndex + 1;
        } while ((int)useIndex < (int)useCount);
      }
    }
    IRInst__setOperandSource(madInst,*(undefined4 *)(madInst + 0x84),0,trackUseLists,compilerArg);
    *(int *)(madInst + 0x84) = *(int *)(madInst + 0x84) + -1;
    *(uint *)(madInst + 0x14) = *(uint *)(madInst + 0x14) & 0xfffffdff;
  }
  mergedInst = (int *)IRInst__cloneInto(madInst,node,*(undefined4 *)(pass + 8),0);
  Block__insertInstAfter(*(undefined4 *)(prevNode + 0x158),prevNode,mergedInst);
  allocatedRegister = mergedInst[0x53];
  mergedInst[0x27] = mergedDestSelect;
  operandRecord2 = IRInst__getOperandRecord(mergedInst,0);
  *(int *)(operandRecord2 + 8) = allocatedRegister;
  isMixA = (**(code **)(*madSrcA + 0x60))(madSrcA);
  if (isMixA == 0) {
    madSrcA = (int *)IRLoadConst__vslot73(0xa2,*(undefined4 *)(pass + 8));
    Block__insertInstBefore(mergedInst[0x56],mergedInst,madSrcA);
    madSrcA[0x21] = 1;
    madSrcA[0x25] = madSrcA[0x53];
    madSrcA[0x26] = 0x36;
    madSrcA[0x27] = mergedDestSelect;
    sourceDef = IRInst__getOperandSource(mergedInst,otherIndexA);
    IRInst__setOperandSource(madSrcA,1,sourceDef,0,*(undefined4 *)(pass + 8));
    if (*(int *)(pass + 0x478) < *(int *)(sourceDef + 0x160)) {
      *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
    }
    else {
      *(int *)(sourceDef + 0x160) = *(int *)(pass + 0x478) + 1;
    }
    madSrcA[0x21] = 2;
    laneA = 0;
    ((void (*)())IRInst__makeLiteralVec4Float)(madSrcA,pass,2,literalValue,literalValue,literalValue,literalValue);
    do {
      if (*(char *)((int)&madDestSelect + laneA) != '\x01') {
        (**(code **)(*madSrcA + 0x88))(madSrcA,1,laneA,*(undefined1 *)((int)&madOtherSelectA + laneA));
        (**(code **)(*madSrcA + 0x88))(madSrcA,2,laneA,4);
        (**(code **)(*mergedInst + 0x88))(mergedInst,otherIndexA,laneA,laneA);
      }
      moreLanes = laneA != 3;
      laneA = laneA + 1;
    } while (moreLanes);
    laneA = 0;
    do {
      if (*(char *)((int)&movDestSelect + laneA) != '\x01') {
        (**(code **)(*madSrcA + 0x88))(madSrcA,1,laneA,4);
        (**(code **)(*madSrcA + 0x88))(madSrcA,2,laneA,laneA);
        (**(code **)(*mergedInst + 0x88))(mergedInst,otherIndexA,laneA,laneA);
      }
      moreLanes = laneA != 3;
      laneA = laneA + 1;
    } while (moreLanes);
    IRInst__setOperandSource(mergedInst,otherIndexA,madSrcA,0,*(undefined4 *)(pass + 8));
    madSrcA[0x58] = *(int *)(pass + 0x478) + 1;
  }
  else {
    hasSingleUse = IRInst__hasSingleUse(madSrcA,pass);
    if (hasSingleUse == 0) {
      madSrcA[0x58] = madSrcA[0x58] + -1;
      madSrcA = (int *)IRInst__clone(madSrcA,*(undefined4 *)(pass + 8),0);
      Block__insertInstBefore(*(undefined4 *)(node + 0x158),node,madSrcA);
      madSrcA[0x58] = *(int *)(pass + 0x478) + 1;
    }
    srcCountA = madSrcA[0x21];
    if (1 < srcCountA) {
      foundConstant = false;
      srcIndexA = 2;
      do {
        operandRecord2 = IRInst__getOperandRecord(madSrcA,0);
        uniformSourceConstant = IRInst__getUniformSourceConstant(madSrcA,srcIndexA,*(undefined4 *)(operandRecord2 + 0x10),&uniformConstant.header);
        if ((uniformSourceConstant != 0) && (literalValue == uniformConstant.value)) {
          selectLaneA = -1;
          laneScan4 = 0;
          do {
            operandRecord4 = IRInst__getOperandRecord(madSrcA,srcIndexA);
            if (*(char *)(laneScan4 + operandRecord4 + 0x10) != '\x04') {
              selectLaneA = laneScan4;
            }
            moreLanes2 = laneScan4 != 3;
            laneScan4 = laneScan4 + 1;
          } while (moreLanes2);
          laneScan4 = 0;
          do {
            if (*(char *)((int)&extraSourceSelect + laneScan4) != '\x04') {
              foundConstant = true;
              (**(code **)(*mergedInst + 0x88))(mergedInst,otherIndexA,laneScan4,selectLaneA);
            }
            moreLanes2 = laneScan4 != 3;
            laneScan4 = laneScan4 + 1;
          } while (moreLanes2);
          if (foundConstant) goto setIsMixB;
        }
        srcCountA = madSrcA[0x21];
        srcIndexA = srcIndexA + 1;
      } while (srcIndexA <= srcCountA);
      if (foundConstant) goto setIsMixB;
    }
    newSrcIndexA = srcCountA + 1;
    madSrcA[0x21] = newSrcIndexA;
    ((void (*)())IRInst__makeLiteralVec4Float)(madSrcA,pass,newSrcIndexA,literalValue,literalValue,literalValue,literalValue);
    operandRecord3 = IRInst__getOperandRecord(madSrcA,newSrcIndexA);
    *(undefined4 *)(operandRecord3 + 0x10) = 0x4040404;
    selectedLane = 0;
    do {
      operandRecord = IRInst__getOperandRecord(madSrcA,0);
      if (*(char *)(selectedLane + operandRecord + 0x10) != '\0') {
        (**(code **)(*madSrcA + 0x88))(madSrcA,newSrcIndexA,selectedLane,selectedLane);
        *(undefined1 *)((int)madSrcA + selectedLane + 0x9c) = 0;
        goto setLaneB;
      }
      moreLanes = selectedLane != 3;
      selectedLane = selectedLane + 1;
    } while (moreLanes);
    selectedLane = -1;
setLaneB:
    laneB = 0;
    do {
      if (*(char *)((int)&extraSourceSelect + laneB) != '\x04') {
        (**(code **)(*mergedInst + 0x88))(mergedInst,otherIndexA,laneB,selectedLane);
      }
      moreLanes = laneB != 3;
      laneB = laneB + 1;
    } while (moreLanes);
  }
setIsMixB:
  isMixB = (**(code **)(*madSrcB + 0x60))(madSrcB);
  if (isMixB == 0) {
    madSrcA = (int *)IRLoadConst__vslot73(0xa2,*(undefined4 *)(pass + 8));
    Block__insertInstBefore(mergedInst[0x56],mergedInst,madSrcA);
    madSrcA[0x21] = 1;
    madSrcA[0x25] = madSrcA[0x53];
    madSrcA[0x26] = 0x36;
    madSrcA[0x27] = mergedDestSelect;
    sourceDef = IRInst__getOperandSource(mergedInst,otherIndexB);
    IRInst__setOperandSource(madSrcA,1,sourceDef,0,*(undefined4 *)(pass + 8));
    if (*(int *)(pass + 0x478) < *(int *)(sourceDef + 0x160)) {
      *(int *)(sourceDef + 0x160) = *(int *)(sourceDef + 0x160) + 1;
    }
    else {
      *(int *)(sourceDef + 0x160) = *(int *)(pass + 0x478) + 1;
    }
    madSrcA[0x21] = 2;
    laneC = 0;
    ((void (*)())IRInst__makeLiteralVec4Float)(madSrcA,pass,2,0.0,0.0,0.0,0.0);
    do {
      if (*(char *)((int)&madDestSelect + laneC) != '\x01') {
        (**(code **)(*madSrcA + 0x88))(madSrcA,1,laneC,*(undefined1 *)((int)&madOtherSelectB + laneC));
        (**(code **)(*madSrcA + 0x88))(madSrcA,2,laneC,4);
        (**(code **)(*mergedInst + 0x88))(mergedInst,otherIndexB,laneC,laneC);
      }
      moreLanes = laneC != 3;
      laneC = laneC + 1;
    } while (moreLanes);
    laneC = 0;
    do {
      if (*(char *)((int)&movDestSelect + laneC) != '\x01') {
        (**(code **)(*madSrcA + 0x88))(madSrcA,1,laneC,4);
        (**(code **)(*madSrcA + 0x88))(madSrcA,2,laneC,laneC);
        (**(code **)(*mergedInst + 0x88))(mergedInst,otherIndexB,laneC,laneC);
      }
      moreLanes = laneC != 3;
      laneC = laneC + 1;
    } while (moreLanes);
    IRInst__setOperandSource(mergedInst,otherIndexB,madSrcA,0,*(undefined4 *)(pass + 8));
    madSrcA[0x58] = *(int *)(pass + 0x478) + 1;
  }
  else {
    hasSingleUse = IRInst__hasSingleUse(madSrcB,pass);
    if (hasSingleUse == 0) {
      madSrcB[0x58] = madSrcB[0x58] + -1;
      madSrcB = (int *)IRInst__clone(madSrcB,*(undefined4 *)(pass + 8),0);
      Block__insertInstBefore(*(undefined4 *)(node + 0x158),node,madSrcB);
      madSrcB[0x58] = *(int *)(pass + 0x478) + 1;
    }
    srcCountB = madSrcB[0x21];
    if (1 < srcCountB) {
      foundConstant = false;
      srcIndexB = 2;
      do {
        operandRecord2 = IRInst__getOperandRecord(madSrcB,0);
        uniformSourceConstant = IRInst__getUniformSourceConstant(madSrcB,srcIndexB,*(undefined4 *)(operandRecord2 + 0x10),&uniformConstant.header);
        if ((uniformSourceConstant != 0) && (uniformConstant.value == 0.0)) {
          selectLaneB = -1;
          laneScan5 = 0;
          do {
            operandRecord4 = IRInst__getOperandRecord(madSrcB,srcIndexB);
            if (*(char *)(laneScan5 + operandRecord4 + 0x10) != '\x04') {
              selectLaneB = laneScan5;
            }
            moreLanes2 = laneScan5 != 3;
            laneScan5 = laneScan5 + 1;
          } while (moreLanes2);
          laneScan5 = 0;
          do {
            if (*(char *)((int)&extraSourceSelect + laneScan5) != '\x04') {
              foundConstant = true;
              (**(code **)(*mergedInst + 0x88))(mergedInst,otherIndexB,laneScan5,selectLaneB);
            }
            moreLanes2 = laneScan5 != 3;
            laneScan5 = laneScan5 + 1;
          } while (moreLanes2);
          if (foundConstant) goto setLaneE;
        }
        srcCountB = madSrcB[0x21];
        srcIndexB = srcIndexB + 1;
      } while (srcIndexB <= srcCountB);
      if (foundConstant) goto setLaneE;
    }
    newSrcIndexB = srcCountB + 1;
    madSrcB[0x21] = newSrcIndexB;
    ((void (*)())IRInst__makeLiteralVec4Float)(madSrcB,pass,newSrcIndexB,0.0,0.0,0.0,0.0);
    operandRecord3 = IRInst__getOperandRecord(madSrcB,newSrcIndexB);
    *(undefined4 *)(operandRecord3 + 0x10) = 0x4040404;
    selectedLane = 0;
    do {
      operandRecord = IRInst__getOperandRecord(madSrcB,0);
      if (*(char *)(selectedLane + operandRecord + 0x10) != '\0') {
        (**(code **)(*madSrcB + 0x88))(madSrcB,newSrcIndexB,selectedLane,selectedLane);
        *(undefined1 *)((int)madSrcB + selectedLane + 0x9c) = 0;
        goto setLaneD;
      }
      moreLanes = selectedLane != 3;
      selectedLane = selectedLane + 1;
    } while (moreLanes);
    selectedLane = -1;
setLaneD:
    laneD = 0;
    do {
      if (*(char *)((int)&extraSourceSelect + laneD) != '\x04') {
        (**(code **)(*mergedInst + 0x88))(mergedInst,otherIndexB,laneD,selectedLane);
      }
      moreLanes = laneD != 3;
      laneD = laneD + 1;
    } while (moreLanes);
  }
setLaneE:
  laneE = 0;
  do {
    if (*(char *)((int)&movDestSelect + laneE) != '\x01') {
      isMixResult = (**(code **)(*operandVReg + 0x60))(operandVReg);
      if (isMixResult == 0) {
        (**(code **)(*mergedInst + 0x88))(mergedInst,matchedSrcIndex,laneE,*(undefined1 *)((int)&movSrc1Select + laneE))
        ;
      }
      else {
        operandRecord3 = IRInst__getOperandRecord(operandVReg,0);
        firstUnwrittenComponentResult = SelectWord__firstUnwrittenComponent(*(undefined4 *)(operandRecord3 + 0x10));
        (**(code **)(*operandVReg + 0x88))(operandVReg,1,firstUnwrittenComponentResult,*(undefined1 *)((int)&movSrc1Select + laneE));
        (**(code **)(*mergedInst + 0x88))(mergedInst,matchedSrcIndex,laneE,firstUnwrittenComponentResult);
        *(undefined1 *)((int)operandVReg + firstUnwrittenComponentResult + 0x9c) = 0;
      }
    }
    moreLanes = laneE != 3;
    laneE = laneE + 1;
  } while (moreLanes);
  if (*(int *)(pass + 0x478) < operandVReg[0x58]) {
    operandVReg[0x58] = operandVReg[0x58] + 1;
  }
  else {
    operandVReg[0x58] = *(int *)(pass + 0x478) + 1;
  }
  if (lastOperandSource != 0) {
    IRInst__setLastOperandFromRecord(mergedInst,&lastOperandRecord,0,*(undefined4 *)(pass + 8));
    if (*(int *)(pass + 0x478) < *(int *)(lastOperandSource + 0x160)) {
      *(int *)(lastOperandSource + 0x160) = *(int *)(lastOperandSource + 0x160) + 1;
    }
    else {
      *(int *)(lastOperandSource + 0x160) = *(int *)(pass + 0x478) + 1;
    }
  }
  mergedInst[0x58] = movDepthAboveBase + *(int *)(pass + 0x478);
  return 0;
}
#undef extraSourceSelect
#undef movDestSelect
#undef madDestSelect
#undef madOtherSelectB
#undef mergedDestSelect
#undef movSrc1Select
#undef madOtherSelectA
#undef lastOperandRecord
#undef lastOperandSource
#undef lastOperandRecord5

/* Scheduler__compareNodes @ 0x1648ac (456 bytes) */
int Scheduler__compareNodes(scheduler, nodeA, nodeB, rankArg)
  int scheduler;
  int nodeA;
  int nodeB;
  uint rankArg;
{
  int rankBOrDifference;
  int rankA;
  
  if (*(int *)(scheduler + 0x20) == 0) {
    if (*(int *)(scheduler + 0x24) == 0) {
      rankBOrDifference = *(int *)(nodeA + 0x1c);
      if (rankBOrDifference == *(int *)(nodeB + 0x1c)) {
        rankBOrDifference = *(int *)(nodeA + 0x14) - *(int *)(nodeB + 0x14);
        if (rankBOrDifference != 0) {
          return rankBOrDifference;
        }
        rankBOrDifference = *(int *)(nodeB + 0x5c);
        if (*(int *)(nodeA + 0x5c) == rankBOrDifference) {
          rankBOrDifference = nodeB;
          rankA = (**(code **)(**(int **)(scheduler + 8) + 0x60))
                            (*(int **)(scheduler + 8),nodeA,nodeB,rankArg);
          rankBOrDifference = (**(code **)(**(int **)(scheduler + 8) + 0x60))
                            (*(int **)(scheduler + 8),nodeB,rankBOrDifference,rankArg);
          if (rankA - rankBOrDifference != 0) {
            return rankA - rankBOrDifference;
          }
          rankBOrDifference = *(int *)(nodeA + 0xc) - *(int *)(nodeB + 0xc);
          goto joined_r0x00164a48;
        }
      }
    }
    else {
      rankBOrDifference = *(int *)(nodeA + 0x1c);
      if (rankBOrDifference == *(int *)(nodeB + 0x1c)) {
        rankBOrDifference = nodeB;
        rankA = (**(code **)(**(int **)(scheduler + 8) + 100))
                          (*(int **)(scheduler + 8),nodeA,nodeB,rankArg);
        rankBOrDifference = (**(code **)(**(int **)(scheduler + 8) + 100))
                          (*(int **)(scheduler + 8),nodeB,rankBOrDifference,rankArg);
        if (rankA - rankBOrDifference != 0) {
          return rankA - rankBOrDifference;
        }
        rankBOrDifference = *(int *)(nodeA + 0xc) - *(int *)(nodeB + 0xc);
        if (rankBOrDifference != 0) {
          return rankBOrDifference;
        }
        rankBOrDifference = *(int *)(nodeA + 0x14) - *(int *)(nodeB + 0x14);
joined_r0x00164a48:
        if (rankBOrDifference != 0) {
          return rankBOrDifference;
        }
        return *(int *)(nodeB + 0x10) - *(int *)(nodeA + 0x10);
      }
    }
  }
  else {
    rankBOrDifference = *(int *)(nodeA + 0x10) - *(int *)(nodeB + 0x10);
    if (rankBOrDifference != 0) {
      return -rankBOrDifference;
    }
    rankBOrDifference = *(int *)(nodeA + 0xc) - *(int *)(nodeB + 0xc);
    if (rankBOrDifference != 0) {
      return rankBOrDifference;
    }
    rankBOrDifference = *(int *)(nodeA + 0x1c);
    if (rankBOrDifference == *(int *)(nodeB + 0x1c)) {
      rankBOrDifference = *(int *)(nodeA + 0x14) - *(int *)(nodeB + 0x14);
      if (rankBOrDifference != 0) {
        return rankBOrDifference;
      }
      rankBOrDifference = *(int *)(nodeB + 0x5c);
      if (*(int *)(nodeA + 0x5c) == rankBOrDifference) {
        return 0;
      }
    }
  }
  rankA = -1;
  if (rankBOrDifference != 0) {
    rankA = 1;
  }
  return rankA;
}

/* Scheduler__updateFetchBatchMode @ 0x164a74 (312 bytes) */
int Scheduler__updateFetchBatchMode(scheduler, topFetchCount, maxFetchDepth)
  int scheduler;
  int topFetchCount;
  int maxFetchDepth;
{
  int cyclesSinceBatchEnd;
  int isEmpty;
  int listEmpty;
  
  if (*(int *)(scheduler + 0x118) != 0) {
    listEmpty = DList__isEmpty(scheduler + 0x34);
    if (listEmpty == 0) {
      if ((*(int *)(scheduler + 0x28) <= *(int *)(scheduler + 300)) &&
         (listEmpty = DList__isEmpty(scheduler + 0x4c), listEmpty == 0)) {
        *(uint *)(scheduler + 0x118) = (uint)(*(int *)(scheduler + 0x110) <= maxFetchDepth);
      }
    }
    else {
      *(undefined4 *)(scheduler + 0x118) = 0;
    }
    if (*(int *)(scheduler + 0x118) != 0) {
      return;
    }
    *(undefined4 *)(scheduler + 0x124) = *(undefined4 *)(scheduler + 0x2c);
    return;
  }
  isEmpty = DList__isEmpty(scheduler + 0x4c);
  if (isEmpty == 0) {
    isEmpty = DList__isEmpty(scheduler + 0x34);
    if ((isEmpty != 0) ||
       ((*(int *)(scheduler + 0x120) < *(int *)(scheduler + 0x11c) &&
        (topFetchCount < *(int *)(scheduler + 0x28))))) goto checkScheduler;
    cyclesSinceBatchEnd = *(int *)(scheduler + 0x2c) - *(int *)(scheduler + 0x124);
    if (cyclesSinceBatchEnd < 8) {
      *(uint *)(scheduler + 0x118) = (uint)(*(int *)(scheduler + 0x110) - cyclesSinceBatchEnd < maxFetchDepth);
      goto checkScheduler;
    }
  }
  *(undefined4 *)(scheduler + 0x118) = 1;
checkScheduler:
  if (*(int *)(scheduler + 0x118) != 0) {
    *(undefined4 *)(scheduler + 300) = 0;
    *(undefined4 *)(scheduler + 0x128) = *(undefined4 *)(scheduler + 0x120);
  }
  return;
}

/* VRegKey__equals @ 0x164bac (44 bytes) */
int VRegKey__equals(instA, instB)
  int instA;
  int instB;
{
  if ((*(int *)(instA + 0x94) == *(int *)(instB + 0x94)) &&
     (*(int *)(instA + 0x98) == *(int *)(instB + 0x98))) {
    return 0;
  }
  return 0xffffffff;
}

/* VRegKey__hash @ 0x164bd8 (20 bytes) */
int VRegKey__hash(inst)
  int inst;
{
  return *(int *)(inst + 0x98) * 0x10000 + *(int *)(inst + 0x94);
}

/* Scheduler__findFreeHwRegister @ 0x164bec (520 bytes) */
int Scheduler__findFreeHwRegister(scheduler, componentMask, cycle, useConstantFile)
  int *scheduler;
  undefined4 componentMask;
  int cycle;
  int useConstantFile;
{
  int *target;
  int highWater;
  unsigned int ghidra_home[8] = { scheduler, componentMask, cycle, useConstantFile, 0, 0, 0, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  int *arraySlot;
  bool isTempFile;
  int slack;
  int *arrayCursor;
  uint registerCount;
  uint candidateReg;
  uint bestReg;
  uint reg;
  int arrayByteOffset;
  char *requestedMaskCursor;
  int minSlack;
  int componentByteOffset;
  int bestSlack;
  int componentsLeft;
  int lastUseArrays [6];
  
  isTempFile = useConstantFile == 0;
  (*(unsigned int *)((unsigned char *)ghidra_home + 4)) = componentMask;
  if (isTempFile) {
    bestSlack = 4;
    arrayByteOffset = 0;
    arrayCursor = scheduler;
    do {
      arraySlot = arrayCursor + 0x54;
      arrayCursor = arrayCursor + 1;
      *(int *)((int)lastUseArrays + arrayByteOffset) = *arraySlot;
      arrayByteOffset = arrayByteOffset + 4;
      bestSlack = bestSlack + -1;
    } while (bestSlack != 0);
    registerCount = scheduler[0x51];
    highWater = scheduler[0x68];
  }
  else {
    bestSlack = 4;
    arrayByteOffset = 0;
    arrayCursor = scheduler;
    do {
      arraySlot = arrayCursor + 0x58;
      arrayCursor = arrayCursor + 1;
      *(int *)((int)lastUseArrays + arrayByteOffset) = *arraySlot;
      arrayByteOffset = arrayByteOffset + 4;
      bestSlack = bestSlack + -1;
    } while (bestSlack != 0);
    target = *(int **)(*scheduler + 0x30c);
    registerCount = (**(code **)(*target + 0x13c))(target,*scheduler);
    highWater = scheduler[0x69];
  }
  candidateReg = 0xffffffff;
  if (0 < (int)registerCount) {
    bestSlack = 0x7fffffff;
    bestReg = candidateReg;
    reg = 0;
    do {
      candidateReg = reg;
      if ((!isTempFile) ||
         ((*(uint *)((candidateReg >> 3 & 0x1ffffffc) + scheduler[0x4c] + 8) >> (candidateReg & 0x1f) & 1) != 0)) {
        if (highWater < (int)candidateReg) {
          if (-1 < (int)bestReg) goto setCandidateReg;
          break;
        }
        componentsLeft = 4;
        minSlack = 0x7fffffff;
        requestedMaskCursor = (char *)&(*(unsigned int *)((unsigned char *)ghidra_home + 4));
        componentByteOffset = 0;
        do {
          if (*requestedMaskCursor != '\0') {
            slack = cycle - *(int *)(*(int *)((int)lastUseArrays + componentByteOffset) + candidateReg * 4);
            if (slack < minSlack) {
              minSlack = slack;
            }
            if (minSlack < 0) goto setReg;
          }
          requestedMaskCursor = requestedMaskCursor + 1;
          componentByteOffset = componentByteOffset + 4;
          componentsLeft = componentsLeft + -1;
        } while (componentsLeft != 0);
        if ((-1 < minSlack) && (minSlack < bestSlack)) {
          bestReg = candidateReg;
          bestSlack = minSlack;
        }
      }
setReg:
      reg = candidateReg + 1;
      candidateReg = bestReg;
    } while (registerCount != reg);
    bestReg = candidateReg;
    if (-1 < (int)candidateReg) {
setCandidateReg:
      candidateReg = bestReg;
      if (isTempFile) {
        registerCount = scheduler[0x68];
        if (scheduler[0x68] < (int)candidateReg) {
          registerCount = candidateReg;
        }
        scheduler[0x68] = registerCount;
      }
      else {
        registerCount = scheduler[0x69];
        if (scheduler[0x69] < (int)candidateReg) {
          registerCount = candidateReg;
        }
        scheduler[0x69] = registerCount;
      }
      bestSlack = 4;
      requestedMaskCursor = (char *)&(*(unsigned int *)((unsigned char *)ghidra_home + 4));
      arrayByteOffset = 0;
      do {
        if (*requestedMaskCursor != '\0') {
          *(int *)(*(int *)((int)lastUseArrays + arrayByteOffset) + candidateReg * 4) = scheduler[0xb];
        }
        requestedMaskCursor = requestedMaskCursor + 1;
        arrayByteOffset = arrayByteOffset + 4;
        bestSlack = bestSlack + -1;
      } while (bestSlack != 0);
    }
  }
  return candidateReg;
}

/* IRInst__needsNoSchedulerNode @ 0x164df4 (136 bytes) */
int IRInst__needsNoSchedulerNode(inst)
  int *inst;
{
  int opcodeInfo;
  int vcall7cResult;
  
  vcall7cResult = (**(code **)(*inst + 0x7c))(inst);
  if (vcall7cResult == 0) {
    if ((inst[5] & 0x8000U) == 0) {
      opcodeInfo = inst[0x22];
    }
    else {
      opcodeInfo = inst[0x22];
      if ((*(int *)(opcodeInfo + 4) != 1) && (inst[0x21] == 0)) {
        return 1;
      }
    }
    if (*(int *)(opcodeInfo + 8) != 0xa4) {
      return 0;
    }
  }
  return 1;
}

/* Scheduler__getDependencyLatency @ 0x164e7c (324 bytes) */
int Scheduler__getDependencyLatency(scheduler, producerInst, consumerInst, operandIndexA, operandIndexB, dependencyKind)
  int scheduler;
  int *producerInst;
  int *consumerInst;
  undefined4 operandIndexA;
  undefined4 operandIndexB;
  int dependencyKind;
{
  int checkResult;
  undefined4 vcall78Result;
  undefined4 modelLatency [6];
  
  if (dependencyKind == 0) {
    checkResult = (**(code **)(**(int **)(scheduler + 8) + 0x54))
                      (*(int **)(scheduler + 8),producerInst,consumerInst,modelLatency);
    if (checkResult != 0) {
      return modelLatency[0];
    }
    if ((((*(int *)(producerInst[0x22] + 4) != 1) &&
         ((checkResult = (**(code **)(*consumerInst + 0x54))(consumerInst), checkResult == 0 ||
          (checkResult = IRInst__isProjectionOfClass26or3a(consumerInst), checkResult != 0)))) &&
        ((checkResult = (**(code **)(*consumerInst + 0x5c))(consumerInst), checkResult == 0 ||
         (checkResult = (**(code **)(*producerInst + 0x28))(producerInst), checkResult == 0)))) &&
       ((checkResult = (**(code **)(*consumerInst + 0x60))(consumerInst), checkResult == 0 &&
        (checkResult = IRInst__isProjectionOfClass44(producerInst), checkResult == 0)))) {
      vcall78Result = (**(code **)(**(int **)(scheduler + 8) + 0x78))(*(int **)(scheduler + 8));
      return vcall78Result;
    }
  }
  else if (dependencyKind == 1) {
    return 1;
  }
  return 0;
}

/* IRInst__writesTrackedRegister @ 0x164fc0 (84 bytes) */
int IRInst__writesTrackedRegister(inst)
  int inst;
{
  int destRegisterKind;
  
  if ((0 < *(int *)(inst + 0x80)) &&
     ((((*(int *)(*(int *)(inst + 0x88) + 4) == 1 || ((*(uint *)(inst + 0x14) & 0x40) != 0))
       || (destRegisterKind = *(int *)(inst + 0x98), destRegisterKind == 0x20)) || ((destRegisterKind == 0x21 || (destRegisterKind == 0x22)))
      ))) {
    return 1;
  }
  return 0;
}

/* Scheduler__computeBlockRegisterSets @ 0x165014 (1520 bytes) */
int Scheduler__computeBlockRegisterSets(scheduler)
  int *scheduler;
{
  int operandIndex;
  int *liveInCursor;
  int wordsLeft;
  int *liveOutCursor;
  int successorSetCursor;
  int successorBlock;
  int successorByteOffset;
  int *blockRecord;
  int *predBlockRef2;
  int wordAddress2;
  int wordAddress;
  int isPhi2;
  int isPhi;
  int innerSource;
  int *mixSource;
  int *sourceDef;
  int operandNumber;
  int *nextInst;
  int blockNumber;
  uint successorNumber;
  uint operandOrdinal;
  int blockArray;
  int operandByteOffset;
  int nextBlock;
  int registerCount;
  uint *setWord;
  uint *setWord2;
  bool changed;
  uint registerId;
  int *liveInCursorCopy;
  int program;
  undefined4 *allocation;
  int programOrCount;
  int nextBlockLink;
  int operandIndex2;
  int *followingInst;
  int vcall5cResultB;
  int liveOutWordCursor;
  int wordsLeftCopy;
  int isPhi3;
  undefined4 *bitSet;
  int *predBlockRef;
  int *inst;
  int block;
  undefined4 arena;
  uint wordCount;
  
  program = scheduler[1];
  block = *(int *)(program + 900);
  if (*(int *)(block + 8) != 0) {
    do {
      registerCount = scheduler[0x51];
      wordCount = registerCount + 0x1fU >> 5;
      arena = *(undefined4 *)(*scheduler + 0x378);
      allocation = (undefined4 *)Arena__alloc(arena,wordCount * 4 + 0xc);
      bitSet = allocation + 1;
      *allocation = arena;
      allocation[1] = wordCount;
      allocation[2] = registerCount;
      if (wordCount != 0) {
        allocation = bitSet;
        if (wordCount == 0) {
          wordCount = 1;
        }
        do {
          allocation[2] = 0;
          allocation = allocation + 1;
          wordCount = wordCount - 1;
        } while (wordCount != 0);
      }
      *(undefined4 **)(block + 0x104) = bitSet;
      registerCount = scheduler[0x51];
      wordCount = registerCount + 0x1fU >> 5;
      arena = *(undefined4 *)(*scheduler + 0x378);
      allocation = (undefined4 *)Arena__alloc(arena,wordCount * 4 + 0xc);
      bitSet = allocation + 1;
      *allocation = arena;
      allocation[1] = wordCount;
      allocation[2] = registerCount;
      if (wordCount != 0) {
        allocation = bitSet;
        if (wordCount == 0) {
          wordCount = 1;
        }
        do {
          allocation[2] = 0;
          allocation = allocation + 1;
          wordCount = wordCount - 1;
        } while (wordCount != 0);
      }
      *(undefined4 **)(block + 0x100) = bitSet;
      *(undefined4 *)(block + 0x118) = *(undefined4 *)(scheduler[1] + 0x474);
      block = *(int *)(block + 8);
    } while (*(int *)(block + 8) != 0);
    program = scheduler[1];
  }
  *(int *)(program + 0x474) = *(int *)(program + 0x474) + 1;
  programOrCount = scheduler[1];
  nextBlock = *(int *)(*(int *)(programOrCount + 900) + 8);
  block = *(int *)(programOrCount + 900);
  if (nextBlock != 0) {
    do {
      nextBlockLink = nextBlock;
      nextInst = (int *)(*(int **)(block + 0x98))[2];
      inst = *(int **)(block + 0x98);
      if (nextInst != (int *)0x0) {
        do {
          followingInst = nextInst;
          if (((inst[5] & 1U) != 0) && (0 < inst[0x21])) {
            operandNumber = 1;
            operandOrdinal = 0;
            operandByteOffset = 0;
            do {
              sourceDef = (int *)IRInst__getOperandSource(inst,operandNumber);
              if (((sourceDef[5] & 0x40U) == 0) || (operandIndex2 = RegKind__flagBit0(sourceDef[0x26]), operandIndex2 == 0)) {
                operandIndex2 = (**(code **)(*sourceDef + 0x5c))(sourceDef);
                if (((operandIndex2 != 0) || (operandIndex2 = (**(code **)(*sourceDef + 0x60))(sourceDef), operandIndex2 != 0)) &&
                   (0 < sourceDef[0x21])) {
                  operandIndex2 = 1;
                  do {
                    mixSource = (int *)IRInst__getOperandSource(sourceDef,operandIndex2);
                    vcall5cResultB = (**(code **)(*mixSource + 0x5c))(mixSource);
                    if (vcall5cResultB == 0) {
                      if (((mixSource[5] & 0x40U) != 0) &&
                         (vcall5cResultB = RegKind__flagBit0(mixSource[0x26]), vcall5cResultB != 0)) {
                        isPhi2 = (**(code **)(*inst + 0x7c))(inst);
                        if (isPhi2 == 0) {
                          registerId = mixSource[0x25];
                          wordAddress = (registerId >> 3 & 0x1ffffffc) + *(int *)(block + 0x100);
                        }
                        else {
                          predBlockRef = (int *)0x0;
                          if (operandOrdinal < *(uint *)(*(int *)(block + 0xd4) + 4)) {
                            predBlockRef = (int *)(operandByteOffset + *(int *)(*(int *)(block + 0xd4) + 8));
                          }
                          registerId = mixSource[0x25];
                          wordAddress = (registerId >> 3 & 0x1ffffffc) + *(int *)(*predBlockRef + 0x104);
                        }
                        *(uint *)(wordAddress + 8) = 1 << (registerId & 0x1f) | *(uint *)(wordAddress + 8);
                      }
                    }
                    else if (0 < mixSource[0x21]) {
                      operandIndex = 1;
                      do {
                        innerSource = IRInst__getOperandSource(mixSource,operandIndex);
                        if (((*(uint *)(innerSource + 0x14) & 0x40) != 0) &&
                           (isPhi3 = RegKind__flagBit0(*(undefined4 *)(innerSource + 0x98)), isPhi3 != 0)) {
                          isPhi3 = (**(code **)(*inst + 0x7c))(inst);
                          if (isPhi3 == 0) {
                            registerId = *(uint *)(innerSource + 0x94);
                            wordAddress2 = (registerId >> 3 & 0x1ffffffc) + *(int *)(block + 0x100);
                          }
                          else {
                            predBlockRef = (int *)0x0;
                            if (operandOrdinal < *(uint *)(*(int *)(block + 0xd4) + 4)) {
                              predBlockRef = (int *)(operandByteOffset + *(int *)(*(int *)(block + 0xd4) + 8));
                            }
                            registerId = *(uint *)(innerSource + 0x94);
                            wordAddress2 = (registerId >> 3 & 0x1ffffffc) + *(int *)(*predBlockRef + 0x104);
                          }
                          *(uint *)(wordAddress2 + 8) = 1 << (registerId & 0x1f) | *(uint *)(wordAddress2 + 8);
                        }
                        operandIndex = operandIndex + 1;
                      } while (operandIndex <= mixSource[0x21]);
                    }
                    operandIndex2 = operandIndex2 + 1;
                  } while (operandIndex2 <= sourceDef[0x21]);
                }
              }
              else {
                isPhi = (**(code **)(*inst + 0x7c))(inst);
                if (isPhi == 0) {
                  registerId = sourceDef[0x25];
                  operandIndex2 = (registerId >> 3 & 0x1ffffffc) + *(int *)(block + 0x100);
                }
                else {
                  predBlockRef2 = (int *)0x0;
                  if (operandOrdinal < *(uint *)(*(int *)(block + 0xd4) + 4)) {
                    predBlockRef2 = (int *)(operandByteOffset + *(int *)(*(int *)(block + 0xd4) + 8));
                  }
                  registerId = sourceDef[0x25];
                  operandIndex2 = (registerId >> 3 & 0x1ffffffc) + *(int *)(*predBlockRef2 + 0x104);
                }
                *(uint *)(operandIndex2 + 8) = 1 << (registerId & 0x1f) | *(uint *)(operandIndex2 + 8);
              }
              operandNumber = operandNumber + 1;
              operandOrdinal = operandOrdinal + 1;
              operandByteOffset = operandByteOffset + 4;
            } while (operandNumber <= inst[0x21]);
            followingInst = (int *)inst[2];
          }
          nextInst = (int *)followingInst[2];
          inst = followingInst;
        } while ((int *)followingInst[2] != (int *)0x0);
        nextBlockLink = *(int *)(block + 8);
      }
      nextBlock = *(int *)(nextBlockLink + 8);
      block = nextBlockLink;
    } while (*(int *)(nextBlockLink + 8) != 0);
    programOrCount = scheduler[1];
  }
  blockArray = Program__getBlocksArray(programOrCount);
  do {
    changed = false;
    for (blockNumber = 1; programOrCount = DList__count(scheduler[1] + 0x37c), blockNumber <= programOrCount; blockNumber = blockNumber + 1)
    {
      blockRecord = *(int **)(blockArray + blockNumber * 4);
      programOrCount = (**(code **)(*blockRecord + 0x20))(blockRecord);
      if (programOrCount == 0) {
        successorByteOffset = 0;
        for (successorNumber = 1; successorNumber <= *(uint *)(blockRecord[0x34] + 4); successorNumber = successorNumber + 1) {
          successorBlock = *(int *)(*(int *)(blockRecord[0x34] + 8) + successorByteOffset);
          if (successorBlock != 0) {
            liveOutCursor = (int *)blockRecord[0x41];
            successorSetCursor = *(int *)(successorBlock + 0x100);
            wordsLeft = *liveOutCursor;
            if (wordsLeft != 0) {
              if (wordsLeft == 0) {
                wordsLeft = 1;
              }
              do {
                setWord = (uint *)(successorSetCursor + 8);
                successorSetCursor = successorSetCursor + 4;
                liveOutCursor[2] = liveOutCursor[2] | *setWord;
                liveOutCursor = liveOutCursor + 1;
                wordsLeft = wordsLeft + -1;
              } while (wordsLeft != 0);
            }
          }
          successorByteOffset = successorByteOffset + 4;
        }
        liveInCursor = (int *)blockRecord[0x40];
        programOrCount = blockRecord[0x41];
        wordsLeft = *liveInCursor;
        if (wordsLeft != 0) {
          liveOutWordCursor = programOrCount;
          liveInCursorCopy = liveInCursor;
          wordsLeftCopy = wordsLeft;
          if ((liveInCursor[2] | *(uint *)(programOrCount + 8)) == liveInCursor[2]) {
            do {
              if (wordsLeftCopy + -1 == 0) goto endOfLoopBody;
              setWord = (uint *)(liveInCursorCopy + 3);
              setWord2 = (uint *)(liveOutWordCursor + 0xc);
              liveOutWordCursor = liveOutWordCursor + 4;
              liveInCursorCopy = liveInCursorCopy + 1;
              wordsLeftCopy = wordsLeftCopy + -1;
            } while ((*setWord | *setWord2) == *setWord);
          }
          if (wordsLeft != 0) {
            if (wordsLeft == 0) {
              wordsLeft = 1;
            }
            do {
              setWord = (uint *)(programOrCount + 8);
              programOrCount = programOrCount + 4;
              liveInCursor[2] = liveInCursor[2] | *setWord;
              liveInCursor = liveInCursor + 1;
              wordsLeft = wordsLeft + -1;
            } while (wordsLeft != 0);
          }
          changed = true;
        }
      }
endOfLoopBody: ;
    }
    if (!changed) {
      return;
    }
  } while( true );
}

/* Program__findOrInsertEquivalentInst @ 0x165604 (388 bytes) */
int Program__findOrInsertEquivalentInst(slotTable, inst)
  int slotTable;
  int *inst;
{
  int vcall14Result;
  int operandRecord2;
  int sourceDef;
  int sourceDef2;
  int operandRecord;
  int loopIndex;
  int slotAddress;
  int operandSelect;
  int loopIndex2;
  int operandSelectB;
  int *inst1;
  
  loopIndex2 = 0;
  do {
    slotAddress = loopIndex2 * 4 + slotTable;
    inst1 = *(int **)(slotAddress + 0x10);
    if (inst1 == (int *)0x0) {
      *(int **)(slotAddress + 0x10) = inst;
      return inst;
    }
    if (((*(int *)(inst1[0x22] + 8) == *(int *)(inst[0x22] + 8)) &&
        (inst1[0x48] == inst[0x48])) && (inst1[0x49] == inst[0x49])) {
      operandRecord = IRInst__getOperandRecord(inst1,0);
      operandSelectB = *(int *)(operandRecord + 0x10);
      operandRecord = IRInst__getOperandRecord(inst,0);
      if (operandSelectB == *(int *)(operandRecord + 0x10)) {
        loopIndex = 1;
        while( true ) {
          vcall14Result = (**(code **)(*inst1 + 0x14))(inst1);
          if (vcall14Result < loopIndex) {
            return inst1;
          }
          sourceDef = IRInst__getOperandSource(inst1,loopIndex);
          sourceDef2 = IRInst__getOperandSource(inst,loopIndex);
          if (sourceDef != sourceDef2) break;
          if (((inst1[loopIndex * 6 + 0x28] & 1U) != (inst[loopIndex * 6 + 0x28] & 1U)) ||
             (((uint)inst1[loopIndex * 6 + 0x28] >> 1 & 1) !=
              ((uint)inst[loopIndex * 6 + 0x28] >> 1 & 1))) break;
          operandRecord2 = IRInst__getOperandRecord(inst1,loopIndex);
          operandSelect = *(int *)(operandRecord2 + 0x10);
          operandRecord2 = IRInst__getOperandRecord(inst,loopIndex);
          if (operandSelect != *(int *)(operandRecord2 + 0x10)) break;
          loopIndex = loopIndex + 1;
        }
      }
    }
    loopIndex2 = loopIndex2 + 1;
    if (0x1f < loopIndex2) {
      return inst;
    }
  } while( true );
}

/* Inst__rewriteSourceSelects_00165788 @ 0x165788 (628 bytes) */
int Inst__rewriteSourceSelects_00165788(inst, pass)
  int *inst;
  undefined4 pass;
{
  int vcall5cResult;
  int vcall60Result;
  int vcall14Result;
  undefined4 operandIndex4;
  int operandIndex2;
  int operandIndex;
  undefined4 sourceDef;
  int operandRecord2;
  int *operandVReg;
  int *operandVReg2;
  undefined4 operandIndex3;
  int operandRecord;
  int checkResult;
  int loopIndex;
  int operandCountOrLimit;
  undefined4 operandSelect;
  
  loopIndex = 1;
  do {
    vcall14Result = (**(code **)(*inst + 0x14))(inst);
    if (vcall14Result < loopIndex) {
      return;
    }
    operandVReg = (int *)IRInst__getOperandSource(inst,loopIndex);
    checkResult = (**(code **)(*inst + 0x60))(inst);
    if ((checkResult == 0) && (checkResult = (**(code **)(*operandVReg + 0x5c))(operandVReg), checkResult != 0)) {
loopSetOperandCountOrLimit:
      operandCountOrLimit = 1;
      vcall60Result = (**(code **)(*operandVReg + 0x60))(operandVReg);
      if ((vcall60Result != 0) || (operandCountOrLimit = (**(code **)(*operandVReg + 0x14))(operandVReg), 0 < operandCountOrLimit)) {
        operandIndex = 1;
        do {
          sourceDef = IRInst__getOperandSource(operandVReg,operandIndex);
          operandIndex3 = (**(code **)(*inst + 0x94))(inst,sourceDef,pass);
          operandRecord = IRInst__getOperandRecord(operandVReg,operandIndex);
          operandIndex = operandIndex + 1;
          operandSelect = *(undefined4 *)(operandRecord + 0x10);
          operandRecord = IRInst__getOperandRecord(inst,operandIndex3);
          *(undefined4 *)(operandRecord + 0x10) = operandSelect;
        } while (operandIndex <= operandCountOrLimit);
      }
    }
    else {
      vcall60Result = (**(code **)(*operandVReg + 0x60))(operandVReg);
      if (vcall60Result != 0) {
        operandVReg2 = (int *)IRInst__getOperandSource(operandVReg,1);
        vcall5cResult = (**(code **)(*operandVReg2 + 0x5c))(operandVReg2);
        if (vcall5cResult == 0) goto loopSetOperandCountOrLimit;
      }
      vcall60Result = (**(code **)(*operandVReg + 0x60))(operandVReg);
      if (vcall60Result != 0) {
        operandVReg2 = (int *)IRInst__getOperandSource(operandVReg,1);
        vcall5cResult = (**(code **)(*operandVReg2 + 0x5c))(operandVReg2);
        if (vcall5cResult != 0) {
          operandVReg = (int *)IRInst__getOperandSource(operandVReg,1);
          for (operandIndex2 = 1; operandCountOrLimit = (**(code **)(*operandVReg + 0x14))(operandVReg), operandIndex2 <= operandCountOrLimit;
              operandIndex2 = operandIndex2 + 1) {
            sourceDef = IRInst__getOperandSource(operandVReg,operandIndex2);
            operandIndex4 = (**(code **)(*inst + 0x94))(inst,sourceDef,pass);
            operandRecord2 = IRInst__getOperandRecord(operandVReg,operandIndex2);
            operandSelect = *(undefined4 *)(operandRecord2 + 0x10);
            operandCountOrLimit = IRInst__getOperandRecord(inst,operandIndex4);
            *(undefined4 *)(operandCountOrLimit + 0x10) = operandSelect;
          }
        }
      }
    }
    loopIndex = loopIndex + 1;
  } while( true );
}

/* Scheduler__assignFreshVirtualRegister @ 0x1659fc (384 bytes) */
int Scheduler__assignFreshVirtualRegister(scheduler, node)
  int *scheduler;
  int node;
{
  int memberInst;
  int componentIndex;
  int newRegId2;
  int counterCursor;
  int newRegId;
  int componentsLeft;
  uint memberFlags;
  int nodeInstAlias;
  int flagBit0Result;
  char *groupRecord;
  char *laneByteCursor;
  char *memberSlotCursor;
  int *inst;
  int componentsLeft2;
  
  inst = *(int **)(node + 0x38);
  if (((((inst[5] & 0x20U) == 0) && (inst[0x20] != 0)) &&
      (flagBit0Result = RegKind__flagBit0(inst[0x26]), flagBit0Result != 0)) && ((inst[5] & 2U) == 0)) {
    (**(code **)(*inst + 0x50))(inst);
  }
  groupRecord = *(char **)(node + 0x60);
  if (groupRecord == (char *)0x0) {
    nodeInstAlias = *(int *)(node + 0x38);
    componentsLeft2 = 4;
    counterCursor = node;
    do {
      if ((*(char *)(nodeInstAlias + 0xc) != '\0') && (0 < *(int *)(counterCursor + 0x48))) {
        return;
      }
      nodeInstAlias = nodeInstAlias + 1;
      counterCursor = counterCursor + 4;
      componentsLeft2 = componentsLeft2 + -1;
    } while (componentsLeft2 != 0);
    newRegId2 = *(int *)(*scheduler + 0x3c4) + 1;
    *(int *)(*scheduler + 0x3c4) = newRegId2;
    *(int *)(*(int *)(node + 0x38) + 0x94) = newRegId2;
    *(uint *)(*(int *)(node + 0x38) + 0x14) =
         *(uint *)(*(int *)(node + 0x38) + 0x14) & 0xffffffbf;
  }
  else {
    componentsLeft = 4;
    componentIndex = 0;
    laneByteCursor = groupRecord;
    memberSlotCursor = groupRecord;
    do {
      if (((*laneByteCursor != '\0') && (*(int *)(memberSlotCursor + 0x18) != 0)) &&
         (0 < *(int *)(componentIndex * 4 + *(int *)(memberSlotCursor + 0x18) + 0x48))) {
        return;
      }
      componentIndex = componentIndex + 1;
      laneByteCursor = laneByteCursor + 1;
      memberSlotCursor = memberSlotCursor + 4;
      componentsLeft = componentsLeft + -1;
    } while (componentsLeft != 0);
    newRegId = *(int *)(*scheduler + 0x3c4) + 1;
    *(int *)(*scheduler + 0x3c4) = newRegId;
    for (memberInst = *(int *)(*(int *)(groupRecord + 8) + 0x38); memberInst != 0;
        memberInst = IRInst__getOperandSource(memberInst,*(undefined4 *)(memberInst + 0x84))) {
      memberFlags = *(uint *)(memberInst + 0x14);
      *(int *)(memberInst + 0x94) = newRegId;
      *(uint *)(memberInst + 0x14) = memberFlags & 0xffffffbf;
      if ((memberFlags & 0x200) == 0) {
        return;
      }
    }
  }
  return;
}

/* Scheduler__addDataDependencyEdge @ 0x165b7c (448 bytes) */
int Scheduler__addDataDependencyEdge(scheduler, fromNode, toNode, operandIndex, subOperandIndex, componentMask, staleArg7)
  int *scheduler;
  int fromNode;
  int toNode;
  undefined4 operandIndex;
  undefined4 subOperandIndex;
  undefined4 componentMask;
  uint staleArg7;
{
  undefined4 arena;
  uint *toPredEdges;
  unsigned int ghidra_home[8] = { scheduler, fromNode, toNode, operandIndex, subOperandIndex, componentMask, staleArg7, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  undefined4 *edgeAlloc;
  undefined4 latency;
  undefined4 *appendSlot;
  undefined4 a2;
  undefined4 a3;
  undefined4 a5;
  undefined4 a6;
  char *maskByte;
  uint vectorCount;
  uint *fromSuccEdges;
  undefined4 edgeField;
  int componentsLeft;
  
  arena = *(undefined4 *)(*scheduler + 0x378);
  (*(unsigned int *)((unsigned char *)ghidra_home + 20)) = componentMask;
  edgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
  a6 = 0x1010101;
  *edgeAlloc = arena;
  edgeAlloc[4] = 1;
  a3 = 0;
  edgeAlloc[7] = 0x1010101;
  a5 = 0;
  edgeAlloc[1] = fromNode;
  edgeAlloc[3] = 0;
  edgeAlloc[5] = 0;
  edgeAlloc[6] = 0;
  edgeAlloc[8] = 0;
  edgeAlloc[2] = toNode;
  a2 = *(undefined4 *)(toNode + 0x38);
  edgeField = operandIndex;
  latency = ((int (*)())Scheduler__getDependencyLatency)(scheduler,*(undefined4 *)(fromNode + 0x38),a2,0,operandIndex,0);
  edgeAlloc[5] = operandIndex;
  edgeAlloc[4] = latency;
  edgeAlloc[6] = subOperandIndex;
  edgeField = (**(code **)(*(int *)scheduler[3] + 0x20))
                    ((int *)scheduler[3],*(undefined4 *)(fromNode + 0x38),a2,a3,edgeField,a5,a6);
  edgeAlloc[8] = edgeField;
  edgeAlloc[7] = (*(unsigned int *)((unsigned char *)ghidra_home + 20));
  fromSuccEdges = *(uint **)(fromNode + 0x40);
  vectorCount = fromSuccEdges[1];
  if (vectorCount < *fromSuccEdges) {
    _memset(vectorCount * 4 + fromSuccEdges[2],0,4);
    appendSlot = (undefined4 *)(vectorCount * 4 + fromSuccEdges[2]);
    fromSuccEdges[1] = vectorCount + 1;
  }
  else {
    appendSlot = (undefined4 *)Vector__elementRefGrow(fromSuccEdges,vectorCount);
  }
  *appendSlot = edgeAlloc + 1;
  toPredEdges = *(uint **)(toNode + 0x44);
  vectorCount = toPredEdges[1];
  if (vectorCount < *toPredEdges) {
    _memset(vectorCount * 4 + toPredEdges[2],0,4);
    appendSlot = (undefined4 *)(vectorCount * 4 + toPredEdges[2]);
    toPredEdges[1] = vectorCount + 1;
  }
  else {
    appendSlot = (undefined4 *)Vector__elementRefGrow(toPredEdges,vectorCount);
  }
  *appendSlot = edgeAlloc + 1;
  componentsLeft = 4;
  maskByte = (char *)&(*(unsigned int *)((unsigned char *)ghidra_home + 20));
  do {
    if (*maskByte != '\0') {
      *(int *)(fromNode + 0x48) = *(int *)(fromNode + 0x48) + 1;
    }
    maskByte = maskByte + 1;
    fromNode = fromNode + 4;
    componentsLeft = componentsLeft + -1;
  } while (componentsLeft != 0);
  *(int *)(toNode + 0x34) = *(int *)(toNode + 0x34) + 1;
  return;
}

/* Scheduler__createNode @ 0x165d3c (504 bytes) */
int Scheduler__createNode(scheduler, inst, priorityRecord, readyCycle)
  int *scheduler;
  int inst;
  undefined4 *priorityRecord;
  undefined4 readyCycle;
{
  undefined4 arena;
  undefined4 priorityPosition;
  undefined4 resourceClass;
  undefined4 nodeIndex;
  undefined4 *appendSlot;
  undefined4 arenaAt378;
  undefined4 *vectorAlloc;
  undefined *nodeVtableBase;
  undefined *nodeVtableTemp;
  undefined4 *nodeAlloc;
  undefined4 *zeroCursor;
  undefined4 priorityDepth;
  undefined4 priorityDescendantsB;
  undefined4 priorityDescendantsA;
  uint vectorCount;
  undefined4 arenaBlock;
  uint *nodeVector;
  undefined4 priorityWord;
  undefined4 *node;
  int fieldsLeft;
  
  nodeIndex = *(undefined4 *)(scheduler[6] + 4);
  *(undefined4 *)(inst + 0x150) = nodeIndex;
  arena = *(undefined4 *)(*scheduler + 0x378);
  nodeAlloc = (undefined4 *)Arena__alloc(arena,0x74);
  nodeVtableBase = ptrTo_SchedNode__vtable_001e9138;
  node = nodeAlloc + 1;
  nodeVtableTemp = ptrTo_DListNode__vtable_001e8b48 + 8;
  *nodeAlloc = arena;
  nodeAlloc[1] = nodeVtableTemp;
  nodeAlloc[0xc] = 0xffffffff;
  nodeAlloc[1] = nodeVtableBase + 8;
  nodeAlloc[0x10] = nodeIndex;
  fieldsLeft = 4;
  nodeAlloc[0x1c] = 0;
  nodeAlloc[2] = 0;
  nodeAlloc[3] = 0;
  nodeAlloc[0xd] = 0;
  nodeAlloc[0xe] = 0;
  nodeAlloc[0xf] = inst;
  nodeAlloc[0x11] = 0;
  nodeAlloc[0x12] = 0;
  nodeAlloc[0x17] = 0;
  nodeAlloc[0x18] = 0;
  nodeAlloc[0x19] = 0;
  nodeAlloc[0x1a] = 0;
  nodeAlloc[0x1b] = 0;
  zeroCursor = node;
  do {
    zeroCursor[0x12] = 0;
    zeroCursor = zeroCursor + 1;
    fieldsLeft = fieldsLeft + -1;
  } while (fieldsLeft != 0);
  nodeAlloc[4] = 0;
  nodeAlloc[7] = 1;
  nodeAlloc[5] = 0;
  nodeAlloc[6] = 1;
  nodeAlloc[8] = 0;
  nodeAlloc[9] = 0;
  nodeAlloc[10] = 0;
  nodeAlloc[0xb] = 0;
  resourceClass = (**(code **)(*(int *)scheduler[2] + 0x4c))((int *)scheduler[2],inst);
  nodeAlloc[0x17] = resourceClass;
  arenaAt378 = *(undefined4 *)(*scheduler + 0x378);
  vectorAlloc = (undefined4 *)Arena__alloc(arenaAt378,0x14);
  *vectorAlloc = arenaAt378;
  vectorAlloc[1] = 2;
  vectorAlloc[4] = arenaAt378;
  vectorAlloc[2] = 0;
  arenaBlock = Arena__alloc(arenaAt378,8);
  vectorAlloc[3] = arenaBlock;
  nodeAlloc[0x12] = vectorAlloc + 1;
  arenaAt378 = *(undefined4 *)(*scheduler + 0x378);
  vectorAlloc = (undefined4 *)Arena__alloc(arenaAt378,0x14);
  *vectorAlloc = arenaAt378;
  vectorAlloc[1] = 2;
  vectorAlloc[4] = arenaAt378;
  vectorAlloc[2] = 0;
  arenaBlock = Arena__alloc(arenaAt378,8);
  vectorAlloc[3] = arenaBlock;
  nodeAlloc[0x11] = vectorAlloc + 1;
  nodeAlloc[0xc] = 0xffffffff;
  nodeAlloc[0xe] = 0;
  nodeAlloc[0xd] = readyCycle;
  priorityWord = priorityRecord[7];
  priorityPosition = priorityRecord[1];
  priorityDepth = priorityRecord[2];
  priorityDescendantsA = priorityRecord[5];
  priorityDescendantsB = priorityRecord[6];
  nodeAlloc[4] = *priorityRecord;
  nodeAlloc[5] = priorityPosition;
  nodeAlloc[6] = priorityDepth;
  nodeAlloc[9] = priorityDescendantsA;
  nodeAlloc[10] = priorityDescendantsB;
  nodeAlloc[0xb] = priorityWord;
  nodeVector = (uint *)scheduler[6];
  vectorCount = nodeVector[1];
  if (vectorCount < *nodeVector) {
    _memset((void *)(vectorCount * 4 + nodeVector[2]),0,4);
    nodeVector[1] = vectorCount + 1;
    appendSlot = (undefined4 *)(vectorCount * 4 + nodeVector[2]);
  }
  else {
    appendSlot = (undefined4 *)Vector__elementRefGrow(nodeVector,vectorCount);
  }
  *appendSlot = node;
  SchedModel__countIssuedNode(scheduler[2],node);
  return node;
}

/* Scheduler__findOrCreateExternalNode @ 0x165fa8 (632 bytes) */
int Scheduler__findOrCreateExternalNode(scheduler, inst)
  int *scheduler;
  int inst;
{
  undefined4 *zeroCursor;
  int *appendSlot;
  uint vectorCount;
  undefined4 *vectorAlloc;
  undefined *nodeVtableBase;
  undefined *nodeVtableTemp;
  int *nodeSlot;
  uint externalIndexOrCount;
  undefined4 *nodeSlotAlias;
  undefined4 *nodeAlloc;
  uint loopIndex;
  undefined4 *node;
  uint *externalNodesReloaded;
  undefined4 arena;
  uint externalCount;
  uint *externalNodes;
  int fieldsLeft;
  
  externalCount = ((uint *)scheduler[5])[1];
  externalIndexOrCount = 0;
  if (externalCount != 0) {
    loopIndex = 0;
    externalNodes = (uint *)scheduler[5];
    externalIndexOrCount = externalCount;
    do {
      if (loopIndex < *externalNodes) {
        externalNodesReloaded = externalNodes;
        if (externalIndexOrCount <= loopIndex) {
          _memset(externalIndexOrCount * 4 + externalNodes[2],0,(loopIndex - externalIndexOrCount) * 4 + 4);
          externalNodes[1] = loopIndex + 1;
          externalNodesReloaded = (uint *)scheduler[5];
        }
        nodeSlot = (int *)(loopIndex * 4 + externalNodes[2]);
      }
      else {
        nodeSlot = (int *)Vector__elementRefGrow(externalNodes,loopIndex);
        externalNodesReloaded = (uint *)scheduler[5];
      }
      if (inst == *(int *)(*nodeSlot + 0x38)) {
        if (loopIndex < *externalNodesReloaded) {
          vectorCount = externalNodesReloaded[1];
          if (vectorCount <= loopIndex) {
            _memset(vectorCount * 4 + externalNodesReloaded[2],0,(loopIndex - vectorCount) * 4 + 4);
            externalNodesReloaded[1] = loopIndex + 1;
          }
          nodeSlotAlias = (undefined4 *)(loopIndex * 4 + externalNodesReloaded[2]);
        }
        else {
          nodeSlotAlias = (undefined4 *)Vector__elementRefGrow(externalNodesReloaded,loopIndex);
        }
        return (undefined4 *)*nodeSlotAlias;
      }
      externalIndexOrCount = externalNodesReloaded[1];
      loopIndex = loopIndex + 1;
      externalNodes = externalNodesReloaded;
    } while (loopIndex < externalIndexOrCount);
  }
  arena = *(undefined4 *)(*scheduler + 0x378);
  nodeAlloc = (undefined4 *)Arena__alloc(arena,0x74);
  nodeVtableBase = ptrTo_SchedNode__vtable_001e9138;
  node = nodeAlloc + 1;
  nodeVtableTemp = ptrTo_DListNode__vtable_001e8b48 + 8;
  *nodeAlloc = arena;
  nodeAlloc[1] = nodeVtableTemp;
  nodeAlloc[0xc] = 0xffffffff;
  nodeAlloc[1] = nodeVtableBase + 8;
  nodeAlloc[0xf] = inst;
  fieldsLeft = 4;
  nodeAlloc[0x10] = externalIndexOrCount;
  nodeAlloc[0x1c] = 0;
  nodeAlloc[2] = 0;
  nodeAlloc[3] = 0;
  nodeAlloc[0xd] = 0;
  nodeAlloc[0xe] = 0;
  nodeAlloc[0x11] = 0;
  nodeAlloc[0x12] = 0;
  nodeAlloc[0x17] = 0;
  nodeAlloc[0x18] = 0;
  nodeAlloc[0x19] = 0;
  nodeAlloc[0x1a] = 0;
  nodeAlloc[0x1b] = 0;
  zeroCursor = node;
  do {
    zeroCursor[0x12] = 0;
    zeroCursor = zeroCursor + 1;
    fieldsLeft = fieldsLeft + -1;
  } while (fieldsLeft != 0);
  nodeAlloc[4] = 0;
  nodeAlloc[7] = 1;
  nodeAlloc[5] = 0;
  nodeAlloc[6] = 1;
  nodeAlloc[8] = 0;
  nodeAlloc[9] = 0;
  nodeAlloc[10] = 0;
  nodeAlloc[0xb] = 0;
  arena = *(undefined4 *)(*scheduler + 0x378);
  vectorAlloc = (undefined4 *)Arena__alloc(arena,0x14);
  *vectorAlloc = arena;
  vectorAlloc[1] = 2;
  vectorAlloc[4] = arena;
  vectorAlloc[2] = 0;
  arena = Arena__alloc(arena,8);
  vectorAlloc[3] = arena;
  nodeAlloc[0x12] = vectorAlloc + 1;
  arena = *(undefined4 *)(*scheduler + 0x378);
  vectorAlloc = (undefined4 *)Arena__alloc(arena,0x14);
  *vectorAlloc = arena;
  vectorAlloc[1] = 2;
  vectorAlloc[4] = arena;
  vectorAlloc[2] = 0;
  arena = Arena__alloc(arena,8);
  vectorAlloc[3] = arena;
  nodeAlloc[0x11] = vectorAlloc + 1;
  nodeAlloc[0xc] = 0;
  externalNodes = (uint *)scheduler[5];
  vectorCount = externalNodes[1];
  if (vectorCount < *externalNodes) {
    _memset(vectorCount * 4 + externalNodes[2],0,4);
    appendSlot = (int *)(vectorCount * 4 + externalNodes[2]);
    externalNodes[1] = vectorCount + 1;
  }
  else {
    appendSlot = (int *)Vector__elementRefGrow(externalNodes,vectorCount);
  }
  *appendSlot = (int)node;
  return node;
}

/* Scheduler__expandPresubToAdd @ 0x16629c (1448 bytes) */
int Scheduler__expandPresubToAdd(scheduler)
  undefined4 *scheduler;
{
  undefined4 specialFlag;
  undefined4 newResourceClass;
  undefined4 origSrc2Select;
  uint consumerPredCount;
  uint succCount;
  uint *consumerPredEdgeVector;
  uint *succEdgeVector;
  int edgeByteOffset2;
  int consumerNode;
  int componentsLeft2;
  int newInstId;
  int succEdgeValue;
  int predEdgeValue;
  int edgeByteOffset;
  int isFetchClass;
  int counterCursor2;
  int modelSpecial;
  int canAddResult;
  int origInst;
  int counterCursor;
  int nextNode;
  int *consumerPredEdge;
  int *succEdge;
  int *predEdge;
  int balanceEnabled;
  undefined4 sourceDef;
  int operandRecord;
  uint loopIndex;
  uint loopIndex2;
  int consumerPendingPreds;
  int numSources;
  undefined4 origSrc1Select;
  undefined4 *predEdgeRef;
  uint vectorLength2;
  uint vectorLength3;
  int componentIndex;
  int producerCounterCursor;
  int *edgeMaskCursor;
  uint vectorLength;
  uint loopIndex3;
  uint predCount;
  int node;
  int *newAddInst;
  uint succReverseIndex;
  uint consumerPredReverseIndex;
  uint *predEdgeVector;
  int componentsLeft;
  int componentsLeft3;
  int unconsumedMask [4];
  int writeMaskBytes [4];
  
  newAddInst = (int *)0x0;
  node = scheduler[0x27];
  do {
    while( true ) {
      if (*(int *)(node + 8) == 0) {
        if (newAddInst != (int *)0x0) {
          (**(code **)(*newAddInst + 4))(newAddInst);
        }
        return 0;
      }
      numSources = (**(code **)(**(int **)(node + 0x38) + 0x14))(*(int **)(node + 0x38));
      if (1 < numSources) break;
loopSetNextNode:
      nextNode = *(int *)(node + 8);
      DList__unlink(node);
      node = nextNode;
    }
    componentIndex = 0;
    unconsumedMask[0] = 0x1010101;
    componentsLeft = 4;
    counterCursor = node;
    do {
      if (0 < *(int *)(counterCursor + 0x48)) {
        *(undefined1 *)((int)unconsumedMask + componentIndex) = 0;
      }
      componentIndex = componentIndex + 1;
      counterCursor = counterCursor + 4;
      componentsLeft = componentsLeft + -1;
    } while (componentsLeft != 0);
    if (unconsumedMask[0] == 0x1010101) goto loopSetNextNode;
    origInst = *(int *)(node + 0x38);
    if (newAddInst == (int *)0x0) {
      newAddInst = IRInst__create(0x12,*scheduler);
    }
    newInstId = newAddInst[0x53];
    operandRecord = IRInst__getOperandRecord(newAddInst,0);
    *(undefined4 *)(operandRecord + 0xc) = 0;
    *(int *)(operandRecord + 8) = newInstId;
    operandRecord = IRInst__getOperandRecord(origInst,0);
    newAddInst[0x27] = *(int *)(operandRecord + 0x10);
    operandRecord = IRInst__getOperandRecord(newAddInst,0);
    WriteMask__fromSelectWord(writeMaskBytes,*(undefined4 *)(operandRecord + 0x10));
    newAddInst[3] = writeMaskBytes[0];
    sourceDef = IRInst__getOperandSource(origInst,1);
    IRInst__setOperandSource(newAddInst,1,sourceDef,0,*scheduler);
    operandRecord = IRInst__getOperandRecord(origInst,1);
    origSrc1Select = *(undefined4 *)(operandRecord + 0x10);
    operandRecord = IRInst__getOperandRecord(newAddInst,1);
    *(undefined4 *)(operandRecord + 0x10) = origSrc1Select;
    sourceDef = IRInst__getOperandSource(origInst,2);
    IRInst__setOperandSource(newAddInst,2,sourceDef,0,*scheduler);
    operandRecord = IRInst__getOperandRecord(origInst,2);
    origSrc2Select = *(undefined4 *)(operandRecord + 0x10);
    operandRecord = IRInst__getOperandRecord(newAddInst,2);
    *(undefined4 *)(operandRecord + 0x10) = origSrc2Select;
    IROperand__setModifierBits(newAddInst + 0x2f,1,(uint)(*(int *)(*(int *)(origInst + 0x88) + 8) == 0x9a));
    canAddResult = (**(code **)(*(int *)scheduler[2] + 0xc))((int *)scheduler[2],newAddInst);
    if (canAddResult != 0) {
      *(int **)(node + 0x38) = newAddInst;
      *(undefined4 *)(node + 0x2c) = 0xffffffff;
      newResourceClass = (**(code **)(*(int *)scheduler[2] + 0x4c))((int *)scheduler[2],newAddInst);
      *(undefined4 *)(node + 0x58) = newResourceClass;
      balanceEnabled = Compiler__isOptionEnabled(*scheduler,0x28);
      if (balanceEnabled != 0) {
        modelSpecial = (**(code **)(*(int *)scheduler[2] + 0x34))((int *)scheduler[2],node);
        specialFlag = 1;
        if (modelSpecial != 0) goto storeNode;
      }
      specialFlag = 0;
storeNode:
      *(undefined4 *)(node + 0x5c) = specialFlag;
      loopIndex = 0;
      SchedModel__countIssuedNode(scheduler[2],node);
      predEdgeVector = *(uint **)(node + 0x44);
      predCount = predEdgeVector[1];
      if (0 < (int)predCount) {
        while( true ) {
          if (loopIndex < *predEdgeVector) {
            vectorLength = predEdgeVector[1];
            if (vectorLength <= loopIndex) {
              _memset(vectorLength * 4 + predEdgeVector[2],0,(loopIndex - vectorLength) * 4 + 4);
              predEdgeVector[1] = loopIndex + 1;
            }
            predEdgeRef = (undefined4 *)(loopIndex * 4 + predEdgeVector[2]);
          }
          else {
            predEdgeRef = (undefined4 *)Vector__elementRefGrow(predEdgeVector,loopIndex);
          }
          loopIndex = loopIndex + 1;
          predEdge = (int *)*predEdgeRef;
          if (predEdge[2] == 0) {
            predEdgeValue = *predEdge;
            componentsLeft2 = 4;
            counterCursor2 = predEdgeValue;
            edgeMaskCursor = predEdge;
            do {
              if (*(char *)(edgeMaskCursor + 6) != '\0') {
                *(int *)(counterCursor2 + 0x48) = *(int *)(counterCursor2 + 0x48) + 1;
              }
              edgeMaskCursor = (int *)((int)edgeMaskCursor + 1);
              counterCursor2 = counterCursor2 + 4;
              componentsLeft2 = componentsLeft2 + -1;
            } while (componentsLeft2 != 0);
            isFetchClass = (**(code **)(*(int *)scheduler[3] + 0x20))
                              ((int *)scheduler[3],*(undefined4 *)(predEdgeValue + 0x38));
            predEdge[7] = isFetchClass;
          }
          if (predCount == loopIndex) break;
          predEdgeVector = *(uint **)(node + 0x44);
        }
      }
      succEdgeVector = *(uint **)(node + 0x40);
      succCount = succEdgeVector[1];
      succReverseIndex = succCount - 1;
      if (-1 < (int)succReverseIndex) {
        edgeByteOffset = succReverseIndex * 4;
        loopIndex2 = 0;
        while( true ) {
          if (succReverseIndex < *succEdgeVector) {
            vectorLength2 = succEdgeVector[1];
            if (vectorLength2 <= succReverseIndex) {
              _memset(vectorLength2 * 4 + succEdgeVector[2],0,(succReverseIndex - vectorLength2) * 4 + 4);
              succEdgeVector[1] = succReverseIndex + 1;
            }
            succEdge = (int *)(edgeByteOffset + succEdgeVector[2]);
          }
          else {
            succEdge = (int *)Vector__elementRefGrow(succEdgeVector,succReverseIndex);
          }
          succEdgeValue = *succEdge;
          consumerNode = *(int *)(succEdgeValue + 4);
          if (*(int *)(consumerNode + 0x2c) < 0) {
            if (*(int *)(succEdgeValue + 8) == 0) {
              IRInst__setOperandSource(*(undefined4 *)(consumerNode + 0x38),*(undefined4 *)(succEdgeValue + 0x10),
                           *(undefined4 *)(node + 0x38),0,*scheduler);
              consumerPendingPreds = *(int *)(consumerNode + 0x34);
              if (consumerPendingPreds == 0) {
                DList__unlink(consumerNode);
                consumerPendingPreds = *(int *)(consumerNode + 0x34);
              }
              consumerPredEdgeVector = *(uint **)(consumerNode + 0x44);
              *(int *)(consumerNode + 0x34) = consumerPendingPreds + 1;
              consumerPredCount = consumerPredEdgeVector[1];
              consumerPredReverseIndex = consumerPredCount - 1;
              if (-1 < (int)consumerPredReverseIndex) {
                edgeByteOffset2 = consumerPredReverseIndex * 4;
                loopIndex3 = 0;
                while( true ) {
                  if (consumerPredReverseIndex < *consumerPredEdgeVector) {
                    vectorLength3 = consumerPredEdgeVector[1];
                    if (vectorLength3 <= consumerPredReverseIndex) {
                      _memset(vectorLength3 * 4 + consumerPredEdgeVector[2],0,(consumerPredReverseIndex - vectorLength3) * 4 + 4);
                      consumerPredEdgeVector[1] = consumerPredReverseIndex + 1;
                    }
                    consumerPredEdge = (int *)(edgeByteOffset2 + consumerPredEdgeVector[2]);
                  }
                  else {
                    consumerPredEdge = (int *)Vector__elementRefGrow(consumerPredEdgeVector,consumerPredReverseIndex);
                  }
                  consumerPredEdge = (int *)*consumerPredEdge;
                  if (((consumerPredEdge[2] == 0) && (consumerPredEdge[4] == *(int *)(succEdgeValue + 0x10))) &&
                     (0 < consumerPredEdge[5])) {
                    producerCounterCursor = *consumerPredEdge;
                    componentsLeft3 = 4;
                    do {
                      if (*(char *)(consumerPredEdge + 6) != '\0') {
                        *(int *)(producerCounterCursor + 0x48) = *(int *)(producerCounterCursor + 0x48) + -1;
                      }
                      consumerPredEdge = (int *)((int)consumerPredEdge + 1);
                      producerCounterCursor = producerCounterCursor + 4;
                      componentsLeft3 = componentsLeft3 + -1;
                    } while (componentsLeft3 != 0);
                    Vector__removeAt(*(undefined4 *)(consumerNode + 0x44),consumerPredReverseIndex);
                  }
                  loopIndex3 = loopIndex3 + 1;
                  consumerPredReverseIndex = consumerPredReverseIndex - 1;
                  edgeByteOffset2 = edgeByteOffset2 + -4;
                  if (consumerPredCount == loopIndex3) break;
                  consumerPredEdgeVector = *(uint **)(consumerNode + 0x44);
                }
              }
            }
          }
          else {
            (**(code **)(**(int **)(consumerNode + 0x38) + 0x60))(*(int **)(consumerNode + 0x38));
            Vector__removeAt(*(undefined4 *)(node + 0x40),succReverseIndex);
          }
          loopIndex2 = loopIndex2 + 1;
          succReverseIndex = succReverseIndex - 1;
          edgeByteOffset = edgeByteOffset + -4;
          if (succCount == loopIndex2) break;
          succEdgeVector = *(uint **)(node + 0x40);
        }
      }
      DList__unlink(node);
      return node;
    }
    node = *(int *)(node + 8);
  } while( true );
}

/* Scheduler__copyFetchInEdge @ 0x166844 (456 bytes) */
int Scheduler__copyFetchInEdge(scheduler, fromNode, toNode)
  int *scheduler;
  int fromNode;
  int toNode;
{
  uint vectorCount;
  uint *toPredEdges;
  int counterAddress;
  undefined4 edgeConst;
  int producerNode;
  uint vectorCount2;
  undefined4 *edgeAlloc;
  undefined4 *appendSlot;
  int edgeLatency;
  int componentIndex;
  int edgeLaneBytes;
  int *edgeCompCursor;
  uint predEdgeCount;
  int *sourceEdge;
  uint *fromPredEdges;
  undefined4 arena;
  uint loopIndex;
  int componentsLeft;
  
  loopIndex = 0;
  fromPredEdges = *(uint **)(fromNode + 0x44);
  predEdgeCount = fromPredEdges[1];
  if (0 < (int)predEdgeCount) {
    while( true ) {
      if (loopIndex < *fromPredEdges) {
        vectorCount2 = fromPredEdges[1];
        if (vectorCount2 <= loopIndex) {
          _memset(vectorCount2 * 4 + fromPredEdges[2],0,(loopIndex - vectorCount2) * 4 + 4);
          fromPredEdges[1] = loopIndex + 1;
        }
        edgeAlloc = (undefined4 *)(loopIndex * 4 + fromPredEdges[2]);
      }
      else {
        edgeAlloc = (undefined4 *)Vector__elementRefGrow(fromPredEdges,loopIndex);
      }
      sourceEdge = (int *)*edgeAlloc;
      if (sourceEdge[7] == 1) {
        arena = *(undefined4 *)(*scheduler + 0x378);
        edgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
        edgeConst = swizzleYYYY_001b0194;
        *edgeAlloc = arena;
        edgeAlloc[1] = 0;
        componentIndex = 0;
        edgeAlloc[7] = edgeConst;
        edgeAlloc[4] = 1;
        edgeLaneBytes = sourceEdge[6];
        producerNode = *sourceEdge;
        edgeLatency = sourceEdge[3];
        edgeAlloc[3] = 0;
        edgeAlloc[5] = 0;
        edgeAlloc[6] = 0;
        edgeAlloc[8] = 0;
        componentsLeft = 4;
        edgeAlloc[7] = edgeLaneBytes;
        edgeAlloc[1] = producerNode;
        edgeAlloc[4] = edgeLatency;
        edgeAlloc[2] = toNode;
        edgeCompCursor = sourceEdge;
        do {
          if (*(char *)(edgeCompCursor + 6) != '\0') {
            counterAddress = componentIndex * 4 + *sourceEdge;
            *(int *)(counterAddress + 0x48) = *(int *)(counterAddress + 0x48) + 1;
          }
          componentIndex = componentIndex + 1;
          edgeCompCursor = (int *)((int)edgeCompCursor + 1);
          componentsLeft = componentsLeft + -1;
        } while (componentsLeft != 0);
        edgeAlloc[8] = 1;
        toPredEdges = *(uint **)(toNode + 0x44);
        vectorCount = toPredEdges[1];
        if (vectorCount < *toPredEdges) {
          _memset(vectorCount * 4 + toPredEdges[2],0,4);
          appendSlot = (undefined4 *)(vectorCount * 4 + toPredEdges[2]);
          toPredEdges[1] = vectorCount + 1;
        }
        else {
          appendSlot = (undefined4 *)Vector__elementRefGrow(toPredEdges,vectorCount);
        }
        *appendSlot = edgeAlloc + 1;
        return;
      }
      loopIndex = loopIndex + 1;
      if (predEdgeCount == loopIndex) break;
      fromPredEdges = *(uint **)(fromNode + 0x44);
    }
  }
  return;
}

/* Scheduler__hasOtherFlaggedProducer @ 0x166a0c (412 bytes) */
int Scheduler__hasOtherFlaggedProducer(scheduler, node)
  undefined4 scheduler;
  int node;
{
  uint consumerPredCount;
  uint *consumerPredEdges;
  int *otherPredEdge;
  uint vectorCount;
  int *succEdgeSlot;
  uint vectorCount2;
  uint succEdgeCount;
  int consumerNode;
  uint loopIndex;
  int succEdge;
  uint loopIndex2;
  uint *succEdges;
  
  loopIndex = 0;
  succEdges = *(uint **)(node + 0x40);
  succEdgeCount = succEdges[1];
  if (0 < (int)succEdgeCount) {
    while( true ) {
      if (loopIndex < *succEdges) {
        vectorCount = succEdges[1];
        if (vectorCount <= loopIndex) {
          _memset(vectorCount * 4 + succEdges[2],0,(loopIndex - vectorCount) * 4 + 4);
          succEdges[1] = loopIndex + 1;
        }
        succEdgeSlot = (int *)(loopIndex * 4 + succEdges[2]);
      }
      else {
        succEdgeSlot = (int *)Vector__elementRefGrow(succEdges,loopIndex);
      }
      succEdge = *succEdgeSlot;
      if (*(int *)(succEdge + 8) == 0) {
        consumerNode = *(int *)(succEdge + 4);
        loopIndex2 = 0;
        consumerPredEdges = *(uint **)(consumerNode + 0x44);
        consumerPredCount = consumerPredEdges[1];
        if (0 < (int)consumerPredCount) {
          while( true ) {
            if (loopIndex2 < *consumerPredEdges) {
              vectorCount2 = consumerPredEdges[1];
              if (vectorCount2 <= loopIndex2) {
                _memset(vectorCount2 * 4 + consumerPredEdges[2],0,(loopIndex2 - vectorCount2) * 4 + 4);
                consumerPredEdges[1] = loopIndex2 + 1;
              }
              otherPredEdge = (int *)(loopIndex2 * 4 + consumerPredEdges[2]);
            }
            else {
              otherPredEdge = (int *)Vector__elementRefGrow(consumerPredEdges,loopIndex2);
            }
            otherPredEdge = (int *)*otherPredEdge;
            if ((((otherPredEdge[2] == 0) && (node != *otherPredEdge)) && (otherPredEdge[4] == *(int *)(succEdge + 0x10))
                ) && ((otherPredEdge[5] == *(int *)(succEdge + 0x14) &&
                      ((*(uint *)(*(int *)(*otherPredEdge + 0x38) + 0x14) & 0x40) != 0)))) {
              return 1;
            }
            loopIndex2 = loopIndex2 + 1;
            if (consumerPredCount == loopIndex2) break;
            consumerPredEdges = *(uint **)(consumerNode + 0x44);
          }
        }
      }
      loopIndex = loopIndex + 1;
      if (succEdgeCount == loopIndex) break;
      succEdges = *(uint **)(node + 0x40);
    }
  }
  return 0;
}

/* Scheduler__isNodeReady @ 0x166ba8 (340 bytes) */
int Scheduler__isNodeReady(scheduler, node)
  int scheduler;
  int node;
{
  int checkOrProducerEdge;
  uint vectorCount;
  undefined4 *edgeSlot;
  int producerIsFetchClass;
  undefined4 isReady;
  uint predEdgeCount;
  uint edgeIndex;
  uint *predecessorEdges;
  int *edge;
  
  if (*(int *)(scheduler + 0x2c) < *(int *)(node + 0x30)) {
loopSetIsReady:
    isReady = 0;
  }
  else {
    checkOrProducerEdge = (**(code **)(**(int **)(scheduler + 0xc) + 0x20))
                      (*(int **)(scheduler + 0xc),*(undefined4 *)(node + 0x38));
    if (checkOrProducerEdge != 0) {
      predecessorEdges = *(uint **)(node + 0x44);
      edgeIndex = 0;
      predEdgeCount = predecessorEdges[1];
      if (0 < (int)predEdgeCount) {
        while( true ) {
          if (edgeIndex < *predecessorEdges) {
            vectorCount = predecessorEdges[1];
            if (vectorCount <= edgeIndex) {
              _memset(vectorCount * 4 + predecessorEdges[2],0,(edgeIndex - vectorCount) * 4 + 4);
              predecessorEdges[1] = edgeIndex + 1;
            }
            edgeSlot = (undefined4 *)(edgeIndex * 4 + predecessorEdges[2]);
          }
          else {
            edgeSlot = (undefined4 *)Vector__elementRefGrow(predecessorEdges,edgeIndex);
          }
          edge = (int *)*edgeSlot;
          if ((((edge[2] == 0) &&
               (checkOrProducerEdge = *edge,
               *(int *)(*(int *)(checkOrProducerEdge + 0x38) + 0x158) == *(int *)(scheduler + 0x10))) &&
              (producerIsFetchClass = (**(code **)(**(int **)(scheduler + 0xc) + 0x20))
                                    (*(int **)(scheduler + 0xc),*(undefined4 *)(checkOrProducerEdge + 0x38)),
              producerIsFetchClass != 0)) &&
             ((edge[7] != 0 && (*(int *)(scheduler + 0x124) <= *(int *)(checkOrProducerEdge + 0x2c)))))
          goto loopSetIsReady;
          edgeIndex = edgeIndex + 1;
          if (predEdgeCount == edgeIndex) break;
          predecessorEdges = *(uint **)(node + 0x44);
        }
      }
    }
    isReady = 1;
  }
  return isReady;
}

/* Scheduler__freeNodes @ 0x166cfc (1024 bytes) */
int Scheduler__freeNodes(scheduler)
  int scheduler;
{
  uint succEdgeCount;
  int predVectorHeader;
  int succVectorHeader;
  int groupRecord;
  uint vectorCount;
  undefined4 *nodeSlot;
  uint vectorCount2;
  int *edgeSlot;
  int edgeAlloc;
  uint nodeCount;
  int *node;
  uint loopIndex;
  uint loopIndex2;
  uint *vector;
  
  loopIndex = 0;
  DList__isEmpty(scheduler + 0x34);
  DList__isEmpty(scheduler + 0x4c);
  DList__isEmpty(scheduler + 100);
  DList__isEmpty(scheduler + 0x7c);
  DList__initSentinel(scheduler + 0x94);
  vector = *(uint **)(scheduler + 0x18);
  nodeCount = vector[1];
  if (0 < (int)nodeCount) {
    while( true ) {
      if (loopIndex < *vector) {
        vectorCount = vector[1];
        if (vectorCount <= loopIndex) {
          _memset(vectorCount * 4 + vector[2],0,(loopIndex - vectorCount) * 4 + 4);
          vector[1] = loopIndex + 1;
        }
        nodeSlot = (undefined4 *)(loopIndex * 4 + vector[2]);
      }
      else {
        nodeSlot = (undefined4 *)Vector__elementRefGrow(vector,loopIndex);
      }
      loopIndex = loopIndex + 1;
      node = (int *)*nodeSlot;
      loopIndex2 = 0;
      *(undefined4 *)(node[0xe] + 0x150) = 0;
      vector = (uint *)node[0x10];
      succEdgeCount = vector[1];
      if (0 < (int)succEdgeCount) {
        while( true ) {
          if (loopIndex2 < *vector) {
            vectorCount2 = vector[1];
            if (vectorCount2 <= loopIndex2) {
              _memset(vectorCount2 * 4 + vector[2],0,(loopIndex2 - vectorCount2) * 4 + 4);
              vector[1] = loopIndex2 + 1;
            }
            edgeSlot = (int *)(loopIndex2 * 4 + vector[2]);
          }
          else {
            edgeSlot = (int *)Vector__elementRefGrow(vector,loopIndex2);
          }
          loopIndex2 = loopIndex2 + 1;
          edgeAlloc = *edgeSlot;
          if (edgeAlloc != 0) {
            Arena__free(*(undefined4 *)(edgeAlloc + -4),edgeAlloc + -4);
          }
          if (succEdgeCount == loopIndex2) break;
          vector = (uint *)node[0x10];
        }
      }
      groupRecord = node[0x18];
      if (groupRecord != 0) {
        *(int *)(groupRecord + 0x10) = *(int *)(groupRecord + 0x10) + -1;
        groupRecord = node[0x18];
        if ((*(int *)(groupRecord + 0x10) < 1) && (groupRecord != 0)) {
          Arena__free(*(undefined4 *)(groupRecord + -4),groupRecord + -4);
        }
      }
      succVectorHeader = node[0x10];
      if (succVectorHeader != 0) {
        Arena__free(*(undefined4 *)(succVectorHeader + 0xc),*(undefined4 *)(succVectorHeader + 8));
        Arena__free(*(undefined4 *)(succVectorHeader + -4),succVectorHeader + -4);
      }
      predVectorHeader = node[0x11];
      if (predVectorHeader != 0) {
        Arena__free(*(undefined4 *)(predVectorHeader + 0xc),*(undefined4 *)(predVectorHeader + 8));
        Arena__free(*(undefined4 *)(predVectorHeader + -4),predVectorHeader + -4);
      }
      (**(code **)(*node + 4))(node);
      if (nodeCount == loopIndex) break;
      vector = *(uint **)(scheduler + 0x18);
    }
  }
  vector = *(uint **)(scheduler + 0x14);
  loopIndex = 0;
  nodeCount = vector[1];
  if (0 < (int)nodeCount) {
    while( true ) {
      if (loopIndex < *vector) {
        vectorCount = vector[1];
        if (vectorCount <= loopIndex) {
          _memset(vectorCount * 4 + vector[2],0,(loopIndex - vectorCount) * 4 + 4);
          vector[1] = loopIndex + 1;
        }
        nodeSlot = (undefined4 *)(loopIndex * 4 + vector[2]);
      }
      else {
        nodeSlot = (undefined4 *)Vector__elementRefGrow(vector,loopIndex);
      }
      loopIndex = loopIndex + 1;
      node = (int *)*nodeSlot;
      loopIndex2 = 0;
      vector = (uint *)node[0x10];
      succEdgeCount = vector[1];
      if (0 < (int)succEdgeCount) {
        while( true ) {
          if (loopIndex2 < *vector) {
            vectorCount2 = vector[1];
            if (vectorCount2 <= loopIndex2) {
              _memset(vectorCount2 * 4 + vector[2],0,(loopIndex2 - vectorCount2) * 4 + 4);
              vector[1] = loopIndex2 + 1;
            }
            edgeSlot = (int *)(loopIndex2 * 4 + vector[2]);
          }
          else {
            edgeSlot = (int *)Vector__elementRefGrow(vector,loopIndex2);
          }
          loopIndex2 = loopIndex2 + 1;
          edgeAlloc = *edgeSlot;
          if (edgeAlloc != 0) {
            Arena__free(*(undefined4 *)(edgeAlloc + -4),edgeAlloc + -4);
          }
          if (succEdgeCount == loopIndex2) break;
          vector = (uint *)node[0x10];
        }
      }
      groupRecord = node[0x18];
      if (groupRecord != 0) {
        *(int *)(groupRecord + 0x10) = *(int *)(groupRecord + 0x10) + -1;
        groupRecord = node[0x18];
        if ((*(int *)(groupRecord + 0x10) < 1) && (groupRecord != 0)) {
          Arena__free(*(undefined4 *)(groupRecord + -4),groupRecord + -4);
        }
      }
      succVectorHeader = node[0x10];
      if (succVectorHeader != 0) {
        Arena__free(*(undefined4 *)(succVectorHeader + 0xc),*(undefined4 *)(succVectorHeader + 8));
        Arena__free(*(undefined4 *)(succVectorHeader + -4),succVectorHeader + -4);
      }
      predVectorHeader = node[0x11];
      if (predVectorHeader != 0) {
        Arena__free(*(undefined4 *)(predVectorHeader + 0xc),*(undefined4 *)(predVectorHeader + 8));
        Arena__free(*(undefined4 *)(predVectorHeader + -4),predVectorHeader + -4);
      }
      (**(code **)(*node + 4))(node);
      if (nodeCount == loopIndex) break;
      vector = *(uint **)(scheduler + 0x14);
    }
  }
  *(undefined4 *)(*(int *)(scheduler + 0x18) + 4) = 0;
  *(undefined4 *)(*(int *)(scheduler + 0x14) + 4) = 0;
  return;
}

/* Scheduler__computeNodePriorities @ 0x1670fc (2424 bytes) */
int Scheduler__computeNodePriorities(scheduler)
  int *scheduler;
{
  undefined4 arena;
  uint *heightCursor;
  uint *predEdges;
  uint *succEdges;
  int *descendantNodeSlot;
  int *predEdge;
  int *succEdgeSlot;
  int *nodeSlot;
  uint descendantBit;
  uint predEdgeIndex;
  uint fetchSlotWordOffset;
  uint descendantBits;
  uint descendantNodeIndex;
  uint fetchSlot;
  uint succEdgeIndex;
  int sortIndex;
  int bucketCount;
  int descendantByteOffset;
  int threadIsFetchClass;
  int producerCountCursor;
  int resourceSlot10Result;
  int isTextureFetch;
  int nodeHeight;
  int nodeDepth;
  int selectsRewritable;
  int bucketsLeft;
  int targetDepth;
  int minPriority;
  int priorityThreshold;
  int halfTotal;
  int largestBucket;
  int maxNodeHeight;
  int nodeByteOffset;
  int wordsLeft;
  int zeroOffset;
  bool hasDeepFetch;
  bool repeatPass;
  bool moreBits;
  int balanceEnabled;
  int *bitSetCursor;
  undefined4 *allocation;
  int descendantMasks;
  uint vectorCount;
  int edge;
  uint vectorCount2;
  int nextNodeByteOffset;
  int loopIndex;
  int node;
  int *usedFetchSlots;
  uint processedCount;
  uint nodeIndex;
  uint *descendantMask;
  uint succEdgeCount;
  uint nodeCount;
  undefined4 flagValue;
  uint *allNodes;
  int maxHeight;
  int neighbourNode;
  uint heightHistogram [4];
  int maxDepth;
  uint totalNodes;
  
  arena = *(undefined4 *)(*scheduler + 0x378);
  nodeCount = *(uint *)(scheduler[6] + 4);
  allocation = (undefined4 *)Arena__alloc(arena,0x10);
  usedFetchSlots = allocation + 1;
  allocation[1] = 1;
  *allocation = arena;
  allocation[2] = 0x20;
  loopIndex = 0;
  bitSetCursor = usedFetchSlots;
  do {
    repeatPass = loopIndex == -1;
    bitSetCursor[2] = 0;
    loopIndex = loopIndex + 1;
    bitSetCursor = bitSetCursor + 1;
  } while (repeatPass);
  descendantMasks = Arena__alloc(*(undefined4 *)(*scheduler + 0x378),nodeCount << 2);
  wordsLeft = *usedFetchSlots;
  if (wordsLeft != 0) {
    bitSetCursor = usedFetchSlots;
    if (wordsLeft == 0) {
      wordsLeft = 1;
    }
    do {
      bitSetCursor[2] = 0;
      bitSetCursor = bitSetCursor + 1;
      wordsLeft = wordsLeft + -1;
    } while (wordsLeft != 0);
  }
  SchedModel__resetCounters(scheduler[2]);
  maxHeight = 4;
  zeroOffset = 0;
  do {
    *(undefined4 *)(zeroOffset + (int)heightHistogram) = 0;
    zeroOffset = zeroOffset + 4;
    maxHeight = maxHeight + -1;
  } while (maxHeight != 0);
  nodeIndex = nodeCount - 1;
  if ((int)nodeIndex < 0) {
    maxHeight = 0;
    hasDeepFetch = false;
    maxDepth = 0;
  }
  else {
    nodeByteOffset = nodeIndex * 4;
    nextNodeByteOffset = nodeByteOffset + 4;
    descendantMask = (uint *)(descendantMasks + nodeByteOffset);
    maxHeight = 0;
    hasDeepFetch = false;
    maxDepth = 0;
    processedCount = 0;
    totalNodes = nodeCount;
    do {
      allNodes = (uint *)scheduler[6];
      if (nodeIndex < *allNodes) {
        vectorCount = allNodes[1];
        if (vectorCount <= nodeIndex) {
          _memset(vectorCount * 4 + allNodes[2],0,(nodeIndex - vectorCount) * 4 + 4);
          allNodes[1] = nodeCount;
        }
        nodeSlot = (int *)(nodeByteOffset + allNodes[2]);
      }
      else {
        nodeSlot = (int *)Vector__elementRefGrow(allNodes,nodeIndex);
      }
      node = *nodeSlot;
      balanceEnabled = Compiler__isOptionEnabled(*scheduler,0x28);
      if (balanceEnabled == 0) {
loopSetFlagValue:
        flagValue = 0;
      }
      else {
        selectsRewritable = (**(code **)(*(int *)scheduler[2] + 0x34))((int *)scheduler[2],node);
        flagValue = 1;
        if (selectsRewritable == 0) goto loopSetFlagValue;
      }
      *(undefined4 *)(node + 0x5c) = flagValue;
      succEdgeIndex = 0;
      flagValue = (**(code **)(*(int *)scheduler[2] + 0x4c))
                         ((int *)scheduler[2],*(undefined4 *)(node + 0x38));
      *(undefined4 *)(node + 0x58) = flagValue;
      (**(code **)(*(int *)scheduler[2] + 0x48))((int *)scheduler[2],node);
      (**(code **)(*(int *)scheduler[2] + 0x44))((int *)scheduler[2],node);
      SchedModel__countIssuedNode(scheduler[2],node);
      *descendantMask = 0;
      succEdges = *(uint **)(node + 0x40);
      succEdgeCount = succEdges[1];
      if (0 < (int)succEdgeCount) {
        while( true ) {
          if (succEdgeIndex < *succEdges) {
            vectorCount2 = succEdges[1];
            if (vectorCount2 <= succEdgeIndex) {
              _memset(vectorCount2 * 4 + succEdges[2],0,(succEdgeIndex - vectorCount2) * 4 + 4);
              succEdges[1] = succEdgeIndex + 1;
            }
            succEdgeSlot = (int *)(succEdgeIndex * 4 + succEdges[2]);
          }
          else {
            succEdgeSlot = (int *)Vector__elementRefGrow(succEdges,succEdgeIndex);
          }
          succEdgeIndex = succEdgeIndex + 1;
          edge = *succEdgeSlot;
          nodeDepth = *(int *)(node + 0x14);
          neighbourNode = *(int *)(edge + 4);
          *(int *)(neighbourNode + 0x34) = *(int *)(neighbourNode + 0x34) + 1;
          edge = *(int *)(edge + 0xc) + *(int *)(neighbourNode + 0x14);
          if (nodeDepth < edge) {
            nodeDepth = edge;
          }
          edge = *(int *)(neighbourNode + 0x3c);
          *(int *)(node + 0x14) = nodeDepth;
          if ((int)nodeIndex < edge) {
            descendantBits = *(int *)(descendantMasks + edge * 4) << (edge - nodeIndex & 0x3f) | *descendantMask;
            *descendantMask = descendantBits;
            *descendantMask = descendantBits | 1 << ((*(int *)(neighbourNode + 0x3c) - nodeIndex) - 1 & 0x3f);
          }
          if (succEdgeCount == succEdgeIndex) break;
          succEdges = *(uint **)(node + 0x40);
        }
      }
      nodeHeight = *(int *)(node + 0xc);
      if (maxHeight < nodeHeight) {
        maxHeight = nodeHeight;
      }
      if (*(int *)(*(int *)(*scheduler + 0x30c) + 0x54) <= maxHeight) {
        Compiler__fail(*scheduler,0xf);
      }
      edge = (**(code **)(*(int *)scheduler[3] + 0x20))
                        ((int *)scheduler[3],*(undefined4 *)(node + 0x38));
      if ((edge != 0) ||
         (edge = (**(code **)(*(int *)scheduler[3] + 0x24))
                            ((int *)scheduler[3],*(undefined4 *)(node + 0x38)), edge != 0)) {
        if (nodeHeight < 4) {
          heightHistogram[nodeHeight] = heightHistogram[nodeHeight] + 1;
        }
        if (0 < nodeHeight) {
          hasDeepFetch = true;
        }
        scheduler[0x65] = scheduler[0x65] + 1;
        isTextureFetch = (**(code **)(**(int **)(node + 0x38) + 0x30))(*(int **)(node + 0x38));
        if (isTextureFetch != 0) {
          fetchSlot = *(uint *)(*(int *)(node + 0x38) + 0x134);
          if ((int)fetchSlot < 0x20) {
            if ((int)fetchSlot < 0) goto storeNode;
          }
          else {
            Compiler__fail(*scheduler,0xf);
          }
          fetchSlotWordOffset = fetchSlot >> 3 & 0x1ffffffc;
          *(uint *)((int)usedFetchSlots + fetchSlotWordOffset + 8) =
               1 << (fetchSlot & 0x1f) | *(uint *)((int)usedFetchSlots + fetchSlotWordOffset + 8);
        }
      }
storeNode:
      *(uint *)(node + 0x10) = nodeIndex;
      if (*(int *)(node + 0x1c) == 0) {
        resourceSlot10Result = (**(code **)(*(int *)scheduler[2] + 0x28))
                          ((int *)scheduler[2],*(undefined4 *)(node + 0x38));
        flagValue = 0;
        if (resourceSlot10Result != 0) goto setFlagValue;
      }
      else {
setFlagValue:
        flagValue = 1;
      }
      predEdges = *(uint **)(node + 0x44);
      predEdgeIndex = 0;
      *(undefined4 *)(node + 0x1c) = flagValue;
      vectorCount = predEdges[1];
      if (0 < (int)vectorCount) {
        do {
          if (predEdgeIndex < *predEdges) {
            vectorCount2 = predEdges[1];
            if (vectorCount2 <= predEdgeIndex) {
              _memset(vectorCount2 * 4 + predEdges[2],0,(predEdgeIndex - vectorCount2) * 4 + 4);
              predEdges[1] = predEdgeIndex + 1;
            }
            predEdge = (int *)(predEdgeIndex * 4 + predEdges[2]);
          }
          else {
            predEdge = (int *)Vector__elementRefGrow(predEdges,predEdgeIndex);
          }
          predEdgeIndex = predEdgeIndex + 1;
          predEdge = (int *)*predEdge;
          if (predEdge[2] == 0) {
            edge = *predEdge;
            neighbourNode = 4;
            producerCountCursor = edge;
            do {
              if (*(char *)(predEdge + 6) != '\0') {
                *(int *)(producerCountCursor + 0x48) = *(int *)(producerCountCursor + 0x48) + 1;
              }
              predEdge = (int *)((int)predEdge + 1);
              producerCountCursor = producerCountCursor + 4;
              neighbourNode = neighbourNode + -1;
            } while (neighbourNode != 0);
            if ((*(int *)(edge + 0x1c) != 0) || (flagValue = 0, *(int *)(node + 0x1c) != 0)) {
              flagValue = 1;
            }
            *(undefined4 *)(edge + 0x1c) = flagValue;
            threadIsFetchClass = (**(code **)(*(int *)scheduler[3] + 0x20))
                              ((int *)scheduler[3],*(undefined4 *)(node + 0x38));
            if ((threadIsFetchClass == 0) &&
               (threadIsFetchClass = (**(code **)(*(int *)scheduler[3] + 0x24))
                                  ((int *)scheduler[3],*(undefined4 *)(node + 0x38)), threadIsFetchClass == 0)) {
              neighbourNode = *(int *)(edge + 0xc);
              nodeHeight = *(int *)(node + 0xc);
              if (neighbourNode < *(int *)(node + 0xc)) {
loopSetNeighbourNode:
                neighbourNode = nodeHeight;
              }
            }
            else {
              neighbourNode = *(int *)(edge + 0xc);
              nodeHeight = *(int *)(node + 0xc) + 1;
              if (neighbourNode < nodeHeight) goto loopSetNeighbourNode;
            }
            *(int *)(edge + 0xc) = neighbourNode;
          }
          if (vectorCount == predEdgeIndex) break;
          predEdges = *(uint **)(node + 0x44);
        } while( true );
      }
      descendantBit = 0;
      descendantByteOffset = nextNodeByteOffset;
      descendantNodeIndex = nodeCount;
      do {
        if ((1 << (descendantBit & 0x3f) & *descendantMask) != 0) {
          allNodes = (uint *)scheduler[6];
          if (descendantNodeIndex < *allNodes) {
            vectorCount2 = allNodes[1];
            if (vectorCount2 <= descendantNodeIndex) {
              _memset(vectorCount2 * 4 + allNodes[2],0,(descendantNodeIndex - vectorCount2) * 4 + 4);
              allNodes[1] = descendantNodeIndex + 1;
            }
            descendantNodeSlot = (int *)(descendantByteOffset + allNodes[2]);
          }
          else {
            descendantNodeSlot = (int *)Vector__elementRefGrow(allNodes,descendantNodeIndex);
          }
          if (*(int *)(*descendantNodeSlot + 0x5c) == 0) {
            edge = *(int *)(*descendantNodeSlot + 0x58);
            if (edge == 1) {
              *(int *)(node + 0x24) = *(int *)(node + 0x24) + 1;
            }
            else if (edge == 2) {
              *(int *)(node + 0x28) = *(int *)(node + 0x28) + 1;
            }
          }
          else {
            *(int *)(node + 0x20) = *(int *)(node + 0x20) + 1;
          }
        }
        descendantNodeIndex = descendantNodeIndex + 1;
        moreBits = descendantBit != 0x1f;
        descendantByteOffset = descendantByteOffset + 4;
        descendantBit = descendantBit + 1;
      } while (moreBits);
      if (maxDepth < *(int *)(node + 0x14)) {
        maxDepth = *(int *)(node + 0x14);
      }
      processedCount = processedCount + 1;
      nodeIndex = nodeIndex - 1;
      nodeCount = nodeCount - 1;
      nextNodeByteOffset = nextNodeByteOffset + -4;
      descendantMask = descendantMask + -1;
      nodeByteOffset = nodeByteOffset + -4;
    } while (processedCount != totalNodes);
  }
  targetDepth = (**(code **)(*(int *)scheduler[2] + 0x5c))((int *)scheduler[2]);
  scheduler[0x44] = maxDepth;
  scheduler[0x45] = targetDepth;
  scheduler[9] = (uint)(maxDepth <= targetDepth);
  maxNodeHeight = *(int *)(*(int *)(*scheduler + 0x30c) + 0x54);
  if (4 < maxNodeHeight) {
    bucketsLeft = 4;
    scheduler[10] = 8;
    largestBucket = 0;
    maxHeight = 0;
    do {
      bucketCount = *(int *)(maxHeight + (int)heightHistogram);
      if (largestBucket < bucketCount) {
        largestBucket = bucketCount;
      }
      maxHeight = maxHeight + 4;
      bucketsLeft = bucketsLeft + -1;
    } while (bucketsLeft != 0);
    largestBucket = (**(code **)(*(int *)scheduler[2] + 0x58))((int *)scheduler[2],largestBucket,maxDepth,targetDepth);
    scheduler[8] = largestBucket;
    goto checkUsedFetchSlots;
  }
  if (-1 < maxHeight) {
    sortIndex = 0;
    descendantMask = heightHistogram;
    do {
      sortIndex = sortIndex + 1;
      if (sortIndex <= maxHeight) {
        heightCursor = heightHistogram + sortIndex;
        node = sortIndex;
        do {
          nodeCount = *descendantMask;
          if ((int)nodeCount < (int)*heightCursor) {
            *descendantMask = *heightCursor;
            *heightCursor = nodeCount;
          }
          node = node + 1;
          heightCursor = heightCursor + 1;
        } while (node <= maxHeight);
      }
      descendantMask = descendantMask + 1;
    } while (sortIndex <= maxHeight);
  }
  maxNodeHeight = maxNodeHeight - maxHeight;
  if (maxNodeHeight + -1 < 1) {
    scheduler[10] = heightHistogram[0];
  }
  else {
    nodeCount = heightHistogram[1];
    if ((int)heightHistogram[1] < (int)heightHistogram[0] / maxNodeHeight) {
      nodeCount = (int)heightHistogram[0] / maxNodeHeight;
    }
    scheduler[10] = nodeCount;
    if ((int)(maxNodeHeight * nodeCount) < (int)heightHistogram[0]) {
      scheduler[10] = nodeCount + 1;
    }
    if ((maxNodeHeight + -1 == 2) && ((int)heightHistogram[0] < (int)(heightHistogram[1] << 1))) {
      halfTotal = ((int)heightHistogram[0] >> 1) + (uint)((int)heightHistogram[0] < 0 && (heightHistogram[0] & 1) != 0);
      if ((int)heightHistogram[2] < halfTotal) {
        heightHistogram[2] = halfTotal;
      }
      if ((int)(heightHistogram[2] << 1) < (int)heightHistogram[0]) {
        heightHistogram[2] = heightHistogram[2] + 1;
      }
      if ((int)heightHistogram[2] < scheduler[10]) {
        scheduler[10] = heightHistogram[2];
      }
    }
  }
  priorityThreshold = (**(code **)(*(int *)scheduler[2] + 0x58))((int *)scheduler[2],heightHistogram[0],maxDepth,targetDepth);
  scheduler[8] = priorityThreshold;
  if (priorityThreshold == 0) {
    if ((hasDeepFetch) && (priorityThreshold = allocation[2], priorityThreshold != 0)) {
      nodeIndex = 0;
      nodeCount = 0;
      do {
        if ((*(uint *)((int)usedFetchSlots + (nodeIndex >> 3 & 0x1ffffffc) + 8) >> (nodeIndex & 0x1f) & 1) != 0)
        {
          nodeCount = nodeCount + 1;
        }
        nodeIndex = nodeIndex + 1;
        priorityThreshold = priorityThreshold + -1;
      } while (priorityThreshold != 0);
      if (6 < nodeCount) goto setMinPriority;
    }
    minPriority = scheduler[10];
    if (minPriority < 0x400) {
      minPriority = 0x400;
    }
  }
  else {
setMinPriority:
    minPriority = scheduler[10];
    if (minPriority < 1) {
      minPriority = 1;
    }
  }
  scheduler[10] = minPriority;
checkUsedFetchSlots:
  if (usedFetchSlots != (int *)0x0) {
    Arena__free(*allocation,allocation);
  }
  return Arena__free(*(undefined4 *)(*scheduler + 0x378),descendantMasks);
}

/* SchedNode__getLastConsumerCycle @ 0x167a74 (244 bytes) */
int SchedNode__getLastConsumerCycle(node, component)
  int node;
  int component;
{
  uint vectorFilledCount;
  int *edgeSlot;
  int edge;
  uint vectorFilledCount2;
  int latestCycle;
  uint loopIndex;
  uint *successorEdges;
  
  loopIndex = 0;
  successorEdges = *(uint **)(node + 0x40);
  latestCycle = *(int *)(node + 0x2c);
  vectorFilledCount2 = successorEdges[1];
  if (0 < (int)vectorFilledCount2) {
    while( true ) {
      if (loopIndex < *successorEdges) {
        vectorFilledCount = successorEdges[1];
        if (vectorFilledCount <= loopIndex) {
          _memset(vectorFilledCount * 4 + successorEdges[2],0,(loopIndex - vectorFilledCount) * 4 + 4);
          successorEdges[1] = loopIndex + 1;
        }
        edgeSlot = (int *)(loopIndex * 4 + successorEdges[2]);
      }
      else {
        edgeSlot = (int *)Vector__elementRefGrow(successorEdges,loopIndex);
      }
      loopIndex = loopIndex + 1;
      edge = *edgeSlot;
      if (((*(int *)(edge + 8) == 0) && (*(char *)(component + edge + 0x18) != '\0')) &&
         (edge = *(int *)(*(int *)(edge + 4) + 0x2c), latestCycle < edge)) {
        latestCycle = edge;
      }
      if (vectorFilledCount2 == loopIndex) break;
      successorEdges = *(uint **)(node + 0x40);
    }
  }
  return latestCycle;
}

/* Scheduler__findFreeTempRegister @ 0x167b68 (692 bytes) */
int Scheduler__findFreeTempRegister(scheduler, registerFile, componentMask)
  int *scheduler;
  int registerFile;
  undefined4 componentMask;
{
  int wasteCount;
  int componentIndex;
  bool componentFree;
  unsigned int ghidra_home[8] = { scheduler, registerFile, componentMask, 0, 0, 0, 0, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  bool isLiveOut;
  char requestedByte;
  int *hwLimits;
  uint firstReg;
  uint endReg;
  int writerNode;
  int componentNumber;
  int bestWaste;
  int highWater;
  uint bestReg;
  char *requestedMaskCursor;
  int regByteOffset;
  uint reg;
  int componentsLeft;
  uint busyMask [7];
  
  (*(unsigned int *)((unsigned char *)ghidra_home + 8)) = componentMask;
  if (registerFile != 1) {
    firstReg = 0;
    hwLimits = *(int **)(*scheduler + 0x30c);
    endReg = (**(code **)(*hwLimits + 0x138))(hwLimits,*scheduler);
    highWater = scheduler[0x66];
  }
  else {
    hwLimits = *(int **)(*scheduler + 0x30c);
    firstReg = (**(code **)(*hwLimits + 0x138))(hwLimits,*scheduler);
    endReg = scheduler[0x51];
    highWater = firstReg + scheduler[0x67];
  }
  bestReg = 0xffffffff;
  if ((int)firstReg < (int)endReg) {
    regByteOffset = firstReg << 2;
    bestWaste = 4;
    reg = firstReg;
    do {
      isLiveOut = (*(uint *)((reg >> 3 & 0x1ffffffc) + scheduler[0x4c] + 8) >> (reg & 0x1f) & 1) !=
              0;
      if ((isLiveOut) && (highWater < (int)reg)) {
        if ((int)bestReg < 0) {
          bestReg = reg;
        }
        break;
      }
      busyMask[0] = 0;
      componentNumber = 0;
      componentsLeft = 4;
      hwLimits = scheduler;
      do {
        writerNode = *(int *)(hwLimits[0x4d] + regByteOffset);
        if (((writerNode != 0) && (0 < *(int *)(componentNumber * 4 + writerNode + 0x48))) &&
           (*(uint **)(writerNode + 0x60) != (uint *)0x0)) {
          busyMask[0] = busyMask[0] | **(uint **)(writerNode + 0x60);
        }
        componentNumber = componentNumber + 1;
        hwLimits = hwLimits + 1;
        componentsLeft = componentsLeft + -1;
      } while (componentsLeft != 0);
      if (isLiveOut) {
        componentIndex = 0;
        wasteCount = 0;
        requestedMaskCursor = (char *)&(*(unsigned int *)((unsigned char *)ghidra_home + 8));
        hwLimits = scheduler;
        do {
          if ((*(char *)((int)busyMask + componentIndex) == '\0') &&
             ((*(int *)(hwLimits[0x4d] + regByteOffset) == 0 ||
              (*(int *)(componentIndex * 4 + *(int *)(hwLimits[0x4d] + regByteOffset) + 0x48) < 1)))) {
            requestedByte = *requestedMaskCursor;
            if (requestedByte == '\0') {
              wasteCount = wasteCount + 1;
            }
loopCheckRequestedByte:
            if (((requestedByte != '\0') && (writerNode = *(int *)(scheduler[1] + 0x38), writerNode != 0)) &&
               ((*(uint *)(writerNode + 0x94) == reg &&
                ((((writerNode = IRInst__isLaneWritten(writerNode,componentIndex), writerNode != 0 &&
                   (writerNode = *(int *)(hwLimits[0x4d] + regByteOffset), writerNode != 0)) &&
                  (*(int *)(writerNode + 0x38) == *(int *)(scheduler[1] + 0x38))) &&
                 (writerNode = ((int (*)())SchedNode__getLastConsumerCycle)(writerNode,componentIndex), writerNode == scheduler[0xb])))))) goto setComponentFree;
            componentFree = true;
          }
          else {
            requestedByte = '\0';
            if (*requestedMaskCursor == '\0') goto loopCheckRequestedByte;
setComponentFree:
            componentFree = false;
          }
          componentIndex = componentIndex + 1;
          if (!componentFree) goto setReg;
          requestedMaskCursor = requestedMaskCursor + 1;
          hwLimits = hwLimits + 1;
        } while (componentIndex != 4);
        if (((int)bestReg < 0) || (wasteCount < bestWaste)) {
          bestWaste = wasteCount;
          bestReg = reg;
        }
      }
setReg:
      reg = reg + 1;
      regByteOffset = regByteOffset + 4;
    } while (reg != endReg);
  }
  if (registerFile != 1) {
    highWater = scheduler[0x66];
    if (scheduler[0x66] < (int)(bestReg - firstReg)) {
      highWater = bestReg - firstReg;
    }
    scheduler[0x66] = highWater;
  }
  else {
    highWater = scheduler[0x67];
    if (scheduler[0x67] < (int)(bestReg - firstReg)) {
      highWater = bestReg - firstReg;
    }
    scheduler[0x67] = highWater;
  }
  return bestReg;
}

/* Scheduler__createCopyNode @ 0x167e1c (216 bytes) */
int Scheduler__createCopyNode(scheduler, sourceInst, writeMask, readyCycle, priorityRecord)
  int *scheduler;
  int sourceInst;
  undefined4 writeMask;
  undefined4 readyCycle;
  undefined4 priorityRecord;
{
  uint sourceFlags;
  int inst;
  undefined4 callResult;
  int programStats;
  undefined4 writeMaskOut [2];
  
  programStats = *(int *)(*scheduler + 0x6c4);
  inst = IRInst__create(0x31,*scheduler);
  *(undefined4 *)(inst + 0x98) = 0;
  *(undefined4 *)(inst + 0x94) = *(undefined4 *)(inst + 0x14c);
  *(undefined4 *)(inst + 0x9c) = writeMask;
  IRInst__setOperandSource(inst,1,sourceInst,0,*scheduler);
  WriteMask__fromSelectWord(writeMaskOut,writeMask);
  sourceFlags = *(uint *)(sourceInst + 0x14);
  *(undefined4 *)(inst + 0xc) = writeMaskOut[0];
  if ((sourceFlags & 0x20) == 0) {
    *(uint *)(inst + 0x14) = *(uint *)(inst + 0x14) & 0xffffffdf;
  }
  else {
    *(uint *)(inst + 0x14) = *(uint *)(inst + 0x14) | 0x20;
  }
  IRInst__clearSourceSelectsOfUnwrittenComponents(inst);
  *(int *)(programStats + 0x23c) = *(int *)(programStats + 0x23c) + 1;
  callResult = ((int (*)())Scheduler__createNode)(scheduler,inst,priorityRecord,readyCycle);
  return callResult;
}

/* Scheduler__insertOperandCopy @ 0x167ef4 (1396 bytes) */
int Scheduler__insertOperandCopy(scheduler, node)
  int *scheduler;
  int node;
{
  int sourceRegId;
  int isMix;
  undefined4 sourceDef2;
  int operandRecord3;
  int loopIndex;
  int copyNode;
  int *operandVReg;
  undefined4 copyDestField;
  int operandRecord;
  int operandCount;
  int fileBase0;
  int fileBase1;
  uint staleArg9;
  uint operandBlock;
  int *inst;
  int compiler;
  int *target;
  undefined4 copySelectOutB;
  undefined4 copyReadMaskOut;
  undefined4 copySelectOutA;
  undefined4 readMaskOut [3];
  
  inst = *(int **)(node + 0x38);
  copyNode = (**(code **)(*inst + 0x14))(inst,node);
  if ((copyNode < 3) || (*(int *)(inst[0x22] + 8) == 0x14)) goto setCopyNode;
  copyNode = IRInst__getOperandSource(inst,1);
  if (*(int *)(copyNode + 0x98) != 0) {
    operandVReg = (int *)IRInst__getOperandSource(inst,1);
    copyNode = (**(code **)(*operandVReg + 0x60))(operandVReg);
    if (copyNode == 0) goto setCopyNode;
    sourceDef2 = IRInst__getOperandSource(inst,1);
    copyNode = IRInst__getOperandSource(sourceDef2,1);
    if (*(int *)(copyNode + 0x98) != 0) goto setCopyNode;
  }
  copyNode = IRInst__getOperandSource(inst,2);
  if (*(int *)(copyNode + 0x98) != 0) {
    operandVReg = (int *)IRInst__getOperandSource(inst,2);
    copyNode = (**(code **)(*operandVReg + 0x60))(operandVReg);
    if (copyNode == 0) goto setCopyNode;
    sourceDef2 = IRInst__getOperandSource(inst,2);
    copyNode = IRInst__getOperandSource(sourceDef2,1);
    if (*(int *)(copyNode + 0x98) != 0) goto setCopyNode;
  }
  copyNode = IRInst__getOperandSource(inst,3);
  if (*(int *)(copyNode + 0x98) != 0) {
    operandVReg = (int *)IRInst__getOperandSource(inst,3);
    copyNode = (**(code **)(*operandVReg + 0x60))(operandVReg);
    if (copyNode != 0) {
      sourceDef2 = IRInst__getOperandSource(inst,3);
      copyNode = IRInst__getOperandSource(sourceDef2,1);
      if (*(int *)(copyNode + 0x98) == 0) goto setSourceDef2;
    }
setCopyNode:
    copyNode = -1;
    for (loopIndex = 1; operandCount = (**(code **)(*inst + 0x14))(inst), loopIndex <= operandCount; loopIndex = loopIndex + 1) {
      operandVReg = (int *)IRInst__getOperandSource(inst,loopIndex);
      operandCount = (**(code **)(*operandVReg + 0x60))(operandVReg);
      if (operandCount != 0) {
        operandVReg = (int *)IRInst__getOperandSource(operandVReg,1);
      }
      if (operandVReg[0x26] == 1) {
        operandCount = operandVReg[0x25];
        if ((operandVReg[5] & 0x40U) == 0) {
          compiler = *scheduler;
          target = *(int **)(compiler + 0x30c);
          fileBase0 = (**(code **)(*target + 0x138))(target,compiler);
          fileBase1 = (**(code **)(*target + 0x140))(target,compiler);
          compiler = (**(code **)(*target + 0x13c))(target,compiler);
          operandCount = operandCount + fileBase0 + fileBase1 + compiler;
        }
        if (copyNode < 0) {
          copyNode = operandCount;
        }
        if (((*(int *)(operandVReg[0x22] + 8) != 0x8e) || ((operandVReg[5] & 0x40U) != 0)) &&
           ((operandVReg[0x56] == scheduler[4] ||
            (*(int *)(scheduler[1] + 0x474) == *(int *)(operandVReg[0x56] + 0x118))))) {
          copyNode = operandCount;
        }
      }
    }
    loopIndex = 1;
    do {
      operandCount = (**(code **)(*inst + 0x14))(inst);
      if (operandCount < loopIndex) {
        return 0;
      }
      operandVReg = (int *)IRInst__getOperandSource(inst,loopIndex);
      isMix = (**(code **)(*operandVReg + 0x60))(operandVReg);
      if (isMix != 0) {
        operandVReg = (int *)IRInst__getOperandSource(operandVReg,1);
      }
      if (operandVReg[0x26] == 1) {
        sourceRegId = operandVReg[0x25];
        if ((operandVReg[5] & 0x40U) == 0) {
          compiler = *scheduler;
          target = *(int **)(compiler + 0x30c);
          fileBase0 = (**(code **)(*target + 0x138))(target,compiler);
          fileBase1 = (**(code **)(*target + 0x140))(target,compiler);
          compiler = (**(code **)(*target + 0x13c))(target,compiler);
          sourceRegId = sourceRegId + fileBase0 + fileBase1 + compiler;
        }
        if (sourceRegId != copyNode) {
          if (((*(int *)(operandVReg[0x22] + 8) != 0x8e) || ((operandVReg[5] & 0x40U) != 0)) &&
             ((operandBlock = operandVReg[0x56], operandBlock == scheduler[4] ||
              (operandBlock = *(uint *)(operandBlock + 0x118), *(uint *)(scheduler[1] + 0x474) == operandBlock)))) {
            copyNode = IRInst__getOperandRecord(inst,loopIndex);
            SelectWord__clearReferencedLanes(&copySelectOutA,*(undefined4 *)(copyNode + 0x10));
            sourceDef2 = IRInst__getOperandSource(inst,loopIndex);
            copyNode = ((int (*)())Scheduler__createCopyNode)(scheduler,sourceDef2,copySelectOutA,scheduler[0xb],node + 0xc);
            IRInst__setOperandSource(inst,loopIndex,*(undefined4 *)(copyNode + 0x38),0,*scheduler);
            operandRecord3 = IRInst__getOperandRecord(inst,loopIndex);
            SelectWord__readMask(readMaskOut,*(undefined4 *)(operandRecord3 + 0x10));
            ((int (*)())Scheduler__addDataDependencyEdge)(scheduler,copyNode,node,loopIndex,0,readMaskOut[0],operandBlock);
            DList__unlink(node);
            return copyNode;
          }
          operandVReg[0x26] = 0;
        }
      }
      loopIndex = loopIndex + 1;
    } while( true );
  }
setSourceDef2:
  sourceDef2 = IRInst__getOperandSource(inst,1);
  copyNode = IRInst__getOperandRecord(inst,1);
  SelectWord__clearReferencedLanes(&copySelectOutB,*(undefined4 *)(copyNode + 0x10));
  copyNode = ((int (*)())Scheduler__createCopyNode)(scheduler,sourceDef2,copySelectOutB,scheduler[0xb],node + 0xc);
  IRInst__setOperandSource(inst,1,*(undefined4 *)(copyNode + 0x38),0,*scheduler);
  operandRecord = IRInst__getOperandRecord(inst,1);
  SelectWord__readMask(&copyReadMaskOut,*(undefined4 *)(operandRecord + 0x10));
  ((int (*)())Scheduler__addDataDependencyEdge)(scheduler,copyNode,node,1,0,copyReadMaskOut,staleArg9);
  copyDestField = *(undefined4 *)(*(int *)(copyNode + 0x38) + 0x94);
  operandRecord = IRInst__getOperandRecord(*(int *)(copyNode + 0x38),0);
  *(undefined4 *)(operandRecord + 8) = copyDestField;
  *(undefined4 *)(operandRecord + 0xc) = 1;
  *(undefined4 *)(copyNode + 100) = 1;
  DList__unlink(node);
  return copyNode;
}

/* Scheduler__addOperandDependencyEdges @ 0x168468 (2328 bytes) */
int Scheduler__addOperandDependencyEdges(scheduler, consumerNode, inst, operandIndex, subOperandIndex)
  int *scheduler;
  int consumerNode;
  int *inst;
  int operandIndex;
  int subOperandIndex;
{
  undefined4 arena;
  uint remainingLanes;
  uint vectorCount2;
  undefined4 *singleEdgeAlloc;
  undefined4 *edgeListCursor;
  uint *writerAPredEdges;
  uint *writerBSuccEdges;
  uint *consumerPredEdges;
  uint *producerSuccEdges;
  int *edgeB;
  int *edgeListSlot;
  int *appendSlot2;
  int *appendSlot;
  int *maskSource;
  int edgeCount;
  int isMix;
  int partialWriterB;
  int partialWriterA;
  int operandRecord;
  int *operandVReg2;
  int *operandVReg;
  bool hasSubOperand;
  bool producerInBlock;
  int *edgeA;
  int producerNode;
  int effectiveOperandIndex;
  undefined4 *maskCursor;
  int *producerSlot;
  undefined4 operandVReg3;
  undefined4 *edgeAlloc;
  int *currentSource;
  int isPresub;
  uint vectorCount;
  undefined4 *edge;
  undefined4 *appendSlot3;
  int numSources;
  int isExternalProducer;
  uint producerIndex;
  undefined4 operandSelectWord;
  undefined4 vcall20Result;
  undefined4 getDependencyLatencyResult;
  uint *allNodes;
  undefined4 producerLaneMask;
  undefined4 coveredLanes;
  undefined4 edgeList [6];
  undefined4 readMaskOut;
  undefined4 maskedUnusedOut;
  undefined4 readMaskOutB;
  undefined4 maskedUnusedOutB;
  uint readMaskOutC [4];
  
  hasSubOperand = 0 < subOperandIndex;
  if (hasSubOperand) {
    operandVReg = (int *)IRInst__getOperandSource(inst,subOperandIndex);
    effectiveOperandIndex = subOperandIndex;
  }
  else {
    operandVReg = (int *)IRInst__getOperandSource(inst,operandIndex);
    effectiveOperandIndex = operandIndex;
  }
  if ((operandVReg[0x56] == scheduler[4]) && (producerNode = ((int (*)())IRInst__needsNoSchedulerNode)(operandVReg), producerNode == 0)) {
    allNodes = (uint *)scheduler[6];
    producerIndex = operandVReg[0x54];
    if (producerIndex < *allNodes) {
      vectorCount = allNodes[1];
      if (vectorCount <= producerIndex) {
        _memset(vectorCount * 4 + allNodes[2],0,(producerIndex - vectorCount) * 4 + 4);
        allNodes[1] = producerIndex + 1;
      }
      producerSlot = (int *)(producerIndex * 4 + allNodes[2]);
    }
    else {
      producerSlot = (int *)Vector__elementRefGrow(allNodes,producerIndex);
    }
    producerNode = *producerSlot;
    isExternalProducer = 0;
  }
  else {
    producerNode = ((int (*)())Scheduler__findOrCreateExternalNode)(scheduler,operandVReg);
    isExternalProducer = 1;
  }
  if (((inst[5] & 0x200U) == 0) || (effectiveOperandIndex != inst[0x21])) {
    numSources = (**(code **)(*inst + 0x14))(inst);
    if (effectiveOperandIndex <= numSources) {
      operandRecord = IRInst__getOperandRecord(inst,effectiveOperandIndex);
      operandSelectWord = *(undefined4 *)(operandRecord + 0x10);
      if (hasSubOperand) {
        operandRecord = IRInst__getOperandRecord(*(undefined4 *)(consumerNode + 0x38),operandIndex);
        SelectWord__readMask(&readMaskOut,*(undefined4 *)(operandRecord + 0x10));
        operandVReg2 = (int *)IRInst__getOperandSource(*(undefined4 *)(consumerNode + 0x38),operandIndex);
        if (inst != operandVReg2) {
          operandVReg2 = (int *)IRInst__getOperandSource(*(undefined4 *)(consumerNode + 0x38),operandIndex);
          isMix = (**(code **)(*operandVReg2 + 0x60))(operandVReg2);
          if (isMix != 0) {
            operandVReg3 = IRInst__getOperandSource(*(undefined4 *)(consumerNode + 0x38),operandIndex);
            IRInst__getOperandSource(operandVReg3,1);
          }
          operandVReg3 = IRInst__getOperandSource(*(undefined4 *)(consumerNode + 0x38),operandIndex);
          operandRecord = IRInst__getOperandRecord(operandVReg3,1);
          SelectWord__maskUnused(&maskedUnusedOut,*(undefined4 *)(operandRecord + 0x10),readMaskOut);
          SelectWord__readMask(&readMaskOutB,maskedUnusedOut);
          readMaskOut = readMaskOutB;
        }
        SelectWord__maskUnused(&maskedUnusedOutB,operandSelectWord,readMaskOut);
        operandSelectWord = maskedUnusedOutB;
      }
      SelectWord__readMask(readMaskOutC,operandSelectWord);
      producerInBlock = isExternalProducer == 0;
      producerLaneMask = readMaskOutC[0];
      edgeCount = 0;
      maskCursor = &producerLaneMask;
loopSetEdgeListSlot:
      edgeListSlot = maskCursor + 2;
      do {
        coveredLanes = operandVReg[3] & producerLaneMask;
        if ((operandVReg[3] & producerLaneMask) != 0) {
          arena = *(undefined4 *)(*scheduler + 0x378);
          edgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
          edge = edgeAlloc + 1;
          *edgeAlloc = arena;
          edgeAlloc[1] = producerNode;
          edgeAlloc[4] = 1;
          edgeAlloc[7] = 0x1010101;
          edgeAlloc[3] = 0;
          edgeAlloc[5] = 0;
          edgeAlloc[6] = 0;
          edgeAlloc[8] = 0;
          edgeAlloc[2] = consumerNode;
          getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,operandVReg,inst,0,operandIndex,0);
          edgeAlloc[4] = getDependencyLatencyResult;
          edgeAlloc[5] = operandIndex;
          edgeAlloc[6] = subOperandIndex;
          edgeAlloc[7] = coveredLanes;
          if (((edgeCount == 0) && (currentSource = (int *)IRInst__getOperandSource(inst,effectiveOperandIndex), operandVReg != currentSource))
             && ((isPresub = (**(code **)(*inst + 0x5c))(inst), isPresub == 0 || (!hasSubOperand)))) {
            IRInst__setOperandSource(inst,effectiveOperandIndex,operandVReg,0,*scheduler);
          }
          if ((*(uint *)(*(int *)(consumerNode + 0x38) + 0x14) & 0x8000) == 0) {
            isPresub = (**(code **)(*operandVReg + 0x54))(operandVReg);
            maskSource = operandVReg;
            if ((isPresub != 0) && (operandVReg[0x21] != 0)) {
              maskSource = (int *)IRInst__getOperandSource(operandVReg,1);
            }
            vcall20Result = (**(code **)(*(int *)scheduler[3] + 0x20))((int *)scheduler[3],maskSource);
            edgeAlloc[8] = vcall20Result;
          }
          producerSuccEdges = *(uint **)(producerNode + 0x40);
          vectorCount2 = producerSuccEdges[1];
          if (vectorCount2 < *producerSuccEdges) {
            _memset(vectorCount2 * 4 + producerSuccEdges[2],0,4);
            appendSlot = (int *)(vectorCount2 * 4 + producerSuccEdges[2]);
            producerSuccEdges[1] = vectorCount2 + 1;
          }
          else {
            appendSlot = (int *)Vector__elementRefGrow(producerSuccEdges,vectorCount2);
          }
          *appendSlot = (int)edge;
          consumerPredEdges = *(uint **)(consumerNode + 0x44);
          vectorCount2 = consumerPredEdges[1];
          if (vectorCount2 < *consumerPredEdges) {
            _memset(vectorCount2 * 4 + consumerPredEdges[2],0,4);
            appendSlot = (int *)(vectorCount2 * 4 + consumerPredEdges[2]);
            consumerPredEdges[1] = vectorCount2 + 1;
          }
          else {
            appendSlot = (int *)Vector__elementRefGrow(consumerPredEdges,vectorCount2);
          }
          *appendSlot = (int)edge;
          edgeCount = edgeCount + 1;
          *edgeListSlot = (int)edge;
          maskCursor = maskCursor + 1;
          edgeListSlot = edgeListSlot + 1;
        }
        if (producerInBlock) {
          remainingLanes = ((uint)*(byte *)((int)&producerLaneMask + isExternalProducer + 3) << 0x18 |
                    (uint)*(byte *)((int)&producerLaneMask + isExternalProducer + 2) << 0x10 |
                    (uint)*(byte *)((int)&producerLaneMask + isExternalProducer + 1) << 8 |
                   (uint)*(byte *)(isExternalProducer + (int)&producerLaneMask)) -
                   ((uint)*(byte *)((int)&coveredLanes + isExternalProducer + 3) << 0x18 |
                    (uint)*(byte *)((int)&coveredLanes + isExternalProducer + 2) << 0x10 |
                    (uint)*(byte *)((int)&coveredLanes + isExternalProducer + 1) << 8 |
                   (uint)*(byte *)((int)&coveredLanes + isExternalProducer));
          producerLaneMask = remainingLanes * 0x1000000 | (remainingLanes & 0xff00) << 8 | remainingLanes >> 8 & 0xff00 |
                     remainingLanes >> 0x18;
        }
        else {
          producerLaneMask = 0;
        }
        if ((producerLaneMask == 0) || ((operandVReg[5] & 0x200U) == 0)) {
loopCheckEdgeCount:
          if (edgeCount < 1) {
            return;
          }
          effectiveOperandIndex = 0;
          edgeListCursor = edgeList;
          do {
            effectiveOperandIndex = effectiveOperandIndex + 1;
            if (effectiveOperandIndex < edgeCount) {
              edgeA = (int *)*edgeListCursor;
              edgeAlloc = edgeList + effectiveOperandIndex;
              producerNode = 0;
              do {
                edgeB = (int *)*edgeAlloc;
                if ((*(uint *)(*(int *)(*edgeA + 0x38) + 0xc) &
                    *(uint *)(*(int *)(*edgeB + 0x38) + 0xc)) != 0) {
                  arena = *(undefined4 *)(*scheduler + 0x378);
                  edge = (undefined4 *)Arena__alloc(arena,0x24);
                  *edge = arena;
                  edge[1] = 0;
                  partialWriterB = *edgeB;
                  edge[1] = partialWriterB;
                  partialWriterA = *edgeA;
                  edge[4] = 1;
                  edge[7] = 0x1010101;
                  edge[3] = 3;
                  edge[2] = partialWriterA;
                  edge[5] = 0;
                  edge[6] = 0;
                  edge[8] = 0;
                  getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,*(undefined4 *)(partialWriterB + 0x38),
                                        *(undefined4 *)(partialWriterA + 0x38),0,0,3);
                  partialWriterB = *edgeB;
                  partialWriterA = *edgeA;
                  edge[4] = getDependencyLatencyResult;
                  edge[7] = *(uint *)(*(int *)(partialWriterA + 0x38) + 0xc) &
                               *(uint *)(*(int *)(partialWriterB + 0x38) + 0xc);
                  writerBSuccEdges = *(uint **)(edge[1] + 0x40);
                  vectorCount2 = writerBSuccEdges[1];
                  if (vectorCount2 < *writerBSuccEdges) {
                    _memset(vectorCount2 * 4 + writerBSuccEdges[2],0,4);
                    appendSlot3 = (undefined4 *)(vectorCount2 * 4 + writerBSuccEdges[2]);
                    writerBSuccEdges[1] = vectorCount2 + 1;
                  }
                  else {
                    appendSlot3 = (undefined4 *)Vector__elementRefGrow(writerBSuccEdges,vectorCount2);
                  }
                  *appendSlot3 = edge + 1;
                  writerAPredEdges = *(uint **)(edge[2] + 0x44);
                  vectorCount2 = writerAPredEdges[1];
                  if (vectorCount2 < *writerAPredEdges) {
                    _memset(vectorCount2 * 4 + writerAPredEdges[2],0,4);
                    appendSlot3 = (undefined4 *)(vectorCount2 * 4 + writerAPredEdges[2]);
                    writerAPredEdges[1] = vectorCount2 + 1;
                  }
                  else {
                    appendSlot3 = (undefined4 *)Vector__elementRefGrow(writerAPredEdges,vectorCount2);
                  }
                  *appendSlot3 = edge + 1;
                }
                producerNode = producerNode + 1;
                edgeAlloc = edgeAlloc + 1;
              } while (edgeCount - effectiveOperandIndex != producerNode);
            }
            edgeListCursor = edgeListCursor + 1;
          } while (effectiveOperandIndex != edgeCount);
          return;
        }
        currentSource = (int *)IRInst__getOperandSource(operandVReg,operandVReg[0x21]);
        producerNode = (**(code **)(*currentSource + 0x50))(currentSource);
        if (producerNode != 0) goto loopCheckEdgeCount;
        operandVReg = (int *)IRInst__getOperandSource(operandVReg,operandVReg[0x21]);
        if ((operandVReg[0x56] == scheduler[4]) && (producerNode = ((int (*)())IRInst__needsNoSchedulerNode)(operandVReg), producerNode == 0))
        goto setAllNodes;
        isExternalProducer = 1;
        producerInBlock = false;
        producerNode = ((int (*)())Scheduler__findOrCreateExternalNode)(scheduler,operandVReg);
      } while( true );
    }
    arena = *(undefined4 *)(*scheduler + 0x378);
    singleEdgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
    *singleEdgeAlloc = arena;
    singleEdgeAlloc[4] = 1;
    singleEdgeAlloc[1] = producerNode;
    singleEdgeAlloc[7] = 0x1010101;
    singleEdgeAlloc[3] = 0;
    singleEdgeAlloc[5] = 0;
    singleEdgeAlloc[6] = 0;
    singleEdgeAlloc[8] = 0;
    singleEdgeAlloc[2] = consumerNode;
    getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,operandVReg,inst,0,operandIndex,0);
    singleEdgeAlloc[5] = operandIndex;
    singleEdgeAlloc[4] = getDependencyLatencyResult;
    singleEdgeAlloc[6] = subOperandIndex;
    singleEdgeAlloc[7] = operandVReg[3];
  }
  else {
    IRInst__getOperandSource(inst,effectiveOperandIndex);
    effectiveOperandIndex = Compiler__isOptionEnabled(*scheduler,0x26);
    if (((effectiveOperandIndex != 0) && (effectiveOperandIndex = Compiler__isOptionEnabled(*scheduler,0x25), effectiveOperandIndex != 0)) &&
       ((inst[5] & 0x20U) == 0)) {
      return;
    }
    arena = *(undefined4 *)(*scheduler + 0x378);
    singleEdgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
    *singleEdgeAlloc = arena;
    singleEdgeAlloc[4] = 1;
    singleEdgeAlloc[1] = producerNode;
    singleEdgeAlloc[3] = 3;
    singleEdgeAlloc[7] = 0x1010101;
    singleEdgeAlloc[8] = 0;
    singleEdgeAlloc[5] = 0;
    singleEdgeAlloc[6] = 0;
    singleEdgeAlloc[2] = consumerNode;
    getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,operandVReg,inst,0,0,3);
    singleEdgeAlloc[4] = getDependencyLatencyResult;
    singleEdgeAlloc[7] = inst[3];
  }
  producerSuccEdges = *(uint **)(producerNode + 0x40);
  vectorCount2 = producerSuccEdges[1];
  if (vectorCount2 < *producerSuccEdges) {
    _memset(vectorCount2 * 4 + producerSuccEdges[2],0,4);
    appendSlot2 = (int *)(vectorCount2 * 4 + producerSuccEdges[2]);
    producerSuccEdges[1] = vectorCount2 + 1;
  }
  else {
    appendSlot2 = (int *)Vector__elementRefGrow(producerSuccEdges,vectorCount2);
  }
  *appendSlot2 = (int)(singleEdgeAlloc + 1);
  consumerPredEdges = *(uint **)(consumerNode + 0x44);
  vectorCount2 = consumerPredEdges[1];
  if (vectorCount2 < *consumerPredEdges) {
    _memset(vectorCount2 * 4 + consumerPredEdges[2],0,4);
    appendSlot2 = (int *)(vectorCount2 * 4 + consumerPredEdges[2]);
    consumerPredEdges[1] = vectorCount2 + 1;
  }
  else {
    appendSlot2 = (int *)Vector__elementRefGrow(consumerPredEdges,vectorCount2);
  }
  *appendSlot2 = (int)(singleEdgeAlloc + 1);
  return;
setAllNodes:
  allNodes = (uint *)scheduler[6];
  producerIndex = operandVReg[0x54];
  if (producerIndex < *allNodes) {
    vectorCount = allNodes[1];
    if (vectorCount <= producerIndex) {
      _memset(vectorCount * 4 + allNodes[2],0,(producerIndex - vectorCount) * 4 + 4);
      allNodes[1] = producerIndex + 1;
    }
    producerSlot = (int *)(producerIndex * 4 + allNodes[2]);
  }
  else {
    producerSlot = (int *)Vector__elementRefGrow(allNodes,producerIndex);
  }
  producerNode = *producerSlot;
  goto loopSetEdgeListSlot;
}

/* Scheduler__transformDotProduct @ 0x168d80 (2668 bytes) */
int Scheduler__transformDotProduct(scheduler, node)
  int *scheduler;
  int node;
{
  int pendingPreds;
  int selectsRewritable;
  undefined4 latency;
  undefined4 edgeConst;
  undefined4 specialFlag;
  undefined4 resourceClass;
  undefined4 selectWord;
  uint *nodePredEdges;
  uint vectorCount;
  uint source1SelectWord;
  int nextLane2;
  int lane2;
  int lane;
  int balanceEnabled;
  int operandRecord;
  int operandRecord3;
  int operandRecord2;
  undefined1 laneSelect;
  undefined *selectTable;
  uint source2SelectWord;
  uint instFlags;
  int helperOpcode;
  int helperInst;
  int helperNode;
  int savedWriteMask;
  undefined4 selectConst;
  undefined4 *edgeAlloc;
  undefined4 *appendSlot;
  int savedField120;
  int savedField124;
  uint savedFlag20;
  int savedRegKind;
  int savedRegId;
  uint hasHardwareRegister;
  int savedDestSelect;
  int *resultInst;
  undefined1 *source1SelectCursor;
  undefined1 *source2SelectCursor;
  undefined4 arena;
  int nextLane;
  uint *helperSuccEdges;
  int *inst;
  undefined4 *edgeRecord;
  int outCount;
  int outSelector;
  undefined4 source1Select;
  undefined4 source2Select;
  int extraSource;
  uint source2Abs;
  uint source1Abs;
  uint source2Negate;
  uint source1Negate;
  undefined4 source2Def;
  undefined4 source1Def;
  
  inst = *(int **)(node + 0x38);
  helperInst = (**(code **)(*(int *)scheduler[2] + 0x40))((int *)scheduler[2],inst,&outCount,&outSelector);
  if (helperInst == 0) {
    return 0;
  }
  scheduler[0x6a] = scheduler[0x6a] + 1;
  helperNode = ((int (*)())Scheduler__createNode)(scheduler,helperInst,node + 0xc,*(undefined4 *)(node + 0x30));
  source1Def = IRInst__getOperandSource(inst,1);
  source2Def = IRInst__getOperandSource(inst,2);
  operandRecord = IRInst__getOperandRecord(inst,1);
  source1Select = *(uint *)(operandRecord + 0x10);
  operandRecord = IRInst__getOperandRecord(inst,2);
  source2Select = *(uint *)(operandRecord + 0x10);
  operandRecord = IRInst__getOperandRecord(inst,0);
  instFlags = inst[5];
  source1Negate = inst[0x2e] & 1;
  source1Abs = (uint)inst[0x2e] >> 1 & 1;
  source2Negate = inst[0x34] & 1;
  source2Abs = (uint)inst[0x34] >> 1 & 1;
  savedDestSelect = *(int *)(operandRecord + 0x10);
  hasHardwareRegister = instFlags >> 1 & 1;
  savedFlag20 = instFlags >> 5 & 1;
  savedRegKind = inst[0x26];
  savedRegId = inst[0x25];
  savedField120 = inst[0x48];
  savedField124 = inst[0x49];
  savedWriteMask = inst[3];
  extraSource = 0;
  if ((instFlags & 0x200) != 0) {
    extraSource = IRInst__getOperandSource(inst,inst[0x21]);
  }
  helperOpcode = *(int *)(*(int *)(helperInst + 0x88) + 8);
  resultInst = inst;
  if (helperOpcode == 0x13) {
    SchedModel__uncountNode(scheduler[2],node);
    if (*(int *)(inst[0x22] + 8) == 0x1c) {
      IRInst__reinitAsTrinary(inst,0x1e,*scheduler);
      IRInst__setOperandSource(inst,3,helperInst,0,*scheduler);
      selectConst = swizzleAllUnused_001b01a0;
      operandRecord3 = IRInst__getOperandRecord(inst,3);
      *(undefined4 *)(operandRecord3 + 0x10) = selectConst;
      (**(code **)(*inst + 0x88))(inst,3,2,outSelector);
      source1SelectWord = source1Select;
      operandRecord3 = IRInst__getOperandRecord(inst,1);
      source2SelectWord = source2Select;
      *(uint *)(operandRecord3 + 0x10) = source1SelectWord;
      operandRecord3 = IRInst__getOperandRecord(inst,2);
      *(uint *)(operandRecord3 + 0x10) = source2SelectWord;
      if (outCount < 2) {
        source1SelectCursor = (undefined1 *)((int)&source1Select + outCount + 1);
        source2SelectCursor = (undefined1 *)((int)&source2Select + outCount + 1);
        lane = outCount;
        do {
          nextLane = lane + 1;
          laneSelect = *source1SelectCursor;
          source1SelectCursor = source1SelectCursor + 1;
          (**(code **)(*inst + 0x88))(inst,1,lane,laneSelect);
          laneSelect = *source2SelectCursor;
          source2SelectCursor = source2SelectCursor + 1;
          (**(code **)(*inst + 0x88))(inst,2,lane,laneSelect);
          lane = nextLane;
        } while (nextLane != 2);
      }
      (**(code **)(*inst + 0x88))(inst,1,2,4);
      (**(code **)(*inst + 0x88))(inst,2,2,4);
    }
    else {
      resultInst = (int *)0x0;
      if (*(int *)(inst[0x22] + 8) == 0x1d) {
        IRInst__reinitAsTrinary(inst,0xa3,*scheduler);
        IRInst__setOperandSource(inst,3,helperInst,0,*scheduler);
        selectConst = swizzleAllUnused_001b01a0;
        operandRecord3 = IRInst__getOperandRecord(inst,3);
        *(undefined4 *)(operandRecord3 + 0x10) = selectConst;
        (**(code **)(*inst + 0x88))(inst,3,3,outSelector);
        source1SelectWord = source1Select;
        operandRecord3 = IRInst__getOperandRecord(inst,1);
        source2SelectWord = source2Select;
        *(uint *)(operandRecord3 + 0x10) = source1SelectWord;
        operandRecord3 = IRInst__getOperandRecord(inst,2);
        *(uint *)(operandRecord3 + 0x10) = source2SelectWord;
        if (outCount < 3) {
          source1SelectCursor = (undefined1 *)((int)&source1Select + outCount + 1);
          source2SelectCursor = (undefined1 *)((int)&source2Select + outCount + 1);
          lane = outCount;
          do {
            nextLane = lane + 1;
            laneSelect = *source1SelectCursor;
            source1SelectCursor = source1SelectCursor + 1;
            (**(code **)(*inst + 0x88))(inst,1,lane,laneSelect);
            laneSelect = *source2SelectCursor;
            source2SelectCursor = source2SelectCursor + 1;
            (**(code **)(*inst + 0x88))(inst,2,lane,laneSelect);
            lane = nextLane;
          } while (nextLane != 3);
        }
        (**(code **)(*inst + 0x88))(inst,1,3,4);
        (**(code **)(*inst + 0x88))(inst,2,3,4);
        resultInst = inst;
      }
    }
    if (hasHardwareRegister == 0) {
      resultInst[0x25] = savedRegId;
      resultInst[0x26] = savedRegKind;
      if (savedFlag20 == 0) {
        resultInst[5] = resultInst[5] & 0xffffffdf;
      }
      else {
        resultInst[5] = resultInst[5] | 0x20;
      }
    }
    else {
      IRInst__setHardwareRegisterAndAdd(resultInst,scheduler[1],savedRegKind,savedRegId);
    }
    resultInst[0x27] = savedDestSelect;
    resultInst[0x48] = savedField120;
    resultInst[0x49] = savedField124;
    resultInst[3] = savedWriteMask;
    IRInst__setOperandSource(resultInst,1,source1Def,0,*scheduler);
    IROperand__setModifierBits(resultInst + 0x29,2,source1Abs);
    IROperand__setModifierBits(resultInst + 0x29,1,source1Negate);
    IRInst__setOperandSource(resultInst,2,source2Def,0,*scheduler);
    IROperand__setModifierBits(resultInst + 0x2f,2,source2Abs);
    IROperand__setModifierBits(resultInst + 0x2f,1,source2Negate);
  }
  else {
    if (helperOpcode != 0x14) {
      if (helperOpcode != 0x1c) {
        return helperNode;
      }
      SchedModel__uncountNode(scheduler[2],node);
      IRInst__reinitAsTrinary(inst,0x14,*scheduler);
      if (hasHardwareRegister == 0) {
        inst[0x25] = savedRegId;
        inst[0x26] = savedRegKind;
        if (savedFlag20 == 0) {
          inst[5] = inst[5] & 0xffffffdf;
        }
        else {
          inst[5] = inst[5] | 0x20;
        }
      }
      else {
        IRInst__setHardwareRegisterAndAdd(inst,scheduler[1],savedRegKind,savedRegId);
      }
      inst[0x48] = savedField120;
      inst[0x49] = savedField124;
      inst[3] = savedWriteMask;
      IRInst__setOperandSource(inst,1,source1Def,0,*scheduler);
      IROperand__setModifierBits(inst + 0x29,2,source1Abs);
      IROperand__setModifierBits(inst + 0x29,1,source1Negate);
      IRInst__setOperandSource(inst,2,source2Def,0,*scheduler);
      IROperand__setModifierBits(inst + 0x2f,2,source2Abs);
      IROperand__setModifierBits(inst + 0x2f,1,source2Negate);
      IRInst__setOperandSource(inst,3,helperInst,0,*scheduler);
      inst[0x27] = savedDestSelect;
      selectTable = ptrTo_laneWordSplatTable_001aa818_001e8b8c;
      selectWord = *(undefined4 *)(ptrTo_laneWordSplatTable_001aa818_001e8b8c + (source1Select & 0xff) * 4);
      operandRecord = IRInst__getOperandRecord(inst,1);
      *(undefined4 *)(operandRecord + 0x10) = selectWord;
      selectWord = *(undefined4 *)(selectTable + (source2Select & 0xff) * 4);
      operandRecord = IRInst__getOperandRecord(inst,2);
      *(undefined4 *)(operandRecord + 0x10) = selectWord;
      selectConst = laneWord00000000_001b019c;
      operandRecord = IRInst__getOperandRecord(inst,3);
      *(undefined4 *)(operandRecord + 0x10) = selectConst;
      IRInst__clearSourceSelectsOfUnwrittenComponents(inst);
      if (extraSource != 0) {
        IRInst__setExtraOperandSource(inst,extraSource,0,*scheduler);
      }
      resourceClass = (**(code **)(*(int *)scheduler[2] + 0x4c))((int *)scheduler[2],inst);
      *(undefined4 *)(node + 0x58) = resourceClass;
      balanceEnabled = Compiler__isOptionEnabled(*scheduler,0x28);
      if (balanceEnabled != 0) {
        selectsRewritable = (**(code **)(*(int *)scheduler[2] + 0x34))((int *)scheduler[2],node);
        specialFlag = 1;
        if (selectsRewritable != 0) goto code_r0x001699c4;
      }
      specialFlag = 0;
code_r0x001699c4:
      *(undefined4 *)(node + 0x5c) = specialFlag;
      (**(code **)(*(int *)scheduler[2] + 0x48))((int *)scheduler[2],node);
      SchedModel__countIssuedNode(scheduler[2],node);
      arena = *(undefined4 *)(*scheduler + 0x378);
      edgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
      edgeConst = swizzleYYYY_001b0194;
      *edgeAlloc = arena;
      edgeAlloc[1] = helperNode;
      edgeAlloc[7] = edgeConst;
      edgeAlloc[3] = 0;
      edgeAlloc[4] = 1;
      edgeAlloc[5] = 0;
      edgeAlloc[6] = 0;
      edgeAlloc[8] = 0;
      edgeAlloc[2] = node;
      latency = ((int (*)())Scheduler__getDependencyLatency)(scheduler,helperInst,inst,0,3,0);
      edgeAlloc[4] = latency;
      edgeAlloc[5] = 3;
      edgeAlloc[7] = 0;
      *(undefined1 *)(edgeAlloc + 7) = 1;
      helperSuccEdges = *(uint **)(helperNode + 0x40);
      vectorCount = helperSuccEdges[1];
      if (vectorCount < *helperSuccEdges) {
        _memset(vectorCount * 4 + helperSuccEdges[2],0,4);
        inst = (int *)(vectorCount * 4 + helperSuccEdges[2]);
        helperSuccEdges[1] = vectorCount + 1;
      }
      else {
        inst = (int *)Vector__elementRefGrow(helperSuccEdges,vectorCount);
      }
      *inst = (int)(edgeAlloc + 1);
      nodePredEdges = *(uint **)(node + 0x44);
      vectorCount = nodePredEdges[1];
      if (vectorCount < *nodePredEdges) {
        _memset(vectorCount * 4 + nodePredEdges[2],0,4);
        inst = (int *)(vectorCount * 4 + nodePredEdges[2]);
        nodePredEdges[1] = vectorCount + 1;
      }
      else {
        inst = (int *)Vector__elementRefGrow(nodePredEdges,vectorCount);
      }
      *inst = (int)(edgeAlloc + 1);
      ((int (*)())Scheduler__copyFetchInEdge)(scheduler,node,helperNode);
      pendingPreds = *(int *)(node + 0x34);
      helperInst = *(int *)(node + 0x30);
      *(undefined4 *)(helperNode + 0x48) = 1;
      *(int *)(node + 0x34) = pendingPreds + 1;
      if (helperInst < scheduler[0xb] + edgeAlloc[4]) {
        helperInst = scheduler[0xb] + edgeAlloc[4];
      }
      *(int *)(node + 0x30) = helperInst;
      return helperNode;
    }
    SchedModel__uncountNode(scheduler[2],node);
    if (*(int *)(inst[0x22] + 8) == 0x1e) {
      IRInst__reinitAsTrinary(inst,0x14,*scheduler);
      inst[0x27] = savedDestSelect;
      selectTable = ptrTo_laneWordSplatTable_001aa818_001e8b8c;
      selectWord = *(undefined4 *)
               (ptrTo_laneWordSplatTable_001aa818_001e8b8c + (uint)*(byte *)((int)&source1Select + (1 - outCount)) * 4);
      operandRecord2 = IRInst__getOperandRecord(inst,1);
      *(undefined4 *)(operandRecord2 + 0x10) = selectWord;
      selectWord = *(undefined4 *)(selectTable + (uint)*(byte *)((int)&source2Select + (1 - outCount)) * 4);
      operandRecord2 = IRInst__getOperandRecord(inst,2);
      *(undefined4 *)(operandRecord2 + 0x10) = selectWord;
      selectWord = *(undefined4 *)(selectTable + outSelector * 4);
      operandRecord2 = IRInst__getOperandRecord(inst,3);
      *(undefined4 *)(operandRecord2 + 0x10) = selectWord;
      IRInst__clearSourceSelectsOfUnwrittenComponents(inst);
    }
    else {
      resultInst = (int *)0x0;
      if (*(int *)(inst[0x22] + 8) == 0xa3) {
        IRInst__reinitAsTrinary(inst,0x1e,*scheduler);
        source1SelectWord = source1Select;
        inst[0x27] = savedDestSelect;
        operandRecord2 = IRInst__getOperandRecord(inst,1);
        source2SelectWord = source2Select;
        *(uint *)(operandRecord2 + 0x10) = source1SelectWord;
        operandRecord2 = IRInst__getOperandRecord(inst,2);
        *(uint *)(operandRecord2 + 0x10) = source2SelectWord;
        if (outCount < 2) {
          source1SelectCursor = (undefined1 *)((int)&source1Select + outCount + 1);
          source2SelectCursor = (undefined1 *)((int)&source2Select + outCount + 1);
          lane2 = outCount;
          do {
            nextLane2 = lane2 + 1;
            laneSelect = *source1SelectCursor;
            source1SelectCursor = source1SelectCursor + 1;
            (**(code **)(*inst + 0x88))(inst,1,lane2,laneSelect);
            laneSelect = *source2SelectCursor;
            source2SelectCursor = source2SelectCursor + 1;
            (**(code **)(*inst + 0x88))(inst,2,lane2,laneSelect);
            lane2 = nextLane2;
          } while (nextLane2 != 2);
        }
        (**(code **)(*inst + 0x88))(inst,1,2,4);
        (**(code **)(*inst + 0x88))(inst,2,2,4);
        selectConst = swizzleAllUnused_001b01a0;
        operandRecord2 = IRInst__getOperandRecord(inst,3);
        *(undefined4 *)(operandRecord2 + 0x10) = selectConst;
        (**(code **)(*inst + 0x88))(inst,3,2,outSelector);
        resultInst = inst;
      }
    }
    if (hasHardwareRegister == 0) {
      resultInst[0x25] = savedRegId;
      resultInst[0x26] = savedRegKind;
      if (savedFlag20 == 0) {
        resultInst[5] = resultInst[5] & 0xffffffdf;
      }
      else {
        resultInst[5] = resultInst[5] | 0x20;
      }
    }
    else {
      IRInst__setHardwareRegisterAndAdd(resultInst,scheduler[1],savedRegKind,savedRegId);
    }
    resultInst[0x48] = savedField120;
    resultInst[0x49] = savedField124;
    resultInst[3] = savedWriteMask;
    IRInst__setOperandSource(resultInst,1,source1Def,0,*scheduler);
    IROperand__setModifierBits(resultInst + 0x29,2,source1Abs);
    IROperand__setModifierBits(resultInst + 0x29,1,source1Negate);
    IRInst__setOperandSource(resultInst,2,source2Def,0,*scheduler);
    IROperand__setModifierBits(resultInst + 0x2f,2,source2Abs);
    IROperand__setModifierBits(resultInst + 0x2f,1,source2Negate);
    IRInst__setOperandSource(resultInst,3,helperInst,0,*scheduler);
  }
  if (extraSource != 0) {
    IRInst__setExtraOperandSource(resultInst,extraSource,0,*scheduler);
  }
  resourceClass = (**(code **)(*(int *)scheduler[2] + 0x4c))((int *)scheduler[2],resultInst);
  *(undefined4 *)(node + 0x58) = resourceClass;
  balanceEnabled = Compiler__isOptionEnabled(*scheduler,0x28);
  if (balanceEnabled != 0) {
    selectsRewritable = (**(code **)(*(int *)scheduler[2] + 0x34))((int *)scheduler[2],node);
    specialFlag = 1;
    if (selectsRewritable != 0) goto storeNode;
  }
  specialFlag = 0;
storeNode:
  *(undefined4 *)(node + 0x5c) = specialFlag;
  (**(code **)(*(int *)scheduler[2] + 0x48))((int *)scheduler[2],node);
  SchedModel__countIssuedNode(scheduler[2],node);
  arena = *(undefined4 *)(*scheduler + 0x378);
  edgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
  edgeConst = swizzleYYYY_001b0194;
  edgeRecord = edgeAlloc + 1;
  *edgeAlloc = arena;
  edgeAlloc[1] = helperNode;
  edgeAlloc[7] = edgeConst;
  edgeAlloc[3] = 0;
  edgeAlloc[4] = 1;
  edgeAlloc[5] = 0;
  edgeAlloc[6] = 0;
  edgeAlloc[8] = 0;
  edgeAlloc[2] = node;
  latency = ((int (*)())Scheduler__getDependencyLatency)(scheduler,helperInst,resultInst,0,3,0);
  edgeAlloc[4] = latency;
  edgeAlloc[5] = 3;
  edgeAlloc[7] = 0;
  *(undefined1 *)((int)edgeRecord + outSelector + 0x18) = 1;
  helperSuccEdges = *(uint **)(helperNode + 0x40);
  vectorCount = helperSuccEdges[1];
  if (vectorCount < *helperSuccEdges) {
    _memset(vectorCount * 4 + helperSuccEdges[2],0,4);
    appendSlot = (undefined4 *)(vectorCount * 4 + helperSuccEdges[2]);
    helperSuccEdges[1] = vectorCount + 1;
  }
  else {
    appendSlot = (undefined4 *)Vector__elementRefGrow(helperSuccEdges,vectorCount);
  }
  *appendSlot = edgeRecord;
  nodePredEdges = *(uint **)(node + 0x44);
  vectorCount = nodePredEdges[1];
  if (vectorCount < *nodePredEdges) {
    _memset(vectorCount * 4 + nodePredEdges[2],0,4);
    appendSlot = (undefined4 *)(vectorCount * 4 + nodePredEdges[2]);
    nodePredEdges[1] = vectorCount + 1;
  }
  else {
    appendSlot = (undefined4 *)Vector__elementRefGrow(nodePredEdges,vectorCount);
  }
  *appendSlot = edgeRecord;
  ((int (*)())Scheduler__copyFetchInEdge)(scheduler,node,helperNode);
  *(int *)(node + 0x34) = *(int *)(node + 0x34) + 1;
  *(undefined4 *)(outSelector * 4 + helperNode + 0x48) = 1;
  helperInst = *(int *)(node + 0x30);
  if (*(int *)(node + 0x30) < scheduler[0xb] + edgeAlloc[4]) {
    helperInst = scheduler[0xb] + edgeAlloc[4];
  }
  *(int *)(node + 0x30) = helperInst;
  return helperNode;
}

/* Scheduler__packDotProductCandidates @ 0x169b70 (680 bytes) */
int Scheduler__packDotProductCandidates(scheduler)
  int scheduler;
{
  int nextCandidate;
  int nextSortedNode;
  int sortedCursor;
  int *predEdgeSlot;
  uint *predEdges;
  uint loopIndex;
  int listNodeOrPriority;
  uint vectorCount;
  int *nodeSlot;
  uint vectorCount2;
  int canAdd;
  int node;
  uint nodeCount;
  uint nodeIndex;
  uint predEdgeCount;
  uint *allNodes;
  int priority;
  /* NOTE (issue #64): candidateSentinelList was declared 8 bytes, but DListNode__init's sentinel-list init writes through
   * +0x14 (6 words) - confirmed live/via stock disasm: it writes candidateSentinelFirst (frame+0x40, i.e. candidateSentinelList+8) as
   * part of the SAME sentinel struct (the self-referential "list head" pointer), not a separately-initialized
   * local. -O0 doesn't lay declared locals contiguously, so the two must be one buffer (classic stack-split
   * artifact, same class as the Scheduler__scheduleBlock/Scheduler__run fixes already landed on this issue). */
  undefined4 auStack_48_vec169b70[6];
#define candidateSentinelList ((unsigned char *)auStack_48_vec169b70)
#define candidateSentinelFirst ((int)auStack_48_vec169b70[2])
  
  nodeIndex = 0;
  DListNode__init(candidateSentinelList);
  allNodes = *(uint **)(scheduler + 0x18);
  nodeCount = allNodes[1];
  if (0 < (int)nodeCount) {
    do {
      if (nodeIndex < *allNodes) {
        vectorCount = allNodes[1];
        if (vectorCount <= nodeIndex) {
          _memset(vectorCount * 4 + allNodes[2],0,(nodeIndex - vectorCount) * 4 + 4);
          allNodes[1] = nodeIndex + 1;
        }
        nodeSlot = (int *)(nodeIndex * 4 + allNodes[2]);
      }
      else {
        nodeSlot = (int *)Vector__elementRefGrow(allNodes,nodeIndex);
      }
      node = *nodeSlot;
      loopIndex = 0;
      predEdges = *(uint **)(node + 0x44);
      predEdgeCount = predEdges[1];
      if (0 < (int)predEdgeCount) {
        while( true ) {
          if (loopIndex < *predEdges) {
            vectorCount2 = predEdges[1];
            if (vectorCount2 <= loopIndex) {
              _memset(vectorCount2 * 4 + predEdges[2],0,(loopIndex - vectorCount2) * 4 + 4);
              predEdges[1] = loopIndex + 1;
            }
            predEdgeSlot = (int *)(loopIndex * 4 + predEdges[2]);
          }
          else {
            predEdgeSlot = (int *)Vector__elementRefGrow(predEdges,loopIndex);
          }
          loopIndex = loopIndex + 1;
          listNodeOrPriority = *(int *)(*(int *)*predEdgeSlot + 0x18) + ((int *)*predEdgeSlot)[3];
          priority = *(int *)(node + 0x18);
          if (*(int *)(node + 0x18) < listNodeOrPriority) {
            priority = listNodeOrPriority;
          }
          *(int *)(node + 0x18) = priority;
          if (predEdgeCount == loopIndex) break;
          predEdges = *(uint **)(node + 0x44);
        }
      }
      sortedCursor = candidateSentinelFirst;
      if ((*(uint *)(*(int *)(node + 0x38) + 0x14) & 2) != 0) {
        do {
          listNodeOrPriority = sortedCursor;
          nextSortedNode = 0;
          if (*(int *)(listNodeOrPriority + 8) == 0) goto checkNextSortedNode;
          sortedCursor = *(int *)(listNodeOrPriority + 8);
        } while (*(int *)(node + 0x18) <= *(int *)(listNodeOrPriority + 0x18));
        DList__insertBefore(node,listNodeOrPriority);
        nextSortedNode = *(int *)(listNodeOrPriority + 8);
checkNextSortedNode:
        if (nextSortedNode == 0) {
          DList__pushBack(candidateSentinelList,node);
        }
      }
      nodeIndex = nodeIndex + 1;
      if (nodeCount == nodeIndex) break;
      allNodes = *(uint **)(scheduler + 0x18);
    } while( true );
  }
  *(undefined4 *)(scheduler + 0xf4) = 0;
  while (node = DList__isEmpty(candidateSentinelList), node == 0) {
    (**(code **)(**(int **)(scheduler + 8) + 8))(*(int **)(scheduler + 8));
    node = candidateSentinelFirst;
    (**(code **)(**(int **)(scheduler + 8) + 0x10))
              (*(int **)(scheduler + 8),*(undefined4 *)(candidateSentinelFirst + 0x38));
    nextCandidate = *(int *)(node + 8);
    DList__unlink(node);
    while (listNodeOrPriority = nextCandidate, nextCandidate = *(int *)(listNodeOrPriority + 8), nextCandidate != 0) {
      canAdd = (**(code **)(**(int **)(scheduler + 8) + 0xc))
                        (*(int **)(scheduler + 8),*(undefined4 *)(listNodeOrPriority + 0x38));
      if (canAdd != 0) {
        (**(code **)(**(int **)(scheduler + 8) + 0x10))
                  (*(int **)(scheduler + 8),*(undefined4 *)(listNodeOrPriority + 0x38));
        *(undefined4 *)(listNodeOrPriority + 0x68) = 1;
        *(int *)(scheduler + 0xf4) = *(int *)(scheduler + 0xf4) + 1;
        *(undefined4 *)(node + 0x68) = 1;
        DList__unlink(listNodeOrPriority);
      }
    }
    if (*(int *)(node + 0x68) != 0) {
      *(int *)(scheduler + 0xf4) = *(int *)(scheduler + 0xf4) + 1;
    }
  }
  return;
}

/* Scheduler__markGlobalValues @ 0x169e30 (1848 bytes) */
int Scheduler__markGlobalValues(scheduler)
  int *scheduler;
{
  int operandKindClassResult;
  int element;
  undefined4 rootValue;
  int *selectCursor;
  int *nextInst;
  int *followingInst;
  int *inst2;
  int instCount;
  int globalCount;
  int block;
  int root;
  int numSources;
  int innerOperandNumber;
  int isPresub;
  int sourceRoot;
  int selectsLeft;
  int rootOfDest;
  int isMov;
  int operandNumber;
  int isPhi;
  int blockSlot5Result;
  int program;
  int registerArraySize;
  int sourceDef3;
  int sourceDef2;
  int operandRecord;
  int sourceDef;
  int *operandVReg2;
  int *operandVReg;
  int loopIndex;
  uint instFlags;
  int walkLink;
  int nextWalkLink;
  int *walkNode;
  int *inst3;
  int walkCursor;
  int unionFindParents;
  int rootIsGlobal;
  int innerIsPresub;
  int lowRoot;
  int compilerCtx;
  undefined4 staleArg8;
  int *nextBlock;
  undefined4 staleArg10;
  int *block2;
  undefined4 sourceRegId;
  int inst;
  int writeMask [3];
  
  registerArraySize = *(int *)(*scheduler + 0x324) << 2;
  unionFindParents = Arena__alloc(*(undefined4 *)(*scheduler + 0x378),registerArraySize);
  rootIsGlobal = Arena__alloc(*(undefined4 *)(*scheduler + 0x378),registerArraySize);
  program = scheduler[1];
  nextBlock = (int *)(*(int **)(program + 900))[2];
  block2 = *(int **)(program + 900);
  if (nextBlock != (int *)0x0) {
    do {
      walkNode = nextBlock;
      nextInst = (int *)((int *)block2[0x26])[2];
      inst3 = (int *)block2[0x26];
      if (nextInst != (int *)0x0) {
        do {
          walkNode = nextInst;
          if ((inst3[5] & 1U) != 0) {
            *(int *)(unionFindParents + inst3[0x53] * 4) = inst3[0x53];
            *(undefined4 *)(inst3[0x53] * 4 + rootIsGlobal) = 0;
            operandRecord = IRInst__getOperandRecord(inst3,0);
            WriteMask__fromSelectWord(writeMask,*(undefined4 *)(operandRecord + 0x10));
            inst3[3] = writeMask[0];
            compilerCtx = *scheduler;
            IRInst__setOperandSource(inst3,0,0,0,compilerCtx);
            blockSlot5Result = (**(code **)(*block2 + 0x14))(block2);
            if (blockSlot5Result != 0) {
              inst3[5] = inst3[5] | 0x20;
            }
            isPhi = (**(code **)(*inst3 + 0x7c))(inst3);
            if (isPhi == 0) {
              if ((*(int *)(inst3[0x22] + 8) == 0x32) &&
                 (isPhi = (**(code **)(**(int **)(*scheduler + 0x30c) + 0xd0))
                                    (*(int **)(*scheduler + 0x30c)), isPhi == 0)) {
                walkNode = (int *)inst3[2];
                inst3[5] = inst3[5] | 0x20;
                goto setNextInst;
              }
              if (0 < inst3[0x21]) {
                operandNumber = 1;
                do {
                  operandVReg = (int *)IRInst__getOperandSource(inst3,operandNumber);
                  isPresub = (**(code **)(*operandVReg + 0x5c))(operandVReg);
                  if ((isPresub == 0) && (isPresub = (**(code **)(*operandVReg + 0x60))(operandVReg), isPresub == 0))
                  {
                    if (operandVReg[0x56] != inst3[0x56]) {
                      operandVReg[5] = operandVReg[5] | 0x20;
                    }
                  }
                  else if (0 < operandVReg[0x21]) {
                    innerOperandNumber = 1;
                    do {
                      operandVReg2 = (int *)IRInst__getOperandSource(operandVReg,innerOperandNumber);
                      innerIsPresub = (**(code **)(*operandVReg2 + 0x5c))(operandVReg2);
                      if (innerIsPresub == 0) {
                        if (operandVReg2[0x56] != inst3[0x56]) {
                          operandVReg2[5] = operandVReg2[5] | 0x20;
                        }
                      }
                      else if (0 < operandVReg2[0x21]) {
                        loopIndex = 1;
                        do {
                          sourceDef = IRInst__getOperandSource(operandVReg2,loopIndex);
                          if (*(int *)(sourceDef + 0x158) != inst3[0x56]) {
                            *(uint *)(sourceDef + 0x14) = *(uint *)(sourceDef + 0x14) | 0x20;
                          }
                          loopIndex = loopIndex + 1;
                        } while (loopIndex <= operandVReg2[0x21]);
                      }
                      innerOperandNumber = innerOperandNumber + 1;
                    } while (innerOperandNumber <= operandVReg[0x21]);
                  }
                  operandNumber = operandNumber + 1;
                } while (operandNumber <= inst3[0x21]);
              }
            }
            else {
              inst3[5] = inst3[5] | 0x20;
              if (0 < inst3[0x21]) {
                operandNumber = 1;
                do {
                  sourceDef3 = IRInst__getOperandSource(inst3,operandNumber);
                  numSources = inst3[0x21];
                  operandNumber = operandNumber + 1;
                  *(uint *)(sourceDef3 + 0x14) = *(uint *)(sourceDef3 + 0x14) | 0x20;
                } while (operandNumber <= numSources);
              }
            }
            walkNode = (int *)inst3[2];
          }
setNextInst:
          nextInst = (int *)walkNode[2];
          inst3 = walkNode;
        } while ((int *)walkNode[2] != (int *)0x0);
        walkNode = (int *)block2[2];
      }
      nextBlock = (int *)walkNode[2];
      block2 = walkNode;
    } while ((int *)walkNode[2] != (int *)0x0);
    program = scheduler[1];
  }
  element = *(int *)(*(int *)(program + 900) + 8);
  block = *(int *)(program + 900);
  if (element != 0) {
    do {
      walkLink = element;
      nextInst = (int *)(*(int **)(block + 0x98))[2];
      inst2 = *(int **)(block + 0x98);
      if (nextInst != (int *)0x0) {
        do {
          followingInst = nextInst;
          if ((inst2[5] & 1U) != 0) {
            if ((inst2[5] & 0x200U) == 0) {
              isMov = (**(code **)(*inst2 + 100))(inst2);
              if (isMov == 0) {
loopSetInstFlags:
                instFlags = inst2[5];
loopCheckInstFlags:
                if ((instFlags & 0x20) != 0) {
                  rootOfDest = disjointSetFindRoot(inst2[0x53],unionFindParents);
                  *(undefined4 *)(rootOfDest * 4 + rootIsGlobal) = 1;
                }
                followingInst = (int *)inst2[2];
                goto setNextInst2;
              }
              for (operandNumber = 1; element = (**(code **)(*inst2 + 0x14))(inst2), operandNumber <= element;
                  operandNumber = operandNumber + 1) {
                if ((((inst2[operandNumber * 6 + 0x28] & 1U) != 0) ||
                    ((inst2[operandNumber * 6 + 0x28] & 2U) != 0)) ||
                   (element = IRInst__isSourceSelectIdentity(inst2,operandNumber), element == 0)) goto loopSetInstFlags;
              }
              if ((inst2[0x48] != 0) || (inst2[0x49] != 0)) goto loopSetInstFlags;
              if (((inst2[0x20] != 0) &&
                  ((operandNumber = RegKind__flagBit0(inst2[0x26]), operandNumber != 0 && ((inst2[5] & 2U) == 0))))
                 && (operandNumber = (**(code **)(*inst2 + 0x50))(inst2), operandNumber == 0)) {
                selectsLeft = 4;
                selectCursor = inst2;
                do {
                  if ((uint)(*(byte *)(selectCursor + 0x27) - 2) < 2) goto loopSetInstFlags;
                  selectCursor = (int *)((int)selectCursor + 1);
                  selectsLeft = selectsLeft + -1;
                } while (selectsLeft != 0);
              }
              IRInst__getOperandRecord(inst2,0);
              operandKindClassResult = IRInst__operandKindClass(inst2,0);
              if (operandKindClassResult != 0) goto loopSetInstFlags;
              instFlags = inst2[5];
              if (((instFlags & 2) != 0) || ((instFlags & 0x200) != 0)) goto loopCheckInstFlags;
              element = inst2[0x53];
              sourceDef2 = IRInst__getOperandSource(inst2,1);
              sourceRegId = *(undefined4 *)(sourceDef2 + 0x14c);
              element = disjointSetFindRoot(element,unionFindParents);
              sourceRoot = disjointSetFindRoot(sourceRegId,unionFindParents);
              if (((*(int *)(rootIsGlobal + sourceRoot * 4) == 0) && (*(int *)(rootIsGlobal + element * 4) == 0)) &&
                 ((inst2[5] & 0x20U) == 0)) {
                sourceDef = IRInst__getOperandSource(inst2,1);
                rootValue = 0;
                if ((*(uint *)(sourceDef + 0x14) & 0x20) != 0) goto setRootValue;
              }
              else {
setRootValue:
                rootValue = 1;
              }
              *(undefined4 *)(rootIsGlobal + sourceRoot * 4) = rootValue;
              *(undefined4 *)(rootIsGlobal + element * 4) = rootValue;
              lowRoot = element;
              if (sourceRoot <= element) goto setLowRoot;
            }
            else {
              element = inst2[0x53];
              sourceDef2 = IRInst__getOperandSource(inst2,inst2[0x21]);
              sourceRegId = *(undefined4 *)(sourceDef2 + 0x14c);
              element = disjointSetFindRoot(element,unionFindParents);
              sourceRoot = disjointSetFindRoot(sourceRegId,unionFindParents);
              if (((*(int *)(rootIsGlobal + sourceRoot * 4) == 0) && (*(int *)(rootIsGlobal + element * 4) == 0)) &&
                 ((inst2[5] & 0x20U) == 0)) {
                sourceDef = IRInst__getOperandSource(inst2,inst2[0x21]);
                rootValue = 0;
                if ((*(uint *)(sourceDef + 0x14) & 0x20) != 0) goto setRootValue2;
              }
              else {
setRootValue2:
                rootValue = 1;
              }
              *(undefined4 *)(rootIsGlobal + sourceRoot * 4) = rootValue;
              *(undefined4 *)(rootIsGlobal + element * 4) = rootValue;
              lowRoot = element;
              if (sourceRoot <= element) {
setLowRoot:
                lowRoot = sourceRoot;
                sourceRoot = element;
              }
            }
            storeIndexedWord(lowRoot,sourceRoot,unionFindParents);
            followingInst = (int *)inst2[2];
          }
setNextInst2:
          nextInst = (int *)followingInst[2];
          inst2 = followingInst;
        } while ((int *)followingInst[2] != (int *)0x0);
        walkLink = *(int *)(block + 8);
      }
      element = *(int *)(walkLink + 8);
      block = walkLink;
    } while (*(int *)(walkLink + 8) != 0);
    program = scheduler[1];
  }
  nextWalkLink = *(int *)(*(int *)(program + 900) + 8);
  if (nextWalkLink == 0) {
    instCount = 0;
    globalCount = 0;
  }
  else {
    instCount = 0;
    globalCount = 0;
    program = *(int *)(program + 900);
    do {
      walkCursor = nextWalkLink;
      nextWalkLink = *(int *)(*(int *)(program + 0x98) + 8);
      inst = *(int *)(program + 0x98);
      if (nextWalkLink != 0) {
        do {
          walkCursor = nextWalkLink;
          if ((*(uint *)(inst + 0x14) & 1) != 0) {
            root = disjointSetFindRoot(*(undefined4 *)(inst + 0x14c),unionFindParents);
            if (*(int *)(root * 4 + rootIsGlobal) == 0) {
              instFlags = *(uint *)(inst + 0x14) & 0xffffffdf;
              *(uint *)(inst + 0x14) = instFlags;
            }
            else {
              instFlags = *(uint *)(inst + 0x14) | 0x20;
              *(uint *)(inst + 0x14) = instFlags;
            }
            if ((instFlags & 0x20) != 0) {
              globalCount = globalCount + 1;
            }
            walkCursor = *(int *)(inst + 8);
            instCount = instCount + 1;
          }
          nextWalkLink = *(int *)(walkCursor + 8);
          inst = walkCursor;
        } while (*(int *)(walkCursor + 8) != 0);
        walkCursor = *(int *)(program + 8);
      }
      nextWalkLink = *(int *)(walkCursor + 8);
      program = walkCursor;
    } while (*(int *)(walkCursor + 8) != 0);
  }
  Compiler__logf(*scheduler,"Scheduler : %d out of %d instructions are marked global\n",globalCount,instCount,
               compilerCtx);
  Arena__free(*(undefined4 *)(*scheduler + 0x378),rootIsGlobal);
  return Arena__free(*(undefined4 *)(*scheduler + 0x378),unionFindParents);
}

/* Scheduler__buildDependencyGraph @ 0x16a568 (6052 bytes) */
int Scheduler__buildDependencyGraph(scheduler, block)
  int *scheduler;
  int block;
{
  undefined4 operandSource;
  undefined4 vectorData;
  undefined4 arena;
  int resourceSlot10Result;
  uint *listNodePredEdges;
  int listNext;
  int listNode;
  int threadIsFetchClass;
  uint *slot10PredEdges;
  int isAlu;
  uint *slot11PredEdges;
  int isFetch;
  uint *readerWriterPredEdges;
  int readerWriterNode;
  int *writerNodeSlot;
  uint readerWriterIndex;
  int *readerWriterInst;
  int sourceWritesTracked;
  int sourceNumber;
  uint *carriedSlot11PredEdges;
  int threadSlot11Result;
  uint *carriedSlot10PredEdges;
  int threadSlot10Result;
  uint *laterWriterPredEdges;
  int *edgeAppendSlot;
  uint vectorCount;
  uint *curSuccEdges;
  int laterWriterNode;
  int *laterWriterNodeSlot;
  uint laterWriterIndex;
  int laterWriterInst;
  int writesTrackedRegister;
  int carriedSlot11Node;
  int carriedSlot10Node;
  int *curInst;
  undefined4 *hashAlloc;
  undefined4 *succVectorAlloc;
  undefined4 *predVectorAlloc;
  undefined4 *zeroCursor;
  uint countWord;
  uint *prevNodeSuccEdges;
  int prevNode;
  uint lengthWord;
  uint prevNodeIndex;
  uint *chainNodeSuccEdges;
  int chainNodeInst;
  int chainNode;
  int *nodeSlot;
  uint *allNodes;
  uint chainStep;
  uint chainIndex;
  uint *loopIndexPredEdges;
  int *appendSlot;
  uint *producerSuccEdges;
  undefined4 *edgeAlloc;
  int loopIndexProducer;
  uint innerEdgeIndex;
  int operandProducer;
  uint predEdgeIndex;
  uint *nodePredEdges;
  int sourceIsLoopIndexLoad;
  int sourceOperandIndex;
  int targetSlot53Result;
  int isProjectionOfClass26or3a;
  int isMix;
  int isPresub;
  int *presubSource;
  int *sourceDef;
  int hashBuckets;
  int sizeAttemptsLeft;
  int schedulerAllocRegEnabled;
  int isUndefined;
  int flagBit0Result;
  int newVirtualReg;
  int prevNodeInst;
  int nodeByteOffset;
  int isProjectionOfClass44;
  int operandIndex;
  int fieldsLeft;
  int trackedRegisterTest;
  int needsNoNode;
  int isEntryOrExit;
  bool hasLoopIndexSource;
  bool needsRegisterHash;
  undefined *nodeVtableBase;
  int *instAfterNext;
  int *nextInst;
  undefined *nodeVtableTemp;
  int schedulerReorderEnabled;
  uint edgeVectorCount;
  uint elementCount;
  undefined4 *succAppendSlot;
  undefined4 *predEdgeSlot;
  int latestSlot10Node;
  uint vectorFilledCount;
  int *inst;
  undefined4 *nodeAlloc;
  int sourceOperandCount;
  int bucketPtr;
  int listNextNode;
  uint dotProductLimit;
  uint nodeIndex;
  uint predEdgeCount;
  int curNode;
  int latestSlot11Node;
  undefined4 *schedNode;
  uint *lastWriterSet;
  undefined4 getDependencyLatencyResult;
  uint *nodeVector;
  /* issue #64 live-repro (crash #11, past the 0x275c dropped-arg fix): fetchNodeList is declared
   * as only 8 bytes, but DListNode__init(fetchNodeList) - a sentinel-node doubly-linked-list
   * initializer - writes through it as `undefined4*` up to index 5 (`scheduler[4] = scheduler;
   * scheduler[5] = 0;`), i.e. 24 bytes: the same undersized-local defect class already fixed for
   * ilUsageStateBuffer/recordFieldPtr/the sibling stack records. The overrun silently landed on whatever gcc placed next on
   * this rebuild's stack instead of the intended sentinel-node fields, so the list's "head"
   * self-pointer (meant to make the sentinel point to itself when empty, per
   * DList__insertBefore/DList__pushBack's insert logic) never actually got set. Live-verified on real
   * hardware: the very next list-insert call (DList__pushBack(fetchNodeList,schedNode), a few lines
   * below) crashed dereferencing that missing self-pointer as a wild address. `fetchNodeListFirst`,
   * declared right after, is independently used later in this function (part_044.c:10810-
   * 10858) and must keep its own storage - so fetchNodeList gets its own full-sized buffer here
   * rather than being merged with its neighbors. */
  undefined1 fetchNodeList [24];
  int fetchNodeListFirst;
  uint lastNodeIndex;
  int visitedCount;

  schedulerReorderEnabled = Compiler__isOptionEnabled(*scheduler,0x24);
  dotProductLimit = 0x7fffffff;
  if (schedulerReorderEnabled == 0) {
    dotProductLimit = 0;
  }
  scheduler[4] = block;
  SchedModel__resetCounters(scheduler[2]);
  DListNode__init(fetchNodeList);
  instAfterNext = (int *)(*(int **)(scheduler[4] + 0x98))[2];
  if (instAfterNext != (int *)0x0) {
    nodeIndex = 0;
    needsRegisterHash = false;
    inst = *(int **)(scheduler[4] + 0x98);
    do {
      nextInst = instAfterNext;
      if ((inst[5] & 1U) != 0) {
        inst[5] = inst[5] & 0xffffefff;
        inst[0x54] = 0;
        isEntryOrExit = (**(code **)(*inst + 0x34))(inst);
        if ((isEntryOrExit == 0) && (isEntryOrExit = (**(code **)(*inst + 0x38))(inst), isEntryOrExit == 0)) {
          needsNoNode = ((int (*)())IRInst__needsNoSchedulerNode)(inst);
          if (needsNoNode == 0) {
            trackedRegisterTest = ((int (*)())IRInst__writesTrackedRegister)(inst);
            if (((trackedRegisterTest != 0) ||
                (trackedRegisterTest = (**(code **)(*(int *)scheduler[3] + 0x2c))((int *)scheduler[3],inst),
                trackedRegisterTest != 0)) ||
               (trackedRegisterTest = (**(code **)(*(int *)scheduler[3] + 0x28))((int *)scheduler[3],inst),
               trackedRegisterTest != 0)) {
              needsRegisterHash = true;
            }
            inst[0x54] = nodeIndex;
            arena = *(undefined4 *)(*scheduler + 0x378);
            nodeAlloc = (undefined4 *)Arena__alloc(arena,0x74);
            nodeVtableBase = ptrTo_SchedNode__vtable_001e9138;
            schedNode = nodeAlloc + 1;
            nodeVtableTemp = ptrTo_DListNode__vtable_001e8b48 + 8;
            *nodeAlloc = arena;
            nodeAlloc[1] = nodeVtableTemp;
            nodeAlloc[0xc] = 0xffffffff;
            nodeAlloc[1] = nodeVtableBase + 8;
            nodeAlloc[0x11] = 0;
            nodeAlloc[0x1c] = 0;
            fieldsLeft = 4;
            nodeAlloc[2] = 0;
            nodeAlloc[3] = 0;
            nodeAlloc[0xd] = 0;
            nodeAlloc[0xe] = 0;
            nodeAlloc[0xf] = inst;
            nodeAlloc[0x10] = nodeIndex;
            nodeAlloc[0x12] = 0;
            nodeAlloc[0x17] = 0;
            nodeAlloc[0x18] = 0;
            nodeAlloc[0x19] = 0;
            nodeAlloc[0x1a] = 0;
            nodeAlloc[0x1b] = 0;
            zeroCursor = schedNode;
            do {
              zeroCursor[0x12] = 0;
              zeroCursor = zeroCursor + 1;
              fieldsLeft = fieldsLeft + -1;
            } while (fieldsLeft != 0);
            nodeAlloc[4] = 0;
            nodeAlloc[7] = 1;
            nodeAlloc[5] = 0;
            nodeAlloc[6] = 1;
            nodeAlloc[8] = 0;
            nodeAlloc[9] = 0;
            nodeAlloc[10] = 0;
            nodeAlloc[0xb] = 0;
            arena = *(undefined4 *)(*scheduler + 0x378);
            predVectorAlloc = (undefined4 *)Arena__alloc(arena,0x14);
            *predVectorAlloc = arena;
            predVectorAlloc[1] = 2;
            predVectorAlloc[4] = arena;
            predVectorAlloc[2] = 0;
            vectorData = Arena__alloc(arena,8);
            predVectorAlloc[3] = vectorData;
            nodeAlloc[0x12] = predVectorAlloc + 1;
            arena = *(undefined4 *)(*scheduler + 0x378);
            succVectorAlloc = (undefined4 *)Arena__alloc(arena,0x14);
            *succVectorAlloc = arena;
            succVectorAlloc[1] = 2;
            succVectorAlloc[2] = 0;
            succVectorAlloc[4] = arena;
            vectorData = Arena__alloc(arena,8);
            succVectorAlloc[3] = vectorData;
            nodeAlloc[0x11] = succVectorAlloc + 1;
            if (0 < inst[0x21]) {
              operandIndex = 1;
              hasLoopIndexSource = false;
              do {
                ((int (*)())Scheduler__addOperandDependencyEdges)(scheduler,schedNode,inst,operandIndex,0);
                sourceDef = (int *)IRInst__getOperandSource(inst,operandIndex);
                isPresub = (**(code **)(*sourceDef + 0x5c))(sourceDef);
                if (isPresub == 0) {
                  sourceDef = (int *)IRInst__getOperandSource(inst,operandIndex);
                  isMix = (**(code **)(*sourceDef + 0x60))(sourceDef);
                  if (isMix != 0) goto setSourceDef;
                  operandSource = IRInst__getOperandSource(inst,operandIndex);
                  isProjectionOfClass26or3a = IRInst__isProjectionOfClass26or3a(operandSource);
                  if ((isProjectionOfClass26or3a != 0) &&
                     (targetSlot53Result = (**(code **)(**(int **)(*scheduler + 0x30c) + 0xd4))
                                         (*(int **)(*scheduler + 0x30c)), targetSlot53Result != 0))
                  goto setSourceDef;
                }
                else {
setSourceDef:
                  sourceDef = (int *)IRInst__getOperandSource(inst,operandIndex);
                  isMix = (**(code **)(*sourceDef + 0x60))(sourceDef);
                  if (isMix != 0) {
                    presubSource = (int *)IRInst__getOperandSource(sourceDef,1);
                    isPresub = (**(code **)(*presubSource + 0x5c))(presubSource);
                    if (isPresub != 0) {
                      sourceDef = (int *)IRInst__getOperandSource(sourceDef,1);
                    }
                  }
                  for (sourceOperandIndex = 1; sourceOperandCount = (**(code **)(*sourceDef + 0x14))(sourceDef), sourceOperandIndex <= sourceOperandCount;
                      sourceOperandIndex = sourceOperandIndex + 1) {
                    ((int (*)())Scheduler__addOperandDependencyEdges)(scheduler,schedNode,sourceDef,operandIndex,sourceOperandIndex);
                  }
                }
                operandSource = IRInst__getOperandSource(inst,operandIndex);
                sourceIsLoopIndexLoad = IRInst__isProjectionOfClass44(operandSource);
                if (sourceIsLoopIndexLoad != 0) {
                  hasLoopIndexSource = true;
                }
                operandIndex = operandIndex + 1;
              } while (operandIndex <= inst[0x21]);
              if (hasLoopIndexSource) {
                nodePredEdges = (uint *)nodeAlloc[0x12];
                predEdgeIndex = 0;
                predEdgeCount = nodePredEdges[1];
                if (0 < (int)predEdgeCount) {
                  while( true ) {
                    if (predEdgeIndex < *nodePredEdges) {
                      elementCount = nodePredEdges[1];
                      if (elementCount <= predEdgeIndex) {
                        _memset(elementCount * 4 + nodePredEdges[2],0,(predEdgeIndex - elementCount) * 4 + 4);
                        nodePredEdges[1] = predEdgeIndex + 1;
                      }
                      predEdgeSlot = (undefined4 *)(predEdgeIndex * 4 + nodePredEdges[2]);
                    }
                    else {
                      predEdgeSlot = (undefined4 *)Vector__elementRefGrow(nodePredEdges,predEdgeIndex);
                    }
                    operandProducer = *(int *)*predEdgeSlot;
                    isProjectionOfClass44 = IRInst__isProjectionOfClass44(*(undefined4 *)(operandProducer + 0x38));
                    if (isProjectionOfClass44 == 0) {
                      innerEdgeIndex = 0;
                      do {
                        nodePredEdges = (uint *)nodeAlloc[0x12];
                        if (innerEdgeIndex < *nodePredEdges) {
                          edgeVectorCount = nodePredEdges[1];
                          if (edgeVectorCount <= innerEdgeIndex) {
                            _memset(edgeVectorCount * 4 + nodePredEdges[2],0,(innerEdgeIndex - edgeVectorCount) * 4 + 4);
                            nodePredEdges[1] = innerEdgeIndex + 1;
                          }
                          predEdgeSlot = (undefined4 *)(innerEdgeIndex * 4 + nodePredEdges[2]);
                        }
                        else {
                          predEdgeSlot = (undefined4 *)Vector__elementRefGrow(nodePredEdges,innerEdgeIndex);
                        }
                        loopIndexProducer = *(int *)*predEdgeSlot;
                        isProjectionOfClass44 = IRInst__isProjectionOfClass44(*(undefined4 *)(loopIndexProducer + 0x38));
                        if ((isProjectionOfClass44 != 0) && (*(int *)(operandProducer + 0x3c) < *(int *)(loopIndexProducer + 0x3c))) {
                          arena = *(undefined4 *)(*scheduler + 0x378);
                          edgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
                          *edgeAlloc = arena;
                          edgeAlloc[4] = 1;
                          edgeAlloc[1] = operandProducer;
                          edgeAlloc[7] = 0x1010101;
                          edgeAlloc[3] = 5;
                          edgeAlloc[5] = 0;
                          edgeAlloc[6] = 0;
                          edgeAlloc[8] = 0;
                          edgeAlloc[2] = loopIndexProducer;
                          getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,*(undefined4 *)(operandProducer + 0x38),
                                                *(undefined4 *)(loopIndexProducer + 0x38),0,0,5);
                          edgeAlloc[4] = getDependencyLatencyResult;
                          producerSuccEdges = *(uint **)(operandProducer + 0x40);
                          edgeVectorCount = producerSuccEdges[1];
                          if (edgeVectorCount < *producerSuccEdges) {
                            _memset(edgeVectorCount * 4 + producerSuccEdges[2],0,4);
                            appendSlot = (int *)(edgeVectorCount * 4 + producerSuccEdges[2]);
                            producerSuccEdges[1] = edgeVectorCount + 1;
                          }
                          else {
                            appendSlot = (int *)Vector__elementRefGrow(producerSuccEdges,edgeVectorCount);
                          }
                          *appendSlot = (int)(edgeAlloc + 1);
                          loopIndexPredEdges = *(uint **)(loopIndexProducer + 0x44);
                          edgeVectorCount = loopIndexPredEdges[1];
                          if (edgeVectorCount < *loopIndexPredEdges) {
                            _memset(edgeVectorCount * 4 + loopIndexPredEdges[2],0,4);
                            appendSlot = (int *)(edgeVectorCount * 4 + loopIndexPredEdges[2]);
                            loopIndexPredEdges[1] = edgeVectorCount + 1;
                          }
                          else {
                            appendSlot = (int *)Vector__elementRefGrow(loopIndexPredEdges,edgeVectorCount);
                          }
                          *appendSlot = (int)(edgeAlloc + 1);
                        }
                        innerEdgeIndex = innerEdgeIndex + 1;
                      } while (predEdgeCount != innerEdgeIndex);
                    }
                    predEdgeIndex = predEdgeIndex + 1;
                    if (predEdgeCount == predEdgeIndex) break;
                    nodePredEdges = (uint *)nodeAlloc[0x12];
                  }
                }
              }
            }
            if (*(int *)(inst[0x22] + 4) == 1) {
              DList__pushBack(fetchNodeList,schedNode);
            }
            if (dotProductLimit == nodeIndex) {
              chainIndex = nodeIndex - 1;
              if (-1 < (int)chainIndex) {
                nodeByteOffset = chainIndex * 4;
                chainStep = 0;
                do {
                  allNodes = (uint *)scheduler[6];
                  if (chainIndex < *allNodes) {
                    elementCount = allNodes[1];
                    if (elementCount <= chainIndex) {
                      _memset(elementCount * 4 + allNodes[2],0,(chainIndex - elementCount) * 4 + 4);
                      allNodes[1] = chainIndex + 1;
                    }
                    nodeSlot = (int *)(nodeByteOffset + allNodes[2]);
                  }
                  else {
                    nodeSlot = (int *)Vector__elementRefGrow(allNodes,chainIndex);
                  }
                  chainNode = *nodeSlot;
                  chainNodeInst = *(int *)(chainNode + 0x38);
                  if (((*(uint *)(chainNodeInst + 0x14) & 2) == 0) &&
                     (*(int *)(*(int *)(chainNodeInst + 0x88) + 4) != 1)) {
                    arena = *(undefined4 *)(*scheduler + 0x378);
                    edgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
                    *edgeAlloc = arena;
                    edgeAlloc[1] = chainNode;
                    edgeAlloc[7] = 0x1010101;
                    edgeAlloc[8] = 0;
                    edgeAlloc[4] = 1;
                    edgeAlloc[5] = 0;
                    edgeAlloc[6] = 0;
                    edgeAlloc[2] = schedNode;
                    edgeAlloc[3] = 1;
                    getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,chainNodeInst,inst,0,0,1);
                    edgeAlloc[4] = getDependencyLatencyResult;
                    chainNodeSuccEdges = *(uint **)(chainNode + 0x40);
                    elementCount = chainNodeSuccEdges[1];
                    if (elementCount < *chainNodeSuccEdges) {
                      _memset(elementCount * 4 + chainNodeSuccEdges[2],0,4);
                      succAppendSlot = (undefined4 *)(elementCount * 4 + chainNodeSuccEdges[2]);
                      chainNodeSuccEdges[1] = elementCount + 1;
                    }
                    else {
                      succAppendSlot = (undefined4 *)Vector__elementRefGrow(chainNodeSuccEdges,elementCount);
                    }
                    *succAppendSlot = edgeAlloc + 1;
                    nodePredEdges = (uint *)nodeAlloc[0x12];
                    elementCount = nodePredEdges[1];
                    if (elementCount < *nodePredEdges) {
                      _memset(elementCount * 4 + nodePredEdges[2],0,4);
                      succAppendSlot = (undefined4 *)(elementCount * 4 + nodePredEdges[2]);
                      nodePredEdges[1] = elementCount + 1;
                    }
                    else {
                      succAppendSlot = (undefined4 *)Vector__elementRefGrow(nodePredEdges,elementCount);
                    }
                    *succAppendSlot = edgeAlloc + 1;
                  }
                  chainStep = chainStep + 1;
                  chainIndex = chainIndex - 1;
                  nodeByteOffset = nodeByteOffset + -4;
                } while (chainStep != nodeIndex);
              }
            }
            else if ((int)dotProductLimit < (int)nodeIndex) {
              allNodes = (uint *)scheduler[6];
              prevNodeIndex = nodeIndex - 1;
              if (prevNodeIndex < *allNodes) {
                lengthWord = allNodes[1];
                if (lengthWord <= prevNodeIndex) {
                  _memset(lengthWord * 4 + allNodes[2],0,(prevNodeIndex - lengthWord) * 4 + 4);
                  allNodes[1] = nodeIndex;
                }
                nodeSlot = (int *)(prevNodeIndex * 4 + allNodes[2]);
              }
              else {
                nodeSlot = (int *)Vector__elementRefGrow(allNodes,prevNodeIndex);
              }
              prevNode = *nodeSlot;
              prevNodeInst = *(int *)(prevNode + 0x38);
              if (*(int *)(*(int *)(prevNodeInst + 0x88) + 4) != 1) {
                arena = *(undefined4 *)(*scheduler + 0x378);
                edgeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
                *edgeAlloc = arena;
                edgeAlloc[1] = prevNode;
                edgeAlloc[7] = 0x1010101;
                edgeAlloc[8] = 0;
                edgeAlloc[3] = 1;
                edgeAlloc[4] = 1;
                edgeAlloc[5] = 0;
                edgeAlloc[6] = 0;
                edgeAlloc[2] = schedNode;
                getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,prevNodeInst,inst,0,0,1);
                edgeAlloc[4] = getDependencyLatencyResult;
                prevNodeSuccEdges = *(uint **)(prevNode + 0x40);
                countWord = prevNodeSuccEdges[1];
                if (countWord < *prevNodeSuccEdges) {
                  _memset(countWord * 4 + prevNodeSuccEdges[2],0,4);
                  appendSlot = (int *)(countWord * 4 + prevNodeSuccEdges[2]);
                  prevNodeSuccEdges[1] = countWord + 1;
                }
                else {
                  appendSlot = (int *)Vector__elementRefGrow(prevNodeSuccEdges,countWord);
                }
                *appendSlot = (int)(edgeAlloc + 1);
                nodePredEdges = (uint *)nodeAlloc[0x12];
                countWord = nodePredEdges[1];
                if (countWord < *nodePredEdges) {
                  _memset(countWord * 4 + nodePredEdges[2],0,4);
                  appendSlot = (int *)(countWord * 4 + nodePredEdges[2]);
                  nodePredEdges[1] = countWord + 1;
                }
                else {
                  appendSlot = (int *)Vector__elementRefGrow(nodePredEdges,countWord);
                }
                *appendSlot = (int)(edgeAlloc + 1);
              }
            }
            allNodes = (uint *)scheduler[6];
            countWord = allNodes[1];
            if (countWord < *allNodes) {
              _memset(countWord * 4 + allNodes[2],0,4);
              nodeSlot = (int *)(countWord * 4 + allNodes[2]);
              allNodes[1] = countWord + 1;
            }
            else {
              nodeSlot = (int *)Vector__elementRefGrow(allNodes,countWord);
            }
            *nodeSlot = (int)schedNode;
            nodeIndex = nodeIndex + 1;
            nextInst = (int *)inst[2];
          }
          else {
            if (((((inst[0x20] == 0) || (flagBit0Result = RegKind__flagBit0(inst[0x26]), flagBit0Result == 0)) ||
                 ((inst[5] & 2U) != 0)) ||
                ((isUndefined = (**(code **)(*inst + 0x50))(inst), isUndefined != 0 ||
                 ((inst[5] & 0x40U) != 0)))) ||
               (((inst[5] & 0x20U) == 0 && (schedulerAllocRegEnabled = Compiler__isOptionEnabled(*scheduler,0x25), schedulerAllocRegEnabled != 0))))
            goto checkInst;
            newVirtualReg = *(int *)(*scheduler + 0x3c4) + 1;
            *(int *)(*scheduler + 0x3c4) = newVirtualReg;
            nextInst = (int *)inst[2];
            inst[0x25] = newVirtualReg;
          }
        }
        else {
checkInst:
          /* The stock skips straight to the loop advance (0x16b038 `lwz r2,8(r28)`) when the instruction is an entry/exit
           * (vslot 0x34 / 0x38 nonzero) and when the new-virtual-register tests above fail; its only inst[0x25] store is at
           * 0x16a6d0 on the path that passed them. A second copy of the tests with the allocation here made the rebuilt number
           * entry/exit instructions the stock leaves alone (found by trace_diff.py, row Scheduler__scheduleBlock). */
          nextInst = (int *)inst[2];
        }
      }
      instAfterNext = (int *)nextInst[2];
      inst = nextInst;
    } while ((int *)nextInst[2] != (int *)0x0);
    if (needsRegisterHash) {
      arena = *(undefined4 *)(*scheduler + 0x378);
      hashAlloc = (undefined4 *)Arena__alloc(arena,0x1c);
      lastWriterSet = hashAlloc + 1;
      *hashAlloc = arena;
      dotProductLimit = 1;
      hashAlloc[4] = VRegKey__equals;
      hashAlloc[1] = 1;
      hashAlloc[5] = VRegKey__hash;
      sizeAttemptsLeft = 0x20;
      hashAlloc[6] = arena;
      do {
        dotProductLimit = dotProductLimit << 1;
        if (0xf < dotProductLimit) break;
        sizeAttemptsLeft = sizeAttemptsLeft + -1;
      } while (sizeAttemptsLeft != 0);
      *lastWriterSet = dotProductLimit;
      hashAlloc[2] = 0;
      vectorData = Arena__alloc(arena,*lastWriterSet << 2);
      hashAlloc[3] = vectorData;
      _memset(vectorData,0,*lastWriterSet << 2);
      nodeIndex = nodeIndex - 1;
      if (-1 < (int)nodeIndex) {
        nodeByteOffset = nodeIndex * 4;
        visitedCount = 0;
        carriedSlot10Node = 0;
        carriedSlot11Node = 0;
        lastNodeIndex = nodeIndex;
        do {
          nodeVector = (uint *)scheduler[6];
          if (nodeIndex < *nodeVector) {
            dotProductLimit = nodeVector[1];
            if (dotProductLimit <= nodeIndex) {
              _memset(dotProductLimit * 4 + nodeVector[2],0,(nodeIndex - dotProductLimit) * 4 + 4);
              nodeVector[1] = nodeIndex + 1;
            }
            nodeSlot = (int *)(nodeByteOffset + nodeVector[2]);
          }
          else {
            nodeSlot = (int *)Vector__elementRefGrow(nodeVector,nodeIndex);
          }
          curNode = *nodeSlot;
          curInst = *(int **)(curNode + 0x38);
          writesTrackedRegister = ((int (*)())IRInst__writesTrackedRegister)(curInst);
          if (writesTrackedRegister != 0) {
            laterWriterInst = HashTable__find(lastWriterSet,curInst);
            if (laterWriterInst != 0) {
              nodeVector = (uint *)scheduler[6];
              laterWriterIndex = *(uint *)(laterWriterInst + 0x150);
              if (laterWriterIndex < *nodeVector) {
                countWord = nodeVector[1];
                if (countWord <= laterWriterIndex) {
                  _memset(countWord * 4 + nodeVector[2],0,(laterWriterIndex - countWord) * 4 + 4);
                  nodeVector[1] = laterWriterIndex + 1;
                }
                laterWriterNodeSlot = (int *)(laterWriterIndex * 4 + nodeVector[2]);
              }
              else {
                laterWriterNodeSlot = (int *)Vector__elementRefGrow(nodeVector,laterWriterIndex);
              }
              laterWriterNode = *laterWriterNodeSlot;
              arena = *(undefined4 *)(*scheduler + 0x378);
              nodeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
              *nodeAlloc = arena;
              nodeAlloc[1] = curNode;
              nodeAlloc[7] = 0x1010101;
              nodeAlloc[4] = 1;
              nodeAlloc[5] = 0;
              nodeAlloc[6] = 0;
              nodeAlloc[8] = 0;
              nodeAlloc[2] = laterWriterNode;
              nodeAlloc[3] = 1;
              getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,curInst,laterWriterInst,0,0,1);
              nodeAlloc[4] = getDependencyLatencyResult;
              curSuccEdges = *(uint **)(curNode + 0x40);
              vectorCount = curSuccEdges[1];
              if (vectorCount < *curSuccEdges) {
                _memset(vectorCount * 4 + curSuccEdges[2],0,4);
                edgeAppendSlot = (int *)(vectorCount * 4 + curSuccEdges[2]);
                curSuccEdges[1] = vectorCount + 1;
              }
              else {
                edgeAppendSlot = (int *)Vector__elementRefGrow(curSuccEdges,vectorCount);
              }
              *edgeAppendSlot = (int)(nodeAlloc + 1);
              laterWriterPredEdges = *(uint **)(laterWriterNode + 0x44);
              vectorCount = laterWriterPredEdges[1];
              if (vectorCount < *laterWriterPredEdges) {
                _memset(vectorCount * 4 + laterWriterPredEdges[2],0,4);
                edgeAppendSlot = (int *)(vectorCount * 4 + laterWriterPredEdges[2]);
                laterWriterPredEdges[1] = vectorCount + 1;
              }
              else {
                edgeAppendSlot = (int *)Vector__elementRefGrow(laterWriterPredEdges,vectorCount);
              }
              *edgeAppendSlot = (int)(nodeAlloc + 1);
              HashTable__remove(lastWriterSet,laterWriterInst);
            }
            HashTable__insert(lastWriterSet,curInst);
          }
          threadSlot10Result = (**(code **)(*(int *)scheduler[3] + 0x28))((int *)scheduler[3],curInst);
          latestSlot10Node = carriedSlot10Node;
          if ((threadSlot10Result != 0) && (latestSlot10Node = curNode, carriedSlot10Node != 0)) {
            arena = *(undefined4 *)(*scheduler + 0x378);
            nodeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
            *nodeAlloc = arena;
            nodeAlloc[7] = 0x1010101;
            nodeAlloc[1] = curNode;
            nodeAlloc[4] = 1;
            nodeAlloc[5] = 0;
            nodeAlloc[6] = 0;
            nodeAlloc[8] = 0;
            nodeAlloc[2] = carriedSlot10Node;
            nodeAlloc[3] = 4;
            getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,curInst,*(undefined4 *)(carriedSlot10Node + 0x38),0,0,4);
            nodeAlloc[4] = getDependencyLatencyResult;
            curSuccEdges = *(uint **)(curNode + 0x40);
            vectorCount = curSuccEdges[1];
            if (vectorCount < *curSuccEdges) {
              _memset(vectorCount * 4 + curSuccEdges[2],0,4);
              edgeAppendSlot = (int *)(vectorCount * 4 + curSuccEdges[2]);
              curSuccEdges[1] = vectorCount + 1;
            }
            else {
              edgeAppendSlot = (int *)Vector__elementRefGrow(curSuccEdges,vectorCount);
            }
            *edgeAppendSlot = (int)(nodeAlloc + 1);
            carriedSlot10PredEdges = *(uint **)(carriedSlot10Node + 0x44);
            vectorCount = carriedSlot10PredEdges[1];
            if (vectorCount < *carriedSlot10PredEdges) {
              _memset(vectorCount * 4 + carriedSlot10PredEdges[2],0,4);
              edgeAppendSlot = (int *)(vectorCount * 4 + carriedSlot10PredEdges[2]);
              carriedSlot10PredEdges[1] = vectorCount + 1;
            }
            else {
              edgeAppendSlot = (int *)Vector__elementRefGrow(carriedSlot10PredEdges,vectorCount);
            }
            *edgeAppendSlot = (int)(nodeAlloc + 1);
          }
          threadSlot11Result = (**(code **)(*(int *)scheduler[3] + 0x2c))((int *)scheduler[3],curInst);
          latestSlot11Node = carriedSlot11Node;
          if ((threadSlot11Result != 0) && (latestSlot11Node = curNode, carriedSlot11Node != 0)) {
            arena = *(undefined4 *)(*scheduler + 0x378);
            nodeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
            *nodeAlloc = arena;
            nodeAlloc[7] = 0x1010101;
            nodeAlloc[1] = curNode;
            nodeAlloc[4] = 1;
            nodeAlloc[5] = 0;
            nodeAlloc[6] = 0;
            nodeAlloc[8] = 0;
            nodeAlloc[2] = carriedSlot11Node;
            nodeAlloc[3] = 4;
            getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,curInst,*(undefined4 *)(carriedSlot11Node + 0x38),0,0,4);
            nodeAlloc[4] = getDependencyLatencyResult;
            curSuccEdges = *(uint **)(curNode + 0x40);
            vectorCount = curSuccEdges[1];
            if (vectorCount < *curSuccEdges) {
              _memset(vectorCount * 4 + curSuccEdges[2],0,4);
              edgeAppendSlot = (int *)(vectorCount * 4 + curSuccEdges[2]);
              curSuccEdges[1] = vectorCount + 1;
            }
            else {
              edgeAppendSlot = (int *)Vector__elementRefGrow(curSuccEdges,vectorCount);
            }
            *edgeAppendSlot = (int)(nodeAlloc + 1);
            carriedSlot11PredEdges = *(uint **)(carriedSlot11Node + 0x44);
            vectorCount = carriedSlot11PredEdges[1];
            if (vectorCount < *carriedSlot11PredEdges) {
              _memset(vectorCount * 4 + carriedSlot11PredEdges[2],0,4);
              edgeAppendSlot = (int *)(vectorCount * 4 + carriedSlot11PredEdges[2]);
              carriedSlot11PredEdges[1] = vectorCount + 1;
            }
            else {
              edgeAppendSlot = (int *)Vector__elementRefGrow(carriedSlot11PredEdges,vectorCount);
            }
            *edgeAppendSlot = (int)(nodeAlloc + 1);
          }
          if (0 < curInst[0x21]) {
            sourceNumber = 1;
            do {
              operandSource = IRInst__getOperandSource(curInst,sourceNumber);
              sourceWritesTracked = ((int (*)())IRInst__writesTrackedRegister)(operandSource);
              if (sourceWritesTracked != 0) {
                operandSource = IRInst__getOperandSource(curInst,sourceNumber);
                readerWriterInst = (int *)HashTable__find(lastWriterSet,operandSource);
                if ((readerWriterInst != (int *)0x0) && (curInst != readerWriterInst)) {
                  nodeVector = (uint *)scheduler[6];
                  readerWriterIndex = readerWriterInst[0x54];
                  if (readerWriterIndex < *nodeVector) {
                    vectorFilledCount = nodeVector[1];
                    if (vectorFilledCount <= readerWriterIndex) {
                      _memset(vectorFilledCount * 4 + nodeVector[2],0,(readerWriterIndex - vectorFilledCount) * 4 + 4);
                      nodeVector[1] = readerWriterIndex + 1;
                    }
                    writerNodeSlot = (int *)(readerWriterIndex * 4 + nodeVector[2]);
                  }
                  else {
                    writerNodeSlot = (int *)Vector__elementRefGrow(nodeVector,readerWriterIndex);
                  }
                  readerWriterNode = *writerNodeSlot;
                  arena = *(undefined4 *)(*scheduler + 0x378);
                  nodeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
                  *nodeAlloc = arena;
                  nodeAlloc[7] = 0x1010101;
                  nodeAlloc[1] = curNode;
                  nodeAlloc[3] = 2;
                  nodeAlloc[4] = 1;
                  nodeAlloc[5] = 0;
                  nodeAlloc[6] = 0;
                  nodeAlloc[8] = 0;
                  nodeAlloc[2] = readerWriterNode;
                  getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,curInst,readerWriterInst,sourceNumber,0,2);
                  nodeAlloc[4] = getDependencyLatencyResult;
                  curSuccEdges = *(uint **)(curNode + 0x40);
                  vectorCount = curSuccEdges[1];
                  if (vectorCount < *curSuccEdges) {
                    _memset(vectorCount * 4 + curSuccEdges[2],0,4);
                    edgeAppendSlot = (int *)(vectorCount * 4 + curSuccEdges[2]);
                    curSuccEdges[1] = vectorCount + 1;
                  }
                  else {
                    edgeAppendSlot = (int *)Vector__elementRefGrow(curSuccEdges,vectorCount);
                  }
                  *edgeAppendSlot = (int)(nodeAlloc + 1);
                  readerWriterPredEdges = *(uint **)(readerWriterNode + 0x44);
                  vectorCount = readerWriterPredEdges[1];
                  if (vectorCount < *readerWriterPredEdges) {
                    _memset(vectorCount * 4 + readerWriterPredEdges[2],0,4);
                    edgeAppendSlot = (int *)(vectorCount * 4 + readerWriterPredEdges[2]);
                    readerWriterPredEdges[1] = vectorCount + 1;
                  }
                  else {
                    edgeAppendSlot = (int *)Vector__elementRefGrow(readerWriterPredEdges,vectorCount);
                  }
                  *edgeAppendSlot = (int)(nodeAlloc + 1);
                }
              }
              sourceNumber = sourceNumber + 1;
            } while (sourceNumber <= curInst[0x21]);
          }
          isFetch = (**(code **)(*curInst + 0x28))(curInst);
          if ((isFetch != 0) && (latestSlot11Node != 0)) {
            arena = *(undefined4 *)(*scheduler + 0x378);
            nodeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
            *nodeAlloc = arena;
            nodeAlloc[7] = 0x1010101;
            nodeAlloc[1] = curNode;
            nodeAlloc[4] = 1;
            nodeAlloc[5] = 0;
            nodeAlloc[6] = 0;
            nodeAlloc[8] = 0;
            nodeAlloc[2] = latestSlot11Node;
            nodeAlloc[3] = 4;
            getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,curInst,*(undefined4 *)(latestSlot11Node + 0x38),0,0,4);
            nodeAlloc[4] = getDependencyLatencyResult;
            curSuccEdges = *(uint **)(curNode + 0x40);
            vectorCount = curSuccEdges[1];
            if (vectorCount < *curSuccEdges) {
              _memset(vectorCount * 4 + curSuccEdges[2],0,4);
              edgeAppendSlot = (int *)(vectorCount * 4 + curSuccEdges[2]);
              curSuccEdges[1] = vectorCount + 1;
            }
            else {
              edgeAppendSlot = (int *)Vector__elementRefGrow(curSuccEdges,vectorCount);
            }
            *edgeAppendSlot = (int)(nodeAlloc + 1);
            slot11PredEdges = *(uint **)(latestSlot11Node + 0x44);
            vectorCount = slot11PredEdges[1];
            if (vectorCount < *slot11PredEdges) {
              _memset(vectorCount * 4 + slot11PredEdges[2],0,4);
              edgeAppendSlot = (int *)(vectorCount * 4 + slot11PredEdges[2]);
              slot11PredEdges[1] = vectorCount + 1;
            }
            else {
              edgeAppendSlot = (int *)Vector__elementRefGrow(slot11PredEdges,vectorCount);
            }
            *edgeAppendSlot = (int)(nodeAlloc + 1);
          }
          isAlu = (**(code **)(*curInst + 0x24))(curInst);
          if (((isAlu != 0) && ((curInst[5] & 2U) == 0)) && (latestSlot10Node != 0)) {
            arena = *(undefined4 *)(*scheduler + 0x378);
            nodeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
            *nodeAlloc = arena;
            nodeAlloc[7] = 0x1010101;
            nodeAlloc[1] = curNode;
            nodeAlloc[8] = 0;
            nodeAlloc[4] = 1;
            nodeAlloc[5] = 0;
            nodeAlloc[6] = 0;
            nodeAlloc[2] = latestSlot10Node;
            nodeAlloc[3] = 4;
            getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,curInst,*(undefined4 *)(latestSlot10Node + 0x38),0,0,4);
            nodeAlloc[4] = getDependencyLatencyResult;
            curSuccEdges = *(uint **)(curNode + 0x40);
            vectorCount = curSuccEdges[1];
            if (vectorCount < *curSuccEdges) {
              _memset(vectorCount * 4 + curSuccEdges[2],0,4);
              edgeAppendSlot = (int *)(vectorCount * 4 + curSuccEdges[2]);
              curSuccEdges[1] = vectorCount + 1;
            }
            else {
              edgeAppendSlot = (int *)Vector__elementRefGrow(curSuccEdges,vectorCount);
            }
            *edgeAppendSlot = (int)(nodeAlloc + 1);
            slot10PredEdges = *(uint **)(latestSlot10Node + 0x44);
            vectorCount = slot10PredEdges[1];
            if (vectorCount < *slot10PredEdges) {
              _memset(vectorCount * 4 + slot10PredEdges[2],0,4);
              edgeAppendSlot = (int *)(vectorCount * 4 + slot10PredEdges[2]);
              slot10PredEdges[1] = vectorCount + 1;
            }
            else {
              edgeAppendSlot = (int *)Vector__elementRefGrow(slot10PredEdges,vectorCount);
            }
            *edgeAppendSlot = (int)(nodeAlloc + 1);
          }
          threadIsFetchClass = (**(code **)(*(int *)scheduler[3] + 0x20))((int *)scheduler[3],curInst);
          if ((threadIsFetchClass != 0) && (threadIsFetchClass = DList__isEmpty(fetchNodeList), threadIsFetchClass == 0)) {
            listNext = *(int *)(fetchNodeListFirst + 8);
            listNode = fetchNodeListFirst;
            while (listNext != 0) {
              arena = *(undefined4 *)(*scheduler + 0x378);
              nodeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
              *nodeAlloc = arena;
              nodeAlloc[7] = 0x1010101;
              nodeAlloc[1] = curNode;
              nodeAlloc[4] = 1;
              nodeAlloc[5] = 0;
              nodeAlloc[6] = 0;
              nodeAlloc[8] = 0;
              nodeAlloc[2] = listNode;
              nodeAlloc[3] = 4;
              getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,curInst,*(undefined4 *)(listNode + 0x38),0,0,4);
              nodeAlloc[4] = getDependencyLatencyResult;
              curSuccEdges = *(uint **)(curNode + 0x40);
              vectorCount = curSuccEdges[1];
              if (vectorCount < *curSuccEdges) {
                _memset(vectorCount * 4 + curSuccEdges[2],0,4);
                edgeAppendSlot = (int *)(vectorCount * 4 + curSuccEdges[2]);
                curSuccEdges[1] = vectorCount + 1;
              }
              else {
                edgeAppendSlot = (int *)Vector__elementRefGrow(curSuccEdges,vectorCount);
              }
              *edgeAppendSlot = (int)(nodeAlloc + 1);
              listNodePredEdges = *(uint **)(listNode + 0x44);
              vectorCount = listNodePredEdges[1];
              if (vectorCount < *listNodePredEdges) {
                _memset(vectorCount * 4 + listNodePredEdges[2],0,4);
                edgeAppendSlot = (int *)(vectorCount * 4 + listNodePredEdges[2]);
                listNodePredEdges[1] = vectorCount + 1;
              }
              else {
                edgeAppendSlot = (int *)Vector__elementRefGrow(listNodePredEdges,vectorCount);
              }
              *edgeAppendSlot = (int)(nodeAlloc + 1);
              listNode = *(int *)(listNode + 8);
              listNext = *(int *)(listNode + 8);
            }
          }
          if (((*(int *)(scheduler[1] + 0x33c) != 0) &&
              (*(int *)(*(int *)(*scheduler + 0x30c) + 0x20) <
               *(int *)(*(int *)(scheduler[1] + 0x33c) + 300))) &&
             (resourceSlot10Result = (**(code **)(*(int *)scheduler[2] + 0x28))((int *)scheduler[2],curInst),
             resourceSlot10Result != 0)) {
            listNext = *(int *)(fetchNodeListFirst + 8);
            listNode = fetchNodeListFirst;
            while (listNextNode = listNext, listNextNode != 0) {
              if (*(int *)(listNode + 0x38) == *(int *)(scheduler[1] + 0x33c)) {
                arena = *(undefined4 *)(*scheduler + 0x378);
                nodeAlloc = (undefined4 *)Arena__alloc(arena,0x24);
                *nodeAlloc = arena;
                nodeAlloc[7] = 0x1010101;
                nodeAlloc[1] = curNode;
                nodeAlloc[3] = 2;
                nodeAlloc[4] = 1;
                nodeAlloc[5] = 0;
                nodeAlloc[6] = 0;
                nodeAlloc[8] = 0;
                nodeAlloc[2] = listNode;
                getDependencyLatencyResult = ((int (*)())Scheduler__getDependencyLatency)(scheduler,curInst,*(undefined4 *)(listNode + 0x38),0,0,2);
                nodeAlloc[4] = getDependencyLatencyResult;
                curSuccEdges = *(uint **)(curNode + 0x40);
                vectorCount = curSuccEdges[1];
                if (vectorCount < *curSuccEdges) {
                  _memset(vectorCount * 4 + curSuccEdges[2],0,4);
                  edgeAppendSlot = (int *)(vectorCount * 4 + curSuccEdges[2]);
                  curSuccEdges[1] = vectorCount + 1;
                }
                else {
                  edgeAppendSlot = (int *)Vector__elementRefGrow(curSuccEdges,vectorCount);
                }
                *edgeAppendSlot = (int)(nodeAlloc + 1);
                listNodePredEdges = *(uint **)(listNode + 0x44);
                vectorCount = listNodePredEdges[1];
                if (vectorCount < *listNodePredEdges) {
                  _memset(vectorCount * 4 + listNodePredEdges[2],0,4);
                  edgeAppendSlot = (int *)(vectorCount * 4 + listNodePredEdges[2]);
                  listNodePredEdges[1] = vectorCount + 1;
                }
                else {
                  edgeAppendSlot = (int *)Vector__elementRefGrow(listNodePredEdges,vectorCount);
                }
                *edgeAppendSlot = (int)(nodeAlloc + 1);
                listNextNode = *(int *)(listNode + 8);
              }
              listNode = listNextNode;
              listNext = *(int *)(listNextNode + 8);
            }
          }
          nodeIndex = nodeIndex - 1;
          nodeByteOffset = nodeByteOffset + -4;
          visitedCount = visitedCount + 1;
          carriedSlot10Node = latestSlot10Node;
          carriedSlot11Node = latestSlot11Node;
        } while (visitedCount != lastNodeIndex + 1);
      }
      if (lastWriterSet != (uint *)0x0) {
        dotProductLimit = *lastWriterSet;
        if (dotProductLimit == 0) {
          hashBuckets = hashAlloc[3];
        }
        else {
          hashBuckets = hashAlloc[3];
          nodeIndex = 0;
          do {
            bucketPtr = *(int *)(nodeIndex * 4 + hashBuckets);
            if (bucketPtr != 0) {
              Arena__free(hashAlloc[6],bucketPtr);
              dotProductLimit = *lastWriterSet;
              hashBuckets = hashAlloc[3];
            }
            nodeIndex = nodeIndex + 1;
          } while (nodeIndex < dotProductLimit);
        }
        Arena__free(hashAlloc[6],hashBuckets);
        Arena__free(*hashAlloc,hashAlloc);
      }
    }
  }
  return;
}

/* Scheduler__buildCoScheduleGroups @ 0x16bd70 (1140 bytes) */
int Scheduler__buildCoScheduleGroups(scheduler)
  int *scheduler;
{
  undefined4 *allocation;
  uint stackCountBeforeSibling;
  int *siblingEdge;
  uint consumerPredCount;
  uint *consumerPredEdges;
  int *succEdgeSlot;
  uint *succEdges;
  int *topSlot;
  uint topIndex;
  int *pushSlot;
  uint stackCountBefore;
  uint *zeroCursor;
  uint defaultMaskWord;
  uint vectorCount;
  int pushByteOffset;
  undefined4 defaultSelectWord;
  uint groupSentinel;
  int *nodeSlot;
  int nodeScratch;
  undefined4 *siblingEdgeSlot;
  uint succEdgeCount;
  uint vectorCount2;
  int siblingNode;
  uint *groupRecord;
  uint nodeCount;
  int consumerNode;
  int node;
  uint loopIndex;
  uint loopIndex2;
  int succEdge;
  uint *allNodes;
  undefined4 arena;
  uint loopIndex3;
  /* NOTE (issue #64): groupWalkStackCapacity/groupWalkStackCount/groupWalkStackData are passed by address (&groupWalkStackCapacity) to Arena__alloc/
   * Vector__removeAt/Vector__elementRefGrow as one contiguous 3-word vector struct (capacity, count, data-ptr).
   * Ghidra split it into 3 separate scalar locals, which -O0 does NOT lay out contiguously (confirmed
   * live: real stack deltas were 0x44/0x4 bytes, not 4/4) - forced into one array so the compiler
   * can't reorder/pad between them. */
  /* frame-address audit (Dec 19): FOUR words {capacity, count, data, arena}; the callees read vector[3] as the arena (stock: the arena word is the 4th word of the object). */
  undefined4 groupWalkStackHeader[4];
#define groupWalkStackCapacity groupWalkStackHeader[0]
#define groupWalkStackCount groupWalkStackHeader[1]
#define groupWalkStackData groupWalkStackHeader[2]
#define compilerArena groupWalkStackHeader[3]
  
  compilerArena = *(undefined4 *)(*scheduler + 0x378);
  nodeCount = *(uint *)(scheduler[6] + 4);
  groupWalkStackCount = 0;
  groupWalkStackCapacity = 2;
  groupWalkStackData = Arena__alloc(compilerArena,8);
  if (0 < (int)nodeCount) {
    loopIndex = 0;
    groupRecord = (uint *)0x0;
    do {
      allNodes = (uint *)scheduler[6];
      if (loopIndex < *allNodes) {
        vectorCount = allNodes[1];
        if (vectorCount <= loopIndex) {
          _memset(vectorCount * 4 + allNodes[2],0,(loopIndex - vectorCount) * 4 + 4);
          allNodes[1] = loopIndex + 1;
        }
        nodeSlot = (int *)(loopIndex * 4 + allNodes[2]);
      }
      else {
        nodeSlot = (int *)Vector__elementRefGrow(allNodes,loopIndex);
      }
      node = *nodeSlot;
      if (((((*(int *)(node + 0x60) == 0) &&
            (nodeSlot = *(int **)(node + 0x38), nodeSlot[0x20] != 0)) &&
           (nodeScratch = RegKind__flagBit0(nodeSlot[0x26]), nodeScratch != 0)) &&
          (((nodeSlot[5] & 2U) == 0 && (nodeScratch = (**(code **)(*nodeSlot + 0x50))(nodeSlot), nodeScratch == 0))))
         && ((*(uint *)(*(int *)(node + 0x38) + 0x14) & 0x20) == 0)) {
        if (groupRecord == (uint *)0x0) {
          arena = *(undefined4 *)(*scheduler + 0x378);
          allocation = (undefined4 *)Arena__alloc(arena,0x2c);
          defaultMaskWord = laneWord00000000_001b01a8;
          defaultSelectWord = swizzleYYYY_001b0198;
          groupRecord = allocation + 1;
          *allocation = arena;
          allocation[1] = defaultMaskWord;
          allocation[6] = 0x7fffffff;
          allocation[2] = 0xffffffff;
          nodeScratch = 4;
          allocation[4] = defaultSelectWord;
          allocation[5] = 0;
          allocation[3] = 0;
          zeroCursor = groupRecord;
          do {
            zeroCursor[6] = 0;
            zeroCursor = zeroCursor + 1;
            nodeScratch = nodeScratch + -1;
          } while (nodeScratch != 0);
        }
        stackCountBefore = groupWalkStackCount;
        *(uint **)(node + 0x60) = groupRecord;
        groupRecord[4] = 1;
        *groupRecord = *(uint *)(*(int *)(node + 0x38) + 0xc);
        if (groupWalkStackCount < groupWalkStackCapacity) {
          nodeScratch = groupWalkStackCount * 4;
          _memset(nodeScratch + groupWalkStackData,0,4);
          groupWalkStackCount = stackCountBefore + 1;
          pushSlot = (int *)(nodeScratch + groupWalkStackData);
        }
        else {
          pushSlot = (int *)Vector__elementRefGrow(&groupWalkStackCapacity,groupWalkStackCount);
        }
        *pushSlot = node;
        while (groupSentinel = laneWord00000000_001b01a8, groupWalkStackCount != 0) {
          topIndex = groupWalkStackCount - 1;
          topSlot = (int *)0x0;
          if (topIndex < groupWalkStackCount) {
            topSlot = (int *)(topIndex * 4 + groupWalkStackData);
          }
          nodeScratch = *topSlot;
          Vector__removeAt(&groupWalkStackCapacity,topIndex);
          succEdges = *(uint **)(nodeScratch + 0x40);
          loopIndex2 = 0;
          vectorCount = succEdges[1];
          if (0 < (int)vectorCount) {
            while( true ) {
              if (loopIndex2 < *succEdges) {
                succEdgeCount = succEdges[1];
                if (succEdgeCount <= loopIndex2) {
                  _memset(succEdgeCount * 4 + succEdges[2],0,(loopIndex2 - succEdgeCount) * 4 + 4);
                  succEdges[1] = loopIndex2 + 1;
                }
                succEdgeSlot = (int *)(loopIndex2 * 4 + succEdges[2]);
              }
              else {
                succEdgeSlot = (int *)Vector__elementRefGrow(succEdges,loopIndex2);
              }
              succEdge = *succEdgeSlot;
              if (*(int *)(succEdge + 8) == 0) {
                consumerNode = *(int *)(succEdge + 4);
                loopIndex3 = 0;
                consumerPredEdges = *(uint **)(consumerNode + 0x44);
                consumerPredCount = consumerPredEdges[1];
                if (0 < (int)consumerPredCount) {
                  while( true ) {
                    if (loopIndex3 < *consumerPredEdges) {
                      vectorCount2 = consumerPredEdges[1];
                      if (vectorCount2 <= loopIndex3) {
                        _memset(vectorCount2 * 4 + consumerPredEdges[2],0,(loopIndex3 - vectorCount2) * 4 + 4);
                        consumerPredEdges[1] = loopIndex3 + 1;
                      }
                      siblingEdgeSlot = (undefined4 *)(loopIndex3 * 4 + consumerPredEdges[2]);
                    }
                    else {
                      siblingEdgeSlot = (undefined4 *)Vector__elementRefGrow(consumerPredEdges,loopIndex3);
                    }
                    stackCountBeforeSibling = groupWalkStackCount;
                    siblingEdge = (int *)*siblingEdgeSlot;
                    if (((siblingEdge[2] == 0) && (siblingEdge[4] == *(int *)(succEdge + 0x10))) &&
                       ((siblingEdge[5] == *(int *)(succEdge + 0x14) && (*(int *)(*siblingEdge + 0x60) == 0))))
                    {
                      *(uint **)(*siblingEdge + 0x60) = groupRecord;
                      groupRecord[4] = groupRecord[4] + 1;
                      *groupRecord = *groupRecord | *(uint *)(*(int *)(*siblingEdge + 0x38) + 0xc);
                      siblingNode = *siblingEdge;
                      if (groupWalkStackCount < groupWalkStackCapacity) {
                        pushByteOffset = groupWalkStackCount * 4;
                        _memset(pushByteOffset + groupWalkStackData,0,4);
                        groupWalkStackCount = stackCountBeforeSibling + 1;
                        pushSlot = (int *)(pushByteOffset + groupWalkStackData);
                      }
                      else {
                        pushSlot = (int *)Vector__elementRefGrow(&groupWalkStackCapacity,groupWalkStackCount);
                      }
                      *pushSlot = siblingNode;
                    }
                    loopIndex3 = loopIndex3 + 1;
                    if (consumerPredCount == loopIndex3) break;
                    consumerPredEdges = *(uint **)(consumerNode + 0x44);
                  }
                }
              }
              loopIndex2 = loopIndex2 + 1;
              if (vectorCount == loopIndex2) break;
              succEdges = *(uint **)(nodeScratch + 0x40);
            }
          }
        }
        if (groupRecord[4] == 1) {
          *(undefined4 *)(node + 0x60) = 0;
          *groupRecord = groupSentinel;
          groupRecord[4] = 0;
        }
        else {
          groupRecord = (uint *)0x0;
        }
      }
      loopIndex = loopIndex + 1;
    } while (nodeCount != loopIndex);
    if (groupRecord != (uint *)0x0) {
      Arena__free(groupRecord[-1],groupRecord + -1);
    }
  }
  return Arena__free(compilerArena,groupWalkStackData);
}

/* Scheduler__assignTempRegisters @ 0x16c1fc (1092 bytes) */
int Scheduler__assignTempRegisters(compiler)
  int *compiler;
{
  int loopIndexC;
  int loopIndexB;
  int loopIndex2;
  int *inst2;
  int allocation;
  int schedulerAllocRegEnabled2;
  int schedulerAllocRegEnabled;
  int operandRecord2;
  int operandRecord;
  int loopIndex;
  int *tableSlotPtr;
  bool moreComponents;
  uint instFlags;
  int nodeOrTable;
  int registerOrCheck;
  int countdown;
  int oldCapacity;
  int *inst;
  int *tableCursor;
  int vcall7cResult;
  int slotByteOffset;
  int tableCapacity;
  int oldTableData;
  int operandNode;
  
  inst = (int *)compiler[0xc];
  nodeOrTable = *inst;
  if (nodeOrTable == 0) {
    nodeOrTable = inst[1];
    if (nodeOrTable == 0) goto setLoopIndex2;
  }
  else if (inst[1] != 0) goto setLoopIndex2;
  if (((*(int *)(nodeOrTable + 100) == 0) && (*(int *)(nodeOrTable + 0x60) == 0)) &&
     (*(int *)(*(int *)(nodeOrTable + 0x38) + 0x98) == 1)) {
    *(undefined4 *)(*(int *)(nodeOrTable + 0x38) + 0x98) = 0;
    inst = (int *)compiler[0xc];
  }
setLoopIndex2:
  loopIndex2 = 0;
  while( true ) {
    operandNode = inst[loopIndex2];
    if ((((operandNode != 0) && (inst = *(int **)(operandNode + 0x38), inst[0x20] != 0)) &&
        ((registerOrCheck = RegKind__flagBit0(inst[0x26]), registerOrCheck != 0 &&
         (((inst[5] & 2U) == 0 && (registerOrCheck = (**(code **)(*inst + 0x50))(inst), registerOrCheck == 0))))))
       && ((inst[5] & 0x40U) != 0)) {
      registerOrCheck = inst[0x25];
      loopIndexC = 0;
      tableCursor = compiler;
      do {
        operandRecord = IRInst__getOperandRecord(inst,0);
        if (*(char *)(loopIndexC + operandRecord + 0x10) != '\x01') {
          *(int *)(tableCursor[0x4d] + registerOrCheck * 4) = operandNode;
        }
        moreComponents = loopIndexC != 3;
        tableCursor = tableCursor + 1;
        loopIndexC = loopIndexC + 1;
      } while (moreComponents);
    }
    if (4 < loopIndex2 + 1) break;
    inst = (int *)compiler[0xc];
    loopIndex2 = loopIndex2 + 1;
  }
  nodeOrTable = compiler[0xc];
  loopIndex = 0;
  do {
    registerOrCheck = loopIndex * 4;
    loopIndex = loopIndex + 1;
    nodeOrTable = *(int *)(registerOrCheck + nodeOrTable);
    if (nodeOrTable != 0) {
      inst2 = *(int **)(nodeOrTable + 0x38);
      schedulerAllocRegEnabled2 = Compiler__isOptionEnabled(*compiler,0x25);
      if (schedulerAllocRegEnabled2 == 0) {
loopSetRegisterOrCheck:
        registerOrCheck = inst2[0x20];
      }
      else {
        registerOrCheck = 0;
        if (inst2[0x20] != 0) {
          registerOrCheck = RegKind__flagBit0(inst2[0x26]);
          if ((((registerOrCheck != 0) && ((inst2[5] & 2U) == 0)) &&
              (registerOrCheck = (**(code **)(*inst2 + 0x50))(inst2), registerOrCheck == 0)) &&
             (((inst2[5] & 0x40U) == 0 && ((inst2[5] & 0x20U) == 0)))) {
            if ((*(int *)(nodeOrTable + 0x60) == 0) ||
               (registerOrCheck = *(int *)(*(int *)(nodeOrTable + 0x60) + 4), registerOrCheck < 0)) {
              vcall7cResult = (**(code **)(**(int **)(*compiler + 0x30c) + 0x7c))
                                 (*(int **)(*compiler + 0x30c),inst2);
              registerOrCheck = swizzleYYYY_001b0194;
              if (vcall7cResult != 0) {
                if (*(int **)(nodeOrTable + 0x60) == (int *)0x0) {
                  registerOrCheck = inst2[3];
                }
                else {
                  registerOrCheck = **(int **)(nodeOrTable + 0x60);
                }
              }
              registerOrCheck = ((int (*)())Scheduler__findFreeTempRegister)(compiler,inst2[0x26],registerOrCheck);
              if (registerOrCheck < 0) {
                registerOrCheck = compiler[0x52];
                tableCapacity = compiler[0x53];
                compiler[0x52] = registerOrCheck + 1;
                if (tableCapacity < registerOrCheck + 1) {
                  tableCursor = compiler;
                  do {
                    oldTableData = tableCursor[0x4d];
                    allocation = Arena__alloc(*(undefined4 *)(*compiler + 0x378),tableCapacity << 3);
                    oldCapacity = compiler[0x53];
                    tableCursor[0x4d] = allocation;
                    tableCursor = tableCursor + 1;
                    _memcpy(allocation,oldTableData,oldCapacity << 2);
                    Arena__free(*(undefined4 *)(*compiler + 0x378),oldTableData);
                  } while (tableCursor != compiler + 4);
                  compiler[0x53] = tableCapacity << 1;
                }
                slotByteOffset = registerOrCheck * 4;
                countdown = 4;
                tableCursor = compiler;
                do {
                  tableSlotPtr = tableCursor + 0x4d;
                  tableCursor = tableCursor + 1;
                  *(undefined4 *)(slotByteOffset + *tableSlotPtr) = 0;
                  countdown = countdown + -1;
                } while (countdown != 0);
              }
              else {
                slotByteOffset = registerOrCheck << 2;
              }
              loopIndexB = 0;
              tableCursor = compiler;
              do {
                operandRecord2 = IRInst__getOperandRecord(inst2,0);
                if (*(char *)(loopIndexB + operandRecord2 + 0x10) != '\x01') {
                  *(int *)(tableCursor[0x4d] + slotByteOffset) = nodeOrTable;
                }
                moreComponents = loopIndexB != 3;
                tableCursor = tableCursor + 1;
                loopIndexB = loopIndexB + 1;
              } while (moreComponents);
              if (*(int *)(nodeOrTable + 0x60) != 0) {
                *(int *)(*(int *)(nodeOrTable + 0x60) + 4) = registerOrCheck;
              }
            }
            else {
              loopIndexC = 0;
              tableCursor = compiler;
              do {
                operandRecord = IRInst__getOperandRecord(inst2,0);
                if (*(char *)(loopIndexC + operandRecord + 0x10) != '\x01') {
                  *(int *)(tableCursor[0x4d] + registerOrCheck * 4) = nodeOrTable;
                }
                moreComponents = loopIndexC != 3;
                tableCursor = tableCursor + 1;
                loopIndexC = loopIndexC + 1;
              } while (moreComponents);
            }
            inst2[0x25] = registerOrCheck;
            inst2[5] = inst2[5] | 0x40;
            goto checkLoopIndex;
          }
          goto loopSetRegisterOrCheck;
        }
      }
      if (((registerOrCheck != 0) && (nodeOrTable = RegKind__flagBit0(inst2[0x26]), nodeOrTable != 0)) &&
         (((inst2[5] & 2U) == 0 && (nodeOrTable = (**(code **)(*inst2 + 0x50))(inst2), nodeOrTable == 0)))) {
        instFlags = inst2[5];
        if ((instFlags & 0x20) == 0) {
          schedulerAllocRegEnabled = Compiler__isOptionEnabled(*compiler,0x25);
          if (schedulerAllocRegEnabled != 0) goto checkLoopIndex;
          instFlags = inst2[5];
        }
        if ((instFlags & 0x40) == 0) {
          nodeOrTable = *(int *)(*compiler + 0x3c4) + 1;
          *(int *)(*compiler + 0x3c4) = nodeOrTable;
          inst2[0x25] = nodeOrTable;
        }
      }
    }
checkLoopIndex:
    if (4 < loopIndex) {
      return;
    }
    nodeOrTable = compiler[0xc];
  } while( true );
}

/* Scheduler__commitBundle @ 0x16c640 (816 bytes) */
int Scheduler__commitBundle(scheduler)
  undefined4 *scheduler;
{
  int listNodeInst;
  int listNode;
  bool moreSlots;
  uint vectorCount;
  undefined4 *predEdgeSlot;
  int bundleRecord;
  int insertAfter;
  int slotIndex;
  uint predEdgeCount;
  int slotNode;
  uint loopIndex;
  int lastCommitted;
  uint *predEdges;
  int *predEdge;
  
  slotIndex = 0;
  ((int (*)())Scheduler__assignTempRegisters)(scheduler);
  bundleRecord = scheduler[0xc];
  lastCommitted = 0;
  insertAfter = *(int *)(*(int *)(scheduler[4] + 0xcc) + 4);
  do {
    slotNode = *(int *)(slotIndex * 4 + bundleRecord);
    if (slotNode != 0) {
      lastCommitted = *(int *)(slotNode + 0x38);
      loopIndex = 0;
      Block__appendInst(scheduler[4],lastCommitted);
      ((int (*)())Inst__rewriteSourceSelects_00165788)(lastCommitted,*scheduler);
      *(uint *)(lastCommitted + 0x14) = *(uint *)(lastCommitted + 0x14) | 4;
      predEdges = *(uint **)(slotNode + 0x44);
      predEdgeCount = predEdges[1];
      if (0 < (int)predEdgeCount) {
        while( true ) {
          if (loopIndex < *predEdges) {
            vectorCount = predEdges[1];
            if (vectorCount <= loopIndex) {
              _memset(vectorCount * 4 + predEdges[2],0,(loopIndex - vectorCount) * 4 + 4);
              predEdges[1] = loopIndex + 1;
            }
            predEdgeSlot = (undefined4 *)(loopIndex * 4 + predEdges[2]);
          }
          else {
            predEdgeSlot = (undefined4 *)Vector__elementRefGrow(predEdges,loopIndex);
          }
          loopIndex = loopIndex + 1;
          predEdge = (int *)*predEdgeSlot;
          if (((predEdge[2] == 0) &&
              (bundleRecord = (**(code **)(**(int **)(*predEdge + 0x38) + 0x5c))(*(int **)(*predEdge + 0x38))
              , bundleRecord != 0)) && (*(int *)(*(int *)(*predEdge + 0x38) + 0x158) == 0)) {
            Block__insertInstAfter(scheduler[4],insertAfter,*(int *)(*predEdge + 0x38));
            *(uint *)(*(int *)(*predEdge + 0x38) + 0x14) =
                 *(uint *)(*(int *)(*predEdge + 0x38) + 0x14) | 4;
            insertAfter = *(int *)(*predEdge + 0x38);
          }
          if (predEdgeCount == loopIndex) break;
          predEdges = *(uint **)(slotNode + 0x44);
        }
      }
      bundleRecord = scheduler[0xc];
    }
    moreSlots = slotIndex != 4;
    slotIndex = slotIndex + 1;
  } while (moreSlots);
  listNode = *(int *)(bundleRecord + 0x1c);
  for (bundleRecord = *(int *)(*(int *)(bundleRecord + 0x1c) + 8); bundleRecord != 0; bundleRecord = *(int *)(bundleRecord + 8)) {
    listNodeInst = *(int *)(listNode + 0x38);
    if ((*(int *)(listNodeInst + 0x98) == 0x45) || (*(int *)(listNodeInst + 0x98) == 0x44)) {
      Block__insertInstAfter(scheduler[4],insertAfter,listNodeInst);
      *(uint *)(listNodeInst + 0x14) = *(uint *)(listNodeInst + 0x14) | 4;
      insertAfter = listNodeInst;
      if (lastCommitted == 0) {
        lastCommitted = listNodeInst;
      }
    }
    else {
      loopIndex = 0;
      Block__appendInst(scheduler[4],listNodeInst);
      ((int (*)())Inst__rewriteSourceSelects_00165788)(listNodeInst,*scheduler);
      *(uint *)(listNodeInst + 0x14) = *(uint *)(listNodeInst + 0x14) | 4;
      predEdges = *(uint **)(listNode + 0x44);
      predEdgeCount = predEdges[1];
      lastCommitted = listNodeInst;
      if (0 < (int)predEdgeCount) {
        while( true ) {
          if (loopIndex < *predEdges) {
            vectorCount = predEdges[1];
            if (vectorCount <= loopIndex) {
              _memset(vectorCount * 4 + predEdges[2],0,(loopIndex - vectorCount) * 4 + 4);
              predEdges[1] = loopIndex + 1;
            }
            predEdgeSlot = (undefined4 *)(loopIndex * 4 + predEdges[2]);
          }
          else {
            predEdgeSlot = (undefined4 *)Vector__elementRefGrow(predEdges,loopIndex);
          }
          loopIndex = loopIndex + 1;
          predEdge = (int *)*predEdgeSlot;
          if (((predEdge[2] == 0) &&
              (lastCommitted = (**(code **)(**(int **)(*predEdge + 0x38) + 0x5c))
                                  (*(int **)(*predEdge + 0x38)), lastCommitted != 0)) &&
             (*(int *)(*(int *)(*predEdge + 0x38) + 0x158) == 0)) {
            Block__insertInstAfter(scheduler[4],insertAfter,*(int *)(*predEdge + 0x38));
            *(uint *)(*(int *)(*predEdge + 0x38) + 0x14) =
                 *(uint *)(*(int *)(*predEdge + 0x38) + 0x14) | 4;
            insertAfter = *(int *)(*predEdge + 0x38);
          }
          lastCommitted = listNodeInst;
          if (predEdgeCount == loopIndex) break;
          predEdges = *(uint **)(listNode + 0x44);
        }
      }
    }
    listNode = bundleRecord;
  }
  if (lastCommitted != 0) {
    *(uint *)(lastCommitted + 0x14) = *(uint *)(lastCommitted + 0x14) & 0xfffffffb;
  }
  return lastCommitted;
}

