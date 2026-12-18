#include "decls.h"

/* _gleRTCBuildABranch_c5274 @ 0xc5274 (12 bytes) */
int _gleRTCBuildABranch_c5274(branchInstruction, branchWordOffset)
  uint branchInstruction;
  uint branchWordOffset;
{
  return (branchWordOffset & 0x3fff) << 2 | branchInstruction & 0xffff0003;
}

/* _gleRTCAddAChunk_c5280 @ 0xc5280 (48 bytes) */
int _gleRTCAddAChunk_c5280(srcCursor, dstCursor)
  int *srcCursor;
  int *dstCursor;
{
  int word;
  int copiedWords;
  
  copiedWords = 0;
  word = *srcCursor;
  while (word != 0) {
    *dstCursor = word;
    copiedWords = copiedWords + 1;
    srcCursor = srcCursor + 1;
    dstCursor = dstCursor + 1;
    word = *srcCursor;
  }
  return copiedWords;
}

/* _gleSetNormalFunc @ 0xc52b0 (96 bytes) */
int _gleSetNormalFunc(glContext, forwardedArg2, forwardedArg3)
  int glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code *)(*_gleBuildNormalTransformFunc)(glContext,forwardedArg2,forwardedArg3);
  *(code **)(glContext + 0x5068) = UNRECOVERED_JUMPTABLE;
                    
                    
  return (int)(*UNRECOVERED_JUMPTABLE)(glContext,forwardedArg2,forwardedArg3);
}

/* _gleTransformNormalBlend @ 0xc5310 (468 bytes) */
void _gleTransformNormalBlend(int glContext,uint vertexArrayThenCursor,int vertexCount,double forwardedFloatArg1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  byte blendUnitCount;
  float matrix00;
  float matrix01;
  float matrix10;
  float matrix11;
  float matrix12;
  float matrix20;
  float matrix21;
  float matrix22;
  float normalY;
  float normalZ;
  float blendWeight;
  int vertexBytes;
  undefined *vectorNormalize;
  int blendMatrixCursor;
  int loopIndex;
  uint vertexCursor;
  uint verticesLeft;
  float normalX;
  
  vertexBytes = vertexCount * 0x100;
  blendUnitCount = *(byte *)(glContext + 0x4660);
  if (vertexArrayThenCursor < vertexArrayThenCursor + vertexBytes) {
    verticesLeft = ((vertexArrayThenCursor + vertexBytes) - vertexArrayThenCursor) + 0xff >> 8;
    vertexCursor = vertexArrayThenCursor;
    do {
      *(undefined4 *)(vertexCursor + 0xf0) = 0;
      *(undefined4 *)(vertexCursor + 0xf4) = 0;
      *(undefined4 *)(vertexCursor + 0xf8) = 0;
      vertexCursor = vertexCursor + 0x100;
      verticesLeft = verticesLeft - 1;
    } while (verticesLeft != 0);
  }
  loopIndex = 0;
  if (blendUnitCount != 0) {
    blendMatrixCursor = glContext;
    do {
      matrix00 = *(float *)(blendMatrixCursor + 0x22c0);
      matrix01 = *(float *)(blendMatrixCursor + 0x22c4);
      forwardedFloatArg1 = (double)*(float *)(blendMatrixCursor + 0x22c8);
      matrix10 = *(float *)(blendMatrixCursor + 0x22d0);
      matrix11 = *(float *)(blendMatrixCursor + 0x22d4);
      matrix12 = *(float *)(blendMatrixCursor + 0x22d8);
      matrix20 = *(float *)(blendMatrixCursor + 0x22e0);
      matrix21 = *(float *)(blendMatrixCursor + 0x22e4);
      matrix22 = *(float *)(blendMatrixCursor + 0x22e8);
      if (vertexArrayThenCursor < vertexArrayThenCursor + vertexBytes) {
        verticesLeft = ((vertexArrayThenCursor + vertexBytes) - vertexArrayThenCursor) + 0xff >> 8;
        vertexCursor = vertexArrayThenCursor;
        do {
          normalY = *(float *)(vertexCursor + 0x44);
          normalX = (double)*(float *)(vertexCursor + 0x40);
          normalZ = *(float *)(vertexCursor + 0x48);
          blendWeight = *(float *)(loopIndex * 4 + vertexCursor + 0x60);
          *(float *)(vertexCursor + 0xf0) =
               blendWeight * (normalZ * matrix20 + (normalX * matrix00 + (normalY * matrix10))
                        ) + *(float *)(vertexCursor + 0xf0);
          *(float *)(vertexCursor + 0xf8) =
               blendWeight * (normalZ * matrix22 + GH_FMADDS((float)((double)normalX),(float)(forwardedFloatArg1),(float)((double)(normalY * matrix12)))) +
               *(float *)(vertexCursor + 0xf8);
          *(float *)(vertexCursor + 0xf4) =
               blendWeight * (normalZ * matrix21 + (normalX * matrix01 + (normalY * matrix11))
                        ) + *(float *)(vertexCursor + 0xf4);
          vertexCursor = vertexCursor + 0x100;
          verticesLeft = verticesLeft - 1;
        } while (verticesLeft != 0);
      }
      loopIndex = loopIndex + 1;
      blendMatrixCursor = blendMatrixCursor + 0x40;
    } while (loopIndex < (int)(uint)blendUnitCount);
  }
  vectorNormalize = PTR__gleVectorNormalize_00112064;
  verticesLeft = vertexArrayThenCursor + vertexBytes;
  if (*(char *)(glContext + 0x280d) == '\0') {
    if (vertexArrayThenCursor < verticesLeft) {
      verticesLeft = (verticesLeft - vertexArrayThenCursor) + 0xff >> 8;
      do {
        *(undefined4 *)(vertexArrayThenCursor + 0x40) = *(undefined4 *)(vertexArrayThenCursor + 0xf0);
        *(undefined4 *)(vertexArrayThenCursor + 0x44) = *(undefined4 *)(vertexArrayThenCursor + 0xf4);
        *(undefined4 *)(vertexArrayThenCursor + 0x48) = *(undefined4 *)(vertexArrayThenCursor + 0xf8);
        vertexArrayThenCursor = vertexArrayThenCursor + 0x100;
        verticesLeft = verticesLeft - 1;
      } while (verticesLeft != 0);
    }
  }
  else {
    for (; vertexArrayThenCursor < verticesLeft; vertexArrayThenCursor = vertexArrayThenCursor + 0x100) {
      forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,double))vectorNormalize)(glContext, vertexArrayThenCursor + 0xf0, vertexArrayThenCursor + 0x40, forwardedFloatArg1);
    }
  }
  return;
}

/* _gleBuildNormalTransformFuncAV_body @ 0xc54e8 (852 bytes) */
int _gleBuildNormalTransformFuncAV_body(glContext)
  int glContext;
{
  uint matrixIdentifier;
  int funcCacheElem;
  int chunkWordCount2;
  int chunkWordCount3;
  undefined *pushInstructionsFuncSlotThenCodeChunk;
  undefined4 loopBackBranchInstruction;
  undefined4 *codeCursorAfterMatrixLoad;
  uint normalizeEnabled;
  undefined4 *codeWriteCursor;
  int matrixClassKeyThenChunkWordCountThenInstructionCount;
  undefined4 *loopBackBranchSlot;
  int *funcCacheListHead;
  int *funcCacheCursorThenResultFunc;
  
  funcCacheCursorThenResultFunc = (int *)PTR__gleTransformNormalBlend_00110a04;
  if (*(char *)(glContext + 0x4661) == '\0') {
    matrixIdentifier = (**(code **)PTR__gleGenerateMatrixIdentifier_00112060)(glContext,glContext + 0x22c0);
    *(uint *)(glContext + 0x509c) = matrixIdentifier;
    normalizeEnabled = (uint)*(byte *)(glContext + 0x280d);
    if ((matrixIdentifier & 0x3cccf000) == 0x3cccf000) {
      matrixClassKeyThenChunkWordCountThenInstructionCount = 0x3fcff3ff;
      if ((matrixIdentifier & 0xfcfcfc00) == 0xbcecf800) {
        matrixClassKeyThenChunkWordCountThenInstructionCount = -0x40100401;
      }
    }
    else {
      matrixClassKeyThenChunkWordCountThenInstructionCount = 0x30303ff;
    }
    funcCacheListHead = *(int **)(glContext + 0x50a0);
    funcCacheCursorThenResultFunc = funcCacheListHead;
    do {
      if (matrixClassKeyThenChunkWordCountThenInstructionCount == funcCacheCursorThenResultFunc[2] && normalizeEnabled == funcCacheCursorThenResultFunc[3]) {
        if (funcCacheCursorThenResultFunc != funcCacheListHead) {
          _gleMoveFuncCacheElem(funcCacheListHead,funcCacheCursorThenResultFunc);
          *(int **)(glContext + 0x50a0) = funcCacheCursorThenResultFunc;
        }
        return funcCacheCursorThenResultFunc + 8;
      }
      funcCacheCursorThenResultFunc = (int *)*funcCacheCursorThenResultFunc;
    } while (funcCacheCursorThenResultFunc != funcCacheListHead);
    funcCacheElem = _gleCreateFuncCacheElem(funcCacheCursorThenResultFunc,0x78);
    funcCacheCursorThenResultFunc = (int *)PTR__gleRTCNoop_00112058;
    if (funcCacheElem != 0) {
      *(int *)(funcCacheElem + 8) = matrixClassKeyThenChunkWordCountThenInstructionCount;
      *(uint *)(funcCacheElem + 0xc) = normalizeEnabled;
      if (*(short *)(glContext + 0x50a6) == *(short *)(glContext + 0x50a4)) {
        _gleDeleteFuncCacheElem(*(undefined4 *)(funcCacheElem + 4));
      }
      else {
        *(short *)(glContext + 0x50a6) = *(short *)(glContext + 0x50a6) + 1;
      }
      codeWriteCursor = (undefined4 *)(funcCacheElem + 0x20);
      if ((normalizeEnabled != 0) || (matrixClassKeyThenChunkWordCountThenInstructionCount != -0x40100401)) {
        chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c5280)(&_glePrologAVRTC_10f4e8,codeWriteCursor);
        codeCursorAfterMatrixLoad = codeWriteCursor + chunkWordCount2;
        if (matrixClassKeyThenChunkWordCountThenInstructionCount != -0x40100401) {
          chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleLoadMatrixPtrRTC_10f4cc,codeCursorAfterMatrixLoad);
          chunkWordCount3 = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleLoadMatrixVectorsRTC_10f540,codeCursorAfterMatrixLoad + chunkWordCount2);
          codeCursorAfterMatrixLoad = codeCursorAfterMatrixLoad + chunkWordCount2 + chunkWordCount3;
        }
        if (matrixClassKeyThenChunkWordCountThenInstructionCount == 0x30303ff) {
          matrixClassKeyThenChunkWordCountThenInstructionCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleLoadVectorsRTC_10f5c4,codeCursorAfterMatrixLoad);
          codeWriteCursor = codeCursorAfterMatrixLoad + matrixClassKeyThenChunkWordCountThenInstructionCount;
          pushInstructionsFuncSlotThenCodeChunk = &_gleFullMatrixMultRTC_10f564;
        }
        else if (matrixClassKeyThenChunkWordCountThenInstructionCount == 0x3fcff3ff) {
          matrixClassKeyThenChunkWordCountThenInstructionCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleDiagMatrixSetupRTC_10f598,codeCursorAfterMatrixLoad);
          codeCursorAfterMatrixLoad = codeCursorAfterMatrixLoad + matrixClassKeyThenChunkWordCountThenInstructionCount;
          matrixClassKeyThenChunkWordCountThenInstructionCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleLoadVectorsRTC_10f5c4,codeCursorAfterMatrixLoad);
          codeWriteCursor = codeCursorAfterMatrixLoad + matrixClassKeyThenChunkWordCountThenInstructionCount;
          pushInstructionsFuncSlotThenCodeChunk = &_gleDiagMatrixMultRTC_10f5ac;
        }
        else {
          matrixClassKeyThenChunkWordCountThenInstructionCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleLoadVectorsRTC_10f5c4,codeCursorAfterMatrixLoad);
          codeWriteCursor = codeCursorAfterMatrixLoad + matrixClassKeyThenChunkWordCountThenInstructionCount;
          pushInstructionsFuncSlotThenCodeChunk = &_gleIdentityMatrixMultRTC_10f5b8;
        }
        matrixClassKeyThenChunkWordCountThenInstructionCount = ((int (*)())_gleRTCAddAChunk_c5280)(pushInstructionsFuncSlotThenCodeChunk,codeWriteCursor);
        codeWriteCursor = codeWriteCursor + matrixClassKeyThenChunkWordCountThenInstructionCount;
        if (normalizeEnabled != 0) {
          matrixClassKeyThenChunkWordCountThenInstructionCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleNormalizeAVRTC,codeWriteCursor);
          codeWriteCursor = codeWriteCursor + matrixClassKeyThenChunkWordCountThenInstructionCount;
        }
        matrixClassKeyThenChunkWordCountThenInstructionCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleStoreVectorsRTC_10f5d0,codeWriteCursor);
        codeWriteCursor = codeWriteCursor + matrixClassKeyThenChunkWordCountThenInstructionCount;
        matrixClassKeyThenChunkWordCountThenInstructionCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleEpilogAVRTC_10f534,codeWriteCursor);
        loopBackBranchSlot = codeWriteCursor + -1;
        codeWriteCursor = codeWriteCursor + matrixClassKeyThenChunkWordCountThenInstructionCount;
        loopBackBranchInstruction = ((int (*)())_gleRTCBuildABranch_c5274)(*loopBackBranchSlot,(int)codeCursorAfterMatrixLoad - (int)loopBackBranchSlot >> 2);
        *loopBackBranchSlot = loopBackBranchInstruction;
      }
      matrixClassKeyThenChunkWordCountThenInstructionCount = (int)codeWriteCursor + (-0x1c - funcCacheElem) >> 2;
      *codeWriteCursor = 0x4e800020;
      if (0x78 < matrixClassKeyThenChunkWordCountThenInstructionCount) {
                    
        _exit(1);
      }
      funcCacheElem = _gleShrinkFuncCacheElem(funcCacheElem,matrixClassKeyThenChunkWordCountThenInstructionCount);
      pushInstructionsFuncSlotThenCodeChunk = PTR__glePushInstructions_00112054;
      *(int *)(glContext + 0x50a0) = funcCacheElem;
      (**(code **)pushInstructionsFuncSlotThenCodeChunk)(matrixClassKeyThenChunkWordCountThenInstructionCount,(int *)(funcCacheElem + 0x20));
      funcCacheCursorThenResultFunc = (int *)(funcCacheElem + 0x20);
    }
  }
  return funcCacheCursorThenResultFunc;
}

/* _gleBuildNormalTransformFuncNO_body @ 0xc5840 (1424 bytes) */
int _gleBuildNormalTransformFuncNO_body(glContext)
  int glContext;
{
  bool normalizeDisabled;
  bool needsMatrixLoadChunk;
  uint instructionWordThenStoreOffset;
  uint matrixIdThenSpillOffsetThenKeyCopyThenBranchWord;
  int funcCacheElem;
  undefined *pushInstructionsFunc;
  undefined *codeChunk;
  uint maskShiftCounterThenKeyMask;
  uint componentIndexThenRegisterField;
  uint componentIndex;
  int elementRegisterThenCodeWordCount;
  int remaining;
  int chunkWordCount;
  uint componentKeyMask;
  int *funcCacheHead;
  int *funcCacheElemThenElementRegisterCursor;
  uint matrixKey;
  uint *branchPatchWordPtr;
  uint normalizeFlagThenLoopIndexThenOffsetThenRegisterField;
  uint *codeWritePtr;
  uint *codeCursor;
  int remaining2;
  int elementRegisters [13];
  
  if (*(char *)(glContext + 0x4661) != '\0') {
    return (int *)PTR__gleTransformNormalBlend_00110a04;
  }
  matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = (**(code **)PTR__gleGenerateMatrixIdentifier_00112060)(glContext,glContext + 0x22c0);
  funcCacheHead = *(int **)(glContext + 0x50a0);
  normalizeFlagThenLoopIndexThenOffsetThenRegisterField = (uint)*(byte *)(glContext + 0x280d);
  *(uint *)(glContext + 0x509c) = matrixIdThenSpillOffsetThenKeyCopyThenBranchWord;
  matrixKey = matrixIdThenSpillOffsetThenKeyCopyThenBranchWord | 0x30303ff;
  funcCacheElemThenElementRegisterCursor = funcCacheHead;
  do {
    if (matrixKey == funcCacheElemThenElementRegisterCursor[2] && normalizeFlagThenLoopIndexThenOffsetThenRegisterField == funcCacheElemThenElementRegisterCursor[3]) {
      if (funcCacheElemThenElementRegisterCursor != funcCacheHead) {
        _gleMoveFuncCacheElem(funcCacheHead,funcCacheElemThenElementRegisterCursor);
        *(int **)(glContext + 0x50a0) = funcCacheElemThenElementRegisterCursor;
      }
      return funcCacheElemThenElementRegisterCursor + 8;
    }
    funcCacheElemThenElementRegisterCursor = (int *)*funcCacheElemThenElementRegisterCursor;
  } while (funcCacheElemThenElementRegisterCursor != funcCacheHead);
  funcCacheElem = _gleCreateFuncCacheElem(funcCacheElemThenElementRegisterCursor,0x50);
  if (funcCacheElem == 0) {
    return (int *)PTR__gleRTCNoop_00112058;
  }
  *(uint *)(funcCacheElem + 8) = matrixKey;
  *(uint *)(funcCacheElem + 0xc) = normalizeFlagThenLoopIndexThenOffsetThenRegisterField;
  if (*(short *)(glContext + 0x50a6) == *(short *)(glContext + 0x50a4)) {
    _gleDeleteFuncCacheElem(*(undefined4 *)(funcCacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x50a6) = *(short *)(glContext + 0x50a6) + 1;
  }
  normalizeDisabled = normalizeFlagThenLoopIndexThenOffsetThenRegisterField == 0;
  codeWritePtr = (uint *)(funcCacheElem + 0x20);
  if (normalizeDisabled) {
    if ((matrixIdThenSpillOffsetThenKeyCopyThenBranchWord & 0xfcfcfc00) == 0xbcecf800) goto finishCodeBlock;
    elementRegisterThenCodeWordCount = 6;
  }
  else {
    elementRegisterThenCodeWordCount = 10;
  }
  if ((normalizeDisabled) || (matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = 0xfffffff8, (*(uint *)PTR__gle_processor_0011204c & 1) != 0)) {
    matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = 0;
  }
  needsMatrixLoadChunk = false;
  remaining2 = 0xb;
  normalizeFlagThenLoopIndexThenOffsetThenRegisterField = 0;
  funcCacheElemThenElementRegisterCursor = elementRegisters;
  do {
    if ((matrixKey << ((normalizeFlagThenLoopIndexThenOffsetThenRegisterField & 0x1f) << 1) & 0xc0000000) == 0) {
      *funcCacheElemThenElementRegisterCursor = elementRegisterThenCodeWordCount;
      needsMatrixLoadChunk = true;
      if (0xd < elementRegisterThenCodeWordCount) {
        matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = matrixIdThenSpillOffsetThenKeyCopyThenBranchWord - 8;
        *codeWritePtr = elementRegisterThenCodeWordCount << 0x15 | matrixIdThenSpillOffsetThenKeyCopyThenBranchWord & 0xffff | 0xd8010000;
        codeWritePtr = codeWritePtr + 1;
      }
      elementRegisterThenCodeWordCount = elementRegisterThenCodeWordCount + 1;
    }
    normalizeFlagThenLoopIndexThenOffsetThenRegisterField = normalizeFlagThenLoopIndexThenOffsetThenRegisterField + 1;
    funcCacheElemThenElementRegisterCursor = funcCacheElemThenElementRegisterCursor + 1;
    remaining2 = remaining2 + -1;
  } while (remaining2 != 0);
  if (needsMatrixLoadChunk) {
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleLoadMatrixPtrRTC_10f4cc,codeWritePtr);
    codeWritePtr = codeWritePtr + chunkWordCount;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleLoadCounterRTC_10f4e0,codeWritePtr);
  codeCursor = codeWritePtr + chunkWordCount;
  normalizeFlagThenLoopIndexThenOffsetThenRegisterField = 0;
  matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = 0;
  remaining = 0xb;
  do {
    if ((matrixKey << (matrixIdThenSpillOffsetThenKeyCopyThenBranchWord & 0x3f) & 0xc0000000) == 0) {
      *codeCursor = *(int *)((int)elementRegisters + normalizeFlagThenLoopIndexThenOffsetThenRegisterField) << 0x15 | normalizeFlagThenLoopIndexThenOffsetThenRegisterField & 0xffff | 0xc0060000;
      codeCursor = codeCursor + 1;
    }
    matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = matrixIdThenSpillOffsetThenKeyCopyThenBranchWord + 2;
    normalizeFlagThenLoopIndexThenOffsetThenRegisterField = normalizeFlagThenLoopIndexThenOffsetThenRegisterField + 4;
    remaining = remaining + -1;
  } while (remaining != 0);
  remaining = 3;
  matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = 0;
  componentIndexThenRegisterField = 2;
  normalizeFlagThenLoopIndexThenOffsetThenRegisterField = 0xa00000;
  do {
    if ((matrixKey << ((componentIndexThenRegisterField & 0x1f) << 1) & 0xc0c0c0c0) == 0xc0c0c0c0) {
      if (matrixIdThenSpillOffsetThenKeyCopyThenBranchWord == 0) {
        instructionWordThenStoreOffset = normalizeFlagThenLoopIndexThenOffsetThenRegisterField | 0xc0030020;
        matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = componentIndexThenRegisterField;
      }
      else {
        instructionWordThenStoreOffset = normalizeFlagThenLoopIndexThenOffsetThenRegisterField | (matrixIdThenSpillOffsetThenKeyCopyThenBranchWord + 3) * 0x800 | 0xfc000090;
      }
      *codeCursor = instructionWordThenStoreOffset;
      codeCursor = codeCursor + 1;
    }
    componentIndexThenRegisterField = componentIndexThenRegisterField - 1;
    normalizeFlagThenLoopIndexThenOffsetThenRegisterField = normalizeFlagThenLoopIndexThenOffsetThenRegisterField - 0x200000;
    remaining = remaining + -1;
  } while (remaining != 0);
  if (!normalizeDisabled) {
    if ((*(uint *)PTR__gle_processor_0011204c & 1) == 0) {
      codeChunk = &_gleNormalizeInitNORTC;
    }
    else {
      codeChunk = &_gleNormalizeInitGRRTC;
    }
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c5280)(codeChunk,codeCursor);
    codeCursor = codeCursor + chunkWordCount;
  }
  remaining = 3;
  componentIndex = 2;
  instructionWordThenStoreOffset = 0x48;
  normalizeFlagThenLoopIndexThenOffsetThenRegisterField = 0x48;
  componentIndexThenRegisterField = 0xa00000;
  maskShiftCounterThenKeyMask = 0x14;
  matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = matrixKey;
  codeWritePtr = codeCursor;
  do {
    componentKeyMask = 0xc0c0c0c0 >> ((componentIndex & 0x1f) << 1);
    if (!normalizeDisabled) {
      componentKeyMask = componentKeyMask | 0xff000000U >> ((componentIndex & 7) << 3);
    }
    if (((matrixIdThenSpillOffsetThenKeyCopyThenBranchWord & componentKeyMask) == (componentKeyMask & ~(0x40000000 >> (maskShiftCounterThenKeyMask & 0x3f)))) &&
       (matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = matrixIdThenSpillOffsetThenKeyCopyThenBranchWord | componentKeyMask, !normalizeDisabled)) {
      *codeWritePtr = componentIndexThenRegisterField | normalizeFlagThenLoopIndexThenOffsetThenRegisterField & 0xffff | 0xc0040000;
      codeWritePtr = codeWritePtr + 1;
    }
    componentKeyMask = 0xff000000 >> ((componentIndex & 7) << 3);
    if ((matrixIdThenSpillOffsetThenKeyCopyThenBranchWord & componentKeyMask) != componentKeyMask) {
      *codeWritePtr = componentIndex << 0x15 | instructionWordThenStoreOffset & 0xffff | 0xc0040000;
      codeWritePtr = codeWritePtr + 1;
    }
    componentIndex = componentIndex - 1;
    maskShiftCounterThenKeyMask = maskShiftCounterThenKeyMask - 10;
    componentIndexThenRegisterField = componentIndexThenRegisterField - 0x200000;
    normalizeFlagThenLoopIndexThenOffsetThenRegisterField = normalizeFlagThenLoopIndexThenOffsetThenRegisterField - 4;
    instructionWordThenStoreOffset = instructionWordThenStoreOffset - 4;
    remaining = remaining + -1;
  } while (remaining != 0);
  codeWritePtr = (uint *)_gleEmitTransformInstructions(codeWritePtr,matrixIdThenSpillOffsetThenKeyCopyThenBranchWord,elementRegisters,0,3,0);
  if (!normalizeDisabled) {
    if ((*(uint *)PTR__gle_processor_0011204c & 1) == 0) {
      codeChunk = &_gleNormalizeNORTC;
    }
    else {
      codeChunk = &_gleNormalizeGRRTC;
    }
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c5280)(codeChunk,codeWritePtr);
    codeWritePtr = codeWritePtr + chunkWordCount;
  }
  remaining = 3;
  componentIndexThenRegisterField = 2;
  normalizeFlagThenLoopIndexThenOffsetThenRegisterField = 0x48;
  instructionWordThenStoreOffset = 0xa00000;
  matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = 0x14;
  do {
    maskShiftCounterThenKeyMask = 0xc0c0c0c0 >> ((componentIndexThenRegisterField & 0x1f) << 1);
    if ((!normalizeDisabled) || ((matrixKey & maskShiftCounterThenKeyMask) != (maskShiftCounterThenKeyMask & ~(0x40000000 >> (matrixIdThenSpillOffsetThenKeyCopyThenBranchWord & 0x3f))))) {
      *codeWritePtr = instructionWordThenStoreOffset | normalizeFlagThenLoopIndexThenOffsetThenRegisterField & 0xffff | 0xd0040000;
      codeWritePtr = codeWritePtr + 1;
    }
    componentIndexThenRegisterField = componentIndexThenRegisterField - 1;
    matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = matrixIdThenSpillOffsetThenKeyCopyThenBranchWord - 10;
    instructionWordThenStoreOffset = instructionWordThenStoreOffset - 0x200000;
    normalizeFlagThenLoopIndexThenOffsetThenRegisterField = normalizeFlagThenLoopIndexThenOffsetThenRegisterField - 4;
    remaining = remaining + -1;
  } while (remaining != 0);
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c5280)(&_gleEndLoopRTC_10f4d4,codeWritePtr);
  codeWritePtr = codeWritePtr + chunkWordCount;
  branchPatchWordPtr = codeWritePtr + -1;
  if ((normalizeDisabled) || (matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = 0xfffffff8, (*(uint *)PTR__gle_processor_0011204c & 1) != 0)) {
    matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = 0;
  }
  normalizeFlagThenLoopIndexThenOffsetThenRegisterField = 0;
  remaining = 0xb;
  funcCacheElemThenElementRegisterCursor = elementRegisters;
  do {
    if (((matrixKey << ((normalizeFlagThenLoopIndexThenOffsetThenRegisterField & 0x1f) << 1) & 0xc0000000) == 0) && (0xd < *funcCacheElemThenElementRegisterCursor)) {
      matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = matrixIdThenSpillOffsetThenKeyCopyThenBranchWord - 8;
      *codeWritePtr = *funcCacheElemThenElementRegisterCursor << 0x15 | matrixIdThenSpillOffsetThenKeyCopyThenBranchWord & 0xffff | 0xc8010000;
      codeWritePtr = codeWritePtr + 1;
    }
    normalizeFlagThenLoopIndexThenOffsetThenRegisterField = normalizeFlagThenLoopIndexThenOffsetThenRegisterField + 1;
    funcCacheElemThenElementRegisterCursor = funcCacheElemThenElementRegisterCursor + 1;
    remaining = remaining + -1;
  } while (remaining != 0);
  matrixIdThenSpillOffsetThenKeyCopyThenBranchWord = ((int (*)())_gleRTCBuildABranch_c5274)(*branchPatchWordPtr,(int)codeCursor - (int)branchPatchWordPtr >> 2);
  *branchPatchWordPtr = matrixIdThenSpillOffsetThenKeyCopyThenBranchWord;
