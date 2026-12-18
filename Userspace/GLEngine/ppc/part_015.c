#include "decls.h"

/* _glEvalCoord2dv_Exec @ 0x64bcc (20 bytes) */
void _glEvalCoord2dv_Exec(undefined4 glContext,double *u,double unusedFloatArg1,double unusedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double forwardedFloatArg9,double forwardedFloatArg10,double forwardedFloatArg11,double forwardedFloatArg12)
{
  ((void (*)())_gleEvalMap2)(glContext,(double)(float)(*u),(double)(float)(u[1]),forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,
               forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,forwardedFloatArg9,forwardedFloatArg10,forwardedFloatArg11,forwardedFloatArg12);
  return;
}

/* _glEvalCoord2dv_CompExec @ 0x64be0 (56 bytes) */
void _glEvalCoord2dv_CompExec(glContext, u)
  undefined4 glContext;
  undefined4 u;
{
  unsigned int ghidra_home[8] = { glContext, u, 0, 0, 0, 0, 0, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  undefined4 in_LR;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  _glEvalCoord2dv_Comp(glContext,u);
  ((void (*)())_glEvalCoord2dv_Exec)(glContext,u,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
             (double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)((unsigned char *)ghidra_home + 0)),
             (*(double *)((unsigned char *)ghidra_home + 8)));
  return;
}

/* _glEvalCoord2f_ListExec_body @ 0x64c1c (48 bytes) */
undefined4 _glEvalCoord2f_ListExec_body(undefined4 glContext,double *recordedArgs,double unusedFloatArg1,double v,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12)
{
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  double incomingStackWord_ffffffc8;
  double incomingStackWord_ffffffd0;
  
  ((void (*)())_gleEvalMap2)(glContext,(double)(float)(*recordedArgs),(double)(float)v,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,
               forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0,incomingStackWord_ffffffc8,
               incomingStackWord_ffffffd0);
  return 0x10;
}

/* _glEvalCoord2f_Comp @ 0x64c4c (100 bytes) */
double * _glEvalCoord2f_Comp(undefined4 glContext,double u,double v)
{
  double *listRecord;
  
  listRecord = (double *)_gleAddListItem(glContext,PTR__glEvalCoord2f_ListExec_001100c4,0x10);
  if (listRecord != (double *)0x0) {
    *listRecord = u;
    listRecord[1] = v;
  }
  return listRecord;
}

/* _glEvalCoord2f_CompExec @ 0x64cb4 (84 bytes) */
void _glEvalCoord2f_CompExec(undefined4 glContext,float u,float v,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double forwardedFloatArg9,double forwardedFloatArg10,double forwardedFloatArg11,double forwardedFloatArg12)
{
  undefined4 in_LR;
  
  ((double * (*)())_glEvalCoord2f_Comp)(glContext,u,v);
  ((void (*)())_gleEvalMap2)(glContext,u,v,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,
               (double)CONCAT44(in_LR,(*(unsigned int *)((unsigned char *)&(forwardedFloatArg9) + 4))),forwardedFloatArg10,forwardedFloatArg11,forwardedFloatArg12);
  return;
}

/* _glEvalCoord2fv_Comp @ 0x64d04 (88 bytes) */
int _glEvalCoord2fv_Comp(glContext, u)
  undefined4 glContext;
  float *u;
{
  double *listRecord;
  
  listRecord = (double *)_gleAddListItem(glContext,PTR__glEvalCoord2f_ListExec_001100c4,0x10);
  if (listRecord != (double *)0x0) {
    *listRecord = (double)*u;
    listRecord[1] = (double)u[1];
  }
  return listRecord;
}

/* _glEvalCoord2fv_Exec @ 0x64d5c (12 bytes) */
void _glEvalCoord2fv_Exec(undefined4 glContext,float *u,double unusedFloatArg1,double unusedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double forwardedFloatArg9,double forwardedFloatArg10,double forwardedFloatArg11,double forwardedFloatArg12)
{
  ((void (*)())_gleEvalMap2)(glContext,(double)*u,(double)u[1],forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,
               forwardedFloatArg7,forwardedFloatArg8,forwardedFloatArg9,forwardedFloatArg10,forwardedFloatArg11,forwardedFloatArg12);
  return;
}

/* _glEvalCoord2fv_CompExec @ 0x64d68 (56 bytes) */
void _glEvalCoord2fv_CompExec(glContext, u)
  undefined4 glContext;
  undefined4 u;
{
  unsigned int ghidra_home[8] = { glContext, u, 0, 0, 0, 0, 0, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  undefined4 in_LR;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glEvalCoord2fv_Comp)(glContext,u);
  ((void (*)())_glEvalCoord2fv_Exec)(glContext,u,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
             (double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)((unsigned char *)ghidra_home + 0)),
             (*(double *)((unsigned char *)ghidra_home + 8)));
  return;
}

/* _glEvalMesh1_ListExec @ 0x64da0 (52 bytes) */
undefined4 _glEvalMesh1_ListExec(undefined4 glContext,undefined4 *recordedArgs,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glEvalMesh1_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs[2],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,
                    forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0xc;
}

/* _glEvalMesh1_Comp @ 0x64dd4 (92 bytes) */
int _glEvalMesh1_Comp(glContext, mode, i1, i2)
  undefined4 glContext;
  undefined4 mode;
  undefined4 i1;
  undefined4 i2;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glEvalMesh1_ListExec_001100d0,0xc);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[2] = i2;
    *listRecord = mode;
    listRecord[1] = i1;
  }
  return listRecord;
}

/* _glEvalMesh1_Exec @ 0x64e30 (296 bytes) */
void _glEvalMesh1_Exec(int glContext,int mode,uint i1,int i2,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  undefined4 glErrorCode;
  float glContextFloat74b4;
  float glContextFloat74ac;
  float glContextFloat74b0;
  double intToDoubleMagic;
  undefined4 beginMode;
  double stepIndexAsFloat;
  double evalParameter;
  double gridSegmentsAsDouble;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (mode == 0x1b00) {
      beginMode = 0;
    }
    else {
      if (mode != 0x1b01) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlErrorAndReturn;
      }
      beginMode = 3;
    }
    ((void (*)())_glBegin_Exec)(glContext,beginMode,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
                  forwardedFloatArg8);
    intToDoubleMagic = DOUBLE_00108d58;
    glContextFloat74b4 = *(float *)(glContext + 0x74b4);
    gridSegmentsAsDouble = (double)CONCAT44(0x43300000,
                             *(uint *)(0x74a4 + glContext + 4) ^ 0x80000000) -
            DOUBLE_00108d58;
    glContextFloat74ac = *(float *)(glContext + 0x74ac);
    glContextFloat74b0 = *(float *)(glContext + 0x74b0);
    for (; (int)i1 <= i2; i1 = i1 + 1) {
      evalParameter = (double)glContextFloat74ac;
      if ((i1 != 0) &&
         (stepIndexAsFloat = (double)(float)((double)CONCAT44(0x43300000,i1 ^ 0x80000000) - intToDoubleMagic),
         evalParameter = (double)glContextFloat74b0, stepIndexAsFloat != (double)(float)gridSegmentsAsDouble)) {
        evalParameter = (double)GH_FMADDS((float)(stepIndexAsFloat),(float)((double)glContextFloat74b4),(float)((double)glContextFloat74ac));
      }
      ((void (*)())_gleEvalMap1)(glContext,evalParameter);
    }
    _glEnd_Exec(glContext);
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  }
  return;
}

/* _glEvalMesh1_CompExec @ 0x64f58 (72 bytes) */
void _glEvalMesh1_CompExec(glContext, mode, i1, i2)
  undefined4 glContext;
  undefined4 mode;
  undefined4 i1;
  undefined4 i2;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glEvalMesh1_Comp)(glContext,mode,i1,i2);
  ((void (*)())_glEvalMesh1_Exec)(glContext,mode,i1,i2,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,
                    incomingFpr8);
  return;
}

