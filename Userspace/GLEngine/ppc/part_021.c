#include "decls.h"

/* _glOrtho_ListExec @ 0x793f0 (360 bytes) */
undefined4 _glOrtho_ListExec(int glContext,float *listRecord)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float translateY;
  float translateX;
  float column0W;
  float translateZ;
  float scaleX;
  float scaleZ;
  float scaleY;
  float *currentMatrix;
  
  currentMatrix = *(float **)(glContext + 0x4fec);
  if ((*(short *)(glContext + 0x4a10) < 0) && (*(int *)(glContext + 0x4ff4) < 0x18)) {
    translateY = listRecord[4];
    translateX = listRecord[3];
    column0W = currentMatrix[3];
    translateZ = listRecord[5];
    scaleX = *listRecord;
    scaleZ = listRecord[2];
    scaleY = listRecord[1];
    currentMatrix[0xc] = currentMatrix[0xc] + (currentMatrix[8] * translateZ + (*currentMatrix * translateX + currentMatrix[4] * translateY));
    currentMatrix[3] = column0W * scaleX;
    currentMatrix[0xd] = currentMatrix[0xd] + (currentMatrix[9] * translateZ + (currentMatrix[1] * translateX + currentMatrix[5] * translateY));
    currentMatrix[0xe] = currentMatrix[0xe] + (currentMatrix[10] * translateZ + (currentMatrix[2] * translateX + currentMatrix[6] * translateY));
    currentMatrix[0xf] = currentMatrix[0xf] + (currentMatrix[0xb] * translateZ + (column0W * translateX + currentMatrix[7] * translateY));
    *currentMatrix = *currentMatrix * scaleX;
    currentMatrix[1] = currentMatrix[1] * scaleX;
    currentMatrix[2] = currentMatrix[2] * scaleX;
    currentMatrix[4] = currentMatrix[4] * scaleY;
    currentMatrix[5] = currentMatrix[5] * scaleY;
    currentMatrix[6] = currentMatrix[6] * scaleY;
    currentMatrix[7] = currentMatrix[7] * scaleY;
    currentMatrix[0xb] = currentMatrix[0xb] * scaleZ;
    currentMatrix[8] = currentMatrix[8] * scaleZ;
    currentMatrix[9] = currentMatrix[9] * scaleZ;
    currentMatrix[10] = currentMatrix[10] * scaleZ;
    *(uint *)(glContext + 0x50ac) = *(uint *)(glContext + 0x50ac) | *(uint *)(glContext + 0x50a8);
    *(uint *)(glContext + 0x50b0) = *(uint *)(glContext + 0x50b0) | *(uint *)(glContext + 0x50a8);
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return 0x18;
}

/* _glOrtho_Comp @ 0x79558 (364 bytes) */
int _glOrtho_Comp(int glContext,double left,double right,double bottom,double top,double zNear,double zFar,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11)
{
  double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float rightMinusLeft;
  float nearMinusFar;
  float topMinusBottom;
  float absRange;
  float *listRecord;
  double inverseNearMinusFar;
  double inverseTopMinusBottom;
  double inverseRightMinusLeft;
  
  rightMinusLeft = (float)(right - left);
  nearMinusFar = (float)(zNear - zFar);
  topMinusBottom = (float)(top - bottom);
  absRange = rightMinusLeft;
  if (!(FLOAT_00108e50 <= rightMinusLeft)) {
    absRange = -rightMinusLeft;
  }
  if (!(absRange < FLOAT_00108e80)) {
    absRange = topMinusBottom;
    if (!(FLOAT_00108e50 <= topMinusBottom)) {
      absRange = -topMinusBottom;
    }
    if (!(absRange < FLOAT_00108e80)) {
      absRange = nearMinusFar;
      if (!(FLOAT_00108e50 <= nearMinusFar)) {
        absRange = -nearMinusFar;
      }
      if (!(absRange < FLOAT_00108e80)) {
        listRecord = (float *)_gleAddListItem(glContext,PTR__glOrtho_ListExec_00110230,0x18);
        if (listRecord == (float *)0x0) {
          return 0;
        }
        inverseNearMinusFar = (double)(1.0 / nearMinusFar);
        inverseRightMinusLeft = (double)(1.0 / rightMinusLeft);
        inverseTopMinusBottom = (double)(1.0 / topMinusBottom);
        listRecord[5] = (float)((zFar + zNear) * inverseNearMinusFar);
        listRecord[4] = (float)(-(top + bottom) * inverseTopMinusBottom);
        *listRecord = (float)(inverseRightMinusLeft + inverseRightMinusLeft);
        listRecord[3] = (float)(-(right + left) * inverseRightMinusLeft);
        listRecord[1] = (float)(inverseTopMinusBottom + inverseTopMinusBottom);
        listRecord[2] = (float)(inverseNearMinusFar + inverseNearMinusFar);
        return (int)listRecord;
      }
    }
  }
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return glContext;
}

/* _glOrtho_CompExec @ 0x796c4 (120 bytes) */
void _glOrtho_CompExec(undefined4 glContext,double left,double right,double bottom,double top,double zNear,double zFar,double forwardedFloatArg7,double forwardedFloatArg8,double forwardedFloatArg9,double forwardedFloatArg10,double forwardedFloatArg11)
{
  double forwardedFloatArg12; double forwardedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  double incomingStackWord_ffffff68;
  double incomingStackWord_ffffff70;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  
  ((int (*)())_glOrtho_Comp)(glContext,left,right,bottom,top,zNear,zFar,forwardedFloatArg7,forwardedFloatArg8,
                incomingStackWord_ffffff68,incomingStackWord_ffffff70,incomingStackWord_ffffff78,incomingStackWord_ffffff80,
                incomingStackWord_ffffff88);
  ((void (*)())_glOrtho_Exec)(glContext,left,right,bottom,top,zNear,zFar,forwardedFloatArg7,forwardedFloatArg8,
                forwardedFloatArg9,forwardedFloatArg10,forwardedFloatArg11,forwardedFloatArg12,forwardedFloatArg13);
  return;
}

/* _glBindProgramARB_Comp @ 0x7973c (84 bytes) */
int _glBindProgramARB_Comp(glContext, target, program)
  undefined4 glContext;
  undefined4 target;
  undefined4 program;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glBindProgramARB_ListExec_00110240,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = program;
    *listRecord = target;
  }
  return listRecord;
}

/* _glBindProgramARB_CompExec @ 0x79790 (64 bytes) */
void _glBindProgramARB_CompExec(glContext, target, program)
  undefined4 glContext;
  undefined4 target;
  undefined4 program;
{
  ((int (*)())_glBindProgramARB_Comp)(glContext,target,program);
  _glBindProgramARB_Exec(glContext,target,program);
  return;
}

/* _glBindProgramARB_ListExec @ 0x797d0 (44 bytes) */
int _glBindProgramARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glBindProgramARB_Exec(glContext,*listRecord,listRecord[1]);
  return 8;
}

/* _glIsProgramARB_Exec @ 0x797fc (168 bytes) */
int _glIsProgramARB_Exec(glContext, program)
  int glContext;
  undefined4 program;
{
  int sharedStateThenProgramObject;
  bool isProgram;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObject + 0x8028);
      sharedStateThenProgramObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObject = _gleLookupHashObject(sharedStateThenProgramObject + 0x4010,program);
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    isProgram = sharedStateThenProgramObject != 0;
  }
  else {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
    isProgram = false;
  }
  return isProgram;
}

