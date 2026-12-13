#include "decls.h"

/* _LFSStreamChunkListCreate @ 0xd1854 (12 bytes) */
int _LFSStreamChunkListCreate()
{
  undefined4 chunkList;
  
  chunkList = _calloc(0xc,1);
  return chunkList;
}

/* _LFSStreamChunkListCreateFromChunkList @ 0xd1860 (96 bytes) */
int _LFSStreamChunkListCreateFromChunkList(sourceList)
  int *sourceList;
{
  undefined4 newList;
  undefined4 newChunk;
  int chunk;
  
  newList = ((int (*)())_LFSStreamChunkListCreate)();
  for (chunk = *sourceList; chunk != 0; chunk = *(int *)(chunk + 0x4c)) {
    newChunk = _LFSStreamChunkCreateFromChunk(chunk);
    ((void (*)())_LFSStreamChunkListAddChunk)(newList,newChunk);
  }
  return newList;
}

/* _LFSStreamChunkListFree @ 0xd18c0 (80 bytes) */
void _LFSStreamChunkListFree(chunkList)
  int *chunkList;
{
  int chunk;
  
  chunk = *chunkList;
  while (chunk != 0) {
    ((void (*)())_LFSStreamChunkListRemoveChunk)(chunkList,chunk);
    chunk = *chunkList;
  }
  _free(chunkList);
  return;
}

/* _LFSStreamChunkListAddChunk @ 0xd1910 (64 bytes) */
void _LFSStreamChunkListAddChunk(chunkList, chunk)
  int *chunkList;
  int chunk;
{
  int headChunk;
  
  headChunk = *chunkList;
  if (*chunkList == 0) {
    headChunk = chunk;
  }
  *chunkList = headChunk;
  if (chunkList[1] != 0) {
    *(int *)(chunkList[1] + 0x4c) = chunk;
    *(int *)(chunk + 0x48) = chunkList[1];
  }
  chunkList[1] = chunk;
  chunkList[2] = chunkList[2] + 1;
  return;
}

/* _LFSStreamChunkListRemoveChunk @ 0xd1950 (120 bytes) */
void _LFSStreamChunkListRemoveChunk(chunkList, chunk)
  undefined4 *chunkList;
  int chunk;
{
  int previousChunk;
  
  previousChunk = *(int *)(chunk + 0x48);
  if (previousChunk == 0) {
    *chunkList = *(undefined4 *)(chunk + 0x4c);
    previousChunk = *(int *)(chunk + 0x48);
  }
  else {
    *(undefined4 *)(previousChunk + 0x4c) = *(undefined4 *)(chunk + 0x4c);
  }
  if (*(int *)(chunk + 0x4c) == 0) {
    chunkList[1] = previousChunk;
  }
  else {
    *(int *)(*(int *)(chunk + 0x4c) + 0x48) = previousChunk;
  }
  _LFSStreamChunkFree(chunk);
  chunkList[2] = chunkList[2] + -1;
  return;
}

/* _LFSStreamChunkListGetStream @ 0xd19c8 (280 bytes) */
void _LFSStreamChunkListGetStream(chunkList, outStream, outCount, forwardedArg4)
  int *chunkList;
  int outStream;
  int *outCount;
  undefined4 forwardedArg4;
{
  undefined4 streamWord;
  int wordIndex;
  int byteOffset;
  int chunk;
  uint subIndex;
  undefined4 *dstCursor;
  uint chunkWordCount;
  undefined1 scratchCount [12];
  
  wordIndex = 0;
  *outCount = 0;
  for (chunk = *chunkList; chunk != 0; chunk = *(int *)(chunk + 0x4c)) {
    _LFSStreamChunkGetStream(chunk,forwardedArg4,&chunkWordCount,0);
    *outCount = *outCount + chunkWordCount;
  }
  if ((outStream != 0) && (chunk = *chunkList, chunk != 0)) {
    byteOffset = 0;
    do {
      streamWord = _LFSStreamChunkGetStream(chunk,forwardedArg4,&chunkWordCount,0);
      wordIndex = wordIndex + 1;
      *(undefined4 *)(byteOffset + outStream) = streamWord;
      byteOffset = byteOffset + 4;
      if (1 < chunkWordCount) {
        chunkWordCount = chunkWordCount - 1;
        subIndex = 0;
        if (chunkWordCount != 0) {
          dstCursor = (undefined4 *)(wordIndex * 4 + outStream);
          do {
            subIndex = subIndex + 1;
            wordIndex = wordIndex + 1;
            streamWord = _LFSStreamChunkGetStream(chunk,forwardedArg4,scratchCount,subIndex);
            byteOffset = byteOffset + 4;
            *dstCursor = streamWord;
            dstCursor = dstCursor + 1;
          } while (subIndex < chunkWordCount);
        }
      }
      chunk = *(int *)(chunk + 0x4c);
    } while (chunk != 0);
  }
  return;
}

/* _LFSStreamChunkListCompare @ 0xd1b0c (132 bytes) */
int _LFSStreamChunkListCompare(listA, listB)
  int *listA;
  int *listB;
{
  undefined4 differs;
  int chunkCompareResult;
  int chunkA;
  int chunkB;
  
  chunkA = *listA;
  differs = 1;
  chunkB = *listB;
  if (listA[2] == listB[2]) {
    for (; (chunkA != 0 && (chunkB != 0)); chunkB = *(int *)(chunkB + 0x4c)) {
      chunkCompareResult = _LFSStreamChunkCompare(chunkA,chunkB);
      if (chunkCompareResult != 0) {
        return 1;
      }
      chunkA = *(int *)(chunkA + 0x4c);
    }
    differs = 0;
  }
  return differs;
}

/* _LFSStreamChunkListOutputDebugInfo @ 0xd1b90 (68 bytes) */
void _LFSStreamChunkListOutputDebugInfo(chunkList)
  int *chunkList;
{
  int chunk;
  
  for (chunk = *chunkList; chunk != 0; chunk = *(int *)(chunk + 0x4c)) {
    _LFSStreamChunkOutputDebugInfo(chunk);
  }
  return;
}

/* _LFSStreamCreate @ 0xd1bd4 (104 bytes) */
int _LFSStreamCreate()
{
  undefined4 *stream;
  undefined4 chunkList;
  
  stream = (undefined4 *)_calloc(0x18,1);
  chunkList = ((int (*)())_LFSStreamChunkListCreate)();
  *stream = chunkList;
  chunkList = ((int (*)())_LFSStreamChunkListCreate)();
  stream[1] = chunkList;
  chunkList = ((int (*)())_LFSStreamChunkListCreate)();
  stream[2] = chunkList;
  chunkList = ((int (*)())_LFSStreamChunkListCreate)();
  stream[3] = chunkList;
  chunkList = ((int (*)())_LFSStreamChunkListCreate)();
  stream[4] = chunkList;
  chunkList = ((int (*)())_LFSStreamChunkListCreate)();
  stream[5] = chunkList;
  return stream;
}

/* _LFSStreamFree @ 0xd1c3c (92 bytes) */
void _LFSStreamFree(stream)
  undefined4 *stream;
{
  ((void (*)())_LFSStreamChunkListFree)(*stream);
  ((void (*)())_LFSStreamChunkListFree)(stream[1]);
  ((void (*)())_LFSStreamChunkListFree)(stream[2]);
  ((void (*)())_LFSStreamChunkListFree)(stream[3]);
  ((void (*)())_LFSStreamChunkListFree)(stream[4]);
  ((void (*)())_LFSStreamChunkListFree)(stream[5]);
  _free(stream);
  return;
}

/* _LFSStreamAddConstantBinding @ 0xd1c98 (104 bytes) */
void _LFSStreamAddConstantBinding(stream, binding)
  undefined4 *stream;
  undefined4 *binding;
{
  undefined4 constantIndex;
  undefined1 *chunk;
  undefined4 envParameterIndex;
  undefined4 inlineConstantIndex;
  
  chunk = (undefined1 *)_LFSStreamChunkCreate();
  *chunk = 3;
  constantIndex = binding[1];
  envParameterIndex = binding[2];
  inlineConstantIndex = binding[3];
  *(undefined4 *)(chunk + 4) = *binding;
  *(undefined4 *)(chunk + 8) = constantIndex;
  *(undefined4 *)(chunk + 0xc) = envParameterIndex;
  *(undefined4 *)(chunk + 0x10) = inlineConstantIndex;
  *(undefined4 *)(chunk + 0x14) = binding[4];
  ((void (*)())_LFSStreamChunkListAddChunk)(*stream,chunk);
  return;
}

/* _LFSStreamAddPreliminaryPassRegisterInit @ 0xd1d00 (104 bytes) */
void _LFSStreamAddPreliminaryPassRegisterInit(stream, registerInit)
  int stream;
  undefined4 *registerInit;
{
  undefined4 initWord1;
  undefined1 *chunk;
  undefined4 initWord2;
  undefined4 initWord3;
  
  chunk = (undefined1 *)_LFSStreamChunkCreate();
  *chunk = 1;
  initWord1 = registerInit[1];
  initWord2 = registerInit[2];
  initWord3 = registerInit[3];
  *(undefined4 *)(chunk + 4) = *registerInit;
  *(undefined4 *)(chunk + 8) = initWord1;
  *(undefined4 *)(chunk + 0xc) = initWord2;
  *(undefined4 *)(chunk + 0x10) = initWord3;
  *(undefined4 *)(chunk + 0x14) = registerInit[4];
  ((void (*)())_LFSStreamChunkListAddChunk)(*(undefined4 *)(stream + 4),chunk);
  return;
}

/* _LFSStreamAddPreliminaryPassOperation @ 0xd1d68 (84 bytes) */
void _LFSStreamAddPreliminaryPassOperation(stream, operation)
  int stream;
  undefined4 operation;
{
  undefined1 *chunk;
  
  chunk = (undefined1 *)_LFSStreamChunkCreate();
  *chunk = 2;
  _memcpy(chunk + 4,operation,0x44);
  ((void (*)())_LFSStreamChunkListAddChunk)(*(undefined4 *)(stream + 8),chunk);
  return;
}

/* _LFSStreamAddOutputPassRegisterInit @ 0xd1dbc (104 bytes) */
void _LFSStreamAddOutputPassRegisterInit(stream, registerInit)
  int stream;
  undefined4 *registerInit;
{
  undefined4 registerInitWord1;
  undefined1 *chunk;
  undefined4 registerInitWord2;
  undefined4 registerInitWord3;
  
  chunk = (undefined1 *)_LFSStreamChunkCreate();
  *chunk = 1;
  registerInitWord1 = registerInit[1];
  registerInitWord2 = registerInit[2];
  registerInitWord3 = registerInit[3];
  *(undefined4 *)(chunk + 4) = *registerInit;
  *(undefined4 *)(chunk + 8) = registerInitWord1;
  *(undefined4 *)(chunk + 0xc) = registerInitWord2;
  *(undefined4 *)(chunk + 0x10) = registerInitWord3;
  *(undefined4 *)(chunk + 0x14) = registerInit[4];
  ((void (*)())_LFSStreamChunkListAddChunk)(*(undefined4 *)(stream + 0xc),chunk);
  return;
}

/* _LFSStreamAddOutputPassOperation @ 0xd1e24 (84 bytes) */
void _LFSStreamAddOutputPassOperation(stream, operation)
  int stream;
  undefined4 operation;
{
  undefined1 *chunk;
  
  chunk = (undefined1 *)_LFSStreamChunkCreate();
  *chunk = 2;
  _memcpy(chunk + 4,operation,0x44);
  ((void (*)())_LFSStreamChunkListAddChunk)(*(undefined4 *)(stream + 0x10),chunk);
  return;
}

/* _LFSStreamAddConstant @ 0xd1e78 (84 bytes) */
void _LFSStreamAddConstant(stream, constantValues)
  int stream;
  undefined4 constantValues;
{
  undefined1 *chunk;
  
  chunk = (undefined1 *)_LFSStreamChunkCreate();
  *chunk = 4;
  _memmove(chunk + 4,constantValues,0x10);
  ((void (*)())_LFSStreamChunkListAddChunk)(*(undefined4 *)(stream + 0x14),chunk);
  return;
}

/* _LFSStreamGetStream @ 0xd1ecc (628 bytes) */
void _LFSStreamGetStream(chunkLists, streamOut, sizeOut)
  int *chunkLists;
  uint *streamOut;
  int *sizeOut;
{
  uint *paddingCursor;
  int totalWords;
  uint wordOffset;
  uint lastListOffset;
  int listWords [7];
  
  ((void (*)())_LFSStreamChunkListGetStream)(*chunkLists,0,listWords,chunkLists);
  totalWords = listWords[0];
  ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[1],0,listWords,chunkLists);
  totalWords = totalWords + listWords[0];
  ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[2],0,listWords,chunkLists);
  totalWords = totalWords + listWords[0];
  ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[3],0,listWords,chunkLists);
  totalWords = totalWords + listWords[0];
  ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[4],0,listWords,chunkLists);
  totalWords = totalWords + listWords[0];
  ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[5],0,listWords,chunkLists);
  totalWords = totalWords + listWords[0];
  *sizeOut = (totalWords - (totalWords + 6U & 3)) + 10;
  if (streamOut != (uint *)0x0) {
    *streamOut = *(int *)(*chunkLists + 8) << 0x10 | 0x10000006;
    ((void (*)())_LFSStreamChunkListGetStream)(*chunkLists,streamOut + 6,listWords,chunkLists);
    wordOffset = listWords[0] + 6;
    streamOut[1] = *(int *)(chunkLists[1] + 8) << 0x10 | wordOffset | 0x10000000;
    ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[1],streamOut + wordOffset,listWords,chunkLists);
    wordOffset = wordOffset + listWords[0];
    streamOut[2] = *(int *)(chunkLists[2] + 8) << 0x10 | wordOffset | 0x10000000;
    ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[2],streamOut + wordOffset,listWords,chunkLists);
    wordOffset = wordOffset + listWords[0];
    streamOut[3] = *(int *)(chunkLists[3] + 8) << 0x10 | wordOffset | 0x10000000;
    ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[3],streamOut + wordOffset,listWords,chunkLists);
    wordOffset = wordOffset + listWords[0];
    streamOut[4] = *(int *)(chunkLists[4] + 8) << 0x10 | wordOffset | 0x10000000;
    ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[4],streamOut + wordOffset,listWords,chunkLists);
    lastListOffset = wordOffset + listWords[0] + 1;
    streamOut[wordOffset + listWords[0]] = 0;
    if ((lastListOffset & 3) != 0) {
      paddingCursor = streamOut + lastListOffset;
      do {
        lastListOffset = lastListOffset + 1;
        *paddingCursor = 0x50000000;
        paddingCursor = paddingCursor + 1;
      } while ((lastListOffset & 3) != 0);
    }
    streamOut[5] = *(int *)(chunkLists[5] + 8) << 0x10 | lastListOffset | 0x10000000;
    ((void (*)())_LFSStreamChunkListGetStream)(chunkLists[5],streamOut + lastListOffset,listWords,chunkLists);
  }
  return;
}

/* _LFSStreamCompare @ 0xd2148 (164 bytes) */
int _LFSStreamCompare(streamA, streamB)
  int streamA;
  int streamB;
{
  int listCompareResult;
  bool streamsDiffer;
  
  listCompareResult = ((int (*)())_LFSStreamChunkListCompare)(*(undefined4 *)(streamA + 4),*(undefined4 *)(streamB + 4));
  streamsDiffer = true;
  if (listCompareResult == 0) {
    listCompareResult = ((int (*)())_LFSStreamChunkListCompare)(*(undefined4 *)(streamA + 8),*(undefined4 *)(streamB + 8));
    streamsDiffer = true;
    if (listCompareResult == 0) {
      listCompareResult = ((int (*)())_LFSStreamChunkListCompare)(*(undefined4 *)(streamA + 0xc),*(undefined4 *)(streamB + 0xc));
      streamsDiffer = true;
      if (listCompareResult == 0) {
        listCompareResult = ((int (*)())_LFSStreamChunkListCompare)(*(undefined4 *)(streamA + 0x10),*(undefined4 *)(streamB + 0x10));
        streamsDiffer = true;
        if (listCompareResult == 0) {
          listCompareResult = ((int (*)())_LFSStreamChunkListCompare)(*(undefined4 *)(streamA + 0x14),*(undefined4 *)(streamB + 0x14));
          streamsDiffer = listCompareResult != 0;
        }
      }
    }
  }
  return streamsDiffer;
}

/* _LFSStreamOutputDebugInfo @ 0xd21ec (164 bytes) */
void _LFSStreamOutputDebugInfo(stream)
  undefined4 *stream;
{
  _puts("LFSStream {");
  ((void (*)())_LFSStreamChunkListOutputDebugInfo)(*stream);
  _puts("   preliminarypass {");
  ((void (*)())_LFSStreamChunkListOutputDebugInfo)(stream[1]);
  ((void (*)())_LFSStreamChunkListOutputDebugInfo)(stream[2]);
  _puts("   };");
  _puts("   outputpass {");
  ((void (*)())_LFSStreamChunkListOutputDebugInfo)(stream[3]);
  ((void (*)())_LFSStreamChunkListOutputDebugInfo)(stream[4]);
  _puts("   };");
  ((void (*)())_LFSStreamChunkListOutputDebugInfo)(stream[5]);
  _puts("};");
  return;
}

/* _gleFPChanged @ 0xd2290 (76 bytes) */
void _gleFPChanged(glContext)
  int glContext;
{
  undefined *setClipInterpFunc;
  
  _gleSelectVertexSubmitFunc(glContext);
  setClipInterpFunc = PTR__gleSetClipInterpFunc_00112038;
  *(undefined **)(glContext + 0x49c8) = PTR__gleSetEyeInterpFunc_0011203c;
  *(undefined **)(glContext + 0x49cc) = setClipInterpFunc;
  return;
}

/* _gleFPEnable @ 0xd22dc (64 bytes) */
void _gleFPEnable(glContext)
  int glContext;
{
  ((void (*)())_gleFPChanged)(glContext);
  _gleSelectVertexSubmitFunc(glContext);
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x1000000;
  return;
}

/* _gleFPDisable @ 0xd231c (64 bytes) */
void _gleFPDisable(glContext)
  int glContext;
{
  ((void (*)())_gleFPChanged)(glContext);
  _gleSelectVertexSubmitFunc(glContext);
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x1000000;
  return;
}

/* _zeroTargetExtractor @ 0xd235c (8 bytes) */
int _zeroTargetExtractor()
{
  return 0;
}

/* _gleGetHashMachineObjectNameTargetPairs @ 0xd2364 (400 bytes) */
void _gleGetHashMachineObjectNameTargetPairs(glContext, hashBuckets, objectType, valuePtr)
  int glContext;
  int *hashBuckets;
  int objectType;
  int *valuePtr;
{
  undefined *zeroTargetExtractor;
  int *bucketSlotThenEntry;
  int *resultArray;
  undefined4 objectTarget;
  int a2;
  int *a3;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int *nextBucket;
  int a6;
  code *targetExtractor;
  int entryCount;
  int pairWordIndex;
  
  zeroTargetExtractor = PTR__zeroTargetExtractor_00110e30;
  entryCount = 0;
  a2 = objectType;
  a3 = valuePtr;
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
    _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
  }
  bucketSlotThenEntry = hashBuckets;
  do {
    nextBucket = bucketSlotThenEntry + 1;
    for (bucketSlotThenEntry = (int *)*bucketSlotThenEntry; bucketSlotThenEntry != (int *)0x0; bucketSlotThenEntry = (int *)*bucketSlotThenEntry) {
      entryCount = entryCount + 1;
    }
    bucketSlotThenEntry = nextBucket;
  } while (nextBucket <= hashBuckets + 0x3ff);
  if (entryCount == 0) {
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    *valuePtr = 0;
  }
  else {
    resultArray = (int *)_malloc(entryCount * 8 + 4);
    *resultArray = entryCount;
    *valuePtr = (int)resultArray;
    targetExtractor = (code *)PTR__gleTextureTargetExtractor_0011215c;
    if ((objectType != 2) &&
       (targetExtractor = (code *)PTR__glePipelineProgramTargetExtactor_00112158, objectType != 4)) {
      targetExtractor = (code *)zeroTargetExtractor;
    }
    pairWordIndex = 0;
    bucketSlotThenEntry = hashBuckets;
    do {
      nextBucket = bucketSlotThenEntry + 1;
      for (bucketSlotThenEntry = (int *)*bucketSlotThenEntry; bucketSlotThenEntry != (int *)0x0; bucketSlotThenEntry = (int *)*bucketSlotThenEntry) {
        a6 = *valuePtr;
        *(int *)((pairWordIndex + 1) * 4 + a6) = bucketSlotThenEntry[1];
        pairWordIndex = pairWordIndex + 2;
        objectTarget = (*targetExtractor)(glContext,bucketSlotThenEntry,a2,a3,incomingR7,incomingR8,a6);
        *(undefined4 *)(pairWordIndex * 4 + *valuePtr) = objectTarget;
      }
      bucketSlotThenEntry = nextBucket;
    } while (nextBucket <= hashBuckets + 0x3ff);
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return;
    }
  }
  return;
}

/* _gleImagingTexFormatToInternal @ 0xd24f4 (560 bytes) */
int _gleImagingTexFormatToInternal(internalformat)
  uint internalformat;
{
  bool formatMatches;
  uint candidateFormat;
  
  if (internalformat < 0x805c) {
    if (0x8054 < internalformat) {
      return 0x1908;
    }
    if (0x803e < internalformat) {
      if (internalformat == 0x8049) {
        return 0x8049;
      }
      if (internalformat < 0x804a) {
        if (0x8042 < internalformat) {
          return 0x190a;
        }
        return 0x1909;
      }
      if (internalformat < 0x804e) {
        return 0x8049;
      }
      if (internalformat < 0x804f) {
        return 0;
      }
      return 0x1907;
    }
    if (0x803a < internalformat) {
      return 0x1906;
    }
    if (internalformat == 4) {
      return 0x1908;
    }
    if (internalformat < 5) {
      if (internalformat == 2) {
        return 0x190a;
      }
      if (internalformat < 3) {
        if (internalformat != 1) {
          return 0;
        }
        return 0x1909;
      }
      return 0x1907;
    }
    if (internalformat < 0x1906) {
      return 0;
    }
    if (internalformat < 0x190b) {
      return internalformat;
    }
    formatMatches = internalformat == 0x2a10;
  }
  else {
    if (internalformat == 0x8817) {
      return 0x8049;
    }
    if (internalformat < 0x8818) {
      if (internalformat == 0x84ed) {
        return 0x1907;
      }
      if (internalformat < 0x84ee) {
        if (internalformat == 0x84ea) {
          return 0x1909;
        }
        if (0x84ea < internalformat) {
          if (internalformat == 0x84eb) {
            return 0x190a;
          }
          if (internalformat != 0x84ec) {
            return 0;
          }
          return 0x8049;
        }
        candidateFormat = 0x84e9;
      }
      else {
        if (internalformat == 0x8814) {
          return 0x1908;
        }
        if (internalformat < 0x8815) {
          if (internalformat == 0x84ee) {
            return 0x1908;
          }
          return 0;
        }
        if (internalformat == 0x8815) {
          return 0x1907;
        }
        candidateFormat = 0x8816;
      }
      if (internalformat == candidateFormat) {
        return 0x1906;
      }
      return 0;
    }
    if (internalformat == 0x881c) {
      return 0x1906;
    }
    if (0x881c < internalformat) {
      if (internalformat == 0x881e) {
        return 0x1909;
      }
      if (0x881d < internalformat) {
        if ((internalformat != 0x881f) && (internalformat != 0x8837)) {
          return 0;
        }
        return 0x190a;
      }
      return 0x8049;
    }
    if (internalformat == 0x8819) {
      return 0x190a;
    }
    if (internalformat < 0x8819) {
      return 0x1909;
    }
    if (internalformat == 0x881a) {
      return 0x1908;
    }
    formatMatches = internalformat == 0x881b;
  }
  if (formatMatches) {
    return 0x1907;
  }
  return 0;
}

/* _gleImagingUnpackData @ 0xd2724 (316 bytes) */
void _gleImagingUnpackData(glContext, width, height, format, sourceType, internalformat, type, image, filterData)
  int glContext;
  int width;
  undefined4 height;
  undefined4 format;
  undefined4 sourceType;
  undefined4 internalformat;
  undefined4 type;
  int image;
  undefined4 filterData;
{
  undefined1 *dstConvertDescPtrA;
  undefined1 *dstConvertDescPtrB;
  undefined4 forwardedHeight;
  int unpackStore;
  undefined1 *pixelBytesOutPtr;
  int *startOffsetOutPtr;
  int srcImagePtr;
  undefined4 srcRowBytes;
  undefined1 srcConvertDescA [4];
  undefined1 srcConvertDescB [4];
  undefined4 dstImagePtr;
  int dstRowBytes;
  undefined1 dstConvertDescA [4];
  undefined1 dstConvertDescB [4];
  undefined4 unitCount;
  uint copyFlags;
  undefined4 dstPixelOpFlags;
  int imageWidth;
  undefined4 imageHeight;
  undefined1 processReserved;
  undefined4 rowBytes;
  undefined1 rowPadding [4];
  undefined1 imageBytes [4];
  undefined1 imagePadding [4];
  undefined1 pixelBytes [4];
  int startOffset [6];
  
  unpackStore = glContext + 0x31cc;
  pixelBytesOutPtr = pixelBytes;
  startOffsetOutPtr = startOffset;
  forwardedHeight = height;
  _glePixelPackSettings
            (glContext,internalformat,type,width,height,unpackStore,pixelBytesOutPtr,startOffsetOutPtr,&rowBytes,rowPadding,
             imageBytes,imagePadding);
  _glgConvertType(format,sourceType,srcConvertDescA,srcConvertDescB,forwardedHeight,unpackStore,pixelBytesOutPtr,startOffsetOutPtr);
  dstConvertDescPtrA = dstConvertDescA;
  dstConvertDescPtrB = dstConvertDescB;
  _glgConvertType(internalformat,type,dstConvertDescPtrA,dstConvertDescPtrB,forwardedHeight,unpackStore,pixelBytesOutPtr,startOffsetOutPtr);
  srcImagePtr = image + startOffset[0];
  dstPixelOpFlags = 5;
  srcRowBytes = rowBytes;
  unitCount = 2;
  dstImagePtr = filterData;
  copyFlags = 0;
  imageWidth = width;
  imageHeight = height;
  dstRowBytes = _glePixelBytes(internalformat,type);
  dstRowBytes = width * dstRowBytes;
  processReserved = 0;
  if (*(char *)(glContext + 0x31e4) != '\0') {
    copyFlags = copyFlags | 1;
  }
  if (*(char *)(glContext + 0x31e5) != '\0') {
    copyFlags = copyFlags | 4;
  }
  _glgProcessPixels(glContext + 0x31a8,&srcImagePtr,dstConvertDescPtrA,dstConvertDescPtrB,forwardedHeight,unpackStore,pixelBytesOutPtr,startOffsetOutPtr);
  return;
}

