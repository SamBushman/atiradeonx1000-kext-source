#include "decls.h"

/* _glWeightubvARB_Comp @ 0xab750 (200 bytes) */
int _glWeightubvARB_Comp(glContext, size, weights)
  uint glContext;
  uint size;
  uint weights;
{
  byte *weightBytePtr;
  float channelScale;
  int weightIndex;
  
  if ((int)size < 5) {
    glContext = _gleAddListItem(glContext,PTR__glWeightARB_ListExec_0011045c,size * 4 + 4);
    if ((float *)glContext != (float *)0x0) {
      weightIndex = 0;
      *(uint *)glContext = size;
      channelScale = FLOAT_00108e78;
      if (0 < (int)size) {
        glContext = glContext + 4;
        do {
          weightBytePtr = (byte *)(weights + weightIndex);
          weightIndex = weightIndex + 1;
          *(float *)glContext = (GH_U2F((unsigned int)((*weightBytePtr | 0x4b000000))) - 8388608.0) * channelScale;
          glContext = glContext + 4;
          size = size - 1;
        } while (size != 0);
      }
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return glContext;
}

/* _glWeightubvARB_CompExec @ 0xab818 (64 bytes) */
void _glWeightubvARB_CompExec(glContext, size, weights)
  uint glContext;
  uint size;
  uint weights;
{
  ((int (*)())_glWeightubvARB_Comp)(glContext,size,weights);
  _glWeightubvARB_Exec(glContext,size,weights);
  return;
}

/* _glWeightusvARB_Exec @ 0xab858 (176 bytes) */
double _glWeightusvARB_Exec(glContext, size, weights)
  int glContext;
  int size;
  ushort *weights;
{
  ushort weightValue;
  int slotByteOffset;
  float channelScale;
  float *dstCursor;
  int slotIndex;
  int remaining;
  
  channelScale = FLOAT_00108e74;
  if (4 < size) {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x501;
      return;
    }
    return;
  }
  slotIndex = 0;
  if (0 < size) {
    dstCursor = (float *)(glContext + 0x2d0);
    remaining = size;
    do {
      weightValue = *weights;
      weights = weights + 1;
      *dstCursor = (GH_U2F((unsigned int)((weightValue | 0x4b000000))) - 8388608.0) * channelScale;
      dstCursor = dstCursor + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
    slotIndex = size;
    if (3 < size) {
      return;
    }
  }
  do {
    slotByteOffset = slotIndex * 4;
    slotIndex = slotIndex + 1;
    *(undefined4 *)(slotByteOffset + glContext + 0x2d0) = 0;
  } while (slotIndex < 4);
  return;
}

/* _glWeightusvARB_Comp @ 0xab908 (200 bytes) */
int _glWeightusvARB_Comp(glContext, size, weights)
  uint glContext;
  uint size;
  uint weights;
{
  ushort weightValue;
  float channelScale;
  
  if ((int)size < 5) {
    glContext = _gleAddListItem(glContext,PTR__glWeightARB_ListExec_0011045c,size * 4 + 4);
    if (((float *)glContext != (float *)0x0) &&
       (*(uint *)glContext = size, channelScale = FLOAT_00108e74, 0 < (int)size)) {
      glContext = glContext + 4;
      do {
        weightValue = *(ushort *)weights;
        weights = weights + 2;
        *(float *)glContext = (GH_U2F((unsigned int)((weightValue | 0x4b000000))) - 8388608.0) * channelScale;
        glContext = glContext + 4;
        size = size - 1;
      } while (size != 0);
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return glContext;
}

/* _glWeightusvARB_CompExec @ 0xab9d0 (64 bytes) */
void _glWeightusvARB_CompExec(glContext, size, weights)
  uint glContext;
  uint size;
  uint weights;
{
  ((int (*)())_glWeightusvARB_Comp)(glContext,size,weights);
  ((double (*)())_glWeightusvARB_Exec)(glContext,size,weights);
  return;
}

/* _glWeightuivARB_Exec @ 0xaba10 (176 bytes) */
double _glWeightuivARB_Exec(glContext, size, weights)
  int glContext;
  int size;
  undefined4 *weights;
{
  int dstByteOffset;
  double intToDoubleBias;
  float channelScale;
  undefined4 weightValue;
  float *dstCursor;
  int loopIndex;
  
  channelScale = FLOAT_00108e6c;
  intToDoubleBias = DOUBLE_00108d70;
  if (4 < size) {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x501;
      return;
    }
    return;
  }
  loopIndex = 0;
  if (0 < size) {
    dstCursor = (float *)(glContext + 0x2d0);
    do {
      weightValue = *weights;
      loopIndex = loopIndex + 1;
      weights = weights + 1;
      *dstCursor = (float)((double)CONCAT44(0x43300000,weightValue) - intToDoubleBias) * channelScale;
      dstCursor = dstCursor + 1;
      size = size + -1;
    } while (size != 0);
    if (3 < loopIndex) {
      return;
    }
  }
  do {
    dstByteOffset = loopIndex * 4;
    loopIndex = loopIndex + 1;
    *(undefined4 *)(dstByteOffset + glContext + 0x2d0) = 0;
  } while (loopIndex < 4);
  return;
}

/* _glWeightuivARB_Comp @ 0xabac0 (200 bytes) */
int _glWeightuivARB_Comp(glContext, size, weights)
  uint glContext;
  uint size;
  uint weights;
{
  double intToDoubleBias;
  float channelScale;
  undefined4 weightValue;
  
  if ((int)size < 5) {
    glContext = _gleAddListItem(glContext,PTR__glWeightARB_ListExec_0011045c,size * 4 + 4);
    if (((float *)glContext != (float *)0x0) &&
       (*(uint *)glContext = size, channelScale = FLOAT_00108e6c, intToDoubleBias = DOUBLE_00108d70,
       0 < (int)size)) {
      glContext = glContext + 4;
      do {
        weightValue = *(undefined4 *)weights;
        weights = weights + 4;
        *(float *)glContext = (float)((double)CONCAT44(0x43300000,weightValue) - intToDoubleBias) * channelScale;
        glContext = glContext + 4;
        size = size - 1;
      } while (size != 0);
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return glContext;
}

/* _glWeightuivARB_CompExec @ 0xabb88 (64 bytes) */
void _glWeightuivARB_CompExec(glContext, size, weights)
  uint glContext;
  uint size;
  uint weights;
{
  ((int (*)())_glWeightuivARB_Comp)(glContext,size,weights);
  ((double (*)())_glWeightuivARB_Exec)(glContext,size,weights);
  return;
}

/* _glVertexBlendARB_Exec @ 0xabbc8 (104 bytes) */
void _glVertexBlendARB_Exec(glContext, count)
  int glContext;
  int count;
{
  if (count - 1U < 4) {
    *(char *)(glContext + 0x4660) = (char)count;
    _gleUpdateInverseNeeds(glContext);
    _gleSelectVertexSubmitFunc(glContext);
    *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x200000;
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexBlendARB_Comp @ 0xabc30 (76 bytes) */
int _glVertexBlendARB_Comp(glContext, count)
  undefined4 glContext;
  undefined4 count;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexBlendARB_ListExec_00110458,4);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = count;
  }
  return listRecord;
}

/* _glVertexBlendARB_CompExec @ 0xabc7c (56 bytes) */
void _glVertexBlendARB_CompExec(glContext, count)
  undefined4 glContext;
  undefined4 count;
{
  ((int (*)())_glVertexBlendARB_Comp)(glContext,count);
  ((void (*)())_glVertexBlendARB_Exec)(glContext,count);
  return;
}

/* _glVertexBlendARB_ListExec @ 0xabcb4 (40 bytes) */
int _glVertexBlendARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glVertexBlendARB_Exec)(glContext,*listRecord);
  return 4;
}

/* _glBindVertexArrayEXT_Exec @ 0xabcdc (168 bytes) */
void _glBindVertexArrayEXT_Exec(glContext, id)
  int glContext;
  undefined4 id;
{
  int sharedStateMutex;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
    return;
  }
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
    _gleBindVertexArray(glContext,id);
    return;
  }
  sharedStateMutex = *(int *)(glContext + 0x5148) + 0x8028;
  _pthread_mutex_lock(sharedStateMutex);
  _gleBindVertexArray(glContext,id);
  _pthread_mutex_unlock(sharedStateMutex);
  return;
}