/* _glProgramEnvParameter4dARB_Exec @ 0x798a4 (324 bytes) */
void _glProgramEnvParameter4dARB_Exec(int glContext,uint target,uint index,double x,double y,double z,double w)
{
  double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  byte dirtyBitNumber;
  uint changeWord3;
  uint expectedTarget;
  undefined4 glErrorCode;
  int glContextPtr5424;
  int envParameterArray;
  int dirtyWordAddress348;
  int programTypeIndex;
  int envParameter;
  int dirtyWordAddress324;
  
  if (target == 0x8620) {
    programTypeIndex = 0;
    if (index < 0x100) {
      changeWord3 = *(uint *)(glContext + 0x31c) | 0x800000;
markEnvParameterDirty:
      *(uint *)(glContext + 0x31c) = changeWord3;
      if (*(int *)(glContext + 0x5434) == 0) {
        dirtyBitNumber = *(byte *)(index + *(int *)(glContext + 0x5420) + 0x158);
      }
      else {
        dirtyBitNumber = *(byte *)(index + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x18c);
      }
      dirtyWordAddress324 = (dirtyBitNumber >> 3 & 0x1c) + glContext;
      glContextPtr5424 = *(int *)(glContext + 0x5424);
      *(uint *)(dirtyWordAddress324 + 0x324) = *(uint *)(dirtyWordAddress324 + 0x324) | 1 << (dirtyBitNumber & 0x1f);
      dirtyBitNumber = *(byte *)(index + glContextPtr5424 + 0x158);
      dirtyWordAddress348 = (dirtyBitNumber >> 3 & 0x1c) + glContext;
      *(uint *)(dirtyWordAddress348 + 0x348) = *(uint *)(dirtyWordAddress348 + 0x348) | 1 << (dirtyBitNumber & 0x1f);
      envParameterArray = *(int *)(programTypeIndex * 8 + glContext + 0x4668);
      envParameter = envParameterArray + index * 0x10;
      *(float *)(envParameterArray + index * 0x10) = (float)x;
      *(float *)(envParameter + 0xc) = (float)w;
      *(float *)(envParameter + 4) = (float)y;
      *(float *)(envParameter + 8) = (float)z;
      return;
    }
  }
  else {
    if (target < 0x8621) {
      expectedTarget = 0x8200;
    }
    else {
      expectedTarget = 0x8804;
    }
    if (target != expectedTarget) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    programTypeIndex = 1;
    if (index < 0x80) {
      changeWord3 = *(uint *)(glContext + 0x31c) | 0x2000000;
      goto markEnvParameterDirty;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x501;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glProgramEnvParameter4dvARB_Exec @ 0x799e8 (340 bytes) */
void _glProgramEnvParameter4dvARB_Exec(glContext, target, index, params)
  int glContext;
  uint target;
  uint index;
  double *params;
{
  byte dirtyBitIndex;
  uint dirtyFlagsOrExpectedTarget;
  undefined4 glErrorCode;
  int glContextPtr5424ThenDirtyWordAddress348;
  int programKindThenParamArrayThenRecord;
  int dirtyWordAddress324;
  
  if (target == 0x8620) {
    programKindThenParamArrayThenRecord = 0;
    if (index < 0x100) {
      dirtyFlagsOrExpectedTarget = *(uint *)(glContext + 0x31c) | 0x800000;
markEnvParameterDirty:
      *(uint *)(glContext + 0x31c) = dirtyFlagsOrExpectedTarget;
      if (*(int *)(glContext + 0x5434) == 0) {
        dirtyBitIndex = *(byte *)(index + *(int *)(glContext + 0x5420) + 0x158);
      }
      else {
        dirtyBitIndex = *(byte *)(index + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x18c);
      }
      dirtyWordAddress324 = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      glContextPtr5424ThenDirtyWordAddress348 = *(int *)(glContext + 0x5424);
      *(uint *)(dirtyWordAddress324 + 0x324) = *(uint *)(dirtyWordAddress324 + 0x324) | 1 << (dirtyBitIndex & 0x1f);
      dirtyBitIndex = *(byte *)(index + glContextPtr5424ThenDirtyWordAddress348 + 0x158);
      glContextPtr5424ThenDirtyWordAddress348 = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      *(uint *)(glContextPtr5424ThenDirtyWordAddress348 + 0x348) = *(uint *)(glContextPtr5424ThenDirtyWordAddress348 + 0x348) | 1 << (dirtyBitIndex & 0x1f);
      programKindThenParamArrayThenRecord = *(int *)(programKindThenParamArrayThenRecord * 8 + glContext + 0x4668);
      *(float *)(programKindThenParamArrayThenRecord + index * 0x10) = (float)*params;
      programKindThenParamArrayThenRecord = programKindThenParamArrayThenRecord + index * 0x10;
      *(float *)(programKindThenParamArrayThenRecord + 4) = (float)params[1];
      *(float *)(programKindThenParamArrayThenRecord + 8) = (float)params[2];
      *(float *)(programKindThenParamArrayThenRecord + 0xc) = (float)params[3];
      return;
    }
  }
  else {
    if (target < 0x8621) {
      dirtyFlagsOrExpectedTarget = 0x8200;
    }
    else {
      dirtyFlagsOrExpectedTarget = 0x8804;
    }
    if (target != dirtyFlagsOrExpectedTarget) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    programKindThenParamArrayThenRecord = 1;
    if (index < 0x80) {
      dirtyFlagsOrExpectedTarget = *(uint *)(glContext + 0x31c) | 0x2000000;
      goto markEnvParameterDirty;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x501;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glProgramEnvParameter4fARB_Exec @ 0x79b3c (308 bytes) */
void _glProgramEnvParameter4fARB_Exec(int glContext,uint target,uint index,float x,float y,float z,float w)
{
  byte dirtyBitIndex;
  uint changeWord3WithBit;
  uint expectedTarget;
  undefined4 glErrorCode;
  int glContextWord5424;
  int envParams;
  int dirtyWord348;
  int targetSlot;
  int envParam;
  int dirtyWord324;
  
  if (target == 0x8620) {
    targetSlot = 0;
    if (index < 0x100) {
      changeWord3WithBit = *(uint *)(glContext + 0x31c) | 0x800000;
markEnvParameterDirty:
      *(uint *)(glContext + 0x31c) = changeWord3WithBit;
      if (*(int *)(glContext + 0x5434) == 0) {
        dirtyBitIndex = *(byte *)(index + *(int *)(glContext + 0x5420) + 0x158);
      }
      else {
        dirtyBitIndex = *(byte *)(index + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x18c);
      }
      dirtyWord324 = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      glContextWord5424 = *(int *)(glContext + 0x5424);
      *(uint *)(dirtyWord324 + 0x324) = *(uint *)(dirtyWord324 + 0x324) | 1 << (dirtyBitIndex & 0x1f);
      dirtyBitIndex = *(byte *)(index + glContextWord5424 + 0x158);
      dirtyWord348 = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      *(uint *)(dirtyWord348 + 0x348) = *(uint *)(dirtyWord348 + 0x348) | 1 << (dirtyBitIndex & 0x1f);
      envParams = *(int *)(targetSlot * 8 + glContext + 0x4668);
      envParam = envParams + index * 0x10;
      *(float *)(envParams + index * 0x10) = (float)x;
      *(float *)(envParam + 0xc) = (float)w;
      *(float *)(envParam + 4) = (float)y;
      *(float *)(envParam + 8) = (float)z;
      return;
    }
  }
  else {
    if (target < 0x8621) {
      expectedTarget = 0x8200;
    }
    else {
      expectedTarget = 0x8804;
    }
    if (target != expectedTarget) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    targetSlot = 1;
    if (index < 0x80) {
      changeWord3WithBit = *(uint *)(glContext + 0x31c) | 0x2000000;
      goto markEnvParameterDirty;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x501;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glProgramEnvParameter4dARB_Comp @ 0x79c70 (124 bytes) */
void _glProgramEnvParameter4dARB_Comp(undefined4 glContext,undefined4 target,undefined4 index,double x,double y,double z,double w)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramEnvParameter4fvARB_ListExec_0011023c,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = index;
    listRecord[2] = (float)x;
    listRecord[3] = (float)y;
    listRecord[4] = (float)z;
    listRecord[5] = (float)w;
  }
  return;
}

/* _glProgramEnvParameter4dvARB_Comp @ 0x79cec (136 bytes) */
int _glProgramEnvParameter4dvARB_Comp(glContext, target, index, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 index;
  double *params;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramEnvParameter4fvARB_ListExec_0011023c,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = index;
    listRecord[2] = (float)*params;
    listRecord[3] = (float)params[1];
    listRecord[4] = (float)params[2];
    listRecord[5] = (float)params[3];
  }
  return listRecord;
}

/* _glProgramEnvParameter4fARB_Comp @ 0x79d74 (108 bytes) */
void _glProgramEnvParameter4fARB_Comp(undefined4 glContext,undefined4 target,undefined4 index,float x,float y,float z,float w)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramEnvParameter4fvARB_ListExec_0011023c,0x18);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[5] = (float)w;
    *listRecord = target;
    listRecord[1] = index;
    listRecord[2] = (float)x;
    listRecord[3] = (float)y;
    listRecord[4] = (float)z;
  }
  return;
}

/* _glProgramEnvParameter4fvARB_Comp @ 0x79de0 (120 bytes) */
int _glProgramEnvParameter4fvARB_Comp(glContext, target, index, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 index;
  undefined4 *params;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramEnvParameter4fvARB_ListExec_0011023c,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = index;
    listRecord[2] = *params;
    listRecord[3] = params[1];
    listRecord[4] = params[2];
    listRecord[5] = params[3];
  }
  return listRecord;
}

/* _glProgramEnvParameter4dARB_CompExec @ 0x79e58 (112 bytes) */
void _glProgramEnvParameter4dARB_CompExec(undefined4 glContext,undefined4 target,undefined4 index,double x,double y,double z,double w)
{
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glProgramEnvParameter4dARB_Comp)(glContext,target,index,x,y,z,w);
  ((void (*)())_glProgramEnvParameter4dARB_Exec)(glContext,target,index,x,y,z,w,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
             (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x8)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),
             (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
  return;
}

/* _glProgramEnvParameter4dvARB_CompExec @ 0x79ec8 (72 bytes) */
void _glProgramEnvParameter4dvARB_CompExec(glContext, target, index, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 index;
  undefined4 params;
{
  ((int (*)())_glProgramEnvParameter4dvARB_Comp)(glContext,target,index,params);
  ((void (*)())_glProgramEnvParameter4dvARB_Exec)(glContext,target,index,params);
  return;
}

/* _glProgramEnvParameter4fARB_CompExec @ 0x79f10 (112 bytes) */
void _glProgramEnvParameter4fARB_CompExec(undefined4 glContext,undefined4 target,undefined4 index,float x,float y,float z,float w)
{
  ((void (*)())_glProgramEnvParameter4fARB_Comp)(glContext,target,index,x,y,z,w);
  ((void (*)())_glProgramEnvParameter4fARB_Exec)(glContext,target,index,x,y,z,w);
  return;
}

/* _glProgramEnvParameter4fvARB_CompExec @ 0x79f80 (72 bytes) */
void _glProgramEnvParameter4fvARB_CompExec(glContext, target, index, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 index;
  undefined4 params;
{
  ((int (*)())_glProgramEnvParameter4fvARB_Comp)(glContext,target,index,params);
  _glProgramEnvParameter4fvARB_Exec(glContext,target,index,params);
  return;
}

/* _glProgramEnvParameter4fvARB_ListExec @ 0x79fc8 (52 bytes) */
int _glProgramEnvParameter4fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glProgramEnvParameter4fvARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return 0x18;
}

/* _glProgramLocalParameter4dARB_Exec @ 0x79ffc (344 bytes) */
void _glProgramLocalParameter4dARB_Exec(int glContext,uint target,uint index,double x,double y,double z,double w,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10)
{
  double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  byte dirtyBitIndex;
  byte dirtyBitIndex2;
  uint changeWord3WithFlag;
  uint alternateFragmentTarget;
  undefined4 glErrorCode;
  int glContextWord5424;
  int boundProgramThenLocalParamArray;
  int pipelineStageIndex;
  int paramEntry;
  int dirtyWord348Ptr;
  int dirtyWordPtr;
  int stageTableBase;
  
  if (target == 0x8620) {
    pipelineStageIndex = 0;
    if (index < 0x100) {
      changeWord3WithFlag = *(uint *)(glContext + 0x31c) | 0x400000;
markLocalParameterDirty:
      *(uint *)(glContext + 0x31c) = changeWord3WithFlag;
      if (*(int *)(glContext + 0x5434) == 0) {
        dirtyBitIndex = *(byte *)(index + *(int *)(glContext + 0x5420) + 0x58);
      }
      else {
        dirtyBitIndex = *(byte *)(index + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x8c);
      }
      dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      glContextWord5424 = *(int *)(glContext + 0x5424);
      *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
      dirtyBitIndex2 = *(byte *)(index + glContextWord5424 + 0x58);
      stageTableBase = pipelineStageIndex * 4 + glContext;
      dirtyWord348Ptr = (dirtyBitIndex2 >> 3 & 0x1c) + glContext;
      boundProgramThenLocalParamArray = *(int *)(stageTableBase + 0x5420);
      *(uint *)(dirtyWord348Ptr + 0x348) = *(uint *)(dirtyWord348Ptr + 0x348) | 1 << (dirtyBitIndex2 & 0x1f);
      boundProgramThenLocalParamArray = *(int *)(boundProgramThenLocalParamArray + 0x4e0);
      paramEntry = boundProgramThenLocalParamArray + index * 0x10;
      *(float *)(boundProgramThenLocalParamArray + index * 0x10) = (float)x;
      *(float *)(paramEntry + 0xc) = (float)w;
      *(float *)(paramEntry + 4) = (float)y;
      *(float *)(paramEntry + 8) = (float)z;
      _gleModifyPluginPipelineProgram(glContext,*(int *)(stageTableBase + 0x5420) + 0x10,2);
      return;
    }
  }
  else {
    if (target < 0x8621) {
      alternateFragmentTarget = 0x8200;
    }
    else {
      alternateFragmentTarget = 0x8804;
    }
    if (target != alternateFragmentTarget) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    pipelineStageIndex = 1;
    if (index < 0x80) {
      changeWord3WithFlag = *(uint *)(glContext + 0x31c) | 0x1000000;
      goto markLocalParameterDirty;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x501;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glProgramLocalParameter4dvARB_Exec @ 0x7a154 (360 bytes) */
void _glProgramLocalParameter4dvARB_Exec(glContext, target, index, params)
  int glContext;
  uint target;
  uint index;
  double *params;
{
  byte dirtyBitIndex;
  uint expectedTargetThenNewDirtyFlags31c;
  undefined4 glErrorCode;
  int otherProgramSlotRecord;
  int programKindIndex;
  int localParamArrayThenEntry;
  int dirtyBitWordPtr;
  int programKindSlot;
  int dirtyBitWordBase;
  
  if (target == 0x8620) {
    programKindIndex = 0;
    if (index < 0x100) {
      expectedTargetThenNewDirtyFlags31c = *(uint *)(glContext + 0x31c) | 0x400000;
markLocalParameterDirty:
      *(uint *)(glContext + 0x31c) = expectedTargetThenNewDirtyFlags31c;
      if (*(int *)(glContext + 0x5434) == 0) {
        dirtyBitIndex = *(byte *)(index + *(int *)(glContext + 0x5420) + 0x58);
      }
      else {
        dirtyBitIndex = *(byte *)(index + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x8c);
      }
      dirtyBitWordBase = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      otherProgramSlotRecord = *(int *)(glContext + 0x5424);
      programKindSlot = programKindIndex * 4 + glContext;
      *(uint *)(dirtyBitWordBase + 0x324) = *(uint *)(dirtyBitWordBase + 0x324) | 1 << (dirtyBitIndex & 0x1f);
      dirtyBitIndex = *(byte *)(index + otherProgramSlotRecord + 0x58);
      dirtyBitWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      *(uint *)(dirtyBitWordPtr + 0x348) = *(uint *)(dirtyBitWordPtr + 0x348) | 1 << (dirtyBitIndex & 0x1f);
      localParamArrayThenEntry = *(int *)(*(int *)(programKindSlot + 0x5420) + 0x4e0);
      *(float *)(localParamArrayThenEntry + index * 0x10) = (float)*params;
      localParamArrayThenEntry = localParamArrayThenEntry + index * 0x10;
      *(float *)(localParamArrayThenEntry + 4) = (float)params[1];
      *(float *)(localParamArrayThenEntry + 8) = (float)params[2];
      *(float *)(localParamArrayThenEntry + 0xc) = (float)params[3];
      _gleModifyPluginPipelineProgram(glContext,*(int *)(programKindSlot + 0x5420) + 0x10,2);
      return;
    }
  }
  else {
    if (target < 0x8621) {
      expectedTargetThenNewDirtyFlags31c = 0x8200;
    }
    else {
      expectedTargetThenNewDirtyFlags31c = 0x8804;
    }
    if (target != expectedTargetThenNewDirtyFlags31c) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    programKindIndex = 1;
    if (index < 0x80) {
      expectedTargetThenNewDirtyFlags31c = *(uint *)(glContext + 0x31c) | 0x1000000;
      goto markLocalParameterDirty;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x501;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glProgramLocalParameter4dARB_Comp @ 0x7a2bc (124 bytes) */
void _glProgramLocalParameter4dARB_Comp(undefined4 glContext,undefined4 target,undefined4 index,double x,double y,double z,double w)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramLocalParameter4fvARB_ListExec_00110238,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = index;
    listRecord[2] = (float)x;
    listRecord[3] = (float)y;
    listRecord[4] = (float)z;
    listRecord[5] = (float)w;
  }
  return;
}

/* _glProgramLocalParameter4dvARB_Comp @ 0x7a338 (136 bytes) */
int _glProgramLocalParameter4dvARB_Comp(glContext, target, index, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 index;
  double *params;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramLocalParameter4fvARB_ListExec_00110238,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = index;
    listRecord[2] = (float)*params;
    listRecord[3] = (float)params[1];
    listRecord[4] = (float)params[2];
    listRecord[5] = (float)params[3];
  }
  return listRecord;
}

/* _glProgramLocalParameter4fARB_Comp @ 0x7a3c0 (108 bytes) */
void _glProgramLocalParameter4fARB_Comp(undefined4 glContext,undefined4 target,undefined4 index,float x,float y,float z,float w)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramLocalParameter4fvARB_ListExec_00110238,0x18);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[5] = (float)w;
    *listRecord = target;
    listRecord[1] = index;
    listRecord[2] = (float)x;
    listRecord[3] = (float)y;
    listRecord[4] = (float)z;
  }
  return;
}

/* _glProgramLocalParameter4fvARB_Comp @ 0x7a42c (120 bytes) */
int _glProgramLocalParameter4fvARB_Comp(glContext, target, index, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 index;
  undefined4 *params;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramLocalParameter4fvARB_ListExec_00110238,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = index;
    listRecord[2] = *params;
    listRecord[3] = params[1];
    listRecord[4] = params[2];
    listRecord[5] = params[3];
  }
  return listRecord;
}

/* _glProgramLocalParameter4dARB_CompExec @ 0x7a4a4 (112 bytes) */
void _glProgramLocalParameter4dARB_CompExec(undefined4 glContext,undefined4 target,undefined4 index,double x,double y,double z,double w)
{
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glProgramLocalParameter4dARB_Comp)(glContext,target,index,x,y,z,w);
  ((void (*)())_glProgramLocalParameter4dARB_Exec)(glContext,target,index,x,y,z,w,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
             (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x8)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),
             (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
  return;
}

/* _glProgramLocalParameter4dvARB_CompExec @ 0x7a514 (72 bytes) */
void _glProgramLocalParameter4dvARB_CompExec(glContext, target, index, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 index;
  undefined4 params;
{
  ((int (*)())_glProgramLocalParameter4dvARB_Comp)(glContext,target,index,params);
  ((void (*)())_glProgramLocalParameter4dvARB_Exec)(glContext,target,index,params);
  return;
}

/* _glProgramLocalParameter4fARB_CompExec @ 0x7a55c (112 bytes) */
void _glProgramLocalParameter4fARB_CompExec(undefined4 glContext,undefined4 target,undefined4 index,float x,float y,float z,float w)
{
  ((void (*)())_glProgramLocalParameter4fARB_Comp)(glContext,target,index,x,y,z,w);
  ((void (*)())_glProgramLocalParameter4fARB_Exec)(glContext,target,index,x,y,z,w);
  return;
}

/* _glProgramLocalParameter4fvARB_CompExec @ 0x7a5cc (72 bytes) */
void _glProgramLocalParameter4fvARB_CompExec(glContext, target, index, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 index;
  undefined4 params;
{
  ((int (*)())_glProgramLocalParameter4fvARB_Comp)(glContext,target,index,params);
  _glProgramLocalParameter4fvARB_Exec(glContext,target,index,params);
  return;
}

/* _glProgramLocalParameter4fvARB_ListExec @ 0x7a614 (52 bytes) */
int _glProgramLocalParameter4fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glProgramLocalParameter4fvARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return 0x18;
}

/* _glProgramStringARB_ListExec @ 0x7a648 (68 bytes) */
int _glProgramStringARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glProgramStringARB_Exec(glContext,*listRecord,listRecord[1],listRecord[2],listRecord + 3);
  return listRecord[2] + 0xc;
}

/* _glProgramStringARB_Comp @ 0x7a68c (164 bytes) */
int _glProgramStringARB_Comp(glContext, target, format, len, string)
  undefined4 glContext;
  undefined4 target;
  undefined4 format;
  int len;
  undefined4 string;
{
  uint paddedLength;
  int remaining;
  undefined1 *dstCursor;
  undefined4 *listRecord;
  undefined4 copyResult;
  
  paddedLength = len + 3U & 0xfffffffc;
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glProgramStringARB_ListExec_00110234,paddedLength + 0xc);
  copyResult = 0;
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = format;
    listRecord[2] = paddedLength;
    copyResult = _memcpy(listRecord + 3,string,len);
    if (len <= (int)paddedLength) {
      remaining = (paddedLength + 1) - len;
      dstCursor = (undefined1 *)((int)listRecord + len + 0xc);
      do {
        *dstCursor = 0x20;
        dstCursor = dstCursor + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
    }
  }
  return copyResult;
}

/* _glProgramStringARB_CompExec @ 0x7a730 (80 bytes) */
void _glProgramStringARB_CompExec(glContext, target, format, len, string)
  undefined4 glContext;
  undefined4 target;
  undefined4 format;
  undefined4 len;
  undefined4 string;
{
  ((int (*)())_glProgramStringARB_Comp)(glContext,target,format,len,string);
  _glProgramStringARB_Exec(glContext,target,format,len,string);
  return;
}

/* _glGetProgramStringARB_Exec @ 0x7a780 (196 bytes) */
void _glGetProgramStringARB_Exec(glContext, target, pname, string)
  int glContext;
  uint target;
  int pname;
  int string;
{
  undefined4 glErrorCode;
  uint acceptedFragmentTarget;
  int programSlot;
  int remaining;
  int programThenSourceText;
  int charIndex;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (pname == 0x8628) {
      if (target == 0x8620) {
        programSlot = 0;
copyProgramSourceString:
        charIndex = 0;
        programThenSourceText = *(int *)(programSlot * 4 + glContext + 0x5420);
        remaining = *(int *)(programThenSourceText + 0x18);
        programThenSourceText = *(int *)(programThenSourceText + 0x14);
        if (remaining != 0) {
          do {
            *(undefined1 *)(string + charIndex) = *(undefined1 *)(programThenSourceText + charIndex);
            charIndex = charIndex + 1;
            remaining = remaining + -1;
          } while (remaining != 0);
          return;
        }
        return;
      }
      if (target < 0x8621) {
        acceptedFragmentTarget = 0x8200;
      }
      else {
        acceptedFragmentTarget = 0x8804;
      }
      if (target == acceptedFragmentTarget) {
        programSlot = 1;
        goto copyProgramSourceString;
      }
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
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

/* _glGetProgramEnvParameterdvARB_Exec @ 0x7a844 (212 bytes) */
void _glGetProgramEnvParameterdvARB_Exec(glContext, target, index, params)
  int glContext;
  uint target;
  uint index;
  double *params;
{
  bool indexOutOfRange;
  undefined4 glErrorCode;
  uint expectedTarget;
  int targetSlotThenEnvParams;
  int envParam;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8620) {
      indexOutOfRange = 0xff < index;
      targetSlotThenEnvParams = 0;
    }
    else {
      if (target < 0x8621) {
        expectedTarget = 0x8200;
      }
      else {
        expectedTarget = 0x8804;
      }
      if (target != expectedTarget) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlErrorAndReturn;
      }
      indexOutOfRange = 0x7f < index;
      targetSlotThenEnvParams = 1;
    }
    if (!indexOutOfRange) {
      targetSlotThenEnvParams = *(int *)(targetSlotThenEnvParams * 8 + glContext + 0x4668);
      envParam = targetSlotThenEnvParams + index * 0x10;
      *params = (double)*(float *)(targetSlotThenEnvParams + index * 0x10);
      params[1] = (double)*(float *)(envParam + 4);
      params[2] = (double)*(float *)(envParam + 8);
      params[3] = (double)*(float *)(envParam + 0xc);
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
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetProgramEnvParameterfvARB_Exec @ 0x7a918 (212 bytes) */
void _glGetProgramEnvParameterfvARB_Exec(glContext, target, index, params)
  int glContext;
  uint target;
  uint index;
  undefined4 *params;
{
  bool indexOutOfRange;
  undefined4 glErrorCode;
  uint acceptedFragmentTarget;
  int targetSlotThenEnvParamArray;
  int envParamAddress;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8620) {
      indexOutOfRange = 0xff < index;
      targetSlotThenEnvParamArray = 0;
    }
    else {
      if (target < 0x8621) {
        acceptedFragmentTarget = 0x8200;
      }
      else {
        acceptedFragmentTarget = 0x8804;
      }
      if (target != acceptedFragmentTarget) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlErrorAndReturn;
      }
      indexOutOfRange = 0x7f < index;
      targetSlotThenEnvParamArray = 1;
    }
    if (!indexOutOfRange) {
      targetSlotThenEnvParamArray = *(int *)(targetSlotThenEnvParamArray * 8 + glContext + 0x4668);
      envParamAddress = targetSlotThenEnvParamArray + index * 0x10;
      *params = *(undefined4 *)(targetSlotThenEnvParamArray + index * 0x10);
      params[1] = *(undefined4 *)(envParamAddress + 4);
      params[2] = *(undefined4 *)(envParamAddress + 8);
      params[3] = *(undefined4 *)(envParamAddress + 0xc);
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
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetProgramLocalParameterdvARB_Exec @ 0x7a9ec (216 bytes) */
void _glGetProgramLocalParameterdvARB_Exec(glContext, target, index, params)
  int glContext;
  uint target;
  uint index;
  double *params;
{
  bool indexOutOfRange;
  undefined4 glErrorCode;
  uint expectedTarget;
  int programSlotThenLocalParamBase;
  int localParamAddress;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8620) {
      indexOutOfRange = 0xff < index;
      programSlotThenLocalParamBase = 0;
    }
    else {
      if (target < 0x8621) {
        expectedTarget = 0x8200;
      }
      else {
        expectedTarget = 0x8804;
      }
      if (target != expectedTarget) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlErrorAndReturn;
      }
      indexOutOfRange = 0x7f < index;
      programSlotThenLocalParamBase = 1;
    }
    if (!indexOutOfRange) {
      programSlotThenLocalParamBase = *(int *)(*(int *)(programSlotThenLocalParamBase * 4 + glContext + 0x5420) + 0x4e0);
      localParamAddress = programSlotThenLocalParamBase + index * 0x10;
      *params = (double)*(float *)(programSlotThenLocalParamBase + index * 0x10);
      params[1] = (double)*(float *)(localParamAddress + 4);
      params[2] = (double)*(float *)(localParamAddress + 8);
      params[3] = (double)*(float *)(localParamAddress + 0xc);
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
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetProgramLocalParameterfvARB_Exec @ 0x7aac4 (216 bytes) */
void _glGetProgramLocalParameterfvARB_Exec(glContext, target, index, params)
  int glContext;
  uint target;
  uint index;
  undefined4 *params;
{
  bool indexOutOfRange;
  undefined4 glErrorCode;
  uint expectedTarget;
  int targetSlotThenLocalParams;
  int localParam;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8620) {
      indexOutOfRange = 0xff < index;
      targetSlotThenLocalParams = 0;
    }
    else {
      if (target < 0x8621) {
        expectedTarget = 0x8200;
      }
      else {
        expectedTarget = 0x8804;
      }
      if (target != expectedTarget) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlErrorAndReturn;
      }
      indexOutOfRange = 0x7f < index;
      targetSlotThenLocalParams = 1;
    }
    if (!indexOutOfRange) {
      targetSlotThenLocalParams = *(int *)(*(int *)(targetSlotThenLocalParams * 4 + glContext + 0x5420) + 0x4e0);
      localParam = targetSlotThenLocalParams + index * 0x10;
      *params = *(undefined4 *)(targetSlotThenLocalParams + index * 0x10);
      params[1] = *(undefined4 *)(localParam + 4);
      params[2] = *(undefined4 *)(localParam + 8);
      params[3] = *(undefined4 *)(localParam + 0xc);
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
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glPixelMapfv_ListExec @ 0x7ab9c (68 bytes) */
int _glPixelMapfv_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glPixelMapfv_Exec)(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 4 + 8;
}

/* _glPixelMapfv_Comp @ 0x7abe0 (236 bytes) */
int _glPixelMapfv_Comp(glContext, map, mapsize, values)
  int glContext;
  undefined4 map;
  int mapsize;
  uint values;
{
  undefined4 *listRecordThenValuesDestination;
  int valuesByteCount;
  int pixelUnpackBuffer;
  int valueIndex;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  if (pixelUnpackBuffer == 0) {
    valuesByteCount = mapsize << 2;
  }
  else {
    valuesByteCount = mapsize * 4;
    if ((*(int *)(pixelUnpackBuffer + 0x38) < (int)(valuesByteCount + values)) || ((values & 3) != 0)) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return (undefined4 *)glContext;
      }
      *(undefined4 *)(glContext + 0x7574) = 0x502;
      return (undefined4 *)glContext;
    }
    if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
      _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
    }
    values = values + *(int *)(pixelUnpackBuffer + 0x30);
  }
  listRecordThenValuesDestination = (undefined4 *)_gleAddListItem(glContext,PTR__glPixelMapfv_ListExec_0011024c,valuesByteCount + 8);
  if (listRecordThenValuesDestination != (undefined4 *)0x0) {
    valueIndex = 0;
    *listRecordThenValuesDestination = map;
    listRecordThenValuesDestination[1] = mapsize;
    listRecordThenValuesDestination = listRecordThenValuesDestination + 2;
    if (0 < mapsize) {
      do {
        listRecordThenValuesDestination[valueIndex] = *(undefined4 *)(values + valueIndex * 4);
        mapsize = mapsize + -1;
        valueIndex = valueIndex + 1;
      } while (mapsize != 0);
    }
  }
  return listRecordThenValuesDestination;
}

