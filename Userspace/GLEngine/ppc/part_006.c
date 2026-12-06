#include "decls.h"

/* _glNormal3f_Comp @ 0x3a8cc (116 bytes) */
float * _glNormal3f_Comp(undefined4 glContext,float nx,float ny,float nz)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glNormal_ListExec_00110224,0xc);
  if (listRecord != (float *)0x0) {
    listRecord[2] = (float)nz;
    *listRecord = (float)nx;
    listRecord[1] = (float)ny;
  }
  return listRecord;
}

/* _glNormal3f_Exec @ 0x3a940 (16 bytes) */
void _glNormal3f_Exec(int glContext,float nx,float ny,float nz)
{
  *(float *)(glContext + 0x2b0) = (float)nx;
  *(float *)(glContext + 0x2b4) = (float)ny;
  *(float *)(glContext + 0x2b8) = (float)nz;
  return;
}

/* _glVertex3f_CompExec @ 0x3a950 (96 bytes) */
void _glVertex3f_CompExec(undefined4 glContext,float x,float y,float z)
{
  ((float * (*)())_glVertex3f_Comp)(glContext,x,y,z);
  ((void (*)())_glVertex3f_Exec)(glContext,x,y,z);
  return;
}

/* _glVertex3f_Comp @ 0x3a9b0 (116 bytes) */
float * _glVertex3f_Comp(undefined4 glContext,float x,float y,float z)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glVertex3_ListExec_00110414,0xc);
  if (listRecord != (float *)0x0) {
    listRecord[2] = (float)z;
    *listRecord = (float)x;
    listRecord[1] = (float)y;
  }
  return listRecord;
}

/* _glVertex3f_Exec @ 0x3aa24 (40 bytes) */
void _glVertex3f_Exec(int glContext,int a4,int a5,int a6,int a7,int a8,double x,double y,double z,double unusedFloatArg4)
{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x28);
  }
                    
                    
  ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,a4,a5,a6,a7,*(int *)(glContext + 0x4858),x,y,z,(double)*(float *)(glContext + 0x24));
  return;
}

/* _glPushMatrix_CompExec @ 0x3aa74 (48 bytes) */
void _glPushMatrix_CompExec(glContext)
  undefined4 glContext;
{
  ((int (*)())_glPushMatrix_Comp)(glContext);
  _glPushMatrix_Exec(glContext);
  return;
}

/* _glPushMatrix_Comp @ 0x3aaa4 (32 bytes) */
int _glPushMatrix_Comp(glContext)
  undefined4 glContext;
{
  undefined4 listRecord;
  
  listRecord = _gleAddListItem(glContext,PTR__glPushMatrix_ListExec_001101f4,0);
  return listRecord;
}

/* _glScalef_CompExec @ 0x3aac4 (96 bytes) */
void _glScalef_CompExec(undefined4 glContext,float x,float y,float z)
{
  ((float * (*)())_glScalef_Comp)(glContext,x,y,z);
  ((void (*)())_glScale_Exec)(glContext,x,y,z);
  return;
}

/* _glScalef_Comp @ 0x3ab24 (116 bytes) */
float * _glScalef_Comp(undefined4 glContext,float x,float y,float z)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glScale_ListExec_0011029c,0xc);
  if (listRecord != (float *)0x0) {
    listRecord[2] = (float)z;
    *listRecord = (float)x;
    listRecord[1] = (float)y;
  }
  return listRecord;
}

/* _glPopMatrix_CompExec @ 0x3ab98 (48 bytes) */
void _glPopMatrix_CompExec(glContext)
  undefined4 glContext;
{
  ((int (*)())_glPopMatrix_Comp)(glContext);
  _glPopMatrix_Exec(glContext);
  return;
}

/* _glPopMatrix_Comp @ 0x3abc8 (32 bytes) */
int _glPopMatrix_Comp(glContext)
  undefined4 glContext;
{
  undefined4 listRecord;
  
  listRecord = _gleAddListItem(glContext,PTR__glPopMatrix_ListExec_001101f8,0);
  return listRecord;
}

/* _glTranslatef_CompExec @ 0x3abe8 (96 bytes) */
void _glTranslatef_CompExec(undefined4 glContext,float x,float y,float z)
{
  ((float * (*)())_glTranslatef_Comp)(glContext,x,y,z);
  ((void (*)())_glTranslate_Exec)(glContext,x,y,z);
  return;
}

/* _glTranslatef_Comp @ 0x3ac48 (116 bytes) */
float * _glTranslatef_Comp(undefined4 glContext,float x,float y,float z)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glTranslate_ListExec_0011040c,0xc);
  if (listRecord != (float *)0x0) {
    listRecord[2] = (float)z;
    *listRecord = (float)x;
    listRecord[1] = (float)y;
  }
  return listRecord;
}

/* _gleBeginLineLoopRenderTCL @ 0x3acbc (60 bytes) */
void _gleBeginLineLoopRenderTCL(glContext)
  int glContext;
{
  undefined *renderLineLoopFunc;
  undefined *flushLineLoopFunc;
  
  *(undefined1 *)(glContext + 0x4a18) = 0;
  flushLineLoopFunc = PTR__gleFlushLineLoopTCLFunc_001121d8;
  renderLineLoopFunc = PTR__gleRenderLineLoopTCLFunc_001121d4;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushLineLoopFunc;
  *(undefined **)(glContext + 0x4a08) = renderLineLoopFunc;
  return;
}

/* _gleRenderLineLoopTCLFunc @ 0x3acf8 (180 bytes) */
void _gleRenderLineLoopTCLFunc(glContext)
  int glContext;
{
  int byteOffset;
  int remaining;
  undefined4 glContextWord4688;
  int glContextWord4854;
  uint vertexCount;
  undefined4 renderAsLoop;
  int loopIndex;
  short glContextShort487c;
  int vertexStart;
  int glContextWord4858;
  code *UNRECOVERED_JUMPTABLE;
  
  glContextWord4854 = *(int *)(glContext + 0x4854);
  glContextWord4858 = *(int *)(glContext + 0x4858);
  glContextShort487c = *(short *)(glContext + 0x487c);
  vertexCount = (uint)(glContextWord4858 - glContextWord4854) / (uint)(int)glContextShort487c;
  if (*(char *)(glContext + 0x4a18) == '\0') {
    if (*(short *)(glContext + 0x4a10) < 0) {
      UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x46bc);
    }
    else {
      UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x46b8);
    }
    glContextWord4688 = *(undefined4 *)(glContext + 0x4688);
    renderAsLoop = 1;
  }
  else {
    if (*(short *)(glContext + 0x4a10) < 0) {
      remaining = (int)glContextShort487c >> 3;
      loopIndex = 0;
      vertexStart = glContextWord4854;
      if (0 < remaining) {
        while( true ) {
          byteOffset = loopIndex * 8;
          loopIndex = loopIndex + 1;
          *(undefined8 *)(byteOffset + glContextWord4858) = *(undefined8 *)(byteOffset + vertexStart + -0x100);
          remaining = remaining + -1;
          if (remaining == 0) break;
          vertexStart = *(int *)(glContext + 0x4854);
        }
        glContextShort487c = *(short *)(glContext + 0x487c);
      }
      vertexCount = vertexCount + 1;
      *(int *)(glContext + 0x4858) = glContextWord4858 + glContextShort487c;
    }
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x46b8);
    renderAsLoop = 0;
    glContextWord4688 = *(undefined4 *)(glContext + 0x4688);
  }
                    
                    
  (*UNRECOVERED_JUMPTABLE)(glContextWord4688,glContextWord4854,vertexCount,renderAsLoop);
  return;
}

/* _glEndList_Exec @ 0x3adac (40 bytes) */
void _glEndList_Exec(glContext)
  int glContext;
{
  if (*(int *)(glContext + 0x5408) != 0) {
    ((void (*)())_gleEndList)(glContext);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _gleEndList @ 0x3add4 (380 bytes) */
void _gleEndList(glContext)
  int glContext;
{
  int reallocatedBlock;
  int newRefCount;
  int hashNameCheckThenOldListThenExtraBuffer;
  int sharedState;
  undefined4 glContextWord53e8;
  int displayListTable;
  int glContextPtr53e8;
  uint glContextWord5400;
  int glContextPtr53e82;
  
  glContextWord5400 = *(uint *)(glContext + 0x5400);
  *(undefined4 *)(glContext + 0x5408) = 0;
  if (glContextWord5400 < *(uint *)(glContext + 0x53fc) - (*(uint *)(glContext + 0x53fc) >> 4)) {
    glContextWord53e8 = *(undefined4 *)(glContext + 0x53e8);
    reallocatedBlock = _realloc(glContextWord53e8,glContextWord5400);
    *(int *)(glContext + 0x53e8) = reallocatedBlock;
    if (reallocatedBlock == 0) {
      _free(glContextWord53e8);
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x505;
      }
      return;
    }
    *(uint *)(glContext + 0x53fc) = glContextWord5400;
  }
  sharedState = *(int *)(glContext + 0x5148);
  displayListTable = sharedState + 0x300c;
  if (*(char *)(sharedState + 0x8024) != '\0') {
    _pthread_mutex_lock(sharedState + 0x8028);
  }
  glContextPtr53e82 = *(int *)(glContext + 0x53e8);
  hashNameCheckThenOldListThenExtraBuffer = ((int (*)())_gleIsHashName)(displayListTable,*(undefined4 *)(glContextPtr53e82 + 4));
  if (hashNameCheckThenOldListThenExtraBuffer == 0) {
    _gleAddHashNameAndObject(glContext,displayListTable,glContextPtr53e82);
  }
  else {
    hashNameCheckThenOldListThenExtraBuffer = _gleRemoveHashObject(displayListTable,*(undefined4 *)(glContextPtr53e82 + 4));
    if ((hashNameCheckThenOldListThenExtraBuffer != 0) && (newRefCount = *(int *)(hashNameCheckThenOldListThenExtraBuffer + 8) + -1, *(int *)(hashNameCheckThenOldListThenExtraBuffer + 8) = newRefCount, newRefCount == 0))
    {
      ((void (*)())_gleFreeDisplayListObject)(glContext,hashNameCheckThenOldListThenExtraBuffer);
    }
    _gleAddHashObject(displayListTable,glContextPtr53e82);
  }
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
    _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
  }
  if (*(char *)(glContext + 0x5410) != '\0') {
    ((void (*)())_gleOptimizeDisplayList)(glContext,*(undefined4 *)(glContextPtr53e82 + 4));
  }
  glContextPtr53e8 = *(int *)(glContext + 0x53e8);
  hashNameCheckThenOldListThenExtraBuffer = *(int *)(glContextPtr53e8 + 0x14);
  if (hashNameCheckThenOldListThenExtraBuffer != 0) {
    _free(hashNameCheckThenOldListThenExtraBuffer);
    *(undefined4 *)(glContextPtr53e8 + 0x14) = 0;
  }
  _gliExecDispatchTable(glContext);
  return;
}

/* _gleIsHashName @ 0x3af50 (68 bytes) */
int _gleIsHashName(hashTable, name)
  int hashTable;
  uint name;
{
  int *rangeNode;
  
  rangeNode = *(int **)(hashTable + 0x1000);
  while( true ) {
    if (rangeNode == (int *)0x0) {
      return 0;
    }
    if (name < (uint)rangeNode[1]) break;
    if (name < (uint)(rangeNode[1] + rangeNode[2])) {
      return 1;
    }
    rangeNode = (int *)*rangeNode;
  }
  return 0;
}