/* _glBindVertexArrayEXT_Comp @ 0xabd84 (76 bytes) */
int _glBindVertexArrayEXT_Comp(glContext, id)
  undefined4 glContext;
  undefined4 id;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glBindVertexArrayEXT_ListExec_00110460,4);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = id;
  }
  return listRecord;
}

/* _glBindVertexArrayEXT_CompExec @ 0xabdd0 (56 bytes) */
void _glBindVertexArrayEXT_CompExec(glContext, id)
  undefined4 glContext;
  undefined4 id;
{
  ((int (*)())_glBindVertexArrayEXT_Comp)(glContext,id);
  ((void (*)())_glBindVertexArrayEXT_Exec)(glContext,id);
  return;
}

/* _glBindVertexArrayEXT_ListExec @ 0xabe08 (40 bytes) */
int _glBindVertexArrayEXT_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glBindVertexArrayEXT_Exec)(glContext,*listRecord);
  return 4;
}

/* _glDeleteVertexArraysEXT_Exec @ 0xabe30 (272 bytes) */
void _glDeleteVertexArraysEXT_Exec(glContext, n, ids)
  int glContext;
  int n;
  int *ids;
{
  undefined4 glErrorCode;
  int vertexArrayName;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < n) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (0 < n) {
        do {
          vertexArrayName = *ids;
          ids = ids + 1;
          if (vertexArrayName != 0) {
            if (vertexArrayName == *(int *)(*(int *)(glContext + 0x4a60) + 4)) {
              _gleBindVertexArray(glContext,0);
            }
            _gleDeleteHashNameAndObject(glContext,*(int *)(glContext + 0x5148) + 0x5014,vertexArrayName);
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

/* _glGenVertexArraysEXT_Exec @ 0xabf40 (236 bytes) */
void _glGenVertexArraysEXT_Exec(glContext, n, ids)
  int glContext;
  int n;
  int *ids;
{
  undefined4 glErrorCode;
  int nameValue;
  int nameIndex;
  int sharedStateThenFirstName;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < n) {
      sharedStateThenFirstName = *(int *)(glContext + 0x5148);
      if (*(char *)(sharedStateThenFirstName + 0x8024) != '\0') {
        _pthread_mutex_lock(sharedStateThenFirstName + 0x8028);
        sharedStateThenFirstName = *(int *)(glContext + 0x5148);
      }
      sharedStateThenFirstName = _gleGenHashNames(sharedStateThenFirstName + 0x5014,n);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (sharedStateThenFirstName == 0) {
        return;
      }
      nameIndex = 0;
      if (n < 1) {
        return;
      }
      do {
        nameValue = nameIndex + sharedStateThenFirstName;
        nameIndex = nameIndex + 1;
        *ids = nameValue;
        ids = ids + 1;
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

/* _glIsVertexArrayEXT_Exec @ 0xac02c (168 bytes) */
int _glIsVertexArrayEXT_Exec(glContext, id)
  int glContext;
  undefined4 id;
{
  int sharedStateThenVertexArrayObject;
  bool isVertexArray;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenVertexArrayObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenVertexArrayObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenVertexArrayObject + 0x8028);
      sharedStateThenVertexArrayObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenVertexArrayObject = _gleLookupHashObject(sharedStateThenVertexArrayObject + 0x5014,id);
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    isVertexArray = sharedStateThenVertexArrayObject != 0;
  }
  else {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
    }
    isVertexArray = false;
  }
  return isVertexArray;
}

/* _glVertexAttrib1sARB_Exec @ 0xac0d4 (236 bytes) */
void _glVertexAttrib1sARB_Exec(glContext, index, x)
  int glContext;
  uint index;
  uint x;
{
  float defaultZero;
  int attribSlotBase;
  code *vertexFunc;
  double xAsDouble;
  
  if (index < 0x10) {
    defaultZero = *(float *)(glContext + 0x20);
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)(float)((double)CONCAT44(0x43300000,x ^ 0x80000000) -
                                       DOUBLE_00108d58),(double)defaultZero,(double)defaultZero,(double)*(float *)(glContext + 0x24));
    }
    else {
      attribSlotBase = glContext + index * 0x10;
      xAsDouble = (double)CONCAT44(0x43300000,x ^ 0x80000000) - DOUBLE_00108d58;
      *(float *)(attribSlotBase + 0x1ac) = *(float *)(glContext + 0x24);
      *(float *)(attribSlotBase + 0x1a8) = defaultZero;
      *(float *)(attribSlotBase + 0x1a4) = defaultZero;
      *(float *)(attribSlotBase + 0x1a0) = (float)xAsDouble;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib1sARB_Comp @ 0xac1c0 (84 bytes) */
int _glVertexAttrib1sARB_Comp(glContext, index, x)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib1svARB_ListExec_001104c4,6);
  if (listRecord != (undefined4 *)0x0) {
    *(undefined2 *)(listRecord + 1) = (*(unsigned short *)((unsigned char *)&(x) + 2));
    *listRecord = index;
  }
  return listRecord;
}