/* _gleImagingPackData @ 0xd2860 (312 bytes) */
void _gleImagingPackData(glContext, rowWidth, height, format, type, dstFormat, dstType, filterData, dest)
  int glContext;
  int rowWidth;
  undefined4 height;
  undefined4 format;
  undefined4 type;
  undefined4 dstFormat;
  undefined4 dstType;
  undefined4 filterData;
  int dest;
{
  undefined1 *dstConvertAPtr;
  undefined1 *dstConvertBPtr;
  undefined4 heightArg;
  int packState;
  undefined1 *pixelBytesOutPtr;
  int *packOffsets;
  undefined4 procSrcAddress;
  int procSrcRowBytes;
  undefined1 procSrcConvertA [4];
  undefined1 procSrcConvertB [4];
  int procDstAddress;
  undefined4 procDstRowBytes;
  undefined1 procDstConvertA [4];
  undefined1 procDstConvertB [4];
  undefined4 procMode;
  uint procFlags;
  undefined4 procMask;
  int procWidth;
  undefined4 procHeight;
  undefined1 procEnd;
  undefined4 packRowBytes;
  undefined1 rowPaddingOut [4];
  undefined1 imageBytesOut [4];
  undefined1 imagePaddingOut [4];
  undefined1 pixelBytesOut [4];
  int packOffsetStorage [6];
  
  packState = glContext + 0x31b0;
  pixelBytesOutPtr = pixelBytesOut;
  packOffsets = packOffsetStorage;
  heightArg = height;
  _glePixelPackSettings
            (glContext,format,type,rowWidth,height,packState,pixelBytesOutPtr,packOffsets,&packRowBytes,rowPaddingOut,
             imageBytesOut,imagePaddingOut);
  _glgConvertType(format,type,procSrcConvertA,procSrcConvertB,heightArg,packState,pixelBytesOutPtr,packOffsets);
  dstConvertAPtr = procDstConvertA;
  dstConvertBPtr = procDstConvertB;
  _glgConvertType(dstFormat,dstType,dstConvertAPtr,dstConvertBPtr,heightArg,packState,pixelBytesOutPtr,packOffsets);
  procSrcAddress = filterData;
  procSrcRowBytes = _glePixelBytes(format,type);
  procSrcRowBytes = rowWidth * procSrcRowBytes;
  procDstAddress = dest + packOffsetStorage[0];
  procMask = 5;
  procMode = 2;
  procDstRowBytes = packRowBytes;
  procEnd = 0;
  procFlags = (uint)(*(char *)(glContext + 0x31c8) != '\0');
  if (*(char *)(glContext + 0x31c9) != '\0') {
    procFlags = procFlags | 4;
  }
  procWidth = rowWidth;
  procHeight = height;
  _glgProcessPixels(glContext + 0x31a8,&procSrcAddress,dstConvertAPtr,dstConvertBPtr,heightArg,packState,0,packOffsets);
  return;
}

/* _gleImagingScaleAndBias @ 0xd2998 (936 bytes) */
void _gleImagingScaleAndBias(unusedArg1, scaleBias, pixels, format, startPixel, pixelCount, clamp)
  undefined4 unusedArg1;
  float *scaleBias;
  int pixels;
  undefined4 format;
  int startPixel;
  int pixelCount;
  int clamp;
{
  float scaledAlphaThenScaledRedThenScaledLuminance;
  float clampBoundThenScaledGreenThenScaledAlpha;
  float scaledBlueThenScaledGreenThenClampBound;
  float clampBound;
  float clampBoundThenScaledBlue;
  int componentCount;
  int pixelIndex;
  float *pixelPtr;
  
  if (((((*scaleBias != FLOAT_00108e54) || (scaleBias[2] != FLOAT_00108e54)) ||
       (scaleBias[4] != FLOAT_00108e54)) ||
      ((scaleBias[6] != FLOAT_00108e54 || (scaleBias[1] != FLOAT_00108e50)))) ||
     ((scaleBias[3] != FLOAT_00108e50 ||
      ((scaleBias[5] != FLOAT_00108e50 || (scaleBias[7] != FLOAT_00108e50)))))) {
    componentCount = _gleComponents(format);
    pixelIndex = 0;
    pixelPtr = (float *)(pixels + startPixel * componentCount * 4);
    if (0 < pixelCount) {
      do {
        switch(format) {
        case 0x1906:
          scaledAlphaThenScaledRedThenScaledLuminance = *pixelPtr * scaleBias[6] + scaleBias[7];
          if ((clamp != 0) &&
             ((clampBoundThenScaledGreenThenScaledAlpha = FLOAT_00108e50, !(FLOAT_00108e50 < scaledAlphaThenScaledRedThenScaledLuminance) ||
              (clampBoundThenScaledGreenThenScaledAlpha = FLOAT_00108e54, FLOAT_00108e54 < scaledAlphaThenScaledRedThenScaledLuminance)))) {
            scaledAlphaThenScaledRedThenScaledLuminance = clampBoundThenScaledGreenThenScaledAlpha;
          }
          *pixelPtr = scaledAlphaThenScaledRedThenScaledLuminance;
          break;
        case 0x1907:
          scaledAlphaThenScaledRedThenScaledLuminance = *pixelPtr * *scaleBias + scaleBias[1];
          clampBoundThenScaledGreenThenScaledAlpha = pixelPtr[1] * scaleBias[2] + scaleBias[3];
          scaledBlueThenScaledGreenThenClampBound = pixelPtr[2] * scaleBias[4] + scaleBias[5];
          if (clamp != 0) {
            clampBoundThenScaledBlue = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < scaledAlphaThenScaledRedThenScaledLuminance)) || (clampBoundThenScaledBlue = FLOAT_00108e54, FLOAT_00108e54 < scaledAlphaThenScaledRedThenScaledLuminance)) {
              scaledAlphaThenScaledRedThenScaledLuminance = clampBoundThenScaledBlue;
            }
            clampBoundThenScaledBlue = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < clampBoundThenScaledGreenThenScaledAlpha)) || (clampBoundThenScaledBlue = FLOAT_00108e54, FLOAT_00108e54 < clampBoundThenScaledGreenThenScaledAlpha)) {
              clampBoundThenScaledGreenThenScaledAlpha = clampBoundThenScaledBlue;
            }
            clampBoundThenScaledBlue = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < scaledBlueThenScaledGreenThenClampBound)) || (clampBoundThenScaledBlue = FLOAT_00108e54, FLOAT_00108e54 < scaledBlueThenScaledGreenThenClampBound)) {
              scaledBlueThenScaledGreenThenClampBound = clampBoundThenScaledBlue;
            }
          }
          *pixelPtr = scaledAlphaThenScaledRedThenScaledLuminance;
          pixelPtr[1] = clampBoundThenScaledGreenThenScaledAlpha;
          pixelPtr = pixelPtr + 2;
          *pixelPtr = scaledBlueThenScaledGreenThenClampBound;
          break;
        case 0x1908:
          scaledAlphaThenScaledRedThenScaledLuminance = *pixelPtr * *scaleBias + scaleBias[1];
          scaledBlueThenScaledGreenThenClampBound = pixelPtr[1] * scaleBias[2] + scaleBias[3];
          clampBoundThenScaledBlue = pixelPtr[2] * scaleBias[4] + scaleBias[5];
          clampBoundThenScaledGreenThenScaledAlpha = pixelPtr[3] * scaleBias[6] + scaleBias[7];
          if (clamp != 0) {
            clampBound = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < scaledAlphaThenScaledRedThenScaledLuminance)) || (clampBound = FLOAT_00108e54, FLOAT_00108e54 < scaledAlphaThenScaledRedThenScaledLuminance)) {
              scaledAlphaThenScaledRedThenScaledLuminance = clampBound;
            }
            clampBound = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < scaledBlueThenScaledGreenThenClampBound)) || (clampBound = FLOAT_00108e54, FLOAT_00108e54 < scaledBlueThenScaledGreenThenClampBound)) {
              scaledBlueThenScaledGreenThenClampBound = clampBound;
            }
            clampBound = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < clampBoundThenScaledBlue)) || (clampBound = FLOAT_00108e54, FLOAT_00108e54 < clampBoundThenScaledBlue)) {
              clampBoundThenScaledBlue = clampBound;
            }
            clampBound = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < clampBoundThenScaledGreenThenScaledAlpha)) || (clampBound = FLOAT_00108e54, FLOAT_00108e54 < clampBoundThenScaledGreenThenScaledAlpha)) {
              clampBoundThenScaledGreenThenScaledAlpha = clampBound;
            }
          }
          *pixelPtr = scaledAlphaThenScaledRedThenScaledLuminance;
          pixelPtr[1] = scaledBlueThenScaledGreenThenClampBound;
          pixelPtr = pixelPtr + 2;
          *pixelPtr = clampBoundThenScaledBlue;
          goto advancePixelStoreNextComponent;
        case 0x1909:
          scaledAlphaThenScaledRedThenScaledLuminance = *pixelPtr * *scaleBias + scaleBias[1];
          if ((clamp != 0) &&
             ((clampBoundThenScaledGreenThenScaledAlpha = FLOAT_00108e50, !(FLOAT_00108e50 < scaledAlphaThenScaledRedThenScaledLuminance) ||
              (clampBoundThenScaledGreenThenScaledAlpha = FLOAT_00108e54, FLOAT_00108e54 < scaledAlphaThenScaledRedThenScaledLuminance)))) {
            scaledAlphaThenScaledRedThenScaledLuminance = clampBoundThenScaledGreenThenScaledAlpha;
          }
          *pixelPtr = scaledAlphaThenScaledRedThenScaledLuminance;
          break;
        case 0x190a:
          scaledAlphaThenScaledRedThenScaledLuminance = *pixelPtr * *scaleBias + scaleBias[1];
          clampBoundThenScaledGreenThenScaledAlpha = pixelPtr[1] * scaleBias[6] + scaleBias[7];
          if (clamp != 0) {
            scaledBlueThenScaledGreenThenClampBound = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < scaledAlphaThenScaledRedThenScaledLuminance)) || (scaledBlueThenScaledGreenThenClampBound = FLOAT_00108e54, FLOAT_00108e54 < scaledAlphaThenScaledRedThenScaledLuminance)) {
              scaledAlphaThenScaledRedThenScaledLuminance = scaledBlueThenScaledGreenThenClampBound;
            }
            scaledBlueThenScaledGreenThenClampBound = FLOAT_00108e50;
            if ((!(FLOAT_00108e50 < clampBoundThenScaledGreenThenScaledAlpha)) || (scaledBlueThenScaledGreenThenClampBound = FLOAT_00108e54, FLOAT_00108e54 < clampBoundThenScaledGreenThenScaledAlpha)) {
              clampBoundThenScaledGreenThenScaledAlpha = scaledBlueThenScaledGreenThenClampBound;
            }
          }
          *pixelPtr = scaledAlphaThenScaledRedThenScaledLuminance;
advancePixelStoreNextComponent:
          pixelPtr = pixelPtr + 1;
          *pixelPtr = clampBoundThenScaledGreenThenScaledAlpha;
          break;
        default:
          goto switchD_000d2a7c_default;
        }
        pixelPtr = pixelPtr + 1;
switchD_000d2a7c_default:
        pixelIndex = pixelIndex + 1;
      } while (pixelIndex < pixelCount);
    }
  }
  return;
}

/* _gleGetHistogram @ 0xd2d54 (3104 bytes) */
void _gleGetHistogram(glContext, unusedArg2, reset, format, type, values)
  int glContext;
  undefined4 unusedArg2;
  int reset;
  uint format;
  uint type;
  int values;
{
  bool formatIsAbgr;
  bool formatIsBgr;
  bool formatIsBgra;
  bool formatIsRed;
  bool formatIsNotGreen;
  bool formatIsAlpha;
  bool formatIsRgb;
  bool swapBytes;
  bool formatIsRgba;
  bool formatIsLuminance;
  bool formatIsBlue;
  bool formatIsLuminanceAlpha;
  bool formatAboveRgba;
  bool formatAboveBlue;
  bool formatAboveAbgr;
  double uintToDoubleBias;
  undefined1 outByte;
  ushort outShort;
  int binIndex;
  int binsRemaining;
  int packAlignment;
  int pixelBytes;
  int binByteOffset;
  float componentTemp1;
  float componentTemp2;
  float componentTemp3;
  float componentTemp4;
  float *resetCursor;
  float *dstCursor;
  int binCountThenRemaining;
  float *histogramTable;
  float *binCursor;
  undefined4 binWord0;
  undefined4 binWord1;
  undefined4 binWord2;
  undefined4 binWord3;
  
  histogramTable = *(float **)(glContext + 0x3384);
  binCountThenRemaining = *(int *)(glContext + 0x3388);
  pixelBytes = _glePixelBytes(format,type);
  uintToDoubleBias = DOUBLE_00108d58;
  packAlignment = *(int *)(glContext + 0x31c4);
  dstCursor = (float *)(values + pixelBytes * *(int *)(glContext + 0x31bc));
  if (packAlignment == 4) {
    if (((uint)dstCursor & 3) != 0) {
      dstCursor = (float *)((uint)(dstCursor + 1) & 0xfffffffc);
    }
  }
  else if (packAlignment < 5) {
    if ((packAlignment == 2) && (((uint)dstCursor & 1) != 0)) {
      dstCursor = (float *)((int)dstCursor + 1);
    }
  }
  else if ((packAlignment == 8) && (((uint)dstCursor & 7) != 0)) {
    dstCursor = (float *)((uint)(dstCursor + 2) & 0xfffffff8);
  }
  if (0 < binCountThenRemaining) {
    formatAboveBlue = 0x1905 < format;
    formatIsAbgr = format == 0x8000;
    formatIsRed = format == 0x1903;
    formatIsNotGreen = format != 0x1904;
    formatIsBgr = format == 0x80e0;
    formatIsBgra = format == 0x80e1;
    formatIsAlpha = format == 0x1906;
    formatIsRgb = format == 0x1907;
    swapBytes = *(char *)(glContext + 0x31c8) != '\0';
    formatAboveAbgr = 0x8000 < format;
    formatIsRgba = format == 0x1908;
    formatIsLuminance = format == 0x1909;
    formatAboveRgba = 0x1908 < format;
    formatIsBlue = format == 0x1905;
    formatIsLuminanceAlpha = format == 0x190a;
    binCursor = histogramTable;
    binsRemaining = binCountThenRemaining;
    do {
      if (type == 0x1406) {
        componentTemp1 = (float)((double)CONCAT44(0x43300000,-*binCursor) - uintToDoubleBias);
        componentTemp2 = (float)((double)CONCAT44(0x43300000,-binCursor[1]) - uintToDoubleBias);
        componentTemp3 = (float)((double)CONCAT44(0x43300000,-binCursor[2]) - uintToDoubleBias);
        componentTemp4 = (float)((double)CONCAT44(0x43300000,-binCursor[3]) - uintToDoubleBias);
        if (swapBytes) {
          componentTemp1 = GH_U2F((unsigned int)(((uint)GH_F2U(componentTemp1) >> 0x18 | (uint)GH_F2U(componentTemp1) >> 8 & 0xff00 |
                           ((uint)GH_F2U(componentTemp1) & 0xff00) << 8 | (int)GH_F2U(componentTemp1) << 0x18)));
          componentTemp2 = GH_U2F((unsigned int)(((uint)GH_F2U(componentTemp2) >> 0x18 | (uint)GH_F2U(componentTemp2) >> 8 & 0xff00 |
                           ((uint)GH_F2U(componentTemp2) & 0xff00) << 8 | (int)GH_F2U(componentTemp2) << 0x18)));
          componentTemp3 = GH_U2F((unsigned int)(((uint)GH_F2U(componentTemp3) >> 0x18 | (uint)GH_F2U(componentTemp3) >> 8 & 0xff00 |
                           ((uint)GH_F2U(componentTemp3) & 0xff00) << 8 | (int)GH_F2U(componentTemp3) << 0x18)));
          componentTemp4 = GH_U2F((unsigned int)(((uint)GH_F2U(componentTemp4) >> 0x18 | (uint)GH_F2U(componentTemp4) >> 8 & 0xff00 |
                           ((uint)GH_F2U(componentTemp4) & 0xff00) << 8 | (int)GH_F2U(componentTemp4) << 0x18)));
        }
        if (formatIsRgba) {
          *dstCursor = componentTemp1;
          dstCursor[1] = componentTemp2;
          dstCursor = dstCursor + 2;
          *dstCursor = componentTemp3;
          goto storeFloatTemp4AfterTemp1;
        }
        if (formatAboveRgba) {
          if (!formatIsAbgr) {
            if (formatAboveAbgr) {
              if (formatIsBgr) {
                *dstCursor = componentTemp3;
                goto storeFloatTemp2AndTemp1;
              }
              if (formatIsBgra) {
                *dstCursor = componentTemp3;
                dstCursor[1] = componentTemp2;
                dstCursor = dstCursor + 2;
                *dstCursor = componentTemp1;
                goto storeFloatTemp4AfterTemp1;
              }
            }
            else {
              if (formatIsLuminance) goto storeFloatSingleLuminanceOrRed;
              if (formatIsLuminanceAlpha) {
                *dstCursor = componentTemp1;
storeFloatTemp4AfterTemp1:
                dstCursor = dstCursor + 1;
                *dstCursor = componentTemp4;
                goto advanceFloatDstAndFinishBin;
              }
            }
            goto nextHistogramBin;
          }
          *dstCursor = componentTemp4;
          dstCursor = dstCursor + 1;
          *dstCursor = componentTemp3;
storeFloatTemp2AndTemp1:
          dstCursor[1] = componentTemp2;
          dstCursor = dstCursor + 2;
          *dstCursor = componentTemp1;
        }
        else if (formatIsBlue) {
          *dstCursor = componentTemp3;
        }
        else if (formatAboveBlue) {
          if (formatIsAlpha) {
            *dstCursor = componentTemp4;
          }
          else {
            if (!formatIsRgb) goto nextHistogramBin;
            *dstCursor = componentTemp1;
            dstCursor[1] = componentTemp2;
            dstCursor = dstCursor + 2;
            *dstCursor = componentTemp3;
          }
        }
        else if (formatIsRed) {
storeFloatSingleLuminanceOrRed:
          *dstCursor = componentTemp1;
        }
        else {
          if (formatIsNotGreen) goto nextHistogramBin;
          *dstCursor = componentTemp2;
        }
advanceFloatDstAndFinishBin:
        dstCursor = dstCursor + 1;
        goto nextHistogramBin;
      }
      if (0x1406 < type) goto nextHistogramBin;
      if (type != 0x1402) {
        if (type < 0x1403) {
          if (type == 0x1400) {
            if (formatIsRgba) {
storeByteRgbaComponents:
              *(undefined1 *)dstCursor = *(undefined1 *)((int)binCursor + 3);
              *(undefined1 *)((int)dstCursor + 1) = *(undefined1 *)((int)binCursor + 7);
              outByte = *(undefined1 *)((int)binCursor + 0xb);
storeByteComponent3:
              dstCursor = (float *)((int)dstCursor + 2);
              *(undefined1 *)dstCursor = outByte;
loadByteAlphaFromBin:
              outByte = *(undefined1 *)((int)binCursor + 0xf);
            }
            else {
              if (!formatAboveRgba) {
                if (!formatIsBlue) goto checkByteFormatAboveBlue;
selectByteBlueComponent:
                outByte = *(undefined1 *)((int)binCursor + 0xb);
                goto storeSingleByteComponent;
              }
checkByteFormatAbgrBgr:
              if (!formatIsAbgr) {
                if (formatAboveAbgr) {
                  if (formatIsBgr) {
                    *(undefined1 *)dstCursor = *(undefined1 *)((int)binCursor + 0xb);
                    *(undefined1 *)((int)dstCursor + 1) = *(undefined1 *)((int)binCursor + 7);
                    outByte = *(undefined1 *)((int)binCursor + 3);
storeByteComponentAt2:
                    dstCursor = (float *)((int)dstCursor + 2);
                    *(undefined1 *)dstCursor = outByte;
                    goto advanceByteDstAndFinishBin;
                  }
                  if (!formatIsBgra) goto nextHistogramBin;
                  *(undefined1 *)dstCursor = *(undefined1 *)((int)binCursor + 0xb);
                  *(undefined1 *)((int)dstCursor + 1) = *(undefined1 *)((int)binCursor + 7);
                  outByte = *(undefined1 *)((int)binCursor + 3);
                  goto storeByteComponent3;
                }
                if (formatIsLuminance) {
selectByteFirstComponent:
                  outByte = *(undefined1 *)((int)binCursor + 3);
                  goto storeSingleByteComponent;
                }
                if (!formatIsLuminanceAlpha) goto nextHistogramBin;
                *(undefined1 *)dstCursor = *(undefined1 *)((int)binCursor + 3);
                goto loadByteAlphaFromBin;
              }
              *(undefined1 *)dstCursor = *(undefined1 *)((int)binCursor + 0xf);
              *(undefined1 *)((int)dstCursor + 1) = *(undefined1 *)((int)binCursor + 0xb);
              dstCursor = (float *)((int)dstCursor + 2);
              *(undefined1 *)dstCursor = *(undefined1 *)((int)binCursor + 7);
              outByte = *(undefined1 *)((int)binCursor + 3);
            }
            dstCursor = (float *)((int)dstCursor + 1);
            *(undefined1 *)dstCursor = outByte;
          }
          else {
            if (type != 0x1401) goto nextHistogramBin;
            if (formatIsRgba) goto storeByteRgbaComponents;
            if (formatAboveRgba) goto checkByteFormatAbgrBgr;
            if (formatIsBlue) goto selectByteBlueComponent;
checkByteFormatAboveBlue:
            if (formatAboveBlue) {
              if (!formatIsAlpha) {
                if (!formatIsRgb) goto nextHistogramBin;
                *(undefined1 *)dstCursor = *(undefined1 *)((int)binCursor + 3);
                *(undefined1 *)((int)dstCursor + 1) = *(undefined1 *)((int)binCursor + 7);
                outByte = *(undefined1 *)((int)binCursor + 0xb);
                goto storeByteComponentAt2;
              }
              outByte = *(undefined1 *)((int)binCursor + 0xf);
            }
            else {
              if (formatIsRed) goto selectByteFirstComponent;
              if (formatIsNotGreen) goto nextHistogramBin;
              outByte = *(undefined1 *)((int)binCursor + 7);
            }
storeSingleByteComponent:
            *(undefined1 *)dstCursor = outByte;
          }
advanceByteDstAndFinishBin:
          dstCursor = (float *)((int)dstCursor + 1);
          goto nextHistogramBin;
        }
        if ((type == 0x1404) || (0x1404 < type)) {
          binWord0 = GH_F2U(*binCursor);
          binWord1 = GH_F2U(binCursor[1]);
          binWord2 = GH_F2U(binCursor[2]);
          binWord3 = GH_F2U(binCursor[3]);
          if (swapBytes) {
            componentTemp4 = *binCursor;
            componentTemp3 = binCursor[1];
            componentTemp2 = binCursor[2];
            componentTemp1 = binCursor[3];
            binWord0 = ((unsigned int)(((int)GH_F2U(componentTemp4) >> 0x18 | (uint)GH_F2U(componentTemp4) >> 8 & 0xff00 |
                               ((uint)GH_F2U(componentTemp4) & 0xff00) << 8 | (int)GH_F2U(componentTemp4) << 0x18)));
            binWord1 = ((unsigned int)(((int)GH_F2U(componentTemp3) >> 0x18 | (uint)GH_F2U(componentTemp3) >> 8 & 0xff00 |
                               ((uint)GH_F2U(componentTemp3) & 0xff00) << 8 | (int)GH_F2U(componentTemp3) << 0x18)));
            binWord2 = ((unsigned int)(((int)GH_F2U(componentTemp2) >> 0x18 | (uint)GH_F2U(componentTemp2) >> 8 & 0xff00 |
                               ((uint)GH_F2U(componentTemp2) & 0xff00) << 8 | (int)GH_F2U(componentTemp2) << 0x18)));
            binWord3 = ((unsigned int)(((int)GH_F2U(componentTemp1) >> 0x18 | (uint)GH_F2U(componentTemp1) >> 8 & 0xff00 |
                               ((uint)GH_F2U(componentTemp1) & 0xff00) << 8 | (int)GH_F2U(componentTemp1) << 0x18)));
          }
          if (formatIsRgba) {
            *(unsigned int *)dstCursor = binWord0;
            ((unsigned int *)dstCursor)[1] = binWord1;
            binWord0 = binWord2;
storeUintComponentPair:
            dstCursor = dstCursor + 2;
            *(unsigned int *)dstCursor = binWord0;
            binWord0 = binWord3;
          }
          else {
            if (!formatAboveRgba) {
              componentTemp1 = GH_U2F(binWord2);
              if (!formatIsBlue) {
                if (formatAboveBlue) {
                  componentTemp1 = GH_U2F(binWord3);
                  if (formatIsAlpha) goto storeFloatSingleComponent;
                  if (formatIsRgb) {
                    *(unsigned int *)dstCursor = binWord0;
                    ((unsigned int *)dstCursor)[1] = binWord1;
                    goto storeUintWordAtOffset2;
                  }
                }
                else {
                  componentTemp1 = GH_U2F(binWord0);
                  if ((formatIsRed) || (componentTemp1 = GH_U2F(binWord1), !formatIsNotGreen)) goto storeFloatSingleComponent;
                }
                goto nextHistogramBin;
              }
storeFloatSingleComponent:
              *dstCursor = componentTemp1;
              goto advanceFloatDstAndFinishBin;
            }
            if (!formatIsAbgr) {
              if (formatAboveAbgr) {
                if (formatIsBgr) {
                  *(unsigned int *)dstCursor = binWord2;
                  ((unsigned int *)dstCursor)[1] = binWord1;
                  binWord2 = binWord0;
storeUintWordAtOffset2:
                  dstCursor = dstCursor + 2;
                  *(unsigned int *)dstCursor = binWord2;
                  goto advanceFloatDstAndFinishBin;
                }
                if (formatIsBgra) {
                  *(unsigned int *)dstCursor = binWord2;
                  ((unsigned int *)dstCursor)[1] = binWord1;
                  goto storeUintComponentPair;
                }
              }
              else {
                componentTemp1 = GH_U2F(binWord0);
                if (formatIsLuminance) goto storeFloatSingleComponent;
                if (formatIsLuminanceAlpha) {
                  *(unsigned int *)dstCursor = binWord0;
                  binWord0 = binWord3;
                  goto storeUintLastWord;
                }
              }
              goto nextHistogramBin;
            }
            *(unsigned int *)dstCursor = binWord3;
            ((unsigned int *)dstCursor)[1] = binWord2;
            dstCursor = dstCursor + 2;
            *(unsigned int *)dstCursor = binWord1;
          }
storeUintLastWord:
          dstCursor = dstCursor + 1;
          *(unsigned int *)dstCursor = binWord0;
          goto advanceFloatDstAndFinishBin;
        }
      }
      (*(unsigned short *)((unsigned char *)&(binWord0) + 2)) = SUB42(*binCursor,0);
      (*(unsigned short *)((unsigned char *)&(binWord1) + 2)) = SUB42(binCursor[1],0);
      (*(unsigned short *)((unsigned char *)&(binWord2) + 2)) = SUB42(binCursor[2],0);
      (*(unsigned short *)((unsigned char *)&(binWord3) + 2)) = SUB42(binCursor[3],0);
      if (swapBytes) {
        (*(unsigned short *)((unsigned char *)&(binWord0) + 2)) =
             (ushort)(((uint)GH_F2U(*binCursor) & 0xff) << 8) | (ushort)((uint)GH_F2U(*binCursor) >> 8) & 0xff;
        (*(unsigned short *)((unsigned char *)&(binWord1) + 2)) =
             (ushort)(((uint)GH_F2U(binCursor[1]) & 0xff) << 8) | (ushort)((uint)GH_F2U(binCursor[1]) >> 8) & 0xff;
        (*(unsigned short *)((unsigned char *)&(binWord2) + 2)) =
             (ushort)(((uint)GH_F2U(binCursor[2]) & 0xff) << 8) | (ushort)((uint)GH_F2U(binCursor[2]) >> 8) & 0xff;
        (*(unsigned short *)((unsigned char *)&(binWord3) + 2)) =
             (ushort)(((uint)GH_F2U(binCursor[3]) & 0xff) << 8) | (ushort)((uint)GH_F2U(binCursor[3]) >> 8) & 0xff;
      }
      if (formatIsRgba) {
        *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord0) + 2));
        *(ushort *)((int)dstCursor + 2) = (*(unsigned short *)((unsigned char *)&(binWord1) + 2));
        (*(unsigned short *)((unsigned char *)&(binWord0) + 2)) = (*(unsigned short *)((unsigned char *)&(binWord2) + 2));
storeUshortComponentPair:
        dstCursor = dstCursor + 1;
        *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord0) + 2));
        (*(unsigned short *)((unsigned char *)&(binWord0) + 2)) = (*(unsigned short *)((unsigned char *)&(binWord3) + 2));