/* _gleOptimizeDisplayList @ 0x3af94 (9884 bytes) */
void _gleOptimizeDisplayList(glContext, list)
  int glContext;
  undefined4 list;
{
  undefined4 *cursor;
  int hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
  bool isTriangles;
  bool isVariableLengthCommand;
  bool attribIndexIsZero;
  bool vertexCountNotMultiple;
  bool noVerticesLeft;
  char attribBytes;
  int *chainEntryPtr;
  uint *scanEntry;
  uint *varRecordStart;
  float convertedAttribYOrSingleX;
  uint vertexCountRemainderThenBatchVertexCount;
  float convertedAttribXOrW;
  float convertedAttribZOrShortY;
  float convertedAttribWOrZ;
  int isHashName;
  int varRecordOffset;
  int removedObject;
  int sharedState;
  int hashObject;
  uint payloadBytes;
  uint vmBlockSize;
  uint vertexCount;
  int attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes;
  int *commandEntryPtr;
  int *varListRecord;
  int *srcCursor2;
  int *listRecord2;
  undefined *commandFunc;
  uint *operands;
  undefined4 *formatCompareCursor;
  undefined4 *dstCursor;
  byte *srcCursor;
  uint rawOperandWordB;
  uint primitiveMode;
  uint *varWriteCursor;
  uint commandCount;
  int commandSizeTable;
  int displayListHashTable;
  uint rawOperandWordA;
  uint nextVertexIndex;
  uint loopIndex;
  int commandEntry;
  int vertexRecord;
  int glContextPtr53e8;
  int vertexDataBytes;
  uint *commandCursor;
  uint rawOperandWordC;
  uint nextVertexIndexForCompare;
  uint vmAllocSize;
  uint positionSize;
  uint attribIndex;
  uint nextCommandIndex;
  uint operandCopyCount;
  uint rawOperandWordD;
  uint vertexIndex;
  byte in_xer_so = 0;
  byte incomingCr1;
  byte crField2PrimitiveModeCompare;
  byte incomingCr3;
  byte incomingCr4;
  byte incomingCr5;
  byte incomingCr6;
  byte attribSizeByte;
  byte crField7VarBytesCompare;
  undefined4 vertexFormatWord0;
  undefined4 vertexFormatWord1;
  undefined4 vertexFormatWord2;
  undefined4 positionNormalColorFogSizes;
  undefined4 secondaryColorSizeWord;
  undefined4 texCoordSizes0to3;
  undefined4 texCoordSizes4to7;
  undefined1 attribSizes [4];
  undefined4 attribSizes4to7;
  undefined4 attribSizes8to11;
  uint attribSizes12to15;
  int positionOffset;
  int fixedAttribOffsets [7];
  int texCoordOffsets [8];
  int attribOffsets [15];
  int attrib15Offset;
  uint nextFormatWord0ThenTexCoordS;
  uint nextFormatWord1ThenTexCoordT;
  uint nextFormatWord2ThenTexCoordR;
  uint nextFormatWord3ThenTexCoordQ;
  uint nextFormatWord4ThenMultiTexCoordS;
  uint nextFormatWord5ThenMultiTexCoordT;
  uint nextFormatWord6ThenMultiTexCoordR;
  uint nextFormatWord7ThenMultiTexCoordQ;
  uint nextFormatWord8;
  uint nextFormatWord9;
  uint nextFormatWord10;
  uint attrib1fvX;
  undefined4 attrib1fvY;
  undefined4 attrib1fvZ;
  undefined4 attrib1fvW;
  float attrib1svX;
  undefined4 attrib1svY;
  undefined4 attrib1svZ;
  undefined4 attrib1svW;
  undefined4 intToDoubleHigh;
  uint intToDoubleLow;
  float attrib1dvX;
  undefined4 attrib1dvY;
  undefined4 attrib1dvZ;
  undefined4 attrib1dvW;
  uint attrib2fvX;
  float attrib2fvY;
  undefined4 attrib2fvZ;
  undefined4 attrib2fvW;
  float attrib2svX;
  float attrib2svY;
  undefined4 attrib2svZ;
  undefined4 attrib2svW;
  float attrib2dvX;
  float attrib2dvY;
  undefined4 attrib2dvZ;
  undefined4 attrib2dvW;
  float attrib3fvX;
  float attrib3fvY;
  float attrib3fvZ;
  undefined4 attrib3fvW;
  float attrib3svX;
  float attrib3svY;
  float attrib3svZ;
  undefined4 attrib3svW;
  float attrib3dvX;
  float attrib3dvY;
  float attrib3dvZ;
  undefined4 attrib3dvW;
  float attrib4ubvX;
  float attrib4ubvY;
  float attrib4ubvZ;
  float attrib4ubvW;
  undefined4 uintToFloatMagicA;
  undefined4 uintToFloatMagicB;
  float attrib4NubvX;
  float attrib4NubvY;
  float attrib4NubvZ;
  float attrib4NubvW;
  float attrib4ivX;
  float attrib4ivY;
  float attrib4ivZ;
  float attrib4ivW;
  float attrib4NivX;
  float attrib4NivY;
  float attrib4NivZ;
  float attrib4NivW;
  float attrib4bvX;
  float attrib4bvY;
  float attrib4bvZ;
  float attrib4bvW;
  float attrib4NbvX;
  float attrib4NbvY;
  float attrib4NbvZ;
  float attrib4NbvW;
  float attrib4usvX;
  float attrib4usvY;
  float attrib4usvZ;
  float attrib4usvW;
  float attrib4NusvX;
  float attrib4NusvY;
  float attrib4NusvZ;
  float attrib4NusvW;
  float attrib4uivX;
  float attrib4uivY;
  float attrib4uivZ;
  float attrib4uivW;
  float attrib4NuivX;
  float attrib4NuivY;
  float attrib4NuivZ;
  float attrib4NuivW;
  float attrib4fvX;
  float attrib4fvY;
  float attrib4fvZ;
  float attrib4fvW;
  float attrib4svX;
  float attrib4svY;
  float attrib4svZ;
  float attrib4svW;
  float attrib4NsvX;
  float attrib4NsvY;
  float attrib4NsvZ;
  float attrib4NsvW;
  float attrib4dvX;
  float attrib4dvY;
  float attrib4dvZ;
  float attrib4dvW;
  int endCommandIndex;
  uint *scanCommandPtr;
  uint *varBlockBase;
  int varBytesRemaining;
  int carryVertexCopy;
  uint savedConditionBits;
  float uintToFloatScratch;
  
  hashObject = _gleLookupHashObject(*(int *)(glContext + 0x5148) + 0x300c,list);
  if (hashObject != 0) {
    commandCount = *(uint *)(hashObject + 0x10);
    if (commandCount < 0x10) {
      _gleQuickOptimizeDisplayList(glContext,list,hashObject);
    }
    else {
      varWriteCursor = (uint *)0x0;
      commandCursor = (uint *)(hashObject + 0x2c);
      commandSizeTable = *(int *)(hashObject + 0x14);
      _gleNewList(glContext,list,((unsigned char *)0x00001300U));
      varBytesRemaining = 0;
      varBlockBase = (uint *)0x0;
      varRecordOffset = 0;
      loopIndex = 0;
      varRecordStart = varWriteCursor;
      if (commandCount != 0) {
        do {
          commandFunc = (undefined *)*commandCursor;
          commandEntry = 0;
          hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = *(int *)(((uint)commandFunc & 0x7c) + _gleDisplayListFunctionHash);
          while ((hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining != 0 && (commandEntry = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining, commandFunc != *(undefined **)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4)))) {
            commandEntry = *(int *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc);
            hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = commandEntry;
          }
          varWriteCursor = varRecordStart;
          if (commandFunc == PTR__glBegin_ListExec_00112150) {
            primitiveMode = commandCursor[1];
            attribSizes12to15 = 0;
            vertexFormatWord0 = 0;
            vertexFormatWord1 = 0;
            vertexFormatWord2 = 0;
            positionNormalColorFogSizes = 0;
            secondaryColorSizeWord = 0;
            texCoordSizes0to3 = 0;
            texCoordSizes4to7 = 0;
            *(unsigned int *)attribSizes = (unsigned int)0x0;
            attribSizes4to7 = 0;
            attribSizes8to11 = 0;
            vertexCount = ((int (*)())_EstablishVertexFormat)(&vertexFormatWord0,commandCursor,commandCount,loopIndex,commandSizeTable,&endCommandIndex,&scanCommandPtr);
            if (((int)vertexCount < 0x1a) || (9 < primitiveMode)) {
              payloadBytes = *(int *)(loopIndex * 4 + commandSizeTable) - 4;
              attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = _gleAddListItem(glContext,*commandCursor,payloadBytes);
              hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = 0;
              for (payloadBytes = payloadBytes >> 2; payloadBytes != 0; payloadBytes = payloadBytes - 1) {
                *(uint *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining * 4) = commandCursor[hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 1];
                hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 1;
              }
checkCommandEntryVariableLength:
              if (commandEntry != 0) {
                isVariableLengthCommand = *(undefined **)(commandEntry + 4) == PTR__glWeightARB_ListExec_0011214c;
testVariableLengthCommand:
                if (isVariableLengthCommand) goto advanceByVariableLength;
              }
advanceByFixedCommandSize:
              commandCursor = (uint *)((int)commandCursor + *(int *)(loopIndex * 4 + commandSizeTable));
              goto nextCommandInList;
            }
            isTriangles = primitiveMode == 4;
            crField2PrimitiveModeCompare = ((int)primitiveMode < 4) << 3 | (4 < (int)primitiveMode) << 2 | isTriangles << 1 | in_xer_so & 1;
            vertexRecord = 0;
            carryVertexCopy = 0;
            if ((((isTriangles) || (primitiveMode == 1)) || (primitiveMode == 0)) || (primitiveMode == 7)) {
              vertexCountNotMultiple = false;
              nextCommandIndex = loopIndex + endCommandIndex + 1;
              if (isTriangles) {
                if (vertexCount == ((int)vertexCount / 3) * 3) goto scanFollowingCommandsForBatch;
markVertexCountNotMultiple:
                vertexCountNotMultiple = true;
              }
              else if (primitiveMode < 5) {
                if (primitiveMode == 1) {
                  vertexCountRemainderThenBatchVertexCount = vertexCount & 1;
testVertexCountRemainder:
                  if (vertexCountRemainderThenBatchVertexCount != 0) goto markVertexCountNotMultiple;
                }
              }
              else if (primitiveMode == 7) {
                vertexCountRemainderThenBatchVertexCount = vertexCount & 3;
                goto testVertexCountRemainder;
              }
scanFollowingCommandsForBatch:
              incomingCr4 = vertexCountNotMultiple << 2 | !vertexCountNotMultiple << 1 | in_xer_so & 1;
              if ((!vertexCountNotMultiple) && (nextCommandIndex < commandCount)) {
                do {
                  if (PTR__glEnd_ListExec_00110a3c == PTR__glWeightARB_ListExec_0011214c) {
                    scanCommandPtr = scanCommandPtr + scanCommandPtr[1] + 2;
                  }
                  else {
                    scanCommandPtr = (uint *)((int)scanCommandPtr + *(int *)(commandSizeTable + (loopIndex + endCommandIndex) * 4));
                  }
                  scanEntry = *(uint **)((*scanCommandPtr & 0x7c) + _gleDisplayListFunctionHash);
                  if (scanEntry == (uint *)0x0) {
markBatchNotMergeable:
                    incomingCr4 = in_xer_so & 1 | 4;
                  }
                  else {
                    do {
                      if (*scanCommandPtr == scanEntry[1]) break;
                      scanEntry = (uint *)scanEntry[3];
                    } while (scanEntry != (uint *)0x0);
                    if (((scanEntry == (uint *)0x0) || (vertexCountRemainderThenBatchVertexCount = *scanEntry, vertexCountRemainderThenBatchVertexCount != 0)) ||
                       ((primitiveMode != scanCommandPtr[1] ||
                        (nextFormatWord0ThenTexCoordS = vertexCountRemainderThenBatchVertexCount, nextFormatWord1ThenTexCoordT = vertexCountRemainderThenBatchVertexCount, nextFormatWord2ThenTexCoordR = vertexCountRemainderThenBatchVertexCount, nextFormatWord3ThenTexCoordQ = vertexCountRemainderThenBatchVertexCount,
                        nextFormatWord4ThenMultiTexCoordS = vertexCountRemainderThenBatchVertexCount, nextFormatWord5ThenMultiTexCoordT = vertexCountRemainderThenBatchVertexCount, nextFormatWord6ThenMultiTexCoordR = vertexCountRemainderThenBatchVertexCount, nextFormatWord7ThenMultiTexCoordQ = vertexCountRemainderThenBatchVertexCount,
                        nextFormatWord8 = vertexCountRemainderThenBatchVertexCount, nextFormatWord9 = vertexCountRemainderThenBatchVertexCount, nextFormatWord10 = vertexCountRemainderThenBatchVertexCount,
                        vertexCountRemainderThenBatchVertexCount = ((int (*)())_EstablishVertexFormat)(&nextFormatWord0ThenTexCoordS,scanCommandPtr,commandCount,loopIndex + endCommandIndex + 1,commandSizeTable,
                                           &endCommandIndex,&scanCommandPtr), vertexCountRemainderThenBatchVertexCount == 0)))) goto markBatchNotMergeable;
                    if (isTriangles) {
                      if (vertexCountRemainderThenBatchVertexCount != (vertexCountRemainderThenBatchVertexCount / 3) * 3) {
markBatchVertexCountInvalid:
                        incomingCr4 = in_xer_so & 1 | 4;
                      }
                    }
                    else if (primitiveMode < 5) {
                      if ((primitiveMode == 1) && ((vertexCountRemainderThenBatchVertexCount & 1) != 0)) {
                        incomingCr4 = in_xer_so & 1 | 4;
                      }
                    }
                    else if ((primitiveMode == 7) && ((vertexCountRemainderThenBatchVertexCount & 3) != 0)) goto markBatchVertexCountInvalid;
                    if (!(bool)(incomingCr4 >> 1 & 1)) break;
                    formatCompareCursor = &vertexFormatWord0;
                    while( true ) {
                      if (*(char *)(formatCompareCursor + 3) != *(char *)(formatCompareCursor + 0x2f)) {
                        incomingCr4 = in_xer_so & 1 | 4;
                      }
                      formatCompareCursor = (undefined4 *)((int)formatCompareCursor + 1);
                      if (attribSizes + 3 < formatCompareCursor) break;
                      if (!(bool)(incomingCr4 >> 1 & 1)) goto initVertexFormatLayout;
                    }
                    if (!(bool)(incomingCr4 >> 1 & 1)) break;
                    vertexCount = vertexCount + vertexCountRemainderThenBatchVertexCount;
                    nextCommandIndex = nextCommandIndex + endCommandIndex + 1;
                  }
                  if ((!(bool)(incomingCr4 >> 1 & 1)) || (commandCount <= nextCommandIndex)) break;
                } while( true );
              }
            }
initVertexFormatLayout:
            _memset(&positionOffset,0,0x80);
            hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = 0x1e;
            cursor = &vertexFormatWord1;
            srcCursor = (byte *)((int)&positionNormalColorFogSizes + 1);
            do {
              attribSizeByte = *srcCursor;
              srcCursor = srcCursor + 1;
              cursor[0xd] = cursor[0xc] + (uint)attribSizeByte;
              cursor = cursor + 1;
              hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + -1;
            } while (hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining != 0);
            noVerticesLeft = vertexCount == 0;
            savedConditionBits = (uint)(byte)((carryVertexCopy < 0) << 3 | (0 < carryVertexCopy) << 2 | (carryVertexCopy == 0) << 1
                                   | in_xer_so & 1) << 0x1c | (uint)(incomingCr1 & 0xf) << 0x18 |
                       (uint)crField2PrimitiveModeCompare << 0x14 | (uint)(incomingCr3 & 0xf) << 0x10 |
                       (uint)(incomingCr4 & 0xf) << 0xc | (uint)(incomingCr5 & 0xf) << 8 |
                       (uint)(incomingCr6 & 0xf) << 4 |
                       (uint)(byte)(((int)vertexCount < 0) << 3 | (0 < (int)vertexCount) << 2 | noVerticesLeft << 1 |
                                   in_xer_so & 1);
            positionOffset = attrib15Offset + (attribSizes12to15 & 0xff);
            while (!noVerticesLeft) {
              vertexIndex = 0;
              vertexCountRemainderThenBatchVertexCount = vertexCount;
              if (0xffff < vertexCount) {
                if (primitiveMode == 1) {
                  vertexCountRemainderThenBatchVertexCount = 0xfffe;
                }
                else if ((primitiveMode == 0) || (isTriangles)) {
                  vertexCountRemainderThenBatchVertexCount = 0xffff;
                }
                else if (primitiveMode == 7) {
                  vertexCountRemainderThenBatchVertexCount = 0xfffc;
                }
              }
              vertexCount = vertexCount - vertexCountRemainderThenBatchVertexCount;
              attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = 0x2c;
              vertexDataBytes = vertexCountRemainderThenBatchVertexCount * (positionOffset + (positionNormalColorFogSizes >> 0x18));
              hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = vertexDataBytes + 0x2c;
              crField7VarBytesCompare = (hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining < varBytesRemaining) << 3 | (varBytesRemaining < hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) << 2 |
                       (hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining == varBytesRemaining) << 1 | in_xer_so & 1;
              if (varBytesRemaining < hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) {
                attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = 0x40;
                if (varBlockBase != (uint *)0x0) {
                  ((void (*)())_CloseCurrentVAR)(glContext,varRecordOffset,varWriteCursor,&varBlockBase,&varBytesRemaining);
                }
                varListRecord = (int *)((int (*)())_gleAddListItemWithFree)(glContext,
                                            PTR__gleSetupAndDrawArraysOrElementsOutOfLine_ListExec_00112140
                                            ,0x10,PTR__gleOptimizedListFreeFunc_00110ccc,4);
                varBytesRemaining = vertexDataBytes + 0x40;
                crField7VarBytesCompare = (varBytesRemaining < 0x100000) << 3 | (0x100000 < varBytesRemaining) << 2 |
                         (varBytesRemaining == 0x100000) << 1 | in_xer_so & 1;
                varRecordOffset = (int)varListRecord - *(int *)(glContext + 0x53e8);
                if (0x100000 < varBytesRemaining) {
                  vmAllocSize = (uint)(((unsigned char *)0x0000103f) + vertexDataBytes) & 0xfffff000;
                }
                else {
                  varBytesRemaining = 0x100000;
                  vmAllocSize = 0x100000;
                }
                _vm_allocate(*(vm_map_t *)PTR_00112034,(vm_address_t *)&varBlockBase,vmAllocSize,1);
                *varListRecord = (int)varBlockBase;
                varBlockBase[3] = vmAllocSize;
                *(undefined4 *)*varListRecord = 4;
                *(uint *)*varListRecord = *(uint *)*varListRecord | 2;
                varWriteCursor = varBlockBase;
                varRecordStart = (uint *)(*varListRecord + 0x14);
              }
              else {
                listRecord2 = (int *)_gleAddListItem(glContext,
                                                 PTR__gleDrawArraysOrElementsOutOfLine_ListExec_0011213c
                                                 ,8);
                *listRecord2 = (int)listRecord2 + (-varRecordOffset - *(int *)(glContext + 0x53e8));
                listRecord2[1] = (int)varWriteCursor - (int)varBlockBase;
                varRecordStart = varWriteCursor;
              }
              if ((bool)((byte)(savedConditionBits >> 0x1d) & 1)) {
                incomingCr3 = ((int)vertexCount < 0) << 3 | (0 < (int)vertexCount) << 2 | (vertexCount == 0) << 1 |
                            in_xer_so & 1;
                if (vertexCount != 0) {
                  carryVertexCopy = _malloc(positionOffset + (positionNormalColorFogSizes >> 0x18));
                  savedConditionBits = (uint)(byte)((carryVertexCopy < 0) << 3 | (0 < carryVertexCopy) << 2 |
                                          (carryVertexCopy == 0) << 1 | in_xer_so & 1) << 0x1c |
                             (uint)(incomingCr1 & 0xf) << 0x18 | (uint)crField2PrimitiveModeCompare << 0x14 |
                             (uint)incomingCr3 << 0x10 | (uint)(incomingCr4 & 0xf) << 0xc |
                             (uint)(incomingCr5 & 0xf) << 8 | (uint)(incomingCr6 & 0xf) << 4 |
                             (uint)(crField7VarBytesCompare & 0xf);
                }
              }
              else {
                vertexRecord = (int)varWriteCursor + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes;
                incomingCr3 = ((int)vertexCount < 0) << 3 | (0 < (int)vertexCount) << 2 | (vertexCount == 0) << 1 |
                            in_xer_so & 1;
                _memcpy(vertexRecord,carryVertexCopy,positionOffset);
              }
              varBytesRemaining = varBytesRemaining - (vertexDataBytes + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes);
              varWriteCursor = (uint *)((int)varWriteCursor + vertexDataBytes + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes);
              incomingCr4 = (0 < (int)vertexCountRemainderThenBatchVertexCount) << 3 | ((int)vertexCountRemainderThenBatchVertexCount < 0) << 2 | (vertexCountRemainderThenBatchVertexCount == 0) << 1 |
                          in_xer_so & 1;
              _memcpy(varRecordStart,&vertexFormatWord0,0x2c);
              *varRecordStart = primitiveMode;
              varRecordStart[1] = vertexCountRemainderThenBatchVertexCount;
              positionSize = positionNormalColorFogSizes >> 0x18;
              varRecordStart[2] = positionOffset + positionSize;
              if (0 < (int)vertexCountRemainderThenBatchVertexCount) {
                do {
                  commandEntryPtr = (int *)0x0;
                  chainEntryPtr = *(int **)((*commandCursor & 0x7c) + _gleDisplayListFunctionHash);
                  while ((chainEntryPtr != (int *)0x0 && (commandEntryPtr = chainEntryPtr, *commandCursor != chainEntryPtr[1]))) {
                    commandEntryPtr = (int *)chainEntryPtr[3];
                    chainEntryPtr = commandEntryPtr;
                  }
                  operands = commandCursor + 1;
                  hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = *commandEntryPtr;
                  vertexRecord = (int)varRecordStart + vertexIndex * (positionOffset + positionSize) + 0x2c;
                  nextVertexIndex = vertexIndex;
                  switch(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) {
                  default:
                    goto switchD_0003b6b4_caseD_0;
                  case 2:
                  case 3:
                  case 4:
                    if (hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining == 2) {
                      rawOperandWordC = *operands;
                      *(uint *)(vertexRecord + positionOffset + 4) = commandCursor[2];
                      *(uint *)(vertexRecord + positionOffset) = rawOperandWordC;
                      if (0xb < (*(unsigned char *)((unsigned char *)&(positionNormalColorFogSizes) + 0))) {
                        *(undefined4 *)(vertexRecord + positionOffset + 8) = 0;
                      }
fillDefaultWComponent:
                      if (0xf < (*(unsigned char *)((unsigned char *)&(positionNormalColorFogSizes) + 0))) {
                        *(undefined4 *)(vertexRecord + positionOffset + 0xc) = 0x3f800000;
                      }
                    }
                    else {
                      if (hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining == 3) {
                        rawOperandWordC = commandCursor[3];
                        rawOperandWordA = commandCursor[2];
                        *(uint *)(vertexRecord + positionOffset) = *operands;
                        *(uint *)(vertexRecord + positionOffset + 4) = rawOperandWordA;
                        *(uint *)(vertexRecord + positionOffset + 8) = rawOperandWordC;
                        goto fillDefaultWComponent;
                      }
                      rawOperandWordC = commandCursor[4];
                      rawOperandWordA = commandCursor[2];
                      rawOperandWordB = commandCursor[3];
                      *(uint *)(vertexRecord + positionOffset) = *operands;
                      *(uint *)(vertexRecord + positionOffset + 0xc) = rawOperandWordC;
                      *(uint *)(vertexRecord + positionOffset + 4) = rawOperandWordA;
                      *(uint *)(vertexRecord + positionOffset + 8) = rawOperandWordB;
                    }
                    nextVertexIndex = vertexIndex + 1;
                    incomingCr4 = ((int)nextVertexIndex < (int)vertexCountRemainderThenBatchVertexCount) << 3 | ((int)vertexCountRemainderThenBatchVertexCount < (int)nextVertexIndex) << 2 |
                                (nextVertexIndex == vertexCountRemainderThenBatchVertexCount) << 1 | in_xer_so & 1;
                    if ((int)nextVertexIndex >= (int)vertexCountRemainderThenBatchVertexCount) goto switchD_0003b6b4_caseD_0;
                    goto copyVertexRecordToOutput;
                  case 5:
                    rawOperandWordD = commandCursor[3];
                    rawOperandWordC = commandCursor[2];
                    *(uint *)(vertexRecord + fixedAttribOffsets[1]) = *operands;
                    *(uint *)(vertexRecord + fixedAttribOffsets[1] + 8) = rawOperandWordD;
                    *(uint *)(vertexRecord + fixedAttribOffsets[1] + 4) = rawOperandWordC;
                    if ((*(unsigned char *)((unsigned char *)&(positionNormalColorFogSizes) + 2)) == '\x10') {
                      commandCursor[4] = 0x3f800000;
                    }
                    goto switchD_0003b6b4_caseD_0;
                  case 6:
                    rawOperandWordD = commandCursor[4];
                    rawOperandWordB = commandCursor[2];
                    rawOperandWordC = commandCursor[3];
                    *(uint *)(vertexRecord + fixedAttribOffsets[1]) = *operands;
                    *(uint *)(vertexRecord + fixedAttribOffsets[1] + 0xc) = rawOperandWordD;
                    *(uint *)(vertexRecord + fixedAttribOffsets[1] + 4) = rawOperandWordB;
                    *(uint *)(vertexRecord + fixedAttribOffsets[1] + 8) = rawOperandWordC;
                    goto switchD_0003b6b4_caseD_0;
                  case 7:
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = fixedAttribOffsets[0];
                    goto copyFourRawOperandWords;
                  case 8:
                  case 9:
                  case 10:
                  case 0xb:
                    nextFormatWord2ThenTexCoordR = 0;
                    nextFormatWord3ThenTexCoordQ = 0x3f800000;
                    nextFormatWord1ThenTexCoordT = 0;
                    nextFormatWord0ThenTexCoordS = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = *commandEntryPtr;
                    if (8 < hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) {
                      nextFormatWord1ThenTexCoordT = commandCursor[2];
                      hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = *commandEntryPtr;
                    }
                    if (9 < hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) {
                      nextFormatWord2ThenTexCoordR = commandCursor[3];
                      hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = *commandEntryPtr;
                    }
                    if (10 < hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) {
                      nextFormatWord3ThenTexCoordQ = commandCursor[4];
                    }
                    if ((*(unsigned char *)((unsigned char *)&(texCoordSizes0to3) + 0)) == '\x04') {
                      *(uint *)(vertexRecord + texCoordOffsets[0]) = nextFormatWord0ThenTexCoordS;
                    }
                    else if ((*(unsigned char *)((unsigned char *)&(texCoordSizes0to3) + 0)) == '\b') {
                      *(uint *)(vertexRecord + texCoordOffsets[0]) = nextFormatWord0ThenTexCoordS;
                      *(uint *)(vertexRecord + texCoordOffsets[0] + 4) = nextFormatWord1ThenTexCoordT;
                    }
                    else if ((*(unsigned char *)((unsigned char *)&(texCoordSizes0to3) + 0)) == '\f') {
                      *(uint *)(vertexRecord + texCoordOffsets[0]) = nextFormatWord0ThenTexCoordS;
                      *(uint *)(vertexRecord + texCoordOffsets[0] + 8) = nextFormatWord2ThenTexCoordR;
                      *(uint *)(vertexRecord + texCoordOffsets[0] + 4) = nextFormatWord1ThenTexCoordT;
                    }
                    else if ((*(unsigned char *)((unsigned char *)&(texCoordSizes0to3) + 0)) == '\x10') {
                      *(uint *)(vertexRecord + texCoordOffsets[0]) = nextFormatWord0ThenTexCoordS;
                      *(uint *)(vertexRecord + texCoordOffsets[0] + 0xc) = nextFormatWord3ThenTexCoordQ;
                      *(uint *)(vertexRecord + texCoordOffsets[0] + 4) = nextFormatWord1ThenTexCoordT;
                      *(uint *)(vertexRecord + texCoordOffsets[0] + 8) = nextFormatWord2ThenTexCoordR;
                    }
                    goto switchD_0003b6b4_caseD_0;
                  case 0xc:
                  case 0xd:
                  case 0xe:
                    nextFormatWord6ThenMultiTexCoordR = 0;
                    nextFormatWord7ThenMultiTexCoordQ = 0x3f800000;
                    nextFormatWord4ThenMultiTexCoordS = commandCursor[2];
                    nextFormatWord5ThenMultiTexCoordT = commandCursor[3];
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = *commandEntryPtr;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = texCoordOffsets[*operands];
                    if (0xc < attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) {
                      nextFormatWord6ThenMultiTexCoordR = commandCursor[4];
                      attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = *commandEntryPtr;
                    }
                    if (0xd < attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) {
                      nextFormatWord7ThenMultiTexCoordQ = commandCursor[5];
                    }
                    attribBytes = *(char *)((int)&texCoordSizes0to3 + *operands);
                    if (attribBytes == '\b') {
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = nextFormatWord4ThenMultiTexCoordS;
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = nextFormatWord5ThenMultiTexCoordT;
                    }
                    else if (attribBytes == '\f') {
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = nextFormatWord4ThenMultiTexCoordS;
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = nextFormatWord6ThenMultiTexCoordR;
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = nextFormatWord5ThenMultiTexCoordT;
                    }
                    else if (attribBytes == '\x10') {
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = nextFormatWord4ThenMultiTexCoordS;
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc) = nextFormatWord7ThenMultiTexCoordQ;
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = nextFormatWord5ThenMultiTexCoordT;
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = nextFormatWord6ThenMultiTexCoordR;
                    }
                    goto switchD_0003b6b4_caseD_0;
                  case 0xf:
                    attrib1fvX = 0;
                    attrib1fvW = 0x3f800000;
                    attrib1fvY = 0;
                    attrib1fvZ = 0;
                    attribIndex = *operands;
                    attrib1fvX = commandCursor[2];
                    attribBytes = attribSizes[attribIndex];
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    if (attribBytes == '\x04') {
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib1fvX;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib1fvX;
                      }
                      else {
                        if (attribBytes == '\f') {
                          *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib1fvX;
                        }
                        else {
                          if (attribBytes != '\x10') break;
                          *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib1fvX;
                          *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc) = 0x3f800000;
                        }
                        *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = 0;
                      }
                      *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = 0;
                    }
                    break;
                  case 0x10:
                    attrib1svW = 0x3f800000;
                    attrib1svX = 0.0;
                    attrib1svY = 0;
                    attrib1svZ = 0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleLow = (int)*(short *)(commandCursor + 2) ^ 0x80000000U;
                    intToDoubleHigh = 0x43300000;
                    convertedAttribYOrSingleX = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(commandCursor + 2) ^ 0x80000000U) -
                                   DOUBLE_00108d58);
                    attrib1svX = convertedAttribYOrSingleX;
                    if (attribBytes == '\x04') {
storeAttribSingleComponent:
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                      }
                      else {
                        if (attribBytes == '\f') {
                          *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                        }
                        else {
                          if (attribBytes != '\x10') break;
                          *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                          *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc) = 0x3f800000;
                        }
                        *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = 0;
                      }
                      *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = 0;
                    }
                    break;
                  case 0x11:
                    attrib1dvW = 0x3f800000;
                    attrib1dvX = 0.0;
                    attrib1dvY = 0;
                    attrib1dvZ = 0;
                    attribIndex = *operands;
                    attribBytes = attribSizes[attribIndex];
                    attrib1dvX = (float)*(double *)(commandCursor + 2);
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    if (attribBytes == '\x04') {
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib1dvX;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib1dvX;
                      }
                      else {
                        if (attribBytes == '\f') {
                          *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib1dvX;
                        }
                        else {
                          if (attribBytes != '\x10') goto testAttribIndexAfterFloatAttrib;
                          *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib1dvX;
                          *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc) = 0x3f800000;
                        }
                        *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = 0;
                      }
                      *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = 0;
                    }
                    goto testAttribIndexAfterFloatAttrib;
                  case 0x12:
                    attrib2fvW = 0x3f800000;
                    attrib2fvX = 0;
                    attrib2fvY = 0.0;
                    attrib2fvZ = 0;
                    attribIndex = *operands;
                    attrib2fvX = commandCursor[2];
                    attribBytes = attribSizes[attribIndex];
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    convertedAttribYOrSingleX = GH_U2F((unsigned int)(commandCursor[3]));
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    attrib2fvY = convertedAttribYOrSingleX;
                    if (attribBytes == '\x04') {
                      *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib2fvX;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib2fvX;
                      }
                      else {
                        if (attribBytes != '\f') {
                          if (attribBytes == '\x10') {
                            *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib2fvX;
                            *(undefined4 *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0xc) = 0x3f800000;
                            *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribYOrSingleX;
                            *(undefined4 *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = 0;
                          }
                          goto testAttribIndexAfterIntegerAttrib;
                        }
                        *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib2fvX;
                        *(undefined4 *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = 0;
                      }
storeAttribSecondComponent:
                      *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribYOrSingleX;
                    }
                    goto testAttribIndexAfterIntegerAttrib;
                  case 0x13:
                    attrib2svX = 0.0;
                    attrib2svY = 0.0;
                    attrib2svW = 0x3f800000;
                    attrib2svZ = 0;
                    attribIndex = *operands;
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    convertedAttribXOrW = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(commandCursor + 2) ^ 0x80000000) -
                                   DOUBLE_00108d58);
                    attrib2svX = convertedAttribXOrW;
                    intToDoubleLow = (int)*(short *)((int)commandCursor + 10) ^ 0x80000000;
                    attrib2svY = (float)((double)CONCAT44(0x43300000,intToDoubleLow) - DOUBLE_00108d58);
                    if (attribBytes == '\x04') {
storeAttribXForFourBytes:
                      intToDoubleHigh = 0x43300000;
                      *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = convertedAttribXOrW;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = convertedAttribXOrW;
                      }
                      else {
                        if (attribBytes != '\f') {
                          if (attribBytes == '\x10') {
                            *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = convertedAttribXOrW;
                            *(undefined4 *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0xc) = 0x3f800000;
                            *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = attrib2svY;
                            *(undefined4 *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = 0;
                          }
                          goto testAttribIndexAfterFloatAttrib;
                        }
                        *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = convertedAttribXOrW;
                        *(undefined4 *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = 0;
                      }
                      *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = attrib2svY;
                    }
                    goto testAttribIndexAfterFloatAttrib;
                  case 0x14:
                    attrib2dvW = 0x3f800000;
                    attrib2dvX = 0.0;
                    attrib2dvY = 0.0;
                    attrib2dvZ = 0;
                    attribIndex = *operands;
                    attrib2dvX = (float)*(double *)(commandCursor + 2);
                    attribBytes = attribSizes[attribIndex];
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attrib2dvY = (float)*(double *)(commandCursor + 4);
                    if (attribBytes == '\x04') {
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib2dvX;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib2dvX;
                      }
                      else {
                        if (attribBytes != '\f') {
                          if (attribBytes == '\x10') {
                            *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib2dvX;
                            *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc) = 0x3f800000;
                            *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = attrib2dvY;
                            *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = 0;
                          }
                          goto testAttribIndexAfterFloatAttrib;
                        }
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib2dvX;
                        *(undefined4 *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = 0;
                      }
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = attrib2dvY;
                    }
                    goto testAttribIndexAfterFloatAttrib;
                  case 0x15:
                    attrib3fvZ = 0.0;
                    attrib3fvY = 0.0;
                    attrib3fvW = 0x3f800000;
                    attribIndex = *operands;
                    convertedAttribXOrW = GH_U2F((unsigned int)(commandCursor[2]));
                    attrib3fvX = convertedAttribXOrW;
                    attribBytes = attribSizes[attribIndex];
                    convertedAttribYOrSingleX = GH_U2F((unsigned int)(commandCursor[3]));
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = attribOffsets[attribIndex];
                    attrib3fvY = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = GH_U2F((unsigned int)(commandCursor[4]));
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes;
                    attrib3fvZ = convertedAttribZOrShortY;
                    if (attribBytes == '\x04') {
                      *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = convertedAttribXOrW;
                    }
                    else if (attribBytes == '\b') {
storeAttribXYForEightBytes:
                      *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = convertedAttribXOrW;
storeAttribYAtOffset4:
                      *(float *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = convertedAttribYOrSingleX;
                    }
                    else {
                      if (attribBytes == '\f') goto storeAttribXYZForTwelveBytes;
joined_r0x0003c044:
                      if (attribBytes == '\x10') {
                        convertedAttribWOrZ = 1.0;
                        *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = convertedAttribXOrW;
storeAttribWZYForSixteenBytes:
                        *(float *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc) = convertedAttribWOrZ;
                        *(float *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = convertedAttribYOrSingleX;
                        *(float *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = convertedAttribZOrShortY;
                      }
                    }
                    goto testAttribIndexAfterFloatAttrib;
                  case 0x16:
                    attrib3svZ = 0.0;
                    attrib3svX = 0.0;
                    attrib3svY = 0.0;
                    attrib3svW = 0x3f800000;
                    attribIndex = *operands;
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes;
                    convertedAttribXOrW = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(commandCursor + 2) ^ 0x80000000) -
                                   DOUBLE_00108d58);
                    attrib3svX = convertedAttribXOrW;
                    convertedAttribYOrSingleX = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)((int)commandCursor + 10) ^ 0x80000000
                                                    ) - DOUBLE_00108d58);
                    attrib3svY = convertedAttribYOrSingleX;
                    intToDoubleLow = (int)*(short *)(commandCursor + 3) ^ 0x80000000U;
                    convertedAttribZOrShortY = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(commandCursor + 3) ^ 0x80000000U) -
                                   DOUBLE_00108d58);
                    attrib3svZ = convertedAttribZOrShortY;
                    if (attribBytes == '\x04') goto storeAttribXForFourBytes;
                    if (attribBytes == '\b') goto storeAttribXYForEightBytes;
                    if (attribBytes != '\f') goto joined_r0x0003c044;
storeAttribXYZForTwelveBytes:
                    *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = convertedAttribXOrW;