/* _glVertexAttrib1sARB_CompExec @ 0xac214 (64 bytes) */
void _glVertexAttrib1sARB_CompExec(glContext, index, x)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
{
  ((int (*)())_glVertexAttrib1sARB_Comp)(glContext,index,x);
  ((void (*)())_glVertexAttrib1sARB_Exec)(glContext,index,x);
  return;
}

/* _glVertexAttrib1fARB_Exec @ 0xac254 (136 bytes) */
void _glVertexAttrib1fARB_Exec_padded(int glContext,uint index,float x,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8,int pad9,int pad10,int pad11) __asm__("_glVertexAttrib1fARB_Exec");
void _glVertexAttrib1fARB_Exec_padded(int glContext,uint index,float x,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8,int pad9,int pad10,int pad11)
{
  float zeroComponent;
  float oneComponent;
  int attribRecord;
  code *UNRECOVERED_JUMPTABLE;
  
  if (index < 0x10) {
    zeroComponent = *(float *)(glContext + 0x20);
    oneComponent = *(float *)(glContext + 0x24);
    if (index != 0) {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (float)x;
      *(float *)(attribRecord + 0x1ac) = oneComponent;
      *(float *)(attribRecord + 0x1a8) = zeroComponent;
      *(float *)(attribRecord + 0x1a4) = zeroComponent;
      return;
    }
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      UNRECOVERED_JUMPTABLE = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),x,(double)zeroComponent,(double)zeroComponent,(double)oneComponent);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib1fARB_Comp @ 0xac2dc (92 bytes) */
undefined4 * _glVertexAttrib1fARB_Comp(undefined4 glContext,undefined4 index,float x)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib1fvARB_ListExec_001104c0,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = (float)x;
    *listRecord = index;
  }
  return listRecord;
}