/* _glPixelMapfv_Exec @ 0x7accc (1760 bytes) */
void _glPixelMapfv_Exec(glContext, map, mapsize, values)
  int glContext;
  undefined4 map;
  uint mapsize;
  uint values;
{
  int byteOffset;
  float floatZero;
  float floatOne;
  undefined4 glErrorCode;
  float mapValue;
  uint mapsizeMinusOne;
  int pixelUnpackBuffer;
  int loopIndex;
  int mapStorage;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  mapsizeMinusOne = mapsize - 1;
  if (mapsizeMinusOne < 0x100) {
    pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
    if (pixelUnpackBuffer != 0) {
      if ((*(int *)(pixelUnpackBuffer + 0x38) < (int)(mapsize * 4 + values)) || ((values & 3) != 0))
      goto errorInvalidOperation;
      if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
        _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
      }
      values = values + *(int *)(pixelUnpackBuffer + 0x30);
    }
    switch(map) {
    case 0xc70:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3248) != PTR__gle_default_pix_map_i_00112044) {
        _free(*(undefined **)(glContext + 0x3248));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3248) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3270) = mapsize;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(int *)(byteOffset + *(int *)(glContext + 0x3248)) = (int)*(float *)(byteOffset + values);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc71:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x326c) != PTR__gle_default_pix_map_i_00112044) {
        _free(*(undefined **)(glContext + 0x326c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x326c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3274) = mapsize;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(int *)(byteOffset + *(int *)(glContext + 0x326c)) = (int)*(float *)(byteOffset + values);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc72:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x324c) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x324c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x324c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3278) = mapsize;
        floatOne = FLOAT_00108e54;
        floatZero = FLOAT_00108e50;
        if (0 < (int)mapsize) {
          do {
            mapValue = *(float *)(values + loopIndex * 4);
            if (mapValue < floatZero) {
              mapValue = 0.0;
            }
            else if (floatOne < mapValue) {
              mapValue = 1.0;
            }
            *(float *)(loopIndex * 4 + *(int *)(glContext + 0x324c)) = mapValue;
            loopIndex = loopIndex + 1;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc73:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3250) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3250));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3250) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x327c) = mapsize;
        floatOne = FLOAT_00108e54;
        floatZero = FLOAT_00108e50;
        if (0 < (int)mapsize) {
          do {
            mapValue = *(float *)(values + loopIndex * 4);
            if (mapValue < floatZero) {
              mapValue = 0.0;
            }
            else if (floatOne < mapValue) {
              mapValue = 1.0;
            }
            *(float *)(loopIndex * 4 + *(int *)(glContext + 0x3250)) = mapValue;
            loopIndex = loopIndex + 1;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc74:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3254) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3254));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3254) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3280) = mapsize;
        floatOne = FLOAT_00108e54;
        floatZero = FLOAT_00108e50;
        if (0 < (int)mapsize) {
          do {
            mapValue = *(float *)(values + loopIndex * 4);
            if (mapValue < floatZero) {
              mapValue = 0.0;
            }
            else if (floatOne < mapValue) {
              mapValue = 1.0;
            }
            *(float *)(loopIndex * 4 + *(int *)(glContext + 0x3254)) = mapValue;
            loopIndex = loopIndex + 1;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc75:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3258) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3258));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3258) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3284) = mapsize;
        floatOne = FLOAT_00108e54;
        floatZero = FLOAT_00108e50;
        if (0 < (int)mapsize) {
          do {
            mapValue = *(float *)(values + loopIndex * 4);
            if (mapValue < floatZero) {
              mapValue = 0.0;
            }
            else if (floatOne < mapValue) {
              mapValue = 1.0;
            }
            *(float *)(loopIndex * 4 + *(int *)(glContext + 0x3258)) = mapValue;
            loopIndex = loopIndex + 1;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc76:
      if (*(undefined **)(glContext + 0x325c) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x325c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x325c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3288) = mapsize;
        floatOne = FLOAT_00108e54;
        floatZero = FLOAT_00108e50;
        if (0 < (int)mapsize) {
          do {
            mapValue = *(float *)(values + loopIndex * 4);
            if (mapValue < floatZero) {
              mapValue = 0.0;
            }
            else if (floatOne < mapValue) {
              mapValue = 1.0;
            }
            *(float *)(loopIndex * 4 + *(int *)(glContext + 0x325c)) = mapValue;
            loopIndex = loopIndex + 1;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc77:
      if (*(undefined **)(glContext + 0x3260) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3260));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3260) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x328c) = mapsize;
        floatOne = FLOAT_00108e54;
        floatZero = FLOAT_00108e50;
        if (0 < (int)mapsize) {
          do {
            mapValue = *(float *)(values + loopIndex * 4);
            if (mapValue < floatZero) {
              mapValue = 0.0;
            }
            else if (floatOne < mapValue) {
              mapValue = 1.0;
            }
            *(float *)(loopIndex * 4 + *(int *)(glContext + 0x3260)) = mapValue;
            loopIndex = loopIndex + 1;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc78:
      if (*(undefined **)(glContext + 0x3264) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3264));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3264) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3290) = mapsize;
        floatOne = FLOAT_00108e54;
        floatZero = FLOAT_00108e50;
        if (0 < (int)mapsize) {
          do {
            mapValue = *(float *)(values + loopIndex * 4);
            if (mapValue < floatZero) {
              mapValue = 0.0;
            }
            else if (floatOne < mapValue) {
              mapValue = 1.0;
            }
            *(float *)(loopIndex * 4 + *(int *)(glContext + 0x3264)) = mapValue;
            loopIndex = loopIndex + 1;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc79:
      if (*(undefined **)(glContext + 0x3268) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3268));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3268) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3294) = mapsize;
        floatOne = FLOAT_00108e54;
        floatZero = FLOAT_00108e50;
        if (0 < (int)mapsize) {
          do {
            mapValue = *(float *)(values + loopIndex * 4);
            if (mapValue < floatZero) {
              mapValue = 0.0;
            }
            else if (floatOne < mapValue) {
              mapValue = 1.0;
            }
            *(float *)(loopIndex * 4 + *(int *)(glContext + 0x3268)) = mapValue;
            loopIndex = loopIndex + 1;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    default:
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x500;
      }
markPixelMapDirty:
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
      return;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x505;
  }
  else {
errorInvalidValueMapSize:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glPixelMapfv_CompExec @ 0x7b3d4 (72 bytes) */
void _glPixelMapfv_CompExec(glContext, map, mapsize, values)
  undefined4 glContext;
  undefined4 map;
  undefined4 mapsize;
  undefined4 values;
{
  ((int (*)())_glPixelMapfv_Comp)(glContext,map,mapsize,values);
  ((void (*)())_glPixelMapfv_Exec)(glContext,map,mapsize,values);
  return;
}

/* _glPixelMapuiv_ListExec @ 0x7b41c (68 bytes) */
int _glPixelMapuiv_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glPixelMapuiv_Exec)(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 4 + 8;
}