storeAttribZYAtOffsets:
                    *(float *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = convertedAttribZOrShortY;
                    *(float *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = convertedAttribYOrSingleX;
                    goto testAttribIndexAfterFloatAttrib;
                  case 0x17:
                    attrib3dvZ = 0.0;
                    attrib3dvX = 0.0;
                    attrib3dvY = 0.0;
                    attrib3dvW = 0x3f800000;
                    attribIndex = *operands;
                    convertedAttribYOrSingleX = (float)*(double *)(commandCursor + 2);
                    attribBytes = attribSizes[attribIndex];
                    attrib3dvX = convertedAttribYOrSingleX;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    convertedAttribZOrShortY = (float)*(double *)(commandCursor + 4);
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    attrib3dvY = convertedAttribZOrShortY;
                    convertedAttribWOrZ = (float)*(double *)(commandCursor + 6);
                    attrib3dvZ = convertedAttribWOrZ;
                    if (attribBytes == '\x04') {
storeAttrib3XForFourBytes:
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                    }
                    else if (attribBytes == '\b') {
storeAttrib3XYForEightBytes:
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
storeAttrib3SecondComponent:
                      *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribZOrShortY;
                    }
                    else {
                      if (attribBytes == '\f') goto storeAttrib3XYZForTwelveBytes;
                      if (attribBytes == '\x10') {
                        convertedAttribXOrW = 1.0;
storeAttrib3ForSixteenBytes:
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
storeAttrib3RemainingComponents:
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0xc) = convertedAttribXOrW;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribZOrShortY;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = convertedAttribWOrZ;
                      }
                    }
                    break;
                  case 0x18:
                    attrib4ubvZ = 0.0;
                    attrib4ubvW = 1.0;
                    attrib4ubvX = 0.0;
                    attrib4ubvY = 0.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    uintToFloatMagicA = 0x4b000000;
                    uintToFloatMagicB = 0x4b000000;
                    convertedAttribYOrSingleX = GH_U2F((unsigned int)((*(byte *)(commandCursor + 2) | 0x4b000000))) - 8388608.0;
                    attrib4ubvX = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = GH_U2F((unsigned int)((*(byte *)((int)commandCursor + 9) | 0x4b000000))) - 8388608.0;
                    attrib4ubvY = convertedAttribZOrShortY;
                    convertedAttribWOrZ = GH_U2F((unsigned int)((*(byte *)((int)commandCursor + 10) | 0x4b000000))) - 8388608.0;
                    attrib4ubvZ = convertedAttribWOrZ;
                    uintToFloatScratch = GH_U2F((unsigned int)((*(byte *)((int)commandCursor + 0xb) | 0x4b000000)));
                    convertedAttribXOrW = uintToFloatScratch - 8388608.0;
                    attrib4ubvW = convertedAttribXOrW;
                    if (attribBytes == '\x04') goto convertUshortAttribForFourBytes;
                    if (attribBytes == '\b') {
convertUintAttribForEightBytes:
                      uintToFloatMagicB = 0x4b000000;
                      uintToFloatMagicA = 0x4b000000;
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                      *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribZOrShortY;
                    }
                    else {
                      if (attribBytes != '\f') goto joined_r0x0003ca24;
convertUintAttribForTwelveBytes:
                      uintToFloatMagicB = 0x4b000000;
                      uintToFloatMagicA = 0x4b000000;
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                      *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = convertedAttribWOrZ;
                      *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribZOrShortY;
                    }
                    break;
                  case 0x19:
                    attrib4NubvZ = 0.0;
                    attrib4NubvW = 1.0;
                    attrib4NubvX = 0.0;
                    attrib4NubvY = 0.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    uintToFloatMagicA = 0x4b000000;
                    uintToFloatMagicB = 0x4b000000;
                    convertedAttribYOrSingleX = (GH_U2F((unsigned int)((*(byte *)(commandCursor + 2) | 0x4b000000))) - 8388608.0) *
                            FLOAT_00108e78;
                    attrib4NubvX = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = (GH_U2F((unsigned int)((*(byte *)((int)commandCursor + 9) | 0x4b000000))) - 8388608.0) *
                            FLOAT_00108e78;
                    attrib4NubvY = convertedAttribZOrShortY;
                    convertedAttribWOrZ = (GH_U2F((unsigned int)((*(byte *)((int)commandCursor + 10) | 0x4b000000))) - 8388608.0) *
                             FLOAT_00108e78;
                    attrib4NubvZ = convertedAttribWOrZ;
                    uintToFloatScratch = GH_U2F((unsigned int)((*(byte *)((int)commandCursor + 0xb) | 0x4b000000)));
                    convertedAttribXOrW = (uintToFloatScratch - 8388608.0) * FLOAT_00108e78;
                    attrib4NubvW = convertedAttribXOrW;
                    if (attribBytes == '\x04') goto convertNormalizedUshortAttribForFourBytes;
joined_r0x0003c9e4:
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    if (attribBytes == '\b') goto convertUintAttribForEightBytes;
                    if (attribBytes == '\f') goto convertUintAttribForTwelveBytes;
joined_r0x0003ca24:
                    uintToFloatMagicB = 0x4b000000;
                    uintToFloatMagicA = 0x4b000000;
                    if (attribBytes == '\x10') {
                      uintToFloatMagicB = 0x4b000000;
                      uintToFloatMagicA = 0x4b000000;
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                      *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0xc) = convertedAttribXOrW;
                      *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribZOrShortY;
                      *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = convertedAttribWOrZ;
                    }
                    break;
                  case 0x1a:
                    attrib4ivZ = 0.0;
                    attrib4ivX = 0.0;
                    attrib4ivY = 0.0;
                    attrib4ivW = 1.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    convertedAttribXOrW = (float)((double)CONCAT44(0x43300000,commandCursor[2] ^ 0x80000000) -
                                   DOUBLE_00108d58);
                    attrib4ivX = convertedAttribXOrW;
                    convertedAttribYOrSingleX = (float)((double)CONCAT44(0x43300000,commandCursor[3] ^ 0x80000000) -
                                   DOUBLE_00108d58);
                    attrib4ivY = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = (float)((double)CONCAT44(0x43300000,commandCursor[4] ^ 0x80000000) -
                                   DOUBLE_00108d58);
                    attrib4ivZ = convertedAttribZOrShortY;
                    intToDoubleLow = commandCursor[5] ^ 0x80000000;
                    convertedAttribWOrZ = (float)((double)CONCAT44(0x43300000,commandCursor[5] ^ 0x80000000) -
                                    DOUBLE_00108d58);
                    attrib4ivW = convertedAttribWOrZ;
                    if (attribBytes == '\x04') goto convertShortAttribForFourBytes;
                    if (attribBytes == '\b') goto convertShortAttribForEightBytes;
                    if (attribBytes == '\f') goto convertShortAttribForTwelveBytes;
                    goto joined_r0x0003ce1c;
                  case 0x1b:
                    attrib4NivZ = 0.0;
                    attrib4NivX = 0.0;
                    attrib4NivY = 0.0;
                    attrib4NivW = 1.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    attrib4NivX = (float)((double)CONCAT44(0x43300000,commandCursor[2] ^ 0x80000000) -
                                       DOUBLE_00108d58) * FLOAT_00108e68 + FLOAT_00108e6c;
                    attrib4NivY = (float)((double)CONCAT44(0x43300000,commandCursor[3] ^ 0x80000000) -
                                       DOUBLE_00108d58) * FLOAT_00108e68 + FLOAT_00108e6c;
                    attrib4NivZ = (float)((double)CONCAT44(0x43300000,commandCursor[4] ^ 0x80000000) -
                                       DOUBLE_00108d58) * FLOAT_00108e68 + FLOAT_00108e6c;
                    intToDoubleLow = commandCursor[5] ^ 0x80000000;
                    attrib4NivW = (float)((double)CONCAT44(0x43300000,commandCursor[5] ^ 0x80000000) -
                                       DOUBLE_00108d58) * FLOAT_00108e68 + FLOAT_00108e6c;
                    if (attribBytes == '\x04') {
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib4NivX;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib4NivX;
                        convertedAttribYOrSingleX = attrib4NivY;
                        goto storeAttribSecondComponent;
                      }
                      if (attribBytes == '\f') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib4NivX;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = attrib4NivZ;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = attrib4NivY;
                      }
                      else if (attribBytes == '\x10') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib4NivX;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0xc) = attrib4NivW;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = attrib4NivY;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = attrib4NivZ;
                      }
                    }
                    goto testAttribIndexAfterIntegerAttrib;
                  case 0x1c:
                    attrib4bvZ = 0.0;
                    attrib4bvX = 0.0;
                    attrib4bvY = 0.0;
                    attrib4bvW = 1.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    convertedAttribXOrW = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(char *)(commandCursor + 2) ^ 0x80000000) -
                                   DOUBLE_00108d58);
                    attrib4bvX = convertedAttribXOrW;
                    convertedAttribYOrSingleX = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(char *)((int)commandCursor + 9) ^ 0x80000000)
                                   - DOUBLE_00108d58);
                    attrib4bvY = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(char *)((int)commandCursor + 10) ^ 0x80000000)
                                   - DOUBLE_00108d58);
                    attrib4bvZ = convertedAttribZOrShortY;
                    intToDoubleLow = (int)*(char *)((int)commandCursor + 0xb) ^ 0x80000000;
                    convertedAttribWOrZ = (float)((double)CONCAT44(0x43300000,intToDoubleLow) - DOUBLE_00108d58);
                    attrib4bvW = convertedAttribWOrZ;
                    if (attribBytes == '\x04') goto convertShortAttribForFourBytes;
                    goto joined_r0x0003cddc;
                  case 0x1d:
                    attrib4NbvZ = 0.0;
                    attrib4NbvX = 0.0;
                    attrib4NbvY = 0.0;
                    attrib4NbvW = 1.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    attrib4NbvX = (float)((double)CONCAT44(0x43300000,
                                                         (int)*(char *)(commandCursor + 2) ^ 0x80000000) -
                                       DOUBLE_00108d58) * FLOAT_00108e60 + FLOAT_00108e64;
                    convertedAttribZOrShortY = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(char *)((int)commandCursor + 9) ^ 0x80000000)
                                   - DOUBLE_00108d58) * FLOAT_00108e60 + FLOAT_00108e64;
                    attrib4NbvY = convertedAttribZOrShortY;
                    convertedAttribWOrZ = (float)((double)CONCAT44(0x43300000,
                                                      (int)*(char *)((int)commandCursor + 10) ^ 0x80000000
                                                     ) - DOUBLE_00108d58) * FLOAT_00108e60 +
                             FLOAT_00108e64;
                    attrib4NbvZ = convertedAttribWOrZ;
                    intToDoubleLow = (int)*(char *)((int)commandCursor + 0xb) ^ 0x80000000;
                    convertedAttribXOrW = (float)((double)CONCAT44(0x43300000,intToDoubleLow) - DOUBLE_00108d58) *
                            FLOAT_00108e60 + FLOAT_00108e64;
                    attrib4NbvW = convertedAttribXOrW;
                    if (attribBytes == '\x04') {
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib4NbvX;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib4NbvX;
                        goto storeAttrib3SecondComponent;
                      }
                      if (attribBytes == '\f') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib4NbvX;
                        goto storeAttrib3ZYAtOffsets;
                      }
                      if (attribBytes == '\x10') {
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = attrib4NbvX;
                        goto storeAttrib3RemainingComponents;
                      }
                    }
                    break;
                  case 0x1e:
                    attrib4usvZ = 0.0;
                    attrib4usvW = 1.0;
                    attrib4usvX = 0.0;
                    attrib4usvY = 0.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    uintToFloatMagicA = 0x4b000000;
                    uintToFloatMagicB = 0x4b000000;
                    convertedAttribYOrSingleX = GH_U2F((unsigned int)((*(ushort *)(commandCursor + 2) | 0x4b000000))) - 8388608.0;
                    attrib4usvX = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = GH_U2F((unsigned int)((*(ushort *)((int)commandCursor + 10) | 0x4b000000))) - 8388608.0;
                    attrib4usvY = convertedAttribZOrShortY;
                    convertedAttribWOrZ = GH_U2F((unsigned int)((*(ushort *)(commandCursor + 3) | 0x4b000000))) - 8388608.0;
                    attrib4usvZ = convertedAttribWOrZ;
                    uintToFloatScratch = GH_U2F((unsigned int)((*(ushort *)((int)commandCursor + 0xe) | 0x4b000000)));
                    convertedAttribXOrW = uintToFloatScratch - 8388608.0;
                    attrib4usvW = convertedAttribXOrW;
                    if (attribBytes != '\x04') goto joined_r0x0003c9e4;
convertUshortAttribForFourBytes:
                    uintToFloatMagicB = 0x4b000000;
                    uintToFloatMagicA = 0x4b000000;
                    *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                    break;
                  case 0x1f:
                    attrib4NusvZ = 0.0;
                    attrib4NusvW = 1.0;
                    attrib4NusvX = 0.0;
                    attrib4NusvY = 0.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    uintToFloatMagicA = 0x4b000000;
                    uintToFloatMagicB = 0x4b000000;
                    convertedAttribYOrSingleX = (GH_U2F((unsigned int)((*(ushort *)(commandCursor + 2) | 0x4b000000))) - 8388608.0) *
                            FLOAT_00108e74;
                    attrib4NusvX = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = (GH_U2F((unsigned int)((*(ushort *)((int)commandCursor + 10) | 0x4b000000))) - 8388608.0) *
                            FLOAT_00108e74;
                    attrib4NusvY = convertedAttribZOrShortY;
                    convertedAttribWOrZ = (GH_U2F((unsigned int)((*(ushort *)(commandCursor + 3) | 0x4b000000))) - 8388608.0) *
                             FLOAT_00108e74;
                    attrib4NusvZ = convertedAttribWOrZ;
                    uintToFloatScratch = GH_U2F((unsigned int)((*(ushort *)((int)commandCursor + 0xe) | 0x4b000000)));
                    attrib4NusvW = (uintToFloatScratch - 8388608.0) * FLOAT_00108e74;
                    convertedAttribXOrW = attrib4NusvW;
                    if (attribBytes != '\x04') goto joined_r0x0003c9e4;
convertNormalizedUshortAttribForFourBytes:
                    uintToFloatMagicB = 0x4b000000;
                    uintToFloatMagicA = 0x4b000000;
                    *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
                    break;
                  case 0x20:
                    attrib4uivZ = 0.0;
                    attrib4uivX = 0.0;
                    attrib4uivY = 0.0;
                    attrib4uivW = 1.0;
                    attribIndex = *operands;
                    attribBytes = attribSizes[attribIndex];
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    convertedAttribXOrW = (float)((double)CONCAT44(0x43300000,commandCursor[2]) - DOUBLE_00108d70);
                    attrib4uivX = convertedAttribXOrW;
                    convertedAttribYOrSingleX = (float)((double)CONCAT44(0x43300000,commandCursor[3]) - DOUBLE_00108d70);
                    attrib4uivY = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = (float)((double)CONCAT44(0x43300000,commandCursor[4]) - DOUBLE_00108d70);
                    attrib4uivZ = convertedAttribZOrShortY;
                    intToDoubleLow = commandCursor[5];
                    convertedAttribWOrZ = (float)((double)CONCAT44(0x43300000,commandCursor[5]) - DOUBLE_00108d70);
                    attrib4uivW = convertedAttribWOrZ;
                    goto joined_r0x0003cdcc;
                  case 0x21:
                    attrib4NuivZ = 0.0;
                    attrib4NuivX = 0.0;
                    attrib4NuivY = 0.0;
                    attrib4NuivW = 1.0;
                    attribIndex = *operands;
                    attribBytes = attribSizes[attribIndex];
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    convertedAttribXOrW = (float)((double)CONCAT44(0x43300000,commandCursor[2]) - DOUBLE_00108d70) *
                            FLOAT_00108e6c;
                    attrib4NuivX = convertedAttribXOrW;
                    convertedAttribYOrSingleX = (float)((double)CONCAT44(0x43300000,commandCursor[3]) - DOUBLE_00108d70) *
                            FLOAT_00108e6c;
                    attrib4NuivY = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = (float)((double)CONCAT44(0x43300000,commandCursor[4]) - DOUBLE_00108d70) *
                            FLOAT_00108e6c;
                    attrib4NuivZ = convertedAttribZOrShortY;
                    intToDoubleLow = commandCursor[5];
                    convertedAttribWOrZ = (float)((double)CONCAT44(0x43300000,commandCursor[5]) - DOUBLE_00108d70) *
                             FLOAT_00108e6c;
                    attrib4NuivW = convertedAttribWOrZ;
                    if (attribBytes != '\x04') goto joined_r0x0003cddc;
                    *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribXOrW;
                    goto testAttribIndexAfterIntegerAttrib;
                  case 0x22:
                    attrib4fvZ = 0.0;
                    attrib4fvW = 1.0;
                    attrib4fvY = 0.0;
                    convertedAttribYOrSingleX = GH_U2F((unsigned int)(commandCursor[2]));
                    attribIndex = *operands;
                    attrib4fvX = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = GH_U2F((unsigned int)(commandCursor[3]));
                    attribBytes = attribSizes[attribIndex];
                    attrib4fvY = convertedAttribZOrShortY;
                    convertedAttribWOrZ = GH_U2F((unsigned int)(commandCursor[4]));
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attrib4fvZ = convertedAttribWOrZ;
                    convertedAttribXOrW = GH_U2F((unsigned int)(commandCursor[5]));
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    attrib4fvW = convertedAttribXOrW;
                    if (attribBytes == '\x04') goto storeAttribSingleComponent;
                    if (attribBytes == '\b') goto storeAttrib3XYForEightBytes;
                    if (attribBytes == '\f') goto storeAttrib3XYZForTwelveBytes;
joined_r0x0003d058:
                    if (attribBytes == '\x10') goto storeAttrib3ForSixteenBytes;
                    break;
                  case 0x23:
                    attrib4svZ = 0.0;
                    attrib4svX = 0.0;
                    attrib4svY = 0.0;
                    attrib4svW = 1.0;
                    attribIndex = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    convertedAttribXOrW = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(commandCursor + 2) ^ 0x80000000) -
                                   DOUBLE_00108d58);
                    attrib4svX = convertedAttribXOrW;
                    convertedAttribYOrSingleX = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)((int)commandCursor + 10) ^ 0x80000000
                                                    ) - DOUBLE_00108d58);
                    attrib4svY = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = (float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(commandCursor + 3) ^ 0x80000000) -
                                   DOUBLE_00108d58);
                    attrib4svZ = convertedAttribZOrShortY;
                    intToDoubleLow = (int)*(short *)((int)commandCursor + 0xe) ^ 0x80000000;
                    convertedAttribWOrZ = (float)((double)CONCAT44(0x43300000,intToDoubleLow) - DOUBLE_00108d58);
                    attrib4svW = convertedAttribWOrZ;
joined_r0x0003cdcc:
                    if (attribBytes == '\x04') {
convertShortAttribForFourBytes:
                      intToDoubleHigh = 0x43300000;
                      *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribXOrW;
                    }
                    else {
joined_r0x0003cddc:
                      attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                      if (attribBytes == '\b') {
convertShortAttribForEightBytes:
                        intToDoubleHigh = 0x43300000;
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribXOrW;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribYOrSingleX;
                      }
                      else if (attribBytes == '\f') {
convertShortAttribForTwelveBytes:
                        intToDoubleHigh = 0x43300000;
                        *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribXOrW;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = convertedAttribZOrShortY;
                        *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribYOrSingleX;
                      }
                      else {
joined_r0x0003ce1c:
                        intToDoubleHigh = 0x43300000;
                        if (attribBytes == '\x10') {
                          intToDoubleHigh = 0x43300000;
                          *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribXOrW;
                          *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0xc) = convertedAttribWOrZ;
                          *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribYOrSingleX;
                          *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = convertedAttribZOrShortY;
                        }
                      }
                    }
testAttribIndexAfterIntegerAttrib:
                    attribIndexIsZero = attribIndex == 0;
                    goto copyPositionIfAttribIndexZero;
                  case 0x24:
                    attrib4NsvZ = 0.0;
                    attrib4NsvX = 0.0;
                    attrib4NsvY = 0.0;
                    attrib4NsvW = 1.0;
                    attribIndex = *operands;
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = attribOffsets[attribIndex];
                    attribBytes = attribSizes[attribIndex];
                    intToDoubleHigh = 0x43300000;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes;
                    attrib4NsvX = (float)((double)CONCAT44(0x43300000,commandCursor[2]) - DOUBLE_00108d70) *
                               FLOAT_00108e70 + FLOAT_00108e74;
                    convertedAttribYOrSingleX = (float)((double)CONCAT44(0x43300000,commandCursor[3]) - DOUBLE_00108d70) *
                            FLOAT_00108e70 + FLOAT_00108e74;
                    attrib4NsvY = convertedAttribYOrSingleX;
                    convertedAttribZOrShortY = (float)((double)CONCAT44(0x43300000,commandCursor[4]) - DOUBLE_00108d70) *
                            FLOAT_00108e70 + FLOAT_00108e74;
                    attrib4NsvZ = convertedAttribZOrShortY;
                    intToDoubleLow = commandCursor[5];
                    convertedAttribWOrZ = (float)((double)CONCAT44(0x43300000,commandCursor[5]) - DOUBLE_00108d70) *
                             FLOAT_00108e70 + FLOAT_00108e74;
                    attrib4NsvW = convertedAttribWOrZ;
                    if (attribBytes == '\x04') {
                      *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = attrib4NsvX;
                    }
                    else {
                      if (attribBytes == '\b') {
                        *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = attrib4NsvX;
                        goto storeAttribYAtOffset4;
                      }
                      if (attribBytes == '\f') {
                        *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = attrib4NsvX;
                        goto storeAttribZYAtOffsets;
                      }
                      if (attribBytes == '\x10') {
                        *(float *)(vertexRecord + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) = attrib4NsvX;
                        goto storeAttribWZYForSixteenBytes;
                      }
                    }
testAttribIndexAfterFloatAttrib:
                    attribIndexIsZero = attribIndex == 0;
                    goto copyPositionIfAttribIndexZero;
                  case 0x25:
                    attrib4dvZ = 0.0;
                    attrib4dvW = 1.0;
                    attrib4dvX = 0.0;
                    attrib4dvY = 0.0;
                    attribIndex = *operands;
                    convertedAttribYOrSingleX = (float)*(double *)(commandCursor + 2);
                    attribBytes = attribSizes[attribIndex];
                    attrib4dvX = convertedAttribYOrSingleX;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribOffsets[attribIndex];
                    convertedAttribZOrShortY = (float)*(double *)(commandCursor + 4);
                    attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining;
                    attrib4dvY = convertedAttribZOrShortY;
                    convertedAttribWOrZ = (float)*(double *)(commandCursor + 6);
                    attrib4dvZ = convertedAttribWOrZ;
                    convertedAttribXOrW = (float)*(double *)(commandCursor + 8);
                    attrib4dvW = convertedAttribXOrW;
                    if (attribBytes == '\x04') goto storeAttrib3XForFourBytes;
                    if (attribBytes == '\b') goto storeAttrib3XYForEightBytes;
                    if (attribBytes != '\f') goto joined_r0x0003d058;
storeAttrib3XYZForTwelveBytes:
                    *(float *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = convertedAttribYOrSingleX;
storeAttrib3ZYAtOffsets:
                    *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 8) = convertedAttribWOrZ;
                    *(float *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 4) = convertedAttribZOrShortY;
                    break;
                  case 0x26:
                    operandCopyCount = *operands;
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = 0;
                    if (0 < (int)operandCopyCount) {
                      do {
                        attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 1;
                        *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining * 4 + fixedAttribOffsets[4]) = commandCursor[hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 2];
                        operandCopyCount = *operands;
                        hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes;
                      } while (attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes < (int)operandCopyCount);
                    }
                    if ((int)operandCopyCount < (int)(uint)(attribSizes[0] >> 2)) {
                      dstCursor = (undefined4 *)(vertexRecord + operandCopyCount * 4 + fixedAttribOffsets[4]);
                      do {
                        *dstCursor = 0;
                        operandCopyCount = operandCopyCount + 1;
                        dstCursor = dstCursor + 1;
                      } while ((int)operandCopyCount < (int)(uint)(attribSizes[0] >> 2));
                    }
                    goto switchD_0003b6b4_caseD_0;
                  case 0x27:
                    *(uint *)(vertexRecord + fixedAttribOffsets[2]) = *operands;
                    goto switchD_0003b6b4_caseD_0;
                  case 0x28:
                    hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = fixedAttribOffsets[3];
copyFourRawOperandWords:
                    rawOperandWordD = commandCursor[3];
                    rawOperandWordC = commandCursor[2];
                    *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining) = *operands;
                    *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 8) = rawOperandWordD;
                    *(uint *)(vertexRecord + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4) = rawOperandWordC;
                    goto switchD_0003b6b4_caseD_0;
                  }
                  attribIndexIsZero = attribIndex == 0;
copyPositionIfAttribIndexZero:
                  if (attribIndexIsZero) {
                    nextVertexIndexForCompare = vertexIndex + 1;
                    incomingCr4 = ((int)nextVertexIndexForCompare < (int)vertexCountRemainderThenBatchVertexCount) << 3 | ((int)vertexCountRemainderThenBatchVertexCount < (int)nextVertexIndexForCompare) << 2 |
                                (nextVertexIndexForCompare == vertexCountRemainderThenBatchVertexCount) << 1 | in_xer_so & 1;
copyVertexRecordToOutput:
                    _memcpy(vertexRecord + positionOffset + (uint)(*(unsigned char *)((unsigned char *)&(positionNormalColorFogSizes) + 0)),vertexRecord,positionOffset);
                    nextVertexIndex = vertexIndex + 1;
                  }