/* _glVertexAttrib1fARB_CompExec @ 0xac338 (72 bytes) */
void _glVertexAttrib1fARB_CompExec(undefined4 glContext,undefined4 index,float x)
{
  ((undefined4 * (*)())_glVertexAttrib1fARB_Comp)(glContext,index,x);
  ((void (*)())_glVertexAttrib1fARB_Exec)(glContext,index,x);
  return;
}

/* _glVertexAttrib1dARB_Exec @ 0xac380 (144 bytes) */
void _glVertexAttrib1dARB_Exec(int glContext,uint index,double x,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8,int pad9,int pad10)
{
  float zero;
  float one;
  int attribRecord;
  code *vertexFunc;
  
  if (index < 0x10) {
    zero = *(float *)(glContext + 0x20);
    one = *(float *)(glContext + 0x24);
    if (index != 0) {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (float)x;
      *(float *)(attribRecord + 0x1ac) = one;
      *(float *)(attribRecord + 0x1a8) = zero;
      *(float *)(attribRecord + 0x1a4) = zero;
      return;
    }
    vertexFunc = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)(float)x,(double)zero,(double)zero,(double)one);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib1dARB_Comp @ 0xac410 (92 bytes) */
undefined4 * _glVertexAttrib1dARB_Comp(undefined4 glContext,undefined4 index,double x)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib1dvARB_ListExec_001104bc,0xc);
  if (listRecord != (undefined4 *)0x0) {
    *(double *)(listRecord + 1) = x;
    *listRecord = index;
  }
  return listRecord;
}

/* _glVertexAttrib1dARB_CompExec @ 0xac46c (72 bytes) */
void _glVertexAttrib1dARB_CompExec(undefined4 glContext,undefined4 index,double x)
{
  ((undefined4 * (*)())_glVertexAttrib1dARB_Comp)(glContext,index,x);
  ((void (*)())_glVertexAttrib1dARB_Exec)(glContext,index,x);
  return;
}

/* _glVertexAttrib2sARB_Exec @ 0xac4b4 (276 bytes) */
void _glVertexAttrib2sARB_Exec(glContext, index, x, y)
  int glContext;
  uint index;
  uint x;
  uint y;
{
  float zeroComponent;
  float oneComponent;
  double intToDoubleBias;
  int attribRecord;
  code *vertexFunc;
  
  intToDoubleBias = DOUBLE_00108d58;
  if (index < 0x10) {
    zeroComponent = *(float *)(glContext + 0x20);
    oneComponent = *(float *)(glContext + 0x24);
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)(float)((double)CONCAT44(0x43300000,x ^ 0x80000000) -
                                       DOUBLE_00108d58),(double)(float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - DOUBLE_00108d58),(double)zeroComponent,(double)oneComponent);
    }
    else {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) =
           (float)((double)CONCAT44(0x43300000,x ^ 0x80000000) - DOUBLE_00108d58);
      *(float *)(attribRecord + 0x1ac) = oneComponent;
      *(float *)(attribRecord + 0x1a8) = zeroComponent;
      *(float *)(attribRecord + 0x1a4) = (float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - intToDoubleBias)
      ;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib2sARB_Comp @ 0xac5c8 (92 bytes) */
int _glVertexAttrib2sARB_Comp(glContext, index, x, y)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
  undefined4 y;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib2svARB_ListExec_001104b8,8);
  if (listRecord != (undefined4 *)0x0) {
    *(undefined2 *)((int)listRecord + 6) = (*(unsigned short *)((unsigned char *)&(y) + 2));
    *listRecord = index;
    *(undefined2 *)(listRecord + 1) = (*(unsigned short *)((unsigned char *)&(x) + 2));
  }
  return listRecord;
}

/* _glVertexAttrib2sARB_CompExec @ 0xac624 (72 bytes) */
void _glVertexAttrib2sARB_CompExec(glContext, index, x, y)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
  undefined4 y;
{
  ((int (*)())_glVertexAttrib2sARB_Comp)(glContext,index,x,y);
  ((void (*)())_glVertexAttrib2sARB_Exec)(glContext,index,x,y);
  return;
}

/* _glVertexAttrib2fARB_Exec @ 0xac66c (132 bytes) */
void _glVertexAttrib2fARB_Exec_padded(int glContext,uint index,float x,float y,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8,int pad9,int pad10) __asm__("_glVertexAttrib2fARB_Exec");
void _glVertexAttrib2fARB_Exec_padded(int glContext,uint index,float x,float y,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8,int pad9,int pad10)
{
  undefined4 zeroBits;
  undefined4 oneBits;
  int attribRecord;
  code *vertexFunc;
  
  if (index < 0x10) {
    zeroBits = *(undefined4 *)(glContext + 0x20);
    oneBits = *(undefined4 *)(glContext + 0x24);
    if (index != 0) {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (float)x;
      *(undefined4 *)(attribRecord + 0x1ac) = oneBits;
      *(float *)(attribRecord + 0x1a4) = (float)y;
      *(undefined4 *)(attribRecord + 0x1a8) = zeroBits;
      return;
    }
    vertexFunc = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,index,0,0,0,*(int *)(glContext + 0x4858),(double)x,(double)y,(double)*(float *)(glContext + 0x20),(double)*(float *)(glContext + 0x24));
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib2fARB_Comp @ 0xac6f0 (108 bytes) */
undefined4 * _glVertexAttrib2fARB_Comp(undefined4 glContext,undefined4 index,float x,float y)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib2fvARB_ListExec_001104b4,0xc);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[2] = (float)y;
    *listRecord = index;
    listRecord[1] = (float)x;
  }
  return listRecord;
}