finishCodeBlock:
  elementRegisterThenCodeWordCount = (int)codeWritePtr + (-0x1c - funcCacheElem) >> 2;
  *codeWritePtr = 0x4e800020;
  if (elementRegisterThenCodeWordCount < 0x51) {
    funcCacheElem = _gleShrinkFuncCacheElem(funcCacheElem,elementRegisterThenCodeWordCount);
    pushInstructionsFunc = PTR__glePushInstructions_00112054;
    *(int *)(glContext + 0x50a0) = funcCacheElem;
    (**(code **)pushInstructionsFunc)(elementRegisterThenCodeWordCount,(int *)(funcCacheElem + 0x20));
    return (int *)(funcCacheElem + 0x20);
  }
                    
  _exit(1);
}

/* _gleRTCBuildABranch_c5dd0 @ 0xc5dd0 (12 bytes) */
int _gleRTCBuildABranch_c5dd0(branchInstruction, branchWordOffset)
  uint branchInstruction;
  uint branchWordOffset;
{
  return (branchWordOffset & 0x3fff) << 2 | branchInstruction & 0xffff0003;
}

/* _gleRTCAddAChunk_c5ddc @ 0xc5ddc (48 bytes) */
int _gleRTCAddAChunk_c5ddc(srcCursor, dstCursor)
  int *srcCursor;
  int *dstCursor;
{
  int word;
  int copiedWords;
  
  copiedWords = 0;
  word = *srcCursor;
  while (word != 0) {
    *dstCursor = word;
    copiedWords = copiedWords + 1;
    srcCursor = srcCursor + 1;
    dstCursor = dstCursor + 1;
    word = *srcCursor;
  }
  return copiedWords;
}

/* _gleSetProjectionFuncW1 @ 0xc5e0c (104 bytes) */
int _gleSetProjectionFuncW1(glContext, forwardedArg2, forwardedArg3)
  int glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  int rr_;
  code *projectionFunc;
  
  projectionFunc = (code *)(*_gleBuildProjectionTransformFunc)(glContext,1,forwardedArg3);
  *(code **)(glContext + 0x5060) = projectionFunc;
  rr_ = (int)((int (*)())projectionFunc)(glContext,forwardedArg2,forwardedArg3);
  return rr_;
}

/* _gleSetProjectionFuncZ0W1 @ 0xc5e74 (104 bytes) */
int _gleSetProjectionFuncZ0W1(glContext, forwardedArg2, forwardedArg3)
  int glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  int rr_;
  code *projectionFunc;
  
  projectionFunc = (code *)(*_gleBuildProjectionTransformFunc)(glContext,3,forwardedArg3);
  *(code **)(glContext + 0x5060) = projectionFunc;
  rr_ = (int)((int (*)())projectionFunc)(glContext,forwardedArg2,forwardedArg3);
  return rr_;
}

/* _gleTransformProjectionBlend @ 0xc5edc (1264 bytes) */
void _gleTransformProjectionBlend(int glContext,float *vertices,int vertexCount)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float weightOrBlendM1OrProjM3;
  float remainingWeightOrBlendM0OrClipBiasX;
  float blendM2OrClipBiasY;
  float blendM3OrProjM7;
  float blendM4OrProjM11;
  float blendM5OrProjM15;
  float blendM6OrClipScaleX;
  float blendM7OrClipScaleY;
  float blendM8OrProjM8;
  float blendM9OrProjM12;
  float blendM10OrViewportScaleX;
  float blendM11OrProjM5;
  float blendM12OrProjM0;
  float blendM13OrProjM1;
  float blendM14OrProjM4;
  float blendM15OrProjM9;
  float objectYOrProjM13;
  float objectXOrProjM14;
  float objectZOrProjM2;
  float objectWOrProjM6;
  float blendWeightOrProjM10;
  float viewportScaleY;
  float viewportScaleZ;
  float viewportOffsetY;
  float viewportOffsetX;
  float viewportOffsetZ;
  float eyeXThenClipY;
  float blendedEyeY;
  float blendedEyeZ;
  float blendedEyeW;
  float fogValueThenClipX;
  float fogFactorThenClipZ;
  float clipW;
  float negClipW;
  float floatZero;
  int lastWeightIndex;
  int loopIndex;
  float *weightCursor;
  float *nextVertex;
  float *vertexEnd;
  float *blendMatrix;
  float *zeroCursor;
  uint weightCount;
  uint clipCodeOr;
  int lastWeightSlot;
  uint clipCode;
  float *vertexCursor;
  int remaining;
  uint vertexIterations;
  uint clipCodeAnd;
  double fogExpResult;
  
  floatZero = FLOAT_00108e50;
  weightCount = (uint)*(byte *)(glContext + 0x4660);
  vertexEnd = vertices + vertexCount * 0x40;
  if (*(char *)(glContext + 0x4662) == '\0') {
    if (vertices < vertexEnd) {
      vertexIterations = (uint)((int)vertexEnd + (0xff - (int)vertices)) >> 8;
      zeroCursor = vertices;
      do {
        zeroCursor[0x3c] = floatZero;
        zeroCursor[0x3d] = floatZero;
        zeroCursor[0x3e] = floatZero;
        zeroCursor[0x3f] = floatZero;
        zeroCursor = zeroCursor + 0x40;
        vertexIterations = vertexIterations - 1;
      } while (vertexIterations != 0);
    }
  }
  else if (vertices < vertexEnd) {
    lastWeightIndex = weightCount - 1;
    vertexCursor = vertices;
    do {
      vertexCursor[0x3c] = floatZero;
      vertexCursor[0x3d] = floatZero;
      vertexCursor[0x3e] = floatZero;
      vertexCursor[0x3f] = floatZero;
      lastWeightSlot = 0;
      remainingWeightOrBlendM0OrClipBiasX = FLOAT_00108e54;
      if (0 < lastWeightIndex) {
        weightCursor = vertexCursor + 0x18;
        remaining = lastWeightIndex;
        do {
          weightOrBlendM1OrProjM3 = *weightCursor;
          weightCursor = weightCursor + 1;
          remainingWeightOrBlendM0OrClipBiasX = remainingWeightOrBlendM0OrClipBiasX - weightOrBlendM1OrProjM3;
          remaining = remaining + -1;
          lastWeightSlot = lastWeightIndex;
        } while (remaining != 0);
      }
      nextVertex = vertexCursor + 0x40;
      vertexCursor[lastWeightSlot + 0x18] = remainingWeightOrBlendM0OrClipBiasX;
      vertexCursor = nextVertex;
    } while (nextVertex < vertexEnd);
  }
  loopIndex = 0;
  if (weightCount != 0) {
    blendMatrix = (float *)(glContext + 0x1cc0);
    do {
      remainingWeightOrBlendM0OrClipBiasX = *blendMatrix;
      weightOrBlendM1OrProjM3 = blendMatrix[1];
      blendM2OrClipBiasY = blendMatrix[2];
      blendM3OrProjM7 = blendMatrix[3];
      blendM4OrProjM11 = blendMatrix[4];
      blendM5OrProjM15 = blendMatrix[5];
      blendM6OrClipScaleX = blendMatrix[6];
      blendM7OrClipScaleY = blendMatrix[7];
      blendM8OrProjM8 = blendMatrix[8];
      blendM9OrProjM12 = blendMatrix[9];
      blendM10OrViewportScaleX = blendMatrix[10];
      blendM11OrProjM5 = blendMatrix[0xb];
      blendM12OrProjM0 = blendMatrix[0xc];
      blendM13OrProjM1 = blendMatrix[0xd];
      blendM14OrProjM4 = blendMatrix[0xe];
      blendM15OrProjM9 = blendMatrix[0xf];
      if (vertices < vertices + vertexCount * 0x40) {
        vertexIterations = (uint)((int)(vertices + vertexCount * 0x40) + (0xff - (int)vertices)) >> 8;
        vertexCursor = vertices;
        do {
          objectYOrProjM13 = vertexCursor[9];
          objectXOrProjM14 = vertexCursor[8];
          objectZOrProjM2 = vertexCursor[10];
          objectWOrProjM6 = vertexCursor[0xb];
          blendWeightOrProjM10 = vertexCursor[loopIndex + 0x18];
          vertexCursor[0x3c] =
               blendWeightOrProjM10 * (objectWOrProjM6 * blendM12OrProjM0 + (objectZOrProjM2 * blendM8OrProjM8 + (objectXOrProjM14 * remainingWeightOrBlendM0OrClipBiasX + objectYOrProjM13 * blendM4OrProjM11))) +
               vertexCursor[0x3c];
          vertexCursor[0x3f] =
               blendWeightOrProjM10 * (objectWOrProjM6 * blendM15OrProjM9 + (objectZOrProjM2 * blendM11OrProjM5 + (objectXOrProjM14 * blendM3OrProjM7 + objectYOrProjM13 * blendM7OrClipScaleY))) +
               vertexCursor[0x3f];
          vertexCursor[0x3d] =
               blendWeightOrProjM10 * (objectWOrProjM6 * blendM13OrProjM1 + (objectZOrProjM2 * blendM9OrProjM12 + (objectXOrProjM14 * weightOrBlendM1OrProjM3 + objectYOrProjM13 * blendM5OrProjM15))) +
               vertexCursor[0x3d];
          vertexCursor[0x3e] =
               blendWeightOrProjM10 * (objectWOrProjM6 * blendM14OrProjM4 + (objectZOrProjM2 * blendM10OrViewportScaleX + (objectXOrProjM14 * blendM2OrClipBiasY + objectYOrProjM13 * blendM6OrClipScaleX))) +
               vertexCursor[0x3e];
          vertexCursor = vertexCursor + 0x40;
          vertexIterations = vertexIterations - 1;
        } while (vertexIterations != 0);
      }
      loopIndex = loopIndex + 1;
      blendMatrix = blendMatrix + 0x10;
    } while (loopIndex < (int)weightCount);
  }
  remainingWeightOrBlendM0OrClipBiasX = *(float *)(glContext + 0x4a20);
  weightOrBlendM1OrProjM3 = *(float *)(glContext + 0x1c8c);
  vertexEnd = vertices + vertexCount * 0x40;
  blendM2OrClipBiasY = *(float *)(glContext + 0x4a28);
  blendM3OrProjM7 = *(float *)(glContext + 0x1c9c);
  clipCodeOr = 0;
  blendM4OrProjM11 = *(float *)(glContext + 0x1cac);
  clipCodeAnd = 0xff;
  blendM5OrProjM15 = *(float *)(glContext + 0x1cbc);
  blendM6OrClipScaleX = *(float *)(glContext + 0x4a1c);
  blendM7OrClipScaleY = *(float *)(glContext + 0x4a24);
  blendM8OrProjM8 = *(float *)(glContext + 0x1ca0);
  blendM9OrProjM12 = *(float *)(glContext + 0x1cb0);
  blendM10OrViewportScaleX = *(float *)(glContext + 0x1b70);
  blendM11OrProjM5 = *(float *)(glContext + 0x1c94);
  blendM12OrProjM0 = *(float *)(glContext + 0x1c80);
  blendM13OrProjM1 = *(float *)(glContext + 0x1c84);
  blendM14OrProjM4 = *(float *)(glContext + 0x1c90);
  blendM15OrProjM9 = *(float *)(glContext + 0x1ca4);
  objectYOrProjM13 = *(float *)(glContext + 0x1cb4);
  objectXOrProjM14 = *(float *)(glContext + 0x1cb8);
  objectZOrProjM2 = *(float *)(glContext + 0x1c88);
  objectWOrProjM6 = *(float *)(glContext + 0x1c98);
  blendWeightOrProjM10 = *(float *)(glContext + 0x1ca8);
  viewportScaleY = *(float *)(glContext + 0x1b74);
  viewportScaleZ = *(float *)(glContext + 0x1b78);
  viewportOffsetY = *(float *)(glContext + 0x1b84);
  viewportOffsetX = *(float *)(glContext + 0x1b80);
  viewportOffsetZ = *(float *)(glContext + 0x1b88);
  do {
    if (vertexEnd <= vertices) {
      return;
    }
    clipCode = 0;
    eyeXThenClipY = vertices[0x3c];
    blendedEyeY = vertices[0x3d];
    blendedEyeZ = vertices[0x3e];
    blendedEyeW = vertices[0x3f];
    if ((*(byte *)(glContext + 0x50b4) & 2) != 0) {
      fogValueThenClipX = blendedEyeZ;
      if (*(short *)(glContext + 0x3166) == -0x7baf) {
        fogValueThenClipX = vertices[0x17];
      }
      if (floatZero < fogValueThenClipX) {
        fogValueThenClipX = -fogValueThenClipX;
      }
      fogFactorThenClipZ = FLOAT_00108e54;
      if (*(short *)(glContext + 0x3164) == 0x800) {
        if (!(floatZero <= fogValueThenClipX)) {
          fogValueThenClipX = *(float *)(glContext + 0x3150) * fogValueThenClipX;
          goto computeFogExpFactor;
        }
      }
      else if (*(short *)(glContext + 0x3164) == 0x2601) {
        fogValueThenClipX = (*(float *)(glContext + 0x3158) + fogValueThenClipX) * *(float *)(glContext + 0x315c);
        if ((!(FLOAT_00108e54 < fogValueThenClipX)) && (fogFactorThenClipZ = fogValueThenClipX, fogValueThenClipX < floatZero)) {
          fogFactorThenClipZ = FLOAT_00108e50;
        }
      }
      else {
        fogValueThenClipX = *(float *)(glContext + 0x3150) * fogValueThenClipX;
        fogValueThenClipX = -fogValueThenClipX * fogValueThenClipX;
computeFogExpFactor:
        fogExpResult = _exp((double)fogValueThenClipX);
        fogFactorThenClipZ = (float)fogExpResult;
      }
      vertices[0x13] = fogFactorThenClipZ;
    }
    clipW = blendedEyeW * blendM5OrProjM15 + (blendedEyeZ * blendM4OrProjM11 + (eyeXThenClipY * weightOrBlendM1OrProjM3 + blendedEyeY * blendM3OrProjM7));
    fogValueThenClipX = blendedEyeW * (blendM6OrClipScaleX * blendM9OrProjM12 + remainingWeightOrBlendM0OrClipBiasX * blendM5OrProjM15) +
             (blendedEyeZ * (blendM6OrClipScaleX * blendM8OrProjM8 + remainingWeightOrBlendM0OrClipBiasX * blendM4OrProjM11) +
             (eyeXThenClipY * (blendM6OrClipScaleX * blendM12OrProjM0 + remainingWeightOrBlendM0OrClipBiasX * weightOrBlendM1OrProjM3) + blendedEyeY * (blendM6OrClipScaleX * blendM14OrProjM4 + remainingWeightOrBlendM0OrClipBiasX * blendM3OrProjM7)));
    negClipW = -clipW;
    fogFactorThenClipZ = blendedEyeW * objectXOrProjM14 + (blendedEyeZ * blendWeightOrProjM10 + (eyeXThenClipY * objectZOrProjM2 + blendedEyeY * objectWOrProjM6));
    eyeXThenClipY = blendedEyeW * (blendM7OrClipScaleY * objectYOrProjM13 + blendM2OrClipBiasY * blendM5OrProjM15) +
             (blendedEyeZ * (blendM7OrClipScaleY * blendM15OrProjM9 + blendM2OrClipBiasY * blendM4OrProjM11) +
             (eyeXThenClipY * (blendM7OrClipScaleY * blendM13OrProjM1 + blendM2OrClipBiasY * weightOrBlendM1OrProjM3) + blendedEyeY * (blendM7OrClipScaleY * blendM11OrProjM5 + blendM2OrClipBiasY * blendM3OrProjM7)));
    if (fogValueThenClipX < negClipW) {
      clipCode = 0x10;
    }
    if (clipW <= fogValueThenClipX) {
      clipCode = clipCode | 0x20;
    }
    if (eyeXThenClipY < negClipW) {
      clipCode = clipCode | 4;
    }
    if (clipW <= eyeXThenClipY) {
      clipCode = clipCode | 8;
    }
    if (fogFactorThenClipZ < negClipW) {
      clipCode = clipCode | 1;
    }
    if (clipW < fogFactorThenClipZ) {
      clipCode = clipCode | 2;
    }
    vertices[4] = fogValueThenClipX;
    vertices[5] = eyeXThenClipY;
    vertices[6] = fogFactorThenClipZ;
    vertices[7] = clipW;
    *(char *)((int)vertices + 0x7f) = (char)clipCode;
    if (clipCode == 0) {
      clipW = FLOAT_00108e54 / clipW;
      vertices[3] = clipW;
      *vertices = fogValueThenClipX * clipW * blendM10OrViewportScaleX + viewportOffsetX;
      vertices[1] = eyeXThenClipY * clipW * viewportScaleY + viewportOffsetY;
      vertices[2] = fogFactorThenClipZ * clipW * viewportScaleZ + viewportOffsetZ;
    }
    vertices = vertices + 0x40;
    clipCodeAnd = clipCodeAnd & clipCode;
    clipCodeOr = clipCodeOr | clipCode;
  } while( true );
}