switchD_0003b6b4_caseD_0:
                  if ((undefined *)commandEntryPtr[1] == PTR__glWeightARB_ListExec_0011214c) {
                    commandCursor = commandCursor + commandCursor[1] + 2;
                  }
                  else {
                    commandCursor = (uint *)((int)commandCursor + *(int *)(commandSizeTable + loopIndex * 4));
                  }
                  loopIndex = loopIndex + 1;
                  if (!(bool)(incomingCr4 >> 3)) break;
                  positionSize = positionNormalColorFogSizes >> 0x18;
                  vertexIndex = nextVertexIndex;
                } while( true );
              }
              if (!(bool)((byte)(savedConditionBits >> 0x1d) & 1)) {
                _memcpy(carryVertexCopy,vertexRecord,positionOffset);
              }
              noVerticesLeft = (bool)((incomingCr3 & 2) >> 1);
            }
            commandFunc = (undefined *)*commandCursor;
            commandEntry = 0;
            hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = *(int *)(((uint)commandFunc & 0x7c) + _gleDisplayListFunctionHash);
            while ((hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining != 0 && (commandEntry = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining, commandFunc != *(undefined **)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4)))) {
              commandEntry = *(int *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc);
              hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = commandEntry;
            }
            if ((commandFunc != PTR__glEnd_ListExec_0011212c) && (loopIndex < commandCount)) {
              srcCursor2 = (int *)(loopIndex * 4 + commandSizeTable);
              do {
                if ((commandEntry == 0) ||
                   (*(undefined **)(commandEntry + 4) != PTR__glWeightARB_ListExec_0011214c)) {
                  commandCursor = (uint *)((int)commandCursor + *srcCursor2);
                }
                else {
                  commandCursor = commandCursor + commandCursor[1] + 2;
                }
                commandFunc = (undefined *)*commandCursor;
                commandEntry = 0;
                hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = *(int *)(((uint)commandFunc & 0x7c) + _gleDisplayListFunctionHash);
                while ((hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining != 0 && (commandEntry = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining, commandFunc != *(undefined **)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 4)))) {
                  commandEntry = *(int *)(hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 0xc);
                  hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = commandEntry;
                }
                loopIndex = loopIndex + 1;
                srcCursor2 = srcCursor2 + 1;
              } while ((commandFunc != PTR__glEnd_ListExec_0011212c) && (loopIndex < commandCount));
            }
            if ((commandFunc == PTR__glEnd_ListExec_0011212c) && (loopIndex < commandCount)) {
              if ((commandEntry == 0) ||
                 (*(undefined **)(commandEntry + 4) != PTR__glWeightARB_ListExec_0011214c)) {
                commandCursor = (uint *)((int)commandCursor + *(int *)(commandSizeTable + loopIndex * 4));
              }
              else {
                commandCursor = commandCursor + commandCursor[1] + 2;
              }
              loopIndex = loopIndex + 1;
            }
            if (!(bool)((byte)(savedConditionBits >> 0x1d) & 1)) {
              _free(carryVertexCopy);
            }
          }
          else {
            if (commandFunc != PTR__glDrawArraysOrElements_ListExec_00112144) {
              if (((commandFunc == PTR__glCallList_ListExec_00112138) ||
                  (commandFunc == PTR__glBindVertexArrayEXT_ListExec_00112134)) ||
                 (commandFunc == PTR__glVertexArrayParameteriEXT_ListExec_00112130)) {
                if (varBlockBase != (uint *)0x0) {
                  ((void (*)())_CloseCurrentVAR)(glContext,varRecordOffset,varRecordStart,&varBlockBase,&varBytesRemaining);
                  commandFunc = (undefined *)*commandCursor;
                }
                payloadBytes = *(int *)(loopIndex * 4 + commandSizeTable) - 4;
                attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = _gleAddListItem(glContext,commandFunc,payloadBytes);
                hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = 0;
                for (payloadBytes = payloadBytes >> 2; payloadBytes != 0; payloadBytes = payloadBytes - 1) {
                  *(uint *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining * 4) = commandCursor[hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 1];
                  hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 1;
                }
                goto checkCommandEntryVariableLength;
              }
              payloadBytes = *(int *)(loopIndex * 4 + commandSizeTable) - 4;
              attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = _gleAddListItem(glContext,commandFunc,payloadBytes);
              hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = 0;
              for (payloadBytes = payloadBytes >> 2; payloadBytes != 0; payloadBytes = payloadBytes - 1) {
                *(uint *)(attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining * 4) = commandCursor[hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 1];
                hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining + 1;
              }
              if (commandEntry != 0) {
                isVariableLengthCommand = *(undefined **)(commandEntry + 4) == PTR__glWeightARB_ListExec_0011214c;
                goto testVariableLengthCommand;
              }
              goto advanceByFixedCommandSize;
            }
            hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = 0x2c;
            attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes = commandCursor[7] * commandCursor[8];
            if (varBytesRemaining < attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0x2c) {
              hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = 0x40;
              if (varBlockBase != (uint *)0x0) {
                ((void (*)())_CloseCurrentVAR)(glContext,varRecordOffset,varRecordStart,&varBlockBase,&varBytesRemaining);
              }
              varListRecord = (int *)((int (*)())_gleAddListItemWithFree)(glContext,
                                          PTR__gleSetupAndDrawArraysOrElementsOutOfLine_ListExec_00112140
                                          ,0x10,PTR__gleOptimizedListFreeFunc_00110ccc,4);
              varBytesRemaining = attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0x40;
              varRecordOffset = (int)varListRecord - *(int *)(glContext + 0x53e8);
              if (varBytesRemaining < 0x100001) {
                varBytesRemaining = 0x100000;
                vmBlockSize = 0x100000;
              }
              else {
                vmBlockSize = (uint)(((unsigned char *)0x0000103f) + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes) & 0xfffff000;
              }
              _vm_allocate(*(vm_map_t *)PTR_00112034,(vm_address_t *)&varBlockBase,vmBlockSize,1);
              *varListRecord = (int)varBlockBase;
              varBlockBase[3] = vmBlockSize;
              *(undefined4 *)*varListRecord = 4;
              *(uint *)*varListRecord = *(uint *)*varListRecord | 2;
              varRecordStart = (uint *)(*varListRecord + 0x14);
              varWriteCursor = varBlockBase;
            }
            else {
              listRecord2 = (int *)_gleAddListItem(glContext,
                                               PTR__gleDrawArraysOrElementsOutOfLine_ListExec_0011213c
                                               ,8);
              *listRecord2 = (int)listRecord2 + (-varRecordOffset - *(int *)(glContext + 0x53e8));
              listRecord2[1] = (int)varRecordStart - (int)varBlockBase;
            }
            varBytesRemaining = varBytesRemaining - (attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining);
            varWriteCursor = (uint *)((int)varWriteCursor + attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining);
            _memcpy(varRecordStart,commandCursor + 6,attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes + 0x2c);
            if ((commandEntry == 0) || (*(undefined **)(commandEntry + 4) != PTR__glWeightARB_ListExec_0011214c)
               ) {
              commandCursor = (uint *)((int)commandCursor + *(int *)(commandSizeTable + loopIndex * 4));
            }
            else {
advanceByVariableLength:
              commandCursor = commandCursor + commandCursor[1] + 2;
            }
nextCommandInList:
            loopIndex = loopIndex + 1;
          }
          varRecordStart = varWriteCursor;
        } while (loopIndex < commandCount);
      }
      if (varBlockBase != (uint *)0x0) {
        ((void (*)())_CloseCurrentVAR)(glContext,varRecordOffset,varWriteCursor,&varBlockBase,&varBytesRemaining);
      }
      sharedState = *(int *)(glContext + 0x5148);
      *(undefined4 *)(glContext + 0x5408) = 0;
      displayListHashTable = sharedState + 0x300c;
      if (*(char *)(sharedState + 0x8024) != '\0') {
        _pthread_mutex_lock(sharedState + 0x8028);
      }
      glContextPtr53e8 = *(int *)(glContext + 0x53e8);
      isHashName = ((int (*)())_gleIsHashName)(displayListHashTable,*(undefined4 *)(glContextPtr53e8 + 4));
      if (isHashName == 0) {
        _gleAddHashNameAndObject(glContext,displayListHashTable,glContextPtr53e8);
      }
      else {
        removedObject = _gleRemoveHashObject(displayListHashTable,*(undefined4 *)(glContextPtr53e8 + 4));
        if ((removedObject != 0) &&
           (hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining = *(int *)(removedObject + 8) + -1, *(int *)(removedObject + 8) = hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining, hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining == 0)) {
          if (*(int *)(removedObject + 0x14) != 0) {
            _free(*(int *)(removedObject + 0x14));
          }
          _free(removedObject);
        }
        _gleAddHashObject(displayListHashTable,glContextPtr53e8);
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
    }
  }
  return;
}

