#include "decls.h"

/* _glVertexAttrib4fvARB_CompExec @ 0xaf310 (64 bytes) */
void _glVertexAttrib4fvARB_CompExec(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 v;
{
  _glVertexAttrib4fvARB_Comp(glContext,index,v);
  _glVertexAttrib4fvARB_Exec(glContext,index,v);
  return;
}

/* _glVertexAttrib4fvARB_ListExec @ 0xaf350 (48 bytes) */
int _glVertexAttrib4fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glVertexAttrib4fvARB_Exec(glContext,*listRecord,listRecord + 1);
  return 0x14;
}

/* _glVertexAttrib4dvARB_Exec @ 0xaf380 (188 bytes) */
double _glVertexAttrib4dvARB_Exec(glContext, index, v, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11)
  int glContext;
  uint index;
  double *v;
  int pad1;
  int pad2;
  int pad3;
  int pad4;
  int pad5;
  int pad6;
  int pad7;
  int pad8;
  int pad9;
  int pad10;
  int pad11;

{
  int attribRecord;
  code *UNRECOVERED_JUMPTABLE;
  
  if (index < 0x10) {
    if (index != 0) {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (float)*v;
      *(float *)(attribRecord + 0x1a4) = (float)v[1];
      *(float *)(attribRecord + 0x1a8) = (float)v[2];
      *(float *)(attribRecord + 0x1ac) = (float)v[3];
      return;
    }
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      UNRECOVERED_JUMPTABLE = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,index,v,0,0,*(int *)(glContext + 0x4858),(double)(float)*v,(double)(float)v[1],(double)(float)v[2],(double)(float)v[3]);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib4dvARB_Comp @ 0xaf43c (116 bytes) */
int _glVertexAttrib4dvARB_Comp(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined8 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4dvARB_ListExec_00110498,0x24);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = index;
    *(undefined8 *)(listRecord + 1) = *v;
    *(undefined8 *)(listRecord + 3) = v[1];
    *(undefined8 *)(listRecord + 5) = v[2];
    *(undefined8 *)(listRecord + 7) = v[3];
  }
  return listRecord;
}

/* _glVertexAttrib4dvARB_CompExec @ 0xaf4b0 (64 bytes) */
void _glVertexAttrib4dvARB_CompExec(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 v;
{
  ((int (*)())_glVertexAttrib4dvARB_Comp)(glContext,index,v);
  ((double (*)())_glVertexAttrib4dvARB_Exec)(glContext,index,v);
  return;
}

/* _glVertexAttrib4dvARB_ListExec @ 0xaf4f0 (48 bytes) */
int _glVertexAttrib4dvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((double (*)())_glVertexAttrib4dvARB_Exec)(glContext,*listRecord,listRecord + 1);
  return 0x24;
}