/* _gleBuildProjectionTransformFuncNO @ 0xc63cc (1544 bytes) */
int _gleBuildProjectionTransformFuncNO(glContext, optionBits)
  int glContext;
  uint optionBits;
{
  bool anyFprAllocated;
  uint columnLoadWordThenColumnScanIndexThenLoadImmediate;
  uint matrixIdentifierThenCacheKey;
  int cacheElem;
  undefined *codeChunkThenPushInstructionsFunc;
  uint destFprField;
  uint baseDisplacement;
  uint fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork;
  uint columnTestMaskThenColumnLoadInstruction;
  uint rowByteMask;
  int nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor;
  uint columnKeyBitShift;
  uint slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord;
  uint fprRsFieldThenColumnIndexThenKeyCornerBits;
  int *cacheListHead;
  int *cacheElemCursorThenFprBySlotCursor;
  uint *emitCursor;
  uint *emitCursorThenBranchSlot;
  uint *epilogEmitCursor;
  int remaining2ThenChunkWordCount2ThenFunctionWordCount;
  int fprBySlot [15];
  int fprBySlot15;
  
  if (*(char *)(glContext + 0x4661) != '\0') {
    return (int *)PTR__gleTransformProjectionBlend_00110a10;
  }
  matrixIdentifierThenCacheKey = (**(code **)PTR__gleGenerateMatrixIdentifier_00112060)(glContext,glContext + 0x27c0);
  *(uint *)(glContext + 0x5084) = matrixIdentifierThenCacheKey;
  if ((optionBits & 2) != 0) {
    matrixIdentifierThenCacheKey = matrixIdentifierThenCacheKey | 0xff00;
  }
  if ((*(undefined **)(glContext + 0x5080) == ((unsigned char *)0x00001101)) && (*(int *)(glContext + 0x4e1c) == 0x1c00)
     ) {
    optionBits = optionBits | 8;
  }
  cacheListHead = *(int **)(glContext + 0x5088);
  cacheElemCursorThenFprBySlotCursor = cacheListHead;
  do {
    if (matrixIdentifierThenCacheKey == cacheElemCursorThenFprBySlotCursor[2] && optionBits == cacheElemCursorThenFprBySlotCursor[3]) {
      if (cacheElemCursorThenFprBySlotCursor != cacheListHead) {
        _gleMoveFuncCacheElem(cacheListHead,cacheElemCursorThenFprBySlotCursor);
        *(int **)(glContext + 0x5088) = cacheElemCursorThenFprBySlotCursor;
      }
      return cacheElemCursorThenFprBySlotCursor + 8;
    }
    cacheElemCursorThenFprBySlotCursor = (int *)*cacheElemCursorThenFprBySlotCursor;
  } while (cacheElemCursorThenFprBySlotCursor != cacheListHead);
  cacheElem = _gleCreateFuncCacheElem(cacheElemCursorThenFprBySlotCursor,0x90);
  if (cacheElem == 0) {
    return (int *)PTR__gleRTCNoop_00112058;
  }
  *(uint *)(cacheElem + 8) = matrixIdentifierThenCacheKey;
  *(uint *)(cacheElem + 0xc) = optionBits;
  if (*(short *)(glContext + 0x508e) == *(short *)(glContext + 0x508c)) {
    _gleDeleteFuncCacheElem(*(undefined4 *)(cacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x508e) = *(short *)(glContext + 0x508e) + 1;
  }
  nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = 0x10;
  remaining2ThenChunkWordCount2ThenFunctionWordCount = 0x10;
  *(undefined4 *)(cacheElem + 0x20) = 0xd9c1fff8;
  *(undefined4 *)(cacheElem + 0x24) = 0xd9e1fff0;
  emitCursor = (uint *)(cacheElem + 0x28);
  fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = 0xfffffff0;
  anyFprAllocated = false;
  slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = 0;
  cacheElemCursorThenFprBySlotCursor = fprBySlot;
  do {
    if ((matrixIdentifierThenCacheKey << ((slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord & 0x1f) << 1) & 0xc0000000) == 0) {
      fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork - 8;
      fprRsFieldThenColumnIndexThenKeyCornerBits = nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor << 0x15;
      *cacheElemCursorThenFprBySlotCursor = nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor;
      nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor + 1;
      anyFprAllocated = true;
      *emitCursor = fprRsFieldThenColumnIndexThenKeyCornerBits | fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork & 0xffff | 0xd8010000;
      emitCursor = emitCursor + 1;
    }
    slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord + 1;
    cacheElemCursorThenFprBySlotCursor = cacheElemCursorThenFprBySlotCursor + 1;
    remaining2ThenChunkWordCount2ThenFunctionWordCount = remaining2ThenChunkWordCount2ThenFunctionWordCount + -1;
  } while (remaining2ThenChunkWordCount2ThenFunctionWordCount != 0);
  nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = ((int (*)())_gleRTCAddAChunk_c5ddc)(&_glePrologNORTC,emitCursor);
  emitCursor[nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor] = 0xc1230024;
  emitCursor = emitCursor + nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor + 1;
  if (anyFprAllocated) {
    nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = ((int (*)())_gleRTCAddAChunk_c5ddc)(&_gleLoadMatrixPtrRTC_10f758,emitCursor);
    emitCursor = emitCursor + nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor;
  }
  nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = ((int (*)())_gleRTCAddAChunk_c5ddc)(&_gleLoadViewportRTC,emitCursor);
  emitCursor = emitCursor + nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor;
  slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = 0;
  fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = 0;
  nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = 0x10;
  do {
    if ((matrixIdentifierThenCacheKey << (fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork & 0x3f) & 0xc0000000) == 0) {
      *emitCursor = *(int *)((int)fprBySlot + slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord) << 0x15 | slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord & 0xffff | 0xc0060000;
      emitCursor = emitCursor + 1;
    }
    fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork + 2;
    slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord + 4;
    nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor + -1;
  } while (nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor != 0);
  nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = 4;
  fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = 0;
  fprRsFieldThenColumnIndexThenKeyCornerBits = 3;
  slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = 0xe00000;
  do {
    if ((matrixIdentifierThenCacheKey << ((fprRsFieldThenColumnIndexThenKeyCornerBits & 0x1f) << 1) & 0xc0c0c0c0) == 0xc0c0c0c0) {
      if (fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork == 0) {
        columnLoadWordThenColumnScanIndexThenLoadImmediate = slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord | 0xc0030020;
        fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = fprRsFieldThenColumnIndexThenKeyCornerBits;
      }
      else {
        columnLoadWordThenColumnScanIndexThenLoadImmediate = slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord | (fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork + 4) * 0x800 | 0xfc000090;
      }
      *emitCursor = columnLoadWordThenColumnScanIndexThenLoadImmediate;
      emitCursor = emitCursor + 1;
    }
    fprRsFieldThenColumnIndexThenKeyCornerBits = fprRsFieldThenColumnIndexThenKeyCornerBits - 1;
    slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord - 0x200000;
    nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor + -1;
  } while (nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor != 0);
  fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = optionBits;
  slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = matrixIdentifierThenCacheKey;
  if ((optionBits & 1) == 0) {
    fprRsFieldThenColumnIndexThenKeyCornerBits = 3;
    goto setupColumnLoopFromCount;
  }
  fprRsFieldThenColumnIndexThenKeyCornerBits = matrixIdentifierThenCacheKey & 0x3030303;
  if (fprRsFieldThenColumnIndexThenKeyCornerBits == 0x3030302) {
    *emitCursor = 0xfce04890;
    emitCursor = emitCursor + 1;
    *emitCursor = 0xfd003850;
    fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = optionBits | 4;
emitIdentityTransformRow:
    emitCursor = emitCursor + 1;
    columnLoadWordThenColumnScanIndexThenLoadImmediate = 1;
    slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = matrixIdentifierThenCacheKey | 0x3030303;
  }
  else {
    if (fprRsFieldThenColumnIndexThenKeyCornerBits == 0x3030301) {
      slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = 0xfce04850;
storeColumnWordThenContinue:
      *emitCursor = slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord;
      goto emitIdentityTransformRow;
    }
    columnLoadWordThenColumnScanIndexThenLoadImmediate = 0;
    if (fprRsFieldThenColumnIndexThenKeyCornerBits == 0x3030300) {
      slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = fprBySlot15 << 0xb | 0xfce00090;
      goto storeColumnWordThenContinue;
    }
  }
  if (columnLoadWordThenColumnScanIndexThenLoadImmediate < 4) {
    do {
      if ((slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord >> ((columnLoadWordThenColumnScanIndexThenLoadImmediate & 0x1f) << 1) & 3) - 1 < 2) {
        *emitCursor = 0xfc604890;
        emitCursor = emitCursor + 1;
        break;
      }
      columnLoadWordThenColumnScanIndexThenLoadImmediate = columnLoadWordThenColumnScanIndexThenLoadImmediate + 1;
    } while ((int)columnLoadWordThenColumnScanIndexThenLoadImmediate < 4);
  }
  fprRsFieldThenColumnIndexThenKeyCornerBits = 2;
setupColumnLoopFromCount:
  nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = fprRsFieldThenColumnIndexThenKeyCornerBits + 1;
  baseDisplacement = fprRsFieldThenColumnIndexThenKeyCornerBits * 4 + 0x20;
  columnKeyBitShift = fprRsFieldThenColumnIndexThenKeyCornerBits * 10;
  destFprField = fprRsFieldThenColumnIndexThenKeyCornerBits * 0x200000 + 0x800000;
  columnLoadWordThenColumnScanIndexThenLoadImmediate = baseDisplacement;
  emitCursorThenBranchSlot = emitCursor;
  do {
    rowByteMask = 0xff000000 >> ((fprRsFieldThenColumnIndexThenKeyCornerBits & 7) << 3);
    columnTestMaskThenColumnLoadInstruction = 0xc0c0c0c0U >> ((fprRsFieldThenColumnIndexThenKeyCornerBits & 0x1f) << 1) | rowByteMask;
    if ((slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord & columnTestMaskThenColumnLoadInstruction) == (columnTestMaskThenColumnLoadInstruction & ~(0x40000000 >> (columnKeyBitShift & 0x3f)))) {
      slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord | columnTestMaskThenColumnLoadInstruction;
      columnTestMaskThenColumnLoadInstruction = destFprField | columnLoadWordThenColumnScanIndexThenLoadImmediate & 0xffff;
storeColumnLoadInstruction:
      *emitCursorThenBranchSlot = columnTestMaskThenColumnLoadInstruction | 0xc0040000;
      emitCursorThenBranchSlot = emitCursorThenBranchSlot + 1;
    }
    else if ((slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord & rowByteMask) != rowByteMask) {
      columnTestMaskThenColumnLoadInstruction = fprRsFieldThenColumnIndexThenKeyCornerBits << 0x15 | baseDisplacement & 0xffff;
      goto storeColumnLoadInstruction;
    }
    fprRsFieldThenColumnIndexThenKeyCornerBits = fprRsFieldThenColumnIndexThenKeyCornerBits - 1;
    columnKeyBitShift = columnKeyBitShift - 10;
    destFprField = destFprField - 0x200000;
    columnLoadWordThenColumnScanIndexThenLoadImmediate = columnLoadWordThenColumnScanIndexThenLoadImmediate - 4;
    baseDisplacement = baseDisplacement - 4;
    nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor + -1;
    if (nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor == 0) {
      nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = _gleEmitTransformInstructions(emitCursorThenBranchSlot,slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord,fprBySlot,0,4,optionBits & 1);
      if ((fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork & 8) == 0) {
        if ((fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork & 4) == 0) {
          codeChunkThenPushInstructionsFunc = &_gleCalcClipCodeNORTC;
        }
        else {
          codeChunkThenPushInstructionsFunc = &_gleCalcClipCodeW1NORTC;
        }
      }
      else if ((fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork & 4) == 0) {
        codeChunkThenPushInstructionsFunc = &_gleNoClipCodeNORTC;
      }
      else {
        codeChunkThenPushInstructionsFunc = &_gleNoClipCodeW1NORTC;
      }
      remaining2ThenChunkWordCount2ThenFunctionWordCount = ((int (*)())_gleRTCAddAChunk_c5ddc)(codeChunkThenPushInstructionsFunc,nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor);
      nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor + remaining2ThenChunkWordCount2ThenFunctionWordCount * 4;
      remaining2ThenChunkWordCount2ThenFunctionWordCount = ((int (*)())_gleRTCAddAChunk_c5ddc)(&_gleClipSumsAndEndLoopRTC,nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor);
      fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = 0xfffffff0;
      epilogEmitCursor = (uint *)(nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor + remaining2ThenChunkWordCount2ThenFunctionWordCount * 4);
      slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = 0;
      emitCursorThenBranchSlot = epilogEmitCursor + -1;
      cacheElemCursorThenFprBySlotCursor = fprBySlot;
      nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = 0x10;
      do {
        if ((matrixIdentifierThenCacheKey << ((slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord & 0x1f) << 1) & 0xc0000000) == 0) {
          fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork = fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork - 8;
          *epilogEmitCursor = *cacheElemCursorThenFprBySlotCursor << 0x15 | fprSaveOffsetThenSlotBitShiftThenFirstTrivialColumnThenOptionBitsWork & 0xffff | 0xc8010000;
          epilogEmitCursor = epilogEmitCursor + 1;
        }
        slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord = slotIndexThenSlotByteOffsetThenDestFprBitsThenKeyWorkThenTransformWord + 1;
        cacheElemCursorThenFprBySlotCursor = cacheElemCursorThenFprBySlotCursor + 1;
        nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor + -1;
      } while (nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor != 0);
      *epilogEmitCursor = 0xc9e1fff0;
      epilogEmitCursor[1] = 0xc9c1fff8;
      epilogEmitCursor = epilogEmitCursor + 2;
      nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = ((int (*)())_gleRTCAddAChunk_c5ddc)(&_gleCombineClipSumsNORTC,epilogEmitCursor);
      epilogEmitCursor = epilogEmitCursor + nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor;
      nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor = ((int (*)())_gleRTCAddAChunk_c5ddc)(&_gleEpilogNORTC,epilogEmitCursor);
      matrixIdentifierThenCacheKey = ((int (*)())_gleRTCBuildABranch_c5dd0)(*emitCursorThenBranchSlot,(int)emitCursor - (int)emitCursorThenBranchSlot >> 2);
      remaining2ThenChunkWordCount2ThenFunctionWordCount = (int)(epilogEmitCursor + nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor) + (-0x1c - cacheElem) >> 2;
      *emitCursorThenBranchSlot = matrixIdentifierThenCacheKey;
      epilogEmitCursor[nextFprNumberThenChunkWordCountThenRemainingThenColumnCountdownThenEmitCursor] = 0x4e800020;
      if (remaining2ThenChunkWordCount2ThenFunctionWordCount < 0x91) {
        cacheElem = _gleShrinkFuncCacheElem(cacheElem,remaining2ThenChunkWordCount2ThenFunctionWordCount);
        codeChunkThenPushInstructionsFunc = PTR__glePushInstructions_00112054;
        *(int *)(glContext + 0x5088) = cacheElem;
        (**(code **)codeChunkThenPushInstructionsFunc)(remaining2ThenChunkWordCount2ThenFunctionWordCount,(int *)(cacheElem + 0x20));
        return (int *)(cacheElem + 0x20);
      }
                    
      _exit(1);
    }
  } while( true );
}

/* _gleGetClientAttrib @ 0xc69d4 (460 bytes) */
void _gleGetClientAttrib(glContext, clientAttribBit, savedState)
  int glContext;
  int clientAttribBit;
  undefined4 *savedState;
{
  undefined4 *recordPointerSlot;
  int clientArrays;
  int *bufferObjectSlot;
  undefined4 bufferName;
  int arrayRecord;
  int remaining;
  undefined4 *savedEntryThenBufferNameCursor;
  int bufferObject;
  int remaining2;
  
  if (clientAttribBit == 1) {
    *savedState = *(undefined4 *)(glContext + 0x31b0);
    savedState[2] = *(undefined4 *)(glContext + 0x31b8);
    savedState[3] = *(undefined4 *)(glContext + 0x31bc);
    savedState[5] = *(undefined4 *)(glContext + 0x31c4);
    *(undefined1 *)(savedState + 6) = *(undefined1 *)(glContext + 0x31c8);
    *(undefined1 *)((int)savedState + 0x19) = *(undefined1 *)(glContext + 0x31c9);
    savedState[1] = *(undefined4 *)(0x31b4 + glContext);
    savedState[4] = *(undefined4 *)(glContext + 0x31c0);
    savedState[7] = *(undefined4 *)(glContext + 0x31cc);
    savedState[9] = *(undefined4 *)(glContext + 0x31d4);
    savedState[10] = *(undefined4 *)(glContext + 0x31d8);
    savedState[0xc] = *(undefined4 *)(glContext + 0x31e0);
    *(undefined1 *)(savedState + 0xd) = *(undefined1 *)(glContext + 0x31e4);
    *(undefined1 *)((int)savedState + 0x35) = *(undefined1 *)(glContext + 0x31e5);
    *(undefined1 *)((int)savedState + 0x36) = *(undefined1 *)(glContext + 0x31e6);
    savedState[8] = *(undefined4 *)(glContext + 0x31d0);
    savedState[0xb] = *(undefined4 *)(glContext + 0x31dc);
    return;
  }
  clientArrays = *(int *)(glContext + 0x4a60);
  arrayRecord = clientArrays + 0x10;
  *savedState = *(undefined4 *)(clientArrays + 4);
  *(undefined2 *)((int)savedState + 0x206) = *(undefined2 *)(glContext + 0x48ea);
  remaining2 = 0x20;
  savedState[0xa7] = *(undefined4 *)(clientArrays + 0x334);
  savedEntryThenBufferNameCursor = savedState;
  do {
    savedEntryThenBufferNameCursor[1] = (int)*(short *)(arrayRecord + 0x2a);
    savedEntryThenBufferNameCursor[2] = (uint)*(ushort *)(arrayRecord + 0x28);
    savedEntryThenBufferNameCursor[3] = *(undefined4 *)(arrayRecord + 0x24);
    recordPointerSlot = (undefined4 *)(arrayRecord + 0x20);
    arrayRecord = arrayRecord + 0x18;
    savedEntryThenBufferNameCursor[4] = *recordPointerSlot;
    savedEntryThenBufferNameCursor = savedEntryThenBufferNameCursor + 4;
    remaining2 = remaining2 + -1;
  } while (remaining2 != 0);
  bufferName = 0;
  *(undefined2 *)(savedState + 0x81) = *(undefined2 *)(glContext + 0x48e8);
  savedState[0x82] = *(undefined4 *)(glContext + 0x48e4);
  savedState[0x83] = *(undefined4 *)(glContext + 0x48e0);
  savedState[0xa8] = *(undefined4 *)(clientArrays + 0x330);
  if (*(int *)(clientArrays + 0x358) != 0) {
    bufferName = *(undefined4 *)(*(int *)(clientArrays + 0x358) + 4);
  }
  savedState[0x84] = bufferName;
  bufferName = 0;
  if (*(int *)(clientArrays + 0x35c) != 0) {
    bufferName = *(undefined4 *)(*(int *)(clientArrays + 0x35c) + 4);
  }
  savedState[0x85] = bufferName;
  remaining = 0x20;
  savedEntryThenBufferNameCursor = savedState + 0x86;
  bufferObjectSlot = (int *)(clientArrays + 0x360);
  do {
    bufferObject = *bufferObjectSlot;
    bufferName = 0;
    bufferObjectSlot = bufferObjectSlot + 1;
    if (bufferObject != 0) {
      bufferName = *(undefined4 *)(bufferObject + 4);
    }
    *savedEntryThenBufferNameCursor = bufferName;
    savedEntryThenBufferNameCursor = savedEntryThenBufferNameCursor + 1;
    remaining = remaining + -1;
  } while (remaining != 0);
  bufferName = 0;
  if (*(int *)(glContext + 0x48f4) != 0) {
    bufferName = *(undefined4 *)(*(int *)(glContext + 0x48f4) + 4);
  }
  savedState[0xa6] = bufferName;
  savedState[0xaa] = *(undefined4 *)(clientArrays + 0x344);
  savedState[0xa9] = *(undefined4 *)(clientArrays + 0x348);
  savedState[0xab] = *(undefined4 *)(glContext + 0x4984);
  savedState[0xac] = *(undefined4 *)(glContext + 0x4988);
  savedState[0xad] = *(int *)(glContext + 0x53d8) + 0x84c0;
  return;
}

/* _gleSetClientAttrib @ 0xc6ba0 (1172 bytes) */
void _gleSetClientAttrib(glContext, clientAttribBit, savedState)
  int glContext;
  int clientAttribBit;
  int *savedState;
{
  int unitBufferName;
  int nextAttribIndex;
  int vertexArrayState;
  int pointerBufferName;
  int attribIndex;
  int loopIndex;
  int boundArrayBuffer;
  int boundElementBuffer;
  int *bufferNameCursor;
  int *pointerStateCursor;
  
  if (clientAttribBit == 1) {
    *(int *)(glContext + 0x31b0) = *savedState;
    *(int *)(glContext + 0x31b8) = savedState[2];
    *(int *)(glContext + 0x31bc) = savedState[3];
    *(int *)(glContext + 0x31c4) = savedState[5];
    *(undefined1 *)(glContext + 0x31c8) = *(undefined1 *)(savedState + 6);
    *(undefined1 *)(glContext + 0x31c9) = *(undefined1 *)((int)savedState + 0x19);
    *(int *)(0x31b4 + glContext) = savedState[1];
    *(int *)(glContext + 0x31c0) = savedState[4];
    *(int *)(glContext + 0x31cc) = savedState[7];
    *(int *)(glContext + 0x31d4) = savedState[9];
    *(int *)(glContext + 0x31d8) = savedState[10];
    *(int *)(glContext + 0x31e0) = savedState[0xc];
    *(undefined1 *)(glContext + 0x31e4) = *(undefined1 *)(savedState + 0xd);
    *(undefined1 *)(glContext + 0x31e5) = *(undefined1 *)((int)savedState + 0x35);
    *(undefined1 *)(glContext + 0x31e6) = *(undefined1 *)((int)savedState + 0x36);
    *(int *)(glContext + 0x31d0) = savedState[8];
    *(int *)(glContext + 0x31dc) = savedState[0xb];
  }
  else {
    vertexArrayState = *(int *)(glContext + 0x4a60);
    if (*(int *)(vertexArrayState + 4) != *savedState) {
      _gleBindVertexArray(glContext,*savedState);
      vertexArrayState = *(int *)(glContext + 0x4a60);
    }
    boundArrayBuffer = 0;
    if (*(int *)(vertexArrayState + 0x358) != 0) {
      boundArrayBuffer = *(int *)(*(int *)(vertexArrayState + 0x358) + 4);
    }
    *(undefined2 *)(glContext + 0x48ea) = *(undefined2 *)((int)savedState + 0x206);
    pointerBufferName = savedState[0xa7];
    *(undefined4 *)(vertexArrayState + 0x330) = 0;
    *(int *)(vertexArrayState + 0x334) = pointerBufferName;
    *(int *)(vertexArrayState + 0x330) = savedState[0xa8];
    *(int *)(vertexArrayState + 0x334) = pointerBufferName;
    pointerBufferName = savedState[0x86];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    _glVertexPointer_Exec(glContext,savedState[1],savedState[2],savedState[3],savedState[4]);
    pointerBufferName = savedState[0x87];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    _glNormalPointer_Exec(glContext,savedState[6] & 0xffff7fff,savedState[7],savedState[8]);
    pointerBufferName = savedState[0x88];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    _glColorPointer_Exec(glContext,savedState[9],savedState[10] & 0xffff7fff,savedState[0xb],savedState[0xc]);
    pointerBufferName = savedState[0x8a];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    _glFogCoordPointer_Exec(glContext,savedState[0xe],savedState[0xf],savedState[0x10]);
    pointerBufferName = savedState[0x8b];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    _glSecondaryColorPointer_Exec
              (glContext,savedState[0x11],savedState[0x12] & 0xffff7fff,savedState[0x13],savedState[0x14]);
    pointerBufferName = savedState[0x89];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    _glWeightPointerARB_Exec
              (glContext,savedState[0x15],savedState[0x16] & 0xffff7fff,savedState[0x17],savedState[0x18]);
    pointerBufferName = savedState[0x8c];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    _glEdgeFlagPointer_Exec(glContext,savedState[0x1b],savedState[0x1c]);
    pointerBufferName = savedState[0x8d];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    loopIndex = 0;
    bufferNameCursor = savedState + 0x8e;
    _glElementPointerAPPLE_Exec(glContext,savedState[0x1e],savedState[0x20]);
    pointerStateCursor = savedState;
    do {
      unitBufferName = *bufferNameCursor;
      bufferNameCursor = bufferNameCursor + 1;
      if (boundArrayBuffer != unitBufferName) {
        _glBindBuffer_Exec(glContext,0x8892,unitBufferName);
        boundArrayBuffer = unitBufferName;
      }
      *(int *)(glContext + 0x53d8) = loopIndex;
      loopIndex = loopIndex + 1;
      _glTexCoordPointer_Exec(glContext,pointerStateCursor[0x21],pointerStateCursor[0x22],pointerStateCursor[0x23],pointerStateCursor[0x24]);
      pointerStateCursor = pointerStateCursor + 4;
    } while (loopIndex < 8);
    bufferNameCursor = savedState + 0x96;
    attribIndex = 0;
    pointerStateCursor = savedState;
    do {
      unitBufferName = *bufferNameCursor;
      bufferNameCursor = bufferNameCursor + 1;
      if (boundArrayBuffer != unitBufferName) {
        _glBindBuffer_Exec(glContext,0x8892,unitBufferName);
        boundArrayBuffer = unitBufferName;
      }
      nextAttribIndex = attribIndex + 1;
      _glVertexAttribPointerARB_Exec
                (glContext,attribIndex,pointerStateCursor[0x41],pointerStateCursor[0x42] & 0xffff7fff,(uint)pointerStateCursor[0x42] >> 0xf & 1,
                 pointerStateCursor[0x43],pointerStateCursor[0x44]);
      pointerStateCursor = pointerStateCursor + 4;
      attribIndex = nextAttribIndex;
    } while (nextAttribIndex < 0x10);
    pointerBufferName = savedState[0xa6];
    if (boundArrayBuffer != pointerBufferName) {
      _glBindBuffer_Exec(glContext,0x8892,pointerBufferName);
      boundArrayBuffer = pointerBufferName;
    }
    _glIndexPointer_Exec(glContext,(uint)*(ushort *)(savedState + 0x81),savedState[0x82],savedState[0x83]);
    if (boundArrayBuffer != savedState[0x84]) {
      _glBindBuffer_Exec(glContext,0x8892,savedState[0x84]);
    }
    boundElementBuffer = 0;
    if (*(int *)(vertexArrayState + 0x35c) != 0) {
      boundElementBuffer = *(int *)(*(int *)(vertexArrayState + 0x35c) + 4);
    }
    if (boundElementBuffer != savedState[0x85]) {
      _glBindBuffer_Exec(glContext,0x8893,savedState[0x85]);
    }
    _glVertexArrayRangeEXT_Exec(glContext,savedState[0xa9],savedState[0xaa]);
    *(int *)(glContext + 0x53d8) = savedState[0xad] + -0x84c0;
    if (*(int *)(glContext + 0x4988) != 0) {
      _glUnlockArraysEXT_Exec(glContext);
    }
    if (savedState[0xac] != 0) {
      _glLockArraysEXT_Exec(glContext,savedState[0xab],savedState[0xac]);
    }
  }
  return;
}

/* _gleAddClientAttribElem @ 0xc7034 (120 bytes) */
void _gleAddClientAttribElem(glContext, clientAttribBit)
  int glContext;
  undefined4 clientAttribBit;
{
  int *attribStackSlot;
  undefined4 *attribElem;
  
  attribElem = (undefined4 *)_malloc(0x2c0);
  if (attribElem == (undefined4 *)0x0) {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x505;
    }
  }
  else {
    *attribElem = clientAttribBit;
    ((void (*)())_gleGetClientAttrib)(glContext,clientAttribBit,attribElem + 1);
    attribStackSlot = *(int **)(glContext + 0x5140);
    attribElem[0xaf] = *attribStackSlot;
    *attribStackSlot = (int)attribElem;
  }
  return;
}

/* _gleRemoveClientAttribElem @ 0xc70ac (56 bytes) */
void _gleRemoveClientAttribElem(glContext, attribElem)
  undefined4 glContext;
  undefined4 *attribElem;
{
  ((void (*)())_gleSetClientAttrib)(glContext,*attribElem,attribElem + 1);
  _free(attribElem);
  return;
}