/* _gliCompDispatchTable @ 0x3d6d4 (22328 bytes) */
int _gliCompDispatchTable(glContext)
  int glContext;
{
  uint emptySlotMask;
  
  emptySlotMask = -(uint)(**(int **)(glContext + 0x4684) == 0);
  *(undefined **)(*(uint *)(glContext + 0x4680) & emptySlotMask | (uint)*(int **)(glContext + 0x4684) & ~emptySlotMask)
       = PTR__glAccum_Comp_001133cc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 4) == 0);
  *(undefined **)((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 4)
       = PTR__glAlphaFunc_Comp_001133c8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xc) =
       PTR__glArrayElement_Comp_001133c4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x10) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x10) =
       PTR__glBegin_Comp_001122e4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x14) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x14) =
       PTR__glBindTexture_Comp_001133c0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x18) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x18) =
       PTR__glBitmap_Comp_001133bc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x1c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x1c) =
       PTR__glBlendFunc_Comp_001133b8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x20) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x20) =
       PTR__glCallList_Comp_001133b4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x24) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x24) =
       PTR__glCallLists_Comp_001133b0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x28) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x28) =
       PTR__glClear_Comp_001133ac;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2c) =
       PTR__glClearAccum_Comp_001133a8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x30) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x30) =
       PTR__glClearColor_Comp_001133a4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x34) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x34) =
       PTR__glClearDepth_Comp_001133a0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x38) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x38) =
       PTR__glClearIndex_Comp_0011339c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3c) =
       PTR__glClearStencil_Comp_00113398;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x40) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x40) =
       PTR__glClipPlane_Comp_00113394;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x44) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x44) =
       PTR__glColor3b_Comp_00113390;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x48) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x48) =
       PTR__glColor3bv_Comp_0011338c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4c) =
       PTR__glColor3d_Comp_00113388;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x50) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x50) =
       PTR__glColor3dv_Comp_00113384;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x54) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x54) =
       PTR__glColor3f_Comp_00113380;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x58) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x58) =
       PTR__glColor3fv_Comp_0011337c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5c) =
       PTR__glColor3i_Comp_00113378;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x60) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x60) =
       PTR__glColor3iv_Comp_00113374;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 100) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 100) =
       PTR__glColor3s_Comp_00113370;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x68) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x68) =
       PTR__glColor3sv_Comp_0011336c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6c) =
       PTR__glColor3ub_Comp_00113368;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x70) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x70) =
       PTR__glColor3ubv_Comp_00113364;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x74) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x74) =
       PTR__glColor3ui_Comp_00113360;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x78) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x78) =
       PTR__glColor3uiv_Comp_0011335c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7c) =
       PTR__glColor3us_Comp_00113358;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x80) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x80) =
       PTR__glColor3usv_Comp_00113354;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x84) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x84) =
       PTR__glColor4b_Comp_00113350;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x88) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x88) =
       PTR__glColor4bv_Comp_0011334c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8c) =
       PTR__glColor4d_Comp_00113348;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x90) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x90) =
       PTR__glColor4dv_Comp_00113344;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x94) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x94) =
       PTR__glColor4f_Comp_00113340;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x98) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x98) =
       PTR__glColor4fv_Comp_0011333c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x9c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x9c) =
       PTR__glColor4i_Comp_00113338;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa0) =
       PTR__glColor4iv_Comp_00113334;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa4) =
       PTR__glColor4s_Comp_00113330;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa8) =
       PTR__glColor4sv_Comp_0011332c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xac) =
       PTR__glColor4ub_Comp_00113328;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xb0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xb0) =
       PTR__glColor4ubv_Comp_00113324;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xb4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xb4) =
       PTR__glColor4ui_Comp_00113320;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xb8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xb8) =
       PTR__glColor4uiv_Comp_0011331c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xbc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xbc) =
       PTR__glColor4us_Comp_00113318;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xc0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xc0) =
       PTR__glColor4usv_Comp_00113314;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xc4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xc4) =
       PTR__glColorMask_Comp_00113310;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 200) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 200) =
       PTR__glColorMaterial_Comp_0011330c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xd0) =
       PTR__glCopyPixels_Comp_00113308;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xd4) =
       PTR__glCopyTexImage1D_Comp_00113304;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xd8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xd8) =
       PTR__glCopyTexImage2D_Comp_00113300;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xdc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xdc) =
       PTR__glCopyTexSubImage1D_Comp_001132fc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xe0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xe0) =
       PTR__glCopyTexSubImage2D_Comp_001132f8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xe4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xe4) =
       PTR__glCullFace_Comp_001132f4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xf0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xf0) =
       PTR__glDepthFunc_Comp_001132f0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xf4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xf4) =
       PTR__glDepthMask_Comp_001132ec;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xf8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xf8) =
       PTR__glDepthRange_Comp_001132e8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xfc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xfc) =
       PTR__glDisable_Comp_001132e4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x104) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x104) =
       PTR__glDrawArrays_Comp_001132e0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x108) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x108) =
       PTR__glDrawBuffer_Comp_001132dc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x10c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x10c) =
       PTR__glDrawElements_Comp_001132d8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x110) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x110) =
       PTR__glDrawPixels_Comp_001132d4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x114) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x114) =
       PTR__glEdgeFlag_Comp_001132d0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x11c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x11c) =
       PTR__glEdgeFlagv_Comp_001132cc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x120) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x120) =
       PTR__glEnable_Comp_001132c8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x128) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x128) =
       PTR__glEnd_Comp_00112388;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x130) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x130) =
       PTR__glEvalCoord1d_Comp_001132c4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x134) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x134) =
       PTR__glEvalCoord1dv_Comp_001132c0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x138) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x138) =
       PTR__glEvalCoord1f_Comp_001132bc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x13c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x13c) =
       PTR__glEvalCoord1fv_Comp_001132b8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x140) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x140) =
       PTR__glEvalCoord2d_Comp_001132b4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x144) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x144) =
       PTR__glEvalCoord2dv_Comp_001132b0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x148) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x148) =
       PTR__glEvalCoord2f_Comp_001132ac;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x14c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x14c) =
       PTR__glEvalCoord2fv_Comp_001132a8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x150) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x150) =
       PTR__glEvalMesh1_Comp_001132a4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x154) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x154) =
       PTR__glEvalMesh2_Comp_001132a0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x158) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x158) =
       PTR__glEvalPoint1_Comp_0011329c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x15c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x15c) =
       PTR__glEvalPoint2_Comp_00113298;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x16c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x16c) =
       PTR__glFogf_Comp_00113294;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x170) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x170) =
       PTR__glFogfv_Comp_00113290;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x174) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x174) =
       PTR__glFogi_Comp_0011328c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x178) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x178) =
       PTR__glFogiv_Comp_00113288;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x17c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x17c) =
       PTR__glFrontFace_Comp_00113284;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x180) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x180) =
       PTR__glFrustum_Comp_00113280;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x200) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x200) =
       PTR__glHint_Comp_0011327c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x204) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x204) =
       PTR__glIndexMask_Comp_00113278;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x20c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x20c) =
       PTR__glIndexd_Comp_00113274;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x210) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x210) =
       PTR__glIndexdv_Comp_00113270;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x214) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x214) =
       PTR__glIndexf_Comp_0011326c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x218) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x218) =
       PTR__glIndexfv_Comp_00113268;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x21c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x21c) =
       PTR__glIndexi_Comp_00113264;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x220) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x220) =
       PTR__glIndexiv_Comp_00113260;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x224) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x224) =
       PTR__glIndexs_Comp_0011325c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x228) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x228) =
       PTR__glIndexsv_Comp_00113258;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x22c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x22c) =
       PTR__glIndexub_Comp_00113254;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x230) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x230) =
       PTR__glIndexubv_Comp_00113250;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x234) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x234) =
       PTR__glInitNames_Comp_0011324c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x248) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x248) =
       PTR__glLightModelf_Comp_00113248;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x24c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x24c) =
       PTR__glLightModelfv_Comp_00113244;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x250) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x250) =
       PTR__glLightModeli_Comp_00113240;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x254) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x254) =
       PTR__glLightModeliv_Comp_0011323c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 600) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 600) =
       PTR__glLightf_Comp_00113238;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x25c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x25c) =
       PTR__glLightfv_Comp_00113234;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x260) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x260) =
       PTR__glLighti_Comp_00113230;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x264) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x264) =
       PTR__glLightiv_Comp_0011322c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x268) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x268) =
       PTR__glLineStipple_Comp_00113228;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x26c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x26c) =
       PTR__glLineWidth_Comp_00113224;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x270) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x270) =
       PTR__glListBase_Comp_00113220;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x274) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x274) =
       PTR__glLoadIdentity_Comp_0011321c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x278) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x278) =
       PTR__glLoadMatrixd_Comp_00113218;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x27c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x27c) =
       PTR__glLoadMatrixf_Comp_00113214;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x280) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x280) =
       PTR__glLoadName_Comp_00113210;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x284) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x284) =
       PTR__glLogicOp_Comp_0011320c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x288) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x288) =
       PTR__glMap1d_Comp_00113208;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x28c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x28c) =
       PTR__glMap1f_Comp_00113204;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x290) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x290) =
       PTR__glMap2d_Comp_00113200;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x294) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x294) =
       PTR__glMap2f_Comp_001131fc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x298) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x298) =
       PTR__glMapGrid1d_Comp_001131f8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x29c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x29c) =
       PTR__glMapGrid1f_Comp_001131f4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2a0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2a0) =
       PTR__glMapGrid2d_Comp_001131f0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2a4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2a4) =
       PTR__glMapGrid2f_Comp_001131ec;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2a8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2a8) =
       PTR__glMaterialf_Comp_001131e8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2ac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2ac) =
       PTR__glMaterialfv_Comp_001131e4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2b0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2b0) =
       PTR__glMateriali_Comp_001131e0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2b4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2b4) =
       PTR__glMaterialiv_Comp_001131dc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2b8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2b8) =
       PTR__glMatrixMode_Comp_001131d8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 700) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 700) =
       PTR__glMultMatrixd_Comp_001131d4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2c0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2c0) =
       PTR__glMultMatrixf_Comp_001131d0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2c8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2c8) =
       PTR__glNormal3b_Comp_001131cc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2cc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2cc) =
       PTR__glNormal3bv_Comp_001131c8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2d0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2d0) =
       PTR__glNormal3d_Comp_001131c4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2d4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2d4) =
       PTR__glNormal3dv_Comp_001131c0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2d8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2d8) =
       PTR__glNormal3f_Comp_001131bc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2dc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2dc) =
       PTR__glNormal3fv_Comp_001131b8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2e0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2e0) =
       PTR__glNormal3i_Comp_001131b4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2e4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2e4) =
       PTR__glNormal3iv_Comp_001131b0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2e8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2e8) =
       PTR__glNormal3s_Comp_001131ac;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2ec) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2ec) =
       PTR__glNormal3sv_Comp_001131a8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2f4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2f4) =
       PTR__glOrtho_Comp_001131a4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2f8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2f8) =
       PTR__glPassThrough_Comp_001131a0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x2fc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x2fc) =
       PTR__glPixelMapfv_Comp_0011319c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x300) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x300) =
       PTR__glPixelMapuiv_Comp_00113198;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x304) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x304) =
       PTR__glPixelMapusv_Comp_00113194;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x310) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x310) =
       PTR__glPixelTransferf_Comp_00113190;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x314) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x314) =
       PTR__glPixelTransferi_Comp_0011318c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x318) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x318) =
       PTR__glPixelZoom_Comp_00113188;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x31c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x31c) =
       PTR__glPointSize_Comp_00113184;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 800) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 800) =
       PTR__glPolygonMode_Comp_00113180;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x324) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x324) =
       PTR__glPolygonOffset_Comp_0011317c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x328) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x328) =
       PTR__glPolygonStipple_Comp_00113178;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x32c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x32c) =
       PTR__glPopAttrib_Comp_00113174;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x334) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x334) =
       PTR__glPopMatrix_Comp_00113170;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x338) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x338) =
       PTR__glPopName_Comp_0011316c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x33c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x33c) =
       PTR__glPrioritizeTextures_Comp_00113168;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x340) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x340) =
       PTR__glPushAttrib_Comp_00113164;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x348) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x348) =
       PTR__glPushMatrix_Comp_00113160;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x34c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x34c) =
       PTR__glPushName_Comp_0011315c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x350) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x350) =
       PTR__glRasterPos2d_Comp_00113158;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x354) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x354) =
       PTR__glRasterPos2dv_Comp_00113154;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x358) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x358) =
       PTR__glRasterPos2f_Comp_00113150;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x35c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x35c) =
       PTR__glRasterPos2fv_Comp_0011314c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x360) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x360) =
       PTR__glRasterPos2i_Comp_00113148;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x364) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x364) =
       PTR__glRasterPos2iv_Comp_00113144;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x368) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x368) =
       PTR__glRasterPos2s_Comp_00113140;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x36c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x36c) =
       PTR__glRasterPos2sv_Comp_0011313c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x370) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x370) =
       PTR__glRasterPos3d_Comp_00113138;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x374) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x374) =
       PTR__glRasterPos3dv_Comp_00113134;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x378) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x378) =
       PTR__glRasterPos3f_Comp_00113130;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x37c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x37c) =
       PTR__glRasterPos3fv_Comp_0011312c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x380) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x380) =
       PTR__glRasterPos3i_Comp_00113128;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 900) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 900) =
       PTR__glRasterPos3iv_Comp_00113124;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x388) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x388) =
       PTR__glRasterPos3s_Comp_00113120;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x38c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x38c) =
       PTR__glRasterPos3sv_Comp_0011311c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x390) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x390) =
       PTR__glRasterPos4d_Comp_00113118;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x394) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x394) =
       PTR__glRasterPos4dv_Comp_00113114;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x398) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x398) =
       PTR__glRasterPos4f_Comp_00113110;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x39c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x39c) =
       PTR__glRasterPos4fv_Comp_0011310c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3a0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3a0) =
       PTR__glRasterPos4i_Comp_00113108;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3a4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3a4) =
       PTR__glRasterPos4iv_Comp_00113104;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3a8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3a8) =
       PTR__glRasterPos4s_Comp_00113100;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3ac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3ac) =
       PTR__glRasterPos4sv_Comp_001130fc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3b0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3b0) =
       PTR__glReadBuffer_Comp_001130f8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3b8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3b8) =
       PTR__glRectd_Comp_001130f4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3bc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3bc) =
       PTR__glRectdv_Comp_001130f0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3c0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3c0) =
       PTR__glRectf_Comp_001130ec;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3c4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3c4) =
       PTR__glRectfv_Comp_001130e8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3c8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3c8) =
       PTR__glRecti_Comp_001130e4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3cc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3cc) =
       PTR__glRectiv_Comp_001130e0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3d0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3d0) =
       PTR__glRects_Comp_001130dc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3d4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3d4) =
       PTR__glRectsv_Comp_001130d8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3dc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3dc) =
       PTR__glRotated_Comp_001130d4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3e0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3e0) =
       PTR__glRotatef_Comp_001130d0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3e4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3e4) =
       PTR__glScaled_Comp_001130cc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 1000) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 1000) =
       PTR__glScalef_Comp_001130c8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3ec) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3ec) =
       PTR__glScissor_Comp_001130c4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3f4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3f4) =
       PTR__glShadeModel_Comp_001130c0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3f8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3f8) =
       PTR__glStencilFunc_Comp_001130bc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x3fc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x3fc) =
       PTR__glStencilMask_Comp_001130b8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x400) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x400) =
       PTR__glStencilOp_Comp_001130b4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x404) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x404) =
       PTR__glTexCoord1d_Comp_001130b0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x408) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x408) =
       PTR__glTexCoord1dv_Comp_001130ac;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x40c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x40c) =
       PTR__glTexCoord1f_Comp_001130a8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x410) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x410) =
       PTR__glTexCoord1fv_Comp_001130a4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x414) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x414) =
       PTR__glTexCoord1i_Comp_001130a0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x418) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x418) =
       PTR__glTexCoord1iv_Comp_0011309c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x41c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x41c) =
       PTR__glTexCoord1s_Comp_00113098;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x420) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x420) =
       PTR__glTexCoord1sv_Comp_00113094;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x424) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x424) =
       PTR__glTexCoord2d_Comp_00113090;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x428) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x428) =
       PTR__glTexCoord2dv_Comp_0011308c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x42c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x42c) =
       PTR__glTexCoord2f_Comp_00113088;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x430) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x430) =
       PTR__glTexCoord2fv_Comp_00113084;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x434) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x434) =
       PTR__glTexCoord2i_Comp_00113080;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x438) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x438) =
       PTR__glTexCoord2iv_Comp_0011307c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x43c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x43c) =
       PTR__glTexCoord2s_Comp_00113078;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x440) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x440) =
       PTR__glTexCoord2sv_Comp_00113074;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x444) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x444) =
       PTR__glTexCoord3d_Comp_00113070;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x448) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x448) =
       PTR__glTexCoord3dv_Comp_0011306c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x44c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x44c) =
       PTR__glTexCoord3f_Comp_00113068;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x450) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x450) =
       PTR__glTexCoord3fv_Comp_00113064;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x454) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x454) =
       PTR__glTexCoord3i_Comp_00113060;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x458) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x458) =
       PTR__glTexCoord3iv_Comp_0011305c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x45c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x45c) =
       PTR__glTexCoord3s_Comp_00113058;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x460) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x460) =
       PTR__glTexCoord3sv_Comp_00113054;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x464) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x464) =
       PTR__glTexCoord4d_Comp_00113050;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x468) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x468) =
       PTR__glTexCoord4dv_Comp_0011304c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x46c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x46c) =
       PTR__glTexCoord4f_Comp_00113048;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x470) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x470) =
       PTR__glTexCoord4fv_Comp_00113044;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x474) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x474) =
       PTR__glTexCoord4i_Comp_00113040;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x478) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x478) =
       PTR__glTexCoord4iv_Comp_0011303c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x47c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x47c) =
       PTR__glTexCoord4s_Comp_00113038;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x480) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x480) =
       PTR__glTexCoord4sv_Comp_00113034;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x488) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x488) =
       PTR__glTexEnvf_Comp_00113030;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x48c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x48c) =
       PTR__glTexEnvfv_Comp_0011302c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x490) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x490) =
       PTR__glTexEnvi_Comp_00113028;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x494) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x494) =
       PTR__glTexEnviv_Comp_00113024;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x498) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x498) =
       PTR__glTexGend_Comp_00113020;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x49c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x49c) =
       PTR__glTexGendv_Comp_0011301c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4a0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4a0) =
       PTR__glTexGenf_Comp_00113018;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4a4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4a4) =
       PTR__glTexGenfv_Comp_00113014;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4a8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4a8) =
       PTR__glTexGeni_Comp_00113010;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4ac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4ac) =
       PTR__glTexGeniv_Comp_0011300c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4b0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4b0) =
       PTR__glTexImage1D_Comp_00113008;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4b4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4b4) =
       PTR__glTexImage2D_Comp_00113004;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4b8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4b8) =
       PTR__glTexParameterf_Comp_00113000;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4bc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4bc) =
       PTR__glTexParameterfv_Comp_00112ffc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4c0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4c0) =
       PTR__glTexParameteri_Comp_00112ff8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4c4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4c4) =
       PTR__glTexParameteriv_Comp_00112ff4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4c8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4c8) =
       PTR__glTexSubImage1D_Comp_00112ff0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4cc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4cc) =
       PTR__glTexSubImage2D_Comp_00112fec;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4d0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4d0) =
       PTR__glTranslated_Comp_00112fe8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4d4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4d4) =
       PTR__glTranslatef_Comp_00112fe4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4d8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4d8) =
       PTR__glVertex2d_Comp_00112fe0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4dc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4dc) =
       PTR__glVertex2dv_Comp_00112fdc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4e0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4e0) =
       PTR__glVertex2f_Comp_00112fd8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4e4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4e4) =
       PTR__glVertex2fv_Comp_00112fd4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4e8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4e8) =
       PTR__glVertex2i_Comp_00112fd0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4ec) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4ec) =
       PTR__glVertex2iv_Comp_00112fcc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4f0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4f0) =
       PTR__glVertex2s_Comp_00112fc8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4f4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4f4) =
       PTR__glVertex2sv_Comp_00112fc4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4f8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4f8) =
       PTR__glVertex3d_Comp_00112fc0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x4fc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x4fc) =
       PTR__glVertex3dv_Comp_00112fbc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x500) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x500) =
       PTR__glVertex3f_Comp_00112fb8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x504) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x504) =
       PTR__glVertex3fv_Comp_00112fb4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x508) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x508) =
       PTR__glVertex3i_Comp_00112fb0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x50c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x50c) =
       PTR__glVertex3iv_Comp_00112fac;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x510) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x510) =
       PTR__glVertex3s_Comp_00112fa8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x514) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x514) =
       PTR__glVertex3sv_Comp_00112fa4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x518) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x518) =
       PTR__glVertex4d_Comp_00112fa0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x51c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x51c) =
       PTR__glVertex4dv_Comp_00112f9c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x520) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x520) =
       PTR__glVertex4f_Comp_00112f98;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x524) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x524) =
       PTR__glVertex4fv_Comp_00112f94;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x528) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x528) =
       PTR__glVertex4i_Comp_00112f90;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x52c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x52c) =
       PTR__glVertex4iv_Comp_00112f8c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x530) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x530) =
       PTR__glVertex4s_Comp_00112f88;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x534) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x534) =
       PTR__glVertex4sv_Comp_00112f84;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x53c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x53c) =
       PTR__glViewport_Comp_00112f80;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x544) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x544) =
       PTR__glBlendColor_Comp_00112f7c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x548) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x548) =
       PTR__glBlendEquation_Comp_00112f78;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x558) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x558) =
       PTR__glActiveTexture_Comp_00112f74;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x55c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x55c) =
       PTR__glMultiTexCoord1d_Comp_00112f70;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x560) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x560) =
       PTR__glMultiTexCoord1dv_Comp_00112f6c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x564) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x564) =
       PTR__glMultiTexCoord1f_Comp_00112f68;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x568) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x568) =
       PTR__glMultiTexCoord1fv_Comp_00112f64;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x56c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x56c) =
       PTR__glMultiTexCoord1i_Comp_00112f60;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x570) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x570) =
       PTR__glMultiTexCoord1iv_Comp_00112f5c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x574) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x574) =
       PTR__glMultiTexCoord1s_Comp_00112f58;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x578) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x578) =
       PTR__glMultiTexCoord1sv_Comp_00112f54;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x57c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x57c) =
       PTR__glMultiTexCoord2d_Comp_00112f50;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x580) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x580) =
       PTR__glMultiTexCoord2dv_Comp_00112f4c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x584) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x584) =
       PTR__glMultiTexCoord2f_Comp_00112f48;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x588) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x588) =
       PTR__glMultiTexCoord2fv_Comp_00112f44;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x58c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x58c) =
       PTR__glMultiTexCoord2i_Comp_00112f40;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x590) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x590) =
       PTR__glMultiTexCoord2iv_Comp_00112f3c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x594) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x594) =
       PTR__glMultiTexCoord2s_Comp_00112f38;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x598) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x598) =
       PTR__glMultiTexCoord2sv_Comp_00112f34;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x59c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x59c) =
       PTR__glMultiTexCoord3d_Comp_00112f30;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5a0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5a0) =
       PTR__glMultiTexCoord3dv_Comp_00112f2c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5a4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5a4) =
       PTR__glMultiTexCoord3f_Comp_00112f28;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5a8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5a8) =
       PTR__glMultiTexCoord3fv_Comp_00112f24;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5ac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5ac) =
       PTR__glMultiTexCoord3i_Comp_00112f20;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5b0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5b0) =
       PTR__glMultiTexCoord3iv_Comp_00112f1c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5b4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5b4) =
       PTR__glMultiTexCoord3s_Comp_00112f18;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5b8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5b8) =
       PTR__glMultiTexCoord3sv_Comp_00112f14;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5bc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5bc) =
       PTR__glMultiTexCoord4d_Comp_00112f10;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5c0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5c0) =
       PTR__glMultiTexCoord4dv_Comp_00112f0c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5c4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5c4) =
       PTR__glMultiTexCoord4f_Comp_00112f08;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5c8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5c8) =
       PTR__glMultiTexCoord4fv_Comp_00112f04;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5cc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5cc) =
       PTR__glMultiTexCoord4i_Comp_00112f00;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5d0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5d0) =
       PTR__glMultiTexCoord4iv_Comp_00112efc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5d4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5d4) =
       PTR__glMultiTexCoord4s_Comp_00112ef8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5d8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5d8) =
       PTR__glMultiTexCoord4sv_Comp_00112ef4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5dc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5dc) =
       PTR__glLoadTransposeMatrixd_Comp_00112ef0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5e0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5e0) =
       PTR__glLoadTransposeMatrixf_Comp_00112eec;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5e4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5e4) =
       PTR__glMultTransposeMatrixd_Comp_00112ee8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5e8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5e8) =
       PTR__glMultTransposeMatrixf_Comp_00112ee4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x654) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x654) =
       PTR__glDrawRangeElements_Comp_00112ee0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6d8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6d8) =
       PTR__glTexImage3D_Comp_00112edc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6dc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6dc) =
       PTR__glTexSubImage3D_Comp_00112ed8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6e0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6e0) =
       PTR__glCopyTexSubImage3D_Comp_00112ed4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x658) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x658) =
       PTR__glColorTable_Comp_00112ed0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x65c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x65c) =
       PTR__glColorTableParameterfv_Comp_00112ecc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x660) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x660) =
       PTR__glColorTableParameteriv_Comp_00112ec8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x664) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x664) =
       PTR__glCopyColorTable_Comp_00112ec4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x674) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x674) =
       PTR__glColorSubTable_Comp_00112ec0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x678) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x678) =
       PTR__glCopyColorSubTable_Comp_00112ebc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x67c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x67c) =
       PTR__glConvolutionFilter1D_Comp_00112eb8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x680) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x680) =
       PTR__glConvolutionFilter2D_Comp_00112eb4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x684) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x684) =
       PTR__glConvolutionParameterf_Comp_00112eb0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x688) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x688) =
       PTR__glConvolutionParameterfv_Comp_00112eac;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x68c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x68c) =
       PTR__glConvolutionParameteri_Comp_00112ea8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x690) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x690) =
       PTR__glConvolutionParameteriv_Comp_00112ea4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x694) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x694) =
       PTR__glCopyConvolutionFilter1D_Comp_00112ea0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x698) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x698) =
       PTR__glCopyConvolutionFilter2D_Comp_00112e9c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6ac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6ac) =
       PTR__glSeparableFilter2D_Comp_00112e98;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6c8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6c8) =
       PTR__glHistogram_Comp_00112e94;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6cc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6cc) =
       PTR__glMinmax_Comp_00112e90;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6d0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6d0) =
       PTR__glResetHistogram_Comp_00112e8c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6d4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6d4) =
       PTR__glResetMinmax_Comp_00112e88;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5ec) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5ec) =
       PTR__glCompressedTexImage3D_Comp_00112e84;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5f0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5f0) =
       PTR__glCompressedTexImage2D_Comp_00112e80;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5f4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5f4) =
       PTR__glCompressedTexImage1D_Comp_00112e7c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5f8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5f8) =
       PTR__glCompressedTexSubImage3D_Comp_00112e78;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x5fc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x5fc) =
       PTR__glCompressedTexSubImage2D_Comp_00112e74;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x600) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x600) =
       PTR__glCompressedTexSubImage1D_Comp_00112e70;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x608) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x608) =
       PTR__glSecondaryColor3b_Comp_00112e6c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x60c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x60c) =
       PTR__glSecondaryColor3bv_Comp_00112e68;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x610) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x610) =
       PTR__glSecondaryColor3d_Comp_00112e64;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x614) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x614) =
       PTR__glSecondaryColor3dv_Comp_00112e60;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x618) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x618) =
       PTR__glSecondaryColor3f_Comp_00112e5c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x61c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x61c) =
       PTR__glSecondaryColor3fv_Comp_00112e58;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x620) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x620) =
       PTR__glSecondaryColor3i_Comp_00112e54;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x624) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x624) =
       PTR__glSecondaryColor3iv_Comp_00112e50;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x628) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x628) =
       PTR__glSecondaryColor3s_Comp_00112e4c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x62c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x62c) =
       PTR__glSecondaryColor3sv_Comp_00112e48;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x630) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x630) =
       PTR__glSecondaryColor3ub_Comp_00112e44;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x634) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x634) =
       PTR__glSecondaryColor3ubv_Comp_00112e40;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x638) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x638) =
       PTR__glSecondaryColor3ui_Comp_00112e3c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x63c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x63c) =
       PTR__glSecondaryColor3uiv_Comp_00112e38;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x640) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x640) =
       PTR__glSecondaryColor3us_Comp_00112e34;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x644) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x644) =
       PTR__glSecondaryColor3usv_Comp_00112e30;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x72c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x72c) =
       PTR__glSampleCoverage_Comp_00112e2c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x730) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x730) =
       PTR__glSamplePass_Comp_00112e28;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8e4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8e4) =
       PTR__glWindowPos2d_Comp_00112e24;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8e8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8e8) =
       PTR__glWindowPos2dv_Comp_00112e20;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8ec) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8ec) =
       PTR__glWindowPos2f_Comp_00112e1c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8f0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8f0) =
       PTR__glWindowPos2fv_Comp_00112e18;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8f4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8f4) =
       PTR__glWindowPos2i_Comp_00112e14;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8f8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8f8) =
       PTR__glWindowPos2iv_Comp_00112e10;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8fc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8fc) =
       PTR__glWindowPos2s_Comp_00112e0c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x900) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x900) =
       PTR__glWindowPos2sv_Comp_00112e08;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x904) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x904) =
       PTR__glWindowPos3d_Comp_00112e04;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x908) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x908) =
       PTR__glWindowPos3dv_Comp_00112e00;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x90c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x90c) =
       PTR__glWindowPos3f_Comp_00112dfc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x910) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x910) =
       PTR__glWindowPos3fv_Comp_00112df8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x914) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x914) =
       PTR__glWindowPos3i_Comp_00112df4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x918) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x918) =
       PTR__glWindowPos3iv_Comp_00112df0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x91c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x91c) =
       PTR__glWindowPos3s_Comp_00112dec;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x920) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x920) =
       PTR__glWindowPos3sv_Comp_00112de8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x894) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x894) =
       PTR__glVertexArrayParameteriEXT_Comp_00112de4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6e4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6e4) =
       PTR__glCombinerParameterfvNV_Comp_00112de0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6e8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6e8) =
       PTR__glCombinerParameterfNV_Comp_00112ddc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6ec) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6ec) =
       PTR__glCombinerParameterivNV_Comp_00112dd8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6f0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6f0) =
       PTR__glCombinerParameteriNV_Comp_00112dd4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6f4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6f4) =
       PTR__glCombinerInputNV_Comp_00112dd0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6f8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6f8) =
       PTR__glCombinerOutputNV_Comp_00112dcc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x6fc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x6fc) =
       PTR__glFinalCombinerInputNV_Comp_00112dc8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x718) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x718) =
       PTR__glCombinerStageParameterfvNV_Comp_00112dc4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x738) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x738) =
       PTR__glPNTrianglesfATIX_Comp_00112dc0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x734) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x734) =
       PTR__glPNTrianglesiATIX_Comp_00112dbc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x75c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x75c) =
       PTR__glBindProgramARB_Comp_00112db8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x76c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x76c) =
       PTR__glVertexAttrib1sARB_Comp_00112db4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x770) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x770) =
       PTR__glVertexAttrib1fARB_Comp_00112db0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x774) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x774) =
       PTR__glVertexAttrib1dARB_Comp_00112dac;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x778) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x778) =
       PTR__glVertexAttrib2sARB_Comp_00112da8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x77c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x77c) =
       PTR__glVertexAttrib2fARB_Comp_00112da4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x780) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x780) =
       PTR__glVertexAttrib2dARB_Comp_00112da0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x784) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x784) =
       PTR__glVertexAttrib3sARB_Comp_00112d9c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x788) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x788) =
       PTR__glVertexAttrib3fARB_Comp_00112d98;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x78c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x78c) =
       PTR__glVertexAttrib3dARB_Comp_00112d94;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x790) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x790) =
       PTR__glVertexAttrib4sARB_Comp_00112d90;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x794) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x794) =
       PTR__glVertexAttrib4fARB_Comp_00112d8c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x798) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x798) =
       PTR__glVertexAttrib4dARB_Comp_00112d88;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x79c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x79c) =
       PTR__glVertexAttrib4NubARB_Comp_00112d84;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7a0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7a0) =
       PTR__glVertexAttrib1svARB_Comp_00112d80;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7a4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7a4) =
       PTR__glVertexAttrib1fvARB_Comp_00112d7c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7a8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7a8) =
       PTR__glVertexAttrib1dvARB_Comp_00112d78;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7ac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7ac) =
       PTR__glVertexAttrib2svARB_Comp_00112d74;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7b0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7b0) =
       PTR__glVertexAttrib2fvARB_Comp_00112d70;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7b4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7b4) =
       PTR__glVertexAttrib2dvARB_Comp_00112d6c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7b8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7b8) =
       PTR__glVertexAttrib3svARB_Comp_00112d68;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7bc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7bc) =
       PTR__glVertexAttrib3fvARB_Comp_00112d64;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7c0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7c0) =
       PTR__glVertexAttrib3dvARB_Comp_00112d60;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7c4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7c4) =
       PTR__glVertexAttrib4bvARB_Comp_00112d5c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7c8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7c8) =
       PTR__glVertexAttrib4svARB_Comp_00112d58;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7cc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7cc) =
       PTR__glVertexAttrib4ivARB_Comp_00112d54;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 2000) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 2000) =
       PTR__glVertexAttrib4ubvARB_Comp_00112d50;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7d4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7d4) =
       PTR__glVertexAttrib4usvARB_Comp_00112d4c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7d8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7d8) =
       PTR__glVertexAttrib4uivARB_Comp_00112d48;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7dc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7dc) =
       PTR__glVertexAttrib4fvARB_Comp_00112d44;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7e0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7e0) =
       PTR__glVertexAttrib4dvARB_Comp_00112d40;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7e4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7e4) =
       PTR__glVertexAttrib4NbvARB_Comp_00112d3c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7e8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7e8) =
       PTR__glVertexAttrib4NsvARB_Comp_00112d38;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7ec) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7ec) =
       PTR__glVertexAttrib4NivARB_Comp_00112d34;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7f0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7f0) =
       PTR__glVertexAttrib4NubvARB_Comp_00112d30;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7f4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7f4) =
       PTR__glVertexAttrib4NusvARB_Comp_00112d2c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x7f8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x7f8) =
       PTR__glVertexAttrib4NuivARB_Comp_00112d28;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x818) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x818) =
       PTR__glProgramEnvParameter4dARB_Comp_00112d24;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x81c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x81c) =
       PTR__glProgramEnvParameter4dvARB_Comp_00112d20;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x820) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x820) =
       PTR__glProgramEnvParameter4fARB_Comp_00112d1c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x824) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x824) =
       PTR__glProgramEnvParameter4fvARB_Comp_00112d18;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x828) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x828) =
       PTR__glProgramLocalParameter4dARB_Comp_00112d14;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x82c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x82c) =
       PTR__glProgramLocalParameter4dvARB_Comp_00112d10;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x830) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x830) =
       PTR__glProgramLocalParameter4fARB_Comp_00112d0c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x834) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x834) =
       PTR__glProgramLocalParameter4fvARB_Comp_00112d08;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x848) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x848) =
       PTR__glProgramStringARB_Comp_00112d04;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x854) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x854) =
       PTR__glEnableVertexAttribARB_Comp_00112d00;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x858) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x858) =
       PTR__glDisableVertexAttribARB_Comp_00112cfc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x860) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x860) =
       PTR__glMapVertexAttrib1dARB_Comp_00112cf8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x864) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x864) =
       PTR__glMapVertexAttrib1fARB_Comp_00112cf4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x868) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x868) =
       PTR__glMapVertexAttrib2dARB_Comp_00112cf0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x86c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x86c) =
       PTR__glMapVertexAttrib2fARB_Comp_00112cec;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x744) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x744) =
       PTR__glSetFenceAPPLE_Comp_00112ce8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x750) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x750) =
       PTR__glFinishFenceAPPLE_Comp_00112ce4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x758) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x758) =
       PTR__glFinishObjectAPPLE_Comp_00112ce0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x870) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x870) =
       PTR__glPointParameterf_Comp_00112cdc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x874) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x874) =
       PTR__glPointParameterfv_Comp_00112cd8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x878) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x878) =
       PTR__glPointParameteriARB_Comp_00112cd4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x87c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x87c) =
       PTR__glPointParameterivARB_Comp_00112cd0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x880) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x880) =
       PTR__glFogCoordf_Comp_00112ccc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x884) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x884) =
       PTR__glFogCoordfv_Comp_00112cc8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x888) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x888) =
       PTR__glFogCoordd_Comp_00112cc4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x88c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x88c) =
       PTR__glFogCoorddv_Comp_00112cc0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x898) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x898) =
       PTR__glBindVertexArrayEXT_Comp_00112cbc;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8ac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8ac) =
       PTR__glDrawElementArrayAPPLE_Comp_00112cb8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8b0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8b0) =
       PTR__glDrawRangeElementArrayAPPLE_Comp_00112cb4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa60) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa60) =
       PTR__glMultiDrawRangeElementArrayAPPLE_Comp_00112cb0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa5c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa5c) =
       PTR__glMultiDrawElementArrayAPPLE_Comp_00112cac;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x540) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x540) =
       PTR__glBlendFuncSeparate_Comp_00112ca8;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x728) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x728) =
       PTR__glBlendEquationSeparateEXT_Comp_00112ca4;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8dc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8dc) =
       PTR__glMultiDrawArrays_Comp_00112ca0;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8e0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8e0) =
       PTR__glMultiDrawElements_Comp_00112c9c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8b4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8b4) =
       PTR__glWeightbvARB_Comp_00112c98;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8b8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8b8) =
       PTR__glWeightsvARB_Comp_00112c94;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8bc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8bc) =
       PTR__glWeightivARB_Comp_00112c90;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8c0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8c0) =
       PTR__glWeightfvARB_Comp_00112c8c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8c4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8c4) =
       PTR__glWeightdvARB_Comp_00112c88;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8c8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8c8) =
       PTR__glWeightubvARB_Comp_00112c84;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8cc) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8cc) =
       PTR__glWeightusvARB_Comp_00112c80;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8d0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8d0) =
       PTR__glWeightuivARB_Comp_00112c7c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x8d8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x8d8) =
       PTR__glVertexBlendARB_Comp_00112c78;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x924) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x924) =
       PTR__glActiveStencilFace_Comp_00112c74;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x928) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x928) =
       PTR__glStencilOpSeparateATI_Comp_00112c70;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x92c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x92c) =
       PTR__glStencilFuncSeparateATI_Comp_00112c6c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x960) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x960) =
       PTR__glUseProgramObjectARB_Comp_00112c68;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x968) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x968) =
       PTR__glUniform1fARB_Comp_00112c64;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x96c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x96c) =
       PTR__glUniform2fARB_Comp_00112c60;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x970) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x970) =
       PTR__glUniform3fARB_Comp_00112c5c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x974) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x974) =
       PTR__glUniform4fARB_Comp_00112c58;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x978) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x978) =
       PTR__glUniform1iARB_Comp_00112c54;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x97c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x97c) =
       PTR__glUniform2iARB_Comp_00112c50;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x980) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x980) =
       PTR__glUniform3iARB_Comp_00112c4c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x984) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x984) =
       PTR__glUniform4iARB_Comp_00112c48;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x988) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x988) =
       PTR__glUniform1fvARB_Comp_00112c44;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x98c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x98c) =
       PTR__glUniform2fvARB_Comp_00112c40;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x990) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x990) =
       PTR__glUniform3fvARB_Comp_00112c3c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x994) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x994) =
       PTR__glUniform4fvARB_Comp_00112c38;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x998) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x998) =
       PTR__glUniform1ivARB_Comp_00112c34;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x99c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x99c) =
       PTR__glUniform2ivARB_Comp_00112c30;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x9a0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x9a0) =
       PTR__glUniform3ivARB_Comp_00112c2c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x9a4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x9a4) =
       PTR__glUniform4ivARB_Comp_00112c28;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x9a8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x9a8) =
       PTR__glUniformMatrix2fvARB_Comp_00112c24;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x9ac) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x9ac) =
       PTR__glUniformMatrix3fvARB_Comp_00112c20;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x9b0) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x9b0) =
       PTR__glUniformMatrix4fvARB_Comp_00112c1c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x9f4) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x9f4) =
       PTR__glBeginQuery_Comp_00112c18;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0x9f8) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0x9f8) =
       PTR__glEndQuery_Comp_00112c14;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa34) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa34) =
       PTR__glDepthBoundsEXT_Comp_00112c10;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa38) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa38) =
       PTR__glDrawBuffersARB_Comp_00112c0c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa3c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa3c) =
       PTR__glIsShader_Exec_00113b9c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa40) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa40) =
       PTR__glIsProgram_Exec_00113b98;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa44) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa44) =
       PTR__glGetShaderiv_Exec_00113b94;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa48) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa48) =
       PTR__glGetProgramiv_Exec_00113b90;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa4c) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa4c) =
       PTR__glGetShaderInfoLog_Exec_00113b8c;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa50) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa50) =
       PTR__glGetProgramInfoLog_Exec_00113b88;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa54) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa54) =
       PTR__glStencilFuncSeparate_Comp_00112c08;
  emptySlotMask = -(uint)(*(int *)(*(uint *)(glContext + 0x4684) + 0xa58) == 0);
  *(undefined **)
   ((*(uint *)(glContext + 0x4680) & emptySlotMask | *(uint *)(glContext + 0x4684) & ~emptySlotMask) + 0xa58) =
       PTR__glStencilMaskSeparate_Comp_00112c04;
  return;
}