/* _glPixelMapuiv_Comp @ 0x7b460 (236 bytes) */
int _glPixelMapuiv_Comp(glContext, map, mapsize, values)
  int glContext;
  undefined4 map;
  int mapsize;
  uint values;
{
  undefined4 *listRecordThenDstCursor;
  int valueBytes;
  int pixelUnpackBufferThenLoopIndex;
  
  pixelUnpackBufferThenLoopIndex = *(int *)(glContext + 0x4a6c);
  if (pixelUnpackBufferThenLoopIndex == 0) {
    valueBytes = mapsize << 2;
  }
  else {
    valueBytes = mapsize * 4;
    if ((*(int *)(pixelUnpackBufferThenLoopIndex + 0x38) < (int)(valueBytes + values)) || ((values & 3) != 0)) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return (undefined4 *)glContext;
      }
      *(undefined4 *)(glContext + 0x7574) = 0x502;
      return (undefined4 *)glContext;
    }
    if (*(int *)(pixelUnpackBufferThenLoopIndex + 0x40) != 0) {
      _gleSynchronizePluginBuffer(glContext,pixelUnpackBufferThenLoopIndex + 0x10);
    }
    values = values + *(int *)(pixelUnpackBufferThenLoopIndex + 0x30);
  }
  listRecordThenDstCursor = (undefined4 *)_gleAddListItem(glContext,PTR__glPixelMapuiv_ListExec_00110248,valueBytes + 8);
  if (listRecordThenDstCursor != (undefined4 *)0x0) {
    pixelUnpackBufferThenLoopIndex = 0;
    *listRecordThenDstCursor = map;
    listRecordThenDstCursor[1] = mapsize;
    listRecordThenDstCursor = listRecordThenDstCursor + 2;
    if (0 < mapsize) {
      do {
        listRecordThenDstCursor[pixelUnpackBufferThenLoopIndex] = *(undefined4 *)(values + pixelUnpackBufferThenLoopIndex * 4);
        mapsize = mapsize + -1;
        pixelUnpackBufferThenLoopIndex = pixelUnpackBufferThenLoopIndex + 1;
      } while (mapsize != 0);
    }
  }
  return listRecordThenDstCursor;
}