storeUshortComponentAt2:
        dstCursor = (float *)((int)dstCursor + 2);
        *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord0) + 2));
advanceUshortDstAndFinishBin:
        dstCursor = (float *)((int)dstCursor + 2);
      }
      else if (formatAboveRgba) {
        if (formatIsAbgr) {
          *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord3) + 2));
          *(ushort *)((int)dstCursor + 2) = (*(unsigned short *)((unsigned char *)&(binWord2) + 2));
          dstCursor = dstCursor + 1;
          *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord1) + 2));
          goto storeUshortComponentAt2;
        }
        if (formatAboveAbgr) {
          if (formatIsBgr) {
            *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord2) + 2));
            *(ushort *)((int)dstCursor + 2) = (*(unsigned short *)((unsigned char *)&(binWord1) + 2));
            (*(unsigned short *)((unsigned char *)&(binWord2) + 2)) = (*(unsigned short *)((unsigned char *)&(binWord0) + 2));
storeUshortComponentAt1:
            dstCursor = dstCursor + 1;
            *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord2) + 2));
            goto advanceUshortDstAndFinishBin;
          }
          if (formatIsBgra) {
            *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord2) + 2));
            *(ushort *)((int)dstCursor + 2) = (*(unsigned short *)((unsigned char *)&(binWord1) + 2));
            goto storeUshortComponentPair;
          }
        }
        else {
          outShort = (*(unsigned short *)((unsigned char *)&(binWord0) + 2));
          if (formatIsLuminance) goto storeSingleUshortComponent;
          if (formatIsLuminanceAlpha) {
            *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord0) + 2));
            (*(unsigned short *)((unsigned char *)&(binWord0) + 2)) = (*(unsigned short *)((unsigned char *)&(binWord3) + 2));
            goto storeUshortComponentAt2;
          }
        }
      }
      else {
        outShort = (*(unsigned short *)((unsigned char *)&(binWord2) + 2));
        if (formatIsBlue) {
storeSingleUshortComponent:
          *(ushort *)dstCursor = outShort;
          goto advanceUshortDstAndFinishBin;
        }
        if (formatAboveBlue) {
          outShort = (*(unsigned short *)((unsigned char *)&(binWord3) + 2));
          if (formatIsAlpha) goto storeSingleUshortComponent;
          if (formatIsRgb) {
            *(ushort *)dstCursor = (*(unsigned short *)((unsigned char *)&(binWord0) + 2));
            *(ushort *)((int)dstCursor + 2) = (*(unsigned short *)((unsigned char *)&(binWord1) + 2));
            goto storeUshortComponentAt1;
          }
        }
        else {
          outShort = (*(unsigned short *)((unsigned char *)&(binWord0) + 2));
          if ((formatIsRed) || (outShort = (*(unsigned short *)((unsigned char *)&(binWord1) + 2)), !formatIsNotGreen)) goto storeSingleUshortComponent;
        }
      }
nextHistogramBin:
      binCursor = binCursor + 4;
      binsRemaining = binsRemaining + -1;
    } while (binsRemaining != 0);
  }
  if ((reset != 0) && (binIndex = 0, 0 < binCountThenRemaining)) {
    resetCursor = histogramTable;
    do {
      if (format == 0x8032) goto resetBinAllComponents;
      if (format < 0x8033) {
        if (format == 0x1906) {
resetBinAlphaComponent:
          resetCursor[3] = 0.0;
        }
        else if (format < 0x1907) {
          if (format == 0x1904) {
            resetCursor[1] = 0.0;
          }
          else if (format < 0x1905) {
            if (format == 0x1903) {
resetBinFirstComponent:
              *resetCursor = 0.0;
            }
          }
          else {
            resetCursor[2] = 0.0;
          }
        }
        else {
          if (format == 0x1908) goto resetBinColorAndAlpha;
          if (format < 0x1908) goto resetBinAllComponents;
          if (format == 0x1909) goto resetBinFirstComponent;
          if (format == 0x190a) {
            *resetCursor = 0.0;
            goto resetBinAlphaComponent;
          }
        }
      }
      else {
        if (format == 0x80e1) {
resetBinColorAndAlpha:
          binByteOffset = binIndex * 0x10;
          histogramTable[binIndex * 4 + 3] = 0.0;
        }
        else {
          if (0x80e1 < format) {
            if (0x8361 < format) {
              if (format < 0x8365) goto resetBinAllComponents;
              if (format < 0x8369) goto resetBinColorAndAlpha;
            }
            goto nextResetBin;
          }
          if (format < 0x8037) goto resetBinColorAndAlpha;
          if (format != 0x80e0) goto nextResetBin;
resetBinAllComponents:
          binByteOffset = binIndex << 4;
        }
        *(undefined4 *)((int)histogramTable + binByteOffset) = 0;
        *(undefined4 *)((int)histogramTable + binByteOffset + 8) = 0;
        *(undefined4 *)((int)histogramTable + binByteOffset + 4) = 0;
      }
nextResetBin:
      binIndex = binIndex + 1;
      resetCursor = resetCursor + 4;
      binCountThenRemaining = binCountThenRemaining + -1;
    } while (binCountThenRemaining != 0);
  }
  return;
}

/* _gleGetMinmax @ 0xd3974 (628 bytes) */
void _gleGetMinmax(glContext, unusedArg2, reset, format, type, values)
  int glContext;
  undefined4 unusedArg2;
  int reset;
  uint format;
  undefined4 type;
  int values;
{
  float zeroValue;
  double intToDoubleBias;
  int pixelBytes;
  code *insertFunc;
  undefined4 *minmaxTable;
  undefined1 pixelRecordHeader [4];
  undefined4 pixelRed;
  undefined4 pixelGreen;
  undefined4 pixelBlue;
  undefined4 pixelAlpha;
  
  minmaxTable = *(undefined4 **)(glContext + 0x337c);
  pixelBytes = _glePixelBytes(format,type);
  insertFunc = (code *)_gleSelectPixelInsertFunc(format,type);
  pixelRed = *minmaxTable;
  pixelGreen = minmaxTable[1];
  pixelBlue = minmaxTable[2];
  pixelAlpha = minmaxTable[3];
  (*insertFunc)(pixelRecordHeader,values);
  pixelRed = minmaxTable[4];
  pixelGreen = minmaxTable[5];
  pixelBlue = minmaxTable[6];
  pixelAlpha = minmaxTable[7];
  (*insertFunc)(pixelRecordHeader,values + pixelBytes);
  if (reset == 0) {
    return;
  }
  if (format == 0x8032) goto initMinmaxMinsToOne;
  if (format < 0x8033) {
    if (format == 0x1906) {
      minmaxTable[3] = 0x3f800000;
      minmaxTable[7] = 0;
      return;
    }
    if (format < 0x1907) {
      if (format == 0x1904) {
        minmaxTable[1] = 0x3f800000;
        minmaxTable[5] = 0;
        return;
      }
      if (0x1904 < format) {
        minmaxTable[2] = 0x3f800000;
        minmaxTable[6] = 0;
        return;
      }
      if (format != 0x1903) {
        return;
      }
initMinmaxLuminance:
      *minmaxTable = 0x3f800000;
      minmaxTable[4] = (float)(4503601774854144.0 - DOUBLE_00108d58);
      return;
    }
    if (format != 0x1908) {
      if (format < 0x1908) goto initMinmaxMinsToOne;
      if (format != 0x1909) {
        if (format != 0x190a) {
          return;
        }
        minmaxTable[3] = 0x3f800000;
        *minmaxTable = 0x3f800000;
        minmaxTable[7] = 0;
        minmaxTable[4] = 0;
        return;
      }
      goto initMinmaxLuminance;
    }
  }
  else if (format != 0x80e1) {
    if (format < 0x80e2) {
      if (0x8036 < format) {
        if (format != 0x80e0) {
          return;
        }
        goto initMinmaxMinsToOne;
      }
    }
    else {
      if (format < 0x8362) {
        return;
      }
      if (format < 0x8365) goto initMinmaxMinsToOne;
      if (0x8368 < format) {
        return;
      }
    }
  }
  minmaxTable[3] = 0x3f800000;
  minmaxTable[7] = (float)(4503601774854144.0 - DOUBLE_00108d58);
initMinmaxMinsToOne:
  *minmaxTable = 0x3f800000;
  intToDoubleBias = DOUBLE_00108d58;
  minmaxTable[2] = 0x3f800000;
  minmaxTable[1] = 0x3f800000;
  zeroValue = (float)(4503601774854144.0 - intToDoubleBias);
  minmaxTable[6] = zeroValue;
  minmaxTable[4] = zeroValue;
  minmaxTable[5] = zeroValue;
  return;
}

/* _gleConvolutionFilter1D @ 0xd3be8 (224 bytes) */
void _gleConvolutionFilter1D(glContext, unusedArg2, internalformat, width, format, type, image)
  int glContext;
  undefined4 unusedArg2;
  undefined4 internalformat;
  int width;
  undefined4 format;
  undefined4 type;
  undefined4 image;
{
  int bytesPerPixel;
  undefined4 filterData;
  
  if (*(int *)(glContext + 0x32cc) != 0) {
    _free(*(int *)(glContext + 0x32cc));
  }
  *(undefined4 *)(glContext + 0x32d4) = 1;
  *(int *)(glContext + 0x32d0) = width;
  if (width == 0) {
    *(undefined4 *)(glContext + 0x32cc) = 0;
    return;
  }
  bytesPerPixel = _glePixelBytes(internalformat,0x1406);
  filterData = _malloc(width * bytesPerPixel);
  *(undefined4 *)(glContext + 0x32cc) = filterData;
  *(short *)(glContext + 0x32ca) = (short)internalformat;
  ((void (*)())_gleImagingUnpackData)(glContext,width,1,format,type,internalformat,0x1406,image,filterData);
  ((void (*)())_gleImagingScaleAndBias)(glContext,glContext + 0x32a8,*(undefined4 *)(glContext + 0x32cc),
             (uint)*(ushort *)(glContext + 0x32ca),0,width,0);
  return;
}

/* _gleConvolutionFilter2D @ 0xd3cc8 (240 bytes) */
void _gleConvolutionFilter2D(glContext, unusedArg2, internalformat, width, height, format, type, image)
  int glContext;
  undefined4 unusedArg2;
  undefined4 internalformat;
  int width;
  int height;
  undefined4 format;
  undefined4 type;
  undefined4 image;
{
  int bytesPerPixel;
  undefined4 filterData;
  
  if (*(int *)(glContext + 0x330c) != 0) {
    _free(*(int *)(glContext + 0x330c));
  }
  *(int *)(glContext + 0x3310) = width;
  *(int *)(glContext + 0x3314) = height;
  if ((width != 0) && (height != 0)) {
    bytesPerPixel = _glePixelBytes(internalformat,0x1406);
    filterData = _malloc(width * height * bytesPerPixel);
    *(undefined4 *)(glContext + 0x330c) = filterData;
    *(short *)(glContext + 0x330a) = (short)internalformat;
    ((void (*)())_gleImagingUnpackData)(glContext,width,height,format,type,internalformat,0x1406,image,filterData);
    ((void (*)())_gleImagingScaleAndBias)(glContext,glContext + 0x32e8,*(undefined4 *)(glContext + 0x330c),
               (uint)*(ushort *)(glContext + 0x330a),0,width * height,0);
    return;
  }
  *(undefined4 *)(glContext + 0x330c) = 0;
  return;
}

/* _gleGetConvolutionFilter @ 0xd3db8 (100 bytes) */
void _gleGetConvolutionFilter(glContext, target, format, type, image)
  int glContext;
  int target;
  undefined4 format;
  undefined4 type;
  undefined4 image;
{
  int convolutionState;
  
  convolutionState = glContext + 0x3298;
  if (target != 0x8010) {
    convolutionState = glContext + 0x32d8;
  }
  if (*(int *)(convolutionState + 0x34) != 0) {
    ((void (*)())_gleImagingPackData)(glContext,*(undefined4 *)(convolutionState + 0x38),*(undefined4 *)(convolutionState + 0x3c),
                        (uint)*(ushort *)(convolutionState + 0x32),0x1406,format,type,
                        *(int *)(convolutionState + 0x34),image);
  }
  return;
}

/* _gleSeparableFilter2D @ 0xd3e1c (340 bytes) */
void _gleSeparableFilter2D(glContext, unusedArg2, internalformat, width, height, format, type, row, column)
  int glContext;
  undefined4 unusedArg2;
  undefined4 internalformat;
  int width;
  int height;
  undefined4 format;
  undefined4 type;
  undefined4 row;
  undefined4 column;
{
  int pixelBytesThenColumnFilterData;
  int filterData;
  
  pixelBytesThenColumnFilterData = _glePixelBytes(internalformat,0x1406);
  if (*(int *)(glContext + 0x334c) != 0) {
    _free(*(int *)(glContext + 0x334c));
  }
  *(int *)(glContext + 0x3350) = width;
  *(int *)(glContext + 0x3354) = height;
  if ((width != 0) && (height != 0)) {
    filterData = _malloc((width + height) * pixelBytesThenColumnFilterData);
    *(int *)(glContext + 0x334c) = filterData;
    *(short *)(glContext + 0x334a) = (short)internalformat;
    *(int *)(glContext + 0x3350) = width;
    *(int *)(glContext + 0x3354) = height;
    pixelBytesThenColumnFilterData = filterData + width * pixelBytesThenColumnFilterData;
    ((void (*)())_gleImagingUnpackData)(glContext,width,1,format,type,internalformat,0x1406,row,filterData);
    ((void (*)())_gleImagingUnpackData)(glContext,height,1,format,type,internalformat,0x1406,column,pixelBytesThenColumnFilterData);
    ((void (*)())_gleImagingScaleAndBias)(glContext,glContext + 0x3328,*(undefined4 *)(glContext + 0x334c),
               (uint)*(ushort *)(glContext + 0x334a),0,width,0);
    ((void (*)())_gleImagingScaleAndBias)(glContext,glContext + 0x3328,pixelBytesThenColumnFilterData,(uint)*(ushort *)(glContext + 0x334a),0,height,0);
    return;
  }
  *(undefined4 *)(glContext + 0x334c) = 0;
  return;
}

/* _gleGetSeparableFilter @ 0xd3f70 (164 bytes) */
void _gleGetSeparableFilter(glContext, unusedArg2, format, type, row, column)
  int glContext;
  undefined4 unusedArg2;
  undefined4 format;
  undefined4 type;
  undefined4 row;
  undefined4 column;
{
  int bytesPerPixel;
  int rowWidth;
  int filterData;
  
  bytesPerPixel = _glePixelBytes((uint)*(ushort *)(glContext + 0x334a),0x1406);
  rowWidth = *(int *)(glContext + 0x3350);
  filterData = *(int *)(glContext + 0x334c);
  ((void (*)())_gleImagingPackData)(glContext,rowWidth,1,(uint)*(ushort *)(glContext + 0x334a),0x1406,format,type,
                      filterData,row);
  ((void (*)())_gleImagingPackData)(glContext,*(undefined4 *)(glContext + 0x3354),1,
                      (uint)*(ushort *)(glContext + 0x334a),0x1406,format,type,
                      filterData + rowWidth * bytesPerPixel,column);
  return;
}

/* _gleColorTable @ 0xd4014 (128 bytes) */
void _gleColorTable(glContext, scaleBias, levelRecord, width, format, type, table)
  undefined4 glContext;
  undefined4 scaleBias;
  int levelRecord;
  undefined4 width;
  undefined4 format;
  undefined4 type;
  undefined4 table;
{
  ((void (*)())_gleImagingUnpackData)(glContext,width,1,format,type,(uint)*(ushort *)(levelRecord + 0x10),
             (uint)*(ushort *)(levelRecord + 0x12),table,*(undefined4 *)(levelRecord + 0x14));
  ((void (*)())_gleImagingScaleAndBias)(glContext,scaleBias,*(undefined4 *)(levelRecord + 0x14),(uint)*(ushort *)(levelRecord + 0x10),0,
             width,1);
  return;
}

/* _gleColorSubTable @ 0xd4094 (160 bytes) */
void _gleColorSubTable(glContext, scaleBias, tableLevel, start, pixelCount, format, type, data)
  undefined4 glContext;
  undefined4 scaleBias;
  int tableLevel;
  int start;
  undefined4 pixelCount;
  undefined4 format;
  undefined4 type;
  undefined4 data;
{
  int pixelBytes;
  
  pixelBytes = _glePixelBytes((uint)*(ushort *)(tableLevel + 0x10),(uint)*(ushort *)(tableLevel + 0x12));
  ((void (*)())_gleImagingUnpackData)(glContext,pixelCount,1,format,type,(uint)*(ushort *)(tableLevel + 0x10),
             (uint)*(ushort *)(tableLevel + 0x12),data,*(int *)(tableLevel + 0x14) + pixelBytes * start);
  ((void (*)())_gleImagingScaleAndBias)(glContext,scaleBias,*(undefined4 *)(tableLevel + 0x14),(uint)*(ushort *)(tableLevel + 0x10),
             start,pixelCount,1);
  return;
}

/* _gleTransformLightDirection @ 0xd4134 (296 bytes) */
void _gleTransformLightDirection(int glContext,int lightIndex,double unusedFloatArg1ThenCalleeResult,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10)
{
  float lightVectorXThenPositionalOffset;
  float lightVectorY;
  float lightVectorZ;
  float transformedZ;
  float transformedY;
  float transformedX;
  int lightRecord;
  bool positionalLight;
  
  lightRecord = glContext + lightIndex * 0x80;
  lightVectorXThenPositionalOffset = *(float *)(lightRecord + 0x2860);
  lightVectorY = *(float *)(lightRecord + 0x2864);
  lightVectorZ = *(float *)(lightRecord + 0x2868);
  if ((*(uint *)(glContext + 0x50b0) & 0x10) != 0) {
    unusedFloatArg1ThenCalleeResult = ((double (*)())_gleModelMatInvert)(glContext);
  }
  positionalLight = *(float *)(lightRecord + 0x285c) != FLOAT_00108e50;
  transformedX = lightVectorZ * *(float *)(glContext + 0x22e0) +
          (lightVectorXThenPositionalOffset * *(float *)(glContext + 0x22c0) + lightVectorY * *(float *)(glContext + 0x22d0));
  *(float *)(lightRecord + 0x2860) = transformedX;
  transformedY = lightVectorZ * *(float *)(glContext + 0x22e4) +
          (lightVectorXThenPositionalOffset * *(float *)(glContext + 0x22c4) + lightVectorY * *(float *)(glContext + 0x22d4));
  *(float *)(lightRecord + 0x2864) = transformedY;
  transformedZ = lightVectorZ * *(float *)(glContext + 0x22e8) +
          (lightVectorXThenPositionalOffset * *(float *)(glContext + 0x22c8) + lightVectorY * *(float *)(glContext + 0x22d8));
  *(float *)(lightRecord + 0x2868) = transformedZ;
  if (positionalLight) {
    lightVectorXThenPositionalOffset = -(lightVectorZ * *(float *)(lightRecord + 0x2858) +
             (lightVectorXThenPositionalOffset * *(float *)(lightRecord + 0x2850) + lightVectorY * *(float *)(lightRecord + 0x2854))) /
            *(float *)(lightRecord + 0x285c);
    *(float *)(lightRecord + 0x2860) = lightVectorXThenPositionalOffset * *(float *)(glContext + 0x22f0) + transformedX;
    *(float *)(lightRecord + 0x2864) = lightVectorXThenPositionalOffset * *(float *)(glContext + 0x22f4) + transformedY;
    *(float *)(lightRecord + 0x2868) = lightVectorXThenPositionalOffset * *(float *)(glContext + 0x22f8) + transformedZ;
  }
  ((void (*)())_gleUpdateLightDirection)(glContext,lightIndex,unusedFloatArg1ThenCalleeResult);
  return;
}

/* _gleAddVertexMaterialNoop @ 0xd425c (4 bytes) */
int _gleAddVertexMaterialNoop(arg0)
  int arg0;
{
  return arg0;
}

/* _gleAddVertexMaterial @ 0xd4260 (132 bytes) */
void _gleAddVertexMaterial(glContext, vertex)
  int glContext;
  int vertex;
{
  int nextLinkThenCurrentNextLink;
  int material;
  int prevLinkThenCurrentMaterial;
  
  material = *(int *)(vertex + 0x74);
  *(undefined4 *)(material + 0x1e0) = 1;
  if (material == glContext + 0x2c20) {
    return;
  }
  if (material == *(int *)(glContext + 0x4dd0)) {
    return;
  }
  nextLinkThenCurrentNextLink = *(int *)(material + 0x23c);
  prevLinkThenCurrentMaterial = *(int *)(material + 0x238);
  if (material == *(int *)(glContext + 0x4dd8)) {
    *(int *)(glContext + 0x4dd8) = nextLinkThenCurrentNextLink;
  }
  else {
    *(int *)(prevLinkThenCurrentMaterial + 0x23c) = nextLinkThenCurrentNextLink;
  }
  if (nextLinkThenCurrentNextLink != 0) {
    *(int *)(nextLinkThenCurrentNextLink + 0x238) = prevLinkThenCurrentMaterial;
  }
  prevLinkThenCurrentMaterial = *(int *)(glContext + 0x4dd0);
  nextLinkThenCurrentNextLink = *(int *)(prevLinkThenCurrentMaterial + 0x23c);
  *(int *)(material + 0x238) = prevLinkThenCurrentMaterial;
  *(int *)(material + 0x23c) = nextLinkThenCurrentNextLink;
  *(int *)(prevLinkThenCurrentMaterial + 0x23c) = material;
  if (nextLinkThenCurrentNextLink != 0) {
    *(int *)(nextLinkThenCurrentNextLink + 0x238) = material;
  }
  *(undefined1 *)(prevLinkThenCurrentMaterial + 0x236) = 1;
  *(undefined1 *)(prevLinkThenCurrentMaterial + 0x235) = 0x1f;
  return;
}

/* _gleAddVertexMaterial2Sided @ 0xd42e4 (160 bytes) */
void _gleAddVertexMaterial2Sided(glContext, vertex)
  int glContext;
  int vertex;
{
  int material;
  int *materialSlot;
  int facesLeft;
  int contextMaterial;
  int nextLinkThenHeadNext;
  int *listHeadSlot;
  int previousLinkThenListHead;
  
  materialSlot = (int *)(vertex + 0x74);
  listHeadSlot = (int *)(glContext + 0x4dd0);
  contextMaterial = glContext + 0x2c20;
  facesLeft = 1;
  do {
    material = *materialSlot;
    materialSlot = materialSlot + 1;
    *(undefined4 *)(material + 0x1e0) = 1;
    if ((material != contextMaterial) && (material != *listHeadSlot)) {
      nextLinkThenHeadNext = *(int *)(material + 0x23c);
      previousLinkThenListHead = *(int *)(material + 0x238);
      if (material == *(int *)(glContext + 0x4dd8)) {
        *(int *)(glContext + 0x4dd8) = nextLinkThenHeadNext;
      }
      else {
        *(int *)(previousLinkThenListHead + 0x23c) = nextLinkThenHeadNext;
      }
      if (nextLinkThenHeadNext != 0) {
        *(int *)(nextLinkThenHeadNext + 0x238) = previousLinkThenListHead;
      }
      previousLinkThenListHead = *listHeadSlot;
      nextLinkThenHeadNext = *(int *)(previousLinkThenListHead + 0x23c);
      *(int *)(material + 0x238) = previousLinkThenListHead;
      *(int *)(material + 0x23c) = nextLinkThenHeadNext;
      *(int *)(previousLinkThenListHead + 0x23c) = material;
      if (nextLinkThenHeadNext != 0) {
        *(int *)(nextLinkThenHeadNext + 0x238) = material;
      }
      *(undefined1 *)(previousLinkThenListHead + 0x236) = 1;
      *(undefined1 *)(previousLinkThenListHead + 0x235) = 0x1f;
    }
    facesLeft = facesLeft + -1;
    contextMaterial = contextMaterial + 0x240;
    listHeadSlot = listHeadSlot + 1;
  } while (-1 < facesLeft);
  return;
}