/* _gleCreatePluginBuffer @ 0xc70e4 (124 bytes) */
void _gleCreatePluginBuffer(glContext, bufferRecord)
  int glContext;
  int bufferRecord;
{
  int *rendererCallbacks;
  undefined4 *rendererHandlePtr;
  int rendererRecordCursor;
  int loopIndex;
  int rendererSlot;
  
  rendererRecordCursor = glContext + 0x10000;
  loopIndex = 0;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    rendererSlot = bufferRecord;
    do {
      rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
      rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
      rendererRecordCursor = rendererRecordCursor + 0x2e0;
      loopIndex = loopIndex + 1;
      (**(code **)(*rendererCallbacks + 0x1d4))(*rendererHandlePtr,rendererSlot,bufferRecord + 0x20,rendererSlot + 0x38);
      rendererSlot = rendererSlot + 4;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  return;
}

/* _gleFreeBufferObject @ 0xc7160 (168 bytes) */
void _gleFreeBufferObject(glContext, bufferObject)
  int glContext;
  int bufferObject;
{
  int *rendererFuncTablePtr;
  undefined4 *rendererStatePtr;
  int rendererRecordCursor;
  int loopIndex;
  int handleCursor;
  
  rendererRecordCursor = glContext + 0x10000;
  loopIndex = 0;
  handleCursor = bufferObject;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    do {
      rendererFuncTablePtr = (int *)(rendererRecordCursor + -0x777c);
      loopIndex = loopIndex + 1;
      rendererStatePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
      rendererRecordCursor = rendererRecordCursor + 0x2e0;
      (**(code **)(*rendererFuncTablePtr + 0x1d8))(*rendererStatePtr,*(undefined4 *)(handleCursor + 0x10));
      *(undefined4 *)(handleCursor + 0x10) = 0;
      handleCursor = handleCursor + 4;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  if (*(vm_address_t *)(bufferObject + 0x30) != 0) {
    _vm_deallocate(*(vm_map_t *)PTR_00112034,*(vm_address_t *)(bufferObject + 0x30),
                   *(vm_size_t *)(bufferObject + 0x38));
  }
  _gleVecFree(bufferObject);
  return;
}

/* _gleCreateBufferObject @ 0xc7208 (212 bytes) */
int _gleCreateBufferObject(glContext, name)
  int glContext;
  undefined4 name;
{
  undefined *freeBufferObject;
  undefined4 *slotCursor;
  undefined4 *bufferObject;
  int remaining;
  int loopIndex;
  
  bufferObject = (undefined4 *)_gleVecAlloc((uint)*(byte *)(glContext + 0x85a4) * 4 + 0x48);
  freeBufferObject = PTR__gleFreeBufferObject_00110a1c;
  bufferObject[0xd] = 0;
  bufferObject[2] = 1;
  bufferObject[3] = freeBufferObject;
  *bufferObject = 0;
  *(undefined1 *)(bufferObject + 0x11) = 0;
  bufferObject[0x10] = 0;
  bufferObject[0xc] = 0;
  bufferObject[0xe] = 0;
  *(undefined2 *)(bufferObject + 0xf) = 0x88e4;
  remaining = 8;
  *(undefined2 *)((int)bufferObject + 0x3e) = 0x88ba;
  bufferObject[1] = name;
  slotCursor = bufferObject + 4;
  do {
    *slotCursor = 0;
    slotCursor = slotCursor + 1;
    remaining = remaining + -1;
  } while (remaining != 0);
  loopIndex = 0;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    slotCursor = bufferObject + 0x12;
    do {
      *slotCursor = 0xffffffff;
      loopIndex = loopIndex + 1;
      slotCursor = slotCursor + 1;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  return (int)bufferObject;
}

/* _gleBindBufferObject @ 0xc72dc (460 bytes) */
void _gleBindBufferObject(glContext, target, bufferName)
  int glContext;
  uint target;
  int bufferName;
{
  bool noBuffer;
  undefined4 copiedWord;
  int bufferObject;
  int clientState;
  undefined4 *dstCursor;
  undefined4 *dstCursor2;
  int loopIndex;
  undefined4 *srcCursor;
  int bufferHashTable;
  int oldBufferObject;
  
  clientState = *(int *)(glContext + 0x4a60);
  bufferHashTable = *(int *)(glContext + 0x5148) + 0x701c;
  if (bufferName == 0) {
    bufferObject = 0;
    noBuffer = true;
  }
  else {
    bufferObject = _gleLookupHashObject(bufferHashTable,bufferName);
    noBuffer = false;
    if (bufferObject == 0) {
      bufferObject = ((int (*)())_gleCreateBufferObject)(glContext,bufferName);
      ((void (*)())_gleCreatePluginBuffer)(glContext,bufferObject + 0x10);
      _gleAddHashNameAndObject(glContext,bufferHashTable,bufferObject);
      noBuffer = bufferObject == 0;
    }
    *(int *)(bufferObject + 8) = *(int *)(bufferObject + 8) + 1;
  }
  if (target == 0x8893) {
    oldBufferObject = *(int *)(clientState + 0x35c);
    *(int *)(clientState + 0x35c) = bufferObject;
    if (noBuffer) {
      loopIndex = 0;
      if (bufferObject < (int)(uint)*(byte *)(glContext + 0x85a4)) {
        dstCursor = (undefined4 *)(clientState + 0x460);
        do {
          *dstCursor = 0;
          loopIndex = loopIndex + 1;
          dstCursor = dstCursor + 0x23;
        } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
      }
    }
    else {
      loopIndex = 0;
      if (*(char *)(glContext + 0x85a4) != '\0') {
        dstCursor2 = (undefined4 *)(clientState + 0x460);
        srcCursor = (undefined4 *)(bufferObject + 0x10);
        do {
          copiedWord = *srcCursor;
          loopIndex = loopIndex + 1;
          srcCursor = srcCursor + 1;
          *dstCursor2 = copiedWord;
          dstCursor2 = dstCursor2 + 0x23;
        } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
      }
    }
    goto syncPluginBufferIfBound;
  }
  if (0x8893 < target) {
    if (target == 0x88eb) {
      oldBufferObject = *(int *)(glContext + 0x4a68);
      *(int *)(glContext + 0x4a68) = bufferObject;
      goto syncPluginBufferIfBound;
    }
    if (target == 0x88ec) {
      oldBufferObject = *(int *)(glContext + 0x4a6c);
      *(int *)(glContext + 0x4a6c) = bufferObject;
      goto syncPluginBufferIfBound;
    }
  }
  oldBufferObject = *(int *)(clientState + 0x358);
  *(int *)(clientState + 0x358) = bufferObject;
syncPluginBufferIfBound:
  if ((!noBuffer) && (*(int *)(bufferObject + 0x40) != 0)) {
    ((double (*)())_gleSynchronizePluginBuffer)(glContext,bufferObject + 0x10);
  }
  if ((oldBufferObject != 0) && (clientState = *(int *)(oldBufferObject + 8) + -1, *(int *)(oldBufferObject + 8) = clientState, clientState == 0)) {
    ((void (*)())_gleFreeBufferObject)(glContext,oldBufferObject);
    return;
  }
  return;
}

/* _gleOrphanBufferData @ 0xc74a8 (1088 bytes) */
void _gleOrphanBufferData(glContext, bufferObject, size, usage)
  int glContext;
  undefined4 *bufferObject;
  int size;
  uint usage;
{
  int *rendererDispatch;
  bool allIdle;
  bool previousIdle;
  int bucketSentinel;
  int bucketNode;
  int rendererCursor;
  int listPrev;
  undefined4 orphanTable;
  undefined4 rendererName;
  undefined4 storagePtr;
  undefined4 nodeNext;
  undefined4 copiedWord;
  undefined4 spareNode;
  int *newNode;
  int *candidateNode;
  uint orphanSize;
  int bucketEntry;
  int nextIndex;
  int bucketOffset;
  int initOffset;
  int spareNodeSlot;
  int loopIndex2;
  int listHead;
  int bucket;
  int cachedBytes;
  int newestOrphan;
  int loopIndex;
  undefined4 *srcCursor;
  undefined4 *nameCursor;
  undefined4 *prevNode;
  undefined4 *rendererStateCursor;
  undefined4 *bucketTail;
  int tableBase;
  int *nameDstCursor;
  int *rendererDispatch2;
  undefined4 *rendererHandlePtr;
  undefined4 *rendererHandlePtr2;
  undefined4 *nameCursor2;
  int rendererCursorBase;
  int sizeBucketOffset;
  int orphanCount;
  int remaining;
  
  if (*(int *)(glContext + 0x7484) == 0) {
    orphanTable = _gleVecAlloc(0x1800);
    remaining = 0x80;
    *(undefined4 *)(glContext + 0x7484) = orphanTable;
    initOffset = 0;
    do {
      tableBase = *(int *)(glContext + 0x7484);
      bucketEntry = tableBase + initOffset;
      bucketSentinel = bucketEntry + 0x14;
      *(undefined4 *)(bucketEntry + 0x28) = 0;
      *(int *)(bucketEntry + 0x20) = bucketSentinel;
      *(int *)(bucketEntry + 0x1c) = bucketSentinel;
      *(int *)(bucketEntry + 0x18) = bucketSentinel;
      *(undefined4 *)(bucketEntry + 0x24) = 0;
      *(int *)(bucketEntry + 0x14) = bucketSentinel;
      *(undefined4 *)(bucketEntry + 0x10) = 0;
      *(undefined4 *)(tableBase + initOffset) = 0;
      initOffset = initOffset + 0x30;
      *(undefined4 *)(bucketEntry + 4) = 0;
      *(undefined4 *)(bucketEntry + 8) = 0;
      *(undefined4 *)(bucketEntry + 0xc) = 0;
      remaining = remaining + -1;
    } while (remaining != 0);
    spareNode = _gleVecAlloc((uint)*(byte *)(glContext + 0x85a4) * 4 + 0x1c);
    *(undefined4 *)(glContext + 0x7464) = spareNode;
  }
  if (bufferObject[8] != 0) {
    newNode = *(int **)(glContext + 0x7464);
    if (newNode == (int *)0x0) {
      newNode = (int *)_gleVecAlloc((uint)*(byte *)(glContext + 0x85a4) * 4 + 0x1c);
    }
    else {
      *(undefined4 *)(glContext + 0x7464) = 0;
    }
    loopIndex = 0;
    if (*(char *)(glContext + 0x85a4) != '\0') {
      rendererCursorBase = glContext + 0x10000;
      nameDstCursor = newNode + 7;
      srcCursor = bufferObject;
      do {
        rendererDispatch = (int *)(rendererCursorBase + -0x777c);
        copiedWord = *srcCursor;
        loopIndex = loopIndex + 1;
        srcCursor = srcCursor + 1;
        rendererHandlePtr = (undefined4 *)(rendererCursorBase + -0x7a54);
        rendererCursorBase = rendererCursorBase + 0x2e0;
        (**(code **)(*rendererDispatch + 0x1e8))(*rendererHandlePtr,copiedWord,nameDstCursor);
        nameDstCursor = nameDstCursor + 1;
      } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
    }
    newNode[4] = bufferObject[8];
    newNode[5] = bufferObject[9];
    *(undefined2 *)(newNode + 6) = *(undefined2 *)(bufferObject + 0xb);
    bufferObject[9] = 0;
    bufferObject[8] = 0;
    orphanSize = newNode[5];
    bucketOffset = (orphanSize >> 0xc & 0x7f) * 0x30;
    newestOrphan = *(int *)(glContext + 0x7474);
    bucketSentinel = *(int *)(glContext + 0x7484) + bucketOffset;
    newNode[3] = newestOrphan;
    bucketTail = *(undefined4 **)(bucketSentinel + 0x18);
    *(int **)(newestOrphan + 8) = newNode;
    newNode[1] = (int)bucketTail;
    *bucketTail = newNode;
    newNode[2] = glContext + 0x7468;
    *newNode = bucketSentinel + 0x14;
    cachedBytes = *(int *)(glContext + 0x7454);
    orphanCount = *(int *)(glContext + 0x7458);
    *(int **)(bucketSentinel + 0x18) = newNode;
    *(int **)(glContext + 0x7474) = newNode;
    *(uint *)(glContext + 0x7454) = cachedBytes + orphanSize;
    *(int *)(glContext + 0x7458) = orphanCount + 1;
    *(int *)(bucketOffset + *(int *)(glContext + 0x7484)) =
         *(int *)(bucketOffset + *(int *)(glContext + 0x7484)) + newNode[5];
    bucketOffset = bucketOffset + *(int *)(glContext + 0x7484);
    *(int *)(bucketOffset + 4) = *(int *)(bucketOffset + 4) + 1;
  }
  sizeBucketOffset = (size + 0xfffU >> 0xc & 0x7f) * 0x30;
  bucket = sizeBucketOffset + *(int *)(glContext + 0x7484);
  candidateNode = *(int **)(bucket + 0x14);
  while( true ) {
    if (candidateNode == (int *)(bucket + 0x14)) goto reuseOrAllocateBucketNode;
    if ((*(ushort *)(candidateNode + 6) == usage) && ((size + 0xfffU & 0xfffff000) == candidateNode[5]))
    break;
    candidateNode = (int *)*candidateNode;
  }
  loopIndex = 0;
  if (*(char *)(glContext + 0x85a4) == '\0') goto unlinkCandidateNode;
  nameCursor2 = candidateNode + 7;
  rendererStateCursor = (undefined4 *)(glContext + 0x85ac);
  previousIdle = true;
  do {
    allIdle = false;
    if ((previousIdle) && (bucketSentinel = (**(code **)(glContext + 0x4834))(*rendererStateCursor,*nameCursor2), bucketSentinel != 0)) {
      allIdle = true;
    }
    loopIndex = loopIndex + 1;
    rendererStateCursor = rendererStateCursor + 0xb8;
    nameCursor2 = nameCursor2 + 1;
    previousIdle = allIdle;
  } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  if (allIdle) {
unlinkCandidateNode:
    listPrev = candidateNode[3];
    prevNode = (undefined4 *)candidateNode[1];
    nodeNext = *candidateNode;
    *(int *)(listPrev + 8) = candidateNode[2];
    *prevNode = nodeNext;
    listHead = candidateNode[2];
    storagePtr = candidateNode[4];
    *(undefined4 **)(*candidateNode + 4) = prevNode;
    *(int *)(listHead + 0xc) = listPrev;
    candidateNode[2] = (int)candidateNode;
    candidateNode[3] = (int)candidateNode;
    *candidateNode = (int)candidateNode;
    candidateNode[1] = (int)candidateNode;
    bufferObject[8] = storagePtr;
    bufferObject[9] = candidateNode[5];
    *(undefined2 *)(bufferObject + 0xb) = *(undefined2 *)(candidateNode + 6);
    if (*(char *)(glContext + 0x85a4) != '\0') {
      nameCursor = candidateNode + 7;
      rendererCursor = glContext + 0x10000;
      loopIndex2 = 0;
      do {
        nextIndex = loopIndex2 + 1;
        bufferObject[loopIndex2 + 0xe] = bufferObject[loopIndex2 + 0xe] | 3;
        rendererDispatch2 = (int *)(rendererCursor + -0x777c);
        rendererName = *nameCursor;
        nameCursor = nameCursor + 1;
        rendererHandlePtr2 = (undefined4 *)(rendererCursor + -0x7a54);
        rendererCursor = rendererCursor + 0x2e0;
        (**(code **)(*rendererDispatch2 + 0x1ec))(*rendererHandlePtr2,bufferObject[loopIndex2],rendererName);
        loopIndex2 = nextIndex;
      } while (nextIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
    }
    *(int *)(glContext + 0x7454) = *(int *)(glContext + 0x7454) - candidateNode[5];
    *(int *)(glContext + 0x745c) = *(int *)(glContext + 0x745c) + 1;
    *(int *)(glContext + 0x7458) = *(int *)(glContext + 0x7458) + -1;
    spareNodeSlot = *(int *)(glContext + 0x7464);
    *(int *)(sizeBucketOffset + *(int *)(glContext + 0x7484)) =
         *(int *)(sizeBucketOffset + *(int *)(glContext + 0x7484)) - candidateNode[5];
    bucketNode = sizeBucketOffset + *(int *)(glContext + 0x7484);
    *(int *)(bucketNode + 4) = *(int *)(bucketNode + 4) + -1;
    sizeBucketOffset = sizeBucketOffset + *(int *)(glContext + 0x7484);
    *(int *)(sizeBucketOffset + 8) = *(int *)(sizeBucketOffset + 8) + 1;
    if (spareNodeSlot == 0) {
      *(int **)(glContext + 0x7464) = candidateNode;
    }
    else {
      _gleVecFree(candidateNode);
    }
  }
  else {
reuseOrAllocateBucketNode:
    if (candidateNode != (int *)0x0) {
      sizeBucketOffset = sizeBucketOffset + *(int *)(glContext + 0x7484);
      *(int *)(sizeBucketOffset + 0xc) = *(int *)(sizeBucketOffset + 0xc) + 1;
      *(int *)(glContext + 0x7460) = *(int *)(glContext + 0x7460) + 1;
    }
  }
  if (0x4000000 < *(int *)(glContext + 0x7454)) {
    ((void (*)())_gleCleanupOrphans)(glContext);
    return;
  }
  return;
}

/* _gleCleanupOrphans @ 0xc78e8 (300 bytes) */
void _gleCleanupOrphans(glContext)
  int glContext;
{
  int *rendererDispatch;
  undefined4 *rendererHandlePtr;
  int rendererName;
  int cachedBytes;
  int nodeLink;
  int bucketOffset;
  int rendererCursor;
  int *nameCursor;
  int *nodePrev;
  int orphanSize;
  int nodeListHead;
  int loopIndex;
  int *oldestOrphan;
  
  oldestOrphan = *(int **)(glContext + 0x7470);
  cachedBytes = *(int *)(glContext + 0x7454);
  while (0x4000000 < cachedBytes) {
    loopIndex = 0;
    if (*(char *)(glContext + 0x85a4) != '\0') {
      nameCursor = oldestOrphan + 7;
      rendererCursor = glContext + 0x10000;
      do {
        rendererDispatch = (int *)(rendererCursor + -0x777c);
        loopIndex = loopIndex + 1;
        rendererName = *nameCursor;
        nameCursor = nameCursor + 1;
        rendererHandlePtr = (undefined4 *)(rendererCursor + -0x7a54);
        rendererCursor = rendererCursor + 0x2e0;
        (**(code **)(*rendererDispatch + 0x1f8))(*rendererHandlePtr,rendererName);
      } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
      cachedBytes = *(int *)(glContext + 0x7454);
    }
    orphanSize = oldestOrphan[5];
    *(int *)(glContext + 0x7458) = *(int *)(glContext + 0x7458) + -1;
    *(int *)(glContext + 0x7454) = cachedBytes - orphanSize;
    bucketOffset = ((uint)oldestOrphan[5] >> 0xc & 0x7f) * 0x30;
    *(int *)(bucketOffset + *(int *)(glContext + 0x7484)) =
         *(int *)(bucketOffset + *(int *)(glContext + 0x7484)) - oldestOrphan[5];
    bucketOffset = bucketOffset + *(int *)(glContext + 0x7484);
    *(int *)(bucketOffset + 4) = *(int *)(bucketOffset + 4) + -1;
    nodeListHead = oldestOrphan[3];
    nodePrev = (int *)oldestOrphan[1];
    nodeLink = *oldestOrphan;
    *(int *)(nodeListHead + 8) = oldestOrphan[2];
    *nodePrev = nodeLink;
    nodeLink = *oldestOrphan;
    *(int *)(oldestOrphan[2] + 0xc) = nodeListHead;
    *(int **)(nodeLink + 4) = nodePrev;
    oldestOrphan[2] = (int)oldestOrphan;
    oldestOrphan[3] = (int)oldestOrphan;
    *oldestOrphan = (int)oldestOrphan;
    oldestOrphan[1] = (int)oldestOrphan;
    _gleVecFree(oldestOrphan);
    oldestOrphan = *(int **)(glContext + 0x7470);
    cachedBytes = *(int *)(glContext + 0x7454);
  }
  return;
}

/* _gleSynchronizePluginBuffers @ 0xc7a14 (204 bytes) */
void _gleSynchronizePluginBuffers(glContext)
  int glContext;
{
  int clientStateThenElementBuffer;
  int pixelUnpackBuffer;
  int pixelPackBuffer;
  int arrayBuffer;
  
  clientStateThenElementBuffer = *(int *)(glContext + 0x4a60);
  arrayBuffer = *(int *)(clientStateThenElementBuffer + 0x358);
  if ((arrayBuffer != 0) && (*(int *)(arrayBuffer + 0x40) != 0)) {
    ((double (*)())_gleSynchronizePluginBuffer)(glContext,arrayBuffer + 0x10);
  }
  clientStateThenElementBuffer = *(int *)(clientStateThenElementBuffer + 0x35c);
  if ((clientStateThenElementBuffer != 0) && (*(int *)(clientStateThenElementBuffer + 0x40) != 0)) {
    ((double (*)())_gleSynchronizePluginBuffer)(glContext,clientStateThenElementBuffer + 0x10);
  }
  pixelPackBuffer = *(int *)(glContext + 0x4a68);
  if ((pixelPackBuffer != 0) && (*(int *)(pixelPackBuffer + 0x40) != 0)) {
    ((double (*)())_gleSynchronizePluginBuffer)(glContext,pixelPackBuffer + 0x10);
  }
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  if ((pixelUnpackBuffer != 0) && (*(int *)(pixelUnpackBuffer + 0x40) != 0)) {
    ((double (*)())_gleSynchronizePluginBuffer)(glContext,pixelUnpackBuffer + 0x10);
    return;
  }
  return;
}

/* _gleSynchronizePluginBuffer @ 0xc7ae0 (160 bytes) */
double _gleSynchronizePluginBuffer(glContext, bufferObject)
  int glContext;
  int bufferObject;
{
  int rendererRecord;
  uint loopIndex;
  int handleOffset;
  
  loopIndex = 0;
  handleOffset = 0;
  if (*(byte *)(glContext + 0x85a4) != 0) {
    do {
      handleOffset = loopIndex * 4;
      if (*(int *)(bufferObject + 0x30) == *(int *)(handleOffset + *(int *)(glContext + 0x5148) + 0x8054)) break;
      loopIndex = loopIndex + 1;
      handleOffset = loopIndex * 4;
    } while (loopIndex < *(byte *)(glContext + 0x85a4));
  }
  rendererRecord = loopIndex * 0x2e0 + glContext;
  (**(code **)(*(int *)(rendererRecord + 0x8884) + 0x1e4))
            (*(undefined4 *)(rendererRecord + 0x85ac),*(undefined4 *)(handleOffset + bufferObject));
  *(undefined4 *)(bufferObject + 0x30) = 0;
  return;
}

/* _gleReclaimBufferObjectResources @ 0xc7b80 (248 bytes) */
void _gleReclaimBufferObjectResources(glContext)
  int glContext;
{
  int *rendererFuncs;
  undefined4 *rendererContext;
  int sharedStateThenClientState;
  int *nextBucket;
  uint loopIndex;
  int *bucketSlotThenBufferObject;
  int rendererBase;
  int *bufferWordCursor;
  
  sharedStateThenClientState = *(int *)(glContext + 0x5148);
  bucketSlotThenBufferObject = (int *)(sharedStateThenClientState + 0x701c);
  do {
    nextBucket = bucketSlotThenBufferObject + 1;
    for (bucketSlotThenBufferObject = (int *)*bucketSlotThenBufferObject; bucketSlotThenBufferObject != (int *)0x0; bucketSlotThenBufferObject = (int *)*bucketSlotThenBufferObject) {
      if (bucketSlotThenBufferObject[2] == 1) {
        if (bucketSlotThenBufferObject[0x10] != 0) {
          ((double (*)())_gleSynchronizePluginBuffer)(glContext,bucketSlotThenBufferObject + 4);
        }
        loopIndex = 0;
        if (*(char *)(glContext + 0x85a4) != '\0') {
          rendererBase = glContext + 0x10000;
          bufferWordCursor = bucketSlotThenBufferObject;
          do {
            rendererFuncs = (int *)(rendererBase + -0x777c);
            loopIndex = loopIndex + 1;
            rendererContext = (undefined4 *)(rendererBase + -0x7a54);
            rendererBase = rendererBase + 0x2e0;
            (**(code **)(*rendererFuncs + 0x1e0))(*rendererContext,*(undefined4 *)((int)bufferWordCursor + 0x10));
            *(uint *)((int)bufferWordCursor + 0x48) = *(uint *)((int)bufferWordCursor + 0x48) | 1;
            bufferWordCursor = (int *)((int)bufferWordCursor + 4);
          } while (loopIndex < *(byte *)(glContext + 0x85a4));
        }
      }
    }
    bucketSlotThenBufferObject = nextBucket;
  } while (nextBucket <= (int *)(sharedStateThenClientState + 0x8018));
  sharedStateThenClientState = *(int *)(glContext + 0x4a60);
  *(undefined4 *)(sharedStateThenClientState + 0x350) = *(undefined4 *)(sharedStateThenClientState + 0x350);
  *(uint *)(sharedStateThenClientState + 0x354) = *(uint *)(sharedStateThenClientState + 0x354) | 0x10;
  return;
}

/* _OffsetLimitImage3D @ 0xc7c78 (408 bytes) */
int _OffsetLimitImage3D(pixelStore, width, height, depth, format, type, baseOffset, skipImages)
  int *pixelStore;
  int width;
  int height;
  int depth;
  undefined4 format;
  int type;
  int baseOffset;
  int skipImages;
{
  uint bitCountOrAlignmentRemainder;
  uint rowStride;
  int skipRows;
  int alignment;
  int skipPixels;
  int imageHeight;
  int pixelBytesThenLimitOffset;
  int rowLength;
  
  skipRows = pixelStore[2];
  rowLength = *pixelStore;
  imageHeight = pixelStore[1];
  alignment = pixelStore[5];
  skipPixels = pixelStore[3];
  if (type == 0x1a00) {
    if (rowLength < 1) {
      rowLength = width;
    }
    if (imageHeight < 1) {
      imageHeight = height;
    }
    bitCountOrAlignmentRemainder = rowLength + 7;
    rowStride = ((int)bitCountOrAlignmentRemainder >> 3) + (uint)((int)bitCountOrAlignmentRemainder < 0 && (bitCountOrAlignmentRemainder & 7) != 0);
    bitCountOrAlignmentRemainder = rowStride & alignment - 1U;
    if (bitCountOrAlignmentRemainder != 0) {
      rowStride = rowStride + (alignment - bitCountOrAlignmentRemainder);
    }
    bitCountOrAlignmentRemainder = skipPixels + width + 7;
    pixelBytesThenLimitOffset = baseOffset + imageHeight * rowStride * (skipImages + depth + -1) + rowStride * (skipRows + height + -1) +
            ((int)bitCountOrAlignmentRemainder >> 3) + (uint)((int)bitCountOrAlignmentRemainder < 0 && (bitCountOrAlignmentRemainder & 7) != 0);
  }
  else {
    pixelBytesThenLimitOffset = _glePixelBytes(format,type);
    if ((((rowLength == 0 && imageHeight == 0) && skipPixels == 0) && skipRows == 0) && skipPixels == 0) {
      rowStride = _gleRowBytes(format,type,width);
      bitCountOrAlignmentRemainder = rowStride & alignment - 1U;
      if (bitCountOrAlignmentRemainder != 0) {
        rowStride = rowStride + (alignment - bitCountOrAlignmentRemainder);
      }
      pixelBytesThenLimitOffset = depth * height * rowStride;
    }
    else {
      if (rowLength < 1) {
        rowLength = width;
      }
      if (imageHeight < 1) {
        imageHeight = height;
      }
      rowStride = _gleRowBytes(format,type,rowLength);
      bitCountOrAlignmentRemainder = rowStride & alignment - 1U;
      if (bitCountOrAlignmentRemainder != 0) {
        rowStride = rowStride + (alignment - bitCountOrAlignmentRemainder);
      }
      pixelBytesThenLimitOffset = pixelBytesThenLimitOffset * (skipPixels + width);
      baseOffset = baseOffset + imageHeight * rowStride * (skipImages + depth + -1) + rowStride * (skipRows + height + -1);
    }
    pixelBytesThenLimitOffset = baseOffset + pixelBytesThenLimitOffset;
  }
  return pixelBytesThenLimitOffset;
}

/* _gleOffsetLimitImage3D @ 0xc7e10 (8 bytes) */
int _gleOffsetLimitImage3D(pixelStore, width, height, depth, format, type, offset)
  int pixelStore;
  undefined4 width;
  undefined4 height;
  undefined4 depth;
  undefined4 format;
  undefined4 type;
  undefined4 offset;
{
  return ((int (*)())_OffsetLimitImage3D)(pixelStore,width,height,depth,format,type,offset,
                      *(undefined4 *)(pixelStore + 0x10));
}

/* _gleOffsetLimitImage @ 0xc7e18 (28 bytes) */
int _gleOffsetLimitImage(pixelStore, width, height, format, type, offset)
  undefined4 pixelStore;
  undefined4 width;
  undefined4 height;
  undefined4 format;
  undefined4 type;
  undefined4 offset;
{
  return ((int (*)())_OffsetLimitImage3D)(pixelStore,width,height,1,format,type,offset,0);
}

/* _gleFreeCopyContextData @ 0xc7e38 (104 bytes) */
int _gleFreeCopyContextData(copyContextData)
  int copyContextData;
{
  if (*(int *)(copyContextData + 8) != 0) {
    _free(*(int *)(copyContextData + 8));
  }
  if (*(int *)(copyContextData + 0xc) != 0) {
    _free(*(int *)(copyContextData + 0xc));
  }
  if (*(int *)(copyContextData + 0x10) != 0) {
    _free(*(int *)(copyContextData + 0x10));
    return;
  }
  return;
}

/* _gleSwitchToRenderer @ 0xc7ea0 (564 bytes) */
int _gleSwitchToRenderer(glContext, rendererIndex)
  int glContext;
  uint rendererIndex;
{
  undefined4 rendererHandle;
  uint framebufferFlagThenEmptySlotMaskThenDispatchMask;
  int rendererRecordThenRemainingThenFinishSlot;
  undefined *finishFunc;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  uint dirtyWord3ThenDispatchFlags;
  uint dispatchSlotWord;
  undefined4 *dirtyFlagWords;
  
  rendererRecordThenRemainingThenFinishSlot = rendererIndex * 0x2e0 + glContext;
  rendererHandle = *(undefined4 *)(rendererRecordThenRemainingThenFinishSlot + 0x85ac);
  *(int *)(glContext + 0x468c) = rendererRecordThenRemainingThenFinishSlot + 0x85b0;
  *(undefined4 *)(glContext + 0x4688) = rendererHandle;
  dirtyFlagWords = (undefined4 *)(glContext + 0x310);
  _memcpy(glContext + 0x4754,*(int *)(rendererRecordThenRemainingThenFinishSlot + 0x8884) + 0x114,0xf4);
  (**(code **)(glContext + 0x4784))
            (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,glContext + 0x471c);
  dirtyWord3ThenDispatchFlags = *(uint *)(glContext + 0x31c) | 0x7ffffff;
  *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 0x3ffffff;
  *(uint *)(glContext + 0x318) = *(uint *)(glContext + 0x318) | 0xfffffffd;
  *(uint *)(glContext + 0x31c) = dirtyWord3ThenDispatchFlags;
  *(undefined4 *)(glContext + 800) = 0xffffffff;
  *(undefined4 *)(glContext + 0x310) = 0xffffffff;
  dirtyWord3ThenDispatchFlags = (**(code **)(glContext + 0x4788))
                    (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,dirtyFlagWords,incomingR6,incomingR7,incomingR8,dirtyWord3ThenDispatchFlags);
  rendererRecordThenRemainingThenFinishSlot = 0x13;
  do {
    *dirtyFlagWords = 0;
    dirtyFlagWords = dirtyFlagWords + 1;
    rendererRecordThenRemainingThenFinishSlot = rendererRecordThenRemainingThenFinishSlot + -1;
  } while (rendererRecordThenRemainingThenFinishSlot != 0);
  framebufferFlagThenEmptySlotMaskThenDispatchMask = (dirtyWord3ThenDispatchFlags ^ 8) >> 3 & 1;
  if (framebufferFlagThenEmptySlotMaskThenDispatchMask != *(byte *)(glContext + 0x759d)) {
    *(char *)(glContext + 0x759d) = (char)framebufferFlagThenEmptySlotMaskThenDispatchMask;
    ((void (*)())_gleUpdateFramebufferOperationFuncs)(glContext);
  }
  if ((dirtyWord3ThenDispatchFlags & 4) == 0) {
    dirtyWord3ThenDispatchFlags = dirtyWord3ThenDispatchFlags & 0xfffffffe;
  }
  if ((rendererIndex == *(byte *)(glContext + 0x85a5)) && (*(char *)(glContext + 0x85a7) != '\x01')) {
    framebufferFlagThenEmptySlotMaskThenDispatchMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x938) == 0);
    *(undefined **)
     ((*(uint *)(glContext + 0x4680) & framebufferFlagThenEmptySlotMaskThenDispatchMask | *(uint *)(glContext + 0x4684) & ~framebufferFlagThenEmptySlotMaskThenDispatchMask) + 0x938) =
         PTR__glSwap_RevertExec_00112128;
    framebufferFlagThenEmptySlotMaskThenDispatchMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x168) == 0);
    *(undefined **)
     ((*(uint *)(glContext + 0x4680) & framebufferFlagThenEmptySlotMaskThenDispatchMask | *(uint *)(glContext + 0x4684) & ~framebufferFlagThenEmptySlotMaskThenDispatchMask) + 0x168) =
         PTR__glFlush_RevertExec_00112124;
    dispatchSlotWord = *(uint *)(glContext + 0x4684);
    framebufferFlagThenEmptySlotMaskThenDispatchMask = *(uint *)(glContext + 0x4680);
    rendererRecordThenRemainingThenFinishSlot = *(int *)(dispatchSlotWord + 0x164);
    finishFunc = PTR__glFinish_RevertExec_00112120;
  }
  else {
    framebufferFlagThenEmptySlotMaskThenDispatchMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x938) == 0);
    *(undefined **)
     ((*(uint *)(glContext + 0x4680) & framebufferFlagThenEmptySlotMaskThenDispatchMask | *(uint *)(glContext + 0x4684) & ~framebufferFlagThenEmptySlotMaskThenDispatchMask) + 0x938) =
         PTR__glSwap_Exec_0011211c;
    framebufferFlagThenEmptySlotMaskThenDispatchMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x168) == 0);
    *(undefined **)
     ((*(uint *)(glContext + 0x4680) & framebufferFlagThenEmptySlotMaskThenDispatchMask | *(uint *)(glContext + 0x4684) & ~framebufferFlagThenEmptySlotMaskThenDispatchMask) + 0x168) =
         PTR__glFlush_Exec_00112118;
    dispatchSlotWord = *(uint *)(glContext + 0x4684);
    framebufferFlagThenEmptySlotMaskThenDispatchMask = *(uint *)(glContext + 0x4680);
    rendererRecordThenRemainingThenFinishSlot = *(int *)(dispatchSlotWord + 0x164);
    finishFunc = PTR__glFinish_Exec_00112114;
  }
  *(undefined **)((framebufferFlagThenEmptySlotMaskThenDispatchMask & -(uint)(rendererRecordThenRemainingThenFinishSlot == 0) | dispatchSlotWord & ~-(uint)(rendererRecordThenRemainingThenFinishSlot == 0)) + 0x164) = finishFunc;
  return dirtyWord3ThenDispatchFlags;
}