/* _glPixelMapuiv_Exec @ 0x7b54c (1640 bytes) */
void _glPixelMapuiv_Exec(glContext, map, mapsize, values)
  int glContext;
  undefined4 map;
  uint mapsize;
  uint values;
{
  int byteOffset;
  double intToDoubleBias;
  double channelScale;
  undefined4 glErrorCode;
  uint mapsizeMinusOne;
  int pixelUnpackBuffer;
  int loopIndex;
  int mapStorage;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  mapsizeMinusOne = mapsize - 1;
  if (mapsizeMinusOne < 0x100) {
    pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
    if (pixelUnpackBuffer != 0) {
      if ((*(int *)(pixelUnpackBuffer + 0x38) < (int)(mapsize * 4 + values)) || ((values & 3) != 0))
      goto errorInvalidOperation;
      if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
        _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
      }
      values = values + *(int *)(pixelUnpackBuffer + 0x30);
    }
    switch(map) {
    case 0xc70:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3248) != PTR__gle_default_pix_map_i_00112044) {
        _free(*(undefined **)(glContext + 0x3248));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3248) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3270) = mapsize;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(undefined4 *)(byteOffset + *(int *)(glContext + 0x3248)) = *(undefined4 *)(byteOffset + values);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc71:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x326c) != PTR__gle_default_pix_map_i_00112044) {
        _free(*(undefined **)(glContext + 0x326c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x326c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3274) = mapsize;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(undefined4 *)(byteOffset + *(int *)(glContext + 0x326c)) = *(undefined4 *)(byteOffset + values);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc72:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x324c) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x324c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x324c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3278) = mapsize;
        channelScale = DOUBLE_00108da0;
        intToDoubleBias = DOUBLE_00108d70;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x324c)) =
                 (float)((double)(float)((double)CONCAT44(0x43300000,
                                                          *(undefined4 *)(byteOffset + values)) - intToDoubleBias)
                        * channelScale);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc73:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3250) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3250));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3250) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x327c) = mapsize;
        channelScale = DOUBLE_00108da0;
        intToDoubleBias = DOUBLE_00108d70;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3250)) =
                 (float)((double)(float)((double)CONCAT44(0x43300000,
                                                          *(undefined4 *)(byteOffset + values)) - intToDoubleBias)
                        * channelScale);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc74:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3254) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3254));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3254) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3280) = mapsize;
        channelScale = DOUBLE_00108da0;
        intToDoubleBias = DOUBLE_00108d70;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3254)) =
                 (float)((double)(float)((double)CONCAT44(0x43300000,
                                                          *(undefined4 *)(byteOffset + values)) - intToDoubleBias)
                        * channelScale);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc75:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3258) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3258));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3258) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3284) = mapsize;
        channelScale = DOUBLE_00108da0;
        intToDoubleBias = DOUBLE_00108d70;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3258)) =
                 (float)((double)(float)((double)CONCAT44(0x43300000,
                                                          *(undefined4 *)(byteOffset + values)) - intToDoubleBias)
                        * channelScale);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc76:
      if (*(undefined **)(glContext + 0x325c) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x325c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x325c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3288) = mapsize;
        channelScale = DOUBLE_00108da0;
        intToDoubleBias = DOUBLE_00108d70;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x325c)) =
                 (float)((double)(float)((double)CONCAT44(0x43300000,
                                                          *(undefined4 *)(byteOffset + values)) - intToDoubleBias)
                        * channelScale);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc77:
      if (*(undefined **)(glContext + 0x3260) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3260));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3260) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x328c) = mapsize;
        channelScale = DOUBLE_00108da0;
        intToDoubleBias = DOUBLE_00108d70;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3260)) =
                 (float)((double)(float)((double)CONCAT44(0x43300000,
                                                          *(undefined4 *)(byteOffset + values)) - intToDoubleBias)
                        * channelScale);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc78:
      if (*(undefined **)(glContext + 0x3264) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3264));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3264) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3290) = mapsize;
        channelScale = DOUBLE_00108da0;
        intToDoubleBias = DOUBLE_00108d70;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3264)) =
                 (float)((double)(float)((double)CONCAT44(0x43300000,
                                                          *(undefined4 *)(byteOffset + values)) - intToDoubleBias)
                        * channelScale);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc79:
      if (*(undefined **)(glContext + 0x3268) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3268));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3268) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3294) = mapsize;
        channelScale = DOUBLE_00108da0;
        intToDoubleBias = DOUBLE_00108d70;
        if (0 < (int)mapsize) {
          do {
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3268)) =
                 (float)((double)(float)((double)CONCAT44(0x43300000,
                                                          *(undefined4 *)(byteOffset + values)) - intToDoubleBias)
                        * channelScale);
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    default:
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x500;
      }
markPixelMapDirty:
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
      return;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x505;
  }
  else {
errorInvalidValueMapSize:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glPixelMapuiv_CompExec @ 0x7bbdc (72 bytes) */
void _glPixelMapuiv_CompExec(glContext, map, mapsize, values)
  undefined4 glContext;
  undefined4 map;
  undefined4 mapsize;
  undefined4 values;
{
  ((int (*)())_glPixelMapuiv_Comp)(glContext,map,mapsize,values);
  ((void (*)())_glPixelMapuiv_Exec)(glContext,map,mapsize,values);
  return;
}

/* _glPixelMapusv_ListExec @ 0x7bc24 (76 bytes) */
int _glPixelMapusv_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glPixelMapusv_Exec)(glContext,*listRecord,listRecord[1],listRecord + 2);
  return (listRecord[1] + (listRecord[1] & 1)) * 2 + 8;
}

/* _glPixelMapusv_Comp @ 0x7bc70 (240 bytes) */
int _glPixelMapusv_Comp(glContext, map, mapsize, values)
  int glContext;
  undefined4 map;
  uint mapsize;
  uint values;
{
  int byteOffset;
  undefined4 *listRecordThenValuesDestination;
  int pixelUnpackBuffer;
  int valueIndex;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  if (pixelUnpackBuffer != 0) {
    if ((*(int *)(pixelUnpackBuffer + 0x38) < (int)(mapsize * 2 + values)) || ((values & 1) != 0)) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return (undefined4 *)glContext;
      }
      *(undefined4 *)(glContext + 0x7574) = 0x502;
      return (undefined4 *)glContext;
    }
    if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
      _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
    }
    values = values + *(int *)(pixelUnpackBuffer + 0x30);
  }
  listRecordThenValuesDestination = (undefined4 *)
           _gleAddListItem(glContext,PTR__glPixelMapusv_ListExec_00110244,
                           (mapsize + (mapsize & 1)) * 2 + 8);
  if (listRecordThenValuesDestination != (undefined4 *)0x0) {
    valueIndex = 0;
    *listRecordThenValuesDestination = map;
    listRecordThenValuesDestination[1] = mapsize;
    listRecordThenValuesDestination = listRecordThenValuesDestination + 2;
    if (0 < (int)mapsize) {
      do {
        byteOffset = valueIndex * 2;
        valueIndex = valueIndex + 1;
        *(undefined2 *)((int)listRecordThenValuesDestination + byteOffset) = *(undefined2 *)(values + byteOffset);
        mapsize = mapsize - 1;
      } while (mapsize != 0);
    }
  }
  return listRecordThenValuesDestination;
}

/* _glPixelMapusv_Exec @ 0x7bd60 (1688 bytes) */
void _glPixelMapusv_Exec(glContext, map, mapsize, values)
  int glContext;
  undefined4 map;
  uint mapsize;
  ushort *values;
{
  ushort mapValue;
  int byteOffset;
  float channelScale;
  undefined4 glErrorCode;
  uint mapsizeMinusOne;
  int pixelUnpackBuffer;
  int loopIndex;
  int mapStorage;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  mapsizeMinusOne = mapsize - 1;
  if (mapsizeMinusOne < 0x100) {
    pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
    if (pixelUnpackBuffer != 0) {
      if ((*(int *)(pixelUnpackBuffer + 0x38) < (int)(values + mapsize)) || (((uint)values & 1) != 0))
      goto errorInvalidOperation;
      if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
        _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
      }
      values = (ushort *)((int)values + *(int *)(pixelUnpackBuffer + 0x30));
    }
    switch(map) {
    case 0xc70:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3248) != PTR__gle_default_pix_map_i_00112044) {
        _free(*(undefined **)(glContext + 0x3248));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3248) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3270) = mapsize;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            byteOffset = loopIndex * 4;
            values = values + 1;
            loopIndex = loopIndex + 1;
            *(uint *)(byteOffset + *(int *)(glContext + 0x3248)) = (uint)mapValue;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc71:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x326c) != PTR__gle_default_pix_map_i_00112044) {
        _free(*(undefined **)(glContext + 0x326c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x326c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3274) = mapsize;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            byteOffset = loopIndex * 4;
            values = values + 1;
            loopIndex = loopIndex + 1;
            *(uint *)(byteOffset + *(int *)(glContext + 0x326c)) = (uint)mapValue;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc72:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x324c) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x324c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x324c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3278) = mapsize;
        channelScale = FLOAT_00108e74;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            values = values + 1;
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x324c)) =
                 (GH_U2F((unsigned int)((mapValue | 0x4b000000))) - 8388608.0) * channelScale;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc73:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3250) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3250));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3250) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x327c) = mapsize;
        channelScale = FLOAT_00108e74;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            values = values + 1;
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3250)) =
                 (GH_U2F((unsigned int)((mapValue | 0x4b000000))) - 8388608.0) * channelScale;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc74:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3254) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3254));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3254) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3280) = mapsize;
        channelScale = FLOAT_00108e74;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            values = values + 1;
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3254)) =
                 (GH_U2F((unsigned int)((mapValue | 0x4b000000))) - 8388608.0) * channelScale;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc75:
      if ((mapsize & mapsizeMinusOne) != 0) goto errorInvalidValueMapSize;
      if (*(undefined **)(glContext + 0x3258) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3258));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3258) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3284) = mapsize;
        channelScale = FLOAT_00108e74;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            values = values + 1;
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3258)) =
                 (GH_U2F((unsigned int)((mapValue | 0x4b000000))) - 8388608.0) * channelScale;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc76:
      if (*(undefined **)(glContext + 0x325c) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x325c));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x325c) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3288) = mapsize;
        channelScale = FLOAT_00108e74;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            values = values + 1;
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x325c)) =
                 (GH_U2F((unsigned int)((mapValue | 0x4b000000))) - 8388608.0) * channelScale;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc77:
      if (*(undefined **)(glContext + 0x3260) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3260));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3260) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x328c) = mapsize;
        channelScale = FLOAT_00108e74;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            values = values + 1;
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3260)) =
                 (GH_U2F((unsigned int)((mapValue | 0x4b000000))) - 8388608.0) * channelScale;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc78:
      if (*(undefined **)(glContext + 0x3264) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3264));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3264) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3290) = mapsize;
        channelScale = FLOAT_00108e74;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            values = values + 1;
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3264)) =
                 (GH_U2F((unsigned int)((mapValue | 0x4b000000))) - 8388608.0) * channelScale;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    case 0xc79:
      if (*(undefined **)(glContext + 0x3268) != PTR__gle_default_pix_map_f_00112040) {
        _free(*(undefined **)(glContext + 0x3268));
      }
      mapStorage = _malloc(mapsize << 2);
      *(int *)(glContext + 0x3268) = mapStorage;
      if (mapStorage != 0) {
        loopIndex = 0;
        *(uint *)(glContext + 0x3294) = mapsize;
        channelScale = FLOAT_00108e74;
        if (0 < (int)mapsize) {
          do {
            mapValue = *values;
            values = values + 1;
            byteOffset = loopIndex * 4;
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset + *(int *)(glContext + 0x3268)) =
                 (GH_U2F((unsigned int)((mapValue | 0x4b000000))) - 8388608.0) * channelScale;
            mapsize = mapsize - 1;
          } while (mapsize != 0);
        }
        goto markPixelMapDirty;
      }
      break;
    default:
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x500;
      }