/* _glEvalMesh2_ListExec @ 0x64fa0 (60 bytes) */
undefined4 _glEvalMesh2_ListExec(undefined4 glContext,undefined4 *recordedArgs,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glEvalMesh2_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs[2],recordedArgs[3],recordedArgs[4],forwardedFloatArg1,forwardedFloatArg2,
                    forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0x14;
}

/* _glEvalMesh2_Comp @ 0x64fdc (108 bytes) */
int _glEvalMesh2_Comp(glContext, mode, i1, i2, j1, j2)
  undefined4 glContext;
  undefined4 mode;
  undefined4 i1;
  undefined4 i2;
  undefined4 j1;
  undefined4 j2;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glEvalMesh2_ListExec_001100cc,0x14);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[4] = j2;
    *listRecord = mode;
    listRecord[1] = i1;
    listRecord[2] = i2;
    listRecord[3] = j1;
  }
  return listRecord;
}

/* _glEvalMesh2_Exec @ 0x65048 (1248 bytes) */
void _glEvalMesh2_Exec(int glContext,uint mode,uint i1,int i2,uint j1,int j2,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2ThenVCoord,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  double intToDoubleMagic4;
  double intToDoubleMagic3;
  double intToDoubleMagic2;
  double intToDoubleMagic;
  bool vIndexInRange;
  float glContextPtr74c4;
  float glContextPtr74d4;
  undefined4 glErrorCode;
  uint *gridDivisionsUPtr;
  uint lineUIndex;
  uint vIndex;
  uint uIndex;
  double vCoord;
  double pointVCoord;
  double nextVCoord;
  double uCoord;
  double lineUCoord;
  double stripUCoord;
  double incomingStackWord_ffffff48;
  double incomingStackWord_ffffff50;
  double incomingStackWord_ffffff58;
  double incomingStackWord_ffffff60;
  
  intToDoubleMagic2 = DOUBLE_00108d58;
  if (*(short *)(glContext + 0x4a10) < 0) {
    gridDivisionsUPtr = (uint *)(glContext + 0x74b8);
    glContextPtr74c4 = *(float *)(glContext + 0x74c4);
    glContextPtr74d4 = *(float *)(glContext + 0x74d4);
    if (mode == 0x1b01) {
      vIndexInRange = (int)j1 <= j2;
      vIndex = j1;
      intToDoubleMagic3 = DOUBLE_00108d58;
      while (DOUBLE_00108d58 = intToDoubleMagic3, vIndexInRange) {
        if (vIndex == 0) {
          vCoord = (double)*(float *)(glContext + 0x74cc);
        }
        else if (vIndex == *(uint *)(glContext + 0x74c8)) {
          vCoord = (double)*(float *)(glContext + 0x74d0);
        }
        else {
          vCoord = (double)((float)((double)CONCAT44(0x43300000,vIndex ^ 0x80000000) - intToDoubleMagic2) * glContextPtr74d4
                          + *(float *)(glContext + 0x74cc));
        }
        ((void (*)())_glBegin_Exec)(glContext,3,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2ThenVCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
                      forwardedFloatArg8);
        intToDoubleMagic4 = DOUBLE_00108d58;
        for (lineUIndex = i1; (int)lineUIndex <= i2; lineUIndex = lineUIndex + 1) {
          if (lineUIndex == 0) {
            uCoord = (double)*(float *)(glContext + 0x74bc);
          }
          else if (lineUIndex == *gridDivisionsUPtr) {
            uCoord = (double)*(float *)(glContext + 0x74c0);
          }
          else {
            uCoord = (double)((float)((double)CONCAT44(0x43300000,lineUIndex ^ 0x80000000) - intToDoubleMagic4) *
                              glContextPtr74c4 + *(float *)(glContext + 0x74bc));
          }
          forwardedFloatArg2ThenVCoord = vCoord;
          ((void (*)())_gleEvalMap2)(glContext,uCoord,vCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,
                       incomingStackWord_ffffff48,incomingStackWord_ffffff50,incomingStackWord_ffffff58,incomingStackWord_ffffff60);
        }
        vIndex = vIndex + 1;
        forwardedFloatArg1ThenCalleeResult = (double)_glEnd_Exec(glContext);
        vIndexInRange = (int)vIndex <= j2;
        intToDoubleMagic3 = DOUBLE_00108d58;
      }
      for (; (int)i1 <= i2; i1 = i1 + 1) {
        if (i1 == 0) {
          lineUCoord = (double)*(float *)(glContext + 0x74bc);
        }
        else if (i1 == *gridDivisionsUPtr) {
          lineUCoord = (double)*(float *)(glContext + 0x74c0);
        }
        else {
          lineUCoord = (double)((float)((double)CONCAT44(0x43300000,i1 ^ 0x80000000) - intToDoubleMagic3) *
                            glContextPtr74c4 + *(float *)(glContext + 0x74bc));
        }
        ((void (*)())_glBegin_Exec)(glContext,3,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2ThenVCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
                      forwardedFloatArg8);
        intToDoubleMagic4 = DOUBLE_00108d58;
        vIndexInRange = (int)j1 <= j2;
        vIndex = j1;
        while (vIndexInRange) {
          if (vIndex == 0) {
            forwardedFloatArg2ThenVCoord = (double)*(float *)(glContext + 0x74cc);
          }
          else if (vIndex == *(uint *)(glContext + 0x74c8)) {
            forwardedFloatArg2ThenVCoord = (double)*(float *)(glContext + 0x74d0);
          }
          else {
            forwardedFloatArg2ThenVCoord = (double)((float)((double)CONCAT44(0x43300000,vIndex ^ 0x80000000) - intToDoubleMagic4) *
                                glContextPtr74d4 + *(float *)(glContext + 0x74cc));
          }
          vIndex = vIndex + 1;
          ((void (*)())_gleEvalMap2)(glContext,lineUCoord,forwardedFloatArg2ThenVCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8
                       ,incomingStackWord_ffffff48,incomingStackWord_ffffff50,incomingStackWord_ffffff58,incomingStackWord_ffffff60);
          vIndexInRange = (int)vIndex <= j2;
        }
        forwardedFloatArg1ThenCalleeResult = (double)_glEnd_Exec(glContext);
      }
      return;
    }
    if (mode < 0x1b02) {
      if (mode == 0x1b00) {
        ((void (*)())_glBegin_Exec)(glContext,0,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2ThenVCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
                      forwardedFloatArg8);
        intToDoubleMagic3 = DOUBLE_00108d58;
        intToDoubleMagic2 = DOUBLE_00108d58;
        for (; DOUBLE_00108d58 = intToDoubleMagic2, (int)j1 <= j2; j1 = j1 + 1) {
          uIndex = i1;
          if (j1 == 0) {
            pointVCoord = (double)*(float *)(glContext + 0x74cc);
          }
          else if (j1 == *(uint *)(glContext + 0x74c8)) {
            pointVCoord = (double)*(float *)(glContext + 0x74d0);
          }
          else {
            pointVCoord = (double)((float)((double)CONCAT44(0x43300000,j1 ^ 0x80000000) - intToDoubleMagic3) *
                             glContextPtr74d4 + *(float *)(glContext + 0x74cc));
          }
          for (; (int)uIndex <= i2; uIndex = uIndex + 1) {
            if (uIndex == 0) {
              uCoord = (double)*(float *)(glContext + 0x74bc);
            }
            else if (uIndex == *gridDivisionsUPtr) {
              uCoord = (double)*(float *)(glContext + 0x74c0);
            }
            else {
              uCoord = (double)((float)((double)CONCAT44(0x43300000,uIndex ^ 0x80000000) - intToDoubleMagic2) *
                                glContextPtr74c4 + *(float *)(glContext + 0x74bc));
            }
            ((void (*)())_gleEvalMap2)(glContext,uCoord,pointVCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,
                         incomingStackWord_ffffff48,incomingStackWord_ffffff50,incomingStackWord_ffffff58,incomingStackWord_ffffff60);
          }
          intToDoubleMagic2 = DOUBLE_00108d58;
        }
        _glEnd_Exec(glContext);
        return;
      }
    }
    else if (mode == 0x1b02) {
      while ((int)j1 < j2) {
        if (j1 == 0) {
          vCoord = (double)*(float *)(glContext + 0x74cc);
        }
        else if (j1 == *(uint *)(glContext + 0x74c8)) {
          vCoord = (double)*(float *)(glContext + 0x74d0);
        }
        else {
          vCoord = (double)((float)((double)CONCAT44(0x43300000,j1 ^ 0x80000000) - intToDoubleMagic2) *
                           glContextPtr74d4 + *(float *)(glContext + 0x74cc));
        }
        if (j1 == 0xffffffff) {
          nextVCoord = (double)*(float *)(glContext + 0x74cc);
          j1 = 0;
        }
        else {
          j1 = j1 + 1;
          if (j1 == *(uint *)(glContext + 0x74c8)) {
            nextVCoord = (double)*(float *)(glContext + 0x74d0);
          }
          else {
            nextVCoord = (double)((float)((double)CONCAT44(0x43300000,j1 ^ 0x80000000) - intToDoubleMagic2) *
                             glContextPtr74d4 + *(float *)(glContext + 0x74cc));
          }
        }
        ((void (*)())_glBegin_Exec)(glContext,5,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2ThenVCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
                      forwardedFloatArg8);
        intToDoubleMagic = DOUBLE_00108d58;
        for (uIndex = i1; (int)uIndex <= i2; uIndex = uIndex + 1) {
          if (uIndex == 0) {
            stripUCoord = (double)*(float *)(glContext + 0x74bc);
          }
          else if (uIndex == *gridDivisionsUPtr) {
            stripUCoord = (double)*(float *)(glContext + 0x74c0);
          }
          else {
            stripUCoord = (double)((float)((double)CONCAT44(0x43300000,uIndex ^ 0x80000000) - intToDoubleMagic)
                                   * glContextPtr74c4 + *(float *)(glContext + 0x74bc));
          }
          ((void (*)())_gleEvalMap2)(glContext,stripUCoord,vCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
                       forwardedFloatArg8,incomingStackWord_ffffff48,incomingStackWord_ffffff50,incomingStackWord_ffffff58,
                       incomingStackWord_ffffff60);
          forwardedFloatArg2ThenVCoord = nextVCoord;
          ((void (*)())_gleEvalMap2)(glContext,stripUCoord,nextVCoord,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
                       forwardedFloatArg8,incomingStackWord_ffffff48,incomingStackWord_ffffff50,incomingStackWord_ffffff58,
                       incomingStackWord_ffffff60);
        }
        forwardedFloatArg1ThenCalleeResult = (double)_glEnd_Exec(glContext);
      }
      return;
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

/* _glEvalMesh2_CompExec @ 0x65528 (88 bytes) */
void _glEvalMesh2_CompExec(glContext, mode, i1, i2, j1, j2)
  undefined4 glContext;
  undefined4 mode;
  undefined4 i1;
  undefined4 i2;
  undefined4 j1;
  undefined4 j2;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glEvalMesh2_Comp)(glContext,mode,i1,i2,j1,j2);
  ((void (*)())_glEvalMesh2_Exec)(glContext,mode,i1,i2,j1,j2,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5
                    ,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glEvalPoint1_ListExec @ 0x65580 (40 bytes) */
undefined4 _glEvalPoint1_ListExec(undefined4 glContext,undefined4 *recordedArgs)
{
  double forwardedFloatArg1;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  ((void (*)())_glEvalPoint1_Exec)(glContext,*recordedArgs,forwardedFloatArg1);
  return 4;
}

/* _glEvalPoint1_Comp @ 0x655a8 (76 bytes) */
int _glEvalPoint1_Comp(glContext, i)
  undefined4 glContext;
  undefined4 i;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glEvalPoint1_ListExec_001100d8,4);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = i;
  }
  return listRecord;
}