/* _gleSetAddVertexMaterialFunc @ 0xd4384 (136 bytes) */
int _gleSetAddVertexMaterialFunc(glContext)
  int glContext;
{
  char useTwoSidedFlag;
  undefined *materialFunc;
  
  materialFunc = PTR__gleAddVertexMaterialNoop_00110e40;
  if (*(int *)(glContext + 0x4e1c) == 0x1c00) {
    if ((*(char *)(glContext + 0x30aa) == '\0') || (*(char *)(glContext + 0x7580) != '\0'))
    goto storeMaterialFunc;
    useTwoSidedFlag = *(char *)(glContext + 0x30ac);
    materialFunc = PTR__gleAddVertexMaterial_00110e3c;
  }
  else {
    if (*(int *)(glContext + 0x4e1c) != 0x1c01) goto storeMaterialFunc;
    useTwoSidedFlag = *(char *)(glContext + 0x30aa);
  }
  if (useTwoSidedFlag != '\0') {
    materialFunc = PTR__gleAddVertexMaterial2Sided_00110e38;
  }
storeMaterialFunc:
  *(undefined **)(glContext + 0x4de4) = materialFunc;
                    
                    
  return (int)(**(int ( **)(int))(glContext + 0x4de4))(glContext);
}

/* _glePopMaterials @ 0xd440c (124 bytes) */
void _glePopMaterials(glContext)
  int glContext;
{
  int freeListHead;
  int remainingFaces;
  int baseNewerRecord;
  int *currentMaterialCursor;
  int currentMaterialRecord;
  int baseMaterialRecord;
  int olderMaterialRecord;
  
  baseMaterialRecord = glContext + 0x2c20;
  currentMaterialCursor = (int *)(glContext + 0x4dd0);
  remainingFaces = 1;
  do {
    currentMaterialRecord = *currentMaterialCursor;
    currentMaterialCursor = currentMaterialCursor + 1;
    olderMaterialRecord = *(int *)(currentMaterialRecord + 0x23c);
    if (olderMaterialRecord != 0) {
      if (*(int *)(olderMaterialRecord + 0x23c) != 0) {
        freeListHead = *(int *)(glContext + 0x4dd8);
        baseNewerRecord = *(int *)(baseMaterialRecord + 0x238);
        *(int *)(baseNewerRecord + 0x23c) = freeListHead;
        if (freeListHead != 0) {
          *(int *)(freeListHead + 0x238) = baseNewerRecord;
        }
        *(int *)(glContext + 0x4dd8) = olderMaterialRecord;
        *(int *)(baseMaterialRecord + 0x238) = currentMaterialRecord;
        *(int *)(currentMaterialRecord + 0x23c) = baseMaterialRecord;
      }
      *(undefined1 *)(baseMaterialRecord + 0x236) = 1;
    }
    remainingFaces = remainingFaces + -1;
    *(undefined1 *)(currentMaterialRecord + 0x236) = 0;
    *(undefined4 *)(currentMaterialRecord + 0x1e0) = 0;
    baseMaterialRecord = baseMaterialRecord + 0x240;
    *(undefined1 *)(currentMaterialRecord + 0x235) = 0;
  } while (-1 < remainingFaces);
  return;
}

/* _gleMaterialShinePow @ 0xd4488 (176 bytes) */
double _gleMaterialShinePow(undefined4 unusedArg1,int powerTable,float floatArg1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  uint tableIndex;
  float tablePosition;
  int tableEntry;
  float one;
  float fraction;
  
  one = (double)FLOAT_00108e54;
  if ((double)one < floatArg1) {
    return (double)((floatArg1 - one) * *(float *)(powerTable + 0x1c) + one);
  }
  if (floatArg1 <= (double)*(float *)(powerTable + 0x10)) {
    return (double)(floatArg1 * *(float *)(powerTable + 0x18));
  }
  tablePosition = (floatArg1 - *(float *)(powerTable + 0x10)) * *(float *)(powerTable + 0x14);
  tableIndex = (uint)(int)tablePosition;
  tableEntry = tableIndex * 4 + powerTable;
  fraction = (double)(tablePosition - (float)((double)CONCAT44(0x43300000,tableIndex ^ 0x80000000) - DOUBLE_00108d58
                                  ));
  return (double)((one - fraction) * *(float *)(tableEntry + 0x20) +
                 (fraction * *(float *)(tableEntry + 0x24)));
}

/* _gleLightExponentPow @ 0xd4538 (176 bytes) */
double _gleLightExponentPow(undefined4 unusedArg1,int exponentTable,float floatArg1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  uint tableIndex;
  float scaledIndex;
  int tableEntry;
  float one;
  float fraction;
  
  one = (double)FLOAT_00108e54;
  if ((double)one < floatArg1) {
    return (double)((floatArg1 - one) * *(float *)(exponentTable + 0x34) + one);
  }
  if (floatArg1 <= (double)*(float *)(exponentTable + 0x28)) {
    return (double)(floatArg1 * *(float *)(exponentTable + 0x30));
  }
  scaledIndex = (floatArg1 - *(float *)(exponentTable + 0x28)) * *(float *)(exponentTable + 0x2c);
  tableIndex = (uint)(int)scaledIndex;
  tableEntry = tableIndex * 4 + exponentTable;
  fraction = (double)(scaledIndex - (float)((double)CONCAT44(0x43300000,tableIndex ^ 0x80000000) - DOUBLE_00108d58
                                  ));
  return (double)((one - fraction) * *(float *)(tableEntry + 0x38) +
                 (fraction * *(float *)(tableEntry + 0x3c)));
}

/* _gleVtxLightRGBAFront_body @ 0xd45ec (1180 bytes) */
void _gleVtxLightRGBAFront_body(int glContext,int vertex,int vertexCount,double f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow)
{
  float inverseDistance;
  float inverseW;
  undefined4 colorAlpha;
  undefined *vectorNormalize;
  int glContextForCalls;
  int r3AfterCall;
  int r3AfterCall1;
  uint enabledLightMask;
  int vertexIndex;
  float *eyePosition;
  uint lightIndex;
  int lightParams;
  int material;
  int lightParams2;
  int lightProducts;
  int lightRecord;
  double f1AfterCall;
  double f1AfterCall1;
  double powResult;
  double floatZero;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  float floatOne;
  float lightContributionG;
  float lightContributionR;
  float lightContributionB;
  float colorB;
  float colorG;
  float colorR;
  float lightAttenuation;
  double incomingStackWord_fffffee8;
  double incomingStackWord_fffffef0;
  double incomingStackWord_fffffef8;
  double incomingStackWord_ffffff00;
  double incomingStackWord_ffffff08;
  float eyeX;
  float eyeY;
  float eyeZ;
  float toLightX;
  float toLightY;
  float toLightZ;
  float halfX;
  float halfY;
  float halfZ;
  uint localViewer;
  float *epsilonConstantPtr;
  
  vertexIndex = 0;
  localViewer = (uint)*(byte *)(glContext + 0x30ad);
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  if (vertexCount < 1) {
    return;
  }
beginVertexLighting:
  if ((*(byte *)(vertex + 0x7e) & 2) != 0) {
    material = *(int *)(vertex + 0x74);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfd;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,0);
          }
    vectorNormalize = PTR__gleVectorNormalize_00112064;
    eyePosition = (float *)(vertex + 0x20);
    if (*(float *)(vertex + 0x2c) != FLOAT_00108e54) {
      inverseW = FLOAT_00108e54 / *(float *)(vertex + 0x2c);
      eyePosition = &eyeX;
      eyeZ = *(float *)(vertex + 0x28) * inverseW;
      eyeX = *(float *)(vertex + 0x20) * inverseW;
      eyeY = *(float *)(vertex + 0x24) * inverseW;
    }
    colorR = (double)*(float *)(material + 0x1d0);
    colorG = (double)*(float *)(material + 0x1d4);
    lightIndex = 0;
    colorB = (double)*(float *)(material + 0x1d8);
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    epsilonConstantPtr = &FLOAT_00108e80;
    floatOne = (double)FLOAT_00108e54;
    lightParams = glContext;
    lightParams2 = glContext;
    lightProducts = material;
    lightRecord = glContext;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeVertexColor;
      }
      else if (*(char *)(lightRecord + 0x4ad8) == '\0') {
        if (*(char *)(lightRecord + 0x4ad9) == '\0') {
          toLightX = *(float *)(lightRecord + 0x4a70) - *eyePosition;
          toLightY = *(float *)(lightRecord + 0x4a74) - eyePosition[1];
          toLightZ = *(float *)(lightRecord + 0x4a78) - eyePosition[2];
          f1AfterCall1 = ((double (*)())(*(code **)vectorNormalize))(glContext,&toLightX,&toLightX);
          if ((*(char *)(lightRecord + 0x4adb) != '\0') || (f1AfterCall1 < (double)*epsilonConstantPtr)) {
            lightAttenuation = (double)*(float *)(lightRecord + 0x4ad4);
          }
          else {
            inverseDistance = (float)((double)floatOne / f1AfterCall1);
            lightAttenuation = (double)(floatOne / (*(float *)(lightParams2 + 0x2878) * inverseDistance * inverseDistance +
                                                      (*(float *)(lightParams2 + 0x2874) * inverseDistance +
                                                      *(float *)(lightParams2 + 0x2870))));
          }
        }
        else {
          lightAttenuation = (double)FLOAT_00108e54;
          toLightX = *(float *)(lightRecord + 0x4a7c);
          toLightY = *(float *)(lightRecord + 0x4a80);
          toLightZ = *(float *)(lightRecord + 0x4a84);
        }
        if (*(char *)(lightRecord + 0x4ada) != '\0') {
          f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow = -(double)(toLightZ * *(float *)(lightRecord + 0x4a90) +
                              (toLightX * *(float *)(lightRecord + 0x4a88) +
                              toLightY * *(float *)(lightRecord + 0x4a8c)));
          if (f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow < (double)*(float *)(lightParams2 + 0x286c)) goto nextLight;
          powResult = ((double (*)())_gleLightExponentPow)(glContextForCalls,lightRecord + 0x4a70,f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,
                              incomingFpr8,incomingStackWord_fffffee8,incomingStackWord_fffffef0,incomingStackWord_fffffef8,
                              incomingStackWord_ffffff00,incomingStackWord_ffffff08);
          lightAttenuation = (double)(float)((double)lightAttenuation * powResult);
        }
        if (localViewer == 0) {
          halfZ = (toLightZ + floatOne);
          halfX = toLightX;
          halfY = toLightY;
        }
        else {
          halfX = -*eyePosition;
          halfY = -eyePosition[1];
          halfZ = -eyePosition[2];
          (**(code **)vectorNormalize)(glContext,&halfX,&halfX);
          halfX = halfX + toLightX;
          halfY = halfY + toLightY;
          halfZ = halfZ + toLightZ;
        }
        f1AfterCall2 = ((double (*)())(*(code **)vectorNormalize))(glContext,&halfX,&halfX);
        floatZero = (double)FLOAT_00108e50;
        f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow = f1AfterCall2;
        if ((double)lightAttenuation != floatZero) {
          incomingFpr8 = (double)*(float *)(vertex + 0x40);
          incomingFpr7 = (double)*(float *)(vertex + 0x48);
          lightContributionR = (double)*(float *)(lightProducts + 0x50);
          lightContributionG = (double)*(float *)(lightProducts + 0x54);
          lightContributionB = (double)*(float *)(lightProducts + 0x58);
          f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow = (double)GH_FMADDS((float)(incomingFpr7),(float)((double)toLightZ),(float)((double)GH_FMADDS((float)(incomingFpr8),(float)((double)toLightX),(float)((double)(*(float *)(vertex + 0x44) * toLightY)))))
          ;
          if (floatZero < f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow) {
            lightContributionB = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x68)),(float)((double)lightContributionB));
            lightContributionR = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x60)),(float)((double)lightContributionR));
            lightContributionG = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 100)),(float)((double)lightContributionG));
            f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow = (double)GH_FMADDS((float)(incomingFpr7),(float)((double)halfZ),(float)((double)GH_FMADDS((float)(incomingFpr8),(float)((double)halfX),(float)((double)(*(float *)(vertex + 0x44) * halfY)))));
            if (floatZero < f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow) {
              incomingFpr2 = (double)*(float *)(material + 0x40);
              powResult = _pow(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow,incomingFpr2);
              f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow = (double)(float)powResult;
              lightContributionB = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)lightContributionB));
              lightContributionR = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)lightContributionR));
              lightContributionG = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)lightContributionG));
              glContextForCalls = r3AfterCall1;
            }
          }
          if ((double)lightAttenuation == (double)floatOne) {
            colorR = (double)(colorR + lightContributionR);
            colorG = (double)(colorG + lightContributionG);
            colorB = (double)(colorB + lightContributionB);
          }
          else {
            colorB = (double)(lightAttenuation * lightContributionB + colorB);
            colorR = (double)(lightAttenuation * lightContributionR + colorR);
            colorG = (double)(lightAttenuation * lightContributionG + colorG);
          }
        }
      }
      else {
        incomingFpr8 = (double)*(float *)(vertex + 0x48);
        incomingFpr7 = (double)FLOAT_00108e50;
        f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow = (double)GH_FMADDS((float)(incomingFpr8),(float)((double)*(float *)(lightRecord + 0x4a84)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightRecord + 0x4a7c)
                                          + *(float *)(vertex + 0x44) * *(float *)(lightRecord + 0x4a80)
                                          )));
        colorR = (double)(colorR + *(float *)(lightProducts + 0x50));
        colorG = (double)(colorG + *(float *)(lightProducts + 0x54));
        colorB = (double)(colorB + *(float *)(lightProducts + 0x58));
        if (incomingFpr7 < f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow) {
          colorR = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x60)),(float)((double)colorR));
          colorG = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 100)),(float)((double)colorG));
          colorB = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x68)),(float)((double)colorB));
          f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow = (double)GH_FMADDS((float)(incomingFpr8),(float)((double)*(float *)(lightParams + 0x2888)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightParams + 0x2880)
                                            + *(float *)(vertex + 0x44) *
                                              *(float *)(lightParams + 0x2884))));
          if (incomingFpr7 < f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow) {
            f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,
                                  incomingFpr8,incomingStackWord_fffffee8,incomingStackWord_fffffef0,incomingStackWord_fffffef8,
                                  incomingStackWord_ffffff00,incomingStackWord_ffffff08);
            colorB = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)colorB));
            colorR = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(f1ScratchSpotCosThenDiffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)colorG));
            glContextForCalls = glContextForCalls;
          }
        }
      }
nextLight:
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
      lightParams2 = lightParams2 + 0x80;
    } while( true );
  }
  goto nextVertex;
storeVertexColor:
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
nextVertex:
  vertexIndex = vertexIndex + 1;
  vertex = vertex + 0x100;
  if (vertexCount <= vertexIndex) {
    return;
  }
  goto beginVertexLighting;
}

/* _gleVtxLightRGBABack_body @ 0xd4a8c (1188 bytes) */
void _gleVtxLightRGBABack_body(int glContext,int vertex,int vertexCount,double spotDotThenHalfLengthThenNegatedDotThenSpecularFactor,double materialShininess,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double normalZDoubleThenFloatZero,double floatZeroThenNormalZDouble,double unusedFloatArg9)
{
  float inverseLightDistance;
  float inverseW;
  undefined4 colorAlpha;
  undefined *vectorNormalize;
  int glContextForCalls;
  int r3AfterCall;
  int r3AfterCall1;
  uint enabledLightMask;
  int vertexIndex;
  float *eyePosition;
  uint lightIndex;
  int lightParams;
  int material;
  int lightParams2;
  int lightProducts;
  int lightRecord;
  double f1AfterCall;
  double f1AfterCall1;
  double lightExponentPowThenNormalDotLightThenSpecularPow;
  double f1AfterCall2;
  float normalDotLight;
  float lightAttenuation;
  float floatOne;
  float lightContributionG;
  float lightContributionR;
  float lightContributionB;
  float colorB;
  float colorG;
  float colorR;
  double incomingStackWord_fffffee8;
  double incomingStackWord_fffffef0;
  double incomingStackWord_fffffef8;
  double incomingStackWord_ffffff00;
  double incomingStackWord_ffffff08;
  float eyeX;
  float eyeY;
  float eyeZ;
  float toLightX;
  float toLightY;
  float toLightZ;
  float halfX;
  float halfY;
  float halfZ;
  uint localViewer;
  float *distanceThresholdPtr;
  
  vertexIndex = 0;
  localViewer = (uint)*(byte *)(glContext + 0x30ad);
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  if (vertexCount < 1) {
    return;
  }
beginVertexLighting:
  if ((*(byte *)(vertex + 0x7e) & 4) != 0) {
    material = *(int *)(vertex + 0x78);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfb;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,1);
          }
    vectorNormalize = PTR__gleVectorNormalize_00112064;
    eyePosition = (float *)(vertex + 0x20);
    if (*(float *)(vertex + 0x2c) != FLOAT_00108e54) {
      inverseW = FLOAT_00108e54 / *(float *)(vertex + 0x2c);
      eyePosition = &eyeX;
      eyeZ = *(float *)(vertex + 0x28) * inverseW;
      eyeX = *(float *)(vertex + 0x20) * inverseW;
      eyeY = *(float *)(vertex + 0x24) * inverseW;
    }
    colorR = (double)*(float *)(material + 0x1d0);
    colorG = (double)*(float *)(material + 0x1d4);
    lightIndex = 0;
    colorB = (double)*(float *)(material + 0x1d8);
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    distanceThresholdPtr = &FLOAT_00108e80;
    floatOne = (double)FLOAT_00108e54;
    lightParams = glContext;
    lightParams2 = glContext;
    lightProducts = material;
    lightRecord = glContext;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeVertexColor;
      }
      else if (*(char *)(lightRecord + 0x4ad8) == '\0') {
        if (*(char *)(lightRecord + 0x4ad9) == '\0') {
          toLightX = *(float *)(lightRecord + 0x4a70) - *eyePosition;
          toLightY = *(float *)(lightRecord + 0x4a74) - eyePosition[1];
          toLightZ = *(float *)(lightRecord + 0x4a78) - eyePosition[2];
          f1AfterCall1 = ((double (*)())(*(code **)vectorNormalize))(glContext,&toLightX,&toLightX);
          if ((*(char *)(lightRecord + 0x4adb) != '\0') || (f1AfterCall1 < (double)*distanceThresholdPtr)) {
            lightAttenuation = (double)*(float *)(lightRecord + 0x4ad4);
          }
          else {
            inverseLightDistance = (float)((double)floatOne / f1AfterCall1);
            lightAttenuation = (double)(floatOne / (*(float *)(lightParams2 + 0x2878) * inverseLightDistance * inverseLightDistance +
                                                      (*(float *)(lightParams2 + 0x2874) * inverseLightDistance +
                                                      *(float *)(lightParams2 + 0x2870))));
          }
        }
        else {
          lightAttenuation = (double)FLOAT_00108e54;
          toLightX = *(float *)(lightRecord + 0x4a7c);
          toLightY = *(float *)(lightRecord + 0x4a80);
          toLightZ = *(float *)(lightRecord + 0x4a84);
        }
        if (*(char *)(lightRecord + 0x4ada) != '\0') {
          spotDotThenHalfLengthThenNegatedDotThenSpecularFactor = -(double)(toLightZ * *(float *)(lightRecord + 0x4a90) +
                              (toLightX * *(float *)(lightRecord + 0x4a88) +
                              toLightY * *(float *)(lightRecord + 0x4a8c)));
          if (spotDotThenHalfLengthThenNegatedDotThenSpecularFactor < (double)*(float *)(lightParams2 + 0x286c)) goto nextLight;
          lightExponentPowThenNormalDotLightThenSpecularPow = ((double (*)())_gleLightExponentPow)(glContextForCalls,lightRecord + 0x4a70,spotDotThenHalfLengthThenNegatedDotThenSpecularFactor,materialShininess,floatArg3,floatArg4,floatArg5,
                              floatArg6,normalZDoubleThenFloatZero,floatZeroThenNormalZDouble,incomingStackWord_fffffee8,incomingStackWord_fffffef0,
                              incomingStackWord_fffffef8,incomingStackWord_ffffff00,incomingStackWord_ffffff08);
          lightAttenuation = (double)(float)((double)lightAttenuation * lightExponentPowThenNormalDotLightThenSpecularPow);
        }
        if (localViewer == 0) {
          halfZ = (toLightZ + floatOne);
          halfX = toLightX;
          halfY = toLightY;
        }
        else {
          halfX = -*eyePosition;
          halfY = -eyePosition[1];
          halfZ = -eyePosition[2];
          (**(code **)vectorNormalize)(glContext,&halfX,&halfX);
          halfX = halfX + toLightX;
          halfY = halfY + toLightY;
          halfZ = halfZ + toLightZ;
        }
        f1AfterCall2 = ((double (*)())(*(code **)vectorNormalize))(glContext,&halfX,&halfX);
        floatZeroThenNormalZDouble = (double)FLOAT_00108e50;
        spotDotThenHalfLengthThenNegatedDotThenSpecularFactor = f1AfterCall2;
        if ((double)lightAttenuation != floatZeroThenNormalZDouble) {
          normalZDoubleThenFloatZero = (double)*(float *)(vertex + 0x48);
          lightContributionR = (double)*(float *)(lightProducts + 0x50);
          lightContributionG = (double)*(float *)(lightProducts + 0x54);
          lightContributionB = (double)*(float *)(lightProducts + 0x58);
          lightExponentPowThenNormalDotLightThenSpecularPow = (double)GH_FMADDS((float)(normalZDoubleThenFloatZero),(float)((double)toLightZ),(float)((double)(*(float *)(vertex + 0x40) * toLightX +
                                          *(float *)(vertex + 0x44) * toLightY)));
          spotDotThenHalfLengthThenNegatedDotThenSpecularFactor = -lightExponentPowThenNormalDotLightThenSpecularPow;
          if (floatZeroThenNormalZDouble < spotDotThenHalfLengthThenNegatedDotThenSpecularFactor) {
            lightContributionR = -(double)GH_FMADDS((float)(lightExponentPowThenNormalDotLightThenSpecularPow),(float)((double)*(float *)(lightProducts + 0x60)),(float)(-((double)lightContributionR)));
            lightContributionB = -(double)GH_FMADDS((float)(lightExponentPowThenNormalDotLightThenSpecularPow),(float)((double)*(float *)(lightProducts + 0x68)),(float)(-((double)lightContributionB)));
            spotDotThenHalfLengthThenNegatedDotThenSpecularFactor = -(double)GH_FMADDS((float)(normalZDoubleThenFloatZero),(float)((double)halfZ),(float)((double)(*(float *)(vertex + 0x40) * halfX +
                                               *(float *)(vertex + 0x44) * halfY)));
            lightContributionG = -(double)GH_FMADDS((float)(lightExponentPowThenNormalDotLightThenSpecularPow),(float)((double)*(float *)(lightProducts + 100)),(float)(-((double)lightContributionG)));
            if (floatZeroThenNormalZDouble < spotDotThenHalfLengthThenNegatedDotThenSpecularFactor) {
              materialShininess = (double)*(float *)(material + 0x40);
              lightExponentPowThenNormalDotLightThenSpecularPow = _pow(spotDotThenHalfLengthThenNegatedDotThenSpecularFactor,materialShininess);
              spotDotThenHalfLengthThenNegatedDotThenSpecularFactor = (double)(float)lightExponentPowThenNormalDotLightThenSpecularPow;
              lightContributionB = (double)GH_FMADDS((float)(spotDotThenHalfLengthThenNegatedDotThenSpecularFactor),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)lightContributionB));
              lightContributionR = (double)GH_FMADDS((float)(spotDotThenHalfLengthThenNegatedDotThenSpecularFactor),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)lightContributionR));
              lightContributionG = (double)GH_FMADDS((float)(spotDotThenHalfLengthThenNegatedDotThenSpecularFactor),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)lightContributionG));
              glContextForCalls = r3AfterCall1;
            }
          }
          if ((double)lightAttenuation == (double)floatOne) {
            colorR = (double)(colorR + lightContributionR);
            colorG = (double)(colorG + lightContributionG);
            colorB = (double)(colorB + lightContributionB);
          }
          else {
            colorB = (double)(lightAttenuation * lightContributionB + colorB);
            colorR = (double)(lightAttenuation * lightContributionR + colorR);
            colorG = (double)(lightAttenuation * lightContributionG + colorG);
          }
        }
      }
      else {
        floatZeroThenNormalZDouble = (double)*(float *)(vertex + 0x48);
        normalZDoubleThenFloatZero = (double)FLOAT_00108e50;
        normalDotLight = (double)GH_FMADDS((float)(floatZeroThenNormalZDouble),(float)((double)*(float *)(lightRecord + 0x4a84)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightRecord + 0x4a7c) +
                                        *(float *)(vertex + 0x44) * *(float *)(lightRecord + 0x4a80))));
        colorR = (double)(colorR + *(float *)(lightProducts + 0x50));
        colorG = (double)(colorG + *(float *)(lightProducts + 0x54));
        spotDotThenHalfLengthThenNegatedDotThenSpecularFactor = -(double)normalDotLight;
        colorB = (double)(colorB + *(float *)(lightProducts + 0x58));
        if (normalZDoubleThenFloatZero < spotDotThenHalfLengthThenNegatedDotThenSpecularFactor) {
          colorR = -(double)(normalDotLight * *(float *)(lightProducts + 0x60) - colorR);
          colorG = -(double)(normalDotLight * *(float *)(lightProducts + 100) - colorG);
          spotDotThenHalfLengthThenNegatedDotThenSpecularFactor = -(double)GH_FMADDS((float)(floatZeroThenNormalZDouble),(float)((double)*(float *)(lightParams + 0x2888)),(float)((double)(*(float *)(vertex + 0x40) *
                                              *(float *)(lightParams + 0x2880) +
                                             *(float *)(vertex + 0x44) * *(float *)(lightParams + 0x2884)
                                             )));
          colorB = -(double)(normalDotLight * *(float *)(lightProducts + 0x68) - colorB);
          if (normalZDoubleThenFloatZero < spotDotThenHalfLengthThenNegatedDotThenSpecularFactor) {
            spotDotThenHalfLengthThenNegatedDotThenSpecularFactor = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,spotDotThenHalfLengthThenNegatedDotThenSpecularFactor,materialShininess,floatArg3,floatArg4,floatArg5,
                                  floatArg6,normalZDoubleThenFloatZero,floatZeroThenNormalZDouble,incomingStackWord_fffffee8,incomingStackWord_fffffef0,
                                  incomingStackWord_fffffef8,incomingStackWord_ffffff00,incomingStackWord_ffffff08);
            colorB = (double)GH_FMADDS((float)(spotDotThenHalfLengthThenNegatedDotThenSpecularFactor),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)colorB));
            colorR = (double)GH_FMADDS((float)(spotDotThenHalfLengthThenNegatedDotThenSpecularFactor),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(spotDotThenHalfLengthThenNegatedDotThenSpecularFactor),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)colorG));
            glContextForCalls = glContextForCalls;
          }
        }
      }