/* _glVertexAttrib4NbvARB_Exec @ 0xaf520 (484 bytes) */
double _glVertexAttrib4NbvARB_Exec(glContext, index, v)
  int glContext;
  uint index;
  char *v;
{
  double intToDoubleBias;
  float channelScale;
  float channelBias;
  int attribRecord;
  undefined4 incomingR6;
  undefined4 incomingR7;
  code *vertexFunc;
  
  channelBias = FLOAT_00108e64;
  channelScale = FLOAT_00108e60;
  intToDoubleBias = DOUBLE_00108d58;
  if (index < 0x10) {
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,v,incomingR6,incomingR7,*(int *)(glContext + 0x4858),&picBasePlus0x60000_glVertexAttrib4NbvARB_Exec,0x43300000,
                (double)((float)((double)CONCAT44(0x43300000,(int)*v ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e60 + FLOAT_00108e64),
                (double)((float)((double)CONCAT44(0x43300000,(int)v[1] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e60 + FLOAT_00108e64),
                (double)((float)((double)CONCAT44(0x43300000,(int)v[2] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e60 + FLOAT_00108e64),
                (double)((float)((double)CONCAT44(0x43300000,(int)v[3] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e60 + FLOAT_00108e64));
    }
    else {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) =
           (float)((double)CONCAT44(0x43300000,(int)*v ^ 0x80000000) - DOUBLE_00108d58) *
           FLOAT_00108e60 + FLOAT_00108e64;
      *(float *)(attribRecord + 0x1a4) =
           (float)((double)CONCAT44(0x43300000,(int)v[1] ^ 0x80000000) - intToDoubleBias) * channelScale +
           channelBias;
      *(float *)(attribRecord + 0x1a8) =
           (float)((double)CONCAT44(0x43300000,(int)v[2] ^ 0x80000000) - intToDoubleBias) * channelScale +
           channelBias;
      *(float *)(attribRecord + 0x1ac) =
           (float)((double)CONCAT44(0x43300000,(int)v[3] ^ 0x80000000) - intToDoubleBias) * channelScale +
           channelBias;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib4NbvARB_Comp @ 0xaf704 (116 bytes) */
int _glVertexAttrib4NbvARB_Comp(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined1 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4NbvARB_ListExec_0011047c,8);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = index;
    *(undefined1 *)(listRecord + 1) = *v;
    *(undefined1 *)((int)listRecord + 5) = v[1];
    *(undefined1 *)((int)listRecord + 6) = v[2];
    *(undefined1 *)((int)listRecord + 7) = v[3];
  }
  return listRecord;
}

/* _glVertexAttrib4NbvARB_CompExec @ 0xaf778 (64 bytes) */
void _glVertexAttrib4NbvARB_CompExec(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 v;
{
  ((int (*)())_glVertexAttrib4NbvARB_Comp)(glContext,index,v);
  ((double (*)())_glVertexAttrib4NbvARB_Exec)(glContext,index,v);
  return;
}

/* _glVertexAttrib4NbvARB_ListExec @ 0xaf7b8 (48 bytes) */
int _glVertexAttrib4NbvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((double (*)())_glVertexAttrib4NbvARB_Exec)(glContext,*listRecord,listRecord + 1);
  return 8;
}

/* _glVertexAttrib4NsvARB_Exec @ 0xaf7e8 (452 bytes) */
double _glVertexAttrib4NsvARB_Exec(glContext, index, v)
  int glContext;
  uint index;
  short *v;
{
  double intToDoubleBias;
  float channelScale;
  float channelBias;
  int attribSlotBase;
  undefined4 incomingR6;
  undefined4 incomingR7;
  code *vertexFunc;
  
  channelBias = FLOAT_00108e74;
  channelScale = FLOAT_00108e70;
  intToDoubleBias = DOUBLE_00108d58;
  if (index < 0x10) {
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,v,incomingR6,incomingR7,*(int *)(glContext + 0x4858),&picBasePlus0x60000_glVertexAttrib4NsvARB_Exec,
                (double)((float)((double)CONCAT44(0x43300000,(int)*v ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e70 + FLOAT_00108e74),
                (double)((float)((double)CONCAT44(0x43300000,(int)v[1] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e70 + FLOAT_00108e74),
                (double)((float)((double)CONCAT44(0x43300000,(int)v[2] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e70 + FLOAT_00108e74),
                (double)((float)((double)CONCAT44(0x43300000,(int)v[3] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e70 + FLOAT_00108e74));
    }
    else {
      attribSlotBase = glContext + index * 0x10;
      *(float *)(attribSlotBase + 0x1a0) =
           (float)((double)CONCAT44(0x43300000,(int)*v ^ 0x80000000) - DOUBLE_00108d58) *
           FLOAT_00108e70 + FLOAT_00108e74;
      *(float *)(attribSlotBase + 0x1a4) =
           (float)((double)CONCAT44(0x43300000,(int)v[1] ^ 0x80000000) - intToDoubleBias) * channelScale +
           channelBias;
      *(float *)(attribSlotBase + 0x1a8) =
           (float)((double)CONCAT44(0x43300000,(int)v[2] ^ 0x80000000) - intToDoubleBias) * channelScale +
           channelBias;
      *(float *)(attribSlotBase + 0x1ac) =
           (float)((double)CONCAT44(0x43300000,(int)v[3] ^ 0x80000000) - intToDoubleBias) * channelScale +
           channelBias;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib4NsvARB_Comp @ 0xaf9ac (116 bytes) */
int _glVertexAttrib4NsvARB_Comp(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined2 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4NsvARB_ListExec_00110478,0xc);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = index;
    *(undefined2 *)(listRecord + 1) = *v;
    *(undefined2 *)((int)listRecord + 6) = v[1];
    *(undefined2 *)(listRecord + 2) = v[2];
    *(undefined2 *)((int)listRecord + 10) = v[3];
  }
  return listRecord;
}

/* _glVertexAttrib4NsvARB_CompExec @ 0xafa20 (64 bytes) */
void _glVertexAttrib4NsvARB_CompExec(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 v;
{
  ((int (*)())_glVertexAttrib4NsvARB_Comp)(glContext,index,v);
  ((double (*)())_glVertexAttrib4NsvARB_Exec)(glContext,index,v);
  return;
}

/* _glVertexAttrib4NsvARB_ListExec @ 0xafa60 (48 bytes) */
int _glVertexAttrib4NsvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((double (*)())_glVertexAttrib4NsvARB_Exec)(glContext,*listRecord,listRecord + 1);
  return 0xc;
}

/* _glVertexAttrib4NivARB_Exec @ 0xafa90 (452 bytes) */
double _glVertexAttrib4NivARB_Exec(glContext, index, v)
  int glContext;
  uint index;
  uint *v;
{
  double intToDoubleBias;
  float channelScale;
  float channelBias;
  int attribRecord;
  undefined4 incomingR6;
  undefined4 incomingR7;
  code *vertexFunc;
  
  channelBias = FLOAT_00108e6c;
  channelScale = FLOAT_00108e68;
  intToDoubleBias = DOUBLE_00108d58;
  if (index < 0x10) {
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,v,incomingR6,incomingR7,*(int *)(glContext + 0x4858),v[2] ^ 0x80000000,
                (double)((float)((double)CONCAT44(0x43300000,*v ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e68 + FLOAT_00108e6c),
                (double)((float)((double)CONCAT44(0x43300000,v[1] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e68 + FLOAT_00108e6c),
                (double)((float)((double)CONCAT44(0x43300000,v[2] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e68 + FLOAT_00108e6c),
                (double)((float)((double)CONCAT44(0x43300000,v[3] ^ 0x80000000) -
                                DOUBLE_00108d58) * FLOAT_00108e68 + FLOAT_00108e6c));
    }
    else {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) =
           (float)((double)CONCAT44(0x43300000,*v ^ 0x80000000) - DOUBLE_00108d58) *
           FLOAT_00108e68 + FLOAT_00108e6c;
      *(float *)(attribRecord + 0x1a4) =
           (float)((double)CONCAT44(0x43300000,v[1] ^ 0x80000000) - intToDoubleBias) * channelScale + channelBias;
      *(float *)(attribRecord + 0x1a8) =
           (float)((double)CONCAT44(0x43300000,v[2] ^ 0x80000000) - intToDoubleBias) * channelScale + channelBias;
      *(float *)(attribRecord + 0x1ac) =
           (float)((double)CONCAT44(0x43300000,v[3] ^ 0x80000000) - intToDoubleBias) * channelScale + channelBias;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib4NivARB_Comp @ 0xafc54 (116 bytes) */
int _glVertexAttrib4NivARB_Comp(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4NivARB_ListExec_00110474,0x14);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = index;
    listRecord[1] = *v;
    listRecord[2] = v[1];
    listRecord[3] = v[2];
    listRecord[4] = v[3];
  }
  return listRecord;
}

/* _glVertexAttrib4NivARB_CompExec @ 0xafcc8 (64 bytes) */
void _glVertexAttrib4NivARB_CompExec(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 v;
{
  ((int (*)())_glVertexAttrib4NivARB_Comp)(glContext,index,v);
  ((double (*)())_glVertexAttrib4NivARB_Exec)(glContext,index,v);
  return;
}

/* _glVertexAttrib4NivARB_ListExec @ 0xafd08 (48 bytes) */
int _glVertexAttrib4NivARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((double (*)())_glVertexAttrib4NivARB_Exec)(glContext,*listRecord,listRecord + 1);
  return 0x14;
}

/* _glVertexAttrib4NubvARB_Exec @ 0xafd38 (432 bytes) */
double _glVertexAttrib4NubvARB_Exec(int glContext,uint index,byte *v)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float channelScale;
  undefined4 incomingR6;
  int vertexWriteCursor;
  int attribRecord;
  code *vertexFunc;
  
  channelScale = FLOAT_00108e78;
  if (index < 0x10) {
    if (index == 0) {
      vertexWriteCursor = *(int *)(glContext + 0x4858);
      vertexFunc = *(code **)(glContext + 0x4884);
      if (vertexWriteCursor == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,v,incomingR6,vertexWriteCursor,vertexWriteCursor,(uint)v[2],v[1] | 0x4b000000,
                (double)((GH_U2F((unsigned int)((*v | 0x4b000000))) - 8388608.0) * FLOAT_00108e78),
                (double)((GH_U2F((unsigned int)((v[1] | 0x4b000000))) - 8388608.0) * FLOAT_00108e78),
                (double)((GH_U2F((unsigned int)((v[2] | 0x4b000000))) - 8388608.0) * FLOAT_00108e78),
                (double)((GH_U2F((unsigned int)((v[3] | 0x4b000000))) - 8388608.0) * FLOAT_00108e78));
    }
    else {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (GH_U2F((unsigned int)((*v | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
      *(float *)(attribRecord + 0x1a4) = (GH_U2F((unsigned int)((v[1] | 0x4b000000))) - 8388608.0) * channelScale;
      *(float *)(attribRecord + 0x1a8) = (GH_U2F((unsigned int)((v[2] | 0x4b000000))) - 8388608.0) * channelScale;
      *(float *)(attribRecord + 0x1ac) = (GH_U2F((unsigned int)((v[3] | 0x4b000000))) - 8388608.0) * channelScale;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib4NubvARB_Comp @ 0xafee8 (116 bytes) */
int _glVertexAttrib4NubvARB_Comp(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined1 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4NubvARB_ListExec_00110494,8);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = index;
    *(undefined1 *)(listRecord + 1) = *v;
    *(undefined1 *)((int)listRecord + 5) = v[1];
    *(undefined1 *)((int)listRecord + 6) = v[2];
    *(undefined1 *)((int)listRecord + 7) = v[3];
  }
  return listRecord;
}

/* _glVertexAttrib4NubvARB_CompExec @ 0xaff5c (64 bytes) */
void _glVertexAttrib4NubvARB_CompExec(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 v;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  
  ((int (*)())_glVertexAttrib4NubvARB_Comp)(glContext,index,v);
  ((double (*)())_glVertexAttrib4NubvARB_Exec)(glContext,index,v,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4);
  return;
}

/* _glVertexAttrib4NubvARB_ListExec @ 0xaff9c (48 bytes) */
undefined4 _glVertexAttrib4NubvARB_ListExec(undefined4 glContext,undefined4 *listRecord)
{
  double forwardedFloatArg1; double forwardedFloatArg2; double forwardedFloatArg3; double forwardedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  ((double (*)())_glVertexAttrib4NubvARB_Exec)(glContext,*listRecord,listRecord + 1,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4);
  return 8;
}

/* _glVertexAttrib4NusvARB_Exec @ 0xaffcc (432 bytes) */
double _glVertexAttrib4NusvARB_Exec(int glContext,uint index,ushort *v)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float channelScale;
  undefined4 incomingR6;
  int vertexWriteCursor;
  int attribSlotBase;
  code *vertexFunc;
  
  channelScale = FLOAT_00108e74;
  if (index < 0x10) {
    if (index == 0) {
      vertexWriteCursor = *(int *)(glContext + 0x4858);
      vertexFunc = *(code **)(glContext + 0x4884);
      if (vertexWriteCursor == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,v,incomingR6,vertexWriteCursor,vertexWriteCursor,(uint)v[2],v[1] | 0x4b000000,
                (double)((GH_U2F((unsigned int)((*v | 0x4b000000))) - 8388608.0) * FLOAT_00108e74),
                (double)((GH_U2F((unsigned int)((v[1] | 0x4b000000))) - 8388608.0) * FLOAT_00108e74),
                (double)((GH_U2F((unsigned int)((v[2] | 0x4b000000))) - 8388608.0) * FLOAT_00108e74),
                (double)((GH_U2F((unsigned int)((v[3] | 0x4b000000))) - 8388608.0) * FLOAT_00108e74));
    }
    else {
      attribSlotBase = glContext + index * 0x10;
      *(float *)(attribSlotBase + 0x1a0) = (GH_U2F((unsigned int)((*v | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
      *(float *)(attribSlotBase + 0x1a4) = (GH_U2F((unsigned int)((v[1] | 0x4b000000))) - 8388608.0) * channelScale;
      *(float *)(attribSlotBase + 0x1a8) = (GH_U2F((unsigned int)((v[2] | 0x4b000000))) - 8388608.0) * channelScale;
      *(float *)(attribSlotBase + 0x1ac) = (GH_U2F((unsigned int)((v[3] | 0x4b000000))) - 8388608.0) * channelScale;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib4NusvARB_Comp @ 0xb017c (116 bytes) */
int _glVertexAttrib4NusvARB_Comp(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined2 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4NusvARB_ListExec_00110470,0xc);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = index;
    *(undefined2 *)(listRecord + 1) = *v;
    *(undefined2 *)((int)listRecord + 6) = v[1];
    *(undefined2 *)(listRecord + 2) = v[2];
    *(undefined2 *)((int)listRecord + 10) = v[3];
  }
  return listRecord;
}

/* _glVertexAttrib4NusvARB_CompExec @ 0xb01f0 (64 bytes) */
void _glVertexAttrib4NusvARB_CompExec(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 v;
{
  double incomingFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  
  ((int (*)())_glVertexAttrib4NusvARB_Comp)(glContext,index,v);
  ((double (*)())_glVertexAttrib4NusvARB_Exec)(glContext,index,v,incomingFpr1,incomingFpr2,incomingFpr3,incomingFpr4);
  return;
}

/* _glVertexAttrib4NusvARB_ListExec @ 0xb0230 (48 bytes) */
undefined4 _glVertexAttrib4NusvARB_ListExec(undefined4 glContext,undefined4 *listRecord)
{
  double forwardedFloatArg1; double forwardedFloatArg2; double forwardedFloatArg3; double forwardedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  ((double (*)())_glVertexAttrib4NusvARB_Exec)(glContext,*listRecord,listRecord + 1,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4);
  return 0xc;
}

/* _glVertexAttrib4NuivARB_Exec @ 0xb0260 (404 bytes) */
double _glVertexAttrib4NuivARB_Exec(glContext, index, v)
  int glContext;
  uint index;
  undefined4 *v;
{
  double intToDoubleBias;
  float channelScale;
  int attribRecord;
  undefined4 incomingR6;
  undefined4 incomingR7;
  code *vertexFunc;
  
  channelScale = FLOAT_00108e6c;
  intToDoubleBias = DOUBLE_00108d70;
  if (index < 0x10) {
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,v,incomingR6,incomingR7,*(int *)(glContext + 0x4858),v[1],
                (double)((float)((double)CONCAT44(0x43300000,*v) - DOUBLE_00108d70) *
                        FLOAT_00108e6c),
                (double)((float)((double)CONCAT44(0x43300000,v[1]) - DOUBLE_00108d70) *
                        FLOAT_00108e6c),
                (double)((float)((double)CONCAT44(0x43300000,v[2]) - DOUBLE_00108d70) *
                        FLOAT_00108e6c),
                (double)((float)((double)CONCAT44(0x43300000,v[3]) - DOUBLE_00108d70) *
                        FLOAT_00108e6c));
    }
    else {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) =
           (float)((double)CONCAT44(0x43300000,*v) - DOUBLE_00108d70) * FLOAT_00108e6c;
      *(float *)(attribRecord + 0x1a4) = (float)((double)CONCAT44(0x43300000,v[1]) - intToDoubleBias) * channelScale;
      *(float *)(attribRecord + 0x1a8) = (float)((double)CONCAT44(0x43300000,v[2]) - intToDoubleBias) * channelScale;
      *(float *)(attribRecord + 0x1ac) = (float)((double)CONCAT44(0x43300000,v[3]) - intToDoubleBias) * channelScale;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib4NuivARB_Comp @ 0xb03f4 (116 bytes) */
int _glVertexAttrib4NuivARB_Comp(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4NuivARB_ListExec_0011046c,0x14)
  ;
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = index;
    listRecord[1] = *v;
    listRecord[2] = v[1];
    listRecord[3] = v[2];
    listRecord[4] = v[3];
  }
  return listRecord;
}

/* _glVertexAttrib4NuivARB_CompExec @ 0xb0468 (64 bytes) */
void _glVertexAttrib4NuivARB_CompExec(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined4 v;
{
  ((int (*)())_glVertexAttrib4NuivARB_Comp)(glContext,index,v);
  ((double (*)())_glVertexAttrib4NuivARB_Exec)(glContext,index,v);
  return;
}

/* _glVertexAttrib4NuivARB_ListExec @ 0xb04a8 (48 bytes) */
int _glVertexAttrib4NuivARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((double (*)())_glVertexAttrib4NuivARB_Exec)(glContext,*listRecord,listRecord + 1);
  return 0x14;
}

/* _glEnableVertexAttribArrayARB_Exec @ 0xb04d8 (236 bytes) */
void _glEnableVertexAttribArrayARB_Exec(glContext, index)
  int glContext;
  uint index;
{
  undefined4 glErrorCode;
  int clientState;
  uint attribMaskHigh;
  longlong attribMask;
  
  clientState = *(int *)(glContext + 0x4a60);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (index < 0x10) {
      attribMask = ___ashldi3(1,0,index);
      attribMaskHigh = (uint)((ulonglong)attribMask >> 0x20);
      *(uint *)(clientState + 0x330) = *(uint *)(clientState + 0x330) | attribMaskHigh;
      *(uint *)(clientState + 0x334) = *(uint *)(clientState + 0x334) | (uint)attribMask;
      *(undefined4 *)(glContext + 0x488c) = 0;
      *(undefined4 *)(glContext + 0x4890) = 0;
      *(uint *)(clientState + 0x350) = *(uint *)(clientState + 0x350) | attribMaskHigh;
      *(uint *)(clientState + 0x354) = *(uint *)(clientState + 0x354) | (uint)attribMask;
      if (((*(int *)(clientState + 0x344) == 0) && (*(int *)(clientState + 0x358) == 0)) &&
         (*(int *)(glContext + 0x49a0) == 0)) {
        return;
      }
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x100000;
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

/* _glDisableVertexAttribArrayARB_Exec @ 0xb05c4 (244 bytes) */
void _glDisableVertexAttribArrayARB_Exec(glContext, index)
  int glContext;
  uint index;
{
  undefined4 glErrorCode;
  int clientState;
  uint slotBitHigh;
  longlong slotBit;
  
  clientState = *(int *)(glContext + 0x4a60);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (index < 0x10) {
      slotBit = ___ashldi3(1,0,index);
      slotBitHigh = (uint)((ulonglong)slotBit >> 0x20);
      *(uint *)(clientState + 0x330) = *(uint *)(clientState + 0x330) & ~slotBitHigh;
      *(uint *)(clientState + 0x334) = *(uint *)(clientState + 0x334) & ~(uint)slotBit;
      *(undefined4 *)(glContext + 0x488c) = 0;
      *(undefined4 *)(glContext + 0x4890) = 0;
      *(uint *)(clientState + 0x350) = *(uint *)(clientState + 0x350) | slotBitHigh;
      *(uint *)(clientState + 0x354) = *(uint *)(clientState + 0x354) | (uint)slotBit;
      if (((*(int *)(clientState + 0x344) == 0) && (*(int *)(clientState + 0x358) == 0)) &&
         (*(int *)(glContext + 0x49a0) == 0)) {
        return;
      }
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x100000;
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

/* _glEnableVertexAttribARB_Exec @ 0xb06b8 (264 bytes) */
void _glEnableVertexAttribARB_Exec(glContext, attribIndex, mapTarget)
  int glContext;
  uint attribIndex;
  int mapTarget;
{
  undefined4 glErrorCode;
  int mapData;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (attribIndex < 0x10) {
      if (mapTarget == 0x8a00) {
        mapData = _gleGetMapData(glContext);
        *(uint *)(glContext + 0x74d8) = *(uint *)(glContext + 0x74d8) | 1 << (attribIndex & 0x3f);
        *(char *)(attribIndex + glContext + 0x7524) =
             (char)((unsigned char *)0x9da8)[attribIndex + mapData]<< 2;
        return;
      }
      if (mapTarget == 0x8a01) {
        mapData = _gleGetMapData(glContext);
        *(uint *)(glContext + 0x74dc) = *(uint *)(glContext + 0x74dc) | 1 << (attribIndex & 0x3f);
        *(char *)(attribIndex + glContext + 0x7564) = *(char *)(attribIndex + mapData + 0x9db8) << 2;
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
      glErrorCode = 0x501;
    }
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

/* _glEnableVertexAttribARB_Comp @ 0xb07c0 (84 bytes) */
int _glEnableVertexAttribARB_Comp(glContext, attribIndex, attribSelector)
  undefined4 glContext;
  undefined4 attribIndex;
  undefined4 attribSelector;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glEnableVertexAttribARB_ListExec_00110468,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = attribSelector;
    *listRecord = attribIndex;
  }
  return listRecord;
}

/* _glEnableVertexAttribARB_CompExec @ 0xb0814 (64 bytes) */
void _glEnableVertexAttribARB_CompExec(glContext, forwardedArg2, forwardedArg3)
  undefined4 glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  ((int (*)())_glEnableVertexAttribARB_Comp)(glContext,forwardedArg2,forwardedArg3);
  ((void (*)())_glEnableVertexAttribARB_Exec)(glContext,forwardedArg2,forwardedArg3);
  return;
}

/* _glEnableVertexAttribARB_ListExec @ 0xb0854 (44 bytes) */
int _glEnableVertexAttribARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glEnableVertexAttribARB_Exec)(glContext,*listRecord,listRecord[1]);
  return 8;
}

/* _glDisableVertexAttribARB_Exec @ 0xb0880 (192 bytes) */
void _glDisableVertexAttribARB_Exec(glContext, attribIndex, attribSet)
  int glContext;
  uint attribIndex;
  int attribSet;
{
  undefined4 glErrorCode;
  uint attribMask;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (attribIndex < 0x10) {
      if (attribSet == 0x8a00) {
        attribMask = *(uint *)(glContext + 0x74d8);
        *(undefined1 *)(attribIndex + glContext + 0x7524) = 0;
        *(uint *)(glContext + 0x74d8) =
             attribMask & (-2 << (attribIndex & 0x1f) | 0xfffffffeU >> 0x20 - (attribIndex & 0x1f));
        return;
      }
      if (attribSet == 0x8a01) {
        attribMask = *(uint *)(glContext + 0x74dc);
        *(undefined1 *)(attribIndex + glContext + 0x7564) = 0;
        *(uint *)(glContext + 0x74dc) =
             attribMask & (-2 << (attribIndex & 0x1f) | 0xfffffffeU >> 0x20 - (attribIndex & 0x1f));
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
      glErrorCode = 0x501;
    }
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

/* _glDisableVertexAttribARB_Comp @ 0xb0940 (84 bytes) */
int _glDisableVertexAttribARB_Comp(glContext, attribIndex, mapTarget)
  undefined4 glContext;
  undefined4 attribIndex;
  undefined4 mapTarget;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glDisableVertexAttribARB_ListExec_00110464,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = mapTarget;
    *listRecord = attribIndex;
  }
  return listRecord;
}

/* _glDisableVertexAttribARB_CompExec @ 0xb0994 (64 bytes) */
void _glDisableVertexAttribARB_CompExec(glContext, forwardedArg2, forwardedArg3)
  undefined4 glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  ((int (*)())_glDisableVertexAttribARB_Comp)(glContext,forwardedArg2,forwardedArg3);
  ((void (*)())_glDisableVertexAttribARB_Exec)(glContext,forwardedArg2,forwardedArg3);
  return;
}

/* _glDisableVertexAttribARB_ListExec @ 0xb09d4 (44 bytes) */
int _glDisableVertexAttribARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glDisableVertexAttribARB_Exec)(glContext,*listRecord,listRecord[1]);
  return 8;
}

/* _glIsVertexAttribEnabledARB_Exec @ 0xb0a00 (160 bytes) */
int _glIsVertexAttribEnabledARB_Exec(glContext, attribIndex, mapTarget)
  int glContext;
  uint attribIndex;
  int mapTarget;
{
  undefined4 glErrorCode;
  uint enabledMask;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (attribIndex < 0x10) {
      if (mapTarget == 0x8a00) {
        enabledMask = *(uint *)(glContext + 0x74d8);
      }
      else {
        if (mapTarget != 0x8a01) {
          if (*(int *)(glContext + 0x7574) != 0) {
            return false;
          }
          glErrorCode = 0x500;
          goto storeGlError;
        }
        enabledMask = *(uint *)(glContext + 0x74dc);
      }
      return (enabledMask & 1 << (attribIndex & 0x3f)) != 0;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return false;
    }
    glErrorCode = 0x501;
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return false;
    }
    glErrorCode = 0x502;
  }
storeGlError:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return false;
}

/* _glGetVertexAttribdvARB_Exec @ 0xb0aa0 (1104 bytes) */
void _glGetVertexAttribdvARB_Exec(glContext, index, pname, params)
  int glContext;
  uint index;
  uint pname;
  double *params;
{
  unsigned char mapSize;
  float srcComponent;
  undefined4 trueOrFalseHighWord;
  undefined4 glErrorCode;
  uint srcWord;
  float *srcCursor;
  uint *srcCursor2;
  int mapRecord;
  int remaining;
  double *lastParam;
  int mapDataThenElementsLeft;
  int remaining2;
  int clientState;
  int mapData;
  double convertedValue;
  double intToDoubleBias;
  double signedOrUnsignedBias;
  longlong indexBit;
  uint intConvertWord;
  
  if (0xf < index) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
    goto storeGlError;
  }
  if (pname == 0x8a02) {
    mapData = _gleGetMapData(glContext);
    mapSize = ((unsigned char *)0x9da8)[index + mapData];
widenByteAttribState:
    intConvertWord = (uint)(byte)mapSize;
  }
  else {
    if (pname < 0x8a03) {
      signedOrUnsignedBias = DOUBLE_00108d58;
      if (pname == 0x8624) {
        convertedValue = (double)CONCAT44(0x43300000,
                                  *(uint *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b4) ^
                                  0x80000000);
        goto storeDoubleParam;
      }
      if (pname < 0x8625) {
        if (pname == 0x8622) {
          clientState = *(int *)(glContext + 0x4a60);
          indexBit = ___ashldi3(1,0,index);
          trueOrFalseHighWord = 0x3ff00000;
          if ((*(uint *)(clientState + 0x330) & (uint)((ulonglong)indexBit >> 0x20)) == 0 &&
              (*(uint *)(clientState + 0x334) & (uint)indexBit) == 0) {
            trueOrFalseHighWord = 0;
          }
          *(undefined4 *)params = trueOrFalseHighWord;
          *(undefined4 *)((int)params + 4) = 0;
          return;
        }
        if (pname == 0x8623) {
          intConvertWord = (uint)*(short *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1ba);
flipSignBitConvert:
          intConvertWord = intConvertWord ^ 0x80000000;
          convertedValue = (double)CONCAT44(0x43300000,intConvertWord);
          goto storeDoubleParam;
        }
      }
      else {
        if (pname == 0x8626) {
          if (index != 0) {
            remaining2 = 4;
            srcCursor = (float *)(glContext + index * 0x10 + 0x1a0);
            do {
              srcComponent = *srcCursor;
              srcCursor = srcCursor + 1;
              *params = (double)srcComponent;
              params = params + 1;
              remaining2 = remaining2 + -1;
            } while (remaining2 != 0);
            return;
          }
          if (*(int *)(glContext + 0x7574) != 0) {
            return;
          }
          glErrorCode = 0x502;
          goto storeGlError;
        }
        if (pname < 0x8626) {
          intConvertWord = *(ushort *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b8) & 0xffff7fff;
          goto flipSignBitConvert;
        }
        if (pname == 0x886a) {
          trueOrFalseHighWord = 0x3ff00000;
          if (-1 < *(short *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b8)) {
            trueOrFalseHighWord = 0;
          }
          *(undefined4 *)params = trueOrFalseHighWord;
          *(undefined4 *)((int)params + 4) = 0;
          return;
        }
      }
returnIfErrorPending:
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
storeGlError:
      *(undefined4 *)(glContext + 0x7574) = glErrorCode;
      return;
    }
    if (pname == 0x8a06) {
      mapData = _gleGetMapData(glContext);
      mapSize = *(code *)(index + mapData + 0x9db8);
      goto widenByteAttribState;
    }
    if (0x8a06 < pname) {
      if (pname == 0x8a08) {
        mapData = _gleGetMapData(glContext);
        intToDoubleBias = DOUBLE_00108d58;
        srcCursor2 = (uint *)(mapData + index * 0x660 + 0x37a8);
        lastParam = params + 1;
        do {
          srcWord = *srcCursor2;
          srcCursor2 = srcCursor2 + 1;
          *params = (double)CONCAT44(0x43300000,srcWord ^ 0x80000000) - intToDoubleBias;
          params = params + 1;
        } while (params <= lastParam);
        return;
      }
      if (pname < 0x8a08) {
        mapDataThenElementsLeft = _gleGetMapData(glContext);
        mapRecord = index * 0x660 + mapDataThenElementsLeft;
        srcCursor = (float *)(mapRecord + 0x37c8);
        for (mapDataThenElementsLeft = *(int *)(mapRecord + 0x37a8) * *(int *)(mapRecord + 0x37ac) *
                     (uint)*(byte *)(index + mapDataThenElementsLeft + 0x9db8); mapDataThenElementsLeft != 0; mapDataThenElementsLeft = mapDataThenElementsLeft + -1) {
          srcComponent = *srcCursor;
          srcCursor = srcCursor + 1;
          *params = (double)srcComponent;
          params = params + 1;
        }
        return;
      }
      if (pname == 0x8a09) {
        mapData = _gleGetMapData(glContext);
        remaining = 4;
        srcCursor = (float *)(mapData + index * 0x660 + 0x37b0);
        do {
          srcComponent = *srcCursor;
          srcCursor = srcCursor + 1;
          *params = (double)srcComponent;
          params = params + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        return;
      }
      goto returnIfErrorPending;
    }
    if (pname != 0x8a04) {
      if (pname < 0x8a05) {
        mapDataThenElementsLeft = _gleGetMapData(glContext);
        mapRecord = index * 0xb0 + mapDataThenElementsLeft;
        srcCursor = (float *)(mapRecord + 0x2cb8);
        for (mapDataThenElementsLeft = *(int *)(mapRecord + 0x2ca8) *
                     (uint)(byte)((unsigned char *)0x9da8)[index + mapDataThenElementsLeft]; mapDataThenElementsLeft != 0;
            mapDataThenElementsLeft = mapDataThenElementsLeft + -1) {
          srcComponent = *srcCursor;
          srcCursor = srcCursor + 1;
          *params = (double)srcComponent;
          params = params + 1;
        }
        return;
      }
      mapData = _gleGetMapData(glContext);
      lastParam = params + 1;
      srcCursor = (float *)(mapData + index * 0xb0 + 0x2cac);
      do {
        srcComponent = *srcCursor;
        srcCursor = srcCursor + 1;
        *params = (double)srcComponent;
        params = params + 1;
      } while (params <= lastParam);
      return;
    }
    mapData = _gleGetMapData(glContext);
    intConvertWord = *(uint *)(index * 0xb0 + mapData + 0x2ca8);
  }
  convertedValue = (double)CONCAT44(0x43300000,intConvertWord);
  signedOrUnsignedBias = DOUBLE_00108d70;
storeDoubleParam:
  *params = convertedValue - signedOrUnsignedBias;
  return;
}

/* _glGetVertexAttribfvARB_Exec @ 0xb0ef0 (1116 bytes) */
void _glGetVertexAttribfvARB_Exec(glContext, index, pname, params)
  int glContext;
  uint index;
  uint pname;
  float *params;
{
  unsigned char attribStateByte;
  undefined4 glErrorCode;
  float flagValueFloat;
  uint loopIndex;
  int mapRecordForIndex;
  int remaining;
  int copyIndex;
  int byteOffset;
  int clientState;
  int mapData;
  int byteOffset2;
  int remaining3;
  int remaining2;
  double intToDoubleValueOrMagic;
  double intToDoubleMagic;
  longlong arrayEnableBit;
  uint intToDoubleLowWord;
  
  if (0xf < index) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
    goto storeGlError;
  }
  if (pname == 0x8a02) {
    mapData = _gleGetMapData(glContext);
    attribStateByte = ((unsigned char *)0x9da8)[index + mapData];
storeUnsignedByteFloat:
    *params = GH_U2F((unsigned int)(((byte)attribStateByte | 0x4b000000))) - 8388608.0;
  }
  else {
    if (pname < 0x8a03) {
      intToDoubleMagic = DOUBLE_00108d58;
      if (pname != 0x8624) {
        if (pname < 0x8625) {
          if (pname == 0x8622) {
            clientState = *(int *)(glContext + 0x4a60);
            arrayEnableBit = ___ashldi3(1,0,index);
            flagValueFloat = 1.0;
            if ((*(uint *)(clientState + 0x330) & (uint)((ulonglong)arrayEnableBit >> 0x20)) == 0 &&
                (*(uint *)(clientState + 0x334) & (uint)arrayEnableBit) == 0) {
              flagValueFloat = 0.0;
            }
            *params = flagValueFloat;
            return;
          }
          if (pname == 0x8623) {
            intToDoubleLowWord = (uint)*(short *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1ba);
flipSignBitConvert:
            intToDoubleLowWord = intToDoubleLowWord ^ 0x80000000;
            intToDoubleValueOrMagic = (double)CONCAT44(0x43300000,intToDoubleLowWord);
            goto storeFloatParam;
          }
        }
        else {
          if (pname == 0x8626) {
            if (index != 0) {
              remaining2 = 4;
              byteOffset = 0;
              do {
                *(undefined4 *)(byteOffset + (int)params) =
                     *(undefined4 *)(byteOffset + glContext + index * 0x10 + 0x1a0);
                byteOffset = byteOffset + 4;
                remaining2 = remaining2 + -1;
              } while (remaining2 != 0);
              return;
            }
            if (*(int *)(glContext + 0x7574) != 0) {
              return;
            }
            glErrorCode = 0x502;
            goto storeGlError;
          }
          if (pname < 0x8626) {
            intToDoubleLowWord = *(ushort *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b8) &
                        0xffff7fff;
            goto flipSignBitConvert;
          }
          if (pname == 0x886a) {
            flagValueFloat = 1.0;
            if (-1 < *(short *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b8)) {
              flagValueFloat = 0.0;
            }
            *params = flagValueFloat;
            return;
          }
        }
returnIfErrorPending:
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
storeGlError:
        *(undefined4 *)(glContext + 0x7574) = glErrorCode;
        return;
      }
      intToDoubleValueOrMagic = (double)CONCAT44(0x43300000,
                               *(uint *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b4) ^
                               0x80000000);
    }
    else {
      if (pname == 0x8a06) {
        mapData = _gleGetMapData(glContext);
        attribStateByte = *(code *)(index + mapData + 0x9db8);
        goto storeUnsignedByteFloat;
      }
      if (0x8a06 < pname) {
        if (pname == 0x8a08) {
          mapData = _gleGetMapData(glContext);
          intToDoubleValueOrMagic = DOUBLE_00108d58;
          loopIndex = 0;
          byteOffset2 = 0;
          do {
            loopIndex = loopIndex + 1;
            *(float *)(byteOffset2 + (int)params) =
                 (float)((double)CONCAT44(0x43300000,
                                          *(uint *)(byteOffset2 + mapData + index * 0x660 + 0x37a8) ^
                                          0x80000000) - intToDoubleValueOrMagic);
            byteOffset2 = byteOffset2 + 4;
          } while (loopIndex < 2);
          return;
        }
        if (pname < 0x8a08) {
          mapData = _gleGetMapData(glContext);
          mapRecordForIndex = index * 0x660 + mapData;
          remaining3 = *(int *)(mapRecordForIndex + 0x37a8) * *(int *)(mapRecordForIndex + 0x37ac) *
                  (uint)*(byte *)(index + mapData + 0x9db8);
          copyIndex = 0;
          for (; remaining3 != 0; remaining3 = remaining3 + -1) {
            params[copyIndex] = *(float *)(mapRecordForIndex + 0x37c8 + copyIndex * 4);
            copyIndex = copyIndex + 1;
          }
          return;
        }
        if (pname == 0x8a09) {
          mapData = _gleGetMapData(glContext);
          remaining = 4;
          byteOffset2 = 0;
          do {
            *(undefined4 *)(byteOffset2 + (int)params) =
                 *(undefined4 *)(byteOffset2 + mapData + index * 0x660 + 0x37b0);
            byteOffset2 = byteOffset2 + 4;
            remaining = remaining + -1;
          } while (remaining != 0);
          return;
        }
        goto returnIfErrorPending;
      }
      if (pname != 0x8a04) {
        if (pname < 0x8a05) {
          mapData = _gleGetMapData(glContext);
          mapRecordForIndex = index * 0xb0 + mapData;
          remaining3 = *(int *)(mapRecordForIndex + 0x2ca8) *
                  (uint)(byte)((unsigned char *)0x9da8)[index + mapData];
          copyIndex = 0;
          for (; remaining3 != 0; remaining3 = remaining3 + -1) {
            params[copyIndex] = *(float *)(mapRecordForIndex + 0x2cb8 + copyIndex * 4);
            copyIndex = copyIndex + 1;
          }
          return;
        }
        mapData = _gleGetMapData(glContext);
        loopIndex = 0;
        byteOffset2 = 0;
        do {
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset2 + (int)params) =
               *(undefined4 *)(byteOffset2 + mapData + index * 0xb0 + 0x2cac);
          byteOffset2 = byteOffset2 + 4;
        } while (loopIndex < 2);
        return;
      }
      mapData = _gleGetMapData(glContext);
      intToDoubleValueOrMagic = (double)CONCAT44(0x43300000,*(undefined4 *)(index * 0xb0 + mapData + 0x2ca8));
      intToDoubleMagic = DOUBLE_00108d70;
    }
storeFloatParam:
    *params = (float)(intToDoubleValueOrMagic - intToDoubleMagic);
  }
  return;
}

/* _glGetVertexAttribivARB_Exec @ 0xb134c (1040 bytes) */
void _glGetVertexAttribivARB_Exec(glContext, index, pname, params)
  int glContext;
  uint index;
  uint pname;
  uint *params;
{
  undefined4 glErrorCode;
  uint queryResult;
  uint loopIndex;
  int mapRecordBase;
  int remaining;
  int bufferObjectThenCopyIndex;
  int byteOffset;
  int clientState;
  int mapData;
  int byteOffset2;
  int remaining3;
  int remaining2;
  longlong indexBit64;
  
  if (index < 0x10) {
    if (pname == 0x8a02) {
      mapData = _gleGetMapData(glContext);
      queryResult = (uint)(byte)((unsigned char *)0x9da8)[index + mapData];
    }
    else {
      if (pname < 0x8a03) {
        if (pname == 0x8625) {
          queryResult = *(ushort *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b8) & 0xffff7fff;
          goto storeIntParam;
        }
        if (pname < 0x8626) {
          if (pname == 0x8623) {
            queryResult = (uint)*(short *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1ba);
storeIntParam:
            *params = queryResult;
            return;
          }
          if (0x8623 < pname) {
            queryResult = *(uint *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b4);
            goto storeIntParam;
          }
          if (pname == 0x8622) {
            clientState = *(int *)(glContext + 0x4a60);
            indexBit64 = ___ashldi3(1,0,index);
            queryResult = 0;
            if ((*(uint *)(clientState + 0x330) & (uint)((ulonglong)indexBit64 >> 0x20)) != 0 ||
                (*(uint *)(clientState + 0x334) & (uint)indexBit64) != 0) {
              queryResult = 1;
            }
            goto storeIntParamDone;
          }
        }
        else {
          if (pname == 0x886a) {
            queryResult = (uint)(int)*(short *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b8) >>
                    0x1f;
            goto storeIntParam;
          }
          if (pname < 0x886b) {
            if (pname == 0x8626) {
              if (index != 0) {
                remaining2 = 4;
                byteOffset = 0;
                do {
                  *(int *)(byteOffset + (int)params) =
                       (int)*(float *)(byteOffset + glContext + index * 0x10 + 0x1a0);
                  byteOffset = byteOffset + 4;
                  remaining2 = remaining2 + -1;
                } while (remaining2 != 0);
                return;
              }
              if (*(int *)(glContext + 0x7574) != 0) {
                return;
              }
              glErrorCode = 0x502;
              goto storeGlError;
            }
          }
          else if (pname == 0x889f) {
            queryResult = 0;
            bufferObjectThenCopyIndex = *(int *)(index * 4 + *(int *)(glContext + 0x4a60) + 0x3a0);
            if (bufferObjectThenCopyIndex != 0) {
              queryResult = *(uint *)(bufferObjectThenCopyIndex + 4);
            }
            goto storeIntParamDone;
          }
        }
returnIfErrorPending:
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlError;
      }
      if (pname == 0x8a06) {
        mapData = _gleGetMapData(glContext);
        queryResult = (uint)*(byte *)(index + mapData + 0x9db8);
      }
      else {
        if (0x8a06 < pname) {
          if (pname == 0x8a08) {
            mapData = _gleGetMapData(glContext);
            loopIndex = 0;
            byteOffset2 = 0;
            do {
              loopIndex = loopIndex + 1;
              *(undefined4 *)(byteOffset2 + (int)params) =
                   *(undefined4 *)(byteOffset2 + mapData + index * 0x660 + 0x37a8);
              byteOffset2 = byteOffset2 + 4;
            } while (loopIndex < 2);
            return;
          }
          if (pname < 0x8a08) {
            mapData = _gleGetMapData(glContext);
            mapRecordBase = index * 0x660 + mapData;
            remaining3 = *(int *)(mapRecordBase + 0x37a8) * *(int *)(mapRecordBase + 0x37ac) *
                    (uint)*(byte *)(index + mapData + 0x9db8);
            bufferObjectThenCopyIndex = 0;
            for (; remaining3 != 0; remaining3 = remaining3 + -1) {
              params[bufferObjectThenCopyIndex] = (int)*(float *)(bufferObjectThenCopyIndex * 4 + mapRecordBase + 0x37c8);
              bufferObjectThenCopyIndex = bufferObjectThenCopyIndex + 1;
            }
            return;
          }
          if (pname == 0x8a09) {
            mapData = _gleGetMapData(glContext);
            remaining = 4;
            byteOffset2 = 0;
            do {
              *(int *)(byteOffset2 + (int)params) =
                   (int)*(float *)(byteOffset2 + mapData + index * 0x660 + 0x37b0);
              byteOffset2 = byteOffset2 + 4;
              remaining = remaining + -1;
            } while (remaining != 0);
            return;
          }
          goto returnIfErrorPending;
        }
        if (pname != 0x8a04) {
          if (pname < 0x8a05) {
            mapData = _gleGetMapData(glContext);
            mapRecordBase = index * 0xb0 + mapData;
            remaining3 = *(int *)(mapRecordBase + 0x2ca8) *
                    (uint)(byte)((unsigned char *)0x9da8)[index + mapData];
            bufferObjectThenCopyIndex = 0;
            for (; remaining3 != 0; remaining3 = remaining3 + -1) {
              params[bufferObjectThenCopyIndex] = (int)*(float *)(bufferObjectThenCopyIndex * 4 + mapRecordBase + 0x2cb8);
              bufferObjectThenCopyIndex = bufferObjectThenCopyIndex + 1;
            }
            return;
          }
          mapData = _gleGetMapData(glContext);
          loopIndex = 0;
          byteOffset2 = 0;
          do {
            loopIndex = loopIndex + 1;
            *(int *)(byteOffset2 + (int)params) =
                 (int)*(float *)(byteOffset2 + mapData + index * 0xb0 + 0x2cac);
            byteOffset2 = byteOffset2 + 4;
          } while (loopIndex < 2);
          return;
        }
        mapData = _gleGetMapData(glContext);
        queryResult = *(uint *)(index * 0xb0 + mapData + 0x2ca8);
      }
    }
storeIntParamDone:
    *params = queryResult;
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
storeGlError:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  }
  return;
}

/* _glGetVertexAttribPointervARB_Exec @ 0xb175c (92 bytes) */
void _glGetVertexAttribPointervARB_Exec(glContext, index, pname, pointer)
  int glContext;
  uint index;
  int pname;
  undefined4 *pointer;
{
  undefined4 glErrorCode;
  
  if (index < 0x10) {
    if (pname == 0x8645) {
      *pointer = *(undefined4 *)(index * 0x18 + *(int *)(glContext + 0x4a60) + 0x1b0);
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
    glErrorCode = 0x501;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glViewport_ListExec @ 0xb17b8 (56 bytes) */
undefined4 _glViewport_ListExec(undefined4 glContext,undefined4 *listRecord)
{
  double forwardedFloatArg1; double forwardedFloatArg2; double forwardedFloatArg3; double forwardedFloatArg4; double forwardedFloatArg5; double forwardedFloatArg6; double forwardedFloatArg7; double forwardedFloatArg8;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  ((void (*)())_glViewport_Exec)(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,
                   forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0x10;
}

/* _glViewport_Comp @ 0xb17f0 (100 bytes) */
int _glViewport_Comp(glContext, x, y, width, height)
  undefined4 glContext;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glViewport_ListExec_001104c8,0x10);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[3] = height;
    *listRecord = x;
    listRecord[1] = y;
    listRecord[2] = width;
  }
  return listRecord;
}

/* _glViewport_CompExec @ 0xb1854 (80 bytes) */
void _glViewport_CompExec(glContext, x, y, width, height)
  undefined4 glContext;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
{
  double incomingFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glViewport_Comp)(glContext,x,y,width,height);
  ((void (*)())_glViewport_Exec)(glContext,x,y,width,height,incomingFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,
                   incomingFpr7,incomingFpr8);
  return;
}

/* _glWindowPos2_ListExec @ 0xb18a4 (68 bytes) */
int _glWindowPos2_ListExec(glContext, listRecord)
  undefined4 glContext;
  float *listRecord;
{
  ((double (*)())_gleSetWindowPos)(glContext,(double)*listRecord,(double)listRecord[1],(double)FLOAT_00108e50);
  return 8;
}

/* _glWindowPos3_ListExec @ 0xb18e8 (48 bytes) */
int _glWindowPos3_ListExec(glContext, listRecord)
  undefined4 glContext;
  float *listRecord;
{
  ((double (*)())_gleSetWindowPos)(glContext,(double)*listRecord,(double)listRecord[1],(double)listRecord[2]);
  return 0xc;
}

/* _glWindowPos2d_Exec @ 0xb1918 (72 bytes) */
void _glWindowPos2d_Exec(int glContext,double x,double y)
{
  if (*(short *)(glContext + 0x4a10) < 0) {
    ((double (*)())_gleSetWindowPos)(glContext,(double)(float)x,(double)(float)y,(double)FLOAT_00108e50)
    ;
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _glWindowPos2d_Comp @ 0xb1960 (108 bytes) */
float * _glWindowPos2d_Comp(undefined4 glContext,double x,double y)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glWindowPos2_ListExec_001104d0,8);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)x;
    listRecord[1] = (float)y;
  }
  return listRecord;
}

/* _glWindowPos2d_CompExec @ 0xb19cc (80 bytes) */
void _glWindowPos2d_CompExec(undefined4 glContext,double x,double y)
{
  ((float * (*)())_glWindowPos2d_Comp)(glContext,x,y);
  ((void (*)())_glWindowPos2d_Exec)(glContext,x,y);
  return;
}

/* _glWindowPos2dv_Exec @ 0xb1a1c (80 bytes) */
void _glWindowPos2dv_Exec(glContext, v)
  int glContext;
  double *v;
{
  if (*(short *)(glContext + 0x4a10) < 0) {
    ((double (*)())_gleSetWindowPos)(glContext,(double)(float)*v,(double)(float)v[1],
                     (double)FLOAT_00108e50);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _glWindowPos2dv_Comp @ 0xb1a6c (96 bytes) */
int _glWindowPos2dv_Comp(glContext, v)
  undefined4 glContext;
  double *v;
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glWindowPos2_ListExec_001104d0,8);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)*v;
    listRecord[1] = (float)v[1];
  }
  return listRecord;
}

/* _glWindowPos2dv_CompExec @ 0xb1acc (56 bytes) */
void _glWindowPos2dv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glWindowPos2dv_Comp)(glContext,v);
  ((void (*)())_glWindowPos2dv_Exec)(glContext,v);
  return;
}

/* _glWindowPos3d_Exec @ 0xb1b04 (52 bytes) */
void _glWindowPos3d_Exec(int glContext,double x,double y,double z)
{
  if (*(short *)(glContext + 0x4a10) < 0) {
    ((double (*)())_gleSetWindowPos)(glContext,(double)(float)x,(double)(float)y,(double)(float)z
                    );
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _glWindowPos3d_Comp @ 0xb1b38 (128 bytes) */
float * _glWindowPos3d_Comp(undefined4 glContext,double x,double y,double z)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glWindowPos3_ListExec_001104cc,0xc);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)x;
    listRecord[1] = (float)y;
    listRecord[2] = (float)z;
  }
  return listRecord;
}

/* _glWindowPos3d_CompExec @ 0xb1bb8 (96 bytes) */
void _glWindowPos3d_CompExec(undefined4 glContext,double x,double y,double z)
{
  ((float * (*)())_glWindowPos3d_Comp)(glContext,x,y,z);
  ((void (*)())_glWindowPos3d_Exec)(glContext,x,y,z);
  return;
}

/* _glWindowPos3dv_Exec @ 0xb1c18 (64 bytes) */
void _glWindowPos3dv_Exec(glContext, v)
  int glContext;
  double *v;
{
  if (*(short *)(glContext + 0x4a10) < 0) {
    ((double (*)())_gleSetWindowPos)(glContext,(double)(float)*v,(double)(float)v[1],
                     (double)(float)v[2]);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