/* _EstablishVertexFormat @ 0x42e0c (1196 bytes) */
int _EstablishVertexFormat(vertexFormat, listCursor, commandLimit, sizeIndexBase, commandSizeTable, endCommandIndexOut, endCommandPtrOut)
  int vertexFormat;
  uint *listCursor;
  int commandLimit;
  int sizeIndexBase;
  int commandSizeTable;
  int *endCommandIndexOut;
  int *endCommandPtrOut;
{
  undefined *firstCommand;
  undefined4 *commandEntry;
  uint recordedSize;
  int firstChainEntry;
  int attribFormat;
  int texCoordFormat;
  int loopIndex;
  int firstCommandEntry;
  uint componentCount;
  uint recordedAttribSize;
  uint operandIndex;
  undefined1 sizeByte;
  int loopIndex2;
  
  firstCommand = (undefined *)*listCursor;
  loopIndex = 0;
  loopIndex2 = 0;
  firstChainEntry = *(int *)(((uint)firstCommand & 0x7c) + _gleDisplayListFunctionHash);
  firstCommandEntry = 0;
  while ((firstChainEntry != 0 && (firstCommandEntry = firstChainEntry, firstCommand != *(undefined **)(firstChainEntry + 4)))) {
    firstChainEntry = *(int *)(firstChainEntry + 0xc);
    firstCommandEntry = firstChainEntry;
  }
  if (firstCommand == PTR__glBegin_ListExec_00112150) {
    if ((firstCommandEntry == 0) || (*(undefined **)(firstCommandEntry + 4) != PTR__glWeightARB_ListExec_0011214c)) {
      listCursor = (uint *)((int)listCursor + *(int *)(commandSizeTable + sizeIndexBase * 4));
    }
    else {
      listCursor = listCursor + listCursor[1] + 2;
    }
    loopIndex2 = 1;
  }
  for (; loopIndex2 < commandLimit; loopIndex2 = loopIndex2 + 1) {
    commandEntry = *(undefined4 **)((*listCursor & 0x7c) + _gleDisplayListFunctionHash);
    if (commandEntry == (undefined4 *)0x0) break;
    do {
      if (*listCursor == commandEntry[1]) break;
      commandEntry = (undefined4 *)commandEntry[3];
    } while (commandEntry != (undefined4 *)0x0);
    if (commandEntry == (undefined4 *)0x0) break;
    componentCount = commandEntry[2];
    sizeByte = (undefined1)componentCount;
    switch(*commandEntry) {
    case 0:
      goto switchD_00042f34_caseD_0;
    case 1:
      *endCommandIndexOut = loopIndex2;
      *endCommandPtrOut = (int)listCursor;
      return loopIndex;
    case 2:
    case 3:
    case 4:
      if ((*(byte *)(vertexFormat + 0xc) == 0) && (*(char *)(vertexFormat + 0x1c) != '\0')) {
        return 0;
      }
      if (*(byte *)(vertexFormat + 0xc) < componentCount) {
        *(undefined1 *)(vertexFormat + 0xc) = sizeByte;
      }
      goto nextListCommand;
    case 5:
    case 6:
      if ((*(char *)(vertexFormat + 0xc) == '\0') && (*(char *)(vertexFormat + 0x1c) == '\0')) {
        recordedSize = (uint)*(byte *)(vertexFormat + 0xe);
      }
      else {
        recordedSize = (uint)*(byte *)(vertexFormat + 0xe);
        if (recordedSize == 0) {
          return 0;
        }
      }
      if (recordedSize < componentCount) {
        *(undefined1 *)(vertexFormat + 0xe) = sizeByte;
      }
      break;
    case 7:
      if (((*(char *)(vertexFormat + 0xc) != '\0') || (*(char *)(vertexFormat + 0x1c) != '\0')) &&
         (*(char *)(vertexFormat + 0xd) == '\0')) {
        return 0;
      }
      *(undefined1 *)(vertexFormat + 0xd) = sizeByte;
      break;
    case 8:
    case 9:
    case 10:
    case 0xb:
      if ((*(char *)(vertexFormat + 0xc) == '\0') && (*(char *)(vertexFormat + 0x1c) == '\0')) {
        recordedSize = (uint)*(byte *)(vertexFormat + 0x14);
      }
      else {
        recordedSize = (uint)*(byte *)(vertexFormat + 0x14);
        if (recordedSize == 0) {
          return 0;
        }
      }
      if (recordedSize < componentCount) {
        *(undefined1 *)(vertexFormat + 0x14) = sizeByte;
      }
      break;
    case 0xc:
    case 0xd:
    case 0xe:
      if (((*(char *)(vertexFormat + 0xc) != '\0') || (*(char *)(vertexFormat + 0x1c) != '\0')) &&
         (*(char *)(listCursor[1] + vertexFormat + 0x14) == '\0')) {
        return 0;
      }
      texCoordFormat = listCursor[1] + vertexFormat;
      if (*(byte *)(texCoordFormat + 0x14) < componentCount) {
        *(undefined1 *)(texCoordFormat + 0x14) = sizeByte;
      }
      break;
    case 0xf:
    case 0x10:
    case 0x11:
      if (((*(char *)(vertexFormat + 0xc) != '\0') || (*(char *)(vertexFormat + 0x1c) != '\0')) &&
         (*(char *)(listCursor[1] + vertexFormat + 0x1c) == '\0')) {
        return 0;
      }
      operandIndex = listCursor[1];
      attribFormat = operandIndex + vertexFormat;
      if (*(byte *)(attribFormat + 0x1c) < 4) {
        sizeByte = 4;
storeAttribSizeByte:
        *(undefined1 *)(attribFormat + 0x1c) = sizeByte;
        operandIndex = listCursor[1];
      }
      goto checkOperandIndexZero;
    case 0x12:
    case 0x13:
    case 0x14:
      if (((*(char *)(vertexFormat + 0xc) != '\0') || (*(char *)(vertexFormat + 0x1c) != '\0')) &&
         (*(char *)(listCursor[1] + vertexFormat + 0x1c) == '\0')) {
        return 0;
      }
      operandIndex = listCursor[1];
      attribFormat = operandIndex + vertexFormat;
      if (*(byte *)(attribFormat + 0x1c) < 8) {
        sizeByte = 8;
        goto storeAttribSizeByte;
      }
      goto checkOperandIndexZero;
    case 0x15:
    case 0x16:
    case 0x17:
      if (((*(char *)(vertexFormat + 0xc) != '\0') || (*(char *)(vertexFormat + 0x1c) != '\0')) &&
         (*(char *)(listCursor[1] + vertexFormat + 0x1c) == '\0')) {
        return 0;
      }
      operandIndex = listCursor[1];
      attribFormat = operandIndex + vertexFormat;
      if (*(byte *)(attribFormat + 0x1c) < 0xc) {
        sizeByte = 0xc;
        goto storeAttribSizeByte;
      }
      goto checkOperandIndexZero;
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
      if (((*(char *)(vertexFormat + 0xc) != '\0') || (*(char *)(vertexFormat + 0x1c) != '\0')) &&
         (*(char *)(listCursor[1] + vertexFormat + 0x1c) == '\0')) {
        return 0;
      }
      operandIndex = listCursor[1];
      attribFormat = operandIndex + vertexFormat;
      if (*(byte *)(attribFormat + 0x1c) < 0x10) {
        sizeByte = 0x10;
        goto storeAttribSizeByte;
      }
checkOperandIndexZero:
      if (operandIndex == 0) {
nextListCommand:
        loopIndex = loopIndex + 1;
      }
      break;
    case 0x26:
      if (*(char *)(vertexFormat + 0xc) == '\0') {
        recordedAttribSize = (uint)*(byte *)(vertexFormat + 0x1c);
        if (recordedAttribSize != 0) goto requireNonZeroAttribSize;
      }
      else {
        recordedAttribSize = (uint)*(byte *)(vertexFormat + 0x1c);
requireNonZeroAttribSize:
        if (recordedAttribSize == 0) {
          return 0;
        }
      }
      if (recordedAttribSize < listCursor[1] << 2) {
        *(char *)(vertexFormat + 0x1c) = (char)(listCursor[1] << 2);
      }
      break;
    case 0x27:
      if (((*(char *)(vertexFormat + 0xc) != '\0') || (*(char *)(vertexFormat + 0x1c) != '\0')) &&
         (*(char *)(vertexFormat + 0xf) == '\0')) {
        return 0;
      }
      *(undefined1 *)(vertexFormat + 0xf) = sizeByte;
      break;
    case 0x28:
      if (((*(char *)(vertexFormat + 0xc) != '\0') || (*(char *)(vertexFormat + 0x1c) != '\0')) &&
         (*(char *)(vertexFormat + 0x10) == '\0')) {
        return 0;
      }
      *(undefined1 *)(vertexFormat + 0x10) = sizeByte;
      break;
    default:
      goto switchD_00042f34_default;
    }
    if ((undefined *)commandEntry[1] == PTR__glWeightARB_ListExec_0011214c) {
      listCursor = listCursor + listCursor[1] + 2;
    }
    else {
      listCursor = (uint *)((int)listCursor + *(int *)(commandSizeTable + (sizeIndexBase + loopIndex2) * 4));
    }
  }
switchD_00042f34_caseD_0:
switchD_00042f34_default:
  return 0;
}

/* _glSwap_Exec @ 0x4335c (652 bytes) */
void _glSwap_Exec(int glContext,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  int remaining;
  int loopIndex;
  bool rendererInfoByte79Zero;
  bool noStateChangePending;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  int *srcCursor;
  int dirtyWord;
  int framebufferObject;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int matrixChangeBits;
  uint dispatchFlags;
  uint changeWord3;
  int *changeWordCursor;
  double f1AfterCall;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorReturn;
  }
  matrixChangeBits = *(int *)(glContext + 0x50ac);
  if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1 = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto callDriverSwap;
  framebufferObject = *(int *)(glContext + 0x744c);
  changeWordCursor = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixChangeBits,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,
               forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
  }
  if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
reloadChangeWord3:
    changeWord3 = *(uint *)(glContext + 0x31c);
  }
  else {
    loopIndex = 0;
    srcCursor = (int *)(glContext + 0x324);
    do {
      dirtyWord = *srcCursor;
      srcCursor = srcCursor + 1;
      if (dirtyWord != 0) {
        *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
        break;
      }
      loopIndex = loopIndex + 1;
    } while (loopIndex < 9);
    changeWord3 = *(uint *)(glContext + 0x31c);
    if ((changeWord3 & 0x15555) != 0) {
      if (*(char *)(glContext + 0x2e54) != '\0') {
        _gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
      }
      if (*(char *)(glContext + 0x3094) != '\0') {
        _gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
      }
      goto reloadChangeWord3;
    }
  }
  rendererInfoByte79Zero = rendererInfoByte79 == '\0';
  if (rendererInfoByte79Zero) {
    changeWord3 = changeWord3 & 0x17000000;
  }
  else {
    changeWord3 = changeWord3 & 0x17ffffff;
  }
  if (rendererInfoByte79Zero) {
    noStateChangePending = ((*changeWordCursor == 0 && *(int *)(glContext + 0x314) == 0) && changeWord3 == 0) &&
            *(int *)(glContext + 800) == 0;
  }
  else {
    noStateChangePending = (((*changeWordCursor == 0 && *(int *)(glContext + 0x314) == 0) &&
             (*(uint *)(glContext + 0x318) & 0xfffffffd) == 0) && changeWord3 == 0) &&
            *(int *)(glContext + 800) == 0;
  }
  if (!noStateChangePending) {
    if (*(char *)(glContext + 0x85a8) == *(char *)(glContext + 0x85a6)) {
      dispatchFlags = (**(code **)(glContext + 0x4788))
                        (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,changeWordCursor);
      if ((((dispatchFlags & 3) != (uint)*(byte *)(glContext + 0x7580)) ||
          ((dispatchFlags & 4) != (uint)*(byte *)(glContext + 0x7581))) ||
         ((dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0'))) {
        if ((dispatchFlags & 4) == 0) {
          dispatchFlags = dispatchFlags & 0xfffffffe;
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
        }
        _gleUpdateDispatchCodeChange(glContext,dispatchFlags);
        if (*(char *)(glContext + 0x759d) == '\0') {
          if (*(int *)(glContext + 0x7574) != 0) {
            return;
          }
          glErrorCode = 0x506;
storeGlErrorReturn:
          *(undefined4 *)(glContext + 0x7574) = glErrorCode;
          return;
        }
      }
    }
    else {
      _gleSwitchToNonRevertRenderer(glContext);
    }
    remaining = 0x13;
    do {
      *changeWordCursor = 0;
      changeWordCursor = changeWordCursor + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
  }
callDriverSwap:
                    
                    
  (**(code **)(glContext + 0x46f8))(*(undefined4 *)(glContext + 0x4688));
  return;
}

/* _glDeleteLists_Exec @ 0x435e8 (228 bytes) */
void _glDeleteLists_Exec(glContext, list, listRange)
  int glContext;
  undefined4 list;
  int listRange;
{
  undefined4 glErrorCode;
  int sharedState;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < listRange) {
      if (listRange == 0) {
        return;
      }
      sharedState = *(int *)(glContext + 0x5148);
      if (*(char *)(sharedState + 0x8024) != '\0') {
        _pthread_mutex_lock(sharedState + 0x8028);
        _gleDeleteHashNamesAndObjects(glContext,*(int *)(glContext + 0x5148) + 0x300c,list,listRange);
        _pthread_mutex_unlock(sharedState + 0x8028);
        return;
      }
      _gleDeleteHashNamesAndObjects(glContext,sharedState + 0x300c,list,listRange);
      return;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _gleFreeDisplayListObject @ 0x436cc (164 bytes) */
void _gleFreeDisplayListObject(glContext, displayList)
  undefined4 glContext;
  int displayList;
{
  undefined4 *listItem;
  int nextItemOffset;
  undefined4 *nextListItem;
  
  nextItemOffset = *(int *)(displayList + 0x24);
  listItem = (undefined4 *)(displayList + 0x1c);
  while (nextItemOffset != 0) {
    nextListItem = (undefined4 *)(displayList + nextItemOffset);
    if ((code *)*listItem != (code *)0x0) {
      (*(code *)*listItem)(glContext,displayList + listItem[1]);
    }
    listItem = nextListItem;
    nextItemOffset = nextListItem[2];
  }
  if ((code *)*listItem != (code *)0x0) {
    (*(code *)*listItem)(glContext,displayList + listItem[1]);
  }
  if (*(int *)(displayList + 0x14) != 0) {
    _free(*(int *)(displayList + 0x14));
  }
  _free(displayList);
  return;
}

/* _glTranslated_CompExec @ 0x43770 (96 bytes) */
void _glTranslated_CompExec(undefined4 glContext,double x,double y,double z)
{
  ((float * (*)())_glTranslated_Comp)(glContext,x,y,z);
  ((void (*)())_glTranslate_Exec)(glContext,(double)(float)x,(double)(float)y,(double)(float)z)
  ;
  return;
}

/* _glTranslated_Comp @ 0x437d0 (128 bytes) */
float * _glTranslated_Comp(undefined4 glContext,double x,double y,double z)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glTranslate_ListExec_0011040c,0xc);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)x;
    listRecord[1] = (float)y;
    listRecord[2] = (float)z;
  }
  return listRecord;
}

/* _glRotated_CompExec @ 0x43850 (540 bytes) */
void _glRotated_CompExec(int glContext,double angle,double x,double y,double z)
{
  double glContextFloat20;
  double sinValue;
  double angleScaleThenCosValue;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  glContextFloat20 = (double)*(float *)(glContext + 0x20);
  if ((y == glContextFloat20) && (z == glContextFloat20)) {
    angleScaleThenCosValue = DOUBLE_00108db8;
    if (x < glContextFloat20) {
      angleScaleThenCosValue = DOUBLE_00108db0;
    }
    sinValue = _sin(angle * angleScaleThenCosValue);
    angleScaleThenCosValue = _cos(angle * angleScaleThenCosValue);
    ((void (*)())_glRotateX_Comp)(glContext,(double)(float)sinValue,(double)(float)angleScaleThenCosValue);
    ((void (*)())_glRotateX_Exec)(glContext,(double)(float)sinValue,(double)(float)angleScaleThenCosValue,y,z,incomingFpr5,incomingFpr6,
                    incomingFpr7,incomingFpr8,(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x8)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),
                    (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
    return;
  }
  if ((x == glContextFloat20) && (z == glContextFloat20)) {
    angleScaleThenCosValue = DOUBLE_00108db8;
    if (y < glContextFloat20) {
      angleScaleThenCosValue = DOUBLE_00108db0;
    }
    sinValue = _sin(angle * angleScaleThenCosValue);
    angleScaleThenCosValue = _cos(angle * angleScaleThenCosValue);
    ((void (*)())_glRotateY_Comp)(glContext,(double)(float)sinValue,(double)(float)angleScaleThenCosValue);
    ((void (*)())_glRotateY_Exec)(glContext,(double)(float)sinValue,(double)(float)angleScaleThenCosValue,y,z,incomingFpr5,incomingFpr6,
                    incomingFpr7,incomingFpr8,(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x8)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),
                    (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
    return;
  }
  if ((x == glContextFloat20) && (y == glContextFloat20)) {
    angleScaleThenCosValue = DOUBLE_00108db8;
    if (z < glContextFloat20) {
      angleScaleThenCosValue = DOUBLE_00108db0;
    }
    sinValue = _sin(angle * angleScaleThenCosValue);
    angleScaleThenCosValue = _cos(angle * angleScaleThenCosValue);
    ((void (*)())_glRotateZ_Comp)(glContext,(double)(float)sinValue,(double)(float)angleScaleThenCosValue);
    ((void (*)())_glRotateZ_Exec)(glContext,(double)(float)sinValue,(double)(float)angleScaleThenCosValue,y,z,incomingFpr5,incomingFpr6,
                    incomingFpr7,incomingFpr8,(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x8)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),
                    (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
    return;
  }
  ((void (*)())_glRotateXYZ_Comp)(glContext,(double)(float)angle,(double)(float)x,(double)(float)y,
                    (double)(float)z);
  ((void (*)())_glRotateXYZ_Exec)(glContext,(double)(float)angle,(double)(float)x,(double)(float)y,
                    (double)(float)z);
  return;
}

/* _glRotateY_Comp @ 0x43a6c (100 bytes) */
void _glRotateY_Comp(undefined4 glContext,float sinAngle,float cosAngle)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glRotateY_ListExec_0011028c,8);
  if (listRecord != (float *)0x0) {
    listRecord[1] = (float)cosAngle;
    *listRecord = (float)sinAngle;
  }
  return;
}

/* _glRotateX_Comp @ 0x43ad0 (100 bytes) */
void _glRotateX_Comp(undefined4 glContext,float sinValue,float cosValue)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glRotateX_ListExec_00110290,8);
  if (listRecord != (float *)0x0) {
    listRecord[1] = (float)cosValue;
    *listRecord = (float)sinValue;
  }
  return;
}

/* _glRotateX_Exec @ 0x43b34 (372 bytes) */
void _glRotateX_Exec(int glContext,float sinAngle,float cosAngle,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  float oldMatrixElement8;
  float oldInverseElement10;
  float oldInverseElement8;
  float oldMatrixElement10;
  float oldMatrixElement5;
  float oldInverseElement7;
  float oldInverseElement5;
  float oldMatrixElement7;
  int currentMatrix;
  int currentInverseMatrix;
  uint glContextWord50b0;
  uint currentMatrixDirtyBits;
  
  currentMatrixDirtyBits = *(uint *)(glContext + 0x50a8);
  currentMatrix = *(int *)(glContext + 0x4fec);
  if ((*(short *)(glContext + 0x4a10) < 0) && (*(int *)(glContext + 0x4ff4) < 0x18)) {
    oldMatrixElement8 = *(float *)(currentMatrix + 0x20);
    oldMatrixElement5 = *(float *)(currentMatrix + 0x14);
    *(float *)(currentMatrix + 0x20) =
         (oldMatrixElement8 * cosAngle - (*(float *)(currentMatrix + 0x10) * sinAngle));
    *(float *)(currentMatrix + 0x10) =
         (*(float *)(currentMatrix + 0x10) * cosAngle + (oldMatrixElement8 * sinAngle));
    oldMatrixElement10 = *(float *)(currentMatrix + 0x28);
    *(float *)(currentMatrix + 0x14) =
         (oldMatrixElement5 * cosAngle + (*(float *)(currentMatrix + 0x24) * sinAngle));
    *(float *)(currentMatrix + 0x24) =
         (*(float *)(currentMatrix + 0x24) * cosAngle - (oldMatrixElement5 * sinAngle));
    oldMatrixElement7 = *(float *)(currentMatrix + 0x1c);
    *(float *)(currentMatrix + 0x28) =
         (oldMatrixElement10 * cosAngle - (*(float *)(currentMatrix + 0x18) * sinAngle));
    *(float *)(currentMatrix + 0x18) =
         (*(float *)(currentMatrix + 0x18) * cosAngle + (oldMatrixElement10 * sinAngle));
    *(float *)(currentMatrix + 0x1c) =
         (oldMatrixElement7 * cosAngle + (*(float *)(currentMatrix + 0x2c) * sinAngle));
    *(float *)(currentMatrix + 0x2c) =
         (*(float *)(currentMatrix + 0x2c) * cosAngle - (oldMatrixElement7 * sinAngle));
    glContextWord50b0 = *(uint *)(glContext + 0x50b0);
    *(uint *)(glContext + 0x50ac) = *(uint *)(glContext + 0x50ac) | currentMatrixDirtyBits;
    if ((currentMatrixDirtyBits & ~glContextWord50b0 & *(uint *)(glContext + 0x505c) & 0xfffffc) != 0) {
      currentInverseMatrix = *(int *)(glContext + 0x4ff0);
      currentMatrixDirtyBits = currentMatrixDirtyBits & 0xff000003;
      oldInverseElement8 = *(float *)(currentInverseMatrix + 0x20);
      oldInverseElement5 = *(float *)(currentInverseMatrix + 0x14);
      *(float *)(currentInverseMatrix + 0x20) =
           (oldInverseElement8 * cosAngle - (*(float *)(currentInverseMatrix + 0x10) * sinAngle));
      *(float *)(currentInverseMatrix + 0x10) =
           (*(float *)(currentInverseMatrix + 0x10) * cosAngle + (oldInverseElement8 * sinAngle));
      oldInverseElement10 = *(float *)(currentInverseMatrix + 0x28);
      *(float *)(currentInverseMatrix + 0x14) =
           (oldInverseElement5 * cosAngle + (*(float *)(currentInverseMatrix + 0x24) * sinAngle));
      *(float *)(currentInverseMatrix + 0x24) =
           (*(float *)(currentInverseMatrix + 0x24) * cosAngle - (oldInverseElement5 * sinAngle));
      oldInverseElement7 = *(float *)(currentInverseMatrix + 0x1c);
      *(float *)(currentInverseMatrix + 0x28) =
           (oldInverseElement10 * cosAngle - (*(float *)(currentInverseMatrix + 0x18) * sinAngle));
      *(float *)(currentInverseMatrix + 0x18) =
           (*(float *)(currentInverseMatrix + 0x18) * cosAngle + (oldInverseElement10 * sinAngle));
      *(float *)(currentInverseMatrix + 0x1c) =
           (oldInverseElement7 * cosAngle + (*(float *)(currentInverseMatrix + 0x2c) * sinAngle));
      *(float *)(currentInverseMatrix + 0x2c) =
           (*(float *)(currentInverseMatrix + 0x2c) * cosAngle - (oldInverseElement7 * sinAngle));
      glContextWord50b0 = *(uint *)(glContext + 0x50b0);
    }
    *(uint *)(glContext + 0x50b0) = glContextWord50b0 | currentMatrixDirtyBits;
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _gleAddListItemWithFree @ 0x43ca8 (140 bytes) */
int _gleAddListItemWithFree(glContext, forwardedArg2, forwardedArg3, freeFunction, recordSize)
  int glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
  undefined4 freeFunction;
  int recordSize;
{
  int resultThenTrailerOffset;
  int previousTrailer;
  int listRecord;
  int trailer;
  int glContextWord53e8;
  
  listRecord = _gleAddListItem(glContext,forwardedArg2,forwardedArg3);
  resultThenTrailerOffset = 0;
  if (listRecord != 0) {
    glContextWord53e8 = *(int *)(glContext + 0x53e8);
    trailer = listRecord + recordSize;
    *(undefined4 *)(listRecord + recordSize) = freeFunction;
    *(undefined4 *)(trailer + 8) = 0;
    *(int *)(trailer + 4) = listRecord - glContextWord53e8;
    resultThenTrailerOffset = *(int *)(*(int *)(glContext + 0x53e8) + 0x28);
    previousTrailer = *(int *)(glContext + 0x53e8) + 0x1c;
    if (resultThenTrailerOffset != 0) {
      previousTrailer = glContextWord53e8 + resultThenTrailerOffset;
    }
    *(int *)(previousTrailer + 8) = trailer - glContextWord53e8;
    *(int *)(*(int *)(glContext + 0x53e8) + 0x28) = trailer - glContextWord53e8;
    resultThenTrailerOffset = listRecord;
  }
  return resultThenTrailerOffset;
}

/* _CloseCurrentVAR @ 0x43d34 (228 bytes) */
void _CloseCurrentVAR(glContext, blockTableOffset, varWriteCursor, varBlockBasePtr, varBytesRemainingPtr)
  int glContext;
  int blockTableOffset;
  int varWriteCursor;
  int *varBlockBasePtr;
  undefined4 *varBytesRemainingPtr;
{
  uint size;
  undefined4 *listRecord;
  uint size_00;
  int glContextPtr53e8;
  vm_address_t source_address;
  vm_map_t target_task;
  undefined4 blockAddress;
  vm_address_t newAddressSlot [6];
  
  glContextPtr53e8 = *(int *)(glContext + 0x53e8);
  source_address = *(vm_address_t *)(glContextPtr53e8 + blockTableOffset);
  size_00 = *(uint *)(source_address + 0xc);
  size = (varWriteCursor - *varBlockBasePtr) + 0xfffU & 0xfffff000;
  *(int *)(source_address + 8) = (varWriteCursor - *varBlockBasePtr) + -0x40;
  if (size < size_00) {
    target_task = *(vm_map_t *)PTR_00112034;
    *(uint *)(*(int *)(glContextPtr53e8 + blockTableOffset) + 0xc) = size;
    _vm_allocate(target_task,newAddressSlot,size,1);
    _vm_copy(target_task,source_address,size,newAddressSlot[0]);
    _vm_deallocate(target_task,source_address,size_00);
    *(vm_address_t *)(glContextPtr53e8 + blockTableOffset) = newAddressSlot[0];
  }
  blockAddress = *(undefined4 *)(glContextPtr53e8 + blockTableOffset);
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__gleEndDrawArraysOrElementsOutOfLine_ListExec_00112148,4);
  *listRecord = blockAddress;
  *varBlockBasePtr = 0;
  *varBytesRemainingPtr = 0;
  return;
}

/* _gleCallList @ 0x43e1c (184 bytes) */
void _gleCallList(glContext, forwardedArg2)
  int glContext;
  undefined4 forwardedArg2;
{
  int payloadBytes;
  int hashObject;
  undefined4 pixelPackBuffer;
  undefined4 pixelUnpackBuffer;
  uint commandCount;
  uint loopIndex;
  undefined4 *commandCursor;
  
  if (*(int *)(glContext + 0x540c) < 0x40) {
    *(int *)(glContext + 0x540c) = *(int *)(glContext + 0x540c) + 1;
    hashObject = _gleLookupHashObject(*(int *)(glContext + 0x5148) + 0x300c,forwardedArg2);
    if (hashObject != 0) {
      pixelPackBuffer = *(undefined4 *)(glContext + 0x4a68);
      pixelUnpackBuffer = *(undefined4 *)(glContext + 0x4a6c);
      loopIndex = 0;
      *(undefined4 *)(glContext + 0x4a68) = 0;
      commandCursor = (undefined4 *)(hashObject + 0x2c);
      *(undefined4 *)(glContext + 0x4a6c) = 0;
      commandCount = *(uint *)(hashObject + 0x10);
      if (commandCount != 0) {
        do {
          loopIndex = loopIndex + 1;
          payloadBytes = (*(code *)*commandCursor)(glContext,commandCursor + 1);
          commandCursor = (undefined4 *)((int)(commandCursor + 1) + payloadBytes);
        } while (loopIndex < commandCount);
      }
      *(undefined4 *)(glContext + 0x4a68) = pixelPackBuffer;
      *(undefined4 *)(glContext + 0x4a6c) = pixelUnpackBuffer;
    }
    *(int *)(glContext + 0x540c) = *(int *)(glContext + 0x540c) + -1;
  }
  return;
}

/* _glCullFace_ListExec @ 0x43ed4 (40 bytes) */
int _glCullFace_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  _glCullFace_Exec(glContext,*recordedArgs);
  return 4;
}

/* _glEnable_ListExec @ 0x43efc (40 bytes) */
int _glEnable_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  _glEnable_Exec(glContext,*recordedArgs);
  return 4;
}

/* _glLoadName_ListExec @ 0x43f24 (40 bytes) */
int _glLoadName_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  _glLoadName_Exec(glContext,*recordedArgs);
  return 4;
}

/* _glMaterialfv_ListExec @ 0x43f4c (52 bytes) */
undefined4 _glMaterialfv_ListExec(undefined4 glContext,undefined4 *recordedArgs,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glMaterialfv_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs + 2,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,
                     forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0x18;
}

/* _glDisable_ListExec @ 0x43f80 (40 bytes) */
int _glDisable_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  _glDisable_Exec(glContext,*recordedArgs);
  return 4;
}

/* _glColor4_ListExec @ 0x43fa8 (92 bytes) */
int _glColor4_ListExec(glContext, recordedArgs)
  int glContext;
  undefined4 *recordedArgs;
{
  undefined4 alpha;
  undefined4 green;
  undefined4 blue;
  
  alpha = recordedArgs[3];
  green = recordedArgs[1];
  blue = recordedArgs[2];
  *(undefined4 *)(glContext + 0x2a0) = *recordedArgs;
  *(undefined4 *)(glContext + 0x2a4) = green;
  *(undefined4 *)(glContext + 0x2a8) = blue;
  *(undefined4 *)(glContext + 0x2ac) = alpha;
  if (*(char *)(glContext + 0x4df8) != '\0') {
    (**(code **)(glContext + 0x4de0))(glContext,glContext + 0x2a0);
  }
  return 0x10;
}