nextLight:
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
      lightParams2 = lightParams2 + 0x80;
    } while( true );
  }
  goto nextVertex;
storeVertexColor:
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
nextVertex:
  vertexIndex = vertexIndex + 1;
  vertex = vertex + 0x100;
  if (vertexCount <= vertexIndex) {
    return;
  }
  goto beginVertexLighting;
}

/* _gleVtxLightSpecRGBAFront @ 0xd4f30 (1632 bytes) */
void _gleVtxLightSpecRGBAFront(int glContext,int vertex,int vertexCount,double lengthThenSpotDotThenLightDotThenSpecularG,double toLightZDoubleThenShininess,double toLightXDouble,double normalYDouble,double normalXDouble,double normalZDouble,double normalCrossLightZDoubleThenDirectionalLightY,double normalCrossLightYDoubleThenNormalX,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11)
{
  float inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor;
  float doubleCrossZ;
  float doubleCrossX;
  undefined4 colorAlpha;
  undefined *vectorNormalize;
  int glContextForCalls;
  int r3AfterCall;
  int r3AfterCall1;
  int r3AfterCall2;
  uint enabledLightMask;
  int vertexIndex;
  float *eyePosition;
  uint lightIndex;
  int lightParams;
  int lightParams2;
  int material;
  int lightProducts;
  int lightRecord;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterCall3;
  double normalDotLightThenCrossXThenSpecularRThenNormalY;
  float lightContributionBThenNormalZ;
  float lightContributionBThenNormalZ;
  double lightAttenuationThenDirectionalLightZThenSpecularDot;
  double lightAttenuationThenDirectionalLightZThenSpecularDot;
  float floatOne;
  float specularSumB;
  float specularSumG;
  float floatZero;
  float specularSumR;
  float lightContributionG;
  float lightContributionR;
  float toLightYDoubleThenSpecularB;
  float colorB;
  float colorG;
  float colorR;
  int iStack00000020;
  double incomingStackWord_fffffea8;
  double incomingStackWord_fffffeb0;
  double incomingStackWord_fffffeb8;
  double incomingStackWord_fffffec0;
  double incomingStackWord_fffffec8;
  float eyeX;
  float eyeY;
  float eyeZ;
  float halfX;
  float halfY;
  float halfZ;
  float toLightXThenDirectionalCrossX;
  float directionalCrossY;
  float toLightY;
  float directionalLightDirZ;
  float toLightZ;
  float normalCrossLightX;
  float normalCrossLightY;
  float normalCrossLightZ;
  float crossAdjustedLightX;
  float crossAdjustedLightY;
  float crossAdjustedLightZ;
  uint localViewer;
  
  vertexIndex = 0;
  localViewer = (uint)*(byte *)(glContext + 0x30ad);
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  iStack00000020 = vertexCount;
  if (vertexCount < 1) {
    return;
  }
beginVertexLighting:
  if ((*(byte *)(vertex + 0x7e) & 2) != 0) {
    material = *(int *)(vertex + 0x74);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfd;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,0);
          }
    eyePosition = (float *)(vertex + 0x20);
    if (*(float *)(vertex + 0x2c) != FLOAT_00108e54) {
      inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor = FLOAT_00108e54 / *(float *)(vertex + 0x2c);
      eyePosition = &eyeX;
      eyeZ = *(float *)(vertex + 0x28) * inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor;
      eyeX = *(float *)(vertex + 0x20) * inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor;
      eyeY = *(float *)(vertex + 0x24) * inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor;
    }
    if (*(char *)(glContext + 0x30ae) != '\0') {
      if ((localViewer == 0) || (*(int *)(glContext + 0x4ddc) == 0)) {
        halfY = 0.0;
        halfZ = 1.0;
        halfX = 0.0;
      }
      else {
        halfX = -*eyePosition;
        halfY = -eyePosition[1];
        halfZ = -eyePosition[2];
        f1AfterCall1 = ((double (*)())(*(code **)PTR__gleVectorNormalize_00112064))(glContext,&halfX,&halfX);
        lengthThenSpotDotThenLightDotThenSpecularG = f1AfterCall1;
      }
    }
    vectorNormalize = PTR__gleVectorNormalize_00112064;
    floatZero = (double)FLOAT_00108e50;
    colorR = (double)*(float *)(material + 0x1d0);
    lightIndex = 0;
    colorG = (double)*(float *)(material + 0x1d4);
    colorB = (double)*(float *)(material + 0x1d8);
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    floatOne = (double)FLOAT_00108e54;
    lightParams = glContext;
    lightParams2 = glContext;
    lightProducts = material;
    lightRecord = glContext;
    specularSumB = (double)floatZero;
    specularSumG = (double)floatZero;
    specularSumR = (double)floatZero;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeSpecularSums;
      }
      else if (*(char *)(lightRecord + 0x4ad8) == '\0') {
        if (*(char *)(lightRecord + 0x4ad9) == '\0') {
          toLightXThenDirectionalCrossX = *(float *)(lightRecord + 0x4a70) - *eyePosition;
          toLightY = *(float *)(lightRecord + 0x4a74) - eyePosition[1];
          toLightZ = *(float *)(lightRecord + 0x4a78) - eyePosition[2];
          f1AfterCall2 = ((double (*)())(*(code **)vectorNormalize))(glContext,&toLightXThenDirectionalCrossX,&toLightXThenDirectionalCrossX);
          if ((*(char *)(lightRecord + 0x4adb) != '\0') || (f1AfterCall2 < (double)FLOAT_00108e80)) {
            lightAttenuationThenDirectionalLightZThenSpecularDot = (double)*(float *)(lightRecord + 0x4ad4);
            lengthThenSpotDotThenLightDotThenSpecularG = f1AfterCall2;
          }
          else {
            lengthThenSpotDotThenLightDotThenSpecularG = (double)(float)((double)floatOne / f1AfterCall2);
            lightAttenuationThenDirectionalLightZThenSpecularDot = (double)(floatOne / GH_FMADDS((float)((double)(float)((double)*(float *)(
                                                  lightParams2 + 0x2878) * lengthThenSpotDotThenLightDotThenSpecularG)),(float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)GH_FMADDS((float)((double)*(float *)(lightParams2 + 0x2874
                                                                                    )),(float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)*(float *)(lightParams2 + 0x2870))))));
          }
        }
        else {
          lightAttenuationThenDirectionalLightZThenSpecularDot = (double)FLOAT_00108e54;
          toLightXThenDirectionalCrossX = *(float *)(lightRecord + 0x4a7c);
          toLightY = *(float *)(lightRecord + 0x4a80);
          toLightZ = *(float *)(lightRecord + 0x4a84);
        }
        if (*(char *)(lightRecord + 0x4ada) != '\0') {
          lengthThenSpotDotThenLightDotThenSpecularG = -(double)(toLightZ * *(float *)(lightRecord + 0x4a90) +
                              (toLightXThenDirectionalCrossX * *(float *)(lightRecord + 0x4a88) +
                              toLightY * *(float *)(lightRecord + 0x4a8c)));
          if (lengthThenSpotDotThenLightDotThenSpecularG < (double)*(float *)(lightParams2 + 0x286c)) goto nextLight;
          lengthThenSpotDotThenLightDotThenSpecularG = ((double (*)())_gleLightExponentPow)(glContextForCalls,lightRecord + 0x4a70,lengthThenSpotDotThenLightDotThenSpecularG,toLightZDoubleThenShininess,toLightXDouble,normalYDouble,normalXDouble,
                                normalZDouble,normalCrossLightZDoubleThenDirectionalLightY,normalCrossLightYDoubleThenNormalX,incomingStackWord_fffffea8,incomingStackWord_fffffeb0,
                                incomingStackWord_fffffeb8,incomingStackWord_fffffec0,incomingStackWord_fffffec8);
          lightAttenuationThenDirectionalLightZThenSpecularDot = (double)(float)(lightAttenuationThenDirectionalLightZThenSpecularDot * lengthThenSpotDotThenLightDotThenSpecularG);
          glContextForCalls = glContextForCalls;
        }
        if (*(char *)(glContext + 0x30ae) == '\0') {
          if (localViewer == 0) {
            halfZ = (toLightZ + floatOne);
            halfX = toLightXThenDirectionalCrossX;
            halfY = toLightY;
          }
          else {
            halfX = -*eyePosition;
            halfY = -eyePosition[1];
            halfZ = -eyePosition[2];
            (**(code **)vectorNormalize)(glContext,&halfX,&halfX);
            halfX = halfX + toLightXThenDirectionalCrossX;
            halfY = halfY + toLightY;
            halfZ = halfZ + toLightZ;
          }
          f1AfterCall3 = ((double (*)())(*(code **)vectorNormalize))(glContext,&halfX,&halfX);
          lengthThenSpotDotThenLightDotThenSpecularG = f1AfterCall3;
        }
        if (lightAttenuationThenDirectionalLightZThenSpecularDot != (double)FLOAT_00108e50) {
          normalYDouble = (double)*(float *)(vertex + 0x44);
          toLightYDoubleThenSpecularB = (double)toLightY;
          normalXDouble = (double)*(float *)(vertex + 0x40);
          toLightXDouble = (double)toLightXThenDirectionalCrossX;
          normalZDouble = (double)*(float *)(vertex + 0x48);
          toLightZDoubleThenShininess = (double)toLightZ;
          lightContributionR = (double)*(float *)(lightProducts + 0x50);
          lightContributionG = (double)*(float *)(lightProducts + 0x54);
          lightContributionBThenNormalZ = (double)*(float *)(lightProducts + 0x58);
          normalDotLightThenCrossXThenSpecularRThenNormalY = (double)GH_FMADDS((float)(normalZDouble),(float)(toLightZDoubleThenShininess),(float)((double)GH_FMADDS((float)(normalXDouble),(float)(toLightXDouble),(float)((double)(float)(normalYDouble * (double)toLightYDoubleThenSpecularB)))));
          if ((double)FLOAT_00108e50 < normalDotLightThenCrossXThenSpecularRThenNormalY) {
            lightContributionR = (double)GH_FMADDS((float)(normalDotLightThenCrossXThenSpecularRThenNormalY),(float)((double)*(float *)(lightProducts + 0x60)),(float)((double)lightContributionR));
            lightContributionG = (double)GH_FMADDS((float)(normalDotLightThenCrossXThenSpecularRThenNormalY),(float)((double)*(float *)(lightProducts + 100)),(float)((double)lightContributionG));
            lightContributionBThenNormalZ = (double)GH_FMADDS((float)(normalDotLightThenCrossXThenSpecularRThenNormalY),(float)((double)*(float *)(lightProducts + 0x68)),(float)((double)lightContributionBThenNormalZ));
            if (*(char *)(glContext + 0x30ae) == '\0') {
              inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor = GH_FMADDS((float)(normalZDouble),(float)((double)halfZ),(float)((double)GH_FMADDS((float)(normalXDouble),(float)((double)halfX),(float)((double)(float)(normalYDouble * (double)halfY)))));
            }
            else {
              normalCrossLightZ = GH_FMADDS((float)(normalXDouble),(float)((double)toLightYDoubleThenSpecularB),(float)(-((double)(float)(normalYDouble * toLightXDouble))));
              normalCrossLightZDoubleThenDirectionalLightY = (double)normalCrossLightZ;
              normalCrossLightX = GH_FMADDS((float)(normalYDouble),(float)(toLightZDoubleThenShininess),(float)(-((double)(float)(normalZDouble * (double)toLightYDoubleThenSpecularB))));
              normalDotLightThenCrossXThenSpecularRThenNormalY = (double)normalCrossLightX;
              normalCrossLightY = GH_FMADDS((float)(normalZDouble),(float)(toLightXDouble),(float)(-((double)(float)(normalXDouble * toLightZDoubleThenShininess))));
              normalCrossLightYDoubleThenNormalX = (double)normalCrossLightY;
              inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor = GH_FMADDS((float)(normalZDouble),(float)(normalDotLightThenCrossXThenSpecularRThenNormalY),(float)(-((double)(float)(normalXDouble * normalCrossLightZDoubleThenDirectionalLightY))));
              doubleCrossZ = GH_FMADDS((float)(normalXDouble),(float)(normalCrossLightYDoubleThenNormalX),(float)(-((double)(float)(normalYDouble * normalDotLightThenCrossXThenSpecularRThenNormalY))));
              doubleCrossX = GH_FMADDS((float)(normalYDouble),(float)(normalCrossLightZDoubleThenDirectionalLightY),(float)(-((double)(float)(normalZDouble * normalCrossLightYDoubleThenNormalX))));
              crossAdjustedLightY = ((inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor + inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor) + toLightYDoubleThenSpecularB);
              crossAdjustedLightZ = (float)((double)(doubleCrossZ + doubleCrossZ) + toLightZDoubleThenShininess);
              crossAdjustedLightX = (float)((double)(doubleCrossX + doubleCrossX) + toLightXDouble);
              inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor = crossAdjustedLightZ * halfZ + (crossAdjustedLightX * halfX + crossAdjustedLightY * halfY);
            }
            if (!((double)floatZero < (double)inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor)) goto zeroSpecularTerm;
            toLightZDoubleThenShininess = (double)*(float *)(material + 0x40);
            normalDotLightThenCrossXThenSpecularRThenNormalY = _pow((double)inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor,toLightZDoubleThenShininess);
            inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor = (float)normalDotLightThenCrossXThenSpecularRThenNormalY;
            toLightYDoubleThenSpecularB = (double)(inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor * *(float *)(lightProducts + 0x78));
            glContextForCalls = r3AfterCall2;
            lengthThenSpotDotThenLightDotThenSpecularG = (double)(inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor * *(float *)(lightProducts + 0x74));
            normalDotLightThenCrossXThenSpecularRThenNormalY = (double)(inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor * *(float *)(lightProducts + 0x70));
          }
          else {
zeroSpecularTerm:
            toLightYDoubleThenSpecularB = (double)FLOAT_00108e50;
            lengthThenSpotDotThenLightDotThenSpecularG = (double)toLightYDoubleThenSpecularB;
            normalDotLightThenCrossXThenSpecularRThenNormalY = (double)toLightYDoubleThenSpecularB;
          }
          if (lightAttenuationThenDirectionalLightZThenSpecularDot == (double)floatOne) {
            colorR = (double)(colorR + lightContributionR);
            colorG = (double)(colorG + lightContributionG);
            colorB = (double)(colorB + lightContributionBThenNormalZ);
            specularSumR = (double)(float)((double)specularSumR + normalDotLightThenCrossXThenSpecularRThenNormalY);
            specularSumG = (double)(float)((double)specularSumG + lengthThenSpotDotThenLightDotThenSpecularG);
            specularSumB = (double)(specularSumB + toLightYDoubleThenSpecularB);
          }
          else {
            specularSumB = (double)GH_FMADDS((float)(lightAttenuationThenDirectionalLightZThenSpecularDot),(float)((double)toLightYDoubleThenSpecularB),(float)((double)specularSumB));
            colorR = (double)GH_FMADDS((float)(lightAttenuationThenDirectionalLightZThenSpecularDot),(float)((double)lightContributionR),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(lightAttenuationThenDirectionalLightZThenSpecularDot),(float)((double)lightContributionG),(float)((double)colorG));
            colorB = (double)GH_FMADDS((float)(lightAttenuationThenDirectionalLightZThenSpecularDot),(float)((double)lightContributionBThenNormalZ),(float)((double)colorB));
            specularSumR = (double)GH_FMADDS((float)(lightAttenuationThenDirectionalLightZThenSpecularDot),(float)(normalDotLightThenCrossXThenSpecularRThenNormalY),(float)((double)specularSumR));
            specularSumG = (double)GH_FMADDS((float)(lightAttenuationThenDirectionalLightZThenSpecularDot),(float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)specularSumG));
          }
        }
      }
      else {
        normalDotLightThenCrossXThenSpecularRThenNormalY = (double)*(float *)(vertex + 0x44);
        normalCrossLightZDoubleThenDirectionalLightY = (double)*(float *)(lightRecord + 0x4a80);
        normalCrossLightYDoubleThenNormalX = (double)*(float *)(vertex + 0x40);
        lightContributionBThenNormalZ = (double)*(float *)(vertex + 0x48);
        lightAttenuationThenDirectionalLightZThenSpecularDot = (double)*(float *)(lightRecord + 0x4a84);
        colorR = (double)(colorR + *(float *)(lightProducts + 0x50));
        lengthThenSpotDotThenLightDotThenSpecularG = (double)GH_FMADDS((float)((double)lightContributionBThenNormalZ),(float)(lightAttenuationThenDirectionalLightZThenSpecularDot),(float)((double)GH_FMADDS((float)(normalCrossLightYDoubleThenNormalX),(float)((double)*(float *)(lightRecord + 0x4a7c)),(float)((double)(float)(normalDotLightThenCrossXThenSpecularRThenNormalY * normalCrossLightZDoubleThenDirectionalLightY)))));
        colorG = (double)(colorG + *(float *)(lightProducts + 0x54));
        colorB = (double)(colorB + *(float *)(lightProducts + 0x58));
        if ((double)floatZero < lengthThenSpotDotThenLightDotThenSpecularG) {
          colorR = (double)GH_FMADDS((float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)*(float *)(lightProducts + 0x60)),(float)((double)colorR));
          colorG = (double)GH_FMADDS((float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)*(float *)(lightProducts + 100)),(float)((double)colorG));
          colorB = (double)GH_FMADDS((float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)*(float *)(lightProducts + 0x68)),(float)((double)colorB));
          if (*(char *)(glContext + 0x30ae) == '\0') {
            lightAttenuationThenDirectionalLightZThenSpecularDot = (double)GH_FMADDS((float)lightContributionBThenNormalZ,*(float *)(lightParams + 0x2888),(float)((double)GH_FMADDS((float)(normalCrossLightYDoubleThenNormalX),(float)((double)*(float *)(lightParams + 0x2880)),(float)((double)(float)(normalDotLightThenCrossXThenSpecularRThenNormalY * (double)*(float *)(lightParams + 0x2884))))));
          }
          else {
            directionalLightDirZ = *(float *)(lightRecord + 0x4a84);
            toLightXThenDirectionalCrossX = GH_FMADDS((float)(normalDotLightThenCrossXThenSpecularRThenNormalY),(float)(lightAttenuationThenDirectionalLightZThenSpecularDot),(float)(-((double)(float)((double)lightContributionBThenNormalZ * normalCrossLightZDoubleThenDirectionalLightY))));
            directionalCrossY = (lightContributionBThenNormalZ * *(float *)(lightRecord + 0x4a7c) - (float)(normalCrossLightYDoubleThenNormalX * lightAttenuationThenDirectionalLightZThenSpecularDot));
            inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor = GH_FMADDS((float)(normalCrossLightYDoubleThenNormalX),(float)((double)directionalCrossY),(float)(-((double)(float)(normalDotLightThenCrossXThenSpecularRThenNormalY * (double)toLightXThenDirectionalCrossX))));
            lightAttenuationThenDirectionalLightZThenSpecularDot = (double)(inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor + inverseWThenDoubleCrossYThenSpecularDotThenSpecularFactor) + lightAttenuationThenDirectionalLightZThenSpecularDot;
          }
          lengthThenSpotDotThenLightDotThenSpecularG = (double)(float)lightAttenuationThenDirectionalLightZThenSpecularDot;
          if ((double)floatZero < lengthThenSpotDotThenLightDotThenSpecularG) {
            lengthThenSpotDotThenLightDotThenSpecularG = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,lengthThenSpotDotThenLightDotThenSpecularG,toLightZDoubleThenShininess,toLightXDouble,normalYDouble,normalXDouble,
                                  normalZDouble,normalCrossLightZDoubleThenDirectionalLightY,normalCrossLightYDoubleThenNormalX,incomingStackWord_fffffea8,incomingStackWord_fffffeb0,
                                  incomingStackWord_fffffeb8,incomingStackWord_fffffec0,incomingStackWord_fffffec8);
            specularSumB = (double)GH_FMADDS((float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)specularSumB));
            specularSumR = (double)GH_FMADDS((float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)specularSumR));
            specularSumG = (double)GH_FMADDS((float)(lengthThenSpotDotThenLightDotThenSpecularG),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)specularSumG));
            glContextForCalls = glContextForCalls;
          }
        }
      }
nextLight:
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
      lightParams2 = lightParams2 + 0x80;
    } while( true );
  }
  goto nextVertex;
storeSpecularSums:
  if (*(short *)(glContext + 0x30a8) == -0x7e06) {
    *(float *)(vertex + 0x50) = (float)(double)specularSumR;
    *(float *)(vertex + 0x54) = (float)(double)specularSumG;
    *(float *)(vertex + 0x58) = (float)(double)specularSumB;
  }
  else {
    colorR = (double)(colorR + specularSumR);
    colorG = (double)(colorG + specularSumG);
    colorB = (double)(colorB + specularSumB);
  }
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
nextVertex:
  vertexIndex = vertexIndex + 1;
  vertex = vertex + 0x100;
  if (iStack00000020 <= vertexIndex) {
    return;
  }
  goto beginVertexLighting;
}