/* _gleRecoverySaveState @ 0xc80d4 (280 bytes) */
double _gleRecoverySaveState(glContext, recoveryStateBuffer)
  int glContext;
  int *recoveryStateBuffer;
{
  int savedUnitWord;
  int loopIndex;
  int *saveCursor;
  int unitState;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  *(undefined1 *)(recoveryStateBuffer + 0x12) = *(undefined1 *)(glContext + 0x3128);
  if (*(char *)(recoveryStateBuffer + 0x12) != '\0') {
    _glDisable_Exec(glContext,0xb71);
  }
  *(undefined1 *)((int)recoveryStateBuffer + 0x4a) = *(undefined1 *)(glContext + 0x30c6);
  if (*(char *)((int)recoveryStateBuffer + 0x4a) != '\0') {
    _glDisable_Exec(glContext,0xbc0);
  }
  loopIndex = 0;
  if (*(short *)(*(int *)(glContext + 0x468c) + 0xb4) != 0) {
    unitState = glContext + 0x3530;
    saveCursor = recoveryStateBuffer;
    do {
      savedUnitWord = *(int *)(unitState + 4);
      *saveCursor = savedUnitWord;
      saveCursor = saveCursor + 1;
      if (savedUnitWord != 0) {
        *(undefined4 *)(unitState + 4) = 0;
        _gleUpdateTextureParams(glContext,loopIndex);
      }
      loopIndex = loopIndex + 1;
      unitState = unitState + 0x7c;
    } while (loopIndex < (int)(uint)*(ushort *)(*(int *)(glContext + 0x468c) + 0xb4));
  }
  recoveryStateBuffer[0x10] = (uint)*(byte *)(glContext + 0x466c);
  forwardedFloatArg1 = (double)_glDisable_Exec(glContext,0x8804);
  if (*(int *)(glContext + 0x5430) == 0) {
    recoveryStateBuffer[0x11] = 0;
  }
  else {
    recoveryStateBuffer[0x11] = *(int *)(*(int *)(glContext + 0x5430) + 4);
    ((void (*)())_glUseProgramObjectARB_Exec)(glContext,0,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  }
                    
                    
  (**(code **)(glContext + 0x4788))
            (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,glContext + 0x310);
  return;
}

/* _gleRecoveryRestoreState @ 0xc81ec (276 bytes) */
int _gleRecoveryRestoreState(int glContext,int *savedState,double forwardedFloatArg1ThenCalleeResult,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  int savedUnitValue;
  int rendererInfo;
  int loopIndex;
  int *savedUnitCursor;
  int unitStateCursor;
  double f1AfterCall;
  
  if (*(char *)(savedState + 0x12) != '\0') {
    forwardedFloatArg1ThenCalleeResult = (double)_glEnable_Exec(glContext,0xb71);
  }
  if (*(char *)((int)savedState + 0x4a) != '\0') {
    forwardedFloatArg1ThenCalleeResult = (double)_glEnable_Exec(glContext,0xbc0);
  }
  rendererInfo = *(int *)(glContext + 0x468c);
  loopIndex = 0;
  if (*(short *)(rendererInfo + 0xb4) != 0) {
    unitStateCursor = glContext + 0x3530;
    savedUnitCursor = savedState;
    do {
      savedUnitValue = *savedUnitCursor;
      savedUnitCursor = savedUnitCursor + 1;
      if (savedUnitValue != *(int *)(unitStateCursor + 4)) {
        *(int *)(unitStateCursor + 4) = savedUnitValue;
        _gleUpdateTextureParams(glContext,loopIndex);
        rendererInfo = *(int *)(glContext + 0x468c);
        forwardedFloatArg1ThenCalleeResult = f1AfterCall;
      }
      loopIndex = loopIndex + 1;
      unitStateCursor = unitStateCursor + 0x7c;
    } while (loopIndex < (int)(uint)*(ushort *)(rendererInfo + 0xb4));
  }
  if (savedState[0x10] != (uint)*(byte *)(glContext + 0x466c)) {
    if (savedState[0x10] == 0) {
      forwardedFloatArg1ThenCalleeResult = (double)_glDisable_Exec(glContext,0x8804);
    }
    else {
      forwardedFloatArg1ThenCalleeResult = (double)_glEnable_Exec(glContext,0x8804);
    }
  }
  if (savedState[0x11] != 0) {
    ((void (*)())_glUseProgramObjectARB_Exec)(glContext,savedState[0x11],forwardedFloatArg1ThenCalleeResult,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7, floatArg8);
  }
                    
                    
  return (int)(**(code **)(glContext + 0x4788)) (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,glContext + 0x310);
}

/* _gleToggleScissorEnableState @ 0xc8300 (88 bytes) */
undefined4 _gleToggleScissorEnableState(int glContext,undefined4 scissorEnable,double floatArg1,double floatArg2)
{
  double floatArg3; double floatArg4; double floatArg5; double floatArg6; double floatArg7; double floatArg8;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  *(undefined1 *)(glContext + 0x34f0) = (undefined1)scissorEnable;
  ((void (*)())_gleUpdateViewScissorData)(glContext,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x4000000;
  (**(code **)(glContext + 0x4788))
            (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,glContext + 0x310);
  return 0;
}

/* _gleSwitchRenderersReadBuffers @ 0xc8358 (452 bytes) */
void _gleSwitchRenderersReadBuffers(glContext, rendererIndex, copyContextData)
  int glContext;
  int rendererIndex;
  int *copyContextData;
{
  int readHeightThenColorBuffer;
  int depthBuffer;
  uint dirtyBitsAfterRead;
  int readWidth;
  double f1AfterHookCall;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  undefined1 recoveryStateBuffer [80];
  undefined4 savedWord0;
  undefined4 savedWord1;
  undefined4 savedWord2;
  undefined4 savedWord3;
  undefined4 savedWord4;
  undefined4 savedWord5;
  undefined4 savedWord6;
  
  savedWord0 = *(undefined4 *)(glContext + 0x31b0);
  savedWord1 = *(undefined4 *)(0x31b4 + glContext);
  savedWord2 = *(undefined4 *)(glContext + 0x31b8);
  savedWord3 = *(undefined4 *)(glContext + 0x31bc);
  savedWord4 = *(undefined4 *)(glContext + 0x31c0);
  savedWord5 = *(undefined4 *)(glContext + 0x31c4);
  savedWord6 = *(undefined4 *)(glContext + 0x31c8);
  if (*(char *)(glContext + 0x759d) != '\0') {
    *(undefined4 *)(glContext + 0x31c4) = 1;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
    *(undefined4 *)(glContext + 0x31b0) = 0;
    *(undefined4 *)(0x31b4 + glContext) = 0;
    *(undefined4 *)(glContext + 0x31b8) = 0;
    *(undefined4 *)(glContext + 0x31bc) = 0;
    *(undefined4 *)(glContext + 0x31c0) = 0;
    *(undefined1 *)(glContext + 0x31c8) = 0;
    *(undefined1 *)(glContext + 0x31c9) = 0;
    *(undefined1 *)(glContext + 0x31ca) = 0;
    ((double (*)())_gleRecoverySaveState)(glContext,recoveryStateBuffer);
    readWidth = *(int *)(glContext + 0x1ba8);
    copyContextData[1] = readWidth;
    readHeightThenColorBuffer = *(int *)(glContext + 0x1bac);
    *copyContextData = readHeightThenColorBuffer;
    readHeightThenColorBuffer = _malloc(readWidth * readHeightThenColorBuffer * 4);
    copyContextData[2] = readHeightThenColorBuffer;
    f1AfterHookCall = (double)(**(double ( **)(int,int,int,int,int,int,int,int,int,int))(glContext + 0x46a0))
                                 (*(undefined4 *)(glContext + 0x4688), 0, 0, copyContextData[1], *copyContextData, 0x80e1, 0x8367, readHeightThenColorBuffer, 0, 0);
    if (*(int *)(rendererIndex * 0x2e0 + glContext + 0x85ec) != 0) {
      depthBuffer = _malloc(copyContextData[1] * *copyContextData * 4);
      copyContextData[4] = depthBuffer;
      f1AfterHookCall = (double)(**(double ( **)(int,int,int,int,int,int,int,int,int,int))(glContext + 0x46a0))
                                   (*(undefined4 *)(glContext + 0x4688), 0, 0, copyContextData[1], *copyContextData, 0x1902, 0x1406, depthBuffer, 0, 0);
    }
    dirtyBitsAfterRead = *(uint *)(glContext + 0x310);
    *(undefined4 *)(0x31b4 + glContext) = savedWord1;
    *(undefined4 *)(glContext + 0x31b0) = savedWord0;
    *(undefined4 *)(glContext + 0x31b8) = savedWord2;
    *(undefined4 *)(glContext + 0x31bc) = savedWord3;
    *(undefined4 *)(glContext + 0x31c0) = savedWord4;
    *(undefined4 *)(glContext + 0x31c4) = savedWord5;
    *(undefined4 *)(glContext + 0x31c8) = savedWord6;
    *(uint *)(glContext + 0x310) = dirtyBitsAfterRead | 0x200000;
    ((int (*)())_gleRecoveryRestoreState)(glContext,recoveryStateBuffer,f1AfterHookCall,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  }
  return;
}

/* _gleSwitchRenderersWriteBuffers @ 0xc851c (616 bytes) */
void _gleSwitchRenderersWriteBuffers(glContext, unusedArg2, copyContextData)
  int glContext;
  undefined4 unusedArg2;
  undefined4 *copyContextData;
{
  bool scissorWasEnabled;
  ushort savedDepthFunc;
  double saveStateResult;
  double viewportOffsetY;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  /* One 0x100-byte stock frame object at r1+0x50 (memset whole, nothing else lives in
     [0x50,0x150); recoveryStateBuffer is at r1+0x150). Words 0..2 are the scaled vertex. */
  float scaledVertex [64];
  undefined1 recoveryStateBuffer [80];
  undefined4 savedWord0;
  undefined4 savedWord1;
  undefined4 savedWord2;
  undefined4 savedWord3;
  undefined4 savedWord4;
  undefined4 savedWord5;
  undefined4 savedWord6;
  
  savedWord0 = *(undefined4 *)(glContext + 0x31cc);
  savedWord1 = *(undefined4 *)(glContext + 0x31d0);
  savedWord2 = *(undefined4 *)(glContext + 0x31d4);
  savedWord3 = *(undefined4 *)(glContext + 0x31d8);
  savedWord4 = *(undefined4 *)(glContext + 0x31dc);
  savedWord5 = *(undefined4 *)(glContext + 0x31e0);
  savedWord6 = *(undefined4 *)(glContext + 0x31e4);
  if (*(char *)(glContext + 0x759d) != '\0') {
    scissorWasEnabled = *(char *)(glContext + 0x34f0) != '\0';
    *(undefined4 *)(glContext + 0x31e0) = 1;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
    *(undefined4 *)(glContext + 0x31cc) = 0;
    *(undefined4 *)(glContext + 0x31d0) = 0;
    *(undefined4 *)(glContext + 0x31d4) = 0;
    *(undefined4 *)(glContext + 0x31d8) = 0;
    *(undefined4 *)(glContext + 0x31dc) = 0;
    *(undefined1 *)(glContext + 0x31e4) = 0;
    *(undefined1 *)(glContext + 0x31e5) = 0;
    *(undefined1 *)(glContext + 0x31e6) = 0;
    saveStateResult = (double)((double (*)())_gleRecoverySaveState)(glContext,recoveryStateBuffer);
    if (scissorWasEnabled) {
      ((undefined4 (*)())_gleToggleScissorEnableState)(glContext,0,saveStateResult,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
    }
    _memset(scaledVertex,0,0x100);
    scaledVertex[0] = *(float *)(glContext + 0x4a44) * scaledVertex[0] + *(float *)(glContext + 0x4a48);
    viewportOffsetY = (double)*(float *)(glContext + 0x4a50);
    scaledVertex[1] = GH_FMADDS((float)((double)*(float *)(glContext + 0x4a4c)),(float)((double)scaledVertex[1]),(float)(viewportOffsetY));
    scaledVertex[2] = *(float *)(glContext + 0x4a54) * scaledVertex[2];
    if (copyContextData[4] != 0) {
      savedDepthFunc = *(ushort *)(glContext + 0x3124);
      _glEnable_Exec(glContext,0xb71);
      _glDepthFunc_Exec(glContext,0x207);
      (**(code **)(glContext + 0x4788))
                (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,glContext + 0x310);
      (**(code **)(glContext + 0x46a4))
                (*(undefined4 *)(glContext + 0x4688),scaledVertex,copyContextData[1],*copyContextData,0x1902,0x1406,
                 copyContextData[4],0,0);
      _glDisable_Exec(glContext,0xb71);
      _glDepthFunc_Exec(glContext,(uint)savedDepthFunc);
      (**(code **)(glContext + 0x4788))
                (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,glContext + 0x310);
    }
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int,int,int,int,int,int))(glContext + 0x46a4))
                                 (*(undefined4 *)(glContext + 0x4688), scaledVertex, copyContextData[1], *copyContextData, 0x80e1, 0x8367, copyContextData[2], 0, 0);
    if (scissorWasEnabled) {
      forwardedFloatArg1 = (double)((undefined4 (*)())_gleToggleScissorEnableState)(glContext,1,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,viewportOffsetY);
    }
    *(undefined4 *)(glContext + 0x31d0) = savedWord1;
    *(undefined4 *)(glContext + 0x31cc) = savedWord0;
    *(undefined4 *)(glContext + 0x31d4) = savedWord2;
    *(undefined4 *)(glContext + 0x31d8) = savedWord3;
    *(undefined4 *)(glContext + 0x31dc) = savedWord4;
    *(undefined4 *)(glContext + 0x31e0) = savedWord5;
    *(undefined4 *)(glContext + 0x31e4) = savedWord6;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
    ((int (*)())_gleRecoveryRestoreState)(glContext,recoveryStateBuffer,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,viewportOffsetY);
  }
  return;
}

/* _gleRevertSwapToPrimary @ 0xc8784 (172 bytes) */
int _gleRevertSwapToPrimary(glContext)
  int glContext;
{
  int rendererSlot;
  undefined4 freeResult;
  uint currentRendererIndex;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  undefined4 copyContextData;
  undefined4 copyContextData1;
  undefined4 copyContextData2;
  undefined4 copyContextData3;
  undefined4 copyContextData4;
  
  currentRendererIndex = (uint)*(byte *)(glContext + 0x85a6);
  copyContextData4 = 0;
  copyContextData = 0;
  copyContextData1 = 0;
  copyContextData2 = 0;
  copyContextData3 = 0;
  ((void (*)())_gleSwitchRenderersReadBuffers)(glContext,(uint)*(byte *)(glContext + 0x85a5),&copyContextData);
  rendererSlot = currentRendererIndex * 0x2e0 + glContext;
  (**(code **)(*(int *)(rendererSlot + 0x8884) + 0x138))
            (*(undefined4 *)(rendererSlot + 0x85ac),*(undefined4 *)(glContext + 0x484c),
             *(undefined4 *)(glContext + 0x4848),0);
  forwardedFloatArg1 = (double)((int (*)())_gleSwitchToRenderer)(glContext,currentRendererIndex);
  ((void (*)())_gleUpdateViewScissorData)(glContext,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  ((void (*)())_gleSwitchRenderersWriteBuffers)(glContext,currentRendererIndex,&copyContextData);
  freeResult = ((int (*)())_gleFreeCopyContextData)(&copyContextData);
  return freeResult;
}

/* _gleGetMapData @ 0xc8830 (88 bytes) */
int _gleGetMapData(glContext)
  int glContext;
{
  int mapData;
  undefined4 newMapData;
  
  mapData = *(int *)(glContext + 0x7450);
  if (mapData == 0) {
    newMapData = _malloc(0x9dcc);
    *(undefined4 *)(glContext + 0x7450) = newMapData;
    _gleInitMap1Data(glContext);
    _gleInitMap2Data(glContext);
    mapData = *(int *)(glContext + 0x7450);
  }
  return mapData;
}

/* _gleReclaimContextResources @ 0xc8888 (276 bytes) */
void _gleReclaimContextResources(glContext)
  int glContext;
{
  int *rendererCallbacks;
  undefined4 *rendererHandlePtr;
  int rendererRecordCursor;
  uint loopIndex;
  
  if (*(int *)(glContext + 0x7484) != 0) {
    _gleFreeOrphans(glContext);
  }
  _gleReclaimDrawPixelResources(glContext);
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
    _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
  }
  ((int (*)())_gleReclaimDisplayListResources)(glContext);
  _gleReclaimTextureObjectResources(glContext);
  ((void (*)())_gleReclaimBufferObjectResources)(glContext);
  _gleReclaimVertexArrayResources(glContext);
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
    _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
  }
  rendererRecordCursor = glContext + 0x10000;
  loopIndex = 0;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    do {
      rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
      loopIndex = loopIndex + 1;
      rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
      rendererRecordCursor = rendererRecordCursor + 0x2e0;
      (**(code **)(*rendererCallbacks + 0x134))(*rendererHandlePtr);
    } while (loopIndex < *(byte *)(glContext + 0x85a4));
  }
  *(undefined4 *)(glContext + 800) = 0xffffffff;
  *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 0x3ffffff;
  *(uint *)(glContext + 0x318) = *(uint *)(glContext + 0x318) | 0xfffffffd;
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x7ffffff;
  *(undefined4 *)(glContext + 0x310) = 0xffffffff;
  return;
}

/* _gleSwitchToNonRevertRenderer @ 0xc899c (516 bytes) */
double _gleSwitchToNonRevertRenderer(glContext)
  int glContext;
{
  byte currentRenderer;
  byte switchFlags;
  byte alternateRenderer;
  undefined *setClipInterpFunc;
  int rendererSlot;
  uint validateResult;
  uint switchResult;
  undefined4 switchResult2;
  uint currentRendererIndex;
  double forwardedFloatArg1;
  double fparam_1_00;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  double incomingStackWord_ffffff98;
  double incomingStackWord_ffffffa0;
  double incomingStackWord_ffffffa8;
  undefined4 copyContextData;
  undefined4 copyContextData1;
  undefined4 copyContextData2;
  undefined4 copyContextData3;
  undefined4 copyContextData4;
  
  currentRenderer = *(byte *)(glContext + 0x85a6);
  currentRendererIndex = (uint)currentRenderer;
  rendererSlot = currentRendererIndex * 0x2e0 + glContext;
  validateResult = (**(code **)(*(int *)(rendererSlot + 0x8884) + 0x138))
                    (*(undefined4 *)(rendererSlot + 0x85ac),*(undefined4 *)(glContext + 0x484c),
                     *(undefined4 *)(glContext + 0x4848),0);
  if (validateResult < 5) {
    _gleSynchronizePluginFramebuffer(glContext);
    _gleSynchronizePluginTextures(glContext);
    ((void (*)())_gleSynchronizePluginBuffers)(glContext);
    switchResult = ((int (*)())_gleSwitchToRenderer)(glContext,currentRendererIndex);
    if ((switchResult & 4) == 0) {
      alternateRenderer = *(byte *)(glContext + 0x85a5);
      rendererSlot = (uint)alternateRenderer * 0x2e0 + glContext;
      (**(code **)(*(int *)(rendererSlot + 0x8884) + 0x138))
                (*(undefined4 *)(rendererSlot + 0x85ac),*(undefined4 *)(glContext + 0x484c),
                 *(undefined4 *)(glContext + 0x4848),0);
      ((int (*)())_gleSwitchToRenderer)(glContext,(uint)alternateRenderer);
    }
    else {
      ((int (*)())_gleSwitchToRenderer)(glContext,(uint)*(byte *)(glContext + 0x85a5));
      copyContextData = 0;
      copyContextData1 = 0;
      copyContextData2 = 0;
      copyContextData3 = 0;
      copyContextData4 = 0;
      ((void (*)())_gleSwitchRenderersReadBuffers)(glContext,(uint)*(byte *)(glContext + 0x85a5),&copyContextData);
      forwardedFloatArg1 = (double)((int (*)())_gleSwitchToRenderer)(glContext,currentRendererIndex);
      *(byte *)(glContext + 0x85a8) = currentRenderer;
      ((void (*)())_gleUpdateDepthRangeData)(glContext,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,
                 incomingStackWord_ffffff90,incomingStackWord_ffffff98,incomingStackWord_ffffffa0,incomingStackWord_ffffffa8);
      _gleUpdatePolyMode(glContext);
      ((void (*)())_gleUpdateViewScissorData)(glContext,fparam_1_00,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
      _gleUpdateTextureTransform(glContext);
      setClipInterpFunc = PTR__gleSetClipInterpFunc_00112038;
      *(undefined **)(glContext + 0x49c8) = PTR__gleSetEyeInterpFunc_0011203c;
      *(undefined **)(glContext + 0x49cc) = setClipInterpFunc;
      _gleSetColorMaterialEnable(glContext);
      *(undefined4 *)(glContext + 0x48d0) = 0;
      *(undefined4 *)(glContext + 0x48d4) = 0;
      /* #27: the renderer-mode flag must be current BEFORE the primitive/vertex-submit function sets are selected from it (the stock stores it only at the end of this function, so these selectors saw the previous (software) value and the engine kept the software vertex path while the driver dispatched the hardware one) */
      *(byte *)(glContext + 0x7580) = (byte)switchResult & 1;
      _gleUpdatePrimitiveData(glContext);
      _gleUpdateDrawArraysFuncs(glContext);
      _gleSelectVertexSubmitFunc(glContext);
      *(undefined4 *)(glContext + 0x488c) = 0;
      *(undefined4 *)(glContext + 0x4890) = 0;
      *(undefined4 *)(glContext + 0x4894) = 0;
      ((void (*)())_gleSwitchRenderersWriteBuffers)(glContext,currentRendererIndex,&copyContextData);
      ((int (*)())_gleFreeCopyContextData)(&copyContextData);
    }
    switchFlags = (byte)switchResult;
    *(uint *)(glContext + 0x757c) = switchResult;
    *(char *)(glContext + 0x7581) = (char)(switchResult & 4);
  }
  else {
    if (validateResult != 0x2720) {
      return;
    }
    alternateRenderer = *(byte *)(glContext + 0x85a5);
    rendererSlot = (uint)alternateRenderer * 0x2e0 + glContext;
    (**(code **)(*(int *)(rendererSlot + 0x8884) + 0x138))
              (*(undefined4 *)(rendererSlot + 0x85ac),*(undefined4 *)(glContext + 0x484c),
               *(undefined4 *)(glContext + 0x4848),1);
    switchResult2 = ((int (*)())_gleSwitchToRenderer)(glContext,(uint)alternateRenderer);
    switchFlags = (byte)switchResult2;
    *(undefined4 *)(glContext + 0x757c) = switchResult2;
  }
  *(byte *)(glContext + 0x7580) = switchFlags & 1;
  return;
}

/* _gleUpdateDispatchCodeChange @ 0xc8ba0 (528 bytes) */
double _gleUpdateDispatchCodeChange(glContext, dispatchModeBits)
  int glContext;
  uint dispatchModeBits;
{
  byte rendererIndexByte;
  undefined *a6;
  undefined *setEyeInterpFunc;
  uint dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3;
  int rendererRecord;
  undefined4 a3;
  undefined4 incomingR7;
  uint rendererIndex;
  double f1AfterSwitchToRenderer;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  double incomingStackWord_ffffff98;
  double incomingStackWord_ffffffa0;
  double incomingStackWord_ffffffa8;
  uint copyContextWord0;
  uint copyContextWord1;
  uint copyContextWord2;
  uint copyContextWord3;
  uint copyContextWord4;
  
  if ((dispatchModeBits & 4) != (uint)*(byte *)(glContext + 0x7581)) {
    *(char *)(glContext + 0x7581) = (char)(dispatchModeBits & 4);
    dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 = (uint)*(byte *)(glContext + 0x7581);
    if (dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 == 0) {
      rendererIndexByte = *(byte *)(glContext + 0x85a5);
      rendererIndex = (uint)rendererIndexByte;
      if (rendererIndex != 0xff) {
        copyContextWord0 = dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3;
        copyContextWord1 = dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3;
        copyContextWord2 = dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3;
        copyContextWord3 = dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3;
        copyContextWord4 = dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3;
        ((void (*)())_gleSwitchRenderersReadBuffers)(glContext,(uint)*(byte *)(glContext + 0x85a6),&copyContextWord0);
        a3 = 0;
        rendererRecord = rendererIndex * 0x2e0 + glContext;
        dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 = (**(code **)(*(int *)(rendererRecord + 0x8884) + 0x138))
                          (*(undefined4 *)(rendererRecord + 0x85ac),*(undefined4 *)(glContext + 0x484c),
                           *(undefined4 *)(glContext + 0x4848),a3);
        if ((dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 < 5) && (rendererIndex != *(byte *)(glContext + 0x85a8))) {
          _gleSynchronizePluginTextures(glContext);
          ((void (*)())_gleSynchronizePluginBuffers)(glContext);
          *(byte *)(glContext + 0x85a8) = rendererIndexByte;
          f1AfterSwitchToRenderer = (double)((int (*)())_gleSwitchToRenderer)(glContext,(uint)*(byte *)(glContext + 0x85a5));
          ((void (*)())_gleUpdateDepthRangeData)(glContext,f1AfterSwitchToRenderer,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,
                     incomingStackWord_ffffff90,incomingStackWord_ffffff98,incomingStackWord_ffffffa0,incomingStackWord_ffffffa8);
          _gleUpdatePolyMode(glContext);
          ((void (*)())_gleUpdateViewScissorData)(glContext,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
          _gleUpdateTextureTransform(glContext);
          setEyeInterpFunc = PTR__gleSetEyeInterpFunc_0011203c;
          a6 = PTR__gleSetClipInterpFunc_00112038;
          dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 = *(uint *)(glContext + 0x31c) | 0x7ffffff;
          *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 0x3ffffff;
          *(undefined **)(glContext + 0x49c8) = setEyeInterpFunc;
          *(undefined **)(glContext + 0x49cc) = a6;
          *(uint *)(glContext + 0x318) = *(uint *)(glContext + 0x318) | 0xfffffffd;
          *(uint *)(glContext + 0x31c) = dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3;
          *(undefined4 *)(glContext + 800) = 0xffffffff;
          *(undefined4 *)(glContext + 0x310) = 0xffffffff;
          dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 = (**(code **)(glContext + 0x4788))
                            (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,glContext + 0x310,a3,
                             incomingR7,0xffffffff,a6,dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3);
          if ((dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 & 8) == 0) {
            ((void (*)())_gleSwitchRenderersWriteBuffers)(glContext,(uint)*(byte *)(glContext + 0x85a5),&copyContextWord0);
          }
          dispatchModeBits = 0;
        }
        ((int (*)())_gleFreeCopyContextData)(&copyContextWord0);
      }
    }
  }
  if ((dispatchModeBits & 3) != (uint)*(byte *)(glContext + 0x7580)) {
    *(byte *)(glContext + 0x7580) = (byte)dispatchModeBits & 1;
    _gleSetColorMaterialEnable(glContext);
    *(undefined4 *)(glContext + 0x48d0) = *(undefined4 *)(*(int *)(glContext + 0x468c) + 0x11c);
    *(undefined4 *)(glContext + 0x48d4) = *(undefined4 *)(*(int *)(glContext + 0x468c) + 0x120);
    _gleUpdatePrimitiveData(glContext);
    _gleUpdateDrawArraysFuncs(glContext);
    _gleSelectVertexSubmitFunc(glContext);
    *(undefined4 *)(glContext + 0x488c) = 0;
    *(undefined4 *)(glContext + 0x4890) = 0;
    *(undefined4 *)(glContext + 0x4894) = 0;
  }
  dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 = (dispatchModeBits ^ 8) >> 3 & 1;
  if (dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3 != *(byte *)(glContext + 0x759d)) {
    *(char *)(glContext + 0x759d) = (char)dispatchBit4ThenRendererQueryResultThenChangeWord3ThenDispatchFlagsThenInvertedBit3;
    ((void (*)())_gleUpdateFramebufferOperationFuncs)(glContext);
  }
  return;
}

/* _gleUpdateFramebufferOperationFuncs @ 0xc8db0 (928 bytes) */
void _gleUpdateFramebufferOperationFuncs(glContext)
  int glContext;
{
  int entry;
  undefined *bitmapHandler;
  undefined *beginHandler;
  uint emptyMask;
  uint maskThenTable;
  uint primaryTable;
  uint secondaryTable;
  
  if (*(int *)(glContext + 0x5408) == 0) {
    if (*(char *)(glContext + 0x759d) == '\0') {
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x28) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0x28) =
           PTR__glClear_NoopExec_001120c0;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd0) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xd0) =
           PTR__glCopyPixels_NoopExec_001120bc;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd4) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xd4) =
           PTR__glCopyTexImage1D_NoopExec_001120b8;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd8) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xd8) =
           PTR__glCopyTexImage2D_NoopExec_001120b4;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xdc) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xdc) =
           PTR__glCopyTexSubImage1D_NoopExec_001120b0;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xe0) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xe0) =
           PTR__glCopyTexSubImage2D_NoopExec_001120ac;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6e0) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0x6e0) =
           PTR__glCopyTexSubImage3D_NoopExec_001120a8;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x110) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0x110) =
           PTR__glDrawPixels_NoopExec_001120a4;
      secondaryTable = *(uint *)(glContext + 0x4684);
      primaryTable = *(uint *)(glContext + 0x4680);
      entry = *(int *)(secondaryTable + 0x18);
      bitmapHandler = PTR__glBitmap_NoopExec_001120a0;
    }
    else {
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x28) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0x28) =
           PTR__glClear_Exec_0011209c;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd0) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xd0) =
           PTR__glCopyPixels_Exec_00112098;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd4) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xd4) =
           PTR__glCopyTexImage1D_Exec_00112094;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd8) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xd8) =
           PTR__glCopyTexImage2D_Exec_00112090;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xdc) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xdc) =
           PTR__glCopyTexSubImage1D_Exec_0011208c;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xe0) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0xe0) =
           PTR__glCopyTexSubImage2D_Exec_00112088;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6e0) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0x6e0) =
           PTR__glCopyTexSubImage3D_Exec_00112084;
      emptyMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x110) == 0);
      *(undefined **)
       ((*(uint *)(glContext + 0x4680) & emptyMask | *(uint *)(glContext + 0x4684) & ~emptyMask) + 0x110) =
           PTR__glDrawPixels_Exec_00112080;
      secondaryTable = *(uint *)(glContext + 0x4684);
      primaryTable = *(uint *)(glContext + 0x4680);
      entry = *(int *)(secondaryTable + 0x18);
      bitmapHandler = PTR__glBitmap_Exec_0011207c;
    }
    *(undefined **)((primaryTable & -(uint)(entry == 0) | secondaryTable & ~-(uint)(entry == 0)) + 0x18) = bitmapHandler;
    if ((*(char *)(glContext + 0x759c) == '\0') || (*(char *)(glContext + 0x759d) == '\0')) {
      maskThenTable = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x10) == 0);
      maskThenTable = *(uint *)(glContext + 0x4680) & maskThenTable | *(uint *)(glContext + 0x4684) & ~maskThenTable;
      beginHandler = PTR__glBegin_NoopExec_00112078;
    }
    else {
      maskThenTable = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x10) == 0);
      maskThenTable = *(uint *)(glContext + 0x4680) & maskThenTable | *(uint *)(glContext + 0x4684) & ~maskThenTable;
      beginHandler = PTR__glBegin_Exec_00112074;
    }
    *(undefined **)(maskThenTable + 0x10) = beginHandler;
  }
  _gleUpdateDrawArraysFuncs(glContext);
  return;
}