/* _glBegin_ListExec @ 0x44004 (76 bytes) */
undefined4 _glBegin_ListExec(int glContext,undefined4 *recordedArgs,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  if (*(char *)(glContext + 0x759c) == '\0') {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
  }
  else {
    ((void (*)())_glBegin_Exec)(glContext,*recordedArgs,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
                  forwardedFloatArg8);
  }
  return 4;
}

/* _glVertex3_ListExec @ 0x44050 (84 bytes) */
int _glVertex3_ListExec(glContext, recordedArgs)
  int glContext;
  float *recordedArgs;
{
  code *vertexFunc;
  
  vertexFunc = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    vertexFunc = *(code **)(glContext + 0x28);
  }
  ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)*recordedArgs,(double)recordedArgs[1],(double)recordedArgs[2],(double)*(float *)(glContext + 0x24));
  return 0xc;
}

/* _glEnd_ListExec @ 0x440a4 (36 bytes) */
undefined4 _glEnd_ListExec(undefined4 glContext,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((int (*)())_glEndRDirty_Exec)(glContext,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8)
  ;
  return 0;
}

/* _glEndRDirty_Exec @ 0x440c8 (200 bytes) */
int _glEndRDirty_Exec(int glContext,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  undefined4 popMaterialsResult;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
    return glContext;
  }
  if ((((*(char *)(glContext + 0x7580) != '\0') && ((*(uint *)(glContext + 0x486c) & 1) != 0)) &&
      (*(char *)(*(int *)(glContext + 0x468c) + 0x7a) == '\0')) &&
     ((*(char *)(glContext + 0x4664) == '\0' && (*(int *)(glContext + 0x5434) == 0)))) {
    ((undefined4 (*)())_gleForceToSoftwareTCL)(glContext,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  }
  *(undefined2 *)(glContext + 0x4a10) = 0xffff;
  *(undefined4 *)(glContext + 0x4884) = *(undefined4 *)(glContext + 0xd8);
  (**(code **)(glContext + 0x4a08))(glContext);
  popMaterialsResult = _glePopAndCopyMaterials(glContext);
  return popMaterialsResult;
}

/* _glPushMatrix_ListExec @ 0x44190 (36 bytes) */
int _glPushMatrix_ListExec(glContext)
  undefined4 glContext;
{
  _glPushMatrix_Exec(glContext);
  return 0;
}

/* _glTranslate_ListExec @ 0x441b4 (48 bytes) */
int _glTranslate_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  float *recordedArgs;
{
  ((void (*)())_glTranslate_Exec)(glContext,(double)*recordedArgs,(double)recordedArgs[1],(double)recordedArgs[2]);
  return 0xc;
}

/* _glRotateY_ListExec @ 0x441e4 (44 bytes) */
undefined4 _glRotateY_ListExec(undefined4 glContext,float *recordedArgs,double unusedFloatArg1,double unusedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  double incomingStackWord_ffffffc8;
  double incomingStackWord_ffffffd0;
  double incomingStackWord_ffffffd8;
  
  ((void (*)())_glRotateY_Exec)(glContext,(double)*recordedArgs,(double)recordedArgs[1],forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,
                  forwardedFloatArg7,forwardedFloatArg8,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0,incomingStackWord_ffffffc8,
                  incomingStackWord_ffffffd0,incomingStackWord_ffffffd8);
  return 8;
}

/* _gleSetupAndDrawArraysOrElementsOutOfLine_ListExec @ 0x44210 (1568 bytes) */
int _gleSetupAndDrawArraysOrElementsOutOfLine_ListExec(glContext, recordedArgs)
  int glContext;
  undefined4 *recordedArgs;
{
  int remaining2;
  int loopIndex2;
  int remaining;
  int loopIndex;
  undefined4 glErrorCode;
  bool rendererInfoByte79Zero;
  bool noStateChangePending;
  char rendererInfoByte79;
  uint enabledArrayBitsShifted;
  int *srcCursor;
  uint *arrayTypeBytePtr;
  undefined4 savedClientEnableState;
  undefined4 vertexArrayFunc;
  int dirtyWordValue;
  int framebufferObject;
  int *dstCursor;
  int *srcCursor2;
  undefined4 incomingR6;
  uint incomingR7;
  undefined4 incomingR8;
  int vertexArrayRangeResult;
  int matrixChangeBits;
  uint changeWord3ThenDispatchFlagsThenArrayTypeFlags;
  uint dispatchFlags;
  uint changeWord3;
  uint loopIndex3;
  uint countThenRecordFlags;
  int *drawMode;
  uint *drawArrayState;
  uint *drawRecord;
  int *changeWordCursor;
  int *pendingChangeWords;
  double forwardedFloatArg1ThenF1AfterCall;
  double f1AfterCall;
  double f1AfterCallUnreferenced;
  double f1AfterCall2;
  double f1AfterCall3;
  double f1AfterCall4;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  drawRecord = (uint *)*recordedArgs;
  drawArrayState = drawRecord + 5;
  drawMode = (int *)drawRecord[5];
  countThenRecordFlags = drawRecord[6];
  if ((*drawRecord & 3) == 2) {
    ((double (*)())_gleCreateDrawArraysOrElementsVertexObject)(glContext,drawRecord);
  }
  *(undefined4 *)(glContext + 0x5414) = *(undefined4 *)(glContext + 0x4a60);
  savedClientEnableState = _gleGetEnabled(glContext,0x851d);
  *(char *)(glContext + 0x5411) = (char)savedClientEnableState;
  ((int (*)())_gleSetCurrentVertexObject)(glContext,drawRecord[1]);
  dstCursor = (int *)((int)((unsigned char *)0x0) + 1);
  ((double (*)())_gleSetClientEnableFlag)(glContext,0x851d,1);
  if ((-1 < *(short *)(glContext + 0x4a10)) ||
     (((*(char *)(glContext + 0x4664) != '\0' && (*(int *)(*(int *)(glContext + 0x5420) + 0x4cc) == 0))
      || (*(char *)(glContext + 0x759c) == '\0')))) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return 0x10;
    }
    glErrorCode = 0x502;
    goto storeGlErrorReturn;
  }
  forwardedFloatArg1ThenF1AfterCall = (double)((double (*)())_gleSetupOutOfLineDrawPointers)(glContext,drawArrayState);
  matrixChangeBits = *(int *)(glContext + 0x50ac);
  if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenF1AfterCall = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    pendingChangeWords = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,dstCursor,incomingR6,incomingR7,incomingR8,matrixChangeBits,forwardedFloatArg1ThenF1AfterCall,incomingFpr2,incomingFpr3,incomingFpr4,
                 incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      forwardedFloatArg1ThenF1AfterCall = forwardedFloatArg1ThenF1AfterCall;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