/* _glVertexAttrib2fARB_CompExec @ 0xac75c (88 bytes) */
void _glVertexAttrib2fARB_CompExec(undefined4 glContext,undefined4 index,float x,float y)
{
  ((undefined4 * (*)())_glVertexAttrib2fARB_Comp)(glContext,index,x,y);
  ((void (*)())_glVertexAttrib2fARB_Exec)(glContext,index,x,y);
  return;
}

/* _glVertexAttrib2dARB_Exec @ 0xac7b4 (148 bytes) */
void _glVertexAttrib2dARB_Exec(int glContext,uint index,double x,double y,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  float zero;
  float one;
  int attribRecord;
  code *vertexFunc;
  
  if (index < 0x10) {
    zero = *(float *)(glContext + 0x20);
    one = *(float *)(glContext + 0x24);
    if (index != 0) {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (float)x;
      *(float *)(attribRecord + 0x1ac) = one;
      *(float *)(attribRecord + 0x1a4) = (float)y;
      *(float *)(attribRecord + 0x1a8) = zero;
      return;
    }
    vertexFunc = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)(float)x,(double)(float)y,(double)zero,(double)one);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib2dARB_Comp @ 0xac848 (108 bytes) */
undefined4 * _glVertexAttrib2dARB_Comp(undefined4 glContext,undefined4 index,double x,double y)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib2dvARB_ListExec_001104b0,0x14);
  if (listRecord != (undefined4 *)0x0) {
    *(double *)(listRecord + 3) = y;
    *listRecord = index;
    *(double *)(listRecord + 1) = x;
  }
  return listRecord;
}

/* _glVertexAttrib2dARB_CompExec @ 0xac8b4 (88 bytes) */
void _glVertexAttrib2dARB_CompExec(undefined4 glContext,undefined4 index,double x,double y)
{
  undefined4 in_LR;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((undefined4 * (*)())_glVertexAttrib2dARB_Comp)(glContext,index,x,y);
  ((void (*)())_glVertexAttrib2dARB_Exec)(glContext,index,x,y,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
             (double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),
             (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
  return;
}

/* _glVertexAttrib3sARB_Exec @ 0xac90c (316 bytes) */
void _glVertexAttrib3sARB_Exec(glContext, index, x, y, z)
  int glContext;
  uint index;
  uint x;
  uint y;
  uint z;
{
  undefined4 oneBits;
  double intToDoubleBias;
  int attribRecord;
  code *vertexFunc;
  
  intToDoubleBias = DOUBLE_00108d58;
  if (index < 0x10) {
    oneBits = *(undefined4 *)(glContext + 0x24);
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,x,y,z,*(int *)(glContext + 0x4858),z ^ 0x80000000,
                (double)(float)((double)CONCAT44(0x43300000,x ^ 0x80000000) - DOUBLE_00108d58)
                ,(double)(float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - DOUBLE_00108d58
                                ),
                (double)(float)((double)CONCAT44(0x43300000,z ^ 0x80000000) - DOUBLE_00108d58)
               );
    }
    else {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) =
           (float)((double)CONCAT44(0x43300000,x ^ 0x80000000) - DOUBLE_00108d58);
      *(float *)(attribRecord + 0x1a4) = (float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - intToDoubleBias)
      ;
      *(undefined4 *)(attribRecord + 0x1ac) = oneBits;
      *(float *)(attribRecord + 0x1a8) = (float)((double)CONCAT44(0x43300000,z ^ 0x80000000) - intToDoubleBias)
      ;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib3sARB_Comp @ 0xaca48 (104 bytes) */
int _glVertexAttrib3sARB_Comp(glContext, index, x, y, z)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
  undefined4 y;
  undefined4 z;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib3svARB_ListExec_001104ac,10);
  if (listRecord != (undefined4 *)0x0) {
    *(undefined2 *)(listRecord + 1) = (*(unsigned short *)((unsigned char *)&(x) + 2));
    *listRecord = index;
    *(undefined2 *)(listRecord + 2) = (*(unsigned short *)((unsigned char *)&(z) + 2));
    *(undefined2 *)((int)listRecord + 6) = (*(unsigned short *)((unsigned char *)&(y) + 2));
  }
  return listRecord;
}

/* _glVertexAttrib3sARB_CompExec @ 0xacab0 (80 bytes) */
void _glVertexAttrib3sARB_CompExec(glContext, index, x, y, z)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
  undefined4 y;
  undefined4 z;
{
  ((int (*)())_glVertexAttrib3sARB_Comp)(glContext,index,x,y,z);
  ((void (*)())_glVertexAttrib3sARB_Exec)(glContext,index,x,y,z);
  return;
}