markPixelMapDirty:
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
      return;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x505;
  }
  else {
errorInvalidValueMapSize:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glPixelMapusv_CompExec @ 0x7c420 (72 bytes) */
void _glPixelMapusv_CompExec(glContext, map, mapsize, values)
  undefined4 glContext;
  undefined4 map;
  undefined4 mapsize;
  undefined4 values;
{
  ((int (*)())_glPixelMapusv_Comp)(glContext,map,mapsize,values);
  ((void (*)())_glPixelMapusv_Exec)(glContext,map,mapsize,values);
  return;
}

/* _glGetPixelMapfv_Exec @ 0x7c468 (932 bytes) */
void _glGetPixelMapfv_Exec(glContext, map, values)
  int glContext;
  undefined4 map;
  uint values;
{
  double intToDoubleBias;
  int mapSize;
  int byteOffset;
  undefined4 glErrorCode;
  int pixelPackBuffer;
  int loopIndex;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    pixelPackBuffer = *(int *)(glContext + 0x4a68);
    if (pixelPackBuffer != 0) {
      switch(map) {
      case 0xc70:
        mapSize = *(int *)(glContext + 0x3270);
        break;
      case 0xc71:
        mapSize = *(int *)(glContext + 0x3274);
        break;
      case 0xc72:
        mapSize = *(int *)(glContext + 0x3278);
        break;
      case 0xc73:
        mapSize = *(int *)(glContext + 0x327c);
        break;
      case 0xc74:
        mapSize = *(int *)(glContext + 0x3280);
        break;
      case 0xc75:
        mapSize = *(int *)(glContext + 0x3284);
        break;
      case 0xc76:
        mapSize = *(int *)(glContext + 0x3288);
        break;
      case 0xc77:
        mapSize = *(int *)(glContext + 0x328c);
        break;
      case 0xc78:
        mapSize = *(int *)(glContext + 0x3290);
        break;
      case 0xc79:
        mapSize = *(int *)(glContext + 0x3294);
        break;
      default:
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlError;
      }
      if ((*(int *)(pixelPackBuffer + 0x38) < (int)(mapSize * 4 + values)) || ((values & 3) != 0))
      goto errorInvalidOperation;
      if (*(int *)(pixelPackBuffer + 0x40) != 0) {
        _gleSynchronizePluginBuffer(glContext,pixelPackBuffer + 0x10);
      }
      values = values + *(int *)(pixelPackBuffer + 0x30);
    }
    intToDoubleBias = DOUBLE_00108d58;
    switch(map) {
    case 0xc70:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3270)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(float *)(byteOffset + values) =
               (float)((double)CONCAT44(0x43300000,
                                        *(uint *)(byteOffset + *(int *)(glContext + 0x3248)) ^ 0x80000000)
                      - intToDoubleBias);
        } while (loopIndex < *(int *)(glContext + 0x3270));
      }
      break;
    case 0xc71:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3274)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(float *)(byteOffset + values) =
               (float)((double)CONCAT44(0x43300000,
                                        *(uint *)(byteOffset + *(int *)(glContext + 0x326c)) ^ 0x80000000)
                      - intToDoubleBias);
        } while (loopIndex < *(int *)(glContext + 0x3274));
      }
      break;
    case 0xc72:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3278)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + values) = *(undefined4 *)(byteOffset + *(int *)(glContext + 0x324c));
        } while (loopIndex < *(int *)(glContext + 0x3278));
      }
      break;
    case 0xc73:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x327c)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + values) = *(undefined4 *)(byteOffset + *(int *)(glContext + 0x3250));
        } while (loopIndex < *(int *)(glContext + 0x327c));
      }
      break;
    case 0xc74:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3280)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + values) = *(undefined4 *)(byteOffset + *(int *)(glContext + 0x3254));
        } while (loopIndex < *(int *)(glContext + 0x3280));
      }
      break;
    case 0xc75:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3284)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + values) = *(undefined4 *)(byteOffset + *(int *)(glContext + 0x3258));
        } while (loopIndex < *(int *)(glContext + 0x3284));
      }
      break;
    case 0xc76:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3288)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + values) = *(undefined4 *)(byteOffset + *(int *)(glContext + 0x325c));
        } while (loopIndex < *(int *)(glContext + 0x3288));
      }
      break;
    case 0xc77:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x328c)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + values) = *(undefined4 *)(byteOffset + *(int *)(glContext + 0x3260));
        } while (loopIndex < *(int *)(glContext + 0x328c));
      }
      break;
    case 0xc78:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3290)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + values) = *(undefined4 *)(byteOffset + *(int *)(glContext + 0x3264));
        } while (loopIndex < *(int *)(glContext + 0x3290));
      }
      break;
    case 0xc79:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3294)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + values) = *(undefined4 *)(byteOffset + *(int *)(glContext + 0x3268));
        } while (loopIndex < *(int *)(glContext + 0x3294));
      }
    }
  }
  else {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) == 0) {
      glErrorCode = 0x502;
storeGlError:
      *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    }
  }
  return;
}

/* _glGetPixelMapuiv_Exec @ 0x7c85c (1436 bytes) */
void _glGetPixelMapuiv_Exec(glContext, map, values)
  int glContext;
  undefined4 map;
  uint values;
{
  double twoPow31;
  double uint32MaxAsDouble;
  int mapSizeThenByteOffset;
  undefined4 glErrorCode;
  uint uintValue;
  int pixelPackBufferThenLoopIndex;
  double scaledValue;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    pixelPackBufferThenLoopIndex = *(int *)(glContext + 0x4a68);
    if (pixelPackBufferThenLoopIndex != 0) {
      switch(map) {
      case 0xc70:
        mapSizeThenByteOffset = *(int *)(glContext + 0x3270);
        break;
      case 0xc71:
        mapSizeThenByteOffset = *(int *)(glContext + 0x3274);
        break;
      case 0xc72:
        mapSizeThenByteOffset = *(int *)(glContext + 0x3278);
        break;
      case 0xc73:
        mapSizeThenByteOffset = *(int *)(glContext + 0x327c);
        break;
      case 0xc74:
        mapSizeThenByteOffset = *(int *)(glContext + 0x3280);
        break;
      case 0xc75:
        mapSizeThenByteOffset = *(int *)(glContext + 0x3284);
        break;
      case 0xc76:
        mapSizeThenByteOffset = *(int *)(glContext + 0x3288);
        break;
      case 0xc77:
        mapSizeThenByteOffset = *(int *)(glContext + 0x328c);
        break;
      case 0xc78:
        mapSizeThenByteOffset = *(int *)(glContext + 0x3290);
        break;
      case 0xc79:
        mapSizeThenByteOffset = *(int *)(glContext + 0x3294);
        break;
      default:
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlError;
      }
      if ((*(int *)(pixelPackBufferThenLoopIndex + 0x38) < (int)(mapSizeThenByteOffset * 4 + values)) || ((values & 3) != 0))
      goto errorInvalidOperation;
      if (*(int *)(pixelPackBufferThenLoopIndex + 0x40) != 0) {
        _gleSynchronizePluginBuffer(glContext,pixelPackBufferThenLoopIndex + 0x10);
      }
      values = values + *(int *)(pixelPackBufferThenLoopIndex + 0x30);
    }
    uint32MaxAsDouble = DOUBLE_00108da8;
    twoPow31 = DOUBLE_00108d80;
    switch(map) {
    case 0xc70:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x3270)) {
        do {
          mapSizeThenByteOffset = pixelPackBufferThenLoopIndex * 4;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          *(undefined4 *)(mapSizeThenByteOffset + values) = *(undefined4 *)(mapSizeThenByteOffset + *(int *)(glContext + 0x3248));
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x3270));
      }
      break;
    case 0xc71:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x3274)) {
        do {
          mapSizeThenByteOffset = pixelPackBufferThenLoopIndex * 4;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          *(undefined4 *)(mapSizeThenByteOffset + values) = *(undefined4 *)(mapSizeThenByteOffset + *(int *)(glContext + 0x326c));
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x3274));
      }
      break;
    case 0xc72:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x3278)) {
        mapSizeThenByteOffset = 0;
        do {
          scaledValue = (double)*(float *)(mapSizeThenByteOffset + *(int *)(glContext + 0x324c)) * uint32MaxAsDouble;
          if (twoPow31 <= scaledValue) {
            uintValue = (int)(scaledValue - twoPow31) ^ 0x80000000;
          }
          else {
            uintValue = (uint)(int)scaledValue;
          }
          *(uint *)(mapSizeThenByteOffset + values) = uintValue;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          mapSizeThenByteOffset = mapSizeThenByteOffset + 4;
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x3278));
      }
      break;
    case 0xc73:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x327c)) {
        mapSizeThenByteOffset = 0;
        do {
          scaledValue = (double)*(float *)(mapSizeThenByteOffset + *(int *)(glContext + 0x3250)) * uint32MaxAsDouble;
          if (twoPow31 <= scaledValue) {
            uintValue = (int)(scaledValue - twoPow31) ^ 0x80000000;
          }
          else {
            uintValue = (uint)(int)scaledValue;
          }
          *(uint *)(mapSizeThenByteOffset + values) = uintValue;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          mapSizeThenByteOffset = mapSizeThenByteOffset + 4;
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x327c));
      }
      break;
    case 0xc74:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x3280)) {
        mapSizeThenByteOffset = 0;
        do {
          scaledValue = (double)*(float *)(mapSizeThenByteOffset + *(int *)(glContext + 0x3254)) * uint32MaxAsDouble;
          if (twoPow31 <= scaledValue) {
            uintValue = (int)(scaledValue - twoPow31) ^ 0x80000000;
          }
          else {
            uintValue = (uint)(int)scaledValue;
          }
          *(uint *)(mapSizeThenByteOffset + values) = uintValue;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          mapSizeThenByteOffset = mapSizeThenByteOffset + 4;
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x3280));
      }
      break;
    case 0xc75:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x3284)) {
        mapSizeThenByteOffset = 0;
        do {
          scaledValue = (double)*(float *)(mapSizeThenByteOffset + *(int *)(glContext + 0x3258)) * uint32MaxAsDouble;
          if (twoPow31 <= scaledValue) {
            uintValue = (int)(scaledValue - twoPow31) ^ 0x80000000;
          }
          else {
            uintValue = (uint)(int)scaledValue;
          }
          *(uint *)(mapSizeThenByteOffset + values) = uintValue;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          mapSizeThenByteOffset = mapSizeThenByteOffset + 4;
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x3284));
      }
      break;
    case 0xc76:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x3288)) {
        mapSizeThenByteOffset = 0;
        do {
          scaledValue = (double)*(float *)(mapSizeThenByteOffset + *(int *)(glContext + 0x325c)) * uint32MaxAsDouble;
          if (twoPow31 <= scaledValue) {
            uintValue = (int)(scaledValue - twoPow31) ^ 0x80000000;
          }
          else {
            uintValue = (uint)(int)scaledValue;
          }
          *(uint *)(mapSizeThenByteOffset + values) = uintValue;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          mapSizeThenByteOffset = mapSizeThenByteOffset + 4;
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x3288));
      }
      break;
    case 0xc77:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x328c)) {
        mapSizeThenByteOffset = 0;
        do {
          scaledValue = (double)*(float *)(mapSizeThenByteOffset + *(int *)(glContext + 0x3260)) * uint32MaxAsDouble;
          if (twoPow31 <= scaledValue) {
            uintValue = (int)(scaledValue - twoPow31) ^ 0x80000000;
          }
          else {
            uintValue = (uint)(int)scaledValue;
          }
          *(uint *)(mapSizeThenByteOffset + values) = uintValue;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          mapSizeThenByteOffset = mapSizeThenByteOffset + 4;
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x328c));
      }
      break;
    case 0xc78:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x3290)) {
        mapSizeThenByteOffset = 0;
        do {
          scaledValue = (double)*(float *)(mapSizeThenByteOffset + *(int *)(glContext + 0x3264)) * uint32MaxAsDouble;
          if (twoPow31 <= scaledValue) {
            uintValue = (int)(scaledValue - twoPow31) ^ 0x80000000;
          }
          else {
            uintValue = (uint)(int)scaledValue;
          }
          *(uint *)(mapSizeThenByteOffset + values) = uintValue;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          mapSizeThenByteOffset = mapSizeThenByteOffset + 4;
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x3290));
      }
      break;
    case 0xc79:
      pixelPackBufferThenLoopIndex = 0;
      if (0 < *(int *)(glContext + 0x3294)) {
        mapSizeThenByteOffset = 0;
        do {
          scaledValue = (double)*(float *)(mapSizeThenByteOffset + *(int *)(glContext + 0x3268)) * uint32MaxAsDouble;
          if (twoPow31 <= scaledValue) {
            uintValue = (int)(scaledValue - twoPow31) ^ 0x80000000;
          }
          else {
            uintValue = (uint)(int)scaledValue;
          }
          *(uint *)(mapSizeThenByteOffset + values) = uintValue;
          pixelPackBufferThenLoopIndex = pixelPackBufferThenLoopIndex + 1;
          mapSizeThenByteOffset = mapSizeThenByteOffset + 4;
        } while (pixelPackBufferThenLoopIndex < *(int *)(glContext + 0x3294));
      }
    }
  }
  else {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) == 0) {
      glErrorCode = 0x502;
storeGlError:
      *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    }
  }
  return;
}