/* _gleReclaimDisplayListResources @ 0xc9150 (4 bytes) */
int _gleReclaimDisplayListResources(arg0)
  int arg0;
{
  return arg0;
}

/* _gleQuickOptimizeDisplayList @ 0xc9154 (1292 bytes) */
void _gleQuickOptimizeDisplayList(glContext, list, recordedList)
  int glContext;
  undefined4 list;
  int recordedList;
{
  undefined *scanFuncThenWeightListExecFunc;
  vm_address_t *varItem;
  int *scanSizeCursorThenOutOfLineItem;
  undefined *entryFunc;
  int scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject;
  int entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne;
  vm_address_t varWriteCursor;
  vm_address_t varNextCursor;
  int *entrySizes;
  int payloadBytesThenListItemData;
  int scanHashChainNodeThenByteOffsetThenListHashTable;
  int entryHashNodeThenEntrySizeBytesThenNewListObject;
  uint entryCount;
  uint varBlockSizeThenPayloadByteCountThenWordCount;
  uint loopIndex;
  undefined4 *entryCursor;
  undefined4 *scanCursor;
  vm_address_t varBlockBase;
  int varBytesLeft [4];
  
  entryCount = *(uint *)(recordedList + 0x10);
  entryCursor = (undefined4 *)(recordedList + 0x2c);
  entrySizes = *(int **)(recordedList + 0x14);
  loopIndex = 0;
  scanSizeCursorThenOutOfLineItem = entrySizes;
  scanCursor = entryCursor;
  if (entryCount == 0) {
    return;
  }
  while( true ) {
    scanFuncThenWeightListExecFunc = (undefined *)*scanCursor;
    scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject = 0;
    scanHashChainNodeThenByteOffsetThenListHashTable = *(int *)(((uint)scanFuncThenWeightListExecFunc & 0x7c) + _gleDisplayListFunctionHash);
    while ((scanHashChainNodeThenByteOffsetThenListHashTable != 0 && (scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject = scanHashChainNodeThenByteOffsetThenListHashTable, scanFuncThenWeightListExecFunc != *(undefined **)(scanHashChainNodeThenByteOffsetThenListHashTable + 4)))) {
      scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject = *(int *)(scanHashChainNodeThenByteOffsetThenListHashTable + 0xc);
      scanHashChainNodeThenByteOffsetThenListHashTable = scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject;
    }
    if ((scanFuncThenWeightListExecFunc == PTR__glDrawArraysOrElements_ListExec_00112144) && (0x20 < (int)scanCursor[7]))
    break;
    if ((scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject == 0) || (*(undefined **)(scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject + 4) != PTR__glWeightARB_ListExec_0011214c)) {
      scanCursor = (undefined4 *)((int)scanCursor + *scanSizeCursorThenOutOfLineItem);
    }
    else {
      scanCursor = scanCursor + scanCursor[1] + 2;
    }
    loopIndex = loopIndex + 1;
    scanSizeCursorThenOutOfLineItem = scanSizeCursorThenOutOfLineItem + 1;
    if (entryCount <= loopIndex) {
      return;
    }
  }
  varWriteCursor = 0;
  scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject = 0;
  _gleNewList(glContext,list,((unsigned char *)0x00001300U));
  scanFuncThenWeightListExecFunc = PTR__glWeightARB_ListExec_0011214c;
  varBytesLeft[0] = 0;
  varBlockBase = 0;
  loopIndex = 0;
  if (entryCount != 0) {
    scanHashChainNodeThenByteOffsetThenListHashTable = 0;
    do {
      entryFunc = (undefined *)*entryCursor;
      entryHashNodeThenEntrySizeBytesThenNewListObject = 0;
      entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = *(int *)(((uint)entryFunc & 0x7c) + _gleDisplayListFunctionHash);
      while ((entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne != 0 && (entryHashNodeThenEntrySizeBytesThenNewListObject = entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne, entryFunc != *(undefined **)(entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne + 4)))) {
        entryHashNodeThenEntrySizeBytesThenNewListObject = *(int *)(entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne + 0xc);
        entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = entryHashNodeThenEntrySizeBytesThenNewListObject;
      }
      if (entryFunc == PTR__glDrawArraysOrElements_ListExec_00112144) {
        entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = 0x2c;
        payloadBytesThenListItemData = entryCursor[7] * entryCursor[8];
        if (varBytesLeft[0] < payloadBytesThenListItemData + 0x2c) {
          entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = 0x40;
          if (varBlockBase != 0) {
            _CloseCurrentVAR(glContext,scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject,varWriteCursor,&varBlockBase,varBytesLeft);
          }
          varItem = (vm_address_t *)
                   _gleAddListItemWithFree
                             (glContext,
                              PTR__gleSetupAndDrawArraysOrElementsOutOfLine_ListExec_00112140,0x10,
                              PTR__gleOptimizedListFreeFunc_00110ccc,4);
          varBytesLeft[0] = payloadBytesThenListItemData + 0x40;
          scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject = (int)varItem - *(int *)(glContext + 0x53e8);
          if (varBytesLeft[0] < 0x100001) {
            varBytesLeft[0] = 0x100000;
            varBlockSizeThenPayloadByteCountThenWordCount = 0x100000;
          }
          else {
            varBlockSizeThenPayloadByteCountThenWordCount = (uint)(((unsigned char *)0x0000103f) + payloadBytesThenListItemData) & 0xfffff000;
          }
          _vm_allocate(*(vm_map_t *)PTR_00112034,&varBlockBase,varBlockSizeThenPayloadByteCountThenWordCount,1);
          *varItem = varBlockBase;
          *(uint *)(varBlockBase + 0xc) = varBlockSizeThenPayloadByteCountThenWordCount;
          *(undefined4 *)*varItem = 4;
          *(uint *)*varItem = *(uint *)*varItem | 2;
          varWriteCursor = *varItem + 0x14;
          varNextCursor = varBlockBase;
        }
        else {
          scanSizeCursorThenOutOfLineItem = (int *)_gleAddListItem(glContext,
                                          PTR__gleDrawArraysOrElementsOutOfLine_ListExec_0011213c,8)
          ;
          *scanSizeCursorThenOutOfLineItem = (int)scanSizeCursorThenOutOfLineItem + (-scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject - *(int *)(glContext + 0x53e8));
          scanSizeCursorThenOutOfLineItem[1] = varWriteCursor - varBlockBase;
          varNextCursor = varWriteCursor;
        }
        varBytesLeft[0] = varBytesLeft[0] - (payloadBytesThenListItemData + entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne);
        varNextCursor = varNextCursor + payloadBytesThenListItemData + entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne;
        _memcpy(varWriteCursor,entryCursor + 6,payloadBytesThenListItemData + 0x2c);
        varWriteCursor = varNextCursor;
        if ((entryHashNodeThenEntrySizeBytesThenNewListObject == 0) || (*(undefined **)(entryHashNodeThenEntrySizeBytesThenNewListObject + 4) != scanFuncThenWeightListExecFunc)) {
          entryHashNodeThenEntrySizeBytesThenNewListObject = *(int *)(scanHashChainNodeThenByteOffsetThenListHashTable + (int)entrySizes);
          goto advanceEntryBySize;
        }
advanceEntryByCount:
        entryCursor = entryCursor + entryCursor[1] + 2;
      }
      else {
        if (((entryFunc == PTR__glCallList_ListExec_00112138) ||
            (entryFunc == PTR__glBindVertexArrayEXT_ListExec_00112134)) ||
           (entryFunc == PTR__glVertexArrayParameteriEXT_ListExec_00112130)) {
          if (varBlockBase != 0) {
            _CloseCurrentVAR(glContext,scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject,varWriteCursor,&varBlockBase,varBytesLeft);
            entryFunc = (undefined *)*entryCursor;
          }
          varBlockSizeThenPayloadByteCountThenWordCount = *(int *)(scanHashChainNodeThenByteOffsetThenListHashTable + (int)entrySizes) - 4;
          payloadBytesThenListItemData = _gleAddListItem(glContext,entryFunc,varBlockSizeThenPayloadByteCountThenWordCount);
          entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = 0;
          for (varBlockSizeThenPayloadByteCountThenWordCount = varBlockSizeThenPayloadByteCountThenWordCount >> 2; varBlockSizeThenPayloadByteCountThenWordCount != 0; varBlockSizeThenPayloadByteCountThenWordCount = varBlockSizeThenPayloadByteCountThenWordCount - 1) {
            *(undefined4 *)(payloadBytesThenListItemData + entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne * 4) = entryCursor[entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne + 1];
            entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne + 1;
          }
        }
        else {
          varBlockSizeThenPayloadByteCountThenWordCount = *(int *)(scanHashChainNodeThenByteOffsetThenListHashTable + (int)entrySizes) - 4;
          payloadBytesThenListItemData = _gleAddListItem(glContext,entryFunc,varBlockSizeThenPayloadByteCountThenWordCount);
          entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = 0;
          for (varBlockSizeThenPayloadByteCountThenWordCount = varBlockSizeThenPayloadByteCountThenWordCount >> 2; varBlockSizeThenPayloadByteCountThenWordCount != 0; varBlockSizeThenPayloadByteCountThenWordCount = varBlockSizeThenPayloadByteCountThenWordCount - 1) {
            *(undefined4 *)(payloadBytesThenListItemData + entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne * 4) = entryCursor[entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne + 1];
            entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne + 1;
          }
        }
        if ((entryHashNodeThenEntrySizeBytesThenNewListObject != 0) && (*(undefined **)(entryHashNodeThenEntrySizeBytesThenNewListObject + 4) == scanFuncThenWeightListExecFunc)) goto advanceEntryByCount;
        entryHashNodeThenEntrySizeBytesThenNewListObject = *(int *)(scanHashChainNodeThenByteOffsetThenListHashTable + (int)entrySizes);
advanceEntryBySize:
        entryCursor = (undefined4 *)((int)entryCursor + entryHashNodeThenEntrySizeBytesThenNewListObject);
      }
      loopIndex = loopIndex + 1;
      scanHashChainNodeThenByteOffsetThenListHashTable = scanHashChainNodeThenByteOffsetThenListHashTable + 4;
    } while (loopIndex < entryCount);
  }
  if (varBlockBase != 0) {
    _CloseCurrentVAR(glContext,scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject,varWriteCursor,&varBlockBase,varBytesLeft);
  }
  scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject = *(int *)(glContext + 0x5148);
  *(undefined4 *)(glContext + 0x5408) = 0;
  scanHashChainNodeThenByteOffsetThenListHashTable = scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject + 0x300c;
  if (*(char *)(scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject + 0x8024) != '\0') {
    _pthread_mutex_lock(scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject + 0x8028);
  }
  entryHashNodeThenEntrySizeBytesThenNewListObject = *(int *)(glContext + 0x53e8);
  scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject = _gleIsHashName(scanHashChainNodeThenByteOffsetThenListHashTable,*(undefined4 *)(entryHashNodeThenEntrySizeBytesThenNewListObject + 4));
  if (scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject == 0) {
    _gleAddHashNameAndObject(glContext,scanHashChainNodeThenByteOffsetThenListHashTable,entryHashNodeThenEntrySizeBytesThenNewListObject);
  }
  else {
    scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject = _gleRemoveHashObject(scanHashChainNodeThenByteOffsetThenListHashTable,*(undefined4 *)(entryHashNodeThenEntrySizeBytesThenNewListObject + 4));
    if ((scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject != 0) && (entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne = *(int *)(scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject + 8) + -1, *(int *)(scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject + 8) = entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne, entryHashEntryThenHeaderBytesThenCopyIndexThenRefCountMinusOne == 0))
    {
      if (*(int *)(scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject + 0x14) != 0) {
        _free(*(int *)(scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject + 0x14));
      }
      _free(scanHashEntryThenVarItemOffsetThenSharedStateThenHashNameResultThenRemovedListObject);
    }
    _gleAddHashObject(scanHashChainNodeThenByteOffsetThenListHashTable,entryHashNodeThenEntrySizeBytesThenNewListObject);
  }
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
    _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
  }
  return;
}

/* _gleDrawPixelsFastPickTextureType @ 0xc9660 (92 bytes) */
int _gleDrawPixelsFastPickTextureType(type)
  uint type;
{
  uint comparisonType;
  
  if (type != 0x8034) {
    if (type < 0x8035) {
      comparisonType = 0x8032;
    }
    else {
      if (type == 0x8362) {
        return 0x8366;
      }
      comparisonType = 0x8366;
    }
    if (type != comparisonType) {
      return 0x8367;
    }
  }
  return 0x8366;
}

/* _gleDrawPixelsFastLoadColorTables @ 0xc96bc (232 bytes) */
void _gleDrawPixelsFastLoadColorTables(glContext, pixelProcessRecord)
  undefined4 glContext;
  int pixelProcessRecord;
{
  int colorTable;
  
  colorTable = _gleLookUpColorTable(glContext,0x80d0);
  if ((colorTable != 0) && (colorTable != -0xac)) {
    *(undefined4 *)(pixelProcessRecord + 0x48) = *(undefined4 *)(colorTable + 0xc0);
    *(uint *)(pixelProcessRecord + 0x3c) = (uint)*(ushort *)(colorTable + 0xbc);
    *(uint *)(pixelProcessRecord + 0x40) = (uint)*(ushort *)(colorTable + 0xbe);
    *(uint *)(pixelProcessRecord + 0x44) = (uint)*(ushort *)(colorTable + 0xb0);
  }
  colorTable = _gleLookUpColorTable(glContext,0x80d2);
  if ((colorTable != 0) && (colorTable != -0xac)) {
    *(undefined4 *)(pixelProcessRecord + 0x58) = *(undefined4 *)(colorTable + 0xc0);
    *(uint *)(pixelProcessRecord + 0x4c) = (uint)*(ushort *)(colorTable + 0xbc);
    *(uint *)(pixelProcessRecord + 0x50) = (uint)*(ushort *)(colorTable + 0xbe);
    *(uint *)(pixelProcessRecord + 0x54) = (uint)*(ushort *)(colorTable + 0xb0);
  }
  colorTable = _gleLookUpColorTable(glContext,0x80d1);
  if ((colorTable != 0) && (colorTable != -0xac)) {
    *(undefined4 *)(pixelProcessRecord + 0x68) = *(undefined4 *)(colorTable + 0xc0);
    *(uint *)(pixelProcessRecord + 0x5c) = (uint)*(ushort *)(colorTable + 0xbc);
    *(uint *)(pixelProcessRecord + 0x60) = (uint)*(ushort *)(colorTable + 0xbe);
    *(uint *)(pixelProcessRecord + 100) = (uint)*(ushort *)(colorTable + 0xb0);
  }
  return;
}

/* _CopySourceSubImageToTexture @ 0xc97a4 (568 bytes) */
void _CopySourceSubImageToTexture(int glContext,undefined4 srcWidth,undefined4 srcHeight,undefined4 srcFormat,undefined4 srcType,int srcPixels,undefined4 copyWidth,undefined4 copyHeight,undefined4 dstRowBytes,undefined4 dstFormat,undefined4 dstType,undefined4 dstPixels,int srcXOffset,int srcYOffset,undefined4 unusedArg15,undefined4 unusedArg16,undefined4 unusedArg17,undefined4 unusedArg18,int pixelTransferState,undefined4 loadColorTablesFlag,float floatArg1,float floatArg2,double unusedFloatArg3,float zoomYSignThenScaledZoomY)
{
  undefined1 *dstConvertDescPtrA;
  undefined1 *dstConvertDescPtrB;
  int pixelTransferStateCopy;
  int srcYByteOffset;
  int *packStartOffsetPtr;
  undefined4 savedZoomX;
  float doubleZero;
  float zoomY;
  int srcImagePtr;
  int srcRowBytes;
  undefined1 srcConvertDescA [4];
  undefined1 srcConvertDescB [4];
  undefined4 dstImagePtr;
  undefined4 descriptorDstRowBytes;
  undefined1 dstConvertDescA [4];
  undefined1 dstConvertDescB [4];
  undefined4 unitCount;
  uint copyFlags;
  uint pixelOpFlags;
  undefined4 imageWidth;
  undefined4 imageHeight;
  float descriptorFloatA;
  float descriptorFloatB;
  undefined1 descriptorByte6c;
  int packRowBytes;
  undefined1 packRowPadding [4];
  undefined1 packImageBytes [4];
  undefined1 packImagePadding [4];
  int packPixelBytes;
  int packStartOffsetWords [3];
  undefined4 descriptorFloat90One;
  
  packStartOffsetPtr = packStartOffsetWords;
  pixelTransferStateCopy = pixelTransferState;
  _glePixelPackSettings
            (glContext,srcFormat,srcType,srcWidth,srcHeight,pixelTransferState,&packPixelBytes,packStartOffsetPtr,&packRowBytes,packRowPadding,
             packImageBytes,packImagePadding);
  srcYByteOffset = srcYOffset * packRowBytes;
  srcRowBytes = packRowBytes;
  srcImagePtr = srcXOffset * packPixelBytes + srcYByteOffset + srcPixels + packStartOffsetWords[0];
  _glgConvertType(srcFormat,srcType,srcConvertDescA,srcConvertDescB);
  dstConvertDescPtrA = dstConvertDescA;
  dstConvertDescPtrB = dstConvertDescB;
  dstImagePtr = dstPixels;
  descriptorDstRowBytes = dstRowBytes;
  _glgConvertType(dstFormat,dstType,dstConvertDescPtrA,dstConvertDescPtrB);
  zoomY = (double)*(float *)(glContext + 0x31ac);
  unitCount = 2;
  copyFlags = 0;
  if ((DOUBLE_00108dc8 < (double)zoomY) && ((double)zoomY < DOUBLE_00108d68)) {
    pixelOpFlags = 0x6ffff;
  }
  else {
    pixelOpFlags = 0x6efff;
  }
  if ((char)loadColorTablesFlag != '\0') {
    pixelOpFlags = pixelOpFlags | 0x10000;
    ((void (*)())_gleDrawPixelsFastLoadColorTables)(glContext,&srcImagePtr);
    zoomY = (double)*(float *)(glContext + 0x31ac);
  }
  descriptorFloatA = (float)floatArg1;
  descriptorByte6c = 1;
  descriptorFloatB = (float)floatArg2;
  if (pixelTransferState != 0) {
    if (*(char *)(pixelTransferState + 0x18) != '\0') {
      copyFlags = copyFlags | 1;
    }
    if (*(char *)(pixelTransferState + 0x19) != '\0') {
      copyFlags = copyFlags | 4;
    }
  }
  doubleZero = (double)FLOAT_00108e50;
  savedZoomX = *(undefined4 *)(glContext + 0x31a8);
  *(undefined4 *)(glContext + 0x31a8) = 0x3f800000;
  if ((double)zoomY < (double)doubleZero) {
    if ((double)zoomY < (double)FLOAT_00108e58) goto storeZoomYAndCopy;
  }
  else {
    descriptorFloat90One = 0x3f800000;
    if (1.0 < (double)zoomY) goto storeZoomYAndCopy;
  }
  if ((double)zoomY < (double)FLOAT_00108e50) {
    zoomYSignThenScaledZoomY = (double)(zoomYSignThenScaledZoomY * -zoomY);
  }
  else {
    zoomYSignThenScaledZoomY = (double)(zoomYSignThenScaledZoomY * zoomY);
  }
storeZoomYAndCopy:
  *(float *)(glContext + 0x31ac) = (float)zoomYSignThenScaledZoomY;
  imageWidth = copyWidth;
  imageHeight = copyHeight;
  _glgProcessPixels(glContext + 0x31a8,&srcImagePtr,dstConvertDescPtrA,dstConvertDescPtrB,srcHeight,pixelTransferStateCopy,srcYByteOffset,packStartOffsetPtr);
  *(float *)(glContext + 0x31ac) = (float)(double)zoomY;
  *(undefined4 *)(glContext + 0x31a8) = savedZoomX;
  return;
}