/* _glVertexAttrib3fARB_Exec @ 0xacb00 (128 bytes) */
void _glVertexAttrib3fARB_Exec_padded(int glContext,uint index,float x,float y,float z,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8,int pad9) __asm__("_glVertexAttrib3fARB_Exec");
void _glVertexAttrib3fARB_Exec_padded(int glContext,uint index,float x,float y,float z,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8,int pad9)
{
  undefined4 oneComponent;
  int attribRecord;
  code *UNRECOVERED_JUMPTABLE;
  
  if (index < 0x10) {
    oneComponent = *(undefined4 *)(glContext + 0x24);
    if (index != 0) {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (float)x;
      *(undefined4 *)(attribRecord + 0x1ac) = oneComponent;
      *(float *)(attribRecord + 0x1a4) = (float)y;
      *(float *)(attribRecord + 0x1a8) = (float)z;
      return;
    }
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      UNRECOVERED_JUMPTABLE = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,index,0,0,0,*(int *)(glContext + 0x4858),(double)x,(double)y,(double)z,(double)*(float *)(glContext + 0x24));
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib3fARB_Comp @ 0xacb80 (128 bytes) */
undefined4 * _glVertexAttrib3fARB_Comp(undefined4 glContext,undefined4 index,float x,float y,float z)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib3fvARB_ListExec_001104a8,0x10);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = (float)x;
    *listRecord = index;
    listRecord[3] = (float)z;
    listRecord[2] = (float)y;
  }
  return listRecord;
}

/* _glVertexAttrib3fARB_CompExec @ 0xacc00 (104 bytes) */
void _glVertexAttrib3fARB_CompExec(undefined4 glContext,undefined4 index,float x,float y,float z)
{
  ((undefined4 * (*)())_glVertexAttrib3fARB_Comp)(glContext,index,x,y,z);
  ((void (*)())_glVertexAttrib3fARB_Exec)(glContext,index,x,y,z);
  return;
}

/* _glVertexAttrib3dARB_Exec @ 0xacc68 (152 bytes) */
void _glVertexAttrib3dARB_Exec(int glContext,uint index,double x,double y,double z,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  float oneComponent;
  int attribRecord;
  code *UNRECOVERED_JUMPTABLE;
  
  if (index < 0x10) {
    oneComponent = *(float *)(glContext + 0x24);
    if (index != 0) {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (float)x;
      *(float *)(attribRecord + 0x1ac) = oneComponent;
      *(float *)(attribRecord + 0x1a4) = (float)y;
      *(float *)(attribRecord + 0x1a8) = (float)z;
      return;
    }
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      UNRECOVERED_JUMPTABLE = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)(float)x,(double)(float)y,(double)(float)z,(double)oneComponent);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib3dARB_Comp @ 0xacd00 (128 bytes) */
undefined4 * _glVertexAttrib3dARB_Comp(undefined4 glContext,undefined4 index,double x,double y,double z)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib3dvARB_ListExec_001104a4,0x1c);
  if (listRecord != (undefined4 *)0x0) {
    *(double *)(listRecord + 1) = x;
    *listRecord = index;
    *(double *)(listRecord + 5) = z;
    *(double *)(listRecord + 3) = y;
  }
  return listRecord;
}

/* _glVertexAttrib3dARB_CompExec @ 0xacd80 (104 bytes) */
void _glVertexAttrib3dARB_CompExec(undefined4 glContext,undefined4 index,double x,double y,double z)
{
  undefined4 in_LR;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((undefined4 * (*)())_glVertexAttrib3dARB_Comp)(glContext,index,x,y,z);
  ((void (*)())_glVertexAttrib3dARB_Exec)(glContext,index,x,y,z,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
             (double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),
             (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
  return;
}

/* _glVertexAttrib4sARB_Exec @ 0xacde8 (360 bytes) */
void _glVertexAttrib4sARB_Exec(glContext, index, x, y, z, w)
  int glContext;
  uint index;
  uint x;
  uint y;
  uint z;
  uint w;
{
  double intToDoubleBias;
  int attribRecord;
  code *vertexFunc;
  
  intToDoubleBias = DOUBLE_00108d58;
  if (index < 0x10) {
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,x,y,z,*(int *)(glContext + 0x4858),z ^ 0x80000000,
                (double)(float)((double)CONCAT44(0x43300000,x ^ 0x80000000) - DOUBLE_00108d58)
                ,(double)(float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - DOUBLE_00108d58
                                ),
                (double)(float)((double)CONCAT44(0x43300000,z ^ 0x80000000) - DOUBLE_00108d58)
                ,(double)(float)((double)CONCAT44(0x43300000,w ^ 0x80000000) - DOUBLE_00108d58
                                ));
    }
    else {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) =
           (float)((double)CONCAT44(0x43300000,x ^ 0x80000000) - DOUBLE_00108d58);
      *(float *)(attribRecord + 0x1a4) = (float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - intToDoubleBias)
      ;
      *(float *)(attribRecord + 0x1a8) = (float)((double)CONCAT44(0x43300000,z ^ 0x80000000) - intToDoubleBias)
      ;
      *(float *)(attribRecord + 0x1ac) = (float)((double)CONCAT44(0x43300000,w ^ 0x80000000) - intToDoubleBias)
      ;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib4sARB_Comp @ 0xacf50 (112 bytes) */
int _glVertexAttrib4sARB_Comp(glContext, index, x, y, z, w)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
  undefined4 y;
  undefined4 z;
  undefined4 w;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4svARB_ListExec_001104a0,0xc);
  if (listRecord != (undefined4 *)0x0) {
    *(undefined2 *)(listRecord + 1) = (*(unsigned short *)((unsigned char *)&(x) + 2));
    *listRecord = index;
    *(undefined2 *)((int)listRecord + 10) = (*(unsigned short *)((unsigned char *)&(w) + 2));
    *(undefined2 *)((int)listRecord + 6) = (*(unsigned short *)((unsigned char *)&(y) + 2));
    *(undefined2 *)(listRecord + 2) = (*(unsigned short *)((unsigned char *)&(z) + 2));
  }
  return listRecord;
}