/* _glGetPixelMapusv_Exec @ 0x7ce48 (1136 bytes) */
void _glGetPixelMapusv_Exec(glContext, map, values)
  int glContext;
  undefined4 map;
  undefined2 *values;
{
  float float65535;
  int mapSize;
  int byteOffset;
  undefined4 glErrorCode;
  int pixelPackBuffer;
  int loopIndex;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    pixelPackBuffer = *(int *)(glContext + 0x4a68);
    if (pixelPackBuffer != 0) {
      switch(map) {
      case 0xc70:
        mapSize = *(int *)(glContext + 0x3270);
        break;
      case 0xc71:
        mapSize = *(int *)(glContext + 0x3274);
        break;
      case 0xc72:
        mapSize = *(int *)(glContext + 0x3278);
        break;
      case 0xc73:
        mapSize = *(int *)(glContext + 0x327c);
        break;
      case 0xc74:
        mapSize = *(int *)(glContext + 0x3280);
        break;
      case 0xc75:
        mapSize = *(int *)(glContext + 0x3284);
        break;
      case 0xc76:
        mapSize = *(int *)(glContext + 0x3288);
        break;
      case 0xc77:
        mapSize = *(int *)(glContext + 0x328c);
        break;
      case 0xc78:
        mapSize = *(int *)(glContext + 0x3290);
        break;
      case 0xc79:
        mapSize = *(int *)(glContext + 0x3294);
        break;
      default:
        goto switchD_0007cea8_default;
      }
      if ((*(int *)(pixelPackBuffer + 0x38) < (int)(values + mapSize)) || (((uint)values & 1) != 0))
      goto errorInvalidOperation;
      if (*(int *)(pixelPackBuffer + 0x40) != 0) {
        _gleSynchronizePluginBuffer(glContext,pixelPackBuffer + 0x10);
      }
      values = (undefined2 *)((int)values + *(int *)(pixelPackBuffer + 0x30));
    }
    float65535 = FLOAT_00108ea0;
    switch(map) {
    case 0xc70:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3270)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = *(undefined2 *)(byteOffset + *(int *)(glContext + 0x3248) + 2);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x3270));
      }
      break;
    case 0xc71:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3274)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = *(undefined2 *)(byteOffset + *(int *)(glContext + 0x326c) + 2);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x3274));
      }
      break;
    case 0xc72:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3278)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = (short)(int)(*(float *)(byteOffset + *(int *)(glContext + 0x324c)) * float65535);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x3278));
      }
      break;
    case 0xc73:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x327c)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = (short)(int)(*(float *)(byteOffset + *(int *)(glContext + 0x3250)) * float65535);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x327c));
      }
      break;
    case 0xc74:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3280)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = (short)(int)(*(float *)(byteOffset + *(int *)(glContext + 0x3254)) * float65535);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x3280));
      }
      break;
    case 0xc75:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3284)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = (short)(int)(*(float *)(byteOffset + *(int *)(glContext + 0x3258)) * float65535);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x3284));
      }
      break;
    case 0xc76:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3288)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = (short)(int)(*(float *)(byteOffset + *(int *)(glContext + 0x325c)) * float65535);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x3288));
      }
      break;
    case 0xc77:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x328c)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = (short)(int)(*(float *)(byteOffset + *(int *)(glContext + 0x3260)) * float65535);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x328c));
      }
      break;
    case 0xc78:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3290)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = (short)(int)(*(float *)(byteOffset + *(int *)(glContext + 0x3264)) * float65535);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x3290));
      }
      break;
    case 0xc79:
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3294)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *values = (short)(int)(*(float *)(byteOffset + *(int *)(glContext + 0x3268)) * float65535);
          values = values + 1;
        } while (loopIndex < *(int *)(glContext + 0x3294));
      }
      break;
    default:
switchD_0007cea8_default:
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
  }
  else {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  }
  return;
}

/* _glPixelStoref_Exec @ 0x7d308 (1156 bytes) */
void _glPixelStoref_Exec(int glContext,uint pname,float param)
{
  undefined4 glErrorCode;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    *(undefined4 *)(glContext + 0x7574) = 0x502;
    return;
  }
  if (pname == 0xd02) {
    if (!(param < (double)FLOAT_00108e50)) {
      *(int *)(glContext + 0x31b0) = (int)(param + FLOAT_00108e90);
      goto markPixelStoreDirty;
    }
errorInvalidValue:
    if (*(int *)(glContext + 0x7574) != 0) goto markPixelStoreDirty;
    glErrorCode = 0x501;
  }
  else {
    if (pname < 0xd03) {
      if (pname == 0xcf3) {
        if (!(param < (double)FLOAT_00108e50)) {
          *(int *)(glContext + 0x31d4) = (int)(param + FLOAT_00108e90);
          goto markPixelStoreDirty;
        }
      }
      else if (pname < 0xcf4) {
        if (pname == 0xcf1) {
          *(bool *)(glContext + 0x31e5) = param != (double)FLOAT_00108e50;
          goto markPixelStoreDirty;
        }
        if (pname < 0xcf2) {
          if (pname == 0xcf0) {
            *(bool *)(glContext + 0x31e4) = param != (double)FLOAT_00108e50;
            goto markPixelStoreDirty;
          }
          goto errorInvalidEnumPname;
        }
        if (!(param < (double)FLOAT_00108e50)) {
          *(int *)(glContext + 0x31cc) = (int)(param + FLOAT_00108e90);
          goto markPixelStoreDirty;
        }
      }
      else if (pname == 0xcf5) {
        if ((((param == (double)FLOAT_00108e54) || (param == (double)FLOAT_00108ea4)) ||
            (param == (double)FLOAT_00108ea8)) || (param == (double)FLOAT_00108eac)) {
          *(int *)(glContext + 0x31e0) = (int)(param + FLOAT_00108e90);
          goto markPixelStoreDirty;
        }
      }
      else if (pname < 0xcf5) {
        if (!(param < (double)FLOAT_00108e50)) {
          *(int *)(glContext + 0x31d8) = (int)(param + FLOAT_00108e90);
          goto markPixelStoreDirty;
        }
      }
      else if (pname == 0xd00) {
        if (!(param < (double)FLOAT_00108e50)) {
          *(bool *)(glContext + 0x31c8) = param != (double)FLOAT_00108e50;
          goto markPixelStoreDirty;
        }
      }
      else {
        if (pname != 0xd01) goto errorInvalidEnumPname;
        if (!(param < (double)FLOAT_00108e50)) {
          *(bool *)(glContext + 0x31c9) = param != (double)FLOAT_00108e50;
          goto markPixelStoreDirty;
        }
      }
      goto errorInvalidValue;
    }
    if (pname == 0x806b) {
      if (!(param < (double)FLOAT_00108e50)) {
        *(int *)(glContext + 0x31c0) = (int)(param + FLOAT_00108e90);
        goto markPixelStoreDirty;
      }
      goto errorInvalidValue;
    }
    if (0x806b < pname) {
      if (pname == 0x806d) {
        if (!(param < (double)FLOAT_00108e50)) {
          *(int *)(glContext + 0x31dc) = (int)(param + FLOAT_00108e90);
          goto markPixelStoreDirty;
        }
      }
      else if (pname < 0x806d) {
        if (!(param < (double)FLOAT_00108e50)) {
          *(int *)(0x31b4 + glContext) = (int)(param + FLOAT_00108e90);
          goto markPixelStoreDirty;
        }
      }
      else {
        if (pname != 0x806e) {
          if (pname == 0x85b2) {
            *(bool *)(glContext + 0x31e6) = param != (double)FLOAT_00108e50;
            goto markPixelStoreDirty;
          }
          goto errorInvalidEnumPname;
        }
        if (!(param < (double)FLOAT_00108e50)) {
          *(int *)(glContext + 0x31d0) = (int)(param + FLOAT_00108e90);
          goto markPixelStoreDirty;
        }
      }
      goto errorInvalidValue;
    }
    if (pname == 0xd04) {
      if (!(param < (double)FLOAT_00108e50)) {
        *(int *)(glContext + 0x31bc) = (int)(param + FLOAT_00108e90);
        goto markPixelStoreDirty;
      }
      goto errorInvalidValue;
    }
    if (pname < 0xd04) {
      if (!(param < (double)FLOAT_00108e50)) {
        *(int *)(glContext + 0x31b8) = (int)(param + FLOAT_00108e90);
        goto markPixelStoreDirty;
      }
      goto errorInvalidValue;
    }
    if (pname == 0xd05) {
      if (((param == (double)FLOAT_00108e54) || (param == (double)FLOAT_00108ea4)) ||
         ((param == (double)FLOAT_00108ea8 || (param == (double)FLOAT_00108eac)))) {
        *(int *)(glContext + 0x31c4) = (int)(param + FLOAT_00108e90);
        goto markPixelStoreDirty;
      }
      goto errorInvalidValue;
    }
errorInvalidEnumPname:
    if (*(int *)(glContext + 0x7574) != 0) goto markPixelStoreDirty;
    glErrorCode = 0x500;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
markPixelStoreDirty:
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
  return;
}