/* _gleInitDrawPixelsShareObject @ 0xc99dc (1036 bytes) */
void _gleInitDrawPixelsShareObject(glContext, shareObject)
  int glContext;
  undefined4 *shareObject;
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  undefined1 savedByte31e6;
  char rendererInfoByte79;
  int textureAddress;
  int dataStride;
  int dirtyBitArrayWord;
  uint changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit;
  uint textureCount;
  int *dirtyBitArrayCursor;
  int dataBlock;
  undefined4 *textureTable;
  undefined4 textureStorage;
  undefined4 dataBlockHandle;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  uint textureIndex;
  uint loopIndex2;
  uint dispatchFlags;
  uint dirtyWord3ThenMasked;
  int textureOffset;
  int slotByteOffset;
  int framebufferObject;
  int remaining;
  int loopIndex;
  int textureObject;
  uint nextTextureIndex;
  int *dirtyFlagWords;
  double f1AfterCall;
  double f1AfterCall1;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  savedByte31e6 = *(undefined1 *)(glContext + 0x31e6);
  *shareObject = 0;
  shareObject[3] = 0x40000;
  shareObject[2] = 2;
  shareObject[1] = 0x100000;
  shareObject[4] = 0x8035;
  textureTable = (undefined4 *)_gleVecAlloc(8);
  shareObject[6] = textureTable;
  textureStorage = _gleVecAlloc(shareObject[2] * 0xa9c);
  *textureTable = textureStorage;
  textureCount = 0;
  if (shareObject[2] != 0) {
    textureOffset = 0;
    textureIndex = 0;
    do {
      nextTextureIndex = textureIndex + 1;
      textureAddress = *(int *)shareObject[6] + textureOffset;
      textureOffset = textureOffset + 0xa9c;
      ((int *)shareObject[6])[textureIndex] = textureAddress;
      textureCount = shareObject[2];
      textureIndex = nextTextureIndex;
    } while (nextTextureIndex < textureCount);
  }
  shareObject[5] = textureCount * shareObject[1];
  dataBlockHandle = _gleVecAlloc(textureCount * shareObject[1]);
  shareObject[7] = dataBlockHandle;
  *(undefined1 *)(glContext + 0x31e6) = 1;
  changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit = *(uint *)(glContext + 0x314) | 1;
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
  *(uint *)(glContext + 0x314) = changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit;
  forwardedFloatArg1 = f1AfterCall;
  if (*(int *)(glContext + 0x50ac) != 0 ||
      (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1 = f1AfterCall1;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto initShareObjectEntries;
  framebufferObject = *(int *)(glContext + 0x744c);
  dirtyFlagWords = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,
               incomingFpr6,incomingFpr7,incomingFpr8);
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
  }
  if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadDirtyWord3:
    dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
  }
  else {
    loopIndex = 0;
    dirtyBitArrayCursor = (int *)(glContext + 0x324);
    do {
      dirtyBitArrayWord = *dirtyBitArrayCursor;
      dirtyBitArrayCursor = dirtyBitArrayCursor + 1;
      if (dirtyBitArrayWord != 0) {
        *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
        break;
      }
      loopIndex = loopIndex + 1;
    } while (loopIndex < 9);
    dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
    if ((dirtyWord3ThenMasked & 0x15555) != 0) {
      if (*(char *)(glContext + 0x2e54) != '\0') {
        _gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
      }
      if (*(char *)(glContext + 0x3094) != '\0') {
        _gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
      }
      goto loadDirtyWord3;
    }
  }
  rendererInfoByte79Clear = rendererInfoByte79 == '\0';
  if (rendererInfoByte79Clear) {
    dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
  }
  else {
    dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
  }
  changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit = *(uint *)(glContext + 800);
  if (rendererInfoByte79Clear) {
    stateClean = ((*dirtyFlagWords == 0 && *(int *)(glContext + 0x314) == 0) && dirtyWord3ThenMasked == 0) && changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit == 0;
  }
  else {
    stateClean = (((*dirtyFlagWords == 0 && *(int *)(glContext + 0x314) == 0) &&
             (*(uint *)(glContext + 0x318) & 0xfffffffd) == 0) && dirtyWord3ThenMasked == 0) && changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit == 0;
  }
  if (!stateClean) {
    changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit = (uint)*(byte *)(glContext + 0x85a6);
    if (*(byte *)(glContext + 0x85a8) == changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit) {
      dispatchFlags = (**(code **)(glContext + 0x4788))
                         (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,dirtyFlagWords);
      changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit = dispatchFlags & 4;
      if ((((dispatchFlags & 3) != (uint)*(byte *)(glContext + 0x7580)) ||
          (changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit != *(byte *)(glContext + 0x7581))) ||
         ((dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0'))) {
        if (changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit == 0) {
          dispatchFlags = dispatchFlags & 0xfffffffe;
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
        }
        ((double (*)())_gleUpdateDispatchCodeChange)(glContext,dispatchFlags);
      }
    }
    else {
      ((double (*)())_gleSwitchToNonRevertRenderer)(glContext);
    }
  }
  remaining = 0x13;
  do {
    *dirtyFlagWords = 0;
    dirtyFlagWords = dirtyFlagWords + 1;
    remaining = remaining + -1;
  } while (remaining != 0);
initShareObjectEntries:
  loopIndex2 = 0;
  if (shareObject[2] != 0) {
    do {
      slotByteOffset = loopIndex2 * 4;
      textureObject = *(int *)(slotByteOffset + shareObject[6]);
      _gleInitializeGLTexture(2,1,textureObject,incomingR6,incomingR7,incomingR8,changeWord1ThenChangeWord4ThenRendererIndexThenDispatchBit);
      *(undefined2 *)(textureObject + 0x3e) = 0x85be;
      *(undefined2 *)(textureObject + 0x34) = 0x812f;
      *(undefined2 *)(textureObject + 0x36) = 0x812f;
      *(undefined2 *)(textureObject + 0x38) = 0x812f;
      *(undefined2 *)(textureObject + 0x3a) = 0x2600;
      *(undefined2 *)(textureObject + 0x3c) = 0x2600;
      *(undefined4 *)(textureObject + 0x70) = shareObject[5];
      *(undefined4 *)(textureObject + 0x74) = shareObject[7];
      _gleCreatePluginTexture(glContext,*(undefined4 *)(slotByteOffset + shareObject[6]));
      *(undefined1 *)(textureObject + 0xcf) = 0x11;
      *(undefined2 *)(textureObject + 0xd0) = 0x40;
      *(undefined2 *)(textureObject + 0xd2) = 0x40;
      *(undefined2 *)(textureObject + 0xd4) = 0x80e1;
      incomingR8 = 0x8058;
      *(undefined2 *)(textureObject + 0xd6) = 0x8035;
      dataStride = shareObject[1];
      incomingR6 = 0;
      dataBlock = shareObject[7];
      incomingR7 = 0;
      *(undefined2 *)(textureObject + 200) = 0x40;
      *(undefined2 *)(textureObject + 0xca) = 0x40;
      *(undefined2 *)(textureObject + 0xcc) = 1;
      *(undefined1 *)(textureObject + 0xce) = 0;
      *(uint *)(textureObject + 0xd8) = dataBlock + loopIndex2 * dataStride;
      _gleCreatePluginTextureLevel
                (glContext,*(undefined4 *)(slotByteOffset + shareObject[6]),textureObject + 0xc4,0,0,0x8058);
      loopIndex2 = loopIndex2 + 1;
    } while (loopIndex2 < (uint)shareObject[2]);
  }
  *(undefined1 *)(glContext + 0x31e6) = savedByte31e6;
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
  *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 1;
  return;
}

/* _gleDrawPixelsSaveState @ 0xc9de8 (756 bytes) */
int _gleDrawPixelsSaveState(glContext, savedStateRecord)
  int glContext;
  uint *savedStateRecord;
{
  uint drawableWidthThenDrawableHeight;
  uint drawableHeight;
  int framebufferObject;
  byte savedFieldMask;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterCall3;
  double forwardedFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  double incomingStackWord_ffffff98;
  double incomingStackWord_ffffffa0;
  double incomingStackWord_ffffffa8;
  
  savedFieldMask = *(ushort *)(glContext + 0x3538) != 0x1e01;
  if ((bool)savedFieldMask) {
    *savedStateRecord = (uint)*(ushort *)(glContext + 0x3538);
    *(undefined2 *)(glContext + 0x3538) = 0x1e01;
    *(uint *)(glContext + 800) = *(uint *)(glContext + 800) | 1;
  }
  *(undefined4 *)(glContext + 0x3534) = 4;
  _gleUpdateTextureParams(glContext,0);
  forwardedFpr1 = f1AfterCall;
  if (*(byte *)(glContext + 0x34da) != 0) {
    savedStateRecord[1] = (uint)*(byte *)(glContext + 0x34da);
    *(undefined1 *)(glContext + 0x34da) = 0;
    _gleUpdatePolyMode(glContext);
    savedFieldMask = savedFieldMask | 2;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800000;
    forwardedFpr1 = f1AfterCall1;
  }
  if (*(byte *)(glContext + 0x34d8) != 0) {
    savedStateRecord[2] = (uint)*(byte *)(glContext + 0x34d8);
    savedFieldMask = savedFieldMask | 4;
    *(undefined1 *)(glContext + 0x34d8) = 0;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x2000000;
  }
  if (*(byte *)(glContext + 0x34dd) != 0) {
    savedStateRecord[3] = (uint)*(byte *)(glContext + 0x34dd);
    savedFieldMask = savedFieldMask | 8;
    *(undefined1 *)(glContext + 0x34dd) = 0;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800000;
  }
  if (*(byte *)(glContext + 0x34d9) != 0) {
    savedStateRecord[4] = (uint)*(byte *)(glContext + 0x34d9);
    savedFieldMask = savedFieldMask | 0x10;
    *(undefined1 *)(glContext + 0x34d9) = 0;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800000;
  }
  if (*(byte *)(glContext + 0x4664) != 0) {
    savedStateRecord[6] = (uint)*(byte *)(glContext + 0x4664);
    *(undefined1 *)(glContext + 0x4664) = 0;
    savedFieldMask = savedFieldMask | 0x40;
    _gleVPDisable(glContext);
    forwardedFpr1 = f1AfterCall2;
  }
  if (*(uint *)(glContext + 0x5430) != 0) {
    savedStateRecord[7] = *(uint *)(glContext + 0x5430);
    *(undefined4 *)(glContext + 0x5430) = 0;
    savedFieldMask = savedFieldMask | 0x80;
    _gleVPDisable(glContext);
    forwardedFpr1 = f1AfterCall3;
  }
  savedStateRecord[5] = *(uint *)(glContext + 0x4ff4);
  savedStateRecord[8] = *(uint *)(glContext + 0x1ba0);
  savedStateRecord[9] = *(uint *)(glContext + 0x1ba4);
  savedStateRecord[10] = *(uint *)(glContext + 0x1ba8);
  savedStateRecord[0xb] = *(uint *)(glContext + 0x1bac);
  framebufferObject = *(int *)(glContext + 0x744c);
  *(undefined4 *)(glContext + 0x1ba4) = 0;
  *(undefined4 *)(glContext + 0x1ba0) = 0;
  if (framebufferObject == 0) {
    drawableWidthThenDrawableHeight = *(uint *)(glContext + 0x471c);
  }
  else {
    drawableWidthThenDrawableHeight = (uint)*(ushort *)(framebufferObject + 0xca);
  }
  *(uint *)(glContext + 0x1ba8) = drawableWidthThenDrawableHeight;
  if (framebufferObject == 0) {
    drawableWidthThenDrawableHeight = *(uint *)(glContext + 0x4720);
  }
  else {
    drawableWidthThenDrawableHeight = (uint)*(ushort *)(framebufferObject + 0xcc);
  }
  *(uint *)(glContext + 0x1bac) = drawableWidthThenDrawableHeight;
  ((void (*)())_gleUpdateViewScissorData)(glContext,forwardedFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  _gleCopyMatrix(glContext + 0x1c80,savedStateRecord + 0xc);
  _gleCopyMatrix(glContext + 0x1cc0,savedStateRecord + 0x1c);
  _gleCopyMatrix(glContext + *(int *)(glContext + 0x53d4) * 0x40 + 0x1fc0,savedStateRecord + 0x2c);
  _glMatrixMode_Exec(glContext,0x1701);
  _glLoadIdentity_Exec(glContext);
  framebufferObject = *(int *)(glContext + 0x744c);
  if (framebufferObject == 0) {
    drawableWidthThenDrawableHeight = *(uint *)(glContext + 0x471c);
  }
  else {
    drawableWidthThenDrawableHeight = (uint)*(ushort *)(framebufferObject + 0xca);
  }
  if (framebufferObject == 0) {
    drawableHeight = *(uint *)(glContext + 0x4720);
  }
  else {
    drawableHeight = (uint)*(ushort *)(framebufferObject + 0xcc);
  }
  ((void (*)())_glOrtho_Exec)(glContext,DOUBLE_00108d60,
                (double)CONCAT44(0x43300000,drawableWidthThenDrawableHeight ^ 0x80000000) - DOUBLE_00108d58,DOUBLE_00108d60,
                (double)CONCAT44(0x43300000,drawableHeight ^ 0x80000000) - DOUBLE_00108d58,DOUBLE_00108d60,
                DOUBLE_00108dc8,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,incomingStackWord_ffffff90,incomingStackWord_ffffff98,
                incomingStackWord_ffffffa0,incomingStackWord_ffffffa8);
  _glMatrixMode_Exec(glContext,0x1700);
  _glLoadIdentity_Exec(glContext);
  _glMatrixMode_Exec(glContext,0x1702);
  _glLoadIdentity_Exec(glContext);
  return savedFieldMask;
}

/* _gleDrawPixelsRestoreState @ 0xca0dc (408 bytes) */
void _gleDrawPixelsRestoreState(glContext, savedDrawState, savedStateMask)
  int glContext;
  int savedDrawState;
  uint savedStateMask;
{
  double f1AfterCall;
  double f1AfterCall1;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  if ((savedStateMask & 1) != 0) {
    *(undefined2 *)(glContext + 0x3538) = *(undefined2 *)(savedDrawState + 2);
    *(uint *)(glContext + 800) = *(uint *)(glContext + 800) | 1;
  }
  *(undefined4 *)(glContext + 0x3534) = 0;
  _gleUpdateTextureParams(glContext,0);
  forwardedFloatArg1 = f1AfterCall;
  if ((savedStateMask & 2) != 0) {
    *(undefined1 *)(glContext + 0x34da) = *(undefined1 *)(savedDrawState + 7);
    _gleUpdatePolyMode(glContext);
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800000;
    forwardedFloatArg1 = f1AfterCall1;
  }
  if ((savedStateMask & 4) != 0) {
    *(undefined1 *)(glContext + 0x34d8) = *(undefined1 *)(savedDrawState + 0xb);
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x2000000;
  }
  if ((savedStateMask & 8) != 0) {
    *(undefined1 *)(glContext + 0x34dd) = *(undefined1 *)(savedDrawState + 0xf);
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800000;
  }
  if ((savedStateMask & 0x10) != 0) {
    *(undefined1 *)(glContext + 0x34d9) = *(undefined1 *)(savedDrawState + 0x13);
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800000;
  }
  if (((savedStateMask & 0x40) != 0) &&
     (*(undefined1 *)(glContext + 0x4664) = *(undefined1 *)(savedDrawState + 0x1b),
     *(int *)(savedDrawState + 0x18) != 0)) {
    forwardedFloatArg1 = (double)((double (*)())_gleVPEnable)(glContext,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  }
  if (((savedStateMask & 0x80) != 0) &&
     (*(undefined4 *)(glContext + 0x5430) = *(undefined4 *)(savedDrawState + 0x1c),
     *(int *)(savedDrawState + 0x1c) != 0)) {
    forwardedFloatArg1 = (double)((double (*)())_gleVPEnable)(glContext,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  }
  *(undefined4 *)(glContext + 0x1ba0) = *(undefined4 *)(savedDrawState + 0x20);
  *(undefined4 *)(glContext + 0x1ba4) = *(undefined4 *)(savedDrawState + 0x24);
  *(undefined4 *)(glContext + 0x1ba8) = *(undefined4 *)(savedDrawState + 0x28);
  *(undefined4 *)(glContext + 0x1bac) = *(undefined4 *)(savedDrawState + 0x2c);
  ((void (*)())_gleUpdateViewScissorData)(glContext,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  _glMatrixMode_Exec(glContext,0x1701);
  _glLoadMatrixf_Exec(glContext,savedDrawState + 0x30);
  _glMatrixMode_Exec(glContext,0x1700);
  _glLoadMatrixf_Exec(glContext,savedDrawState + 0x70);
  _glMatrixMode_Exec(glContext,0x1702);
  _glLoadMatrixf_Exec(glContext,savedDrawState + 0xb0);
  *(undefined4 *)(glContext + 0x4ff4) = *(undefined4 *)(savedDrawState + 0x14);
  _gleUpdateMatrixMode(glContext);
  return;
}

/* _pixelBoundaryBottomLeft @ 0xca274 (100 bytes) */
uint _pixelBoundaryBottomLeft(float floatArg1)
{
  uint integerPart;
  
  integerPart = (uint)(int)floatArg1;
  if ((floatArg1 - (float)((double)CONCAT44(0x43300000,integerPart ^ 0x80000000) - DOUBLE_00108d58)) <=
      FLOAT_00108e90) {
    return integerPart;
  }
  return integerPart + 1;
}

/* _pixelBoundaryTopRight @ 0xca2d8 (92 bytes) */
uint _pixelBoundaryTopRight(float floatArg1)
{
  uint truncatedValue;
  
  truncatedValue = (uint)(int)floatArg1;
  if (!(FLOAT_00108e90 <
       (floatArg1 - (float)((double)CONCAT44(0x43300000,truncatedValue ^ 0x80000000) - DOUBLE_00108d58))))
  {
    return truncatedValue;
  }
  return truncatedValue + 1;
}

/* _pixelCenters @ 0xca334 (160 bytes) */
int _pixelCenters(float floatArg1,float floatArg2,double floatArg3)
{
  int boundaryDistance;
  int firstBoundary;
  int secondBoundary;
  
  if ((double)FLOAT_00108e50 <= floatArg3) {
    firstBoundary = ((uint (*)())_pixelBoundaryBottomLeft)(floatArg1);
    secondBoundary = ((uint (*)())_pixelBoundaryTopRight)(floatArg2);
  }
  else {
    firstBoundary = ((uint (*)())_pixelBoundaryTopRight)(floatArg1);
    secondBoundary = ((uint (*)())_pixelBoundaryBottomLeft)(floatArg2);
  }
  boundaryDistance = firstBoundary - secondBoundary;
  if (firstBoundary <= secondBoundary) {
    boundaryDistance = secondBoundary - firstBoundary;
  }
  return boundaryDistance;
}

/* _gleDrawPixelsFast @ 0xca3d4 (3376 bytes) */
int _gleDrawPixelsFast(glContext, width, height, format, typeThenTextureType, pixels)
  int glContext;
  uint width;
  uint height;
  int format;
  int typeThenTextureType;
  int pixels;
{
  bool rendererInfoByte79ZeroThenStateClean;
  float zoomXSignF;
  float nextTileXOffsetF;
  float zoomYSignF;
  float nextTileYOffsetF;
  float nextTileDestX;
  float quadX1;
  float nextTileDestY;
  float quadY1;
  char rendererInfoByte79;
  float rasterPosY;
  int slotOffset;
  int glContextPlus10000Copy2;
  int slotOffset2;
  double intToDoubleBias2;
  int *dirtyFlagWords3;
  uint texUnitCount;
  uint imageHeight;
  int texUnitStateThenFormatThenFilterWidthThenPixelBytes;
  int tileQuadHeightInt;
  int tileHeightInt;
  int *texUnitFuncTablePtr;
  int *textureLevel;
  int *texUnitStateCursor;
  int *dirtyFlagWordsCursor;
  int textureType;
  undefined4 staleR4ForQuadVertex1;
  undefined4 staleR4ForQuadVertex2;
  undefined4 staleR4ForQuadVertex3;
  undefined4 staleR4ForQuadVertex4;
  undefined4 textureInternalFormat;
  int typeThenFilterHeightThenZero;
  int drawTexture;
  int pixelsThenVertexEndPtr;
  int slotOffset3;
  int remaining;
  int loopIndex;
  int matrixFuncDirty;
  undefined2 levelHeight;
  undefined4 *texUnitArgPtrThenStateCopyCursor;
  int transferState;
  uint tileXCounter;
  int sourceFormat;
  uint tileYCounter;
  uint *drawPixelsShare;
  int framebufferObjectThenGlContextPlus10000Copy3;
  int framebufferObjectThenGlContextPlus10000Copy3;
  int dirtyWordValue;
  uint imageWidth;
  uint loopIndex2;
  uint boundaryX;
  uint slotIndex;
  uint dirtyWord3ThenMasked;
  uint tileRowBytes;
  uint boundaryY;
  uint loopIndex3;
  uint dispatchFlags;
  float zoomXSign;
  float doubleZero;
  double forwardedFloatArg4;
  double tileRowBytesD;
  double forwardedFpr1;
  double f1AfterCall;
  double f1AfterCallUnreferenced;
  double f1AfterCall2;
  double minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  float tileXOffsetF;
  float tileHeight;
  float scaledTileHeight;
  float tileYOffsetF;
  double absZoomX;
  double rasterPosYDouble;
  double absZoomY;
  double zoomX;
  double f2;
  double zoomYSign;
  double zoomY;
  float tileWidth;
  double destYFraction;
  double rasterPosXDouble;
  double intToDoubleBias;
  undefined4 incomingStackWord_fffffd90;
  undefined4 incomingStackWord_fffffd94;
  undefined4 incomingStackWord_fffffd98;
  undefined4 incomingStackWord_fffffd9c;
  float quadY0;
  float quadX0;
  float tileDestY;
  float tileDestX;
  uint tileYOffset;
  uint tileXOffset;
  undefined1 savedDrawState [240];
  undefined4 intToDoubleHigh1;
  uint intToDoubleLow1;
  undefined4 intToDoubleHigh2;
  uint intToDoubleLow2;
  undefined4 intToDoubleHigh3;
  uint intToDoubleLow3;
  longlong doubleToIntScratch1;
  undefined8 doubleToIntScratch2;
  longlong doubleToIntScratch3;
  undefined4 savedDrawStateToken;
  int convertedPixels;
  int sourcePixels;
  int glContextPlus10000Copy;
  int *dirtyFlagWords2;
  int glContextPlus10000;
  int *dirtyFlagWords;
  
  zoomY = (double)*(float *)(glContext + 0x31ac);
  convertedPixels = 0;
  doubleZero = (double)FLOAT_00108e50;
  zoomX = (double)*(float *)(glContext + 0x31a8);
  tileDestX = *(float *)(glContext + 0x2e0);
  rasterPosXDouble = (double)tileDestX;
  rasterPosY = *(float *)(glContext + 0x2e4);
  rasterPosYDouble = (double)rasterPosY;
  f2 = (double)*(float *)(glContext + 0x2e8);
  absZoomY = zoomY;
  if (!((double)doubleZero <= zoomY)) {
    absZoomY = -zoomY;
  }
  absZoomX = zoomX;
  if (!((double)doubleZero <= zoomX)) {
    absZoomX = -zoomX;
  }
  zoomXSignF = FLOAT_00108e54;
  if (zoomX < (double)doubleZero) {
    zoomXSignF = FLOAT_00108e58;
  }
  zoomXSign = (double)zoomXSignF;
  zoomYSignF = FLOAT_00108e54;
  if (zoomY < (double)FLOAT_00108e50) {
    zoomYSignF = FLOAT_00108e58;
  }
  zoomYSign = (double)zoomYSignF;
  if ((((((zoomX == (double)FLOAT_00108e54) && (zoomY == (double)FLOAT_00108e54)) &&
        ((int)width < 0x201)) &&
       ((((int)height < 0x201 && (*(char *)(glContext + 0x30c6) == '\0')) &&
        ((*(char *)(glContext + 0x30e4) == '\0' &&
         ((*(char *)(glContext + 0x3128) == '\0' && ((*(uint *)(glContext + 0x3520) & 3) == 0)))))))) &&
      ((*(char *)(glContext + 0x3ce4) == '\0' &&
       (((*(char *)(glContext + 0x41f8) == '\0' && (*(char *)(glContext + 0x316a) == '\0')) &&
        (*(char *)(glContext + 0x3193) == '\0')))))) &&
     (((*(char *)(glContext + 0x313c) == '\0' && (*(char *)(glContext + 0x31a0) != '\0')) &&
      (((*(char *)(glContext + 0x31a1) != '\0' &&
        ((*(char *)(glContext + 0x31a2) != '\0' && (*(char *)(glContext + 0x31a3) != '\0')))) &&
       (*(char *)(glContext + 0x466c) == '\0')))))) {
    return 0;
  }
  loopIndex2 = 0;
  texUnitCount = (uint)*(ushort *)(*(int *)(glContext + 0x468c) + 0xb4);
  if (texUnitCount != 0) {
    texUnitStateCursor = (int *)(glContext + 0x3534);
    do {
      texUnitStateThenFormatThenFilterWidthThenPixelBytes = *texUnitStateCursor;
      texUnitStateCursor = texUnitStateCursor + 0x1f;
      if (texUnitStateThenFormatThenFilterWidthThenPixelBytes != 0) {
        return 0;
      }
      loopIndex2 = loopIndex2 + 1;
    } while (loopIndex2 < texUnitCount);
  }
  if (format - 0x1901U < 2) {
    return 0;
  }
  texUnitStateThenFormatThenFilterWidthThenPixelBytes = format;
  typeThenFilterHeightThenZero = typeThenTextureType;
  pixelsThenVertexEndPtr = pixels;
  sourcePixels = pixels;
  textureType = ((int (*)())_gleDrawPixelsFastPickTextureType)(typeThenTextureType);
  imageWidth = width;
  imageHeight = height;
  if (((*(uint *)(glContext + 0x3410) & 0x1ff) == 0) &&
     (transferState = glContext + 0x31cc, sourceFormat = format, (*(uint *)(glContext + 0x3414) & 0xff0000) == 0))
  goto setupDrawPixelsShare;
  if (((*(uint *)(glContext + 0x3410) & 2) == 0) || (*(short *)(glContext + 0x3308) != -0x7fea)) {
    if (((*(uint *)(glContext + 0x3410) & 4) != 0) && (*(short *)(glContext + 0x3348) == -0x7fea)) {
      typeThenFilterHeightThenZero = *(int *)(glContext + 0x3354);
      texUnitStateThenFormatThenFilterWidthThenPixelBytes = *(int *)(glContext + 0x3350);
      goto computeImageSizeFromFilter;
    }
  }
  else {
    typeThenFilterHeightThenZero = *(int *)(glContext + 0x3314);
    texUnitStateThenFormatThenFilterWidthThenPixelBytes = *(int *)(glContext + 0x3310);
computeImageSizeFromFilter:
    imageHeight = (height - typeThenFilterHeightThenZero) + 1;
    imageWidth = (width - texUnitStateThenFormatThenFilterWidthThenPixelBytes) + 1;
  }
  texUnitStateThenFormatThenFilterWidthThenPixelBytes = _glePixelBytes(0x80e1,textureType);
  convertedPixels = _gleVecAlloc(texUnitStateThenFormatThenFilterWidthThenPixelBytes * imageWidth * imageHeight);
  texUnitStateThenFormatThenFilterWidthThenPixelBytes = _glePixelBytes(0x80e1,textureType);
  sourceFormat = 0x80e1;
  transferState = 0;
  ((void (*)())_CopySourceSubImageToTexture)(glContext,width,height,format,typeThenTextureType,pixels,width,height,imageWidth * texUnitStateThenFormatThenFilterWidthThenPixelBytes,0x80e1,
             textureType,convertedPixels,0,0,incomingStackWord_fffffd90,incomingStackWord_fffffd94,incomingStackWord_fffffd98,
             incomingStackWord_fffffd9c,glContext + 0x31cc,1,(double)FLOAT_00108e50,(double)FLOAT_00108e50,
             (double)zoomXSign,zoomYSign);
  sourcePixels = convertedPixels;
  texUnitStateThenFormatThenFilterWidthThenPixelBytes = format;
  typeThenFilterHeightThenZero = typeThenTextureType;
  pixelsThenVertexEndPtr = pixels;
  typeThenTextureType = textureType;
setupDrawPixelsShare:
  drawPixelsShare = (uint *)(glContext + 0x7488);
  if (*(int *)(glContext + 0x74a0) == 0) {
    ((void (*)())_gleInitDrawPixelsShareObject)(glContext,drawPixelsShare);
  }
  loopIndex3 = 0;
  *(int *)(glContext + 0x7498) = textureType;
  if (*(int *)(glContext + 0x7490) != 0) {
    do {
      slotOffset = loopIndex3 * 4;
      loopIndex3 = loopIndex3 + 1;
      *(short *)(*(int *)(slotOffset + *(int *)(glContext + 0x74a0)) + 0xd6) = (short)textureType;
    } while (loopIndex3 < *(uint *)(glContext + 0x7490));
  }
  savedDrawStateToken = ((int (*)())_gleDrawPixelsSaveState)(glContext,savedDrawState);
  tileXOffset = 0;
  tileWidth = (double)FLOAT_00108f18;
  if ((double)zoomXSign == (double)FLOAT_00108e54) {
    intToDoubleLow1 = ((uint (*)())_pixelBoundaryTopRight)(rasterPosXDouble);
    intToDoubleLow1 = intToDoubleLow1 ^ 0x80000000;
    intToDoubleHigh1 = 0x43300000;
    boundaryX = intToDoubleLow1;
  }
  else {
    intToDoubleLow2 = ((uint (*)())_pixelBoundaryBottomLeft)(rasterPosXDouble);
    intToDoubleLow2 = intToDoubleLow2 ^ 0x80000000;
    intToDoubleHigh2 = 0x43300000;
    boundaryX = intToDoubleLow2;
  }
  intToDoubleBias = DOUBLE_00108d58;
  tileXCounter = 0;
  if (0 < (int)imageWidth) {
    glContextPlus10000 = glContext + 0x10000;
    dirtyFlagWords = (int *)(glContext + 0x310);
    quadX0 = (float)((double)CONCAT44(0x43300000,boundaryX) - DOUBLE_00108d58);
    do {
      intToDoubleLow1 = imageWidth ^ 0x80000000;
      intToDoubleHigh2 = 0x43300000;
      intToDoubleLow2 = tileXOffset ^ 0x80000000;
      intToDoubleHigh1 = 0x43300000;
      tileXOffsetF = (double)(float)((double)CONCAT44(0x43300000,intToDoubleLow2) - intToDoubleBias);
      nextTileXOffsetF = (tileXOffsetF + tileWidth);
      if ((float)((double)CONCAT44(0x43300000,intToDoubleLow1) - intToDoubleBias) < nextTileXOffsetF) {
        intToDoubleHigh3 = 0x43300000;
        intToDoubleLow3 = imageWidth - tileXOffset ^ 0x80000000;
        tileWidth = (double)(float)((double)CONCAT44(0x43300000,intToDoubleLow3) - intToDoubleBias);
        nextTileXOffsetF = (tileXOffsetF + tileWidth);
      }
      tileHeight = (double)FLOAT_00108f18;
      nextTileDestX = ((float)((double)tileWidth * absZoomX) * zoomXSign + tileDestX);
      intToDoubleLow3 = ((int (*)())_pixelCenters)((double)tileDestX,(double)nextTileDestX,zoomX);
      intToDoubleHigh3 = 0x43300000;
      intToDoubleLow3 = intToDoubleLow3 ^ 0x80000000;
      doubleToIntScratch1 = (longlong)(int)nextTileXOffsetF;
      tileYOffset = 0;
      quadX1 = ((float)((double)CONCAT44(0x43300000,intToDoubleLow3) - intToDoubleBias) * zoomXSign + quadX0);
      if (zoomYSign == (double)FLOAT_00108e54) {
        boundaryY = ((uint (*)())_pixelBoundaryTopRight)(rasterPosYDouble);
        boundaryY = boundaryY ^ 0x80000000;
      }
      else {
        intToDoubleLow2 = ((uint (*)())_pixelBoundaryBottomLeft)(rasterPosYDouble);
        intToDoubleHigh2 = 0x43300000;
        intToDoubleLow2 = intToDoubleLow2 ^ 0x80000000;
        boundaryY = intToDoubleLow2;
      }
      intToDoubleBias2 = DOUBLE_00108d58;
      tileYCounter = 0;
      if (0 < (int)imageHeight) {
        glContextPlus10000Copy = glContextPlus10000;
        dirtyFlagWords2 = dirtyFlagWords;
        quadY0 = (float)((double)CONCAT44(0x43300000,boundaryY) - intToDoubleBias);
        tileDestY = rasterPosY;
        do {
          intToDoubleLow2 = imageHeight ^ 0x80000000;
          intToDoubleHigh3 = 0x43300000;
          intToDoubleLow3 = tileYOffset ^ 0x80000000;
          intToDoubleHigh2 = 0x43300000;
          tileYOffsetF = (double)(float)((double)CONCAT44(0x43300000,intToDoubleLow3) - intToDoubleBias2);
          nextTileYOffsetF = (tileYOffsetF + tileHeight);
          if ((float)((double)CONCAT44(0x43300000,intToDoubleLow2) - intToDoubleBias2) < nextTileYOffsetF) {
            intToDoubleHigh1 = 0x43300000;
            intToDoubleLow1 = imageHeight - tileYOffset ^ 0x80000000;
            tileHeight = (double)(float)((double)CONCAT44(0x43300000,intToDoubleLow1) - intToDoubleBias2);
            nextTileYOffsetF = (tileYOffsetF + tileHeight);
          }
          scaledTileHeight = (double)(float)((double)tileHeight * absZoomY);
          nextTileDestY = GH_FMADDS((float)((double)scaledTileHeight),(float)(zoomYSign),(float)((double)tileDestY));
          intToDoubleLow3 = ((int (*)())_pixelCenters)((double)tileDestY,(double)nextTileDestY,zoomY);
          glContextPlus10000Copy2 = glContextPlus10000Copy;
          intToDoubleHigh3 = 0x43300000;
          intToDoubleLow3 = intToDoubleLow3 ^ 0x80000000;
          doubleToIntScratch1 = (longlong)(int)nextTileYOffsetF;
          quadY1 = GH_FMADDS((float)((double)(float)((double)CONCAT44(0x43300000,intToDoubleLow3) - intToDoubleBias2)),(float)(zoomYSign),(float)((double)quadY0));
          if (!((double)tileWidth < (double)FLOAT_00108e54)) {
            minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3 = (double)scaledTileHeight;
            if ((double)tileHeight < (double)scaledTileHeight) {
              minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3 = (double)tileHeight;
            }
            if (!(minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3 < (double)FLOAT_00108e54)) {
              loopIndex3 = 0;
              if (*(char *)(glContextPlus10000Copy + -0x7a5c) != '\0') {
                framebufferObjectThenGlContextPlus10000Copy3 = glContext + 0x10000;
                do {
                  slotOffset2 = loopIndex3 * 4;
                  texUnitFuncTablePtr = (int *)(framebufferObjectThenGlContextPlus10000Copy3 + -0x777c);
                  loopIndex3 = loopIndex3 + 1;
                  texUnitArgPtrThenStateCopyCursor = (undefined4 *)(framebufferObjectThenGlContextPlus10000Copy3 + -0x7a54);
                  framebufferObjectThenGlContextPlus10000Copy3 = framebufferObjectThenGlContextPlus10000Copy3 + 0x2e0;
                  (**(code **)(*texUnitFuncTablePtr + 0x1c4))
                            (*texUnitArgPtrThenStateCopyCursor,1,
                             *(undefined4 *)
                              (*(int *)(*drawPixelsShare * 4 + *(int *)(glContext + 0x74a0)) + slotOffset2),texUnitStateThenFormatThenFilterWidthThenPixelBytes,
                             typeThenFilterHeightThenZero,pixelsThenVertexEndPtr,*(int *)(glContext + 0x74a0));
                } while (loopIndex3 < *(byte *)(glContextPlus10000Copy2 + -0x7a5c));
              }
              intToDoubleHigh3 = 0x43300000;
              doubleToIntScratch1 = (longlong)(int)tileDestY;
              intToDoubleLow3 = (int)tileDestY ^ 0x80000000;
              destYFraction = (double)(tileDestY -
                                 (float)((double)CONCAT44(0x43300000,intToDoubleLow3) - intToDoubleBias2));
              intToDoubleLow3 = _glePixelBytes(0x80e1,textureType);
              intToDoubleLow3 = intToDoubleLow3 ^ 0x80000000;
              intToDoubleHigh3 = 0x43300000;
              minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3 = (double)tileWidth * (double)(float)((double)CONCAT44(0x43300000,intToDoubleLow3) - intToDoubleBias2);
              tileRowBytesD = (double)(float)minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3;
              if (DOUBLE_00108d80 <= tileRowBytesD) {
                tileRowBytes = (uint)(int)(tileRowBytesD - DOUBLE_00108d80);
                doubleToIntScratch2 = (longlong)(int)tileRowBytes;
                tileRowBytes = tileRowBytes ^ 0x80000000;
              }
              else {
                tileRowBytes = (uint)(int)minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3;
                doubleToIntScratch1 = (longlong)(int)tileRowBytes;
              }
              tileHeightInt = (int)(double)tileHeight;
              doubleToIntScratch3 = (longlong)tileHeightInt;
              minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3 = (double)zoomXSign;
              forwardedFloatArg4 = zoomYSign;
              ((void (*)())_CopySourceSubImageToTexture)(glContext,imageWidth,imageHeight,sourceFormat,typeThenTextureType,sourcePixels,(int)(double)tileWidth,tileHeightInt,tileRowBytes,
                         0x80e1,textureType,
                         *(int *)(0x74a4 + glContext) +
                         *drawPixelsShare * *(int *)(glContext + 0x748c),tileXOffset,tileYOffset,incomingStackWord_fffffd90
                         ,incomingStackWord_fffffd94,incomingStackWord_fffffd98,incomingStackWord_fffffd9c,transferState,0,
                         (double)(tileDestX -
                                 (float)((double)CONCAT44(0x43300000,(int)tileDestX ^ 0x80000000) -
                                        intToDoubleBias2)),destYFraction,(double)zoomXSign,zoomYSign);
              drawTexture = *(int *)(*drawPixelsShare * 4 + *(int *)(glContext + 0x74a0));
              textureLevel = (int *)(drawTexture + 0xc4);
              _gleDeletePluginTextureLevel(glContext,drawTexture,textureLevel,0,0);
              *(short *)(drawTexture + 0xd0) = (short)(int)(double)tileWidth;
              if ((double)tileHeight < (double)scaledTileHeight) {
                levelHeight = (short)tileHeightInt;
              }
              else {
                tileQuadHeightInt = (int)((double)tileHeight * absZoomY);
                (*(unsigned short *)((unsigned char *)&(doubleToIntScratch2) + 6)) = (undefined2)tileQuadHeightInt;
                levelHeight = (*(unsigned short *)((unsigned char *)&(doubleToIntScratch2) + 6));
                doubleToIntScratch2 = (longlong)tileQuadHeightInt;
              }
              *(undefined2 *)(drawTexture + 0xd2) = levelHeight;
              *(undefined2 *)(drawTexture + 200) = *(undefined2 *)(drawTexture + 0xd0);
              *(undefined2 *)(drawTexture + 0xca) = *(undefined2 *)(drawTexture + 0xd2);
              textureInternalFormat = 0x8058;
              if (textureType != 0x8367) {
                textureInternalFormat = 0x8057;
              }
              texUnitStateThenFormatThenFilterWidthThenPixelBytes = 0;
              typeThenFilterHeightThenZero = 0;
              forwardedFpr1 = (double)_gleCreatePluginTextureLevel
                                           (glContext,*(undefined4 *)
                                                     (*drawPixelsShare * 4 + *(int *)(glContext + 0x74a0)),
                                            textureLevel,0,0,textureInternalFormat);
              loopIndex3 = 0;
              if (*(char *)(glContextPlus10000Copy2 + -0x7a5c) != '\0') {
                texUnitArgPtrThenStateCopyCursor = (undefined4 *)(glContext + 0x86e8);
                do {
                  slotOffset3 = loopIndex3 * 4;
                  loopIndex3 = loopIndex3 + 1;
                  *texUnitArgPtrThenStateCopyCursor = *(undefined4 *)
                              (*(int *)(*drawPixelsShare * 4 + *(int *)(glContext + 0x74a0)) + slotOffset3);
                  texUnitArgPtrThenStateCopyCursor = texUnitArgPtrThenStateCopyCursor + 0xb8;
                } while (loopIndex3 < *(byte *)(glContextPlus10000Copy2 + -0x7a5c));
              }
              matrixFuncDirty = *(int *)(glContext + 0x50ac);
              *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 1;
              if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
                _gleUpdateMatrixFunc(glContext);
                forwardedFpr1 = f1AfterCall;
              }
              dirtyFlagWords3 = dirtyFlagWords2;
              if (*(char *)(glContext + 0x4691) != '\0') {
                framebufferObjectThenGlContextPlus10000Copy3 = *(int *)(glContext + 0x744c);
                rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
                if ((framebufferObjectThenGlContextPlus10000Copy3 != 0) && (*(int *)(framebufferObjectThenGlContextPlus10000Copy3 + 0xec) != 0)) {
                  ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObjectThenGlContextPlus10000Copy3 + 0x10,textureLevel,texUnitStateThenFormatThenFilterWidthThenPixelBytes,typeThenFilterHeightThenZero,textureInternalFormat,matrixFuncDirty,forwardedFpr1,
                             destYFraction,minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3,forwardedFloatArg4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
                  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
                  forwardedFpr1 = forwardedFpr1;
                }
                if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadDirtyWord3:
                  dirtyWord3ThenMasked = dirtyFlagWords3[3];
                }
                else {
                  loopIndex = 0;
                  dirtyFlagWordsCursor = dirtyFlagWords3 + 5;
                  do {
                    dirtyWordValue = *dirtyFlagWordsCursor;
                    dirtyFlagWordsCursor = dirtyFlagWordsCursor + 1;
                    if (dirtyWordValue != 0) {
                      dirtyFlagWords3[3] = dirtyFlagWords3[3] | 0x800000;
                      break;
                    }
                    loopIndex = loopIndex + 1;
                  } while (loopIndex < 9);
                  dirtyWord3ThenMasked = dirtyFlagWords3[3];
                  if ((dirtyWord3ThenMasked & 0x15555) != 0) {
                    if (*(char *)(glContext + 0x2e54) != '\0') {
                      textureLevel = (int *)0x0;
                      forwardedFpr1 = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
                    }
                    if (*(char *)(glContext + 0x3094) != '\0') {
                      textureLevel = (int *)((int)((unsigned char *)0x0) + 1);
                      forwardedFpr1 = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
                    }
                    goto loadDirtyWord3;
                  }
                }
                rendererInfoByte79ZeroThenStateClean = rendererInfoByte79 == '\0';
                if (rendererInfoByte79ZeroThenStateClean) {
                  dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
                }
                else {
                  dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
                }
                if (rendererInfoByte79ZeroThenStateClean) {
                  rendererInfoByte79ZeroThenStateClean = ((*dirtyFlagWords3 == 0 && dirtyFlagWords3[1] == 0) && dirtyWord3ThenMasked == 0) && dirtyFlagWords3[4] == 0;
                }
                else {
                  rendererInfoByte79ZeroThenStateClean = (((*dirtyFlagWords3 == 0 && dirtyFlagWords3[1] == 0) && (dirtyFlagWords3[2] & 0xfffffffdU) == 0)
                          && dirtyWord3ThenMasked == 0) && dirtyFlagWords3[4] == 0;
                }
                if (!rendererInfoByte79ZeroThenStateClean) {
                  if (*(char *)(glContextPlus10000Copy2 + -0x7a58) == *(char *)(glContextPlus10000Copy2 + -0x7a5a)) {
                    dispatchFlags = (**(code **)(glContext + 0x4788))
                                       (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,dirtyFlagWords3);
                    if ((((dispatchFlags & 3) != (uint)*(byte *)(glContext + 0x7580)) ||
                        ((dispatchFlags & 4) != (uint)*(byte *)(glContext + 0x7581))) ||
                       (forwardedFpr1 = f1AfterCall2,
                       (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0'))) {
                      if ((dispatchFlags & 4) == 0) {
                        dispatchFlags = dispatchFlags & 0xfffffffe;
                        dirtyFlagWords3[3] = dirtyFlagWords3[3] | 0x10000000;
                      }
                      forwardedFpr1 = (double)((double (*)())_gleUpdateDispatchCodeChange)(glContext,dispatchFlags);
                      if (*(char *)(glContext + 0x759d) == '\0') {
                        if (*(int *)(glContext + 0x7574) != 0) {
                          return 1;
                        }
                        *(undefined4 *)(glContext + 0x7574) = 0x506;
                        return 1;
                      }
                    }
                  }
                  else {
                    forwardedFpr1 = (double)((double (*)())_gleSwitchToNonRevertRenderer)(glContext);
                  }
                  remaining = 0x13;
                  textureLevel = dirtyFlagWords3;
                  do {
                    *textureLevel = 0;
                    textureLevel = textureLevel + 1;
                    remaining = remaining + -1;
                  } while (remaining != 0);
                }
              }
              ((void (*)())_glBegin_Exec)(glContext,7,forwardedFpr1,destYFraction,minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3,forwardedFloatArg4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
              *(undefined4 *)(glContext + 0x128) = *(undefined4 *)(glContext + 0x20);
              *(float *)(glContext + 300) = *(float *)(glContext + 0x24);
              *(undefined4 *)(glContext + 0x120) = 0;
              *(undefined4 *)(glContext + 0x124) = 0;
              (**(code **)(glContext + 0x4884))
                        (glContext,staleR4ForQuadVertex1,textureLevel,texUnitStateThenFormatThenFilterWidthThenPixelBytes,typeThenFilterHeightThenZero,*(undefined4 *)(glContext + 0x4858),
                         (double)quadX0,(double)quadY0,f2,(double)*(float *)(glContext + 0x24));
              *(float *)(glContext + 0x120) = (float)(double)tileWidth;
              *(undefined4 *)(glContext + 0x128) = *(undefined4 *)(glContext + 0x20);
              *(undefined4 *)(glContext + 0x124) = 0;
              *(undefined4 *)(glContext + 300) = *(undefined4 *)(glContext + 0x24);
              (**(code **)(glContext + 0x4884))
                        (glContext,staleR4ForQuadVertex2,textureLevel,texUnitStateThenFormatThenFilterWidthThenPixelBytes,typeThenFilterHeightThenZero,*(undefined4 *)(glContext + 0x4858),
                         (double)quadX1,(double)quadY0,f2);
              *(float *)(glContext + 0x120) = (float)(double)tileWidth;
              minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3 = (double)scaledTileHeight;
              if ((double)tileHeight < (double)scaledTileHeight) {
                minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3 = (double)tileHeight;
              }
              *(float *)(glContext + 0x124) = (float)minTileExtentThenTileRowBytesAsDoubleThenForwardedFloatArg3;
              *(undefined4 *)(glContext + 0x128) = *(undefined4 *)(glContext + 0x20);
              *(undefined4 *)(glContext + 300) = *(undefined4 *)(glContext + 0x24);
              (**(code **)(glContext + 0x4884))
                        (glContext,staleR4ForQuadVertex3,textureLevel,texUnitStateThenFormatThenFilterWidthThenPixelBytes,typeThenFilterHeightThenZero,*(undefined4 *)(glContext + 0x4858),
                         (double)quadX1,(double)quadY1,f2);
              *(undefined4 *)(glContext + 0x120) = 0;
              if ((double)tileHeight < (double)scaledTileHeight) {
                scaledTileHeight = (double)tileHeight;
              }
              *(float *)(glContext + 0x124) = (float)(double)scaledTileHeight;
              *(undefined4 *)(glContext + 0x128) = *(undefined4 *)(glContext + 0x20);
              *(float *)(glContext + 300) = *(float *)(glContext + 0x24);
              pixelsThenVertexEndPtr = *(int *)(glContext + 0x4858);
              (**(code **)(glContext + 0x4884))
                        (glContext,staleR4ForQuadVertex4,textureLevel,texUnitStateThenFormatThenFilterWidthThenPixelBytes,typeThenFilterHeightThenZero,pixelsThenVertexEndPtr,(double)quadX0,(double)quadY1,
                         f2,(double)*(float *)(glContext + 0x24));
              _glEnd_Exec(glContext);
              slotIndex = *drawPixelsShare;
              *drawPixelsShare = slotIndex + 1;
              if (*(uint *)(glContext + 0x7490) <= slotIndex + 1) {
                *drawPixelsShare = 0;
              }
            }
          }
          tileYCounter = (uint)(int)((double)(float)((double)CONCAT44(0x43300000,tileYCounter ^ 0x80000000) - intToDoubleBias2)
                         + (double)tileHeight);
          doubleToIntScratch3 = (longlong)(int)tileYCounter;
          quadY0 = quadY1;
          tileDestY = nextTileDestY;
          tileYOffset = (int)nextTileYOffsetF;
        } while ((int)tileYCounter < (int)imageHeight);
      }
      intToDoubleLow3 = tileXCounter ^ 0x80000000;
      intToDoubleHigh3 = 0x43300000;
      tileXCounter = (uint)(int)((double)(float)((double)CONCAT44(0x43300000,intToDoubleLow3) - intToDoubleBias) + (double)tileWidth);
      doubleToIntScratch3 = (longlong)(int)tileXCounter;
      quadX0 = quadX1;
      tileDestX = nextTileDestX;
      tileXOffset = (int)nextTileXOffsetF;
    } while ((int)tileXCounter < (int)imageWidth);
  }
  ((void (*)())_gleDrawPixelsRestoreState)(glContext,savedDrawState,savedDrawStateToken);
  if (convertedPixels != 0) {
    _gleVecFree(convertedPixels);
  }
  return 1;
}

/* _gleSetEnable_TEXTURE_1D @ 0xcb104 (80 bytes) */
void _gleSetEnable_TEXTURE_1D(glContext, cap, enable)
  int glContext;
  undefined4 cap;
  int enable;
{
  uint newBits;
  int texUnitState;
  uint texUnit;
  uint oldBits;
  
  texUnit = *(uint *)(glContext + 0x53d4);
  if (texUnit < 8) {
    texUnitState = texUnit * 0x7c + glContext;
    oldBits = *(uint *)(texUnitState + 0x3534);
    newBits = oldBits & 0xffffffef | enable << 4;
    if (oldBits == newBits) {
      return;
    }
    *(uint *)(texUnitState + 0x3534) = newBits;
    _gleUpdateTextureParams(glContext,texUnit);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _gleSetEnable_TEXTURE_CUBE_MAP @ 0xcb154 (76 bytes) */
void _gleSetEnable_TEXTURE_CUBE_MAP(glContext, cap, enable)
  int glContext;
  undefined4 cap;
  uint enable;
{
  uint newBits;
  int texUnitState;
  uint texUnit;
  uint oldBits;
  
  texUnit = *(uint *)(glContext + 0x53d4);
  if (texUnit < 8) {
    texUnitState = texUnit * 0x7c + glContext;
    oldBits = *(uint *)(texUnitState + 0x3534);
    newBits = oldBits & 0xfffffffe | enable;
    if (oldBits == newBits) {
      return;
    }
    *(uint *)(texUnitState + 0x3534) = newBits;
    _gleUpdateTextureParams(glContext,texUnit);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _gleSetEnable_SHARED_TEXTURE_PALETTE_EXT @ 0xcb1a0 (100 bytes) */
void _gleSetEnable_SHARED_TEXTURE_PALETTE_EXT(glContext, cap, enable)
  int glContext;
  undefined4 cap;
  int enable;
{
  uint newBits;
  int texUnitState;
  uint oldBits;
  uint texUnit;
  
  texUnit = *(uint *)(glContext + 0x53d4);
  if (texUnit < 8) {
    texUnitState = texUnit * 0x7c + glContext;
    oldBits = *(uint *)(texUnitState + 0x3534);
    newBits = oldBits & 0xfffffeff | enable << 8;
    if (oldBits == newBits) {
      return;
    }
    *(uint *)(texUnitState + 0x3534) = newBits;
    *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 1 << (texUnit & 0x3f);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _gleSetEnable_LINE_STIPPLE @ 0xcb204 (32 bytes) */
void _gleSetEnable_LINE_STIPPLE(glContext, cap, enable)
  int glContext;
  undefined4 cap;
  uint enable;
{
  if (*(byte *)(glContext + 0x318c) == enable) {
    return;
  }
  *(char *)(glContext + 0x318c) = (char)enable;
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x10000;
  return;
}

/* _gleSetEnable_POLYGON_STIPPLE @ 0xcb224 (32 bytes) */
void _gleSetEnable_POLYGON_STIPPLE(glContext, cap, enable)
  int glContext;
  undefined4 cap;
  uint enable;
{
  if (*(byte *)(glContext + 0x34d8) == enable) {
    return;
  }
  *(char *)(glContext + 0x34d8) = (char)enable;
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x2000000;
  return;
}

/* _gleSetEnable_INDEX_LOGIC_OP @ 0xcb244 (32 bytes) */
void _gleSetEnable_INDEX_LOGIC_OP(glContext, cap, enable)
  int glContext;
  undefined4 cap;
  uint enable;
{
  if (*(byte *)(glContext + 0x3192) == enable) {
    return;
  }
  *(char *)(glContext + 0x3192) = (char)enable;
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x20000;
  return;
}

/* _gleSetEnable_COLOR_LOGIC_OP @ 0xcb264 (32 bytes) */
void _gleSetEnable_COLOR_LOGIC_OP(glContext, cap, enable)
  int glContext;
  undefined4 cap;
  uint enable;
{
  if (*(byte *)(glContext + 0x3193) == enable) {
    return;
  }
  *(char *)(glContext + 0x3193) = (char)enable;
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x20000;
  return;
}