reloadChangeWord3:
      changeWord3 = *(uint *)(glContext + 0x31c);
    }
    else {
      loopIndex = 0;
      srcCursor = (int *)(glContext + 0x324);
      do {
        dirtyWordValue = *srcCursor;
        srcCursor = srcCursor + 1;
        if (dirtyWordValue != 0) {
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
          break;
        }
        loopIndex = loopIndex + 1;
      } while (loopIndex < 9);
      changeWord3 = *(uint *)(glContext + 0x31c);
      if ((changeWord3 & 0x15555) != 0) {
        if (*(char *)(glContext + 0x2e54) != '\0') {
          dstCursor = (int *)0x0;
          forwardedFloatArg1ThenF1AfterCall = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          dstCursor = (int *)((int)((unsigned char *)0x0) + 1);
          forwardedFloatArg1ThenF1AfterCall = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto reloadChangeWord3;
      }
    }
    rendererInfoByte79Zero = rendererInfoByte79 == '\0';
    if (rendererInfoByte79Zero) {
      changeWord3 = changeWord3 & 0x17000000;
    }
    else {
      changeWord3 = changeWord3 & 0x17ffffff;
    }
    if (rendererInfoByte79Zero) {
      noStateChangePending = ((*pendingChangeWords == 0 && *(int *)(glContext + 0x314) == 0) && changeWord3 == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    else {
      noStateChangePending = (((*pendingChangeWords == 0 && *(int *)(glContext + 0x314) == 0) &&
               (*(uint *)(glContext + 0x318) & 0xfffffffd) == 0) && changeWord3 == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    if (noStateChangePending) goto checkVertexArrayRange;
    if (*(char *)(glContext + 0x85a8) != *(char *)(glContext + 0x85a6)) {
      forwardedFloatArg1ThenF1AfterCall = (double)_gleSwitchToNonRevertRenderer(glContext);
clearPendingChangeWords:
      remaining = 0x13;
      dstCursor = pendingChangeWords;
      do {
        *dstCursor = 0;
        dstCursor = dstCursor + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
      goto checkVertexArrayRange;
    }
    dispatchFlags = (**(code **)(glContext + 0x4788))
                       (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,pendingChangeWords);
    if ((((dispatchFlags & 3) == (uint)*(byte *)(glContext + 0x7580)) &&
        ((dispatchFlags & 4) == (uint)*(byte *)(glContext + 0x7581))) &&
       (forwardedFloatArg1ThenF1AfterCall = f1AfterCall2, (dispatchFlags & 8) == (uint)(*(char *)(glContext + 0x759d) == '\0')))
    goto clearPendingChangeWords;
    if ((dispatchFlags & 4) == 0) {
      dispatchFlags = dispatchFlags & 0xfffffffe;
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
    }
    forwardedFloatArg1ThenF1AfterCall = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
    if (*(char *)(glContext + 0x759d) != '\0') goto clearPendingChangeWords;
errorFramebufferOperationIfUnset:
    if (*(int *)(glContext + 0x7574) != 0) {
      return 0x10;
    }
    glErrorCode = 0x506;
storeGlErrorReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return 0x10;
  }
checkVertexArrayRange:
  if (*(char *)(glContext + 0x7580) != '\0') {
    incomingR6 = 0;
    incomingR8 = 0x14ff;
    dstCursor = drawMode;
    incomingR7 = countThenRecordFlags;
    vertexArrayRangeResult = ((int (*)())_gleExecuteVertexArrayRange)(glContext,0,drawMode,0,countThenRecordFlags,0x14ff,0);
    forwardedFloatArg1ThenF1AfterCall = f1AfterCall3;
    if (vertexArrayRangeResult != 0) {
      countThenRecordFlags = *drawRecord;
      goto syncDrawArraysState;
    }
  }
  matrixChangeBits = *(int *)(glContext + 0x50ac);
  if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenF1AfterCall = f1AfterCall4;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    changeWordCursor = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,dstCursor,incomingR6,incomingR7,incomingR8,matrixChangeBits,forwardedFloatArg1ThenF1AfterCall,incomingFpr2,incomingFpr3,incomingFpr4,
                 incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
reloadChangeWord3AfterRange:
      changeWord3 = *(uint *)(glContext + 0x31c);
    }
    else {
      loopIndex2 = 0;
      srcCursor2 = (int *)(glContext + 0x324);
      do {
        dirtyWordValue = *srcCursor2;
        srcCursor2 = srcCursor2 + 1;
        if (dirtyWordValue != 0) {
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
          break;
        }
        loopIndex2 = loopIndex2 + 1;
      } while (loopIndex2 < 9);
      changeWord3 = *(uint *)(glContext + 0x31c);
      if ((changeWord3 & 0x15555) != 0) {
        if (*(char *)(glContext + 0x2e54) != '\0') {
          _gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          _gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto reloadChangeWord3AfterRange;
      }
    }
    rendererInfoByte79Zero = rendererInfoByte79 == '\0';
    if (rendererInfoByte79Zero) {
      changeWord3 = changeWord3 & 0x17000000;
    }
    else {
      changeWord3 = changeWord3 & 0x17ffffff;
    }
    if (rendererInfoByte79Zero) {
      noStateChangePending = ((*changeWordCursor == 0 && *(int *)(glContext + 0x314) == 0) && changeWord3 == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    else {
      noStateChangePending = (((*changeWordCursor == 0 && *(int *)(glContext + 0x314) == 0) &&
               (*(uint *)(glContext + 0x318) & 0xfffffffd) == 0) && changeWord3 == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    if (!noStateChangePending) {
      if (*(char *)(glContext + 0x85a8) == *(char *)(glContext + 0x85a6)) {
        dispatchFlags = (**(code **)(glContext + 0x4788))
                           (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,changeWordCursor);
        if ((((dispatchFlags & 3) != (uint)*(byte *)(glContext + 0x7580)) ||
            ((dispatchFlags & 4) != (uint)*(byte *)(glContext + 0x7581))) ||
           ((dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0'))) {
          if ((dispatchFlags & 4) == 0) {
            dispatchFlags = dispatchFlags & 0xfffffffe;
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
          }
          _gleUpdateDispatchCodeChange(glContext,dispatchFlags);
          if (*(char *)(glContext + 0x759d) == '\0') goto errorFramebufferOperationIfUnset;
        }
      }
      else {
        _gleSwitchToNonRevertRenderer(glContext);
      }
      remaining2 = 0x13;
      do {
        *changeWordCursor = 0;
        changeWordCursor = changeWordCursor + 1;
        remaining2 = remaining2 + -1;
      } while (remaining2 != 0);
    }
  }
  changeWord3ThenDispatchFlagsThenArrayTypeFlags = 0;
  if (*(char *)(glContext + 0x7580) == '\0') {
    loopIndex3 = 0;
    arrayTypeBytePtr = drawRecord + 10;
    do {
      enabledArrayBitsShifted = *(uint *)(glContext + 0x514c) >> (loopIndex3 & 0x3f);
      if ((enabledArrayBitsShifted & 1) == 0) {
        if (enabledArrayBitsShifted == 0) break;
      }
      else if (*(char *)arrayTypeBytePtr == '\x10') {
        changeWord3ThenDispatchFlagsThenArrayTypeFlags = 3;
      }
      else if (*(char *)arrayTypeBytePtr == '\f') {
        changeWord3ThenDispatchFlagsThenArrayTypeFlags = changeWord3ThenDispatchFlagsThenArrayTypeFlags | 1;
      }
      loopIndex3 = loopIndex3 + 1;
      arrayTypeBytePtr = (uint *)((int)arrayTypeBytePtr + 1);
    } while( true );
  }
  *(uint **)(glContext + 0x48ec) = drawArrayState;
  *(uint **)(glContext + 0x48f0) = drawRecord + 0x10;
  vertexArrayFunc = _gleGetVertexArrayFunc(glContext);
  _gleDrawArraysOrElements_Core
            (glContext,drawMode,0,countThenRecordFlags,changeWord3ThenDispatchFlagsThenArrayTypeFlags,-(uint)*(byte *)((int)drawRecord + 0x22) >> 0x1f,0,vertexArrayFunc);
  *(undefined4 *)(glContext + 0x48ec) = 0;
  countThenRecordFlags = *drawRecord;
syncDrawArraysState:
  if ((countThenRecordFlags & 4) == 0) {
    return 0x10;
  }
  ((void (*)())_gleDrawArraysSyncState)(glContext,drawArrayState);
  return 0x10;
}

/* _gleCreateDrawArraysOrElementsVertexObject @ 0x44830 (308 bytes) */
double _gleCreateDrawArraysOrElementsVertexObject(glContext, drawVertexDescriptor)
  undefined4 glContext;
  uint *drawVertexDescriptor;
{
  int attribRecord;
  uint vertexArrayObject;
  uint attribBitHigh;
  uint *vertexDataStart;
  uint descriptorWord7ThenWord2;
  uint *attribDataCursor;
  uint attribByteSize;
  int loopIndex;
  int pluginVertexArray;
  longlong attribBit;
  
  vertexArrayObject = _gleCreateVertexArrayObject(glContext,0xffffffff);
  pluginVertexArray = vertexArrayObject + 0x10;
  drawVertexDescriptor[1] = vertexArrayObject;
  *(undefined2 *)(vertexArrayObject + 0x342) = 0x85be;
  _gleCreatePluginVertexArray(glContext,pluginVertexArray);
  vertexDataStart = drawVertexDescriptor + 0x10;
  descriptorWord7ThenWord2 = drawVertexDescriptor[7];
  loopIndex = 1;
  attribDataCursor = vertexDataStart;
  while( true ) {
    attribByteSize = (uint)*(byte *)((int)drawVertexDescriptor + loopIndex + 0x20);
    if (attribByteSize != 0) {
      attribBit = ___ashldi3(0,1,loopIndex + 0x10);
      attribBitHigh = (uint)((ulonglong)attribBit >> 0x20);
      attribRecord = loopIndex * 0x18 + pluginVertexArray;
      *(uint **)(attribRecord + 0x20) = attribDataCursor;
      *(short *)(attribRecord + 0x2a) = (short)((int)attribByteSize >> 2);
      attribDataCursor = (uint *)((int)attribDataCursor + attribByteSize);
      *(undefined2 *)(attribRecord + 0x28) = 0x1406;
      *(uint *)(attribRecord + 0x24) = descriptorWord7ThenWord2;
      *(uint *)(vertexArrayObject + 0x330) = *(uint *)(vertexArrayObject + 0x330) | attribBitHigh;
      *(uint *)(vertexArrayObject + 0x334) = *(uint *)(vertexArrayObject + 0x334) | (uint)attribBit;
      *(uint *)(vertexArrayObject + 0x350) = *(uint *)(vertexArrayObject + 0x350) | attribBitHigh;
      *(uint *)(vertexArrayObject + 0x354) = *(uint *)(vertexArrayObject + 0x354) | (uint)attribBit;
    }
    if (loopIndex == 0) break;
    if (loopIndex < 0x1f) {
      loopIndex = loopIndex + 1;
    }
    else {
      loopIndex = 0;
    }
  }
  descriptorWord7ThenWord2 = drawVertexDescriptor[2];
  *drawVertexDescriptor = *drawVertexDescriptor | 1;
  *(uint *)(vertexArrayObject + 0x348) = descriptorWord7ThenWord2;
  *(uint **)(vertexArrayObject + 0x344) = vertexDataStart;
  *(undefined4 *)(vertexArrayObject + 0x350) = *(undefined4 *)(vertexArrayObject + 0x350);
  *(uint *)(vertexArrayObject + 0x354) = *(uint *)(vertexArrayObject + 0x354) | 3;
  ((void (*)())_gleFlushPluginVertexArray)(glContext,pluginVertexArray,descriptorWord7ThenWord2,vertexDataStart);
  return;
}

/* _gleFlushPluginVertexArray @ 0x44964 (212 bytes) */
void _gleFlushPluginVertexArray(glContext, pluginVertexArrayThenHandleCursor, forwardedArg3, forwardedArg4)
  int glContext;
  undefined4 *pluginVertexArrayThenHandleCursor;
  undefined4 forwardedArg3;
  undefined4 forwardedArg4;
{
  int *rendererFuncs;
  undefined4 *rendererContext;
  int callbackResult;
  undefined4 rendererVertexArrayHandle;
  undefined4 noPriorRendererReturnedOne;
  int rendererBase;
  uint loopIndex;
  uint pendingDirtyWord0;
  uint pendingDirtyWord1;
  undefined4 *cursor;
  
  rendererBase = glContext + 0x10000;
  pendingDirtyWord0 = pluginVertexArrayThenHandleCursor[0xd0];
  pendingDirtyWord1 = pluginVertexArrayThenHandleCursor[0xd1];
  pluginVertexArrayThenHandleCursor[0xd0] = 0;
  pluginVertexArrayThenHandleCursor[0xd1] = 0;
  noPriorRendererReturnedOne = 1;
  loopIndex = 0;
  cursor = pluginVertexArrayThenHandleCursor + 0x114;
  while( true ) {
    cursor[1] = cursor[1] | pendingDirtyWord0;
    cursor[2] = cursor[2] | pendingDirtyWord1;
    cursor = cursor + 0x23;
    rendererFuncs = (int *)(rendererBase + -0x777c);
    loopIndex = loopIndex + 1;
    rendererVertexArrayHandle = *pluginVertexArrayThenHandleCursor;
    pluginVertexArrayThenHandleCursor = pluginVertexArrayThenHandleCursor + 1;
    rendererContext = (undefined4 *)(rendererBase + -0x7a54);
    rendererBase = rendererBase + 0x2e0;
    callbackResult = (**(code **)(*rendererFuncs + 0x1ac))(*rendererContext,rendererVertexArrayHandle,forwardedArg3,forwardedArg4,noPriorRendererReturnedOne);
    if (loopIndex == *(byte *)(glContext + 0x85a4)) break;
    if (callbackResult == 1) {
      noPriorRendererReturnedOne = 0;
    }
  }
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x100000;
  return;
}

/* _gleSetCurrentVertexObject @ 0x44a38 (152 bytes) */
int _gleSetCurrentVertexObject(glContext, vertexObject)
  int glContext;
  int vertexObject;
{
  undefined4 rendererHandle;
  undefined4 *srcCursor;
  undefined4 *dstCursor;
  int loopIndex;
  
  if (vertexObject != *(int *)(glContext + 0x4a60)) {
    _gleUpdateDrawArraysFuncs(glContext);
  }
  loopIndex = 0;
  *(int *)(glContext + 0x4a60) = vertexObject;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    srcCursor = (undefined4 *)(vertexObject + 0x10);
    dstCursor = (undefined4 *)(glContext + 0x8874);
    do {
      rendererHandle = *srcCursor;
      loopIndex = loopIndex + 1;
      srcCursor = srcCursor + 1;
      *dstCursor = rendererHandle;
      dstCursor = dstCursor + 0xb8;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  *(undefined4 *)(glContext + 0x488c) = 0;
  *(undefined4 *)(glContext + 0x4890) = 0;
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x100000;
  ((void (*)())_gleResetVACachePointers)(glContext);
  return;
}

/* _gleResetVACachePointers @ 0x44ad0 (72 bytes) */
void _gleResetVACachePointers(glContext)
  int glContext;
{
  int *srcCursor;
  int *dstCursor;
  int arrayPointer;
  int bufferObject;
  int *srcCursor2;
  int remaining;
  
  remaining = 0x20;
  dstCursor = (int *)(glContext + 0x48f8);
  srcCursor2 = (int *)(*(int *)(glContext + 0x4a60) + 0x30);
  srcCursor = (int *)(*(int *)(glContext + 0x4a60) + 0x360);
  do {
    bufferObject = *srcCursor;
    srcCursor = srcCursor + 1;
    arrayPointer = *srcCursor2;
    srcCursor2 = srcCursor2 + 6;
    if (bufferObject != 0) {
      arrayPointer = arrayPointer + *(int *)(bufferObject + 0x30);
    }
    *dstCursor = arrayPointer;
    dstCursor = dstCursor + 1;
    remaining = remaining + -1;
  } while (remaining != 0);
  return;
}

/* _gleSetClientEnableFlag @ 0x44b18 (684 bytes) */
double _gleSetClientEnableFlag(glContext, array, enable)
  int glContext;
  uint array;
  uint enable;
{
  int clientState;
  uint newEnableWord330;
  uint newEnableWord334;
  uint enableBitsWord330;
  uint enableBitsWord334;
  longlong arrayBits64;
  
  clientState = *(int *)(glContext + 0x4a60);
  if (array == 0x8079) {
    enableBitsWord334 = 0x400000;
  }
  else if (array < 0x807a) {
    if (array == 0x8076) {
      enableBitsWord334 = 0x40000;
      arrayBits64 = 2;
      goto applyClientEnableBits;
    }
    if (0x8076 < array) {
      if (array == 0x8077) {
        *(ushort *)(glContext + 0x48ea) = (ushort)(-enable >> 0x1f);
        return;
      }
      if (array != 0x8078) {
raiseInvalidEnumIfUnset:
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        *(undefined4 *)(glContext + 0x7574) = 0x500;
        return;
      }
      arrayBits64 = ___ashldi3(0,0x1000000,*(undefined4 *)(glContext + 0x53d8));
      enableBitsWord334 = (uint)arrayBits64;
      goto applyClientEnableBits;
    }
    if (array == 0x8074) {
      enableBitsWord334 = 0x10000;
      arrayBits64 = 0x1d;
      goto applyClientEnableBits;
    }
    if (array != 0x8075) goto raiseInvalidEnumIfUnset;
    enableBitsWord334 = 0x20000;
  }
  else {
    if (array == 0x851d) {
      if (*(byte *)(glContext + 0x465c) == enable) {
        return;
      }
      _gleUpdateDrawArraysFuncs(glContext);
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x100000;
      *(byte *)(glContext + 0x465c) = (byte)(-enable >> 0x1f);
      return;
    }
    if (array < 0x851e) {
      if (array == 0x8457) {
        enableBitsWord334 = 0x80000;
      }
      else {
        if (array != 0x845e) goto raiseInvalidEnumIfUnset;
        enableBitsWord334 = 0x100000;
      }
    }
    else if (array == 0x86ad) {
      enableBitsWord334 = 0x200000;
    }
    else {
      if (array != 0x8a0c) goto raiseInvalidEnumIfUnset;
      enableBitsWord334 = 0x800000;
    }
  }
  arrayBits64 = 0;
applyClientEnableBits:
  enableBitsWord330 = (uint)((ulonglong)arrayBits64 >> 0x20);
  if (enable == 0) {
    if ((*(uint *)(clientState + 0x330) == 0 && enableBitsWord330 == 0) &&
        (*(uint *)(clientState + 0x334) == 0 && enableBitsWord334 == 0)) {
      return;
    }
    newEnableWord330 = *(uint *)(clientState + 0x330) & ~enableBitsWord330;
    newEnableWord334 = *(uint *)(clientState + 0x334) & ~enableBitsWord334;
  }
  else {
    if ((*(uint *)(clientState + 0x330) & enableBitsWord330) != 0 || (*(uint *)(clientState + 0x334) & enableBitsWord334) != 0) {
      return;
    }
    newEnableWord330 = *(uint *)(clientState + 0x330) | enableBitsWord330;
    newEnableWord334 = *(uint *)(clientState + 0x334) | enableBitsWord334;
  }
  *(uint *)(clientState + 0x330) = newEnableWord330;
  *(uint *)(clientState + 0x334) = newEnableWord334;
  *(uint *)(clientState + 0x350) = *(uint *)(clientState + 0x350) | enableBitsWord330;
  *(uint *)(clientState + 0x354) = *(uint *)(clientState + 0x354) | enableBitsWord334;
  *(undefined4 *)(glContext + 0x488c) = 0;
  *(undefined4 *)(glContext + 0x4890) = 0;
  *(uint *)(glContext + 0x497c) = *(uint *)(glContext + 0x497c) | (uint)arrayBits64;
  *(undefined4 *)(glContext + 0x4894) = 0;
  if (((*(int *)(clientState + 0x344) != 0) || (*(int *)(clientState + 0x358) != 0)) ||
     (*(int *)(glContext + 0x49a0) != 0)) {
    *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x100000;
  }
  return;
}

/* _gleSetupOutOfLineDrawPointers @ 0x44dc4 (416 bytes) */
double _gleSetupOutOfLineDrawPointers(glContext, drawRecord)
  int glContext;
  int drawRecord;
{
  int loopIndex;
  byte componentCount;
  int attribData;
  int attribTableOffset;
  int vertexArrayState;
  int attribPointerEntry;
  uint previousMask2High;
  uint previousMask2Low;
  uint previousEnableMaskHigh;
  uint previousEnableMaskLow;
  undefined4 vertexStride;
  int dataOffsetThenEnd;
  uint attribMaskHigh;
  uint attribMaskLow;
  int attribPointerTable;
  int attribSizeEntry;
  int *dstCursor;
  int loopIndex2;
  longlong attribBit64;
  
  vertexArrayState = *(int *)(glContext + 0x4a60);
  vertexStride = *(undefined4 *)(drawRecord + 8);
  attribMaskHigh = 0;
  attribPointerTable = vertexArrayState + 0x10;
  attribMaskLow = 0x10000;
  dataOffsetThenEnd = 0;
  loopIndex2 = 1;
  dstCursor = (int *)(glContext + 0x48fc);
  do {
    attribSizeEntry = drawRecord + loopIndex2;
    componentCount = *(byte *)(attribSizeEntry + 0xc) >> 2;
    if (componentCount == 0) {
      *dstCursor = 0;
      *(undefined4 *)(loopIndex2 * 0x18 + attribPointerTable + 0x20) = 0;
    }
    else {
      attribData = drawRecord + 0x2c + dataOffsetThenEnd;
      *dstCursor = attribData;
      attribPointerEntry = loopIndex2 * 0x18 + attribPointerTable;
      *(int *)(attribPointerEntry + 0x20) = attribData;
      *(ushort *)(attribPointerEntry + 0x2a) = (ushort)componentCount;
      *(undefined2 *)(attribPointerEntry + 0x28) = 0x1406;
      *(undefined4 *)(attribPointerEntry + 0x24) = vertexStride;
      attribBit64 = ___ashldi3(0,0x10000,loopIndex2);
      attribMaskHigh = attribMaskHigh | (uint)((ulonglong)attribBit64 >> 0x20);
      attribMaskLow = attribMaskLow | (uint)attribBit64;
    }
    attribTableOffset = loopIndex2 * 0x18;
    loopIndex2 = loopIndex2 + 1;
    *(undefined4 *)(attribTableOffset + attribPointerTable + 0x34) = 0;
    dstCursor = dstCursor + 1;
    dataOffsetThenEnd = dataOffsetThenEnd + (uint)*(byte *)(attribSizeEntry + 0xc);
  } while (loopIndex2 < 0x20);
  dataOffsetThenEnd = drawRecord + 0x2c + dataOffsetThenEnd;
  *(int *)(glContext + 0x48f8) = dataOffsetThenEnd;
  *(int *)(vertexArrayState + 0x30) = dataOffsetThenEnd;
  loopIndex = 0;
  *(undefined4 *)(vertexArrayState + 0x34) = vertexStride;
  *(ushort *)(vertexArrayState + 0x3a) = (ushort)(*(byte *)(drawRecord + 0xc) >> 2);
  *(undefined4 *)(glContext + 0x488c) = 0;
  *(undefined4 *)(glContext + 0x4890) = 0;
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x100000;
  previousEnableMaskHigh = *(uint *)(vertexArrayState + 0x330);
  previousEnableMaskLow = *(uint *)(vertexArrayState + 0x334);
  previousMask2High = *(uint *)(vertexArrayState + 0x350);
  previousMask2Low = *(uint *)(vertexArrayState + 0x354);
  *(uint *)(vertexArrayState + 0x330) = attribMaskHigh;
  *(uint *)(vertexArrayState + 0x334) = attribMaskLow;
  *(undefined4 *)(vertexArrayState + 0x350) = 0;
  *(undefined4 *)(vertexArrayState + 0x354) = 0;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    vertexArrayState = vertexArrayState + 0x460;
    do {
      loopIndex = loopIndex + 1;
      *(uint *)(vertexArrayState + 4) = *(uint *)(vertexArrayState + 4) | previousMask2High | attribMaskHigh | attribMaskHigh ^ previousEnableMaskHigh;
      *(uint *)(vertexArrayState + 8) = *(uint *)(vertexArrayState + 8) | previousMask2Low | attribMaskLow | attribMaskLow ^ previousEnableMaskLow;
      vertexArrayState = vertexArrayState + 0x8c;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x100000;
  return;
}

/* _gleExecuteVertexArrayRange @ 0x44f64 (168 bytes) */
int _gleExecuteVertexArrayRange(glContext, forwardedArg2, forwardedArg3, forwardedArg4, forwardedArg5, forwardedArg6, forwardedArg7)
  int glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
  undefined4 forwardedArg4;
  undefined4 forwardedArg5;
  undefined4 forwardedArg6;
  undefined4 forwardedArg7;
{
  double f0;
  
  f0 = (double)FLOAT_00108e50;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  (**(code **)(glContext + 0x4888))
            (glContext,forwardedArg2,forwardedArg3,forwardedArg4,forwardedArg5,*(undefined4 *)(glContext + 0x4854),forwardedArg7,f0,f0
             ,f0,f0);
  return (**(code **)(glContext + 0x4708))
            (*(undefined4 *)(glContext + 0x4688),forwardedArg2,forwardedArg3,forwardedArg4,forwardedArg5,forwardedArg6,forwardedArg7,
             *(undefined4 *)(glContext + 0x4854));
}

/* _gleDrawArraysSyncState @ 0x4500c (736 bytes) */
void _gleDrawArraysSyncState(glContext, arrayBatch)
  int glContext;
  int arrayBatch;
{
  int loopIndex2;
  int remaining2;
  int loopIndex;
  undefined4 *normalZ;
  undefined4 *secondaryColorB;
  byte normalSize;
  byte secondaryColorSize;
  undefined1 edgeFlagByte;
  undefined4 glContextWord20;
  undefined4 glContextWord24;
  undefined4 componentValue;
  int attribCursor;
  byte *srcCursor;
  uint colorSize;
  uint attribSize;
  uint texCoordSize;
  uint fogOrWeightSize;
  int texCoordCursor;
  undefined4 *lastVertexFieldCursor;
  int remaining;
  
  normalSize = *(byte *)(arrayBatch + 0xd);
  glContextWord20 = *(undefined4 *)(glContext + 0x20);
  glContextWord24 = *(undefined4 *)(glContext + 0x24);
  lastVertexFieldCursor = (undefined4 *)(arrayBatch + 0x2c + *(int *)(arrayBatch + 8) * (*(int *)(arrayBatch + 4) + -1));
  if (normalSize != 0) {
    *(undefined4 *)(glContext + 0x2b0) = *lastVertexFieldCursor;
    *(undefined4 *)(glContext + 0x2b4) = lastVertexFieldCursor[1];
    normalZ = lastVertexFieldCursor + 2;
    lastVertexFieldCursor = (undefined4 *)((int)lastVertexFieldCursor + (uint)normalSize);
    *(undefined4 *)(glContext + 0x2b8) = *normalZ;
  }
  colorSize = (uint)*(byte *)(arrayBatch + 0xe);
  if (colorSize != 0) {
    *(undefined4 *)(glContext + 0x2a0) = *lastVertexFieldCursor;
    *(undefined4 *)(glContext + 0x2a4) = lastVertexFieldCursor[1];
    *(undefined4 *)(glContext + 0x2a8) = lastVertexFieldCursor[2];
    componentValue = glContextWord24;
    if (colorSize == 0x10) {
      componentValue = lastVertexFieldCursor[3];
    }
    lastVertexFieldCursor = (undefined4 *)((int)lastVertexFieldCursor + colorSize);
    *(undefined4 *)(glContext + 0x2ac) = componentValue;
    if (*(char *)(glContext + 0x4df8) != '\0') {
      (**(code **)(glContext + 0x4de0))(glContext,glContext + 0x2a0);
    }
  }
  if (*(byte *)(arrayBatch + 0xf) != 0) {
    componentValue = *lastVertexFieldCursor;
    lastVertexFieldCursor = (undefined4 *)((int)lastVertexFieldCursor + (uint)*(byte *)(arrayBatch + 0xf));
    *(undefined4 *)(glContext + 0x2cc) = componentValue;
  }
  secondaryColorSize = *(byte *)(arrayBatch + 0x10);
  if (secondaryColorSize != 0) {
    *(undefined4 *)(glContext + 0x2c0) = *lastVertexFieldCursor;
    *(undefined4 *)(glContext + 0x2c4) = lastVertexFieldCursor[1];
    secondaryColorB = lastVertexFieldCursor + 2;
    lastVertexFieldCursor = (undefined4 *)((int)lastVertexFieldCursor + (uint)secondaryColorSize);
    *(undefined4 *)(glContext + 0x2c8) = *secondaryColorB;
  }
  fogOrWeightSize = (uint)*(byte *)(arrayBatch + 0x11);
  if (fogOrWeightSize != 0) {
    *(undefined4 *)(glContext + 0x2d0) = *lastVertexFieldCursor;
    componentValue = glContextWord20;
    if (7 < fogOrWeightSize) {
      componentValue = lastVertexFieldCursor[1];
    }
    *(undefined4 *)(glContext + 0x2d4) = componentValue;
    componentValue = glContextWord20;
    if (0xb < fogOrWeightSize) {
      componentValue = lastVertexFieldCursor[2];
    }
    *(undefined4 *)(glContext + 0x2d8) = componentValue;
    componentValue = glContextWord20;
    if (fogOrWeightSize == 0x10) {
      componentValue = lastVertexFieldCursor[3];
    }
    *(undefined4 *)(glContext + 0x2dc) = componentValue;
    lastVertexFieldCursor = (undefined4 *)((int)lastVertexFieldCursor + fogOrWeightSize);
  }
  if (*(byte *)(arrayBatch + 0x12) != 0) {
    edgeFlagByte = *(undefined1 *)lastVertexFieldCursor;
    lastVertexFieldCursor = (undefined4 *)((int)lastVertexFieldCursor + (uint)*(byte *)(arrayBatch + 0x12));
    *(undefined1 *)(glContext + 0x2ec) = edgeFlagByte;
  }
  remaining = 8;
  loopIndex2 = 0;
  srcCursor = (byte *)(arrayBatch + 0x14);
  texCoordCursor = glContext;
  do {
    texCoordSize = (uint)*srcCursor;
    srcCursor = srcCursor + 1;
    if (texCoordSize != 0) {
      *(undefined4 *)(texCoordCursor + 0x120) = *lastVertexFieldCursor;
      if (texCoordSize == 0x10) {
        *(uint *)(glContext + 0x486c) = *(uint *)(glContext + 0x486c) | 3;
        *(undefined4 *)(texCoordCursor + 0x124) = lastVertexFieldCursor[1];
        *(undefined4 *)(texCoordCursor + 0x128) = lastVertexFieldCursor[2];
        *(undefined4 *)(texCoordCursor + 300) = lastVertexFieldCursor[3];
      }
      else if (texCoordSize == 0xc) {
        *(uint *)(glContext + 0x486c) = *(uint *)(glContext + 0x486c) | 1;
        *(undefined4 *)(texCoordCursor + 0x124) = lastVertexFieldCursor[1];
        componentValue = lastVertexFieldCursor[2];
        *(undefined4 *)(texCoordCursor + 300) = glContextWord24;
        *(undefined4 *)(texCoordCursor + 0x128) = componentValue;
      }
      else {
        componentValue = glContextWord20;
        if (texCoordSize == 8) {
          componentValue = lastVertexFieldCursor[1];
        }
        *(undefined4 *)(texCoordCursor + 0x124) = componentValue;
        *(undefined4 *)(loopIndex2 + glContext + 300) = glContextWord24;
        *(undefined4 *)(loopIndex2 + glContext + 0x128) = glContextWord20;
      }
    }
    lastVertexFieldCursor = (undefined4 *)((int)lastVertexFieldCursor + texCoordSize);
    loopIndex2 = loopIndex2 + 0x10;
    texCoordCursor = texCoordCursor + 0x10;
    remaining = remaining + -1;
  } while (remaining != 0);
  srcCursor = (byte *)(arrayBatch + 0x1d);
  remaining2 = 0xf;
  loopIndex = 0x11;
  attribCursor = glContext + 0x110;
  do {
    attribSize = (uint)*srcCursor;
    srcCursor = srcCursor + 1;
    if (attribSize != 0) {
      *(undefined4 *)(attribCursor + 0xa0) = *lastVertexFieldCursor;
      componentValue = glContextWord20;
      if (7 < attribSize) {
        componentValue = lastVertexFieldCursor[1];
      }
      *(undefined4 *)(attribCursor + 0xa4) = componentValue;
      componentValue = glContextWord20;
      if (0xb < attribSize) {
        componentValue = lastVertexFieldCursor[2];
      }
      *(undefined4 *)(loopIndex * 0x10 + glContext + 0xa8) = componentValue;
      componentValue = glContextWord24;
      if (attribSize == 0x10) {
        componentValue = lastVertexFieldCursor[3];
      }
      *(undefined4 *)(loopIndex * 0x10 + glContext + 0xac) = componentValue;
    }
    lastVertexFieldCursor = (undefined4 *)((int)lastVertexFieldCursor + attribSize);
    loopIndex = loopIndex + 1;
    attribCursor = attribCursor + 0x10;
    remaining2 = remaining2 + -1;
  } while (remaining2 != 0);
  return;
}

/* _glRotateX_ListExec @ 0x452ec (44 bytes) */
undefined4 _glRotateX_ListExec(undefined4 glContext,float *recordedArgs,double unusedFloatArg1,double unusedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  double incomingStackWord_ffffffc8;
  double incomingStackWord_ffffffd0;
  double incomingStackWord_ffffffd8;
  
  ((void (*)())_glRotateX_Exec)(glContext,(double)*recordedArgs,(double)recordedArgs[1],forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,
                  forwardedFloatArg7,forwardedFloatArg8,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0,incomingStackWord_ffffffc8,
                  incomingStackWord_ffffffd0,incomingStackWord_ffffffd8);
  return 8;
}

/* _glNormal_ListExec @ 0x45318 (32 bytes) */
int _glNormal_ListExec(glContext, recordedArgs)
  int glContext;
  undefined4 *recordedArgs;
{
  undefined4 normalY;
  undefined4 normalZ;
  
  normalY = recordedArgs[1];
  normalZ = recordedArgs[2];
  *(undefined4 *)(glContext + 0x2b0) = *recordedArgs;
  *(undefined4 *)(glContext + 0x2b4) = normalY;
  *(undefined4 *)(glContext + 0x2b8) = normalZ;
  return 0xc;
}

/* _glPopMatrix_ListExec @ 0x45338 (36 bytes) */
int _glPopMatrix_ListExec(glContext)
  undefined4 glContext;
{
  _glPopMatrix_Exec(glContext);
  return 0;
}

/* _glLineWidth_ListExec @ 0x4535c (40 bytes) */
int _glLineWidth_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  float *recordedArgs;
{
  ((void (*)())_glLineWidth_Exec)(glContext,(double)*recordedArgs);
  return 4;
}

/* _gleDrawArraysOrElementsOutOfLine_ListExec @ 0x45384 (1496 bytes) */
int _gleDrawArraysOrElementsOutOfLine_ListExec(glContext, recordedArgs)
  int glContext;
  int *recordedArgs;
{
  int remaining2;
  int loopIndex2;
  int remaining;
  int loopIndex;
  undefined4 drawCountThenGlErrorCode;
  bool rendererInfoByte79Clear;
  bool rendererInfoByte79Clear2;
  bool noStateChangePending;
  char rendererInfoByte79;
  uint enabledMaskShifted;
  int *srcCursor2;
  char *srcCursor;
  undefined4 vertexArrayFunc;
  int dirtyArrayWord;
  int dirtyArrayWord2;
  int framebufferObject;
  int *incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int rangeExecResult;
  int matrixChangeBits;
  uint recordedFlagsWord;
  uint arrayTypeFlags;
  uint dispatchFlags;
  uint changeWord3;
  uint loopIndex3;
  int *modeWord;
  uint *recordedArgsBase;
  int drawRecord;
  int *changeWordCursor;
  int *pendingChangeWords;
  double forwardedFloatArg1ThenCalleeResult;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterCall3;
  double f1AfterCall4;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  recordedArgsBase = *(uint **)((int)recordedArgs - *recordedArgs);
  drawRecord = (int)recordedArgsBase + recordedArgs[1];
  modeWord = *(int **)((int)recordedArgsBase + recordedArgs[1]);
  drawCountThenGlErrorCode = *(undefined4 *)(drawRecord + 4);
  if ((-1 < *(short *)(glContext + 0x4a10)) ||
     (((*(char *)(glContext + 0x4664) != '\0' && (*(int *)(*(int *)(glContext + 0x5420) + 0x4cc) == 0))
      || (*(char *)(glContext + 0x759c) == '\0')))) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return 8;
    }
    drawCountThenGlErrorCode = 0x502;
    goto storeGlErrorReturn;
  }
  forwardedFloatArg1ThenCalleeResult = (double)((double (*)())_gleSetupOutOfLineDrawPointers)(glContext,drawRecord);
  matrixChangeBits = *(int *)(glContext + 0x50ac);
  if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenCalleeResult = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    pendingChangeWords = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixChangeBits,forwardedFloatArg1ThenCalleeResult,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5
                 ,incomingFpr6,incomingFpr7,incomingFpr8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      forwardedFloatArg1ThenCalleeResult = forwardedFloatArg1ThenCalleeResult;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
reloadChangeWord3:
      changeWord3 = *(uint *)(glContext + 0x31c);
    }
    else {
      loopIndex = 0;
      srcCursor2 = (int *)(glContext + 0x324);
      do {
        dirtyArrayWord = *srcCursor2;
        srcCursor2 = srcCursor2 + 1;
        if (dirtyArrayWord != 0) {
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
          break;
        }
        loopIndex = loopIndex + 1;
      } while (loopIndex < 9);
      changeWord3 = *(uint *)(glContext + 0x31c);
      if ((changeWord3 & 0x15555) != 0) {
        if (*(char *)(glContext + 0x2e54) != '\0') {
          incomingR5 = (int *)0x0;
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          incomingR5 = (int *)((int)((unsigned char *)0x0) + 1);
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto reloadChangeWord3;
      }
    }
    rendererInfoByte79Clear = rendererInfoByte79 == '\0';
    if (rendererInfoByte79Clear) {
      changeWord3 = changeWord3 & 0x17000000;
    }
    else {
      changeWord3 = changeWord3 & 0x17ffffff;
    }
    if (rendererInfoByte79Clear) {
      noStateChangePending = ((*pendingChangeWords == 0 && *(int *)(glContext + 0x314) == 0) && changeWord3 == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    else {
      noStateChangePending = (((*pendingChangeWords == 0 && *(int *)(glContext + 0x314) == 0) &&
               (*(uint *)(glContext + 0x318) & 0xfffffffd) == 0) && changeWord3 == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    if (noStateChangePending) goto checkVertexArrayRange;
    if (*(char *)(glContext + 0x85a8) != *(char *)(glContext + 0x85a6)) {
      forwardedFloatArg1ThenCalleeResult = (double)_gleSwitchToNonRevertRenderer(glContext);
clearPendingChangeWords:
      remaining = 0x13;
      incomingR5 = pendingChangeWords;
      do {
        *incomingR5 = 0;
        incomingR5 = incomingR5 + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
      goto checkVertexArrayRange;
    }
    dispatchFlags = (**(code **)(glContext + 0x4788))
                      (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,pendingChangeWords);
    if ((((dispatchFlags & 3) == (uint)*(byte *)(glContext + 0x7580)) &&
        ((dispatchFlags & 4) == (uint)*(byte *)(glContext + 0x7581))) &&
       (forwardedFloatArg1ThenCalleeResult = f1AfterCall2, (dispatchFlags & 8) == (uint)(*(char *)(glContext + 0x759d) == '\0')))
    goto clearPendingChangeWords;
    if ((dispatchFlags & 4) == 0) {
      dispatchFlags = dispatchFlags & 0xfffffffe;
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
    }
    forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
    if (*(char *)(glContext + 0x759d) != '\0') goto clearPendingChangeWords;
errorFramebufferOperationIfUnset:
    if (*(int *)(glContext + 0x7574) != 0) {
      return 8;
    }
    drawCountThenGlErrorCode = 0x506;
storeGlErrorReturn:
    *(undefined4 *)(glContext + 0x7574) = drawCountThenGlErrorCode;
    return 8;
  }
checkVertexArrayRange:
  if (*(char *)(glContext + 0x7580) != '\0') {
    incomingR6 = 0;
    incomingR8 = 0x14ff;
    incomingR5 = modeWord;
    incomingR7 = drawCountThenGlErrorCode;
    rangeExecResult = ((int (*)())_gleExecuteVertexArrayRange)(glContext,0,modeWord,0,drawCountThenGlErrorCode,0x14ff,0);
    forwardedFloatArg1ThenCalleeResult = f1AfterCall3;
    if (rangeExecResult != 0) {
      recordedFlagsWord = *recordedArgsBase;
      goto syncDrawArraysState;
    }
  }
  matrixChangeBits = *(int *)(glContext + 0x50ac);
  if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenCalleeResult = f1AfterCall4;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    changeWordCursor = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixChangeBits,forwardedFloatArg1ThenCalleeResult,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5
                 ,incomingFpr6,incomingFpr7,incomingFpr8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
reloadChangeWord3AfterRange:
      changeWord3 = *(uint *)(glContext + 0x31c);
    }
    else {
      loopIndex2 = 0;
      srcCursor2 = (int *)(glContext + 0x324);
      do {
        dirtyArrayWord2 = *srcCursor2;
        srcCursor2 = srcCursor2 + 1;
        if (dirtyArrayWord2 != 0) {
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
          break;
        }
        loopIndex2 = loopIndex2 + 1;
      } while (loopIndex2 < 9);
      changeWord3 = *(uint *)(glContext + 0x31c);
      if ((changeWord3 & 0x15555) != 0) {
        if (*(char *)(glContext + 0x2e54) != '\0') {
          _gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          _gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto reloadChangeWord3AfterRange;
      }
    }
    rendererInfoByte79Clear2 = rendererInfoByte79 == '\0';
    if (rendererInfoByte79Clear2) {
      changeWord3 = changeWord3 & 0x17000000;
    }
    else {
      changeWord3 = changeWord3 & 0x17ffffff;
    }
    if (rendererInfoByte79Clear2) {
      noStateChangePending = ((*changeWordCursor == 0 && *(int *)(glContext + 0x314) == 0) && changeWord3 == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    else {
      noStateChangePending = (((*changeWordCursor == 0 && *(int *)(glContext + 0x314) == 0) &&
               (*(uint *)(glContext + 0x318) & 0xfffffffd) == 0) && changeWord3 == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    if (!noStateChangePending) {
      if (*(char *)(glContext + 0x85a8) == *(char *)(glContext + 0x85a6)) {
        dispatchFlags = (**(code **)(glContext + 0x4788))
                          (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,changeWordCursor);
        if ((((dispatchFlags & 3) != (uint)*(byte *)(glContext + 0x7580)) ||
            ((dispatchFlags & 4) != (uint)*(byte *)(glContext + 0x7581))) ||
           ((dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0'))) {
          if ((dispatchFlags & 4) == 0) {
            dispatchFlags = dispatchFlags & 0xfffffffe;
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
          }
          _gleUpdateDispatchCodeChange(glContext,dispatchFlags);
          if (*(char *)(glContext + 0x759d) == '\0') goto errorFramebufferOperationIfUnset;
        }
      }
      else {
        _gleSwitchToNonRevertRenderer(glContext);
      }
      remaining2 = 0x13;
      do {
        *changeWordCursor = 0;
        changeWordCursor = changeWordCursor + 1;
        remaining2 = remaining2 + -1;
      } while (remaining2 != 0);
    }
  }
  arrayTypeFlags = 0;
  if (*(char *)(glContext + 0x7580) == '\0') {
    loopIndex3 = 0;
    srcCursor = (char *)(drawRecord + 0x14);
    do {
      enabledMaskShifted = *(uint *)(glContext + 0x514c) >> (loopIndex3 & 0x3f);
      if ((enabledMaskShifted & 1) == 0) {
        if (enabledMaskShifted == 0) break;
      }
      else if (*srcCursor == '\x10') {
        arrayTypeFlags = 3;
      }
      else if (*srcCursor == '\f') {
        arrayTypeFlags = arrayTypeFlags | 1;
      }
      loopIndex3 = loopIndex3 + 1;
      srcCursor = srcCursor + 1;
    } while( true );
  }
  *(int *)(glContext + 0x48ec) = drawRecord;
  *(int *)(glContext + 0x48f0) = drawRecord + 0x2c;
  vertexArrayFunc = _gleGetVertexArrayFunc(glContext);
  _gleDrawArraysOrElements_Core
            (glContext,modeWord,0,drawCountThenGlErrorCode,arrayTypeFlags,-(uint)*(byte *)(drawRecord + 0xe) >> 0x1f,0,vertexArrayFunc);
  *(undefined4 *)(glContext + 0x48ec) = 0;
  recordedFlagsWord = *recordedArgsBase;
syncDrawArraysState:
  if ((recordedFlagsWord & 4) == 0) {
    return 8;
  }
  ((void (*)())_gleDrawArraysSyncState)(glContext,drawRecord);
  return 8;
}