/* _gleVtxLightSpecRGBABack @ 0xd5590 (1640 bytes) */
void _gleVtxLightSpecRGBABack(int glContext,int vertex,int vertexCount,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11)
{
  float doubleCrossY;
  float directionalDoubleCrossZ;
  float specularFactor;
  float inverseW;
  float doubleCrossX;
  float doubleCrossZ;
  undefined4 colorAlpha;
  undefined *vectorNormalize;
  int glContextForCalls;
  int r3AfterCall;
  int r3AfterCall1;
  int r3AfterCall2;
  uint enabledLightMask;
  int vertexIndex;
  float *eyePosition;
  uint lightIndex;
  int lightParams;
  int lightParams2;
  int material;
  int lightProducts;
  int lightRecord;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterCall3;
  float normalZ;
  float lightAttenuation;
  double normalDotLight;
  double directionalLightZ;
  double specularR;
  double lnCrossXCopy;
  double specularDot;
  float normalDotDirection;
  float lightContributionB;
  float floatOne;
  float specularSumB;
  float specularSumG;
  float floatZero;
  float specularSumR;
  float lightContributionG;
  float lightContributionR;
  float toLightYCopy;
  float specularB;
  float colorB;
  float colorG;
  float colorR;
  int iStack00000020;
  double incomingStackWord_fffffea8;
  double incomingStackWord_fffffeb0;
  double incomingStackWord_fffffeb8;
  double incomingStackWord_fffffec0;
  double incomingStackWord_fffffec8;
  float eyeX;
  float eyeY;
  float eyeZ;
  float halfX;
  float halfY;
  float halfZ;
  float toLightX;
  float lnCrossYDir;
  float toLightY;
  float lightDirZ;
  float toLightZ;
  float lnCrossX;
  float lnCrossY;
  float lnCrossZ;
  float crossAdjustedLightX;
  float crossAdjustedLightY;
  float crossAdjustedLightZ;
  uint localViewer;
  
  vertexIndex = 0;
  localViewer = (uint)*(byte *)(glContext + 0x30ad);
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  iStack00000020 = vertexCount;
  if (vertexCount < 1) {
    return;
  }
beginVertexLighting:
  if ((*(byte *)(vertex + 0x7e) & 4) != 0) {
    material = *(int *)(vertex + 0x78);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfb;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,1);
          }
    eyePosition = (float *)(vertex + 0x20);
    if (*(float *)(vertex + 0x2c) != FLOAT_00108e54) {
      inverseW = FLOAT_00108e54 / *(float *)(vertex + 0x2c);
      eyePosition = &eyeX;
      eyeZ = *(float *)(vertex + 0x28) * inverseW;
      eyeX = *(float *)(vertex + 0x20) * inverseW;
      eyeY = *(float *)(vertex + 0x24) * inverseW;
    }
    if (*(char *)(glContext + 0x30ae) != '\0') {
      if ((localViewer == 0) || (*(int *)(glContext + 0x4ddc) == 0)) {
        halfY = 0.0;
        halfZ = 1.0;
        halfX = 0.0;
      }
      else {
        halfX = -*eyePosition;
        halfY = -eyePosition[1];
        halfZ = -eyePosition[2];
        f1AfterCall1 = ((double (*)())(*(code **)PTR__gleVectorNormalize_00112064))(glContext,&halfX,&halfX);
        floatArg1 = f1AfterCall1;
      }
    }
    vectorNormalize = PTR__gleVectorNormalize_00112064;
    floatZero = (double)FLOAT_00108e50;
    colorR = (double)*(float *)(material + 0x1d0);
    lightIndex = 0;
    colorG = (double)*(float *)(material + 0x1d4);
    colorB = (double)*(float *)(material + 0x1d8);
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    floatOne = (double)FLOAT_00108e54;
    lightParams = glContext;
    lightParams2 = glContext;
    lightProducts = material;
    lightRecord = glContext;
    specularSumB = (double)floatZero;
    specularSumG = (double)floatZero;
    specularSumR = (double)floatZero;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeSpecularSums;
      }
      else if (*(char *)(lightRecord + 0x4ad8) == '\0') {
        if (*(char *)(lightRecord + 0x4ad9) == '\0') {
          toLightX = *(float *)(lightRecord + 0x4a70) - *eyePosition;
          toLightY = *(float *)(lightRecord + 0x4a74) - eyePosition[1];
          toLightZ = *(float *)(lightRecord + 0x4a78) - eyePosition[2];
          f1AfterCall2 = ((double (*)())(*(code **)vectorNormalize))(glContext,&toLightX,&toLightX);
          if ((*(char *)(lightRecord + 0x4adb) != '\0') || (f1AfterCall2 < (double)FLOAT_00108e80)) {
            lightAttenuation = (double)*(float *)(lightRecord + 0x4ad4);
            floatArg1 = f1AfterCall2;
          }
          else {
            floatArg1 = (double)(float)((double)floatOne / f1AfterCall2);
            lightAttenuation = (double)(floatOne / GH_FMADDS((float)((double)(float)((double)*(float *)(
                                                  lightParams2 + 0x2878) * floatArg1)),(float)(floatArg1),(float)((double)GH_FMADDS((float)((double)*(float *)(lightParams2 + 0x2874
                                                                                    )),(float)(floatArg1),(float)((double)*(float *)(lightParams2 + 0x2870))))));
          }
        }
        else {
          lightAttenuation = (double)FLOAT_00108e54;
          toLightX = *(float *)(lightRecord + 0x4a7c);
          toLightY = *(float *)(lightRecord + 0x4a80);
          toLightZ = *(float *)(lightRecord + 0x4a84);
        }
        if (*(char *)(lightRecord + 0x4ada) != '\0') {
          floatArg1 = -(double)(toLightZ * *(float *)(lightRecord + 0x4a90) +
                              (toLightX * *(float *)(lightRecord + 0x4a88) +
                              toLightY * *(float *)(lightRecord + 0x4a8c)));
          if (floatArg1 < (double)*(float *)(lightParams2 + 0x286c)) goto nextLight;
          floatArg1 = ((double (*)())_gleLightExponentPow)(glContextForCalls,lightRecord + 0x4a70,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,
                                floatArg6,floatArg7,floatArg8,incomingStackWord_fffffea8,incomingStackWord_fffffeb0,
                                incomingStackWord_fffffeb8,incomingStackWord_fffffec0,incomingStackWord_fffffec8);
          lightAttenuation = (double)(float)((double)lightAttenuation * floatArg1);
          glContextForCalls = glContextForCalls;
        }
        if (*(char *)(glContext + 0x30ae) == '\0') {
          if (localViewer == 0) {
            halfZ = (toLightZ + floatOne);
            halfX = toLightX;
            halfY = toLightY;
          }
          else {
            halfX = -*eyePosition;
            halfY = -eyePosition[1];
            halfZ = -eyePosition[2];
            (**(code **)vectorNormalize)(glContext,&halfX,&halfX);
            halfX = halfX + toLightX;
            halfY = halfY + toLightY;
            halfZ = halfZ + toLightZ;
          }
          f1AfterCall3 = ((double (*)())(*(code **)vectorNormalize))(glContext,&halfX,&halfX);
          floatArg1 = f1AfterCall3;
        }
        if ((double)lightAttenuation != (double)FLOAT_00108e50) {
          floatArg4 = (double)*(float *)(vertex + 0x44);
          toLightYCopy = (double)toLightY;
          floatArg5 = (double)*(float *)(vertex + 0x40);
          floatArg3 = (double)toLightX;
          floatArg6 = (double)*(float *)(vertex + 0x48);
          floatArg2 = (double)toLightZ;
          lightContributionR = (double)*(float *)(lightProducts + 0x50);
          lightContributionG = (double)*(float *)(lightProducts + 0x54);
          lightContributionB = (double)*(float *)(lightProducts + 0x58);
          normalDotLight = (double)GH_FMADDS((float)(floatArg6),(float)(floatArg2),(float)((double)GH_FMADDS((float)(floatArg5),(float)(floatArg3),(float)((double)(float)(floatArg4 * (double)toLightYCopy)))));
          if ((double)FLOAT_00108e50 < -normalDotLight) {
            lightContributionR = -(double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 0x60)),(float)(-((double)lightContributionR)));
            lightContributionG = -(double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 100)),(float)(-((double)lightContributionG)));
            lightContributionB = -(double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 0x68)),(float)(-((double)lightContributionB)));
            if (*(char *)(glContext + 0x30ae) == '\0') {
              specularDot = -(double)GH_FMADDS((float)(floatArg6),(float)((double)halfZ),(float)((double)GH_FMADDS((float)(floatArg5),(float)((double)halfX),(float)((double)(float)(floatArg4 * (double)halfY)))));
            }
            else {
              lnCrossX = GH_FMADDS((float)(floatArg6),(float)((double)toLightYCopy),(float)(-((double)(float)(floatArg4 * floatArg2))));
              lnCrossXCopy = (double)lnCrossX;
              lnCrossZ = GH_FMADDS((float)(floatArg4),(float)(floatArg3),(float)(-((double)(float)(floatArg5 * (double)toLightYCopy))));
              floatArg7 = (double)lnCrossZ;
              lnCrossY = GH_FMADDS((float)(floatArg5),(float)(floatArg2),(float)(-((double)(float)(floatArg6 * floatArg3))));
              floatArg8 = (double)lnCrossY;
              doubleCrossY = GH_FMADDS((float)(floatArg5),(float)(floatArg7),(float)(-((double)(float)(floatArg6 * lnCrossXCopy))));
              doubleCrossX = GH_FMADDS((float)(floatArg6),(float)(floatArg8),(float)(-((double)(float)(floatArg4 * floatArg7))));
              doubleCrossZ = GH_FMADDS((float)(floatArg4),(float)(lnCrossXCopy),(float)(-((double)(float)(floatArg5 * floatArg8))));
              crossAdjustedLightY = ((doubleCrossY + doubleCrossY) + toLightYCopy);
              crossAdjustedLightX = (float)((double)(doubleCrossX + doubleCrossX) + floatArg3);
              crossAdjustedLightZ = (float)((double)(doubleCrossZ + doubleCrossZ) + floatArg2);
              specularDot = (double)(crossAdjustedLightZ * halfZ + (crossAdjustedLightX * halfX + crossAdjustedLightY * halfY));
            }
            if (!((double)floatZero < specularDot)) goto zeroSpecularTerm;
            floatArg2 = (double)*(float *)(material + 0x40);
            specularDot = _pow(specularDot,floatArg2);
            specularFactor = (float)specularDot;
            specularB = (double)(specularFactor * *(float *)(lightProducts + 0x78));
            glContextForCalls = r3AfterCall2;
            floatArg1 = (double)(specularFactor * *(float *)(lightProducts + 0x74));
            specularR = (double)(specularFactor * *(float *)(lightProducts + 0x70));
          }
          else {
zeroSpecularTerm:
            specularB = (double)FLOAT_00108e50;
            floatArg1 = (double)specularB;
            specularR = (double)specularB;
          }
          if ((double)lightAttenuation == (double)floatOne) {
            colorR = (double)(colorR + lightContributionR);
            colorG = (double)(colorG + lightContributionG);
            colorB = (double)(colorB + lightContributionB);
            specularSumR = (double)(float)((double)specularSumR + specularR);
            specularSumG = (double)(float)((double)specularSumG + floatArg1);
            specularSumB = (double)(specularSumB + specularB);
          }
          else {
            specularSumB = (double)(lightAttenuation * specularB + specularSumB);
            colorR = (double)(lightAttenuation * lightContributionR + colorR);
            colorG = (double)(lightAttenuation * lightContributionG + colorG);
            colorB = (double)(lightAttenuation * lightContributionB + colorB);
            specularSumR = (double)GH_FMADDS((float)((double)lightAttenuation),(float)(specularR),(float)((double)specularSumR));
            specularSumG = (double)GH_FMADDS((float)((double)lightAttenuation),(float)(floatArg1),(float)((double)specularSumG));
          }
        }
      }
      else {
        floatArg7 = (double)*(float *)(vertex + 0x44);
        floatArg6 = (double)*(float *)(lightRecord + 0x4a80);
        floatArg8 = (double)*(float *)(vertex + 0x40);
        normalZ = (double)*(float *)(vertex + 0x48);
        directionalLightZ = (double)*(float *)(lightRecord + 0x4a84);
        colorR = (double)(colorR + *(float *)(lightProducts + 0x50));
        normalDotDirection = (double)GH_FMADDS((float)((double)normalZ),(float)(directionalLightZ),(float)((double)GH_FMADDS((float)(floatArg8),(float)((double)*(float *)(lightRecord + 0x4a7c)),(float)((double)(float)(floatArg7 * floatArg6)))));
        colorG = (double)(colorG + *(float *)(lightProducts + 0x54));
        colorB = (double)(colorB + *(float *)(lightProducts + 0x58));
        floatArg1 = -(double)normalDotDirection;
        if ((double)floatZero < floatArg1) {
          colorR = -(double)(normalDotDirection * *(float *)(lightProducts + 0x60) - colorR);
          colorG = -(double)(normalDotDirection * *(float *)(lightProducts + 100) - colorG);
          colorB = -(double)(normalDotDirection * *(float *)(lightProducts + 0x68) - colorB);
          if (*(char *)(glContext + 0x30ae) == '\0') {
            floatArg1 = -(double)(normalZ * *(float *)(lightParams + 0x2888) + GH_FMADDS((float)(floatArg8),(float)((double)*(float *)(lightParams + 0x2880)),(float)((double)(float)(floatArg7 *
                                                                     (double)*(float *)(lightParams + 
                                                  0x2884)))));
          }
          else {
            lightDirZ = *(float *)(lightRecord + 0x4a84);
            toLightX = GH_FMADDS((float)((double)normalZ),(float)(floatArg6),(float)(-((double)(float)(floatArg7 * directionalLightZ))));
            lnCrossYDir = GH_FMADDS((float)(floatArg8),(float)(directionalLightZ),(float)(-((double)(normalZ * *(float *)(lightRecord + 0x4a7c)))));
            directionalDoubleCrossZ = GH_FMADDS((float)(floatArg7),(float)((double)toLightX),(float)(-((double)(float)(floatArg8 * (double)lnCrossYDir))));
            floatArg1 = (double)(float)((double)(directionalDoubleCrossZ + directionalDoubleCrossZ) + directionalLightZ);
          }
          if ((double)floatZero < floatArg1) {
            floatArg1 = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,
                                  floatArg6,floatArg7,floatArg8,incomingStackWord_fffffea8,incomingStackWord_fffffeb0,
                                  incomingStackWord_fffffeb8,incomingStackWord_fffffec0,incomingStackWord_fffffec8);
            colorB = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)colorB));
            colorR = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)colorG));
            glContextForCalls = glContextForCalls;
          }
        }
      }
nextLight:
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
      lightParams2 = lightParams2 + 0x80;
    } while( true );
  }
  goto nextVertex;
storeSpecularSums:
  if (*(short *)(glContext + 0x30a8) == -0x7e06) {
    *(float *)(vertex + 0x50) = (float)(double)specularSumR;
    *(float *)(vertex + 0x54) = (float)(double)specularSumG;
    *(float *)(vertex + 0x58) = (float)(double)specularSumB;
  }
  else {
    colorR = (double)(colorR + specularSumR);
    colorG = (double)(colorG + specularSumG);
    colorB = (double)(colorB + specularSumB);
  }
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
nextVertex:
  vertexIndex = vertexIndex + 1;
  vertex = vertex + 0x100;
  if (iStack00000020 <= vertexIndex) {
    return;
  }
  goto beginVertexLighting;
}

/* _gleVtxLightFastRGBAFront @ 0xd5bf8 (372 bytes) */
void _gleVtxLightFastRGBAFront(int glContext,int vertex,int vertexCount,double unusedFloatArg1)
{
  undefined4 colorAlpha;
  int glContextForCalls;
  int r3AfterCall;
  int vertexIndex;
  uint enabledLightMask;
  uint lightIndex;
  int lightParams;
  int lightProducts;
  int material;
  int lightRecord;
  double diffuseDotThenSpecularDotThenPow;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double floatZero;
  double normalZ;
  float colorB;
  float colorG;
  float colorR;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  double incomingStackWord_ffffff98;
  
  vertexIndex = 0;
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  if (vertexCount < 1) {
returnNoVertices:
    return;
  }
beginVertexLighting:
  if ((*(byte *)(vertex + 0x7e) & 2) != 0) {
    material = *(int *)(vertex + 0x74);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfd;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,0);
    }
    colorR = (double)*(float *)(material + 0x1e8);
    lightProducts = material + 0x50;
    colorG = (double)*(float *)(material + 0x1ec);
    colorB = (double)*(float *)(material + 0x1f0);
    lightIndex = 0;
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    lightParams = glContext + 0x2820;
    lightRecord = glContext + 0x4a70;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeVertexColor;
      }
      else {
        normalZ = (double)*(float *)(vertex + 0x48);
        floatZero = (double)FLOAT_00108e50;
        diffuseDotThenSpecularDotThenPow = (double)GH_FMADDS((float)(normalZ),(float)((double)*(float *)(lightRecord + 0x14)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightRecord + 0xc) +
                                        *(float *)(vertex + 0x44) * *(float *)(lightRecord + 0x10))));
        if (floatZero < diffuseDotThenSpecularDotThenPow) {
          colorG = (double)GH_FMADDS((float)(diffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x14)),(float)((double)colorG));
          colorB = (double)GH_FMADDS((float)(diffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x18)),(float)((double)colorB));
          colorR = (double)GH_FMADDS((float)(diffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x10)),(float)((double)colorR));
          diffuseDotThenSpecularDotThenPow = (double)GH_FMADDS((float)(normalZ),(float)((double)*(float *)(lightParams + 0x68)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightParams + 0x60) +
                                          *(float *)(vertex + 0x44) * *(float *)(lightParams + 100))));
          if (floatZero < diffuseDotThenSpecularDotThenPow) {
            diffuseDotThenSpecularDotThenPow = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,diffuseDotThenSpecularDotThenPow,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,floatZero,
                                normalZ,incomingStackWord_ffffff78,incomingStackWord_ffffff80,incomingStackWord_ffffff88,
                                incomingStackWord_ffffff90,incomingStackWord_ffffff98);
            colorR = (double)GH_FMADDS((float)(diffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x20)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(diffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x24)),(float)((double)colorG));
            colorB = (double)GH_FMADDS((float)(diffuseDotThenSpecularDotThenPow),(float)((double)*(float *)(lightProducts + 0x28)),(float)((double)colorB));
            glContextForCalls = glContextForCalls;
          }
        }
      }
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
    } while( true );
  }
  goto nextVertex;
storeVertexColor:
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
nextVertex:
  vertexIndex = vertexIndex + 1;
  vertex = vertex + 0x100;
  if (vertexCount <= vertexIndex) goto returnNoVertices;
  goto beginVertexLighting;
}

/* _gleVtxLightFastRGBABack @ 0xd5d6c (376 bytes) */
void _gleVtxLightFastRGBABack(int glContext,int vertex,int vertexCount,double unusedFloatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9)
{
  undefined4 colorAlpha;
  int glContextCopy;
  int r3AfterCall;
  int vertexIndex;
  uint enabledLightMask;
  uint lightIndex;
  int lightParams;
  int lightProducts;
  int material;
  int lightRecord;
  double fparam_1_00;
  double zeroThenShineFactor;
  double fparam_8_00;
  float normalDotLight;
  float colorB;
  float colorG;
  float colorR;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  double incomingStackWord_ffffff98;
  
  vertexIndex = 0;
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextCopy = glContext;
  if (vertexCount < 1) {
returnNoVertices:
    return;
  }
beginVertexLighting:
  if ((*(byte *)(vertex + 0x7e) & 4) != 0) {
    material = *(int *)(vertex + 0x78);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfb;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,1);
    }
    colorR = (double)*(float *)(material + 0x1e8);
    lightProducts = material + 0x50;
    colorG = (double)*(float *)(material + 0x1ec);
    colorB = (double)*(float *)(material + 0x1f0);
    lightIndex = 0;
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    lightParams = glContext + 0x2820;
    lightRecord = glContext + 0x4a70;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeVertexColor;
      }
      else {
        fparam_8_00 = (double)*(float *)(vertex + 0x48);
        zeroThenShineFactor = (double)FLOAT_00108e50;
        normalDotLight = (double)GH_FMADDS((float)(fparam_8_00),(float)((double)*(float *)(lightRecord + 0x14)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightRecord + 0xc) +
                                        *(float *)(vertex + 0x44) * *(float *)(lightRecord + 0x10))));
        if (zeroThenShineFactor < -(double)normalDotLight) {
          colorR = -(double)(normalDotLight * *(float *)(lightProducts + 0x10) - colorR);
          colorG = -(double)(normalDotLight * *(float *)(lightProducts + 0x14) - colorG);
          fparam_1_00 = -(double)GH_FMADDS((float)(fparam_8_00),(float)((double)*(float *)(lightParams + 0x68)),(float)((double)(*(float *)(vertex + 0x40) *
                                                 *(float *)(lightParams + 0x60) +
                                                *(float *)(vertex + 0x44) * *(float *)(lightParams + 100)
                                                )));
          colorB = -(double)(normalDotLight * *(float *)(lightProducts + 0x18) - colorB);
          if (zeroThenShineFactor < fparam_1_00) {
            zeroThenShineFactor = ((double (*)())_gleMaterialShinePow)(glContextCopy,material + 0x1e8,fparam_1_00,floatArg2,floatArg3,floatArg4,floatArg5,
                                floatArg6,zeroThenShineFactor,fparam_8_00,incomingStackWord_ffffff78,incomingStackWord_ffffff80,
                                incomingStackWord_ffffff88,incomingStackWord_ffffff90,incomingStackWord_ffffff98);
            colorR = (double)GH_FMADDS((float)(zeroThenShineFactor),(float)((double)*(float *)(lightProducts + 0x20)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(zeroThenShineFactor),(float)((double)*(float *)(lightProducts + 0x24)),(float)((double)colorG));
            colorB = (double)GH_FMADDS((float)(zeroThenShineFactor),(float)((double)*(float *)(lightProducts + 0x28)),(float)((double)colorB));
            glContextCopy = glContextCopy;
          }
        }
      }
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
    } while( true );
  }
  goto nextVertex;
storeVertexColor:
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
nextVertex:
  vertexIndex = vertexIndex + 1;
  vertex = vertex + 0x100;
  if (vertexCount <= vertexIndex) goto returnNoVertices;
  goto beginVertexLighting;
}

/* _gleVtxLightRGBAFrontPtr @ 0xd5ee4 (1192 bytes) */
void _gleVtxLightRGBAFrontPtr(int glContext,int *vertexPtrCursor,int vertexCount,double unusedFloatArg1ThenLightingTerms)
{
  float inverseWThenInverseDistance;
  undefined4 colorAlpha;
  undefined *vectorNormalize;
  int forwardedGlContext;
  int r3AfterCall;
  int r3AfterCall1;
  uint enabledLightMask;
  int vertexIndex;
  float *eyePosition;
  uint lightIndex;
  int lightParams;
  int material;
  int lightParams2;
  int lightProducts;
  int lightRecord;
  int vertex;
  double f1AfterCall;
  double f1AfterCall1;
  double spotFactorThenSpecularPower;
  double floatZero;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  float floatOne;
  float lightContributionG;
  float lightContributionR;
  float lightContributionB;
  float colorB;
  float colorG;
  float colorR;
  float lightAttenuation;
  int vertexCountCopy;
  double incomingStackWord_fffffee8;
  double incomingStackWord_fffffef0;
  double incomingStackWord_fffffef8;
  double incomingStackWord_ffffff00;
  double incomingStackWord_ffffff08;
  float eyePositionX;
  float eyePositionY;
  float eyePositionZ;
  float toLightX;
  float toLightY;
  float toLightZ;
  float halfX;
  float halfY;
  float halfZ;
  uint localViewer;
  float *minLightDistancePtr;
  
  vertexIndex = 0;
  localViewer = (uint)*(byte *)(glContext + 0x30ad);
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  forwardedGlContext = glContext;
  vertexCountCopy = vertexCount;
  if (vertexCount < 1) {
    return;
  }
beginVertexLighting:
  vertex = *vertexPtrCursor;
  vertexPtrCursor = vertexPtrCursor + 1;
  if ((*(byte *)(vertex + 0x7e) & 2) != 0) {
    material = *(int *)(vertex + 0x74);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfd;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,0);
          }
    vectorNormalize = PTR__gleVectorNormalize_00112064;
    eyePosition = (float *)(vertex + 0x20);
    if (*(float *)(vertex + 0x2c) != FLOAT_00108e54) {
      inverseWThenInverseDistance = FLOAT_00108e54 / *(float *)(vertex + 0x2c);
      eyePosition = &eyePositionX;
      eyePositionZ = *(float *)(vertex + 0x28) * inverseWThenInverseDistance;
      eyePositionX = *(float *)(vertex + 0x20) * inverseWThenInverseDistance;
      eyePositionY = *(float *)(vertex + 0x24) * inverseWThenInverseDistance;
    }
    colorR = (double)*(float *)(material + 0x1d0);
    colorG = (double)*(float *)(material + 0x1d4);
    lightIndex = 0;
    colorB = (double)*(float *)(material + 0x1d8);
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    minLightDistancePtr = &FLOAT_00108e80;
    floatOne = (double)FLOAT_00108e54;
    lightParams = glContext;
    lightParams2 = glContext;
    lightProducts = material;
    lightRecord = glContext;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeVertexColor;
      }
      else if (*(char *)(lightRecord + 0x4ad8) == '\0') {
        if (*(char *)(lightRecord + 0x4ad9) == '\0') {
          toLightX = *(float *)(lightRecord + 0x4a70) - *eyePosition;
          toLightY = *(float *)(lightRecord + 0x4a74) - eyePosition[1];
          toLightZ = *(float *)(lightRecord + 0x4a78) - eyePosition[2];
          f1AfterCall1 = ((double (*)())(*(code **)vectorNormalize))(glContext,&toLightX,&toLightX);
          if ((*(char *)(lightRecord + 0x4adb) != '\0') || (f1AfterCall1 < (double)*minLightDistancePtr)) {
            lightAttenuation = (double)*(float *)(lightRecord + 0x4ad4);
          }
          else {
            inverseWThenInverseDistance = (float)((double)floatOne / f1AfterCall1);
            lightAttenuation = (double)(floatOne / (*(float *)(lightParams2 + 0x2878) * inverseWThenInverseDistance * inverseWThenInverseDistance +
                                                      (*(float *)(lightParams2 + 0x2874) * inverseWThenInverseDistance +
                                                      *(float *)(lightParams2 + 0x2870))));
          }
        }
        else {
          lightAttenuation = (double)FLOAT_00108e54;
          toLightX = *(float *)(lightRecord + 0x4a7c);
          toLightY = *(float *)(lightRecord + 0x4a80);
          toLightZ = *(float *)(lightRecord + 0x4a84);
        }
        if (*(char *)(lightRecord + 0x4ada) != '\0') {
          unusedFloatArg1ThenLightingTerms = -(double)(toLightZ * *(float *)(lightRecord + 0x4a90) +
                              (toLightX * *(float *)(lightRecord + 0x4a88) +
                              toLightY * *(float *)(lightRecord + 0x4a8c)));
          if (unusedFloatArg1ThenLightingTerms < (double)*(float *)(lightParams2 + 0x286c)) goto nextLight;
          spotFactorThenSpecularPower = ((double (*)())_gleLightExponentPow)(forwardedGlContext,lightRecord + 0x4a70,unusedFloatArg1ThenLightingTerms,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,
                              incomingFpr8,incomingStackWord_fffffee8,incomingStackWord_fffffef0,incomingStackWord_fffffef8,
                              incomingStackWord_ffffff00,incomingStackWord_ffffff08);
          lightAttenuation = (double)(float)((double)lightAttenuation * spotFactorThenSpecularPower);
        }
        if (localViewer == 0) {
          halfZ = (toLightZ + floatOne);
          halfX = toLightX;
          halfY = toLightY;
        }
        else {
          halfX = -*eyePosition;
          halfY = -eyePosition[1];
          halfZ = -eyePosition[2];
          (**(code **)vectorNormalize)(glContext,&halfX,&halfX);
          halfX = halfX + toLightX;
          halfY = halfY + toLightY;
          halfZ = halfZ + toLightZ;
        }
        f1AfterCall2 = ((double (*)())(*(code **)vectorNormalize))(glContext,&halfX,&halfX);
        floatZero = (double)FLOAT_00108e50;
        unusedFloatArg1ThenLightingTerms = f1AfterCall2;
        if ((double)lightAttenuation != floatZero) {
          incomingFpr8 = (double)*(float *)(vertex + 0x40);
          incomingFpr7 = (double)*(float *)(vertex + 0x48);
          lightContributionR = (double)*(float *)(lightProducts + 0x50);
          lightContributionG = (double)*(float *)(lightProducts + 0x54);
          lightContributionB = (double)*(float *)(lightProducts + 0x58);
          unusedFloatArg1ThenLightingTerms = (double)GH_FMADDS((float)(incomingFpr7),(float)((double)toLightZ),(float)((double)GH_FMADDS((float)(incomingFpr8),(float)((double)toLightX),(float)((double)(*(float *)(vertex + 0x44) * toLightY)))));
          if (floatZero < unusedFloatArg1ThenLightingTerms) {
            lightContributionB = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x68)),(float)((double)lightContributionB));
            lightContributionR = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x60)),(float)((double)lightContributionR));
            lightContributionG = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 100)),(float)((double)lightContributionG));
            unusedFloatArg1ThenLightingTerms = (double)GH_FMADDS((float)(incomingFpr7),(float)((double)halfZ),(float)((double)GH_FMADDS((float)(incomingFpr8),(float)((double)halfX),(float)((double)(*(float *)(vertex + 0x44) * halfY)))));
            if (floatZero < unusedFloatArg1ThenLightingTerms) {
              incomingFpr2 = (double)*(float *)(material + 0x40);
              spotFactorThenSpecularPower = _pow(unusedFloatArg1ThenLightingTerms,incomingFpr2);
              unusedFloatArg1ThenLightingTerms = (double)(float)spotFactorThenSpecularPower;
              lightContributionB = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)lightContributionB));
              lightContributionR = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)lightContributionR));
              lightContributionG = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)lightContributionG));
              forwardedGlContext = r3AfterCall1;
            }
          }
          if ((double)lightAttenuation == (double)floatOne) {
            colorR = (double)(colorR + lightContributionR);
            colorG = (double)(colorG + lightContributionG);
            colorB = (double)(colorB + lightContributionB);
          }
          else {
            colorB = (double)(lightAttenuation * lightContributionB + colorB);
            colorR = (double)(lightAttenuation * lightContributionR + colorR);
            colorG = (double)(lightAttenuation * lightContributionG + colorG);
          }
        }
      }
      else {
        incomingFpr8 = (double)*(float *)(vertex + 0x48);
        incomingFpr7 = (double)FLOAT_00108e50;
        unusedFloatArg1ThenLightingTerms = (double)GH_FMADDS((float)(incomingFpr8),(float)((double)*(float *)(lightRecord + 0x4a84)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightRecord + 0x4a7c) +
                                          *(float *)(vertex + 0x44) * *(float *)(lightRecord + 0x4a80))));
        colorR = (double)(colorR + *(float *)(lightProducts + 0x50));
        colorG = (double)(colorG + *(float *)(lightProducts + 0x54));
        colorB = (double)(colorB + *(float *)(lightProducts + 0x58));
        if (incomingFpr7 < unusedFloatArg1ThenLightingTerms) {
          colorR = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x60)),(float)((double)colorR));
          colorG = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 100)),(float)((double)colorG));
          colorB = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x68)),(float)((double)colorB));
          unusedFloatArg1ThenLightingTerms = (double)GH_FMADDS((float)(incomingFpr8),(float)((double)*(float *)(lightParams + 0x2888)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightParams + 0x2880)
                                            + *(float *)(vertex + 0x44) * *(float *)(lightParams + 0x2884)
                                            )));
          if (incomingFpr7 < unusedFloatArg1ThenLightingTerms) {
            unusedFloatArg1ThenLightingTerms = ((double (*)())_gleMaterialShinePow)(forwardedGlContext,material + 0x1e8,unusedFloatArg1ThenLightingTerms,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,
                                  incomingFpr8,incomingStackWord_fffffee8,incomingStackWord_fffffef0,incomingStackWord_fffffef8,
                                  incomingStackWord_ffffff00,incomingStackWord_ffffff08);
            colorB = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)colorB));
            colorR = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(unusedFloatArg1ThenLightingTerms),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)colorG));
            forwardedGlContext = forwardedGlContext;
          }
        }
      }