/* _glVertexAttrib4sARB_CompExec @ 0xacfc0 (88 bytes) */
void _glVertexAttrib4sARB_CompExec(glContext, index, x, y, z, w)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
  undefined4 y;
  undefined4 z;
  undefined4 w;
{
  ((int (*)())_glVertexAttrib4sARB_Comp)(glContext,index,x,y,z,w);
  ((void (*)())_glVertexAttrib4sARB_Exec)(glContext,index,x,y,z,w);
  return;
}

/* _glVertexAttrib4fARB_Exec @ 0xad018 (124 bytes) */
void _glVertexAttrib4fARB_Exec_padded(int glContext,uint index,float x,float y,float z,float w,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8) __asm__("_glVertexAttrib4fARB_Exec");
void _glVertexAttrib4fARB_Exec_padded(int glContext,uint index,float x,float y,float z,float w,int pad1,int pad2,int pad3,int pad4,int pad5,int pad6,int pad7,int pad8)
{
  int attribSlotBase;
  code *UNRECOVERED_JUMPTABLE;
  
  if (index < 0x10) {
    if (index != 0) {
      attribSlotBase = glContext + index * 0x10;
      *(float *)(attribSlotBase + 0x1a0) = (float)x;
      *(float *)(attribSlotBase + 0x1ac) = (float)w;
      *(float *)(attribSlotBase + 0x1a4) = (float)y;
      *(float *)(attribSlotBase + 0x1a8) = (float)z;
      return;
    }
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      UNRECOVERED_JUMPTABLE = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,index,0,0,0,*(int *)(glContext + 0x4858),(double)x,(double)y,(double)z,(double)w);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib4fARB_Comp @ 0xad094 (104 bytes) */
void _glVertexAttrib4fARB_Comp(undefined4 glContext,undefined4 index,float x,float y,float z,float w)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4fvARB_ListExec_0011049c,0x14);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = (float)x;
    *listRecord = index;
    listRecord[4] = (float)w;
    listRecord[2] = (float)y;
    listRecord[3] = (float)z;
  }
  return;
}

/* _glVertexAttrib4fARB_CompExec @ 0xad0fc (104 bytes) */
void _glVertexAttrib4fARB_CompExec(undefined4 glContext,undefined4 index,float x,float y,float z,float w)
{
  ((void (*)())_glVertexAttrib4fARB_Comp)(glContext,index,x,y,z,w);
  ((void (*)())_glVertexAttrib4fARB_Exec)(glContext,index,x,y,z,w);
  return;
}

/* _glVertexAttrib4dARB_Exec @ 0xad164 (156 bytes) */
void _glVertexAttrib4dARB_Exec(int glContext,uint index,double x,double y,double z,double w,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  int attribRecord;
  code *vertexFunc;
  
  if (index < 0x10) {
    if (index != 0) {
      attribRecord = glContext + index * 0x10;
      *(float *)(attribRecord + 0x1a0) = (float)x;
      *(float *)(attribRecord + 0x1a4) = (float)y;
      *(float *)(attribRecord + 0x1a8) = (float)z;
      *(float *)(attribRecord + 0x1ac) = (float)w;
      return;
    }
    vertexFunc = *(code **)(glContext + 0x4884);
    if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
      vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
    }
                    
                    
    ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,index,0,0,0,*(int *)(glContext + 0x4858),(double)(float)x,(double)(float)y,(double)(float)z,(double)(float)w);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x501;
  return;
}

/* _glVertexAttrib4dARB_Comp @ 0xad200 (104 bytes) */
void _glVertexAttrib4dARB_Comp(undefined4 glContext,undefined4 index,double x,double y,double z,double w)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4dvARB_ListExec_00110498,0x24);
  if (listRecord != (undefined4 *)0x0) {
    *(double *)(listRecord + 1) = x;
    *listRecord = index;
    *(double *)(listRecord + 7) = w;
    *(double *)(listRecord + 3) = y;
    *(double *)(listRecord + 5) = z;
  }
  return;
}