/* _glEvalPoint1_Exec @ 0x655f4 (132 bytes) */
void _glEvalPoint1_Exec(int glContext,uint i)
{
  double unusedFloatArg1;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  double fparam_1_00;
  
  if (i == 0) {
    fparam_1_00 = (double)*(float *)(glContext + 0x74ac);
  }
  else if (i == *(uint *)(0x74a4 + glContext + 4)) {
    fparam_1_00 = (double)*(float *)(glContext + 0x74b0);
  }
  else {
    fparam_1_00 = (double)((float)((double)CONCAT44(0x43300000,i ^ 0x80000000) -
                                  DOUBLE_00108d58) * *(float *)(glContext + 0x74b4) +
                          *(float *)(glContext + 0x74ac));
  }
  ((void (*)())_gleEvalMap1)(glContext,fparam_1_00);
  return;
}

/* _glEvalPoint1_CompExec @ 0x65678 (56 bytes) */
void _glEvalPoint1_CompExec(glContext, i)
  undefined4 glContext;
  undefined4 i;
{
  double forwardedFloatArg1;
  
  ((int (*)())_glEvalPoint1_Comp)(glContext,i);
  ((void (*)())_glEvalPoint1_Exec)(glContext,i,forwardedFloatArg1);
  return;
}

/* _glEvalPoint2_ListExec @ 0x656b0 (44 bytes) */
undefined4 _glEvalPoint2_ListExec(undefined4 glContext,undefined4 *recordedArgs,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12)
{
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  double incomingStackWord_ffffffc8;
  double incomingStackWord_ffffffd0;
  
  ((void (*)())_glEvalPoint2_Exec)(glContext,*recordedArgs,recordedArgs[1],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,
                     forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0,
                     incomingStackWord_ffffffc8,incomingStackWord_ffffffd0);
  return 8;
}

/* _glEvalPoint2_Comp @ 0x656dc (84 bytes) */
int _glEvalPoint2_Comp(glContext, i, j)
  undefined4 glContext;
  undefined4 i;
  undefined4 j;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glEvalPoint2_ListExec_001100d4,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = j;
    *listRecord = i;
  }
  return listRecord;
}

/* _glEvalPoint2_Exec @ 0x65730 (216 bytes) */
void _glEvalPoint2_Exec(int glContext,uint i,uint j,double unusedFloatArg1,double unusedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12)
{
  double fparam_1_00;
  double fparam_2_00;
  double incomingStackWord_ffffffa8;
  double incomingStackWord_ffffffb0;
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  
  if (i == 0) {
    fparam_1_00 = (double)*(float *)(glContext + 0x74bc);
  }
  else if (i == *(uint *)(glContext + 0x74b8)) {
    fparam_1_00 = (double)*(float *)(glContext + 0x74c0);
  }
  else {
    fparam_1_00 = (double)((float)((double)CONCAT44(0x43300000,i ^ 0x80000000) -
                                  DOUBLE_00108d58) * *(float *)(glContext + 0x74c4) +
                          *(float *)(glContext + 0x74bc));
  }
  if (j == 0) {
    fparam_2_00 = (double)*(float *)(glContext + 0x74cc);
  }
  else if (j == *(uint *)(glContext + 0x74c8)) {
    fparam_2_00 = (double)*(float *)(glContext + 0x74d0);
  }
  else {
    fparam_2_00 = (double)((float)((double)CONCAT44(0x43300000,j ^ 0x80000000) -
                                  DOUBLE_00108d58) * *(float *)(glContext + 0x74d4) +
                          *(float *)(glContext + 0x74cc));
  }
  ((void (*)())_gleEvalMap2)(glContext,fparam_1_00,fparam_2_00,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8
               ,incomingStackWord_ffffffa8,incomingStackWord_ffffffb0,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0);
  return;
}