nextLight:
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
      lightParams2 = lightParams2 + 0x80;
    } while( true );
  }
  goto nextVertex;
storeVertexColor:
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
nextVertex:
  vertexIndex = vertexIndex + 1;
  if (vertexCountCopy <= vertexIndex) {
    return;
  }
  goto beginVertexLighting;
}

/* _gleVtxLightRGBABackPtr @ 0xd638c (1200 bytes) */
void _gleVtxLightRGBABackPtr(int glContext,int *vertexPtrCursor,int vertexCount,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8,double unusedFloatArg9)
{
  float invW;
  float inverseDistance;
  undefined4 colorAlpha;
  undefined *vectorNormalize;
  int glContextForCalls;
  int r3AfterCall;
  int r3AfterCall1;
  uint enabledLightMask;
  int vertexIndex;
  float *eyePosition;
  uint lightIndex;
  int lightParams;
  int material;
  int lightParams2;
  int lightProducts;
  int lightRecord;
  int vertex;
  double f1AfterCall;
  double f1AfterCall1;
  double spotFactor;
  double specularPow;
  double normalDotLight;
  double f1AfterCall2;
  float normalDotDirection;
  float lightAttenuation;
  float floatOne;
  float lightContributionG;
  float lightContributionR;
  float lightContributionB;
  float colorB;
  float colorG;
  float colorR;
  int iStack00000020;
  double incomingStackWord_fffffee8;
  double incomingStackWord_fffffef0;
  double incomingStackWord_fffffef8;
  double incomingStackWord_ffffff00;
  double incomingStackWord_ffffff08;
  float eyeX;
  float eyeY;
  float eyeZ;
  float toLightX;
  float toLightY;
  float toLightZ;
  float halfX;
  float halfY;
  float halfZ;
  uint localViewer;
  float *distanceThresholdPtr;
  
  vertexIndex = 0;
  localViewer = (uint)*(byte *)(glContext + 0x30ad);
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  iStack00000020 = vertexCount;
  if (vertexCount < 1) {
    return;
  }
beginVertexLighting:
  vertex = *vertexPtrCursor;
  vertexPtrCursor = vertexPtrCursor + 1;
  if ((*(byte *)(vertex + 0x7e) & 4) != 0) {
    material = *(int *)(vertex + 0x78);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfb;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,1);
          }
    vectorNormalize = PTR__gleVectorNormalize_00112064;
    eyePosition = (float *)(vertex + 0x20);
    if (*(float *)(vertex + 0x2c) != FLOAT_00108e54) {
      invW = FLOAT_00108e54 / *(float *)(vertex + 0x2c);
      eyePosition = &eyeX;
      eyeZ = *(float *)(vertex + 0x28) * invW;
      eyeX = *(float *)(vertex + 0x20) * invW;
      eyeY = *(float *)(vertex + 0x24) * invW;
    }
    colorR = (double)*(float *)(material + 0x1d0);
    colorG = (double)*(float *)(material + 0x1d4);
    lightIndex = 0;
    colorB = (double)*(float *)(material + 0x1d8);
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    distanceThresholdPtr = &FLOAT_00108e80;
    floatOne = (double)FLOAT_00108e54;
    lightParams = glContext;
    lightParams2 = glContext;
    lightProducts = material;
    lightRecord = glContext;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeVertexColor;
      }
      else if (*(char *)(lightRecord + 0x4ad8) == '\0') {
        if (*(char *)(lightRecord + 0x4ad9) == '\0') {
          toLightX = *(float *)(lightRecord + 0x4a70) - *eyePosition;
          toLightY = *(float *)(lightRecord + 0x4a74) - eyePosition[1];
          toLightZ = *(float *)(lightRecord + 0x4a78) - eyePosition[2];
          f1AfterCall1 = ((double (*)())(*(code **)vectorNormalize))(glContext,&toLightX,&toLightX);
          if ((*(char *)(lightRecord + 0x4adb) != '\0') || (f1AfterCall1 < (double)*distanceThresholdPtr)) {
            lightAttenuation = (double)*(float *)(lightRecord + 0x4ad4);
          }
          else {
            inverseDistance = (float)((double)floatOne / f1AfterCall1);
            lightAttenuation = (double)(floatOne / (*(float *)(lightParams2 + 0x2878) * inverseDistance * inverseDistance +
                                                      (*(float *)(lightParams2 + 0x2874) * inverseDistance +
                                                      *(float *)(lightParams2 + 0x2870))));
          }
        }
        else {
          lightAttenuation = (double)FLOAT_00108e54;
          toLightX = *(float *)(lightRecord + 0x4a7c);
          toLightY = *(float *)(lightRecord + 0x4a80);
          toLightZ = *(float *)(lightRecord + 0x4a84);
        }
        if (*(char *)(lightRecord + 0x4ada) != '\0') {
          floatArg1 = -(double)(toLightZ * *(float *)(lightRecord + 0x4a90) +
                              (toLightX * *(float *)(lightRecord + 0x4a88) +
                              toLightY * *(float *)(lightRecord + 0x4a8c)));
          if (floatArg1 < (double)*(float *)(lightParams2 + 0x286c)) goto nextLight;
          spotFactor = ((double (*)())_gleLightExponentPow)(glContextForCalls,lightRecord + 0x4a70,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,
                              floatArg6,floatArg7,floatArg8,incomingStackWord_fffffee8,incomingStackWord_fffffef0,
                              incomingStackWord_fffffef8,incomingStackWord_ffffff00,incomingStackWord_ffffff08);
          lightAttenuation = (double)(float)((double)lightAttenuation * spotFactor);
        }
        if (localViewer == 0) {
          halfZ = (toLightZ + floatOne);
          halfX = toLightX;
          halfY = toLightY;
        }
        else {
          halfX = -*eyePosition;
          halfY = -eyePosition[1];
          halfZ = -eyePosition[2];
          (**(code **)vectorNormalize)(glContext,&halfX,&halfX);
          halfX = halfX + toLightX;
          halfY = halfY + toLightY;
          halfZ = halfZ + toLightZ;
        }
        f1AfterCall2 = ((double (*)())(*(code **)vectorNormalize))(glContext,&halfX,&halfX);
        floatArg8 = (double)FLOAT_00108e50;
        floatArg1 = f1AfterCall2;
        if ((double)lightAttenuation != floatArg8) {
          floatArg7 = (double)*(float *)(vertex + 0x48);
          lightContributionR = (double)*(float *)(lightProducts + 0x50);
          lightContributionG = (double)*(float *)(lightProducts + 0x54);
          lightContributionB = (double)*(float *)(lightProducts + 0x58);
          normalDotLight = (double)GH_FMADDS((float)(floatArg7),(float)((double)toLightZ),(float)((double)(*(float *)(vertex + 0x40) * toLightX +
                                          *(float *)(vertex + 0x44) * toLightY)));
          floatArg1 = -normalDotLight;
          if (floatArg8 < floatArg1) {
            lightContributionR = -(double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 0x60)),(float)(-((double)lightContributionR)));
            lightContributionB = -(double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 0x68)),(float)(-((double)lightContributionB)));
            floatArg1 = -(double)GH_FMADDS((float)(floatArg7),(float)((double)halfZ),(float)((double)(*(float *)(vertex + 0x40) * halfX +
                                               *(float *)(vertex + 0x44) * halfY)));
            lightContributionG = -(double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 100)),(float)(-((double)lightContributionG)));
            if (floatArg8 < floatArg1) {
              floatArg2 = (double)*(float *)(material + 0x40);
              specularPow = _pow(floatArg1,floatArg2);
              floatArg1 = (double)(float)specularPow;
              lightContributionB = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)lightContributionB));
              lightContributionR = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)lightContributionR));
              lightContributionG = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)lightContributionG));
              glContextForCalls = r3AfterCall1;
            }
          }
          if ((double)lightAttenuation == (double)floatOne) {
            colorR = (double)(colorR + lightContributionR);
            colorG = (double)(colorG + lightContributionG);
            colorB = (double)(colorB + lightContributionB);
          }
          else {
            colorB = (double)(lightAttenuation * lightContributionB + colorB);
            colorR = (double)(lightAttenuation * lightContributionR + colorR);
            colorG = (double)(lightAttenuation * lightContributionG + colorG);
          }
        }
      }
      else {
        floatArg8 = (double)*(float *)(vertex + 0x48);
        floatArg7 = (double)FLOAT_00108e50;
        normalDotDirection = (double)GH_FMADDS((float)(floatArg8),(float)((double)*(float *)(lightRecord + 0x4a84)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightRecord + 0x4a7c) +
                                        *(float *)(vertex + 0x44) * *(float *)(lightRecord + 0x4a80))));
        colorR = (double)(colorR + *(float *)(lightProducts + 0x50));
        colorG = (double)(colorG + *(float *)(lightProducts + 0x54));
        floatArg1 = -(double)normalDotDirection;
        colorB = (double)(colorB + *(float *)(lightProducts + 0x58));
        if (floatArg7 < floatArg1) {
          colorR = -(double)(normalDotDirection * *(float *)(lightProducts + 0x60) - colorR);
          colorG = -(double)(normalDotDirection * *(float *)(lightProducts + 100) - colorG);
          floatArg1 = -(double)GH_FMADDS((float)(floatArg8),(float)((double)*(float *)(lightParams + 0x2888)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightParams + 0x2880)
                                             + *(float *)(vertex + 0x44) *
                                               *(float *)(lightParams + 0x2884))));
          colorB = -(double)(normalDotDirection * *(float *)(lightProducts + 0x68) - colorB);
          if (floatArg7 < floatArg1) {
            floatArg1 = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,
                                  floatArg6,floatArg7,floatArg8,incomingStackWord_fffffee8,incomingStackWord_fffffef0,
                                  incomingStackWord_fffffef8,incomingStackWord_ffffff00,incomingStackWord_ffffff08);
            colorB = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)colorB));
            colorR = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)colorG));
            glContextForCalls = glContextForCalls;
          }
        }
      }
nextLight:
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
      lightParams2 = lightParams2 + 0x80;
    } while( true );
  }
  goto nextVertex;
storeVertexColor:
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
nextVertex:
  vertexIndex = vertexIndex + 1;
  if (iStack00000020 <= vertexIndex) {
    return;
  }
  goto beginVertexLighting;
}

/* _gleVtxLightSpecRGBAFrontPtr @ 0xd683c (1680 bytes) */
void _gleVtxLightSpecRGBAFrontPtr(int glContext,int vertexArray,int vertexCount,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  float invW;
  float specularFactor;
  float doubleCrossZ;
  float doubleCrossY;
  float doubleCrossX;
  float specularDot;
  undefined4 colorAlpha;
  undefined *vectorNormalize;
  int glContextForCalls;
  int r3AfterCall;
  int r3AfterCall1;
  int r3AfterCall2;
  uint enabledLightMask;
  int vertexIndex;
  float *eyePosition;
  uint lightIndex;
  int lightParams;
  int lightParams2;
  int material;
  int lightProducts;
  int lightRecord;
  int vertex;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterCall3;
  double normalDotLight;
  double specularR;
  double specularPow;
  double normalCrossLightYCopy;
  double directionalLightZThenSpecularDot;
  double lightAttenuation;
  float normalZ;
  float specularB;
  float normalCrossLightZCopy;
  float normalY;
  float floatOne;
  float specularSumB;
  float specularSumG;
  float floatZero;
  float specularSumR;
  float lightContributionB;
  float lightContributionG;
  float lightContributionR;
  float colorB;
  float colorG;
  float colorR;
  int iStack0000001c;
  double incomingStackWord_fffffea8;
  double incomingStackWord_fffffeb0;
  double incomingStackWord_fffffeb8;
  double incomingStackWord_fffffec0;
  double incomingStackWord_fffffec8;
  float eyeX;
  float eyeY;
  float eyeZ;
  float halfX;
  float halfY;
  float halfZ;
  float toLightXThenDirectionalCrossX;
  float directionalCrossY;
  float toLightY;
  float directionalLightDirZ;
  float toLightZ;
  float normalCrossLightX;
  float normalCrossLightY;
  float normalCrossLightZ;
  float crossAdjustedLightX;
  float crossAdjustedLightY;
  float crossAdjustedLightZ;
  uint localViewer;
  float *distanceThresholdPtr;
  
  vertexIndex = 0;
  localViewer = (uint)*(byte *)(glContext + 0x30ad);
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  iStack0000001c = vertexArray;
  if (vertexCount < 1) {
    return;
  }
beginVertexLighting:
  vertex = *(int *)(iStack0000001c + vertexIndex * 4);
  if ((*(byte *)(vertex + 0x7e) & 2) != 0) {
    material = *(int *)(vertex + 0x74);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfd;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,0);
          }
    eyePosition = (float *)(vertex + 0x20);
    if (*(float *)(vertex + 0x2c) != FLOAT_00108e54) {
      invW = FLOAT_00108e54 / *(float *)(vertex + 0x2c);
      eyePosition = &eyeX;
      eyeZ = *(float *)(vertex + 0x28) * invW;
      eyeX = *(float *)(vertex + 0x20) * invW;
      eyeY = *(float *)(vertex + 0x24) * invW;
    }
    if (*(char *)(glContext + 0x30ae) != '\0') {
      if ((localViewer == 0) || (*(int *)(glContext + 0x4ddc) == 0)) {
        halfY = 0.0;
        halfZ = 1.0;
        halfX = 0.0;
      }
      else {
        halfX = -*eyePosition;
        halfY = -eyePosition[1];
        halfZ = -eyePosition[2];
        f1AfterCall1 = ((double (*)())(*(code **)PTR__gleVectorNormalize_00112064))(glContext,&halfX,&halfX);
        floatArg1 = f1AfterCall1;
      }
    }
    vectorNormalize = PTR__gleVectorNormalize_00112064;
    floatZero = (double)FLOAT_00108e50;
    colorR = (double)*(float *)(material + 0x1d0);
    lightIndex = 0;
    colorG = (double)*(float *)(material + 0x1d4);
    colorB = (double)*(float *)(material + 0x1d8);
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    distanceThresholdPtr = &FLOAT_00108e80;
    floatOne = (double)FLOAT_00108e54;
    lightParams = glContext;
    lightParams2 = glContext;
    lightProducts = material;
    lightRecord = glContext;
    specularSumB = (double)floatZero;
    specularSumG = (double)floatZero;
    specularSumR = (double)floatZero;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeSpecularSums;
      }
      else if (*(char *)(lightRecord + 0x4ad8) == '\0') {
        if (*(char *)(lightRecord + 0x4ad9) == '\0') {
          toLightXThenDirectionalCrossX = *(float *)(lightRecord + 0x4a70) - *eyePosition;
          toLightY = *(float *)(lightRecord + 0x4a74) - eyePosition[1];
          toLightZ = *(float *)(lightRecord + 0x4a78) - eyePosition[2];
          f1AfterCall2 = ((double (*)())(*(code **)vectorNormalize))(glContext,&toLightXThenDirectionalCrossX,&toLightXThenDirectionalCrossX);
          if ((*(char *)(lightRecord + 0x4adb) != '\0') || (f1AfterCall2 < (double)*distanceThresholdPtr)) {
            lightAttenuation = (double)*(float *)(lightRecord + 0x4ad4);
            floatArg1 = f1AfterCall2;
          }
          else {
            floatArg1 = (double)(float)((double)floatOne / f1AfterCall2);
            lightAttenuation = (double)(floatOne / GH_FMADDS((float)((double)(float)((double)*(float *)(
                                                  lightParams2 + 0x2878) * floatArg1)),(float)(floatArg1),(float)((double)GH_FMADDS((float)((double)*(float *)(lightParams2 + 0x2874
                                                                                    )),(float)(floatArg1),(float)((double)*(float *)(lightParams2 + 0x2870))))));
          }
        }
        else {
          lightAttenuation = (double)FLOAT_00108e54;
          toLightXThenDirectionalCrossX = *(float *)(lightRecord + 0x4a7c);
          toLightY = *(float *)(lightRecord + 0x4a80);
          toLightZ = *(float *)(lightRecord + 0x4a84);
        }
        if (*(char *)(lightRecord + 0x4ada) != '\0') {
          floatArg1 = -(double)(toLightZ * *(float *)(lightRecord + 0x4a90) +
                              (toLightXThenDirectionalCrossX * *(float *)(lightRecord + 0x4a88) +
                              toLightY * *(float *)(lightRecord + 0x4a8c)));
          if (floatArg1 < (double)*(float *)(lightParams2 + 0x286c)) goto nextLight;
          floatArg1 = ((double (*)())_gleLightExponentPow)(glContextForCalls,lightRecord + 0x4a70,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,
                                floatArg6,floatArg7,floatArg8,incomingStackWord_fffffea8,incomingStackWord_fffffeb0,
                                incomingStackWord_fffffeb8,incomingStackWord_fffffec0,incomingStackWord_fffffec8);
          lightAttenuation = (double)(float)(lightAttenuation * floatArg1);
          glContextForCalls = glContextForCalls;
        }
        if (*(char *)(glContext + 0x30ae) == '\0') {
          if (localViewer == 0) {
            halfZ = (toLightZ + floatOne);
            halfX = toLightXThenDirectionalCrossX;
            halfY = toLightY;
          }
          else {
            halfX = -*eyePosition;
            halfY = -eyePosition[1];
            halfZ = -eyePosition[2];
            (**(code **)vectorNormalize)(glContext,&halfX,&halfX);
            halfX = halfX + toLightXThenDirectionalCrossX;
            halfY = halfY + toLightY;
            halfZ = halfZ + toLightZ;
          }
          f1AfterCall3 = ((double (*)())(*(code **)vectorNormalize))(glContext,&halfX,&halfX);
          floatArg1 = f1AfterCall3;
        }
        if (lightAttenuation != (double)FLOAT_00108e50) {
          normalY = (double)*(float *)(vertex + 0x44);
          floatArg6 = (double)toLightY;
          floatArg7 = (double)toLightXThenDirectionalCrossX;
          normalZ = (double)*(float *)(vertex + 0x48);
          floatArg5 = (double)toLightZ;
          lightContributionR = (double)*(float *)(lightProducts + 0x50);
          lightContributionG = (double)*(float *)(lightProducts + 0x54);
          lightContributionB = (double)*(float *)(lightProducts + 0x58);
          normalDotLight = (double)GH_FMADDS((float)((double)normalZ),(float)(floatArg5),(float)((double)GH_FMADDS((float)((double)*(float *)(vertex + 0x40)),(float)(floatArg7),(float)((double)(float)((double)normalY * floatArg6)))));
          if ((double)FLOAT_00108e50 < normalDotLight) {
            lightContributionR = (double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 0x60)),(float)((double)lightContributionR));
            lightContributionG = (double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 100)),(float)((double)lightContributionG));
            lightContributionB = (double)GH_FMADDS((float)(normalDotLight),(float)((double)*(float *)(lightProducts + 0x68)),(float)((double)lightContributionB));
            if (*(char *)(glContext + 0x30ae) == '\0') {
              specularDot = (normalZ * halfZ + (*(float *)(vertex + 0x40) * halfX + (normalY * halfY)));
            }
            else {
              normalCrossLightX = GH_FMADDS((float)((double)normalY),(float)(floatArg5),(float)(-((double)(float)((double)normalZ * floatArg6))));
              floatArg8 = (double)normalCrossLightX;
              normalCrossLightY = GH_FMADDS((float)((double)normalZ),(float)(floatArg7),(float)(-((double)(float)((double)*(float *)(vertex + 0x40) * floatArg5))));
              normalCrossLightYCopy = (double)normalCrossLightY;
              normalCrossLightZ = GH_FMADDS((float)((double)*(float *)(vertex + 0x40)),(float)(floatArg6),(float)(-((double)(float)((double)*(float *)(vertex + 0x44) * floatArg7))));
              normalCrossLightZCopy = (double)normalCrossLightZ;
              doubleCrossX = (*(float *)(vertex + 0x44) * normalCrossLightZCopy - (float)((double)*(float *)(vertex + 0x48) * normalCrossLightYCopy));
              crossAdjustedLightX = (float)((double)(doubleCrossX + doubleCrossX) + floatArg7);
              doubleCrossY = GH_FMADDS((float)((double)*(float *)(vertex + 0x48)),(float)(floatArg8),(float)(-((double)(*(float *)(vertex + 0x40) * normalCrossLightZCopy))));
              crossAdjustedLightY = (float)((double)(doubleCrossY + doubleCrossY) + floatArg6);
              doubleCrossZ = GH_FMADDS((float)((double)*(float *)(vertex + 0x40)),(float)(normalCrossLightYCopy),(float)(-((double)(float)((double)*(float *)(vertex + 0x44) * floatArg8))));
              crossAdjustedLightZ = (float)((double)(doubleCrossZ + doubleCrossZ) + floatArg5);
              specularDot = crossAdjustedLightZ * halfZ + (crossAdjustedLightX * halfX + crossAdjustedLightY * halfY);
            }
            if (!((double)floatZero < (double)specularDot)) goto zeroSpecularTerm;
            floatArg2 = (double)*(float *)(material + 0x40);
            specularPow = _pow((double)specularDot,floatArg2);
            specularFactor = (float)specularPow;
            specularB = (double)(specularFactor * *(float *)(lightProducts + 0x78));
            glContextForCalls = r3AfterCall2;
            floatArg1 = (double)(specularFactor * *(float *)(lightProducts + 0x74));
            specularR = (double)(specularFactor * *(float *)(lightProducts + 0x70));
          }
          else {
zeroSpecularTerm:
            specularB = (double)FLOAT_00108e50;
            floatArg1 = (double)specularB;
            specularR = (double)specularB;
          }
          if (lightAttenuation == (double)floatOne) {
            colorR = (double)(colorR + lightContributionR);
            colorG = (double)(colorG + lightContributionG);
            colorB = (double)(colorB + lightContributionB);
            specularSumR = (double)(float)((double)specularSumR + specularR);
            specularSumG = (double)(float)((double)specularSumG + floatArg1);
            specularSumB = (double)(specularSumB + specularB);
          }
          else {
            specularSumB = (double)GH_FMADDS((float)(lightAttenuation),(float)((double)specularB),(float)((double)specularSumB));
            colorR = (double)GH_FMADDS((float)(lightAttenuation),(float)((double)lightContributionR),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(lightAttenuation),(float)((double)lightContributionG),(float)((double)colorG));
            colorB = (double)GH_FMADDS((float)(lightAttenuation),(float)((double)lightContributionB),(float)((double)colorB));
            specularSumR = (double)GH_FMADDS((float)(lightAttenuation),(float)(specularR),(float)((double)specularSumR));
            specularSumG = (double)GH_FMADDS((float)(lightAttenuation),(float)(floatArg1),(float)((double)specularSumG));
          }
        }
      }
      else {
        floatArg8 = (double)*(float *)(vertex + 0x44);
        floatArg7 = (double)*(float *)(lightRecord + 0x4a80);
        directionalLightZThenSpecularDot = (double)*(float *)(lightRecord + 0x4a84);
        colorR = (double)(colorR + *(float *)(lightProducts + 0x50));
        floatArg1 = (double)GH_FMADDS((float)((double)*(float *)(vertex + 0x48)),(float)(directionalLightZThenSpecularDot),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightRecord + 0x4a7c) +
                                          (float)(floatArg8 * floatArg7))));
        colorG = (double)(colorG + *(float *)(lightProducts + 0x54));
        colorB = (double)(colorB + *(float *)(lightProducts + 0x58));
        if ((double)floatZero < floatArg1) {
          colorR = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x60)),(float)((double)colorR));
          colorG = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 100)),(float)((double)colorG));
          colorB = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x68)),(float)((double)colorB));
          if (*(char *)(glContext + 0x30ae) == '\0') {
            directionalLightZThenSpecularDot = (double)GH_FMADDS(*(float *)(vertex + 0x48),*(float *)(lightParams + 0x2888),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightParams + 0x2880) +
                             (float)(floatArg8 * (double)*(float *)(lightParams + 0x2884)))));
          }
          else {
            directionalLightDirZ = *(float *)(lightRecord + 0x4a84);
            toLightXThenDirectionalCrossX = GH_FMADDS((float)(floatArg8),(float)(directionalLightZThenSpecularDot),(float)(-((double)(float)((double)*(float *)(vertex + 0x48) * floatArg7))));
            directionalCrossY = (*(float *)(vertex + 0x48) * *(float *)(lightRecord + 0x4a7c) - (float)((double)*(float *)(vertex + 0x40) * directionalLightZThenSpecularDot));
            doubleCrossZ = (*(float *)(vertex + 0x40) * directionalCrossY - (*(float *)(vertex + 0x44) * toLightXThenDirectionalCrossX));
            directionalLightZThenSpecularDot = (double)(doubleCrossZ + doubleCrossZ) + directionalLightZThenSpecularDot;
          }
          floatArg1 = (double)(float)directionalLightZThenSpecularDot;
          if ((double)floatZero < floatArg1) {
            floatArg1 = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,
                                  floatArg6,floatArg7,floatArg8,incomingStackWord_fffffea8,incomingStackWord_fffffeb0,
                                  incomingStackWord_fffffeb8,incomingStackWord_fffffec0,incomingStackWord_fffffec8);
            colorB = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)colorB));
            colorR = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)colorG));
            glContextForCalls = glContextForCalls;
          }
        }
      }
nextLight:
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
      lightParams2 = lightParams2 + 0x80;
    } while( true );
  }
  goto nextVertex;
storeSpecularSums:
  if (*(short *)(glContext + 0x30a8) == -0x7e06) {
    *(float *)(vertex + 0x50) = (float)(double)specularSumR;
    *(float *)(vertex + 0x54) = (float)(double)specularSumG;
    *(float *)(vertex + 0x58) = (float)(double)specularSumB;
  }
  else {
    colorR = (double)(colorR + specularSumR);
    colorG = (double)(colorG + specularSumG);
    colorB = (double)(colorB + specularSumB);
  }
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
nextVertex:
  vertexIndex = vertexIndex + 1;
  if (vertexCount <= vertexIndex) {
    return;
  }
  goto beginVertexLighting;
}