/* _glVertexAttrib4dARB_CompExec @ 0xad268 (104 bytes) */
void _glVertexAttrib4dARB_CompExec(undefined4 glContext,undefined4 index,double x,double y,double z,double w)
{
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glVertexAttrib4dARB_Comp)(glContext,index,x,y,z,w);
  ((void (*)())_glVertexAttrib4dARB_Exec)(glContext,index,x,y,z,w,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
             (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x8)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),
             (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
  return;
}

/* _glVertexAttrib4NubARB_Exec @ 0xad2d0 (400 bytes) */
void _glVertexAttrib4NubARB_Exec(int glContext,uint index,uint x,uint y,uint z,uint w)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float channelScale;
  int attribSlotBase;
  code *vertexFunc;
  
  channelScale = FLOAT_00108e78;
  if (index < 0x10) {
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      (*vertexFunc)(glContext,0,x,y,z,*(int *)(glContext + 0x4858),z | 0x4b000000,
                (double)((GH_U2F((unsigned int)((x | 0x4b000000))) - 8388608.0) * FLOAT_00108e78),
                (double)((GH_U2F((unsigned int)((y | 0x4b000000))) - 8388608.0) * FLOAT_00108e78),
                (double)((GH_U2F((unsigned int)((z | 0x4b000000))) - 8388608.0) * FLOAT_00108e78),
                (double)((GH_U2F((unsigned int)((w | 0x4b000000))) - 8388608.0) * FLOAT_00108e78));
    }
    else {
      attribSlotBase = glContext + index * 0x10;
      *(float *)(attribSlotBase + 0x1a0) = (GH_U2F((unsigned int)((x | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
      *(float *)(attribSlotBase + 0x1a4) = (GH_U2F((unsigned int)((y | 0x4b000000))) - 8388608.0) * channelScale;
      *(float *)(attribSlotBase + 0x1a8) = (GH_U2F((unsigned int)((z | 0x4b000000))) - 8388608.0) * channelScale;
      *(float *)(attribSlotBase + 0x1ac) = (GH_U2F((unsigned int)((w | 0x4b000000))) - 8388608.0) * channelScale;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib4NubARB_Comp @ 0xad460 (112 bytes) */
int _glVertexAttrib4NubARB_Comp(glContext, index, x, y, z, w)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
  undefined4 y;
  undefined4 z;
  undefined4 w;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib4NubvARB_ListExec_00110494,8);
  if (listRecord != (undefined4 *)0x0) {
    *(undefined1 *)(listRecord + 1) = (undefined1)x;
    *listRecord = index;
    *(undefined1 *)((int)listRecord + 7) = (undefined1)w;
    *(undefined1 *)((int)listRecord + 5) = (undefined1)y;
    *(undefined1 *)((int)listRecord + 6) = (undefined1)z;
  }
  return listRecord;
}

/* _glVertexAttrib4NubARB_CompExec @ 0xad4d0 (88 bytes) */
void _glVertexAttrib4NubARB_CompExec(glContext, index, x, y, z, w)
  undefined4 glContext;
  undefined4 index;
  undefined4 x;
  undefined4 y;
  undefined4 z;
  undefined4 w;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  
  ((int (*)())_glVertexAttrib4NubARB_Comp)(glContext,index,x,y,z,w);
  ((void (*)())_glVertexAttrib4NubARB_Exec)(glContext,index,x,y,z,w,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4);
  return;
}

/* _glVertexAttrib1svARB_Exec @ 0xad528 (244 bytes) */
double _glVertexAttrib1svARB_Exec(glContext, index, v)
  int glContext;
  uint index;
  short *v;
{
  float zero;
  int attribRecord;
  code *vertexFunc;
  double firstComponentAsDouble;
  
  if (index < 0x10) {
    zero = *(float *)(glContext + 0x20);
    if (index == 0) {
      vertexFunc = *(code **)(glContext + 0x4884);
      if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
        vertexFunc = (code *)PTR__gleFlushAndSubmit_00112050;
      }
      ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)(float)((double)CONCAT44(0x43300000,(int)*v ^ 0x80000000) -
                                       DOUBLE_00108d58),(double)zero,(double)zero,(double)*(float *)(glContext + 0x24));
    }
    else {
      attribRecord = glContext + index * 0x10;
      firstComponentAsDouble = (double)CONCAT44(0x43300000,(int)*v ^ 0x80000000) - DOUBLE_00108d58;
      *(float *)(attribRecord + 0x1ac) = *(float *)(glContext + 0x24);
      *(float *)(attribRecord + 0x1a8) = zero;
      *(float *)(attribRecord + 0x1a4) = zero;
      *(float *)(attribRecord + 0x1a0) = (float)firstComponentAsDouble;
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x501;
  }
  return;
}

/* _glVertexAttrib1svARB_Comp @ 0xad61c (88 bytes) */
int _glVertexAttrib1svARB_Comp(glContext, index, v)
  undefined4 glContext;
  undefined4 index;
  undefined2 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertexAttrib1svARB_ListExec_001104c4,6);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = index;
    *(undefined2 *)(listRecord + 1) = *v;
  }
  return listRecord;
}