/* _glEvalPoint2_CompExec @ 0x65808 (64 bytes) */
void _glEvalPoint2_CompExec(glContext, i, j)
  undefined4 glContext;
  undefined4 i;
  undefined4 j;
{
  unsigned int ghidra_home[8] = { glContext, i, j, 0, 0, 0, 0, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  undefined4 in_LR;
  double incomingFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glEvalPoint2_Comp)(glContext,i,j);
  ((void (*)())_glEvalPoint2_Exec)(glContext,i,j,incomingFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                     (double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)((unsigned char *)ghidra_home + 0)),
                     (*(double *)((unsigned char *)ghidra_home + 8)));
  return;
}

/* _glPassThrough_ListExec @ 0x65848 (40 bytes) */
int _glPassThrough_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  float *recordedArgs;
{
  ((void (*)())_glPassThrough_Exec)(glContext,(double)*recordedArgs);
  return 4;
}

/* _glPassThrough_Comp @ 0x65870 (84 bytes) */
float * _glPassThrough_Comp(undefined4 glContext,float token)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glPassThrough_ListExec_001100dc,4);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)token;
  }
  return listRecord;
}

/* _glPassThrough_CompExec @ 0x658c4 (64 bytes) */
void _glPassThrough_CompExec(undefined4 glContext,float token)
{
  ((float * (*)())_glPassThrough_Comp)(glContext,token);
  ((void (*)())_glPassThrough_Exec)(glContext,token);
  return;
}

/* _glDeleteFencesAPPLE_Exec @ 0x65904 (152 bytes) */
void _glDeleteFencesAPPLE_Exec(glContext, n, fences)
  int glContext;
  int n;
  undefined4 *fences;
{
  undefined4 glErrorCode;
  undefined4 fenceName;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < n) {
      if (n < 1) {
        return;
      }
      do {
        fenceName = *fences;
        fences = fences + 1;
        _gleDeleteHashNameAndObject(glContext,glContext + 0x543c,fenceName);
        n = n + -1;
      } while (n != 0);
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

/* _glTestFenceAPPLE_Exec @ 0x6599c (80 bytes) */
int _glTestFenceAPPLE_Exec(glContext, fence)
  int glContext;
  undefined4 fence;
{
  undefined4 testResult;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    testResult = _gleTestFence(glContext,0,fence);
  }
  else {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
    testResult = 1;
  }
  return testResult;
}

/* _glFinishFenceAPPLE_Exec @ 0x659ec (48 bytes) */
void _glFinishFenceAPPLE_Exec(glContext, fence)
  int glContext;
  undefined4 fence;
{
  if (*(short *)(glContext + 0x4a10) < 0) {
    _gleFinishFence(glContext,0,fence);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _glIsFenceAPPLE_Exec @ 0x65a1c (76 bytes) */
int _glIsFenceAPPLE_Exec(glContext, fence)
  int glContext;
  undefined4 fence;
{
  undefined4 isFence;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    isFence = _gleIsHashName(glContext + 0x543c,fence);
  }
  else {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
    isFence = 0;
  }
  return isFence;
}

/* _glSetFenceAPPLE_Comp @ 0x65a68 (76 bytes) */
int _glSetFenceAPPLE_Comp(glContext, fence)
  undefined4 glContext;
  undefined4 fence;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glSetFenceAPPLE_ListExec_001100e8,4);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = fence;
  }
  return listRecord;
}

/* _glFinishFenceAPPLE_Comp @ 0x65ab4 (76 bytes) */
int _glFinishFenceAPPLE_Comp(glContext, fence)
  undefined4 glContext;
  undefined4 fence;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glFinishFenceAPPLE_ListExec_001100e4,4);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = fence;
  }
  return listRecord;
}

/* _glFinishObjectAPPLE_Comp @ 0x65b00 (84 bytes) */
int _glFinishObjectAPPLE_Comp(glContext, object, name)
  undefined4 glContext;
  undefined4 object;
  undefined4 name;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glFinishObjectAPPLE_ListExec_001100e0,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = name;
    *listRecord = object;
  }
  return listRecord;
}

/* _glSetFenceAPPLE_CompExec @ 0x65b54 (56 bytes) */
void _glSetFenceAPPLE_CompExec(glContext, fence)
  undefined4 glContext;
  undefined4 fence;
{
  ((int (*)())_glSetFenceAPPLE_Comp)(glContext,fence);
  _glSetFenceAPPLE_Exec(glContext,fence);
  return;
}

/* _glFinishFenceAPPLE_CompExec @ 0x65b8c (56 bytes) */
void _glFinishFenceAPPLE_CompExec(glContext, fence)
  undefined4 glContext;
  undefined4 fence;
{
  ((int (*)())_glFinishFenceAPPLE_Comp)(glContext,fence);
  ((void (*)())_glFinishFenceAPPLE_Exec)(glContext,fence);
  return;
}

/* _glFinishObjectAPPLE_CompExec @ 0x65bc4 (64 bytes) */
void _glFinishObjectAPPLE_CompExec(glContext, object, name)
  undefined4 glContext;
  undefined4 object;
  undefined4 name;
{
  ((int (*)())_glFinishObjectAPPLE_Comp)(glContext,object,name);
  _glFinishObjectAPPLE_Exec(glContext,object,name);
  return;
}

/* _glSetFenceAPPLE_ListExec @ 0x65c04 (40 bytes) */
int _glSetFenceAPPLE_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  _glSetFenceAPPLE_Exec(glContext,*recordedArgs);
  return 4;
}

/* _glFinishFenceAPPLE_ListExec @ 0x65c2c (40 bytes) */
int _glFinishFenceAPPLE_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  ((void (*)())_glFinishFenceAPPLE_Exec)(glContext,*recordedArgs);
  return 4;
}

/* _glFinishObjectAPPLE_ListExec @ 0x65c54 (44 bytes) */
int _glFinishObjectAPPLE_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  _glFinishObjectAPPLE_Exec(glContext,*recordedArgs,recordedArgs[1]);
  return 8;
}