/* _glPixelTransferf_ListExec @ 0x7d78c (44 bytes) */
int _glPixelTransferf_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glPixelTransferf_Exec)(glContext,*listRecord,(double)GH_U2F((unsigned int)(listRecord[1])));
  return 8;
}

/* _glPixelTransferf_Comp @ 0x7d7b8 (92 bytes) */
undefined4 * _glPixelTransferf_Comp(undefined4 glContext,undefined4 pname,float param)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glPixelTransferf_ListExec_00110254,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = (float)param;
    *listRecord = pname;
  }
  return listRecord;
}

/* _glPixelTransferf_Exec @ 0x7d814 (1740 bytes) */
void _glPixelTransferf_Exec(int glContext,uint pname,float param)
{
  undefined4 glErrorCode;
  uint nonDefaultFlags;
  uint transferBit;
  float defaultValue;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (pname == 0x8022) {
    *(float *)(glContext + 0x33a4) = (float)param;
    defaultValue = (double)FLOAT_00108e50;
    transferBit = 0x40000000;
  }
  else {
    if (0x8022 < pname) {
      if (pname == 0x870f) {
        *(float *)(glContext + 0x3224) = (float)param;
        defaultValue = (double)FLOAT_00108e54;
        transferBit = 4;
      }
      else {
        if (pname < 0x8710) {
          if (pname == 0x80b7) {
            *(float *)(glContext + 0x3374) = (float)param;
            defaultValue = (double)FLOAT_00108e54;
            transferBit = 0x80000;
          }
          else if (pname < 0x80b8) {
            if (pname == 0x80b4) {
              *(float *)(glContext + 0x335c) = (float)param;
              defaultValue = (double)FLOAT_00108e54;
              transferBit = 0x10000;
            }
            else if (pname < 0x80b5) {
              if (pname != 0x8023) goto errorInvalidEnumPname;
              *(float *)(glContext + 0x33ac) = (float)param;
              defaultValue = (double)FLOAT_00108e50;
              transferBit = 0x80000000;
            }
            else if (pname == 0x80b5) {
              *(float *)(glContext + 0x336c) = (float)param;
              defaultValue = (double)FLOAT_00108e54;
              transferBit = 0x20000;
            }
            else {
              if (pname != 0x80b6) goto errorInvalidEnumPname;
              *(float *)(glContext + 0x3364) = (float)param;
              defaultValue = (double)FLOAT_00108e54;
              transferBit = 0x40000;
            }
          }
          else if (pname == 0x80ba) {
            *(float *)(glContext + 0x3370) = (float)param;
            defaultValue = (double)FLOAT_00108e50;
            transferBit = 0x400000;
          }
          else if (pname < 0x80bb) {
            if (pname == 0x80b8) {
              *(float *)(glContext + 0x3360) = (float)param;
              defaultValue = (double)FLOAT_00108e50;
              transferBit = 0x100000;
            }
            else {
              if (pname != 0x80b9) goto errorInvalidEnumPname;
              *(float *)(glContext + 0x3368) = (float)param;
              defaultValue = (double)FLOAT_00108e50;
              transferBit = 0x200000;
            }
          }
          else {
            if (pname != 0x80bb) {
              if (pname == 0x870e) {
                *(float *)(glContext + 0x321c) = (float)param;
                defaultValue = (double)FLOAT_00108e54;
                transferBit = 1;
                goto updateExtendedTransferFlags;
              }
              goto errorInvalidEnumPname;
            }
            *(float *)(glContext + 0x3378) = (float)param;
            defaultValue = (double)FLOAT_00108e50;
            transferBit = 0x800000;
          }
          goto updateBaseTransferFlags;
        }
        if (pname == 0x8714) {
          *(float *)(glContext + 0x3218) = (float)param;
          defaultValue = (double)FLOAT_00108e50;
          transferBit = 2;
        }
        else if (pname < 0x8715) {
          if (pname == 0x8711) {
            *(float *)(glContext + 0x3234) = (float)param;
            defaultValue = (double)FLOAT_00108e54;
            transferBit = 0x40;
          }
          else if (pname < 0x8711) {
            *(float *)(glContext + 0x322c) = (float)param;
            defaultValue = (double)FLOAT_00108e54;
            transferBit = 0x10;
          }
          else if (pname == 0x8712) {
            *(float *)(glContext + 0x323c) = (float)param;
            defaultValue = (double)FLOAT_00108e54;
            transferBit = 0x100;
          }
          else {
            if (pname != 0x8713) goto errorInvalidEnumPname;
            *(float *)(glContext + 0x3244) = (float)param;
            defaultValue = (double)FLOAT_00108e54;
            transferBit = 0x400;
          }
        }
        else if (pname == 0x8717) {
          *(float *)(glContext + 0x3230) = (float)param;
          defaultValue = (double)FLOAT_00108e50;
          transferBit = 0x80;
        }
        else if (pname < 0x8718) {
          if (pname == 0x8715) {
            *(float *)(glContext + 0x3220) = (float)param;
            defaultValue = (double)FLOAT_00108e50;
            transferBit = 8;
          }
          else {
            if (pname != 0x8716) goto errorInvalidEnumPname;
            *(float *)(glContext + 0x3228) = (float)param;
            defaultValue = (double)FLOAT_00108e50;
            transferBit = 0x20;
          }
        }
        else if (pname == 0x8718) {
          *(float *)(glContext + 0x3238) = (float)param;
          defaultValue = (double)FLOAT_00108e50;
          transferBit = 0x200;
        }
        else {
          if (pname != 0x8719) goto errorInvalidEnumPname;
          *(float *)(glContext + 0x3240) = (float)param;
          defaultValue = (double)FLOAT_00108e50;
          transferBit = 0x800;
        }
      }
updateExtendedTransferFlags:
      nonDefaultFlags = *(uint *)(glContext + 0x3418) & ~transferBit;
      if (param != (double)defaultValue) {
        nonDefaultFlags = nonDefaultFlags | transferBit;
      }
      *(uint *)(glContext + 0x3418) = nonDefaultFlags;
      goto markPixelTransferDirty;
    }
    if (pname == 0xd1b) {
      *(float *)(glContext + 0x31f8) = (float)param;
      defaultValue = (double)FLOAT_00108e50;
      transferBit = 0x400;
    }
    else if (pname < 0xd1c) {
      if (pname == 0xd14) {
        *(float *)(glContext + 0x31ec) = (float)param;
        defaultValue = (double)FLOAT_00108e54;
        transferBit = 0x10;
      }
      else if (pname < 0xd15) {
        if (pname == 0xd11) {
          defaultValue = (double)FLOAT_00108e50;
          transferBit = 2;
        }
        else if (pname < 0xd12) {
          if (pname != 0xd10) {
errorInvalidEnumPname:
            if (*(int *)(glContext + 0x7574) != 0) {
              return;
            }
            glErrorCode = 0x500;
storeGlErrorAndReturn:
            *(undefined4 *)(glContext + 0x7574) = glErrorCode;
            return;
          }
          defaultValue = (double)FLOAT_00108e50;
          transferBit = 1;
        }
        else if (pname == 0xd12) {
          defaultValue = (double)FLOAT_00108e50;
          transferBit = 4;
          *(int *)(glContext + 0x3214) = (int)(param + FLOAT_00108e90);
        }
        else {
          if (pname != 0xd13) goto errorInvalidEnumPname;
          defaultValue = (double)FLOAT_00108e50;
          transferBit = 8;
          *(int *)(glContext + 0x3210) = (int)(param + FLOAT_00108e90);
        }
      }
      else if (pname == 0xd18) {
        *(float *)(glContext + 0x31f4) = (float)param;
        defaultValue = (double)FLOAT_00108e54;
        transferBit = 0x20;
      }
      else if (pname < 0xd19) {
        if (pname != 0xd15) goto errorInvalidEnumPname;
        *(float *)(glContext + 0x31e8) = (float)param;
        defaultValue = (double)FLOAT_00108e50;
        transferBit = 0x100;
      }
      else if (pname == 0xd19) {
        *(float *)(glContext + 0x31f0) = (float)param;
        defaultValue = (double)FLOAT_00108e50;
        transferBit = 0x200;
      }
      else {
        if (pname != 0xd1a) goto errorInvalidEnumPname;
        *(float *)(glContext + 0x31fc) = (float)param;
        defaultValue = (double)FLOAT_00108e54;
        transferBit = 0x40;
      }
    }
    else if (pname == 0x801c) {
      *(float *)(glContext + 0x3390) = (float)param;
      defaultValue = (double)FLOAT_00108e54;
      transferBit = 0x1000000;
    }
    else if (pname < 0x801d) {
      if (pname == 0xd1d) {
        *(float *)(glContext + 0x3200) = (float)param;
        defaultValue = (double)FLOAT_00108e50;
        transferBit = 0x800;
      }
      else if (pname < 0xd1d) {
        *(float *)(glContext + 0x3204) = (float)param;
        defaultValue = (double)FLOAT_00108e54;
        transferBit = 0x80;
      }
      else if (pname == 0xd1e) {
        *(float *)(glContext + 0x320c) = (float)param;
        defaultValue = (double)FLOAT_00108e54;
        transferBit = 0x1000;
      }
      else {
        if (pname != 0xd1f) goto errorInvalidEnumPname;
        *(float *)(glContext + 0x3208) = (float)param;
        defaultValue = (double)FLOAT_00108e50;
        transferBit = 0x2000;
      }
    }
    else if (pname == 0x801f) {
      *(float *)(glContext + 0x33a8) = (float)param;
      defaultValue = (double)FLOAT_00108e54;
      transferBit = 0x8000000;
    }
    else if (pname < 0x8020) {
      if (pname == 0x801d) {
        *(float *)(glContext + 0x33a0) = (float)param;
        defaultValue = (double)FLOAT_00108e54;
        transferBit = 0x2000000;
      }
      else {
        if (pname != 0x801e) goto errorInvalidEnumPname;
        *(float *)(glContext + 0x3398) = (float)param;
        defaultValue = (double)FLOAT_00108e54;
        transferBit = 0x4000000;
      }
    }
    else if (pname == 0x8020) {
      *(float *)(glContext + 0x3394) = (float)param;
      defaultValue = (double)FLOAT_00108e50;
      transferBit = 0x10000000;
    }
    else {
      if (pname != 0x8021) goto errorInvalidEnumPname;
      *(float *)(glContext + 0x339c) = (float)param;
      defaultValue = (double)FLOAT_00108e50;
      transferBit = 0x20000000;
    }
  }
updateBaseTransferFlags:
  nonDefaultFlags = *(uint *)(glContext + 0x3414) & ~transferBit;
  if (param != (double)defaultValue) {
    nonDefaultFlags = nonDefaultFlags | transferBit;
  }
  *(uint *)(glContext + 0x3414) = nonDefaultFlags;
markPixelTransferDirty:
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
  return;
}

/* _glPixelTransferf_CompExec @ 0x7dee0 (72 bytes) */
void _glPixelTransferf_CompExec(undefined4 glContext,undefined4 pname,float param)
{
  ((undefined4 * (*)())_glPixelTransferf_Comp)(glContext,pname,param);
  ((void (*)())_glPixelTransferf_Exec)(glContext,pname,param);
  return;
}

/* _glPixelTransferi_ListExec @ 0x7df28 (44 bytes) */
int _glPixelTransferi_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glPixelTransferi_Exec(glContext,*listRecord,listRecord[1]);
  return 8;
}

/* _glPixelTransferi_Comp @ 0x7df54 (84 bytes) */
int _glPixelTransferi_Comp(glContext, pname, param)
  undefined4 glContext;
  undefined4 pname;
  undefined4 param;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glPixelTransferi_ListExec_00110250,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = param;
    *listRecord = pname;
  }
  return listRecord;
}