/* _gleVtxLightSpecRGBABackPtr @ 0xd6ecc (1688 bytes) */
void _gleVtxLightSpecRGBABackPtr(int glContext,int vertexArray,int vertexCount,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8,double unusedFloatArg9,double unusedFloatArg10)
{
  float invW;
  float specularFactor;
  float doubleCrossZ;
  float doubleCrossX;
  float doubleCrossY;
  undefined4 colorAlpha;
  undefined *vectorNormalize;
  int glContextForCalls;
  int r3AfterCall;
  int r3AfterCall1;
  int r3AfterCall2;
  uint enabledLightMask;
  int vertexIndex;
  float *eyePosition;
  uint lightIndex;
  int lightParams;
  int lightParams2;
  int material;
  int lightProducts;
  int lightRecord;
  int vertex;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterCall3;
  float directionalLightZ;
  float lightAttenuation;
  double normalYThenSpecularDotThenPow;
  double normalDotDirection;
  double specularR;
  double lnCrossZCopy;
  float lnCrossYCopy;
  float normalDotLight;
  float normalY;
  float specularB;
  float lnCrossXCopy;
  float floatOne;
  float specularSumB;
  float specularSumG;
  float floatZero;
  float specularSumR;
  float lightContributionB;
  float lightContributionG;
  float lightContributionR;
  float colorB;
  float colorG;
  float colorR;
  int iStack0000001c;
  int iStack00000020;
  double incomingStackWord_fffffea8;
  double incomingStackWord_fffffeb0;
  double incomingStackWord_fffffeb8;
  double incomingStackWord_fffffec0;
  double incomingStackWord_fffffec8;
  float eyeX;
  float eyeY;
  float eyeZ;
  float halfX;
  float halfY;
  float halfZ;
  float toLightXThenDirectionalCrossX;
  float directionalCrossY;
  float toLightY;
  float directionalLightZCopy;
  float toLightZ;
  float lnCrossX;
  float lnCrossY;
  float lnCrossZ;
  float crossAdjustedLightX;
  float crossAdjustedLightY;
  float crossAdjustedLightZ;
  uint localViewer;
  
  vertexIndex = 0;
  localViewer = (uint)*(byte *)(glContext + 0x30ad);
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  iStack0000001c = vertexArray;
  iStack00000020 = vertexCount;
  if (vertexCount < 1) {
    return;
  }
beginVertexLighting:
  vertex = *(int *)(iStack0000001c + vertexIndex * 4);
  if ((*(byte *)(vertex + 0x7e) & 4) != 0) {
    material = *(int *)(vertex + 0x78);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfb;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,1);
          }
    eyePosition = (float *)(vertex + 0x20);
    if (*(float *)(vertex + 0x2c) != FLOAT_00108e54) {
      invW = FLOAT_00108e54 / *(float *)(vertex + 0x2c);
      eyePosition = &eyeX;
      eyeZ = *(float *)(vertex + 0x28) * invW;
      eyeX = *(float *)(vertex + 0x20) * invW;
      eyeY = *(float *)(vertex + 0x24) * invW;
    }
    if (*(char *)(glContext + 0x30ae) != '\0') {
      if ((localViewer == 0) || (*(int *)(glContext + 0x4ddc) == 0)) {
        halfY = 0.0;
        halfZ = 1.0;
        halfX = 0.0;
      }
      else {
        halfX = -*eyePosition;
        halfY = -eyePosition[1];
        halfZ = -eyePosition[2];
        f1AfterCall1 = ((double (*)())(*(code **)PTR__gleVectorNormalize_00112064))(glContext,&halfX,&halfX);
        floatArg1 = f1AfterCall1;
      }
    }
    vectorNormalize = PTR__gleVectorNormalize_00112064;
    floatZero = (double)FLOAT_00108e50;
    colorR = (double)*(float *)(material + 0x1d0);
    lightIndex = 0;
    colorG = (double)*(float *)(material + 0x1d4);
    colorB = (double)*(float *)(material + 0x1d8);
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    floatOne = (double)FLOAT_00108e54;
    lightParams = glContext;
    lightParams2 = glContext;
    lightProducts = material;
    lightRecord = glContext;
    specularSumB = (double)floatZero;
    specularSumG = (double)floatZero;
    specularSumR = (double)floatZero;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeSpecularSums;
      }
      else if (*(char *)(lightRecord + 0x4ad8) == '\0') {
        if (*(char *)(lightRecord + 0x4ad9) == '\0') {
          toLightXThenDirectionalCrossX = *(float *)(lightRecord + 0x4a70) - *eyePosition;
          toLightY = *(float *)(lightRecord + 0x4a74) - eyePosition[1];
          toLightZ = *(float *)(lightRecord + 0x4a78) - eyePosition[2];
          f1AfterCall2 = ((double (*)())(*(code **)vectorNormalize))(glContext,&toLightXThenDirectionalCrossX,&toLightXThenDirectionalCrossX);
          if ((*(char *)(lightRecord + 0x4adb) != '\0') || (f1AfterCall2 < (double)FLOAT_00108e80)) {
            lightAttenuation = (double)*(float *)(lightRecord + 0x4ad4);
            floatArg1 = f1AfterCall2;
          }
          else {
            floatArg1 = (double)(float)((double)floatOne / f1AfterCall2);
            lightAttenuation = (double)(floatOne / GH_FMADDS((float)((double)(float)((double)*(float *)(
                                                  lightParams2 + 0x2878) * floatArg1)),(float)(floatArg1),(float)((double)GH_FMADDS((float)((double)*(float *)(lightParams2 + 0x2874
                                                                                    )),(float)(floatArg1),(float)((double)*(float *)(lightParams2 + 0x2870))))));
          }
        }
        else {
          lightAttenuation = (double)FLOAT_00108e54;
          toLightXThenDirectionalCrossX = *(float *)(lightRecord + 0x4a7c);
          toLightY = *(float *)(lightRecord + 0x4a80);
          toLightZ = *(float *)(lightRecord + 0x4a84);
        }
        if (*(char *)(lightRecord + 0x4ada) != '\0') {
          floatArg1 = -(double)(toLightZ * *(float *)(lightRecord + 0x4a90) +
                              (toLightXThenDirectionalCrossX * *(float *)(lightRecord + 0x4a88) +
                              toLightY * *(float *)(lightRecord + 0x4a8c)));
          if (floatArg1 < (double)*(float *)(lightParams2 + 0x286c)) goto nextLight;
          floatArg1 = ((double (*)())_gleLightExponentPow)(glContextForCalls,lightRecord + 0x4a70,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,
                                floatArg6,floatArg7,floatArg8,incomingStackWord_fffffea8,incomingStackWord_fffffeb0,
                                incomingStackWord_fffffeb8,incomingStackWord_fffffec0,incomingStackWord_fffffec8);
          lightAttenuation = (double)(float)((double)lightAttenuation * floatArg1);
          glContextForCalls = glContextForCalls;
        }
        if (*(char *)(glContext + 0x30ae) == '\0') {
          if (localViewer == 0) {
            halfZ = (toLightZ + floatOne);
            halfX = toLightXThenDirectionalCrossX;
            halfY = toLightY;
          }
          else {
            halfX = -*eyePosition;
            halfY = -eyePosition[1];
            halfZ = -eyePosition[2];
            (**(code **)vectorNormalize)(glContext,&halfX,&halfX);
            halfX = halfX + toLightXThenDirectionalCrossX;
            halfY = halfY + toLightY;
            halfZ = halfZ + toLightZ;
          }
          f1AfterCall3 = ((double (*)())(*(code **)vectorNormalize))(glContext,&halfX,&halfX);
          floatArg1 = f1AfterCall3;
        }
        if ((double)lightAttenuation != (double)FLOAT_00108e50) {
          normalYThenSpecularDotThenPow = (double)*(float *)(vertex + 0x44);
          floatArg5 = (double)toLightY;
          floatArg4 = (double)*(float *)(vertex + 0x40);
          floatArg7 = (double)toLightXThenDirectionalCrossX;
          floatArg8 = (double)*(float *)(vertex + 0x48);
          floatArg6 = (double)toLightZ;
          lightContributionR = (double)*(float *)(lightProducts + 0x50);
          lightContributionG = (double)*(float *)(lightProducts + 0x54);
          lightContributionB = (double)*(float *)(lightProducts + 0x58);
          normalDotLight = (double)GH_FMADDS((float)(floatArg8),(float)(floatArg6),(float)((double)GH_FMADDS((float)(floatArg4),(float)(floatArg7),(float)((double)(float)(normalYThenSpecularDotThenPow * floatArg5)))));
          if ((double)FLOAT_00108e50 < -(double)normalDotLight) {
            lightContributionR = -(double)(normalDotLight * *(float *)(lightProducts + 0x60) - lightContributionR);
            lightContributionG = -(double)(normalDotLight * *(float *)(lightProducts + 100) - lightContributionG);
            lightContributionB = -(double)(normalDotLight * *(float *)(lightProducts + 0x68) - lightContributionB);
            if (*(char *)(glContext + 0x30ae) == '\0') {
              normalYThenSpecularDotThenPow = -(double)GH_FMADDS((float)(floatArg8),(float)((double)halfZ),(float)((double)GH_FMADDS((float)(floatArg4),(float)((double)halfX),(float)((double)(float)(normalYThenSpecularDotThenPow * (double)halfY)))));
            }
            else {
              lnCrossX = GH_FMADDS((float)(floatArg8),(float)(floatArg5),(float)(-((double)(float)(normalYThenSpecularDotThenPow * floatArg6))));
              lnCrossXCopy = (double)lnCrossX;
              lnCrossY = GH_FMADDS((float)((double)*(float *)(vertex + 0x40)),(float)(floatArg6),(float)(-((double)(float)(floatArg8 * floatArg7))));
              lnCrossYCopy = (double)lnCrossY;
              lnCrossZ = GH_FMADDS((float)((double)*(float *)(vertex + 0x44)),(float)(floatArg7),(float)(-((double)(float)((double)*(float *)(vertex + 0x40) * floatArg5))));
              lnCrossZCopy = (double)lnCrossZ;
              doubleCrossX = (*(float *)(vertex + 0x48) * lnCrossYCopy - (float)((double)*(float *)(vertex + 0x44) * lnCrossZCopy));
              doubleCrossY = GH_FMADDS((float)((double)*(float *)(vertex + 0x40)),(float)(lnCrossZCopy),(float)(-((double)(*(float *)(vertex + 0x48) * lnCrossXCopy))));
              crossAdjustedLightX = (float)((double)(doubleCrossX + doubleCrossX) + floatArg7);
              crossAdjustedLightY = (float)((double)(doubleCrossY + doubleCrossY) + floatArg5);
              doubleCrossZ = (*(float *)(vertex + 0x44) * lnCrossXCopy - (*(float *)(vertex + 0x40) * lnCrossYCopy));
              crossAdjustedLightZ = (float)((double)(doubleCrossZ + doubleCrossZ) + floatArg6);
              normalYThenSpecularDotThenPow = (double)(crossAdjustedLightZ * halfZ + (crossAdjustedLightX * halfX + crossAdjustedLightY * halfY));
            }
            if (!((double)floatZero < normalYThenSpecularDotThenPow)) goto zeroSpecularTerm;
            floatArg2 = (double)*(float *)(material + 0x40);
            normalYThenSpecularDotThenPow = _pow(normalYThenSpecularDotThenPow,floatArg2);
            specularFactor = (float)normalYThenSpecularDotThenPow;
            specularB = (double)(specularFactor * *(float *)(lightProducts + 0x78));
            glContextForCalls = r3AfterCall2;
            floatArg1 = (double)(specularFactor * *(float *)(lightProducts + 0x74));
            specularR = (double)(specularFactor * *(float *)(lightProducts + 0x70));
          }
          else {
zeroSpecularTerm:
            specularB = (double)FLOAT_00108e50;
            floatArg1 = (double)specularB;
            specularR = (double)specularB;
          }
          if ((double)lightAttenuation == (double)floatOne) {
            colorR = (double)(colorR + lightContributionR);
            colorG = (double)(colorG + lightContributionG);
            colorB = (double)(colorB + lightContributionB);
            specularSumR = (double)(float)((double)specularSumR + specularR);
            specularSumG = (double)(float)((double)specularSumG + floatArg1);
            specularSumB = (double)(specularSumB + specularB);
          }
          else {
            specularSumB = (double)(lightAttenuation * specularB + specularSumB);
            colorR = (double)(lightAttenuation * lightContributionR + colorR);
            colorG = (double)(lightAttenuation * lightContributionG + colorG);
            colorB = (double)(lightAttenuation * lightContributionB + colorB);
            specularSumR = (double)GH_FMADDS((float)((double)lightAttenuation),(float)(specularR),(float)((double)specularSumR));
            specularSumG = (double)GH_FMADDS((float)((double)lightAttenuation),(float)(floatArg1),(float)((double)specularSumG));
          }
        }
      }
      else {
        normalY = (double)*(float *)(vertex + 0x44);
        floatArg6 = (double)*(float *)(lightRecord + 0x4a80);
        floatArg7 = (double)*(float *)(vertex + 0x40);
        floatArg8 = (double)*(float *)(vertex + 0x48);
        directionalLightZ = (double)*(float *)(lightRecord + 0x4a84);
        colorR = (double)(colorR + *(float *)(lightProducts + 0x50));
        normalDotDirection = (double)GH_FMADDS((float)(floatArg8),(float)((double)directionalLightZ),(float)((double)GH_FMADDS((float)(floatArg7),(float)((double)*(float *)(lightRecord + 0x4a7c)),(float)((double)(float)((double)normalY * floatArg6)))));
        colorG = (double)(colorG + *(float *)(lightProducts + 0x54));
        colorB = (double)(colorB + *(float *)(lightProducts + 0x58));
        floatArg1 = -normalDotDirection;
        if ((double)floatZero < floatArg1) {
          colorR = -(double)GH_FMADDS((float)(normalDotDirection),(float)((double)*(float *)(lightProducts + 0x60)),(float)(-((double)colorR)));
          colorG = -(double)GH_FMADDS((float)(normalDotDirection),(float)((double)*(float *)(lightProducts + 100)),(float)(-((double)colorG)));
          colorB = -(double)GH_FMADDS((float)(normalDotDirection),(float)((double)*(float *)(lightProducts + 0x68)),(float)(-((double)colorB)));
          if (*(char *)(glContext + 0x30ae) == '\0') {
            floatArg1 = -(double)GH_FMADDS((float)(floatArg8),(float)((double)*(float *)(lightParams + 0x2888)),(float)((double)GH_FMADDS((float)(floatArg7),(float)((double)*(float *)(lightParams + 0x2880)),(float)((double)(normalY * *(float *)(
                                                  lightParams + 0x2884))))));
          }
          else {
            directionalLightZCopy = *(float *)(lightRecord + 0x4a84);
            toLightXThenDirectionalCrossX = GH_FMADDS((float)((double)*(float *)(vertex + 0x48)),(float)(floatArg6),(float)(-((double)(normalY * directionalLightZ))));
            directionalCrossY = (*(float *)(vertex + 0x40) * directionalLightZ - (*(float *)(vertex + 0x48) * *(float *)(lightRecord + 0x4a7c)));
            doubleCrossZ = *(float *)(vertex + 0x44) * toLightXThenDirectionalCrossX -
                    (*(float *)(vertex + 0x40) * directionalCrossY);
            floatArg1 = (double)((doubleCrossZ + doubleCrossZ) + directionalLightZ);
          }
          if ((double)floatZero < floatArg1) {
            floatArg1 = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,
                                  floatArg6,floatArg7,floatArg8,incomingStackWord_fffffea8,incomingStackWord_fffffeb0,
                                  incomingStackWord_fffffeb8,incomingStackWord_fffffec0,incomingStackWord_fffffec8);
            colorB = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x78)),(float)((double)colorB));
            colorR = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x70)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(floatArg1),(float)((double)*(float *)(lightProducts + 0x74)),(float)((double)colorG));
            glContextForCalls = glContextForCalls;
          }
        }
      }
nextLight:
      lightIndex = lightIndex + 1;
      lightRecord = lightRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
      lightParams2 = lightParams2 + 0x80;
    } while( true );
  }
  goto nextVertex;
storeSpecularSums:
  if (*(short *)(glContext + 0x30a8) == -0x7e06) {
    *(float *)(vertex + 0x50) = (float)(double)specularSumR;
    *(float *)(vertex + 0x54) = (float)(double)specularSumG;
    *(float *)(vertex + 0x58) = (float)(double)specularSumB;
  }
  else {
    colorR = (double)(colorR + specularSumR);
    colorG = (double)(colorG + specularSumG);
    colorB = (double)(colorB + specularSumB);
  }
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
nextVertex:
  vertexIndex = vertexIndex + 1;
  if (iStack00000020 <= vertexIndex) {
    return;
  }
  goto beginVertexLighting;
}

/* _gleVtxLightFastRGBAFrontPtr @ 0xd7564 (376 bytes) */
void _gleVtxLightFastRGBAFrontPtr(int glContext,int *vertexPtrCursor,int vertexCount,double unusedFloatArg1)
{
  undefined4 colorAlpha;
  int glContextForCalls;
  int r3AfterCall;
  int vertexIndex;
  uint enabledLightMask;
  uint lightIndex;
  int lightParams;
  int vertex;
  int lightProducts;
  int material;
  int lightPositionRecord;
  double normalDotLightThenSpecularDotThenShinePow;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double floatZero;
  double normalZDouble;
  float colorB;
  float colorG;
  float colorR;
  double incomingStackWord_ffffff68;
  double incomingStackWord_ffffff70;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  
  vertexIndex = 0;
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  glContextForCalls = glContext;
  if (vertexCount < 1) {
returnNoVertices:
    return;
  }
beginVertexLighting:
  vertex = *vertexPtrCursor;
  vertexPtrCursor = vertexPtrCursor + 1;
  if ((*(byte *)(vertex + 0x7e) & 2) != 0) {
    material = *(int *)(vertex + 0x74);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfd;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,0);
    }
    colorR = (double)*(float *)(material + 0x1e8);
    lightProducts = material + 0x50;
    colorG = (double)*(float *)(material + 0x1ec);
    colorB = (double)*(float *)(material + 0x1f0);
    lightIndex = 0;
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    lightParams = glContext + 0x2820;
    lightPositionRecord = glContext + 0x4a70;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeVertexColor;
      }
      else {
        normalZDouble = (double)*(float *)(vertex + 0x48);
        floatZero = (double)FLOAT_00108e50;
        normalDotLightThenSpecularDotThenShinePow = (double)GH_FMADDS((float)(normalZDouble),(float)((double)*(float *)(lightPositionRecord + 0x14)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightPositionRecord + 0xc) +
                                        *(float *)(vertex + 0x44) * *(float *)(lightPositionRecord + 0x10))));
        if (floatZero < normalDotLightThenSpecularDotThenShinePow) {
          colorG = (double)GH_FMADDS((float)(normalDotLightThenSpecularDotThenShinePow),(float)((double)*(float *)(lightProducts + 0x14)),(float)((double)colorG));
          colorB = (double)GH_FMADDS((float)(normalDotLightThenSpecularDotThenShinePow),(float)((double)*(float *)(lightProducts + 0x18)),(float)((double)colorB));
          colorR = (double)GH_FMADDS((float)(normalDotLightThenSpecularDotThenShinePow),(float)((double)*(float *)(lightProducts + 0x10)),(float)((double)colorR));
          normalDotLightThenSpecularDotThenShinePow = (double)GH_FMADDS((float)(normalZDouble),(float)((double)*(float *)(lightParams + 0x68)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightParams + 0x60) +
                                          *(float *)(vertex + 0x44) * *(float *)(lightParams + 100))));
          if (floatZero < normalDotLightThenSpecularDotThenShinePow) {
            normalDotLightThenSpecularDotThenShinePow = ((double (*)())_gleMaterialShinePow)(glContextForCalls,material + 0x1e8,normalDotLightThenSpecularDotThenShinePow,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,floatZero,
                                normalZDouble,incomingStackWord_ffffff68,incomingStackWord_ffffff70,incomingStackWord_ffffff78,
                                incomingStackWord_ffffff80,incomingStackWord_ffffff88);
            colorR = (double)GH_FMADDS((float)(normalDotLightThenSpecularDotThenShinePow),(float)((double)*(float *)(lightProducts + 0x20)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(normalDotLightThenSpecularDotThenShinePow),(float)((double)*(float *)(lightProducts + 0x24)),(float)((double)colorG));
            colorB = (double)GH_FMADDS((float)(normalDotLightThenSpecularDotThenShinePow),(float)((double)*(float *)(lightProducts + 0x28)),(float)((double)colorB));
            glContextForCalls = glContextForCalls;
          }
        }
      }
      lightIndex = lightIndex + 1;
      lightPositionRecord = lightPositionRecord + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
    } while( true );
  }
  goto nextVertex;
storeVertexColor:
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
nextVertex:
  vertexIndex = vertexIndex + 1;
  if (vertexCount <= vertexIndex) goto returnNoVertices;
  goto beginVertexLighting;
}

/* _gleVtxLightFastRGBABackPtr @ 0xd76dc (380 bytes) */
void _gleVtxLightFastRGBABackPtr(int glContext,int *vertexPtrCursor,int vertexCount,double unusedFloatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9)
{
  undefined4 colorAlpha;
  int forwardedGlContext;
  int r3AfterCall;
  int vertexIndex;
  uint enabledLightMask;
  uint lightIndex;
  int lightParams;
  int vertex;
  int lightProducts;
  int material;
  int lightCache;
  double negatedNormalDotHalf;
  double floatZeroThenShinePow;
  double normalZ;
  float normalDotLight;
  float colorB;
  float colorG;
  float colorR;
  double incomingStackWord_ffffff68;
  double incomingStackWord_ffffff70;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  
  vertexIndex = 0;
  enabledLightMask = *(uint *)(glContext + 0x30a0);
  forwardedGlContext = glContext;
  if (vertexCount < 1) {
returnNoVertices:
    return;
  }
beginVertexLighting:
  vertex = *vertexPtrCursor;
  vertexPtrCursor = vertexPtrCursor + 1;
  if ((*(byte *)(vertex + 0x7e) & 4) != 0) {
    material = *(int *)(vertex + 0x78);
    *(byte *)(vertex + 0x7e) = *(byte *)(vertex + 0x7e) & 0xfb;
    if (*(char *)(material + 0x234) != '\0') {
      _gleUpdateLightRGBASums(glContext,material,1);
    }
    colorR = (double)*(float *)(material + 0x1e8);
    lightProducts = material + 0x50;
    colorG = (double)*(float *)(material + 0x1ec);
    colorB = (double)*(float *)(material + 0x1f0);
    lightIndex = 0;
    colorAlpha = *(undefined4 *)(material + 0x1dc);
    lightParams = glContext + 0x2820;
    lightCache = glContext + 0x4a70;
    do {
      if ((enabledLightMask & 1 << (lightIndex & 0x3f)) == 0) {
        if (enabledLightMask >> (lightIndex & 0x3f) == 0) goto storeVertexColor;
      }
      else {
        normalZ = (double)*(float *)(vertex + 0x48);
        floatZeroThenShinePow = (double)FLOAT_00108e50;
        normalDotLight = (double)GH_FMADDS((float)(normalZ),(float)((double)*(float *)(lightCache + 0x14)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightCache + 0xc) +
                                        *(float *)(vertex + 0x44) * *(float *)(lightCache + 0x10))));
        if (floatZeroThenShinePow < -(double)normalDotLight) {
          colorR = -(double)(normalDotLight * *(float *)(lightProducts + 0x10) - colorR);
          colorG = -(double)(normalDotLight * *(float *)(lightProducts + 0x14) - colorG);
          negatedNormalDotHalf = -(double)GH_FMADDS((float)(normalZ),(float)((double)*(float *)(lightParams + 0x68)),(float)((double)(*(float *)(vertex + 0x40) * *(float *)(lightParams + 0x60)
                                                + *(float *)(vertex + 0x44) * *(float *)(lightParams + 100)
                                                )));
          colorB = -(double)(normalDotLight * *(float *)(lightProducts + 0x18) - colorB);
          if (floatZeroThenShinePow < negatedNormalDotHalf) {
            floatZeroThenShinePow = ((double (*)())_gleMaterialShinePow)(forwardedGlContext,material + 0x1e8,negatedNormalDotHalf,floatArg2,floatArg3,floatArg4,floatArg5,
                                floatArg6,floatZeroThenShinePow,normalZ,incomingStackWord_ffffff68,incomingStackWord_ffffff70,
                                incomingStackWord_ffffff78,incomingStackWord_ffffff80,incomingStackWord_ffffff88);
            colorR = (double)GH_FMADDS((float)(floatZeroThenShinePow),(float)((double)*(float *)(lightProducts + 0x20)),(float)((double)colorR));
            colorG = (double)GH_FMADDS((float)(floatZeroThenShinePow),(float)((double)*(float *)(lightProducts + 0x24)),(float)((double)colorG));
            colorB = (double)GH_FMADDS((float)(floatZeroThenShinePow),(float)((double)*(float *)(lightProducts + 0x28)),(float)((double)colorB));
            forwardedGlContext = forwardedGlContext;
          }
        }
      }
      lightIndex = lightIndex + 1;
      lightCache = lightCache + 0x6c;
      lightProducts = lightProducts + 0x30;
      lightParams = lightParams + 0x80;
    } while( true );
  }
  goto nextVertex;
storeVertexColor:
  *(undefined4 *)(vertex + 0x3c) = colorAlpha;
  *(float *)(vertex + 0x30) = (float)(double)colorR;
  *(float *)(vertex + 0x34) = (float)(double)colorG;
  *(float *)(vertex + 0x38) = (float)(double)colorB;
nextVertex:
  vertexIndex = vertexIndex + 1;
  if (vertexCount <= vertexIndex) goto returnNoVertices;
  goto beginVertexLighting;
}

/* _gleBeginLinesRenderSmooth @ 0xd7858 (52 bytes) */
void _gleBeginLinesRenderSmooth(glContext)
  int glContext;
{
  undefined *flushAtomicFunc;
  
  flushAtomicFunc = PTR__gleFlushAtomicFunc_00112224;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushAtomicFunc;
  *(undefined **)(glContext + 0x4a08) = PTR__gleRenderSmoothLinesFunc_00112220;
  return;
}

/* _gleBeginLinesRenderFlat @ 0xd788c (52 bytes) */
void _gleBeginLinesRenderFlat(glContext)
  int glContext;
{
  undefined *flushAtomicFunc;
  
  flushAtomicFunc = PTR__gleFlushAtomicFunc_00112224;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushAtomicFunc;
  *(undefined **)(glContext + 0x4a08) = PTR__gleRenderFlatLinesFunc_0011221c;
  return;
}

/* _gleBeginLinesRenderTCL @ 0xd78c0 (52 bytes) */
void _gleBeginLinesRenderTCL(glContext)
  int glContext;
{
  undefined *flushAtomicTCLFunc;
  
  flushAtomicTCLFunc = PTR__gleFlushAtomicTCLFunc_00112218;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushAtomicTCLFunc;
  *(undefined **)(glContext + 0x4a08) = PTR__gleRenderLinesTCLFunc_00112214;
  return;
}