/* _glFinish_RevertExec @ 0x65c80 (308 bytes) */
void _glFinish_RevertExec(glContext)
  int glContext;
{
  byte glContextByte85a5;
  undefined *clipInterpFuncPtr;
  uint loopIndex;
  int rendererRecordCursorThenCurrentRendererRecord;
  double f1AfterCall;
  double incomingFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffffa8;
  double incomingStackWord_ffffffb0;
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  double incomingStackWord_ffffffc8;
  
  rendererRecordCursorThenCurrentRendererRecord = glContext + 0x10000;
  glContextByte85a5 = *(byte *)(glContext + 0x85a5);
  if (*(short *)(glContext + 0x4a10) < 0) {
    _gleRevertSwapToPrimary(glContext);
    loopIndex = 0;
    (**(code **)(glContext + 0x46f0))(*(undefined4 *)(glContext + 0x4688));
    if (*(char *)(glContext + 0x85a4) != '\0') {
      do {
        if (loopIndex != *(byte *)(glContext + 0x85a8)) {
          (**(code **)(*(int *)(rendererRecordCursorThenCurrentRendererRecord + -0x777c) + 0x178))(*(undefined4 *)(rendererRecordCursorThenCurrentRendererRecord + -0x7a54));
        }
        loopIndex = loopIndex + 1;
        rendererRecordCursorThenCurrentRendererRecord = rendererRecordCursorThenCurrentRendererRecord + 0x2e0;
      } while ((int)loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
    }
    _gleSwitchToRenderer(glContext,(uint)*(byte *)(glContext + 0x85a5));
    rendererRecordCursorThenCurrentRendererRecord = (uint)glContextByte85a5 * 0x2e0 + glContext;
    (**(code **)(*(int *)(rendererRecordCursorThenCurrentRendererRecord + 0x8884) + 0x138))
              (*(undefined4 *)(rendererRecordCursorThenCurrentRendererRecord + 0x85ac),*(undefined4 *)(glContext + 0x484c),
               *(undefined4 *)(glContext + 0x4848),0);
    f1AfterCall = (double)_gleSwitchToRenderer(glContext,(uint)glContextByte85a5);
    ((void (*)())_gleUpdateDepthRangeData)(glContext,f1AfterCall,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffffa8,
               incomingStackWord_ffffffb0,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0,incomingStackWord_ffffffc8);
    _gleUpdatePolyMode(glContext);
    ((void (*)())_gleUpdateViewScissorData)(glContext,incomingFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
    _gleUpdateTextureTransform(glContext);
    clipInterpFuncPtr = PTR__gleSetClipInterpFunc_00112038;
    *(undefined **)(glContext + 0x49c8) = PTR__gleSetEyeInterpFunc_0011203c;
    *(undefined **)(glContext + 0x49cc) = clipInterpFuncPtr;
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return;
}

/* _glFlush_RevertExec @ 0x65db4 (224 bytes) */
void _glFlush_RevertExec(glContext)
  int glContext;
{
  byte glContextByte85a5;
  undefined *setClipInterpFunc;
  int rendererSlot;
  double forwardedFloatArg1;
  double fparam_1_00;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  double incomingStackWord_ffffffc8;
  double incomingStackWord_ffffffd0;
  double incomingStackWord_ffffffd8;
  
  glContextByte85a5 = *(byte *)(glContext + 0x85a5);
  if (*(short *)(glContext + 0x4a10) < 0) {
    _gleRevertSwapToPrimary(glContext);
    (**(code **)(glContext + 0x46f4))(*(undefined4 *)(glContext + 0x4688));
    rendererSlot = (uint)glContextByte85a5 * 0x2e0 + glContext;
    (**(code **)(*(int *)(rendererSlot + 0x8884) + 0x138))
              (*(undefined4 *)(rendererSlot + 0x85ac),*(undefined4 *)(glContext + 0x484c),
               *(undefined4 *)(glContext + 0x4848),0);
    forwardedFloatArg1 = (double)_gleSwitchToRenderer(glContext,(uint)glContextByte85a5);
    ((void (*)())_gleUpdateDepthRangeData)(glContext,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffffb8,
               incomingStackWord_ffffffc0,incomingStackWord_ffffffc8,incomingStackWord_ffffffd0,incomingStackWord_ffffffd8);
    _gleUpdatePolyMode(glContext);
    ((void (*)())_gleUpdateViewScissorData)(glContext,fparam_1_00,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
    _gleUpdateTextureTransform(glContext);
    setClipInterpFunc = PTR__gleSetClipInterpFunc_00112038;
    *(undefined **)(glContext + 0x49c8) = PTR__gleSetEyeInterpFunc_0011203c;
    *(undefined **)(glContext + 0x49cc) = setClipInterpFunc;
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return;
}

/* _glGenRenderbuffersEXT_Exec @ 0x65e94 (236 bytes) */
void _glGenRenderbuffersEXT_Exec(glContext, n, renderbuffers)
  int glContext;
  int n;
  int *renderbuffers;
{
  undefined4 glErrorCode;
  int nameValue;
  int loopIndex;
  int sharedStateThenFirstName;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < n) {
      sharedStateThenFirstName = *(int *)(glContext + 0x5148);
      if (*(char *)(sharedStateThenFirstName + 0x8024) != '\0') {
        _pthread_mutex_lock(sharedStateThenFirstName + 0x8028);
        sharedStateThenFirstName = *(int *)(glContext + 0x5148);
      }
      sharedStateThenFirstName = _gleGenHashNames(((unsigned char *)0x00001004) + sharedStateThenFirstName,n);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (sharedStateThenFirstName == 0) {
        return;
      }
      loopIndex = 0;
      if (n < 1) {
        return;
      }
      do {
        nameValue = loopIndex + sharedStateThenFirstName;
        loopIndex = loopIndex + 1;
        *renderbuffers = nameValue;
        renderbuffers = renderbuffers + 1;
        n = n + -1;
      } while (n != 0);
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

/* _glDeleteRenderbuffersEXT_Exec_body @ 0x65f84 (440 bytes) */
void _glDeleteRenderbuffersEXT_Exec_body(glContext, n, renderbuffers)
  int glContext;
  int n;
  int *renderbuffers;
{
  undefined4 glErrorCode;
  int attachedObject;
  int hashObject;
  int framebufferObject;
  int *attachmentObjects;
  undefined *renderbufferHashTable;
  int boundRenderbufferName;
  uint loopIndex;
  int renderbufferName;
  int *cursor;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < n) {
      renderbufferHashTable = (undefined *)0x0;
      attachmentObjects = (int *)0x0;
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      framebufferObject = *(int *)(glContext + 0x744c);
      if (framebufferObject != 0) {
        attachmentObjects = (int *)(framebufferObject + 0xd4);
        renderbufferHashTable = ((unsigned char *)0x00001004) + *(int *)(glContext + 0x5148);
      }
      boundRenderbufferName = 0;
      if (*(int *)(glContext + 0x7448) != 0) {
        boundRenderbufferName = *(int *)(*(int *)(glContext + 0x7448) + 4);
      }
      if (0 < n) {
        do {
          renderbufferName = *renderbuffers;
          renderbuffers = renderbuffers + 1;
          if (renderbufferName != 0) {
            if (renderbufferName == boundRenderbufferName) {
              _gleBindRenderbuffer(glContext,0);
            }
            if ((framebufferObject != 0) && (hashObject = _gleLookupHashObject(renderbufferHashTable,renderbufferName), hashObject != 0)) {
              loopIndex = 0;
              cursor = attachmentObjects;
              do {
                attachedObject = *cursor;
                cursor = cursor + 1;
                if (hashObject == attachedObject) {
                  _gleFramebufferTexture(glContext,loopIndex,0,0,0,0,0);
                }
                loopIndex = loopIndex + 1;
              } while (loopIndex < 6);
            }
            _gleDeleteHashNameAndObject(glContext,((unsigned char *)0x00001004) + *(int *)(glContext + 0x5148),renderbufferName);
          }
          n = n + -1;
        } while (n != 0);
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glBindRenderbufferEXT_Exec @ 0x6613c (208 bytes) */
void _glBindRenderbufferEXT_Exec(glContext, target, renderbuffer)
  int glContext;
  int target;
  undefined4 renderbuffer;
{
  undefined4 glErrorCode;
  int sharedMutex;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8d41) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        sharedMutex = *(int *)(glContext + 0x5148) + 0x8028;
        _pthread_mutex_lock(sharedMutex);
        _gleBindRenderbuffer(glContext,renderbuffer);
        _pthread_mutex_unlock(sharedMutex);
        return;
      }
      _gleBindRenderbuffer(glContext,renderbuffer);
      return;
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

/* _glRenderbufferStorageEXT_Exec @ 0x6620c (460 bytes) */
void _glRenderbufferStorageEXT_Exec(glContext, target, internalformat, width, height)
  int glContext;
  int target;
  uint internalformat;
  uint width;
  uint height;
{
  bool formatOutOfRange;
  undefined4 glErrorCode;
  int sharedStateMutex;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target != 0x8d41) goto errorInvalidEnum;
    if (*(int *)(glContext + 0x7448) != 0) {
      if (((((int)width < 0) || ((int)height < 0)) ||
          (*(uint *)(*(int *)(glContext + 0x468c) + 0xc) < width)) ||
         (*(uint *)(*(int *)(glContext + 0x468c) + 0x10) < height)) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      if (internalformat < 0x805c) {
        if (0x804e < internalformat) goto storeRenderbufferStorage;
        if (internalformat < 0x1903) {
          if (0x1900 < internalformat) goto storeRenderbufferStorage;
          formatOutOfRange = 1 < internalformat - 3;
          goto testFormatOutOfRange;
        }
        if ((0x1906 < internalformat) && ((internalformat < 0x1909 || (internalformat == 0x2a10)))) goto storeRenderbufferStorage;
      }
      else {
        if (internalformat < 0x8816) {
          if (0x8813 < internalformat) goto storeRenderbufferStorage;
          formatOutOfRange = 2 < internalformat - 0x81a5;
        }
        else {
          if (internalformat < 0x881a) goto errorInvalidEnum;
          if (internalformat < 0x881c) goto storeRenderbufferStorage;
          formatOutOfRange = 3 < internalformat - 0x8d46;
        }
testFormatOutOfRange:
        if (!formatOutOfRange) {
storeRenderbufferStorage:
          if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
            _gleRenderbufferStorage(glContext,0x8d41,internalformat,width,height);
            return;
          }
          sharedStateMutex = *(int *)(glContext + 0x5148) + 0x8028;
          _pthread_mutex_lock(sharedStateMutex);
          _gleRenderbufferStorage(glContext,0x8d41,internalformat,width,height);
          _pthread_mutex_unlock(sharedStateMutex);
          return;
        }
      }
errorInvalidEnum:
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glIsRenderbufferEXT_Exec @ 0x663d8 (168 bytes) */
int _glIsRenderbufferEXT_Exec(glContext, renderbuffer)
  int glContext;
  undefined4 renderbuffer;
{
  int sharedStateThenRenderbufferObject;
  bool isRenderbuffer;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenRenderbufferObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenRenderbufferObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenRenderbufferObject + 0x8028);
      sharedStateThenRenderbufferObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenRenderbufferObject = _gleLookupHashObject(((unsigned char *)0x00001004) + sharedStateThenRenderbufferObject,renderbuffer);
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    isRenderbuffer = sharedStateThenRenderbufferObject != 0;
  }
  else {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
    isRenderbuffer = false;
  }
  return isRenderbuffer;
}

/* _glGetRenderbufferParameterivEXT_Exec @ 0x66480 (516 bytes) */
void _glGetRenderbufferParameterivEXT_Exec(glContext, target, pname, params)
  int glContext;
  int target;
  int pname;
  uint *params;
{
  byte glContextByte85a8;
  undefined4 glErrorCode;
  int textureSizeQueryPname;
  int renderbufferObjectThenRendererSlot;
  uint parameterValue;
  int queriedFormat [5];
  
  renderbufferObjectThenRendererSlot = *(int *)(glContext + 0x7448);
  if (-1 < *(short *)(glContext + 0x4a10)) {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  if (target != 0x8d41) {
switchD_00066504_caseD_8d45:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
    goto storeGlErrorAndReturn;
  }
  if (renderbufferObjectThenRendererSlot == 0) goto errorInvalidOperation;
  switch(pname) {
  case 0x8d42:
    parameterValue = (uint)*(ushort *)(renderbufferObjectThenRendererSlot + 0xd8);
    break;
  case 0x8d43:
    parameterValue = (uint)*(ushort *)(renderbufferObjectThenRendererSlot + 0xda);
    break;
  case 0x8d44:
    renderbufferObjectThenRendererSlot = (uint)*(byte *)(glContext + 0x85a8) * 4 + renderbufferObjectThenRendererSlot;
    (**(code **)(glContext + 0x479c))
              (*(undefined4 *)(glContext + 0x4688),*(undefined4 *)(renderbufferObjectThenRendererSlot + 0x10),0,0,((unsigned char *)0x00001003U),
               &parameterValue,renderbufferObjectThenRendererSlot);
    if (parameterValue == 0) {
      parameterValue = 0x1908;
    }
    break;
  default:
    goto switchD_00066504_caseD_8d45;
  case 0x8d50:
  case 0x8d51:
  case 0x8d52:
  case 0x8d53:
    textureSizeQueryPname = pname + -0xcf4;
    glContextByte85a8 = *(byte *)(glContext + 0x85a8);
    goto queryRendererTextureSize;
  case 0x8d54:
    glContextByte85a8 = *(byte *)(glContext + 0x85a8);
    textureSizeQueryPname = 0x884a;
queryRendererTextureSize:
    (**(code **)(glContext + 0x479c))
              (*(undefined4 *)(glContext + 0x4688),*(undefined4 *)((uint)glContextByte85a8 * 4 + renderbufferObjectThenRendererSlot + 0x10),0,0
               ,textureSizeQueryPname,params);
    return;
  case 0x8d55:
    renderbufferObjectThenRendererSlot = (uint)*(byte *)(glContext + 0x85a8) * 4 + renderbufferObjectThenRendererSlot;
    (**(code **)(glContext + 0x479c))
              (*(undefined4 *)(glContext + 0x4688),*(undefined4 *)(renderbufferObjectThenRendererSlot + 0x10),0,0,((unsigned char *)0x00001003U),
               queriedFormat,renderbufferObjectThenRendererSlot);
    if (queriedFormat[0] == 0x8d47) {
      parameterValue = 4;
    }
    else {
      if (queriedFormat[0] < 0x8d48) {
        if (queriedFormat[0] == 0x8d46) {
          parameterValue = 1;
          break;
        }
      }
      else {
        if (queriedFormat[0] == 0x8d48) {
          parameterValue = 8;
          break;
        }
        if (queriedFormat[0] == 0x8d49) {
          parameterValue = 0x10;
          break;
        }
      }
      parameterValue = 0;
    }
  }
  *params = parameterValue;
  return;
}

/* _glGenFramebuffersEXT_Exec @ 0x666d4 (232 bytes) */
void _glGenFramebuffersEXT_Exec(glContext, n, framebuffers)
  int glContext;
  int n;
  int *framebuffers;
{
  undefined4 glErrorCode;
  int nameValue;
  int loopIndex;
  int sharedStateThenFirstName;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < n) {
      sharedStateThenFirstName = *(int *)(glContext + 0x5148);
      if (*(char *)(sharedStateThenFirstName + 0x8024) != '\0') {
        _pthread_mutex_lock(sharedStateThenFirstName + 0x8028);
        sharedStateThenFirstName = *(int *)(glContext + 0x5148);
      }
      sharedStateThenFirstName = _gleGenHashNames(sharedStateThenFirstName,n);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (sharedStateThenFirstName == 0) {
        return;
      }
      loopIndex = 0;
      if (n < 1) {
        return;
      }
      do {
        nameValue = loopIndex + sharedStateThenFirstName;
        loopIndex = loopIndex + 1;
        *framebuffers = nameValue;
        framebuffers = framebuffers + 1;
        n = n + -1;
      } while (n != 0);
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

/* _glDeleteFramebuffersEXT_Exec @ 0x667bc (280 bytes) */
void _glDeleteFramebuffersEXT_Exec(glContext, n, framebuffers)
  int glContext;
  int n;
  int *framebuffers;
{
  undefined4 glErrorCode;
  int boundFramebufferName;
  int framebufferName;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < n) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      boundFramebufferName = 0;
      if (*(int *)(glContext + 0x744c) != 0) {
        boundFramebufferName = *(int *)(*(int *)(glContext + 0x744c) + 4);
      }
      if (0 < n) {
        do {
          framebufferName = *framebuffers;
          framebuffers = framebuffers + 1;
          if (framebufferName != 0) {
            if (framebufferName == boundFramebufferName) {
              _gleBindFramebuffer(glContext,0);
            }
            _gleDeleteHashNameAndObject(glContext,*(undefined4 *)(glContext + 0x5148),framebufferName);
          }
          n = n + -1;
        } while (n != 0);
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glBindFramebufferEXT_Exec @ 0x668d4 (208 bytes) */
void _glBindFramebufferEXT_Exec(glContext, target, framebuffer)
  int glContext;
  int target;
  undefined4 framebuffer;
{
  undefined4 glErrorCode;
  int sharedStateMutex;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8d40) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        sharedStateMutex = *(int *)(glContext + 0x5148) + 0x8028;
        _pthread_mutex_lock(sharedStateMutex);
        _gleBindFramebuffer(glContext,framebuffer);
        _pthread_mutex_unlock(sharedStateMutex);
        return;
      }
      _gleBindFramebuffer(glContext,framebuffer);
      return;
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

/* _glFramebufferTexture1DEXT_Exec @ 0x669a4 (440 bytes) */
void _glFramebufferTexture1DEXT_Exec(glContext, target, attachment, textarget, texture, level)
  int glContext;
  int target;
  int attachment;
  int textarget;
  int texture;
  uint level;
{
  undefined4 glErrorCode;
  uint attachmentIndex;
  int textureObject;
  undefined4 attachmentType;
  
  textureObject = 0;
  attachmentType = 0;
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target != 0x8d40) {
errorInvalidEnum:
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(glContext + 0x744c) != 0) {
      if (textarget != 0xde0) goto errorInvalidEnum;
      if (((int)level < 0) ||
         (0x1fU - LZCOUNT((uint)*(ushort *)(*(int *)(glContext + 0x468c) + 0xbc)) < level)) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      if (attachment == 0x8d00) {
        attachmentIndex = 4;
      }
      else if (attachment == 0x8d20) {
        attachmentIndex = 5;
      }
      else {
        attachmentIndex = attachment - 0x8ce0;
        if (*(uint *)(*(int *)(glContext + 0x468c) + 0x18) <= attachmentIndex) goto errorInvalidEnum;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (texture == 0) {
attachTextureToFramebuffer:
        _gleFramebufferTexture(glContext,attachmentIndex,attachmentType,textureObject,0,level,0);
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
          return;
        }
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        return;
      }
      textureObject = _gleLookupHashObject(*(int *)(glContext + 0x5148) + 0x2008,texture);
      if (textureObject != 0) {
        attachmentType = 4;
        goto attachTextureToFramebuffer;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glFramebufferTexture2DEXT_Exec @ 0x66b5c (544 bytes) */
void _glFramebufferTexture2DEXT_Exec(glContext, target, attachment, textarget, texture, level)
  int glContext;
  int target;
  int attachment;
  uint textarget;
  int texture;
  uint level;
{
  undefined4 glErrorCode;
  undefined4 attachmentKind;
  uint attachmentIndex;
  int textureObject;
  int face;
  
  textureObject = 0;
  face = 0;
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target != 0x8d40) goto errorInvalidEnum;
    if (*(int *)(glContext + 0x744c) != 0) {
      if (-1 < (int)level) {
        if (attachment == 0x8d00) {
          attachmentIndex = 4;
        }
        else if (attachment == 0x8d20) {
          attachmentIndex = 5;
        }
        else {
          attachmentIndex = attachment - 0x8ce0;
          if (*(uint *)(*(int *)(glContext + 0x468c) + 0x18) <= attachmentIndex) goto errorInvalidEnum;
        }
        if (textarget == 0x84f5) {
          if (level == 0) {
            attachmentKind = 2;
lockAndLookupTexture:
            if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
              _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
            }
            if ((texture == 0) ||
               (textureObject = _gleLookupHashObject(*(int *)(glContext + 0x5148) + 0x2008,texture),
               textureObject != 0)) {
              _gleFramebufferTexture(glContext,attachmentIndex,attachmentKind,textureObject,face,level,0);
              if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
                return;
              }
              _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
              return;
            }
            if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
              _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
            }
            goto errorInvalidOperation;
          }
        }
        else if (textarget < 0x84f6) {
          if (textarget != 0xde1) {
errorInvalidEnum:
            if (*(int *)(glContext + 0x7574) != 0) {
              return;
            }
            glErrorCode = 0x500;
            goto storeGlErrorAndReturn;
          }
          attachmentKind = 3;
          if (level <= 0x1fU - LZCOUNT((uint)*(ushort *)(*(int *)(glContext + 0x468c) + 0xbc)))
          goto lockAndLookupTexture;
        }
        else {
          if (5 < textarget - 0x8515) goto errorInvalidEnum;
          if (level <= 0x1fU - LZCOUNT((uint)*(ushort *)(*(int *)(glContext + 0x468c) + 0xc2))) {
            face = textarget - 0x8515;
            attachmentKind = 0;
            goto lockAndLookupTexture;
          }
        }
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
  }
errorInvalidOperation:
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glFramebufferTexture3DEXT_Exec @ 0x66d7c (460 bytes) */
void _glFramebufferTexture3DEXT_Exec(glContext, target, attachment, textarget, texture, level, zoffset)
  int glContext;
  int target;
  int attachment;
  int textarget;
  int texture;
  uint level;
  int zoffset;
{
  undefined4 glErrorCode;
  uint maxTexture3DSizeThenAttachmentIndex;
  int textureObject;
  undefined4 hasTextureObject;
  
  textureObject = 0;
  hasTextureObject = 0;
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8d40) {
      if (*(int *)(glContext + 0x744c) == 0) goto errorInvalidOperation;
      if (textarget == 0x806f) {
        if (-1 < (int)level) {
          maxTexture3DSizeThenAttachmentIndex = (uint)*(ushort *)(*(int *)(glContext + 0x468c) + 0xbe);
          if ((level <= 0x1fU - LZCOUNT(maxTexture3DSizeThenAttachmentIndex)) && (zoffset < (int)maxTexture3DSizeThenAttachmentIndex)) {
            if (attachment == 0x8d00) {
              maxTexture3DSizeThenAttachmentIndex = 4;
            }
            else if (attachment == 0x8d20) {
              maxTexture3DSizeThenAttachmentIndex = 5;
            }
            else {
              maxTexture3DSizeThenAttachmentIndex = attachment - 0x8ce0;
              if (*(uint *)(*(int *)(glContext + 0x468c) + 0x18) <= maxTexture3DSizeThenAttachmentIndex) goto errorInvalidEnum;
            }
            if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
              _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
            }
            if (texture == 0) {
attachTextureToFramebuffer:
              _gleFramebufferTexture(glContext,maxTexture3DSizeThenAttachmentIndex,hasTextureObject,textureObject,0,level,zoffset);
              if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
                return;
              }
              _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
              return;
            }
            textureObject = _gleLookupHashObject(*(int *)(glContext + 0x5148) + 0x2008,texture);
            if (textureObject != 0) {
              hasTextureObject = 1;
              goto attachTextureToFramebuffer;
            }
            if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
              _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
            }
            goto errorInvalidOperation;
          }
        }
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
    }
errorInvalidEnum:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
  }
  else {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glFramebufferRenderbufferEXT_Exec_body @ 0x66f4c (420 bytes) */
void _glFramebufferRenderbufferEXT_Exec_body(glContext, target, attachment, renderbuffertarget, renderbuffer)
  int glContext;
  int target;
  int attachment;
  int renderbuffertarget;
  int renderbuffer;
{
  undefined4 glErrorCode;
  uint attachmentIndex;
  int textureObject;
  undefined4 attachmentKind;
  
  textureObject = 0;
  attachmentKind = 0;
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((target != 0x8d40) || ((renderbuffer != 0 && (renderbuffertarget != 0x8d41)))) {
errorInvalidEnum:
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(glContext + 0x744c) != 0) {
      if (attachment == 0x8d00) {
        attachmentIndex = 4;
      }
      else if (attachment == 0x8d20) {
        attachmentIndex = 5;
      }
      else {
        attachmentIndex = attachment - 0x8ce0;
        if (*(uint *)(*(int *)(glContext + 0x468c) + 0x18) <= attachmentIndex) goto errorInvalidEnum;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (renderbuffer == 0) {
attachRenderbufferToFramebuffer:
        _gleFramebufferTexture(glContext,attachmentIndex,attachmentKind,textureObject,0,0,0);
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
          return;
        }
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        return;
      }
      textureObject = _gleLookupHashObject(((unsigned char *)0x00001004) + *(int *)(glContext + 0x5148),renderbuffer);
      if (textureObject != 0) {
        attachmentKind = 0x2000;
        goto attachRenderbufferToFramebuffer;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glIsFramebufferEXT_Exec @ 0x670f0 (164 bytes) */
int _glIsFramebufferEXT_Exec(glContext, framebuffer)
  int glContext;
  undefined4 framebuffer;
{
  int sharedStateThenFramebufferObject;
  bool objectExists;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenFramebufferObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenFramebufferObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenFramebufferObject + 0x8028);
      sharedStateThenFramebufferObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenFramebufferObject = _gleLookupHashObject(sharedStateThenFramebufferObject,framebuffer);
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    objectExists = sharedStateThenFramebufferObject != 0;
  }
  else {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
    objectExists = false;
  }
  return objectExists;
}

/* _glCheckFramebufferStatusEXT_Exec @ 0x67194 (216 bytes) */
undefined4 _glCheckFramebufferStatusEXT_Exec(int glContext,int target,undefined4 forwardedArg3,undefined4 forwardedArg4,undefined4 forwardedArg5,undefined4 forwardedArg6,undefined4 forwardedArg7,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  undefined4 glErrorCode;
  undefined4 framebufferStatus;
  int framebufferObject;
  double f1AfterCall;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8d40) {
      framebufferObject = *(int *)(glContext + 0x744c);
      if (framebufferObject == 0) {
        return 0x8cd5;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
        framebufferObject = *(int *)(glContext + 0x744c);
        forwardedFloatArg1 = f1AfterCall;
      }
      framebufferStatus = ((int (*)())_gleCheckFramebufferStatus)(glContext,framebufferObject + 0x10,forwardedArg3,forwardedArg4,forwardedArg5,forwardedArg6,forwardedArg7,forwardedFloatArg1,
                         forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        return framebufferStatus;
      }
      return framebufferStatus;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return 0;
    }
    glErrorCode = 0x500;
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return 0;
    }
    glErrorCode = 0x502;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return 0;
}

/* _glGetFramebufferAttachmentParameterivEXT_Exec @ 0x6726c (452 bytes) */
void _glGetFramebufferAttachmentParameterivEXT_Exec(glContext, target, attachment, pname, params)
  int glContext;
  int target;
  int attachment;
  uint pname;
  int *params;
{
  undefined4 glErrorCode;
  int attachedObject;
  uint attachmentIndex;
  int framebufferStateThenParamValue;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8d40) {
      if (*(int *)(glContext + 0x744c) == 0) goto errorInvalidOperation;
      framebufferStateThenParamValue = *(int *)(glContext + 0x744c) + 0x10;
      if (attachment == 0x8d00) {
        attachmentIndex = 4;
      }
      else if (attachment == 0x8d20) {
        attachmentIndex = 5;
      }
      else {
        attachmentIndex = attachment - 0x8ce0;
        if (*(uint *)(*(int *)(glContext + 0x468c) + 0x18) <= attachmentIndex) goto errorInvalidEnum;
      }
      attachedObject = *(int *)(attachmentIndex * 4 + framebufferStateThenParamValue + 0xc4);
      if (pname == 0x8cd0) {
        if (attachedObject == 0) {
          *params = 0;
          return;
        }
        if ((*(ushort *)(attachedObject + 0x34) & 0x3c00) == 0x2000) {
          framebufferStateThenParamValue = 0x8d41;
        }
        else {
          framebufferStateThenParamValue = 0x1702;
        }
storeAttachmentParameter:
        *params = framebufferStateThenParamValue;
        return;
      }
      if (pname == 0x8cd1) {
        framebufferStateThenParamValue = 0;
        if (attachedObject != 0) {
          framebufferStateThenParamValue = *(int *)(attachedObject + 4);
        }
        goto storeAttachmentParameter;
      }
      if ((attachedObject != 0) && ((*(ushort *)(attachedObject + 0x34) & 0x3c00) != 0x2000)) {
        if (pname == 0x8cd3) {
          if ((*(ushort *)(attachedObject + 0x34) & 0xf) == 0) {
            *params = *(int *)(attachmentIndex * 0x18 + framebufferStateThenParamValue + 0x24) + 0x8515;
            return;
          }
          framebufferStateThenParamValue = 0;
          goto storeAttachmentParameter;
        }
        if (pname < 0x8cd4) {
          if (pname == 0x8cd2) {
            framebufferStateThenParamValue = *(int *)(attachmentIndex * 0x18 + framebufferStateThenParamValue + 0x28);
            goto storeAttachmentParameter;
          }
        }
        else if (pname == 0x8cd4) {
          framebufferStateThenParamValue = *(int *)(attachmentIndex * 0x18 + framebufferStateThenParamValue + 0x2c);
          goto storeAttachmentParameter;
        }
      }
    }
errorInvalidEnum:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
  }
  else {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGenerateMipmapEXT_Exec @ 0x67430 (316 bytes) */
void _glGenerateMipmapEXT_Exec(glContext, target)
  int glContext;
  uint target;
{
  int loopIndex;
  ushort validLevelBits;
  undefined4 glErrorCode;
  ushort *srcCursor;
  uint baseLevelThenRequiredLevelBits;
  int sharedStateMutex;
  int textureObject;
  
  if (target != 0x806f) {
    if (target < 0x8070) {
      if (1 < target - 0xde0) {
errorInvalidEnumTarget:
        if (*(int *)(glContext + 0x7574) == 0) {
          glErrorCode = 0x500;
storeGlErrorAndReturn:
          *(undefined4 *)(glContext + 0x7574) = glErrorCode;
        }
        return;
      }
    }
    else {
      if (target != 0x8513) goto errorInvalidEnumTarget;
      textureObject = _gleLookUpTexture2D(glContext,0x8513);
      baseLevelThenRequiredLevelBits = (int)*(short *)(textureObject + 0x60);
      if ((int)(uint)*(byte *)(textureObject + 0x87) < (int)*(short *)(textureObject + 0x60)) {
        baseLevelThenRequiredLevelBits = (uint)*(byte *)(textureObject + 0x87);
      }
      srcCursor = (ushort *)(textureObject + 0x94);
      loopIndex = 0;
      baseLevelThenRequiredLevelBits = 1 << (baseLevelThenRequiredLevelBits & 0x3f) | 1;
      do {
        validLevelBits = *srcCursor;
        srcCursor = srcCursor + 1;
        if ((validLevelBits & baseLevelThenRequiredLevelBits) != baseLevelThenRequiredLevelBits) {
          if (*(int *)(glContext + 0x7574) != 0) {
            return;
          }
          glErrorCode = 0x502;
          goto storeGlErrorAndReturn;
        }
        loopIndex = loopIndex + 1;
      } while (loopIndex < 6);
    }
  }
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
    _gleGenerateMipmap(glContext,target);
    return;
  }
  sharedStateMutex = *(int *)(glContext + 0x5148) + 0x8028;
  _pthread_mutex_lock(sharedStateMutex);
  _gleGenerateMipmap(glContext,target);
  _pthread_mutex_unlock(sharedStateMutex);
  return;
}

/* _glFogf_ListExec @ 0x6756c (44 bytes) */
int _glFogf_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  ((void (*)())_glFogf_Exec)(glContext,*recordedArgs,(double)GH_U2F((unsigned int)(recordedArgs[1])));
  return 8;
}

