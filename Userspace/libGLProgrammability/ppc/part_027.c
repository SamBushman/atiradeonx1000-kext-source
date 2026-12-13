#include "decls.h"

/* std___Rb_tree_std__string_std__pair_std__string_const_TSymbol___std___Select1st_std__pair_std__string_const_TSymbol____std__less_std__string__pool_allocator_std__pair_std__string_const_TSymbol_______M_insert @ 0x97c30ec8 (356 bytes) */
int std___Rb_tree_std__string_std__pair_std__string_const_TSymbol___std___Select1st_std__pair_std__string_const_TSymbol____std__less_std__string__pool_allocator_std__pair_std__string_const_TSymbol_______M_insert(resultIter, tree, hintX, parentNode, value)
  unsigned char * resultIter;
  unsigned char * tree;
  unsigned char * hintX;
  int parentNode;
  unsigned char * value;
{
  int keyCompare;
  int headerNode;
  unsigned char * newNode;
  uint *minLengthPtr;
  uint nodeKeyLength;
  uint keyLength;
  uint keyLengthCopy;
  uint nodeKeyLengthCopy [4];
  
  if ((parentNode == *(int *)(tree + 4)) || (hintX != (unsigned char *)0x0)) {
loopSetNewNode:
    newNode = (unsigned char *)TPoolAllocator__allocate(*(unsigned char **)tree,0x1c);
    if (newNode + 0x10 != (unsigned char *)0x0) {
      __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1ERKS3_(newNode + 0x10,value);
      *(undefined4 *)(newNode + 0x18) = *(undefined4 *)(value + 8);
    }
    *(unsigned char **)(parentNode + 8) = newNode;
    headerNode = *(int *)(tree + 4);
    if (parentNode != headerNode) {
      if (parentNode == *(int *)(headerNode + 8)) {
        *(unsigned char **)(headerNode + 8) = newNode;
      }
      goto storeNewNode;
    }
    *(unsigned char **)(parentNode + 4) = newNode;
    headerNode = *(int *)(tree + 4);
  }
  else {
    minLengthPtr = nodeKeyLengthCopy;
    keyLength = *(uint *)(*(int *)(value + 4) + -0xc);
    keyLengthCopy = keyLength;
    nodeKeyLength = *(uint *)((int)*(void **)(parentNode + 0x14) + -0xc);
    nodeKeyLengthCopy[0] = nodeKeyLength;
    if (keyLength <= nodeKeyLength) {
      minLengthPtr = &keyLengthCopy;
    }
    keyCompare = _memcmp(*(void **)(value + 4),*(void **)(parentNode + 0x14),*minLengthPtr);
    if (keyCompare == 0) {
      keyCompare = keyLength - nodeKeyLength;
    }
    if (keyCompare < 0) goto loopSetNewNode;
    newNode = (unsigned char *)TPoolAllocator__allocate(*(unsigned char **)tree,0x1c);
    if (newNode + 0x10 != (unsigned char *)0x0) {
      __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1ERKS3_(newNode + 0x10,value);
      *(undefined4 *)(newNode + 0x18) = *(undefined4 *)(value + 8);
    }
    *(unsigned char **)(parentNode + 0xc) = newNode;
    headerNode = *(int *)(tree + 4);
    if (parentNode != *(int *)(headerNode + 0xc)) goto storeNewNode;
  }
  *(unsigned char **)(headerNode + 0xc) = newNode;
storeNewNode:
  *(int *)(newNode + 4) = parentNode;
  *(undefined4 *)(newNode + 0xc) = 0;
  *(undefined4 *)(newNode + 8) = 0;
  ((int (*)())std___Rb_tree_rebalance)(newNode,(unsigned char **)(*(int *)(tree + 4) + 4));
  *(int *)(tree + 8) = *(int *)(tree + 8) + 1;
  *(unsigned char **)resultIter = newNode;
  return resultIter;
}

/* __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE4_Rep9_S_createEmRKS2_ @ 0x97c3102c (172 bytes) */
int __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE4_Rep9_S_createEmRKS2_(capacity, alloc)
  ulong capacity;
  unsigned char * alloc;
{
  uint padding;
  uint sizeEstimate;
  undefined4 *allocation;
  ulong allocSize;
  
  if (0x3ffffffc < capacity) {
    std____throw_length_error("basic_string::_S_create");
  }
  sizeEstimate = capacity + 0x1d;
  allocSize = capacity + 0xd;
  if (sizeEstimate < 0x1001) {
    if (allocSize < 0x81) goto setAllocation;
    padding = 0x80 - (sizeEstimate & 0x7f) & 0x7f;
  }
  else {
    padding = 0x1000 - (sizeEstimate & 0xfff) & 0xfff;
  }
  capacity = capacity + padding;
  allocSize = capacity + 0xd;
setAllocation:
  allocation = (undefined4 *)TPoolAllocator__allocate(*(unsigned char **)alloc,allocSize);
  *allocation = 0;
  allocation[1] = capacity;
  allocation[2] = 0;
  return allocation;
}

/* std___Rb_tree_base_iterator___M_decrement @ 0x97c310d8 (144 bytes) */
int std___Rb_tree_base_iterator___M_decrement(this)
  unsigned char * this;
{
  int rr_;
  int parentNode;
  int rightChild;
  int predecessor;
  int *node;
  
  rr_ = (int)this;
  node = *(int **)this;
  if ((*node == 0) && (*(int **)(node[1] + 4) == node)) {
    *(int *)this = node[3];
    return rr_;
  }
  predecessor = node[2];
  if (predecessor == 0) {
    parentNode = node[1];
    if (node == *(int **)(parentNode + 8)) {
      do {
        *(int *)this = parentNode;
        parentNode = *(int *)(parentNode + 4);
      } while (*(int *)this == *(int *)(parentNode + 8));
    }
    *(int *)this = parentNode;
    return rr_;
  }
  for (rightChild = *(int *)(predecessor + 0xc); rightChild != 0; rightChild = *(int *)(rightChild + 0xc)) {
    predecessor = rightChild;
  }
  *(int *)this = predecessor;
  return rr_;
}

/* std___Rb_tree_rebalance @ 0x97c31168 (328 bytes) */
int std___Rb_tree_rebalance(x, root)
  unsigned char * x;
  unsigned char ** root;
{
  int rr_;
  unsigned char *rotateTop;
  unsigned char *pivot;
  unsigned char *grandparentChild;
  int parentColor;
  unsigned char *rootNode;
  unsigned char *parentNode;
  unsigned char *nextX;
  
  rr_ = (int)x;
  *(undefined4 *)x = 0;
  rootNode = *root;
  if (x != rootNode) {
    parentNode = *(unsigned char **)(x + 4);
    parentColor = *(int *)parentNode;
    while (parentColor == 0) {
      nextX = *(unsigned char **)(parentNode + 4);
      grandparentChild = *(unsigned char **)(nextX + 8);
      if (parentNode == grandparentChild) {
        grandparentChild = *(unsigned char **)(nextX + 0xc);
        if ((grandparentChild == (unsigned char *)0x0) || (*(int *)grandparentChild != 0)) {
          nextX = x;
          pivot = parentNode;
          if (x == *(unsigned char **)(parentNode + 0xc)) {
            rr_ = (int)((int (*)())std___Rb_tree_rotate_left)(parentNode,root);
            pivot = *(unsigned char **)(parentNode + 4);
            nextX = parentNode;
          }
          rotateTop = *(unsigned char **)(pivot + 4);
          *(undefined4 *)pivot = 1;
          *(undefined4 *)rotateTop = 0;
          rr_ = (int)((int (*)())std___Rb_tree_rotate_right)(rotateTop,root);
        }
        else {
loopStoreParentNode:
          *(undefined4 *)parentNode = 1;
          *(undefined4 *)grandparentChild = 1;
          *(undefined4 *)nextX = 0;
        }
      }
      else {
        if ((grandparentChild != (unsigned char *)0x0) && (*(int *)grandparentChild == 0)) goto loopStoreParentNode;
        nextX = x;
        pivot = parentNode;
        if (x == *(unsigned char **)(parentNode + 8)) {
          rr_ = (int)((int (*)())std___Rb_tree_rotate_right)(parentNode,root);
          pivot = *(unsigned char **)(parentNode + 4);
          nextX = parentNode;
        }
        rotateTop = *(unsigned char **)(pivot + 4);
        *(undefined4 *)pivot = 1;
        *(undefined4 *)rotateTop = 0;
        rr_ = (int)((int (*)())std___Rb_tree_rotate_left)(rotateTop,root);
      }
      rootNode = *root;
      if (nextX == rootNode) break;
      parentNode = *(unsigned char **)(nextX + 4);
      x = nextX;
      parentColor = *(int *)parentNode;
    }
  }
  *(undefined4 *)rootNode = 1;
  return rr_;
}

/* TType__getTypeName @ 0x97c312b0 (8 bytes) */
int TType__getTypeName(this)
  unsigned char * this;
{
  return *(undefined4 *)(this + 0x10);
}

/* __ZN5TTypeD1Ev @ 0x97c312b8 (36 bytes) */
int __ZN5TTypeD1Ev(this)
  void *this;
{
  int rr_;
  rr_ = (int)this;
  *(undefined ***)this = &PTR___ZN5TTypeD1Ev_a7b7cf48;
  return rr_;

}

/* __ZN5TTypeD0Ev @ 0x97c312dc (36 bytes) */
int __ZN5TTypeD0Ev(this)
  void *this;
{
  int rr_;
  rr_ = (int)this;
  *(undefined ***)this = &PTR___ZN5TTypeD1Ev_a7b7cf48;
  return rr_;

}

/* TType__isArray @ 0x97c31300 (12 bytes) */
int TType__isArray(this)
  unsigned char * this;
{
  return *(uint *)(this + 0x24) >> 9 & 1;
}

/* TType__getInstanceSize @ 0x97c3130c (40 bytes) */
int TType__getInstanceSize(this)
  unsigned char * this;
{
  uint typeBits;
  int nominalSize;
  
  typeBits = *(uint *)(this + 0x24);
  if ((typeBits & 0x400) != 0) {
    nominalSize = (int)(typeBits << 0xd | typeBits >> 0x13) >> 0x18;
    return nominalSize * nominalSize;
  }
  return (int)(typeBits << 0xd | typeBits >> 0x13) >> 0x18;
}

/* TType__isMatrix @ 0x97c31334 (12 bytes) */
int TType__isMatrix(this)
  unsigned char * this;
{
  return *(uint *)(this + 0x24) >> 10 & 1;
}

/* TType__isVector @ 0x97c31340 (40 bytes) */
int TType__isVector(this)
  unsigned char * this;
{
  uint typeBits;
  
  typeBits = *(uint *)(this + 0x24);
  if ((int)(typeBits << 0xd | typeBits >> 0x13) >> 0x18 < 2) {
    return 0;
  }
  if ((typeBits & 0x400) != 0) {
    return 0;
  }
  return 1;
}

/* __ZN5TType7setTypeE10TBasicTypeibbi @ 0x97c31368 (32 bytes) */
int __ZN5TType7setTypeE10TBasicTypeibbi(this, basicType, nominalSize, matrixFlag, arrayFlag, arraySizeArg)
  void *this;
  uint basicType;
  uint nominalSize;
  uint matrixFlag;
  uint arrayFlag;
  undefined4 arraySizeArg;
{
  *(undefined4 *)((int)this + 4) = arraySizeArg;
  *(uint *)((int)this + 0x24) =
       (arrayFlag & 1) << 9 |
       (matrixFlag & 1) << 10 |
       (nominalSize & 0xff) << 0xb | (basicType & 0x3f) << 0x13 | *(uint *)((int)this + 0x24) & 0xfe0001ff
  ;
  return (int)this;
}

/* __ZN5TType7setTypeE10TBasicTypeibPS_ @ 0x97c31388 (40 bytes) */
int __ZN5TType7setTypeE10TBasicTypeibPS_(this, basicType, nominalSize, matrixFlag, type)
  void *this;
  uint basicType;
  uint nominalSize;
  uint matrixFlag;
  int type;
{
  *(uint *)((int)this + 0x24) =
       (matrixFlag & 1) << 10 |
       (nominalSize & 0xff) << 0xb | (basicType & 0x3f) << 0x13 | *(uint *)((int)this + 0x24) & 0xfe0003ff
  ;
  if (type == 0) {
    return (int)this;
  }
  *(undefined4 *)((int)this + 8) = *(undefined4 *)(type + 8);
  return (int)this;
}

/* TType__setTypeName @ 0x97c313b0 (132 bytes) */
int TType__setTypeName(this, name)
  unsigned char * this;
  unsigned char * name;
{
  int rr_;
  void *typeName;
  unsigned char * globalAllocator;
  void *stringMem;
  char *chars;
  undefined4 poolAllocArg [4];
  
  rr_ = (int)this;
  *(undefined1 *)(*(int *)(name + 4) + *(int *)(*(int *)(name + 4) + -0xc)) = *stringTerminalPtr_a7b7b718;
  chars = *(char **)(name + 4);
  rr_ = (int)GetGlobalPoolAllocator();
  globalAllocator = (unsigned char *)rr_;
  rr_ = (int)TPoolAllocator__allocate(globalAllocator,8);
  stringMem = (void *)rr_;
  typeName = (void *)0x0;
  if (stringMem != (void *)0x0) {
    rr_ = (int)GetGlobalPoolAllocator();
    poolAllocArg[0] = rr_;
    rr_ = (int)__ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1EPKcRKS2_(stringMem,chars,(unsigned char *)poolAllocArg);
    typeName = stringMem;
  }
  *(void **)(this + 0x10) = typeName;
  return rr_;
}

/* TType__setFieldName @ 0x97c31434 (132 bytes) */
int TType__setFieldName(this, text)
  unsigned char * this;
  unsigned char * text;
{
  int rr_;
  void *fieldName;
  unsigned char * globalPool;
  void *stringObject;
  char *textData;
  undefined4 allocRef [4];
  
  rr_ = (int)this;
  *(undefined1 *)(*(int *)(text + 4) + *(int *)(*(int *)(text + 4) + -0xc)) = *stringTerminalPtr_a7b7b718;
  textData = *(char **)(text + 4);
  rr_ = (int)GetGlobalPoolAllocator();
  globalPool = (unsigned char *)rr_;
  rr_ = (int)TPoolAllocator__allocate(globalPool,8);
  stringObject = (void *)rr_;
  fieldName = (void *)0x0;
  if (stringObject != (void *)0x0) {
    rr_ = (int)GetGlobalPoolAllocator();
    allocRef[0] = rr_;
    rr_ = (int)__ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1EPKcRKS2_(stringObject,textData,(unsigned char *)allocRef);
    fieldName = stringObject;
  }
  *(void **)(this + 0xc) = fieldName;
  return rr_;
}

/* TType__getFieldName @ 0x97c314b8 (8 bytes) */
int TType__getFieldName(this)
  unsigned char * this;
{
  return *(undefined4 *)(this + 0xc);
}

/* TType__getBasicType @ 0x97c314c0 (12 bytes) */
int TType__getBasicType(this)
  unsigned char * this;
{
  return *(uint *)(this + 0x24) >> 0x13 & 0x3f;
}

/* TType__getQualifier @ 0x97c314cc (12 bytes) */
int TType__getQualifier(this)
  unsigned char * this;
{
  return *(uint *)(this + 0x24) >> 0x19;
}

/* TType__changeQualifier @ 0x97c314d8 (16 bytes) */
int TType__changeQualifier(this, qualifier)
  unsigned char * this;
  int qualifier;
{
  *(uint *)(this + 0x24) = qualifier << 0x19 | *(uint *)(this + 0x24) & 0x1ffffff;
  return (int)this;
}

/* TType__getNominalSize @ 0x97c314e8 (16 bytes) */
int TType__getNominalSize(this)
  unsigned char * this;
{
  return (int)(*(uint *)(this + 0x24) << 0xd | *(uint *)(this + 0x24) >> 0x13) >> 0x18;
}

/* std___Rb_tree_rotate_left @ 0x97c314f8 (92 bytes) */
int std___Rb_tree_rotate_left(x, root)
  unsigned char * x;
  unsigned char ** root;
{
  int xParent;
  int innerSubtree;
  unsigned char * y;
  
  y = *(unsigned char **)(x + 0xc);
  innerSubtree = *(int *)(y + 8);
  *(int *)(x + 0xc) = innerSubtree;
  if (innerSubtree != 0) {
    *(unsigned char **)(innerSubtree + 4) = x;
  }
  *(undefined4 *)(y + 4) = *(undefined4 *)(x + 4);
  if (x == *root) {
    *root = y;
  }
  else {
    xParent = *(int *)(x + 4);
    if (x == *(unsigned char **)(xParent + 8)) {
      *(unsigned char **)(xParent + 8) = y;
    }
    else {
      *(unsigned char **)(xParent + 0xc) = y;
    }
  }
  *(unsigned char **)(x + 4) = y;
  *(unsigned char **)(y + 8) = x;
  return (int)x;
}

/* std___Rb_tree_rotate_right @ 0x97c31554 (92 bytes) */
int std___Rb_tree_rotate_right(x, root)
  unsigned char * x;
  unsigned char ** root;
{
  int xParent;
  int innerSubtree;
  unsigned char * y;
  
  y = *(unsigned char **)(x + 8);
  innerSubtree = *(int *)(y + 0xc);
  *(int *)(x + 8) = innerSubtree;
  if (innerSubtree != 0) {
    *(unsigned char **)(innerSubtree + 4) = x;
  }
  *(undefined4 *)(y + 4) = *(undefined4 *)(x + 4);
  if (x == *root) {
    *root = y;
  }
  else {
    xParent = *(int *)(x + 4);
    if (x == *(unsigned char **)(xParent + 0xc)) {
      *(unsigned char **)(xParent + 0xc) = y;
    }
    else {
      *(unsigned char **)(xParent + 8) = y;
    }
  }
  *(unsigned char **)(x + 4) = y;
  *(unsigned char **)(y + 0xc) = x;
  return (int)x;
}

/* __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE6assignERKS3_ @ 0x97c315b0 (200 bytes) */
int __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE6assignERKS3_(this, text)
  void *this;
  unsigned char * text;
{
  int *refCountPtr;
  int *srcRefCountPtr;
  int oldRefCount;
  int adoptedData;
  int oldData;
  int thisAlloc [4];
  int srcPool;
  
  adoptedData = *(int *)(text + 4);
  if ((void *)(*(int *)((int)this + 4) + -0xc) != (void *)(adoptedData + -0xc)) {
    srcPool = *(int *)text;
    thisAlloc[0] = *(int *)this;
    if ((*(int *)(adoptedData + -4) < 0) || (thisAlloc[0] != srcPool)) {
      adoptedData = __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE4_Rep8_M_cloneERKS2_m
                        ((void *)(adoptedData + -0xc),(unsigned char *)thisAlloc,0);
    }
    else {
      srcRefCountPtr = (int *)(adoptedData + -4);
      atomicAddWord(srcRefCountPtr,1);
    }
    oldData = *(int *)((int)this + 4);
    refCountPtr = (int *)(oldData + -4);
    oldRefCount = atomicAddWord(refCountPtr,-1);
    if (oldRefCount < 1) {
      __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE4_Rep10_M_destroyERKS2_
                ((unsigned char *)(oldData + -0xc),(unsigned char *)thisAlloc);
    }
    *(int *)((int)this + 4) = adoptedData;
  }
  return this;
}

/* std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux @ 0x97c31678 (252 bytes) */
int std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux(this, position, x)
  unsigned char * this;
  undefined4 *position;
  undefined4 *x;
{
  int rr_;
  int finishAfterCopy;
  int oldFinish;
  uint tailBytes;
  int oldSize;
  undefined4 *finish;
  int newLen;
  void *newStart;
  void *newFinish;
  undefined4 xCopy;
  size_t prefixBytes;
  
  rr_ = (int)this;
  finish = *(undefined4 **)(this + 8);
  if (finish == *(undefined4 **)(this + 0xc)) {
    newLen = 1;
    oldSize = (int)finish - *(int *)(this + 4) >> 2;
    if (oldSize != 0) {
      newLen = oldSize << 1;
    }
    rr_ = (int)TPoolAllocator__allocate(*(unsigned char **)this,newLen * 4);
    newStart = (void *)rr_;
    prefixBytes = (int)position - (int)*(void **)(this + 4);
    rr_ = (int)_memmove(newStart,*(void **)(this + 4),prefixBytes);
    if ((int)newStart + prefixBytes != 0) {
      *(undefined4 *)((int)newStart + prefixBytes) = *x;
    }
    oldFinish = *(int *)(this + 8);
    newFinish = (void *)((int)newStart + prefixBytes + 4);
    rr_ = (int)_memmove(newFinish,position,oldFinish - (int)position);
    *(void **)(this + 0xc) = (void *)((int)newStart + newLen * 4);
    *(int *)(this + 8) = (int)newFinish + (oldFinish - (int)position);
    *(void **)(this + 4) = newStart;
  }
  else {
    finishAfterCopy = 0;
    if (finish != (undefined4 *)0x0) {
      *finish = finish[-1];
      finishAfterCopy = *(int *)(this + 8);
    }
    *(int *)(this + 8) = finishAfterCopy + 4;
    tailBytes = (finishAfterCopy + -4) - (int)position & 0xfffffffc;
    xCopy = *x;
    rr_ = (int)_memmove((void *)(finishAfterCopy - tailBytes),position,tailBytes);
    *position = xCopy;
  }
  return rr_;
}

/* std__vector_TIntermNode__pool_allocator_TIntermNode_____erase @ 0x97c31774 (96 bytes) */
int std__vector_TIntermNode__pool_allocator_TIntermNode_____erase(retIter, vec, position)
  undefined4 *retIter;
  int vec;
  void *position;
{
  void *next;
  void *finish;
  
  finish = *(void **)(vec + 8);
  next = (void *)((int)position + 4);
  if (next != finish) {
    _memmove(position,next,(int)finish - (int)next);
    finish = *(void **)(vec + 8);
  }
  *(int *)(vec + 8) = (int)finish + -4;
  *retIter = position;
  return retIter;
}

/* std__vector_TIntermNode__pool_allocator_TIntermNode_____insert @ 0x97c317d4 (152 bytes) */
int std__vector_TIntermNode__pool_allocator_TIntermNode_____insert(retIter, vec, position, x)
  int *retIter;
  unsigned char * vec;
  undefined4 *position;
  undefined4 *x;
{
  int offsetBytes;
  undefined4 *finish;
  int start;
  
  finish = *(undefined4 **)(vec + 8);
  start = *(int *)(vec + 4);
  offsetBytes = (int)position - start;
  if ((finish == *(undefined4 **)(vec + 0xc)) || (position != finish)) {
    ((int (*)())std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux)(vec,position,x);
    start = *(int *)(vec + 4);
  }
  else {
    if (position != (undefined4 *)0x0) {
      *position = *x;
      start = *(int *)(vec + 4);
      finish = *(undefined4 **)(vec + 8);
    }
    *(undefined4 **)(vec + 8) = finish + 1;
  }
  *retIter = start + (offsetBytes >> 2) * 4;
  return retIter;
}

/* std__vector_TIntermNode__pool_allocator_TIntermNode______M_range_insert___gnu_cxx____normal_iterator_TIntermNode___std__vector_TIntermNode__pool_allocator_TIntermNode_____ @ 0x97c3186c (424 bytes) */
int std__vector_TIntermNode__pool_allocator_TIntermNode______M_range_insert___gnu_cxx____normal_iterator_TIntermNode___std__vector_TIntermNode__pool_allocator_TIntermNode_____(vec, position, first, last)
  undefined4 *vec;
  void *position;
  void *first;
  void *last;
{
  void *splitPoint;
  uint moveBytes;
  void *newFinish;
  void *tailSrc;
  void *newStart;
  ulong newBytes;
  undefined4 *result;
  void *newInsertPoint;
  size_t prefixBytes;
  size_t rangeBytes;
  uint elemsAfter;
  void *oldFinish;
  uint *minRef;
  void *newTailDst;
  int finishAtCopy;
  uint oldSize;
  uint n [5];
  
  result = vec;
  if (first != last) {
    rangeBytes = (int)last - (int)first;
    oldFinish = (void *)vec[2];
    n[0] = (int)rangeBytes >> 2;
    if ((uint)((int)(vec[3] - (int)oldFinish) >> 2) < n[0]) {
      minRef = n;
      oldSize = (int)((int)oldFinish - (int)vec[1]) >> 2;  /* stock srawi (0xb6980): size() is a signed pointer difference / 4 */
      if (n[0] <= oldSize) {
        minRef = &oldSize;
      }
      newBytes = (oldSize + *minRef) * 4;
      newStart = (void *)TPoolAllocator__allocate((unsigned char *)*vec,newBytes);
      prefixBytes = (int)position - (int)vec[1];
      newInsertPoint = (void *)((int)newStart + prefixBytes);
      _memmove(newStart,(void *)vec[1],prefixBytes);
      newTailDst = (void *)((int)newInsertPoint + rangeBytes);
      _memmove(newInsertPoint,first,rangeBytes);
      finishAtCopy = vec[2];
      result = _memmove(newTailDst,position,finishAtCopy - (int)position);
      vec[3] = (void *)((int)newStart + newBytes);
      vec[2] = (int)newTailDst + (finishAtCopy - (int)position);
      vec[1] = newStart;
    }
    else {
      elemsAfter = (int)oldFinish - (int)position >> 2;
      if (n[0] < elemsAfter) {
        tailSrc = (void *)((int)oldFinish + n[0] * -4);
        _memmove(oldFinish,tailSrc,(int)oldFinish - (int)tailSrc);
        vec[2] = vec[2] + n[0] * 4;
        moveBytes = (int)oldFinish + (n[0] * -4 - (int)position) & 0xfffffffc;
        _memmove((void *)((int)oldFinish - moveBytes),position,moveBytes);
      }
      else {
        splitPoint = (void *)((int)first + elemsAfter * 4);
        _memmove(oldFinish,splitPoint,(int)last - (int)splitPoint);
        newFinish = (void *)(vec[2] + (n[0] - elemsAfter) * 4);
        vec[2] = newFinish;
        _memmove(newFinish,position,(int)oldFinish - (int)position);
        rangeBytes = (int)splitPoint - (int)first;
        vec[2] = vec[2] + elemsAfter * 4;
      }
      result = _memmove(position,first,rangeBytes);
    }
  }
  return result;
}

/* std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string_____operator_ @ 0x97c31a14 (280 bytes) */
int std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string_____operator_( unsigned char
              *this, unsigned char *source)

{
  int rightmostNode;
  int rightChild;
  int leftChild;
  int leftmostNode;
  undefined4 copiedRoot;
  
  if (this != (unsigned char
               *)source) {
    if (*(int *)(this + 8) != 0) {
      ((int (*)())std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_erase)(this,*(unsigned char **)(*(int *)(this + 4) + 4));
      *(int *)(*(int *)(this + 4) + 8) = *(int *)(this + 4);
      *(undefined4 *)(*(int *)(this + 4) + 4) = 0;
      *(int *)(*(int *)(this + 4) + 0xc) = *(int *)(this + 4);
      *(undefined4 *)(this + 8) = 0;
    }
    *(undefined4 *)(this + 8) = 0;
    if (*(unsigned char **)(*(int *)(source + 4) + 4) == (unsigned char *)0x0) {
      *(undefined4 *)(*(int *)(this + 4) + 4) = 0;
      *(int *)(*(int *)(this + 4) + 8) = *(int *)(this + 4);
      *(int *)(*(int *)(this + 4) + 0xc) = *(int *)(this + 4);
    }
    else {
      copiedRoot = ((int (*)())std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_copy)(this,*(unsigned char **)(*(int *)(source + 4) + 4),
                        *(unsigned char **)(this + 4));
      *(undefined4 *)(*(int *)(this + 4) + 4) = copiedRoot;
      leftmostNode = *(int *)(*(int *)(this + 4) + 4);
      for (leftChild = *(int *)(leftmostNode + 8); leftChild != 0; leftChild = *(int *)(leftChild + 8)) {
        leftmostNode = leftChild;
      }
      *(int *)(*(int *)(this + 4) + 8) = leftmostNode;
      rightmostNode = *(int *)(*(int *)(this + 4) + 4);
      for (rightChild = *(int *)(rightmostNode + 0xc); rightChild != 0; rightChild = *(int *)(rightChild + 0xc)) {
        rightmostNode = rightChild;
      }
      *(int *)(*(int *)(this + 4) + 0xc) = rightmostNode;
      *(undefined4 *)(this + 8) = *(undefined4 *)(source + 8);
    }
  }
  return this;
}

/* std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_copy @ 0x97c31b2c (280 bytes) */
int std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_copy( unsigned char
          *this, unsigned char *srcRoot, unsigned char *parentNode)

{
  undefined4 copiedSubtree;
  undefined4 nodeColor;
  unsigned char * newRoot;
  unsigned char * newNode;
  unsigned char * prevNode;
  unsigned char * srcRight;
  undefined4 *srcNode;
  
  newRoot = (unsigned char *)TPoolAllocator__allocate(*(unsigned char **)this,0x20);
  if (newRoot + 0x10 != (unsigned char *)0x0) {
    __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1ERKS3_(newRoot + 0x10,(unsigned char *)(srcRoot + 0x10))
    ;
    __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1ERKS3_(newRoot + 0x18,(unsigned char *)(srcRoot + 0x18))
    ;
  }
  nodeColor = *(undefined4 *)srcRoot;
  *(undefined4 *)(newRoot + 0xc) = 0;
  prevNode = *(unsigned char **)(srcRoot + 0xc);
  *(undefined4 *)newRoot = nodeColor;
  *(unsigned char **)(newRoot + 4) = parentNode;
  *(undefined4 *)(newRoot + 8) = 0;
  if (prevNode != (unsigned char *)0x0) {
    copiedSubtree = ((int (*)())std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_copy)(this,prevNode,newRoot);
    *(undefined4 *)(newRoot + 0xc) = copiedSubtree;
  }
  prevNode = newRoot;
  for (srcNode = *(undefined4 **)(srcRoot + 8); srcNode != (undefined4 *)0x0;
      srcNode = (undefined4 *)srcNode[2]) {
    newNode = (unsigned char *)TPoolAllocator__allocate(*(unsigned char **)this,0x20);
    if (newNode + 0x10 != (unsigned char *)0x0) {
      __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1ERKS3_(newNode + 0x10,(unsigned char *)(srcNode + 4));
      __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1ERKS3_(newNode + 0x18,(unsigned char *)(srcNode + 6));
    }
    *(undefined4 *)(newNode + 0xc) = 0;
    srcRight = (unsigned char *)srcNode[3];
    nodeColor = *srcNode;
    *(undefined4 *)(newNode + 8) = 0;
    *(undefined4 *)newNode = nodeColor;
    *(unsigned char **)(newNode + 4) = prevNode;
    *(unsigned char **)(prevNode + 8) = newNode;
    if (srcRight != (unsigned char *)0x0) {
      copiedSubtree = ((int (*)())std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_copy)(this,srcRight,newNode);
      *(undefined4 *)(newNode + 0xc) = copiedSubtree;
    }
    prevNode = newNode;
  }
  return newRoot;
}

/* TType__setStructSize @ 0x97c31c44 (284 bytes) */
int TType__setStructSize(this, fields)
  unsigned char * this;
  unsigned char * fields;
{
  int memberSize;
  int *memberType;
  int totalSize;
  int *entry;
  
  totalSize = 0;
  entry = *(int **)(fields + 4);
  do {
    if (entry == *(int **)(fields + 8)) {
      *(int *)(this + 0x18) = totalSize;
      return totalSize;
    }
    memberSize = (**(code **)(*(int *)*entry + 0x38))((int *)*entry);
    if (memberSize == 0) {
      memberSize = (**(code **)(*(int *)*entry + 0x34))((int *)*entry);
      if ((memberSize != 0) ||
         (memberSize = (**(code **)(*(int *)*entry + 0x3c))((int *)*entry), memberSize != 0)) {
        memberSize = (**(code **)(*(int *)*entry + 0x30))((int *)*entry);
        goto setTotalSize;
      }
      if (*(unsigned char **)(*entry + 8) != (unsigned char *)0x0) {
        memberSize = ((int (*)())TType__setStructSize)(this,*(unsigned char **)(*entry + 8));
        goto setTotalSize;
      }
      totalSize = totalSize + 1;
    }
    else {
      memberType = (int *)*entry;
      if ((unsigned char *)memberType[2] == (unsigned char *)0x0) {
        memberSize = (**(code **)(*memberType + 0x30))(memberType);
      }
      else {
        memberSize = ((int (*)())TType__setStructSize)(this,(unsigned char *)memberType[2]);
      }
      memberSize = memberSize * *(int *)(*entry + 4);
setTotalSize:
      totalSize = totalSize + memberSize;
    }
    entry = entry + 2;
  } while( true );
}

/* TIntermNode__getLine @ 0x97c31d60 (8 bytes) */
int TIntermNode__getLine(this)
  unsigned char * this;
{
  return *(undefined4 *)(this + 4);
}

/* TIntermNode__setLine @ 0x97c31d68 (8 bytes) */
int TIntermNode__setLine(this, line)
  unsigned char * this;
  int line;
{
  *(int *)(this + 4) = line;
  return (int)this;
}

/* TIntermNode__getAsConstantUnion @ 0x97c31d70 (8 bytes) */
int TIntermNode__getAsConstantUnion()
{
  return 0;
}

/* TIntermNode__getAsAggregate @ 0x97c31d78 (8 bytes) */
int TIntermNode__getAsAggregate()
{
  return 0;
}

/* TIntermNode__getAsBinaryNode @ 0x97c31d80 (8 bytes) */
int TIntermNode__getAsBinaryNode()
{
  return 0;
}

/* TIntermNode__getAsSelectionNode @ 0x97c31d88 (8 bytes) */
int TIntermNode__getAsSelectionNode()
{
  return 0;
}

/* TIntermNode__getAsSymbolNode @ 0x97c31d90 (8 bytes) */
int TIntermNode__getAsSymbolNode()
{
  return 0;
}

/* TIntermTyped__getAsTyped @ 0x97c31d98 (4 bytes) */
int TIntermTyped__getAsTyped(arg0)
  int arg0;
{
  return arg0;
}

/* TIntermTyped__setType @ 0x97c31d9c (152 bytes) */
int TIntermTyped__setType(this, srcType)
  unsigned char * this;
  unsigned char * srcType;
{
  uint nominalSizeBits;
  uint qualifierBits;
  uint basicTypeBits;
  uint matrixBit;
  uint oldBits;
  undefined4 structure;
  undefined4 word20;
  undefined4 word1c;
  undefined4 structureSize;
  undefined4 fieldName;
  undefined4 word14;
  undefined4 typeName;
  
  structure = *(undefined4 *)(srcType + 8);
  fieldName = *(undefined4 *)(srcType + 0xc);
  typeName = *(undefined4 *)(srcType + 0x10);
  word14 = *(undefined4 *)(srcType + 0x14);
  structureSize = *(undefined4 *)(srcType + 0x18);
  word1c = *(undefined4 *)(srcType + 0x1c);
  word20 = *(undefined4 *)(srcType + 0x20);
  *(undefined4 *)(this + 0xc) = *(undefined4 *)(srcType + 4);
  *(undefined4 *)(this + 0x10) = structure;
  *(undefined4 *)(this + 0x14) = fieldName;
  *(undefined4 *)(this + 0x18) = typeName;
  *(undefined4 *)(this + 0x1c) = word14;
  *(undefined4 *)(this + 0x20) = structureSize;
  *(undefined4 *)(this + 0x24) = word1c;
  *(undefined4 *)(this + 0x28) = word20;
  oldBits = *(uint *)(this + 0x2c);
  qualifierBits = *(uint *)(srcType + 0x24) & 0xfe000000;
  *(uint *)(this + 0x2c) = qualifierBits | oldBits & 0x1ffffff;
  basicTypeBits = (*(uint *)(srcType + 0x24) >> 0x13 & 0x3f) << 0x13;
  *(uint *)(this + 0x2c) = basicTypeBits | qualifierBits | oldBits & 0x7ffff;
  nominalSizeBits = *(uint *)(srcType + 0x24) & 0x7f800;
  *(uint *)(this + 0x2c) = nominalSizeBits | basicTypeBits | qualifierBits | oldBits & 0x7ff;
  matrixBit = (*(uint *)(srcType + 0x24) >> 10 & 1) << 10;
  *(uint *)(this + 0x2c) = matrixBit | nominalSizeBits | basicTypeBits | qualifierBits | oldBits & 0x3ff;
  *(uint *)(this + 0x2c) =
       (*(uint *)(srcType + 0x24) >> 9 & 1) << 9 | matrixBit | nominalSizeBits | basicTypeBits | qualifierBits | oldBits & 0x1ff;
  return;
}

/* TIntermTyped__getType @ 0x97c31e34 (192 bytes) */
int TIntermTyped__getType(retType, node)
  undefined4 *retType;
  int node;
{
  int rr_;
  uint nominalSizeBits;
  uint qualifierBits;
  uint basicTypeBits;
  uint matrixBit;
  uint oldBits;
  undefined4 word1c;
  undefined4 structureSize;
  undefined4 word14;
  undefined4 typeName;
  undefined4 fieldName;
  undefined4 structure;
  undefined4 word20;
  
  rr_ = (int)retType;
  word20 = *(undefined4 *)(node + 0x28);
  structure = *(undefined4 *)(node + 0x10);
  fieldName = *(undefined4 *)(node + 0x14);
  typeName = *(undefined4 *)(node + 0x18);
  word14 = *(undefined4 *)(node + 0x1c);
  structureSize = *(undefined4 *)(node + 0x20);
  word1c = *(undefined4 *)(node + 0x24);
  retType[1] = *(undefined4 *)(node + 0xc);
  retType[2] = structure;
  retType[3] = fieldName;
  retType[4] = typeName;
  retType[5] = word14;
  retType[6] = structureSize;
  retType[7] = word1c;
  retType[8] = word20;
  *retType = &PTR___ZN5TTypeD1Ev_a7b7cff8;
  oldBits = retType[9];
  qualifierBits = *(uint *)(node + 0x2c) & 0xfe000000;
  retType[9] = qualifierBits | oldBits & 0x1ffffff;
  basicTypeBits = (*(uint *)(node + 0x2c) >> 0x13 & 0x3f) << 0x13;
  retType[9] = basicTypeBits | qualifierBits | oldBits & 0x7ffff;
  nominalSizeBits = *(uint *)(node + 0x2c) & 0x7f800;
  retType[9] = nominalSizeBits | basicTypeBits | qualifierBits | oldBits & 0x7ff;
  matrixBit = (*(uint *)(node + 0x2c) >> 10 & 1) << 10;
  retType[9] = matrixBit | nominalSizeBits | basicTypeBits | qualifierBits | oldBits & 0x3ff;
  retType[9] = (*(uint *)(node + 0x2c) >> 9 & 1) << 9 |
               matrixBit | nominalSizeBits | basicTypeBits | qualifierBits | oldBits & 0x1ff;
  return rr_;
}

/* TIntermTyped__getTypePointer @ 0x97c31ef4 (8 bytes) */
int TIntermTyped__getTypePointer(this)
  unsigned char * this;
{
  return this + 8;
}

/* TIntermTyped__getBasicType @ 0x97c31efc (12 bytes) */
int TIntermTyped__getBasicType(this)
  unsigned char * this;
{
  return *(uint *)(this + 0x2c) >> 0x13 & 0x3f;
}

/* TIntermTyped__getQualifier @ 0x97c31f08 (12 bytes) */
int TIntermTyped__getQualifier(this)
  unsigned char * this;
{
  return *(uint *)(this + 0x2c) >> 0x19;
}

/* TIntermTyped__getNominalSize @ 0x97c31f14 (16 bytes) */
int TIntermTyped__getNominalSize(this)
  unsigned char * this;
{
  return (int)(*(uint *)(this + 0x2c) << 0xd | *(uint *)(this + 0x2c) >> 0x13) >> 0x18;
}

/* TIntermTyped__getSize @ 0x97c31f24 (40 bytes) */
int TIntermTyped__getSize(this)
  unsigned char * this;
{
  uint typeBits;
  int nominalSize;
  
  typeBits = *(uint *)(this + 0x2c);
  if ((typeBits & 0x400) != 0) {
    nominalSize = (int)(typeBits << 0xd | typeBits >> 0x13) >> 0x18;
    return nominalSize * nominalSize;
  }
  return (int)(typeBits << 0xd | typeBits >> 0x13) >> 0x18;
}

/* TIntermTyped__isMatrix @ 0x97c31f4c (12 bytes) */
int TIntermTyped__isMatrix(this)
  unsigned char * this;
{
  return *(uint *)(this + 0x2c) >> 10 & 1;
}

/* TIntermTyped__isArray @ 0x97c31f58 (12 bytes) */
int TIntermTyped__isArray(this)
  unsigned char * this;
{
  return *(uint *)(this + 0x2c) >> 9 & 1;
}

/* TIntermTyped__isVector @ 0x97c31f64 (40 bytes) */
int TIntermTyped__isVector(this)
  unsigned char * this;
{
  uint typeBits;
  
  typeBits = *(uint *)(this + 0x2c);
  if ((int)(typeBits << 0xd | typeBits >> 0x13) >> 0x18 < 2) {
    return 0;
  }
  if ((typeBits & 0x400) != 0) {
    return 0;
  }
  return 1;
}

/* __ZN12TIntermTypedD1Ev @ 0x97c31f8c (52 bytes) */
int __ZN12TIntermTypedD1Ev(this)
  void *this;
{
  int rr_;
  rr_ = (int)this;
  *(undefined ***)this = &PTR_getLine_a7b7d040;
  *(undefined ***)((int)this + 8) = &PTR___ZN5TTypeD1Ev_a7b7cff8;
  return rr_;

}

/* __ZN12TIntermTypedD0Ev @ 0x97c31fc0 (52 bytes) */
int __ZN12TIntermTypedD0Ev(this)
  void *this;
{
  int rr_;
  rr_ = (int)this;
  *(undefined ***)this = &PTR_getLine_a7b7d040;
  *(undefined ***)((int)this + 8) = &PTR___ZN5TTypeD1Ev_a7b7cff8;
  return rr_;

}

/* std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_erase @ 0x97c31ff4 (192 bytes) */
int std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_erase( unsigned char
                *this, unsigned char *node)

{
  int firstData;
  int *refCountPtr;
  int oldRefCount;
  int secondData;
  unsigned char * leftChild;
  undefined4 secondAlloc [4];
  undefined4 firstAlloc [5];
  if (node != (unsigned char *)0x0) {
    do {
      ((int (*)())std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string______M_erase)(this,*(unsigned char **)(node + 0xc));
      secondAlloc[0] = *(undefined4 *)(node + 0x18);
      secondData = *(int *)(node + 0x1c);
      refCountPtr = (int *)(secondData + -4);
      leftChild = *(unsigned char **)(node + 8);
      oldRefCount = atomicAddWord(refCountPtr,-1);
      if (oldRefCount < 1) {
        __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE4_Rep10_M_destroyERKS2_
                  ((unsigned char *)(secondData + -0xc),secondAlloc);
      }
      firstData = *(int *)(node + 0x14);
      firstAlloc[0] = *(undefined4 *)(node + 0x10);
      refCountPtr = (int *)(firstData + -4);
      oldRefCount = atomicAddWord(refCountPtr,-1);
      if (oldRefCount < 1) {
        __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE4_Rep10_M_destroyERKS2_
                  ((unsigned char *)(firstData + -0xc),firstAlloc);
      }
      node = leftChild;
    } while (leftChild != (unsigned char *)0x0);
  }
  return;
}

/* TIntermNode__getAsTyped @ 0x97c320b4 (8 bytes) */
int TIntermNode__getAsTyped()
{
  return 0;
}

/* __ZN11TIntermNodeD1Ev @ 0x97c320bc (36 bytes) */
int __ZN11TIntermNodeD1Ev(this)
  void *this;
{
  int rr_;
  rr_ = (int)this;
  *(undefined ***)this = &PTR_getLine_a7b7d040;
  return rr_;

}

/* __ZN11TIntermNodeD0Ev @ 0x97c320e0 (36 bytes) */
int __ZN11TIntermNodeD0Ev(this)
  void *this;
{
  int rr_;
  rr_ = (int)this;
  *(undefined ***)this = &PTR_getLine_a7b7d040;
  return rr_;

}

/* getQualifierString @ 0x97c32104 (280 bytes) */
int getQualifierString(qualifier)
  undefined4 qualifier;
{
  switch(qualifier) {
  case 0:
    return "Temporary";
  case 1:
    return "Global";
  case 2:
  case 0xc:
    return "const";
  case 3:
    return "attribute";
  case 4:
  case 5:
    return "varying";
  case 6:
    return "uniform";
  case 7:
    return "input";
  case 8:
    return "output";
  case 9:
    return "in";
  case 10:
    return "out";
  case 0xb:
    return "inout";
  case 0xd:
    return "Position";
  case 0xe:
    return "PointSize";
  case 0xf:
    return "ClipVertex";
  case 0x10:
    return "Face";
  case 0x11:
    return "FragCoord";
  case 0x12:
    return "FragColor";
  case 0x13:
    return "FragDepth";
  default:
    return "unknown qualifier";
  }
}

/* TType__getBasicString @ 0x97c3226c (220 bytes) */
int TType__getBasicString(this)
  undefined4 this;
{
  switch(this) {
  case 0:
    return "void";
  case 1:
    return "float";
  case 2:
    return "int";
  case 3:
    return "bool";
  default:
    return "unknown type";
  case 5:
    return "sampler1D";
  case 6:
    return "sampler2D";
  case 7:
    return "sampler3D";
  case 8:
    return "samplerCube";
  case 9:
    return "sampler1DShadow";
  case 10:
    return "sampler2DShadow";
  case 0xb:
    return "sampler2DRect";
  case 0xc:
    return "sampler2DRectShadow";
  case 0xe:
    return "structure";
  }
}

/* TIntermSymbol__getId @ 0x97c32384 (8 bytes) */
int TIntermSymbol__getId(this)
  unsigned char * this;
{
  return *(undefined4 *)(this + 0x30);
}

/* TIntermSymbol__getSymbol @ 0x97c3238c (8 bytes) */
int TIntermSymbol__getSymbol(this)
  unsigned char * this;
{
  return this + 0x34;
}

/* TIntermSymbol__getAsSymbolNode @ 0x97c32394 (4 bytes) */
int TIntermSymbol__getAsSymbolNode(arg0)
  int arg0;
{
  return arg0;
}

/* TIntermConstantUnion__getAsConstantUnion @ 0x97c32398 (4 bytes) */
int TIntermConstantUnion__getAsConstantUnion(arg0)
  int arg0;
{
  return arg0;
}

/* ======================================================================================================================================
 * OpenGL 2 backport (tiger-opengl2-backport #15/#20, Dec 2026): GLSL 1.20 array constructors, array initializers and length().
 * NEW code, not in the stock binary. The grammar rules 216-220 (tables gl2_yy* at the end of part_006.c) call these from yyparse.
 *   - the array constructor type float[3] is the constructor op of float with 0x8000 and the count N << 16 or'ed in (function+0x4c);
 *   - rule 14 (function_call) turns a call of such a constructor into the argument aggregate typed as an array (gl2_arrayCtorCall);
 *   - rules 219/220 (single_declaration with initializer) declare the array and lower the initializer to one element assignment a[i] = e_i;
 *   - rule 218 (array.length()) becomes an int constant.
 * Value stack entries are 0x2c bytes: +0 line, +4 op/string, +8 node, +0x10.. type words (see notes_ttype_layout.md).
 * ====================================================================================================================================== */
/* The 1.20 array syntax is rejected for older versions (#version 110 / none). _cpp+0x158 holds the shader version (see #12). */
int gl2_require120(parseContext, line, what)
  int parseContext;
  char * line;
  char * what;
{
  if (*(int *)(_cpp + 0x158) == 120) {
    return 1;
  }
  TParseContext__error(parseContext,line," this syntax requires #version 120",what,"",0,0,0);
  TParseContext__recover(parseContext);
  return 0;
}

unsigned char * gl2_makeIntConst(parseContext, value, line)
  int parseContext;
  int value;
  uint line;
{
  uint typeBuf [10];
  int i;
  unsigned char * constArray;
  
  for (i = 0; i < 10; i = i + 1) {
    typeBuf[i] = 0;
  }
  typeBuf[0] = (uint)&PTR___ZN5TTypeD1Ev_a7b7d640;
  typeBuf[9] = 0x4100800;
  constArray = (unsigned char *)TPoolAllocator__allocate((unsigned char *)GetGlobalPoolAllocator(),4);
  *(int *)constArray = value;
  return (unsigned char *)TIntermediate__addConstantUnion(*(unsigned char **)parseContext,constArray,(unsigned char *)typeBuf,line);
}

/* Number of children of an aggregate node, -1 when the node is not an aggregate. */
int gl2_seqCount(node)
  unsigned char * node;
{
  int * aggregate;
  int sequence;
  
  if (node == (unsigned char *)0x0) {
    return -1;
  }
  aggregate = (int *)(**(code **)(*(uint *)node + 0x1c))(node);
  if (aggregate == (int *)0x0) {
    return -1;
  }
  sequence = (**(code **)(*aggregate + 100))(aggregate);
  return (*(int *)(sequence + 8) - *(int *)(sequence + 4)) >> 2;
}

unsigned char * gl2_seqChild(node, index)
  unsigned char * node;
  int index;
{
  int * aggregate;
  int sequence;
  
  aggregate = (int *)(**(code **)(*(uint *)node + 0x1c))(node);
  sequence = (**(code **)(*aggregate + 100))(aggregate);
  return *(unsigned char **)(*(int *)(sequence + 4) + index * 4);
}

/* Innermost declaration of a variable by name (TString *), 0 if none. */
unsigned char * gl2_findVariable(parseContext, name)
  int parseContext;
  unsigned char * name;
{
  int * levels;
  int begin;
  int idx;
  int current;
  int found [4];
  int symbol;
  
  levels = *(int **)(parseContext + 4);
  begin = *levels;
  for (idx = ((levels[1] - begin) >> 2) + -1; -1 < idx; idx = idx + -1) {
    current = *(int *)(begin + idx * 4);
    std___Rb_tree_std__string_std__pair_std__string_const_TSymbol___std___Select1st_std__pair_std__string_const_TSymbol____std__less_std__string__pool_allocator_std__pair_std__string_const_TSymbol______find((unsigned char *)found,current,name);
    if (found[0] != *(int *)(current + 4)) {
      symbol = *(int *)(found[0] + 0x18);
      if (symbol != 0) {
        return (unsigned char *)symbol;
      }
    }
  }
  return (unsigned char *)0x0;
}

/* Constant positive int value of a constant_expression node, 0 when it is not one. */
int gl2_constIntValue(node)
  int * node;
{
  int * unionNode;
  int basicType;
  
  if (node == (int *)0x0) {
    return 0;
  }
  unionNode = (int *)(**(code **)(*node + 0x18))(node);
  if (unionNode == (int *)0x0) {
    return 0;
  }
  basicType = (**(code **)(*unionNode + 0x40))(unionNode);
  if ((basicType != 2) || (*(int *)unionNode[0xc] < 1)) {
    return 0;
  }
  return *(int *)unionNode[0xc];
}

/* Rules 216/217: constructor_identifier [ constant_expression ] / [ ].  entry = the constructor_identifier value, sizeEntry = the constant_expression
 * entry (0 for the unsized form). Returns the constructor op word of the array constructor. */
uint gl2_arrayCtorOp(parseContext, entry, sizeEntry)
  int parseContext;
  unsigned char * entry;
  unsigned char * sizeEntry;
{
  uint op;
  int count;
  
  op = *(uint *)(entry + 4);
  count = 0;
  if (gl2_require120(parseContext,*(char **)entry,"[") == 0) {
    return op;
  }
  if ((op & 0x8000) != 0) {
    TParseContext__error(parseContext,*(char **)entry," arrays of arrays are not supported","[","",0,0,0);
    TParseContext__recover(parseContext);
    return op;
  }
  if (op == 0x75) {
    TParseContext__error(parseContext,*(char **)entry," array constructors of structures are not supported","[","",0,0,0);
    TParseContext__recover(parseContext);
    return op;
  }
  if (sizeEntry != (unsigned char *)0x0) {
    count = gl2_constIntValue(*(int **)(sizeEntry + 8));
    if ((count < 1) || (0x7fff < count)) {
      TParseContext__error(parseContext,*(char **)entry," array size must be a positive integer constant","[","",0,0,0);
      TParseContext__recover(parseContext);
      count = 1;
    }
  }
  return op | 0x8000 | (uint)count << 16;
}

/* Rule 14 with an array constructor: the argument aggregate becomes an array-typed node (EOpNull aggregate). */
unsigned char * gl2_arrayCtorCall(parseContext, argsNode, opWord, line)
  int parseContext;
  unsigned char * argsNode;
  uint opWord;
  uint line;
{
  uint typeBuf [10];
  uint op;
  uint basic;
  uint size;
  uint matrix;
  int count;
  int i;
  int declared;
  unsigned char * node;
  
  op = opWord & 0xff;
  declared = (int)(opWord >> 16 & 0x7fff);
  /* function_call_header_with_parameters hands over the first argument itself and only builds the aggregate from the second one on:
   * setAggregateOperator(EOpNull) wraps a lone argument (and keeps an existing argument list). */
  if (argsNode != (unsigned char *)0x0) {
    argsNode = (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,argsNode,0,line);
  }
  count = gl2_seqCount(argsNode);
  if ((count < 1) || ((declared != 0) && (count != declared))) {
    TParseContext__error(parseContext,(char *)line," wrong number of arguments for the array constructor","constructor","",0,0,0);
    TParseContext__recover(parseContext);
    return (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,(unsigned char *)0x0,op,line);
  }
  if (op < 0x66 || 0x74 < op) {
    TParseContext__error(parseContext,(char *)line," unsupported array constructor type","constructor","",0,0,0);
    TParseContext__recover(parseContext);
    return (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,(unsigned char *)0x0,op,line);
  }
  matrix = 0;
  size = 1;
  if (op == 0x66) { basic = 2; }
  else if (op == 0x67) { basic = 3; }
  else if (op == 0x68) { basic = 1; }
  else if (op < 0x6c) { basic = 1; size = op - 0x67; }
  else if (op < 0x6f) { basic = 3; size = op - 0x6a; }
  else if (op < 0x72) { basic = 2; size = op - 0x6d; }
  else { basic = 1; size = op - 0x70; matrix = 1; }
  for (i = 0; i < 10; i = i + 1) {
    typeBuf[i] = 0;
  }
  typeBuf[0] = (uint)&PTR___ZN5TTypeD1Ev_a7b7d640;
  typeBuf[1] = (uint)count;
  typeBuf[9] = basic << 0x13 | size << 0xb | matrix << 10 | 0x200;
  node = argsNode;
  (**(code **)(*(uint *)node + 0x34))(node,(unsigned char *)typeBuf);
  return node;
}

/* Implicit int -> float conversion of one array initializer element (GLSL 1.20 5.4.1). An int constant is converted at parse time (the
 * generic addConversion node of two int constants in a row was seen to misbehave in the back end: float a[2] = float[2](1, 0)). */
unsigned char * gl2_convertElement(parseContext, elemType, node, line)
  int parseContext;
  uint * elemType;
  unsigned char * node;
  uint line;
{
  uint nodeType [10];
  uint constType [10];
  int * unionNode;
  int i;
  unsigned char * converted;
  float value;
  unsigned char * constArray;
  
  (**(code **)(*(uint *)node + 0x38))(nodeType,node);
  if (((elemType[9] >> 0x13 & 0x3f) == 1) && ((nodeType[9] >> 0x13 & 0x3f) == 2) && ((elemType[9] & 0x7fe00) == 0x800) &&
      ((nodeType[9] & 0x7fe00) == 0x800)) {
    unionNode = (int *)(**(code **)(*(uint *)node + 0x18))(node);
    if (unionNode != (int *)0x0) {
      value = (float)*(int *)unionNode[0xc];
      for (i = 0; i < 10; i = i + 1) {
        constType[i] = 0;
      }
      constType[0] = (uint)&PTR___ZN5TTypeD1Ev_a7b7d640;
      constType[9] = 0x4080800;
      constArray = (unsigned char *)TPoolAllocator__allocate((unsigned char *)GetGlobalPoolAllocator(),4);
      *(float *)constArray = value;
      return (unsigned char *)TIntermediate__addConstantUnion(*(unsigned char **)parseContext,constArray,(unsigned char *)constType,line);
    }
  }
  converted = (unsigned char *)TIntermediate__addConversion(*(unsigned char **)parseContext,0x76,(unsigned char *)elemType,node);
  if (converted != (unsigned char *)0x0) {
    return converted;
  }
  return node;
}

/* Rules 219/220: fully_specified_type IDENTIFIER [ constant_expression ] = initializer (sizeEntry 0: IDENTIFIER [ ] = initializer).
 * Declares the array through arrayErrorCheck exactly like rules 123/124, then returns the aggregate of the assignments a[i] = e_i. */
unsigned char * gl2_arrayInitDecl(parseContext, typeEntry, identEntry, bracketEntry, sizeEntry, initEntry)
  int parseContext;
  unsigned char * typeEntry;
  unsigned char * identEntry;
  unsigned char * bracketEntry;
  unsigned char * sizeEntry;
  unsigned char * initEntry;
{
  uint elemType [10];
  uint initType [10];
  uint qualifier;
  uint line;
  int count;
  int declared;
  int i;
  int failed;
  int * levels;
  unsigned char * initNode;
  unsigned char * sizeNode;
  unsigned char * variable;
  unsigned char * symbolNode;
  unsigned char * indexNode;
  unsigned char * elemNode;
  unsigned char * assignNode;
  unsigned char * result;
  unsigned char * constArray;
  unsigned char * valueNode;
  
  line = *(uint *)identEntry;
  if (gl2_require120(parseContext,(char *)line,"=") == 0) {
    return (unsigned char *)0x0;
  }
  if (TParseContext__structQualifierErrorCheck(parseContext,line,typeEntry + 0x10,0,0,0,0) != 0) {
    TParseContext__recover(parseContext);
  }
  initNode = *(unsigned char **)(initEntry + 8);
  count = -1;
  if (initNode != (unsigned char *)0x0) {
    (**(code **)(*(uint *)initNode + 0x38))(initType,initNode);
    if ((initType[9] & 0x200) != 0) {
      count = (int)initType[1];
    }
  }
  if (count < 1) {
    TParseContext__error(parseContext,(char *)line," array initializer must be an array constructor","=","",0,0,0);
    TParseContext__recover(parseContext);
    return (unsigned char *)0x0;
  }
  declared = 0;
  sizeNode = (unsigned char *)0x0;
  if (sizeEntry != (unsigned char *)0x0) {
    sizeNode = *(unsigned char **)(sizeEntry + 8);
    declared = gl2_constIntValue((int *)sizeNode);
    if ((declared != 0) && (declared != count)) {
      TParseContext__error(parseContext,(char *)line," array initializer size does not match the declaration","=","",0,0,0);
      TParseContext__recover(parseContext);
      return (unsigned char *)0x0;
    }
  }
  if (sizeNode == (unsigned char *)0x0) {
    sizeNode = gl2_makeIntConst(parseContext,count,line);
  }
  /* a const array is declared as an ordinary variable (its elements are assigned below) */
  qualifier = *(uint *)(typeEntry + 0x14);
  if (qualifier == 2) {
    levels = *(int **)(parseContext + 4);
    qualifier = (uint)((uint)(levels[1] - *levels >> 2) < 4);
  }
  failed = TParseContext__arrayErrorCheck
                     (parseContext,*(unsigned char **)(bracketEntry),*(unsigned char **)(identEntry + 4),*(uint *)(typeEntry + 0x10),qualifier,
                      *(uint *)(typeEntry + 0x18),*(uint *)(typeEntry + 0x1c),*(uint *)(typeEntry + 0x20),*(unsigned char **)(typeEntry + 0x24),
                      *(undefined4 *)(typeEntry + 0x28),(int *)sizeNode);
  if (failed != 0) {
    TParseContext__recover(parseContext);
    return (unsigned char *)0x0;
  }
  variable = gl2_findVariable(parseContext,*(unsigned char **)(identEntry + 4));
  if (variable == (unsigned char *)0x0) {
    return (unsigned char *)0x0;
  }
  for (i = 0; i < 10; i = i + 1) {
    elemType[i] = *(uint *)(variable + 0xc + i * 4);
  }
  elemType[1] = 0;
  elemType[9] = elemType[9] & 0xfffffdff;
  result = (unsigned char *)0x0;
  for (i = 0; i < count; i = i + 1) {
    symbolNode = (unsigned char *)TIntermediate__addSymbol
                                     (*(unsigned char **)parseContext,*(uint *)(variable + 8),*(unsigned char **)(variable + 4),variable + 0xc,line);
    indexNode = gl2_makeIntConst(parseContext,i,line);
    elemNode = (unsigned char *)TIntermediate__addIndex(*(unsigned char **)parseContext,0x2d,symbolNode,indexNode,line);
    if (elemNode == (unsigned char *)0x0) {
      TParseContext__recover(parseContext);
      return result;
    }
    (**(code **)(*(uint *)elemNode + 0x34))(elemNode,(unsigned char *)elemType);
    valueNode = gl2_seqChild(initNode,i);
    valueNode = gl2_convertElement(parseContext,elemType,valueNode,line);
    assignNode = (unsigned char *)TIntermediate__addAssign
                                     (*(unsigned char **)parseContext,0x76,elemNode,valueNode,line);
    if (assignNode == (unsigned char *)0x0) {
      TParseContext__error(parseContext,(char *)line," array initializer element has the wrong type","=","",0,0,0);
      TParseContext__recover(parseContext);
      return result;
    }
    if (result == (unsigned char *)0x0) {
      result = (unsigned char *)TIntermediate__makeAggregate(*(unsigned char **)parseContext,assignNode,line);
    }
    else {
      result = (unsigned char *)TIntermediate__growAggregate(*(unsigned char **)parseContext,result,assignNode,line);
    }
  }
  return result;
}

/* Rule 218: postfix_expression . FIELD_SELECTION ( ).  baseEntry = the postfix_expression entry, fieldEntry = the FIELD_SELECTION token entry. */
unsigned char * gl2_arrayLength(parseContext, baseEntry, fieldEntry)
  int parseContext;
  unsigned char * baseEntry;
  unsigned char * fieldEntry;
{
  uint typeBuf [10];
  char * name;
  unsigned char * node;
  
  if (gl2_require120(parseContext,*(char **)fieldEntry,"length") == 0) {
    return gl2_makeIntConst(parseContext,1,*(uint *)fieldEntry);
  }
  name = *(char **)(*(int *)(fieldEntry + 4) + 4);
  node = *(unsigned char **)(baseEntry + 8);
  if ((name[0] == 'l') && (name[1] == 'e') && (name[2] == 'n') && (name[3] == 'g') && (name[4] == 't') && (name[5] == 'h') && (name[6] == '\0') &&
      (node != (unsigned char *)0x0)) {
    (**(code **)(*(uint *)node + 0x38))(typeBuf,node);
    if (((typeBuf[9] & 0x200) != 0) && (0 < (int)typeBuf[1])) {
      return gl2_makeIntConst(parseContext,(int)typeBuf[1],*(uint *)fieldEntry);
    }
  }
  TParseContext__error(parseContext,*(char **)fieldEntry," length() is only available for sized arrays","length","",0,0,0);
  TParseContext__recover(parseContext);
  return gl2_makeIntConst(parseContext,1,*(uint *)fieldEntry);
}

/* ===== OpenGL 2.x backport (tiger-opengl2-backport #15): GLSL 1.20 non-square matrices =====
 * matCxR (C columns, R rows) is the injected structure _bk_matCxR { vecR c0, c1, ... } (lexer rename and injection: part_003.c _yylex_CPP).
 * The structure type, its assignment, equality, parameters, returns and arrays come from the ordinary structure support; the functions below lower
 * the matrix-specific syntax to vector operations on its columns: m[i], matCxR(...), and + - * / between matrices, vectors and scalars.
 * Matrix kinds used below: 1 = float scalar, 2 = float vector (a = size), 3 = built-in square matrix (a = b = size), 4 = _bk_mat structure (a = C, b = R). */
int gl2_classify(node, aOut, bOut)
  unsigned char * node;
  int * aOut;
  int * bOut;
{
  uint t [10];
  uint basic;
  uint size;
  char * name;
  
  if (node == (unsigned char *)0x0) {
    return 0;
  }
  (**(code **)(*(uint *)node + 0x38))(t,node);
  if ((t[9] & 0x200) != 0) {
    return 0;
  }
  basic = t[9] >> 0x13 & 0x3f;
  size = t[9] >> 0xb & 0xff;
  if (basic == 0xe) {
    if (t[4] == 0) {
      return 0;
    }
    name = *(char **)(t[4] + 4);
    if ((name[0] == '_') && (name[1] == 'b') && (name[2] == 'k') && (name[3] == '_') && (name[4] == 'm') && (name[5] == 'a') && (name[6] == 't') &&
        (name[7] >= '2') && (name[7] <= '4') && (name[8] == 'x') && (name[9] >= '2') && (name[9] <= '4') && (name[10] == '\0')) {
      *aOut = name[7] - '0';
      *bOut = name[9] - '0';
      return 4;
    }
    return 0;
  }
  if ((basic != 1) || (size < 1) || (4 < size)) {
    return 0;
  }
  if ((t[9] & 0x400) != 0) {
    *aOut = (int)size;
    *bOut = (int)size;
    return 3;
  }
  if (size == 1) {
    return 1;
  }
  *aOut = (int)size;
  return 2;
}

/* Like gl2_classify, but int and bool scalars/vectors count as 1 / 2 too (the arguments of a matrix constructor are converted to float). */
int gl2_classifyArg(node, aOut, bOut)
  unsigned char * node;
  int * aOut;
  int * bOut;
{
  uint t [10];
  uint basic;
  uint size;
  int kind;
  
  kind = gl2_classify(node,aOut,bOut);
  if (kind != 0) {
    return kind;
  }
  (**(code **)(*(uint *)node + 0x38))(t,node);
  basic = t[9] >> 0x13 & 0x3f;
  size = t[9] >> 0xb & 0xff;
  if (((basic == 2) || (basic == 3)) && ((t[9] & 0x600) == 0) && (0 < size) && (size < 5)) {
    if (size == 1) {
      return 1;
    }
    *aOut = (int)size;
    return 2;
  }
  return 0;
}

/* 1 when either operand is a non-square matrix structure (the only case the operator hooks take over). */
int gl2_matInvolved(left, right)
  unsigned char * left;
  unsigned char * right;
{
  int a;
  int b;
  
  return (gl2_classify(left,&a,&b) == 4) || (gl2_classify(right,&a,&b) == 4);
}

void gl2_matError(parseContext, line, reason, token)
  int parseContext;
  char * line;
  char * reason;
  char * token;
{
  TParseContext__error(parseContext,line,reason,token,"",0,0,0);
  TParseContext__recover(parseContext);
}

/* A fresh TType of a float scalar / vector / built-in matrix (bits as the compiler builds them for temporaries). */
void gl2_floatType(t, size, matrix)
  uint * t;
  int size;
  int matrix;
{
  int i;
  
  for (i = 0; i < 10; i = i + 1) {
    t[i] = 0;
  }
  t[0] = (uint)&PTR___ZN5TTypeD1Ev_a7b7d640;
  t[9] = 0x80000 | (uint)size << 0xb | (uint)matrix << 10;
}


/* 1 when the vtable of node holds fn (a node kind is told by the kind-specific getAsXxxNode of its vtable). */
int gl2_vtableHas(node, fn)
  unsigned char * node;
  int fn;
{
  int slot;
  
  for (slot = 0; slot < 24; slot = slot + 1) {
    if (*(int *)(*(int *)node + slot * 4) == fn) {
      return 1;
    }
  }
  return 0;
}

/* A fresh copy of an expression tree. A node may have only one parent (RemoveAllTreeNodes destroys each node it reaches), and the lowering
 * reads one operand several times. Symbols, constants, index/field/swizzle/arithmetic nodes and constructors are copied; anything else
 * (function calls, unary operators) is reported and replaced by a constant. */
unsigned char * gl2_dup(parseContext, node, line)
  int parseContext;
  unsigned char * node;
  uint line;
{
  uint t [10];
  int * unionNode;
  int * aggregate;
  unsigned char * left;
  unsigned char * right;
  unsigned char * copy;
  int op;
  int count;
  int i;
  
  if (node == (unsigned char *)0x0) {
    return node;
  }
  if (gl2_vtableHas(node,(int)TIntermSymbol__getAsSymbolNode)) {
    return (unsigned char *)TIntermediate__addSymbol
                              (*(unsigned char **)parseContext,*(int *)(node + 0x30),node + 0x34,node + 8,(int)line);
  }
  unionNode = (int *)(**(code **)(*(uint *)node + 0x18))(node);
  if (unionNode != (int *)0x0) {
    (**(code **)(*(uint *)node + 0x38))(t,node);
    return (unsigned char *)TIntermediate__addConstantUnion(*(unsigned char **)parseContext,(unsigned char *)unionNode[0xc],(unsigned char *)t,line);
  }
  if (gl2_vtableHas(node,(int)TIntermBinary__getAsBinaryNode)) {
    op = *(int *)(node + 0x30);
    left = gl2_dup(parseContext,*(unsigned char **)(node + 0x34),line);
    right = gl2_dup(parseContext,*(unsigned char **)(node + 0x38),line);
    if ((op == 0x2d) || (op == 0x2e) || (op == 0x2f) || (op == 0x30)) {
      (**(code **)(*(uint *)node + 0x38))(t,node);
      copy = (unsigned char *)TIntermediate__addIndex(*(unsigned char **)parseContext,op,left,right,line);
      (**(code **)(*(uint *)copy + 0x34))(copy,(unsigned char *)t);
      return copy;
    }
    if ((op >= 0x26) && (op <= 0x29)) {
      /* TIntermBinary::promote turned a multiply into vector*scalar, vector*matrix, matrix*vector or matrix*scalar; the generic multiply redoes it */
      op = 0x15;
    }
    copy = gl2_binaryOp(parseContext,op,left,right,line);
    if ((copy == (unsigned char *)0x0) && (left != (unsigned char *)0x0) && (right != (unsigned char *)0x0)) {
      uint lt [10];
      uint rt [10];
      uint ot [10];
      char why [200];
      (**(code **)(*(uint *)left + 0x38))(lt,left);
      (**(code **)(*(uint *)right + 0x38))(rt,right);
      (**(code **)(*(uint *)node + 0x38))(ot,node);
      _sprintf(why," internal: cloning an operator node failed (op %d, left type %x struct %x, right type %x struct %x, original %x, original left %x right %x)",op,lt[9],lt[2],rt[9],rt[2],ot[9],0,0);
      gl2_matError(parseContext,(char *)line,why,"matrix");
    }
    return copy;
  }
  if (gl2_vtableHas(node,(int)TIntermUnary__compileNode)) {
    /* unary operator (-x, !x, a built-in function of one argument): same operator on a copy of the operand */
    (**(code **)(*(uint *)node + 0x38))(t,node);
    if ((0x65 < *(int *)(node + 0x30)) && (*(int *)(node + 0x30) < 0x76)) {
      /* a constructor-operator node of one argument */
      copy = (unsigned char *)TIntermediate__makeAggregate(*(unsigned char **)parseContext,gl2_dup(parseContext,*(unsigned char **)(node + 0x34),line),line);
      copy = (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,copy,*(int *)(node + 0x30),line);
      (**(code **)(*(uint *)copy + 0x34))(copy,(unsigned char *)t);
      return copy;
    }
    if (*(int *)(node + 0x30) == 0x10) {
      /* the int -> float conversion node of float(i) (the same call the constructor code makes) */
      copy = (unsigned char *)TIntermediate__addConversion(*(unsigned char **)parseContext,0x68,(unsigned char *)t,
                                                          (int *)gl2_dup(parseContext,*(unsigned char **)(node + 0x34),line));
      if (copy != (unsigned char *)0x0) {
        return copy;
      }
    }
    copy = (unsigned char *)TIntermediate__addUnaryMath(*(unsigned char **)parseContext,*(int *)(node + 0x30),
                                                       (int *)gl2_dup(parseContext,*(unsigned char **)(node + 0x34),line),line,
                                                       *(unsigned char **)(parseContext + 4),0,0);
    if (copy != (unsigned char *)0x0) {
      (**(code **)(*(uint *)copy + 0x34))(copy,(unsigned char *)t);
      return copy;
    }
  }
  aggregate = (int *)(**(code **)(*(uint *)node + 0x1c))(node);
  if ((aggregate != (int *)0x0) && (aggregate[0xc] == 2)) {
    /* function call (user functions, and the helpers the matrix lowering injects: transpose, outerProduct, matrixCompMult). The copy calls the
     * function again, so the value is computed twice: refused when the function has out/inout parameters (their side effects would repeat). */
    int * source;
    int * target;
    int qualifier;
    count = gl2_seqCount(node);
    source = (int *)(**(code **)(*(uint *)aggregate + 0x78))(aggregate);
    for (i = 0; i < count; i = i + 1) {
      qualifier = *(int *)(source[1] + i * 4);
      if ((qualifier == 10) || (qualifier == 0xb)) {
        gl2_matError(parseContext,(char *)line," a function with out or inout parameters can not be called inside a non-square matrix operation; assign the result to a variable first","matrix");
        return gl2_makeFloatConst(parseContext,0.0f,line);
      }
    }
    (**(code **)(*(uint *)node + 0x38))(t,node);
    if (count > 0) {
      copy = (unsigned char *)TIntermediate__makeAggregate(*(unsigned char **)parseContext,gl2_dup(parseContext,gl2_seqChild(node,0),line),line);
      for (i = 1; i < count; i = i + 1) {
        copy = (unsigned char *)TIntermediate__growAggregate(*(unsigned char **)parseContext,copy,gl2_dup(parseContext,gl2_seqChild(node,i),line),line);
      }
    }
    else {
      copy = (unsigned char *)0x0;
    }
    copy = (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,copy,2,line);
    (**(code **)(*(uint *)copy + 0x34))(copy,(unsigned char *)t);
    target = (int *)(**(code **)(*(uint *)copy + 0x1c))(copy);
    TIntermAggregate__setName((unsigned char *)target,(unsigned char *)TIntermAggregate__getName((unsigned char *)aggregate));
    if (TIntermAggregate__isUserDefined((unsigned char *)aggregate) != 0) {
      TIntermAggregate__setUserDefined((unsigned char *)target);
    }
    source = (int *)(**(code **)(*(uint *)target + 0x78))(target);
    for (i = 0; i < count; i = i + 1) {
      int * qualifiers;
      int pushed;
      qualifiers = (int *)(**(code **)(*(uint *)aggregate + 0x78))(aggregate);
      pushed = *(int *)(qualifiers[1] + i * 4);
      if (source[2] == source[3]) {
        std__vector_int_pool_allocator_int_____M_insert_aux((unsigned char *)source,(int *)source[2],&pushed);
      }
      else {
        *(int *)source[2] = pushed;
        source[2] = source[2] + 4;
      }
    }
    return copy;
  }
  if ((aggregate != (int *)0x0) && ((aggregate[0xc] == 0) || (aggregate[0xc] == 1) || ((0x65 < aggregate[0xc]) && (aggregate[0xc] < 0x76)))) {
    count = gl2_seqCount(node);
    if (0 < count) {
      (**(code **)(*(uint *)node + 0x38))(t,node);
      copy = (unsigned char *)TIntermediate__makeAggregate(*(unsigned char **)parseContext,gl2_dup(parseContext,gl2_seqChild(node,0),line),line);
      for (i = 1; i < count; i = i + 1) {
        copy = (unsigned char *)TIntermediate__growAggregate(*(unsigned char **)parseContext,copy,gl2_dup(parseContext,gl2_seqChild(node,i),line),line);
      }
      copy = (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,copy,aggregate[0xc],line);
      (**(code **)(*(uint *)copy + 0x34))(copy,(unsigned char *)t);
      return copy;
    }
  }
  {
    char why [200];
    int kindCode;
    if ((aggregate != (int *)0x0) && (aggregate[0xc] == 0x25)) {
      gl2_matError(parseContext,(char *)line," too many function calls inside non-square matrix operations in this shader (16 temporaries per type); assign intermediate results to variables","matrix");
      return gl2_makeFloatConst(parseContext,0.0f,line);
    }
    kindCode = 4000;
    if (aggregate != (int *)0x0) { kindCode = 1000 + aggregate[0xc]; }
    else if (gl2_vtableHas(node,(int)TIntermSelection__getAsSelectionNode)) { kindCode = 2000; }
    else if (gl2_vtableHas(node,(int)TIntermUnary__compileNode)) { kindCode = 3000 + *(int *)(node + 0x30); }
    _sprintf(why," this operand is too complex for a non-square matrix operation (not a variable, field, index, constructor, function call or unary expression; kind %d); assign it to a variable first",kindCode);
    gl2_matError(parseContext,(char *)line,why,"matrix");
  }
  return gl2_makeFloatConst(parseContext,0.0f,line);
}

/* Field k of a structure-typed node (the same TIntermBinary the grammar builds for s.field). */
unsigned char * gl2_structField(parseContext, node, k, line)
  int parseContext;
  unsigned char * node;
  int k;
  uint line;
{
  uint t [10];
  unsigned char * fieldType;
  unsigned char * indexNode;
  unsigned char * select;
  
  (**(code **)(*(uint *)node + 0x38))(t,node);
  fieldType = *(unsigned char **)(*(int *)(t[2] + 4) + k * 8);
  indexNode = gl2_makeIntConst(parseContext,k,line);
  select = (unsigned char *)TIntermediate__addIndex(*(unsigned char **)parseContext,0x2f,gl2_dup(parseContext,node,line),indexNode,line);
  if (select != (unsigned char *)0x0) {
    (**(code **)(*(uint *)select + 0x34))(select,fieldType);
  }
  return select;
}

/* Column k of a matrix-like node. */
unsigned char * gl2_matColumn(parseContext, node, kind, a, b, k, line)
  int parseContext;
  unsigned char * node;
  int kind;
  int a;
  int b;
  int k;
  uint line;
{
  uint t [10];
  unsigned char * indexNode;
  unsigned char * select;
  
  if (kind == 4) {
    return gl2_structField(parseContext,node,k,line);
  }
  gl2_floatType(t,b,0);
  indexNode = gl2_makeIntConst(parseContext,k,line);
  select = (unsigned char *)TIntermediate__addIndex(*(unsigned char **)parseContext,0x2d,gl2_dup(parseContext,node,line),indexNode,line);
  if (select != (unsigned char *)0x0) {
    (**(code **)(*(uint *)select + 0x34))(select,(unsigned char *)t);
  }
  return select;
}

/* Component k of a float vector node of size n (the node itself for a scalar). */
unsigned char * gl2_vecComp(parseContext, node, n, k, line)
  int parseContext;
  unsigned char * node;
  int n;
  int k;
  uint line;
{
  uint t [10];
  unsigned char * indexNode;
  unsigned char * select;
  
  if (n == 1) {
    return gl2_dup(parseContext,node,line);
  }
  if ((**(code **)(*(uint *)node + 0x44))(node) == 2) {
    /* a constant vector: its component is a constant (an index node on a constant folded from an operator, e.g. -vec2(1.0,2.0), is not folded
     * and the back end then dereferences the null symbol of the constant operand in TIntermBinary::indirectNode) */
    int * unionNode;
    unionNode = (int *)(**(code **)(*(uint *)node + 0x18))(node);
    if (unionNode != (int *)0x0) {
      return gl2_makeFloatConst(parseContext,((float *)unionNode[0xc])[k],line);
    }
  }
  gl2_floatType(t,1,0);
  indexNode = gl2_makeIntConst(parseContext,k,line);
  select = (unsigned char *)TIntermediate__addIndex(*(unsigned char **)parseContext,0x2d,gl2_dup(parseContext,node,line),indexNode,line);
  if (select != (unsigned char *)0x0) {
    (**(code **)(*(uint *)select + 0x34))(select,(unsigned char *)t);
  }
  return select;
}

unsigned char * gl2_binaryOp(parseContext, op, left, right, line)
  int parseContext;
  int op;
  unsigned char * left;
  unsigned char * right;
  uint line;
{
  if ((left == (unsigned char *)0x0) || (right == (unsigned char *)0x0)) {
    return (unsigned char *)0x0;
  }
  return (unsigned char *)TIntermediate__addBinaryMath
                            (*(unsigned char **)parseContext,op,(int *)left,(int *)right,(int)line,*(unsigned char **)(parseContext + 4));
}

/* A vector of n float scalar nodes (the vecN constructor aggregate the grammar builds). */
unsigned char * gl2_makeVector(parseContext, comps, n, line)
  int parseContext;
  unsigned char ** comps;
  int n;
  uint line;
{
  uint t [10];
  unsigned char * aggregate;
  unsigned char * node;
  int i;
  
  if (n == 1) {
    return comps[0];
  }
  aggregate = (unsigned char *)TIntermediate__makeAggregate(*(unsigned char **)parseContext,comps[0],line);
  for (i = 1; i < n; i = i + 1) {
    aggregate = (unsigned char *)TIntermediate__growAggregate(*(unsigned char **)parseContext,aggregate,comps[i],line);
  }
  node = (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,aggregate,0x68 + n - 1,line);
  gl2_floatType(t,n,0);
  (**(code **)(*(uint *)node + 0x34))(node,(unsigned char *)t);
  return node;
}

/* The TType of the structure _bk_matCxR (taken from its declaration in the symbol table), 0 if it was not injected. */
unsigned char * gl2_matStructType(parseContext, cols, rows)
  int parseContext;
  int cols;
  int rows;
{
  char text [11];
  unsigned char * nameString;
  uint allocatorArg [4];
  unsigned char * symbol;
  
  text[0] = '_'; text[1] = 'b'; text[2] = 'k'; text[3] = '_'; text[4] = 'm'; text[5] = 'a'; text[6] = 't';
  text[7] = (char)('0' + cols); text[8] = 'x'; text[9] = (char)('0' + rows); text[10] = '\0';
  nameString = (unsigned char *)TPoolAllocator__allocate((unsigned char *)GetGlobalPoolAllocator(),8);
  allocatorArg[0] = GetGlobalPoolAllocator();
  __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1EPKcRKS2_(nameString,text,(unsigned char *)allocatorArg);
  symbol = gl2_findVariable(parseContext,nameString);
  if (symbol == (unsigned char *)0x0) {
    return (unsigned char *)0x0;
  }
  return symbol + 0xc;
}

/* A matrix of cols vectors of rows components: the built-in matN when square, the structure otherwise. */
unsigned char * gl2_makeMatrix(parseContext, cols, rows, colNodes, line)
  int parseContext;
  int cols;
  int rows;
  unsigned char ** colNodes;
  uint line;
{
  uint t [10];
  unsigned char * aggregate;
  unsigned char * node;
  unsigned char * structType;
  int op;
  int i;
  
  aggregate = (unsigned char *)TIntermediate__makeAggregate(*(unsigned char **)parseContext,colNodes[0],line);
  for (i = 1; i < cols; i = i + 1) {
    aggregate = (unsigned char *)TIntermediate__growAggregate(*(unsigned char **)parseContext,aggregate,colNodes[i],line);
  }
  if (cols == rows) {
    op = 0x70 + cols;
    gl2_floatType(t,cols,1);
    node = (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,aggregate,op,line);
    (**(code **)(*(uint *)node + 0x34))(node,(unsigned char *)t);
    return node;
  }
  structType = gl2_matStructType(parseContext,cols,rows);
  if (structType == (unsigned char *)0x0) {
    gl2_matError(parseContext,(char *)line," non-square matrix types require #version 120","matrix");
    return (unsigned char *)0x0;
  }
  node = (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,aggregate,0x75,line);
  (**(code **)(*(uint *)node + 0x34))(node,structType);
  return node;
}

/* sum over k of columns[k] * comps[k]: matrix * vector. */
unsigned char * gl2_matTimesVector(parseContext, mat, kind, cols, rows, vec, vecKind, line)
  int parseContext;
  unsigned char * mat;
  int kind;
  int cols;
  int rows;
  unsigned char * vec;
  int vecKind;
  uint line;
{
  unsigned char * sum;
  unsigned char * term;
  int k;
  
  sum = (unsigned char *)0x0;
  for (k = 0; k < cols; k = k + 1) {
    term = gl2_binaryOp(parseContext,0x15,gl2_matColumn(parseContext,mat,kind,cols,rows,k,line),gl2_vecComp(parseContext,vec,cols,k,line),line);
    if (sum == (unsigned char *)0x0) {
      sum = term;
    }
    else {
      sum = gl2_binaryOp(parseContext,0x13,sum,term,line);
    }
    if (sum == (unsigned char *)0x0) {
      return (unsigned char *)0x0;
    }
  }
  return sum;
}

/* Binary operators with a non-square matrix operand (called from the grammar actions for * / + - before the ordinary operator code). */
unsigned char * gl2_matBinaryCore(parseContext, op, left, right, line)
  int parseContext;
  int op;
  unsigned char * left;
  unsigned char * right;
  uint line;
{
  int kl;
  int kr;
  int la;
  int lb;
  int ra;
  int rb;
  unsigned char * cols [4];
  unsigned char * lcol;
  unsigned char * rcol;
  unsigned char * sum;
  unsigned char * term;
  int j;
  int k;
  
  la = 0; lb = 0; ra = 0; rb = 0;
  kl = gl2_classify(left,&la,&lb);
  kr = gl2_classify(right,&ra,&rb);
  if ((op == 0x13) || (op == 0x14) || (op == 0x16) || (op == 0x15)) {
    if (((kl == 3) || (kl == 4)) && (kr == 1)) {
      for (j = 0; j < la; j = j + 1) {
        cols[j] = gl2_binaryOp(parseContext,op,gl2_matColumn(parseContext,left,kl,la,lb,j,line),gl2_dup(parseContext,right,line),line);
        if (cols[j] == (unsigned char *)0x0) goto failed;
      }
      return gl2_makeMatrix(parseContext,la,lb,cols,line);
    }
    if ((kl == 1) && ((kr == 3) || (kr == 4))) {
      for (j = 0; j < ra; j = j + 1) {
        cols[j] = gl2_binaryOp(parseContext,op,gl2_dup(parseContext,left,line),gl2_matColumn(parseContext,right,kr,ra,rb,j,line),line);
        if (cols[j] == (unsigned char *)0x0) goto failed;
      }
      return gl2_makeMatrix(parseContext,ra,rb,cols,line);
    }
  }
  if ((op == 0x13) || (op == 0x14) || (op == 0x16)) {
    if (((kl == 3) || (kl == 4)) && (kl == kr) && (la == ra) && (lb == rb)) {
      for (j = 0; j < la; j = j + 1) {
        cols[j] = gl2_binaryOp(parseContext,op,gl2_matColumn(parseContext,left,kl,la,lb,j,line),gl2_matColumn(parseContext,right,kr,ra,rb,j,line),line);
        if (cols[j] == (unsigned char *)0x0) goto failed;
      }
      return gl2_makeMatrix(parseContext,la,lb,cols,line);
    }
  }
  if (op == 0x15) {
    if (((kl == 3) || (kl == 4)) && (kr == 2) && (la == ra)) {
      return gl2_matTimesVector(parseContext,left,kl,la,lb,right,kr,line);
    }
    if ((kl == 2) && ((kr == 3) || (kr == 4)) && (la == rb)) {
      /* row vector times matrix: component k = dot(vec, column k) */
      for (k = 0; k < ra; k = k + 1) {
        rcol = gl2_matColumn(parseContext,right,kr,ra,rb,k,line);
        sum = (unsigned char *)0x0;
        for (j = 0; j < la; j = j + 1) {
          term = gl2_binaryOp(parseContext,0x15,gl2_vecComp(parseContext,left,la,j,line),gl2_vecComp(parseContext,rcol,rb,j,line),line);
          if (sum == (unsigned char *)0x0) {
            sum = term;
          }
          else {
            sum = gl2_binaryOp(parseContext,0x13,sum,term,line);
          }
          if (sum == (unsigned char *)0x0) goto failed;
        }
        cols[k] = sum;
      }
      return gl2_makeVector(parseContext,cols,ra,line);
    }
    if (((kl == 3) || (kl == 4)) && ((kr == 3) || (kr == 4)) && (la == rb)) {
      for (j = 0; j < ra; j = j + 1) {
        rcol = gl2_matColumn(parseContext,right,kr,ra,rb,j,line);
        cols[j] = gl2_matTimesVector(parseContext,left,kl,la,lb,rcol,2,line);
        if (cols[j] == (unsigned char *)0x0) goto failed;
      }
      return gl2_makeMatrix(parseContext,ra,lb,cols,line);
    }
  }
  gl2_matError(parseContext,(char *)line," wrong operand types for a non-square matrix operation","matrix");
failed:
  return (unsigned char *)0x0;
}

/* m[i]: a column of a non-square matrix (a constant index selects the field, anything else a chain of conditionals). */
unsigned char * gl2_matIndexCore(parseContext, base, indexNode, line)
  int parseContext;
  unsigned char * base;
  unsigned char * indexNode;
  uint line;
{
  int cols;
  int rows;
  int k;
  int * unionNode;
  unsigned char * select;
  unsigned char * condition;
  
  gl2_classify(base,&cols,&rows);
  unionNode = (int *)0x0;
  if ((**(code **)(*(uint *)indexNode + 0x44))(indexNode) == 2) {
    unionNode = (int *)(**(code **)(*(uint *)indexNode + 0x18))(indexNode);
  }
  if (unionNode != (int *)0x0) {
    k = *(int *)unionNode[0xc];
    if ((k < 0) || (cols <= k)) {
      gl2_matError(parseContext,(char *)line," matrix index out of range","[");
      k = 0;
    }
    return gl2_structField(parseContext,base,k,line);
  }
  select = gl2_structField(parseContext,base,cols - 1,line);
  for (k = cols - 2; 0 <= k; k = k + -1) {
    condition = gl2_binaryOp(parseContext,0x1d,gl2_dup(parseContext,indexNode,line),gl2_makeIntConst(parseContext,k,line),line);
    select = (unsigned char *)__ZN13TIntermediate12addSelectionEP12TIntermTypedS1_S1_i
                                (*(unsigned char **)parseContext,(int *)condition,(int *)gl2_structField(parseContext,base,k,line),(int *)select,line);
    if (select == (unsigned char *)0x0) {
      return (unsigned char *)0x0;
    }
  }
  return select;
}

/* m op= x: the compound assignment of a non-square matrix operand (the target is evaluated twice, so it has to be a plain l-value). */
unsigned char * gl2_matCompoundCore(parseContext, assignOp, target, value, line)
  int parseContext;
  uint assignOp;
  unsigned char * target;
  unsigned char * value;
  uint line;
{
  int binaryOp;
  unsigned char * result;
  unsigned char * assignNode;
  
  if (assignOp == 0x77) { binaryOp = 0x13; }
  else if (assignOp == 0x78) { binaryOp = 0x14; }
  else if (assignOp == 0x79) { binaryOp = 0x15; }
  else if (assignOp == 0x7e) { binaryOp = 0x16; }
  else {
    gl2_matError(parseContext,(char *)line," operator not supported for non-square matrices","matrix");
    return (unsigned char *)0x0;
  }
  result = gl2_matBinary(parseContext,binaryOp,target,value,line);
  if (result == (unsigned char *)0x0) {
    return (unsigned char *)0x0;
  }
  assignNode = (unsigned char *)TIntermediate__addAssign(*(unsigned char **)parseContext,0x76,target,result,line);
  if (assignNode == (unsigned char *)0x0) {
    gl2_matError(parseContext,(char *)line," cannot convert the matrix expression to the type of the target","assign");
  }
  return assignNode;
}

unsigned char * gl2_makeFloatConst(parseContext, value, line)
  int parseContext;
  float value;
  uint line;
{
  uint typeBuf [10];
  int i;
  unsigned char * constArray;
  
  for (i = 0; i < 10; i = i + 1) {
    typeBuf[i] = 0;
  }
  typeBuf[0] = (uint)&PTR___ZN5TTypeD1Ev_a7b7d640;
  typeBuf[9] = 0x4080800;
  constArray = (unsigned char *)TPoolAllocator__allocate((unsigned char *)GetGlobalPoolAllocator(),4);
  *(float *)constArray = value;
  return (unsigned char *)TIntermediate__addConstantUnion(*(unsigned char **)parseContext,constArray,(unsigned char *)typeBuf,line);
}

/* The argument list of a constructor call: the aggregate the grammar built from two or more arguments, else a list wrapping the lone argument. */
unsigned char * gl2_argList(parseContext, argsNode, line)
  int parseContext;
  unsigned char * argsNode;
  uint line;
{
  int * aggregate;
  
  if (argsNode == (unsigned char *)0x0) {
    return (unsigned char *)0x0;
  }
  aggregate = (int *)(**(code **)(*(uint *)argsNode + 0x1c))(argsNode);
  if ((aggregate != (int *)0x0) && (aggregate[0xc] == 0)) {
    return argsNode;
  }
  return (unsigned char *)TIntermediate__makeAggregate(*(unsigned char **)parseContext,argsNode,line);
}

/* 1 when function is the constructor of a _bk_mat structure (rule 14 hook); *cols / *rows receive the dimensions. */
int gl2_isMatCtor(function, cols, rows)
  unsigned char * function;
  int * cols;
  int * rows;
{
  char * name;
  int nameString;
  
  if (*(uint *)(function + 0x4c) != 0x75) {
    return 0;
  }
  nameString = (int)(**(code **)(*(int *)(function + 0x1c) + 0x18))(function + 0x1c);
  if (nameString == 0) {
    return 0;
  }
  name = *(char **)(nameString + 4);
  if ((name[0] == '_') && (name[1] == 'b') && (name[2] == 'k') && (name[3] == '_') && (name[4] == 'm') && (name[5] == 'a') && (name[6] == 't') &&
      (name[7] >= '2') && (name[7] <= '4') && (name[8] == 'x') && (name[9] >= '2') && (name[9] <= '4') && (name[10] == '\0')) {
    *cols = name[7] - '0';
    *rows = name[9] - '0';
    return 1;
  }
  return 0;
}

/* A float component of an argument converted to float where the argument is an int constant or int/bool expression. */
unsigned char * gl2_floatComp(parseContext, node, kind, size, k, line)
  int parseContext;
  unsigned char * node;
  int kind;
  int size;
  int k;
  uint line;
{
  uint floatType [10];
  uint nodeType [10];
  unsigned char * comp;
  unsigned char * aggregate;
  
  gl2_floatType(floatType,1,0);
  comp = gl2_vecComp(parseContext,node,size,k,line);
  if (comp == (unsigned char *)0x0) {
    return comp;
  }
  (**(code **)(*(uint *)comp + 0x38))(nodeType,comp);
  if ((nodeType[9] >> 0x13 & 0x3f) == 1) {
    return comp;
  }
  if ((**(code **)(*(uint *)comp + 0x18))(comp) != 0) {
    return gl2_convertElement(parseContext,floatType,comp,line);
  }
  /* int or bool expression: float(x) */
  aggregate = (unsigned char *)TIntermediate__makeAggregate(*(unsigned char **)parseContext,comp,line);
  aggregate = (unsigned char *)TIntermediate__setAggregateOperator(*(unsigned char **)parseContext,aggregate,0x68,line);
  (**(code **)(*(uint *)aggregate + 0x34))(aggregate,(unsigned char *)floatType);
  return aggregate;
}

/* matCxR(...): scalars and vectors fill the columns in order, one scalar makes a diagonal matrix, one matrix is copied/resized (GLSL 1.20 5.4.2). */
unsigned char * gl2_matCtorCallCore(parseContext, argsNode, function, line)
  int parseContext;
  unsigned char * argsNode;
  unsigned char * function;
  uint line;
{
  int cols;
  int rows;
  unsigned char * list;
  int argc;
  int i;
  int j;
  int total;
  int kind;
  int a;
  int b;
  int used;
  unsigned char * arg;
  unsigned char * colNodes [4];
  unsigned char * comps [4];
  unsigned char * scalarNodes [16];
  unsigned char * srcCol;
  int srcKind;
  int srcCols;
  int srcRows;
  
  gl2_isMatCtor(function,&cols,&rows);
  list = gl2_argList(parseContext,argsNode,line);
  argc = gl2_seqCount(list);
  if (argc < 1) {
    gl2_matError(parseContext,(char *)line," not enough arguments for the matrix constructor","constructor");
    return (unsigned char *)0x0;
  }
  if (argc == cols) {
    /* one column vector per argument: used as is */
    for (j = 0; j < cols; j = j + 1) {
      arg = gl2_seqChild(list,j);
      if ((gl2_classify(arg,&a,&b) != 2) || (a != rows)) break;
      colNodes[j] = arg;
    }
    if (j == cols) {
      return gl2_makeMatrix(parseContext,cols,rows,colNodes,line);
    }
  }
  if (argc == 1) {
    arg = gl2_seqChild(list,0);
    srcKind = gl2_classifyArg(arg,&srcCols,&srcRows);
    if (srcKind == 1) {
      /* one scalar: the diagonal */
      for (j = 0; j < cols; j = j + 1) {
        for (i = 0; i < rows; i = i + 1) {
          if (i == j) {
            comps[i] = gl2_floatComp(parseContext,arg,1,1,0,line);
          }
          else {
            comps[i] = gl2_makeFloatConst(parseContext,0.0f,line);
          }
          if (comps[i] == (unsigned char *)0x0) return (unsigned char *)0x0;
        }
        colNodes[j] = gl2_makeVector(parseContext,comps,rows,line);
      }
      return gl2_makeMatrix(parseContext,cols,rows,colNodes,line);
    }
    if ((srcKind == 3) || (srcKind == 4)) {
      /* a matrix of any size: copy what overlaps, the rest is the identity */
      for (j = 0; j < cols; j = j + 1) {
        srcCol = (unsigned char *)0x0;
        if (j < srcCols) {
          srcCol = gl2_matColumn(parseContext,arg,srcKind,srcCols,srcRows,j,line);
        }
        for (i = 0; i < rows; i = i + 1) {
          if ((srcCol != (unsigned char *)0x0) && (i < srcRows)) {
            comps[i] = gl2_vecComp(parseContext,srcCol,srcRows,i,line);
          }
          else if (i == j) {
            comps[i] = gl2_makeFloatConst(parseContext,1.0f,line);
          }
          else {
            comps[i] = gl2_makeFloatConst(parseContext,0.0f,line);
          }
          if (comps[i] == (unsigned char *)0x0) return (unsigned char *)0x0;
        }
        colNodes[j] = gl2_makeVector(parseContext,comps,rows,line);
      }
      return gl2_makeMatrix(parseContext,cols,rows,colNodes,line);
    }
  }
  /* general case: flatten the scalar and vector arguments to float components, column by column */
  total = cols * rows;
  used = 0;
  for (i = 0; (i < argc) && (used < total); i = i + 1) {
    arg = gl2_seqChild(list,i);
    kind = gl2_classifyArg(arg,&a,&b);
    if (kind == 1) {
      scalarNodes[used] = gl2_floatComp(parseContext,arg,1,1,0,line);
      used = used + 1;
    }
    else if (kind == 2) {
      for (j = 0; (j < a) && (used < total); j = j + 1) {
        scalarNodes[used] = gl2_floatComp(parseContext,arg,2,a,j,line);
        used = used + 1;
      }
    }
    else {
      gl2_matError(parseContext,(char *)line," a matrix argument must be the only argument of a matrix constructor","constructor");
      return (unsigned char *)0x0;
    }
  }
  if ((used < total) || (i < argc)) {
    if (used < total) {
      gl2_matError(parseContext,(char *)line," not enough arguments for the matrix constructor","constructor");
    }
    else {
      gl2_matError(parseContext,(char *)line," too many arguments for the matrix constructor","constructor");
    }
    return (unsigned char *)0x0;
  }
  for (j = 0; j < cols; j = j + 1) {
    for (i = 0; i < rows; i = i + 1) {
      if (scalarNodes[j * rows + i] == (unsigned char *)0x0) return (unsigned char *)0x0;
      comps[i] = scalarNodes[j * rows + i];
    }
    colNodes[j] = gl2_makeVector(parseContext,comps,rows,line);
  }
  return gl2_makeMatrix(parseContext,cols,rows,colNodes,line);
}

/* Copy of a structure member type that is qualified like the uniform structure it belongs to (for the back end's symbol table). */
unsigned char * gl2_uniformFieldType(fieldType)
  unsigned char * fieldType;
{
  unsigned int * copy;
  int i;
  
  copy = (unsigned int *)TPoolAllocator__allocate((unsigned char *)GetGlobalPoolAllocator(),0x28);
  for (i = 0; i < 10; i = i + 1) {
    copy[i] = ((unsigned int *)fieldType)[i];
  }
  copy[9] = (copy[9] & 0x1ffffff) | (6 << 0x19);
  return (unsigned char *)copy;
}

/* ===== OpenGL 2.1 backport (#15): a non-square matrix uniform is reported by glGetActiveUniform as ONE uniform of type GL_FLOAT_MATCxR =====
 * The compiler lowers matCxR to a structure whose members are named _bk<C>c<J> (see Tools/userspace/gl2/gen_nonsquare_helpers.py), so the active
 * uniforms are "m._bk3c0", "m._bk3c1", ... (only the columns the shader reads). The first active column of each matrix stands for the matrix:
 * it is reported under the matrix name, with the matrix type rebuilt from the column count in the member name and the column vector type. */

/* Length of the matrix name when `name` ends in "._bk<C>c<J>" (also stores C and J), else -1. */
int gl2_colSuffix(name, cols, col)
  char * name;
  int * cols;
  int * col;
{
  int n;
  
  n = _strlen(name);
  if ((n < 8) || (name[n - 7] != '.') || (name[n - 6] != '_') || (name[n - 5] != 'b') || (name[n - 4] != 'k') || (name[n - 2] != 'c')) {
    return -1;
  }
  if ((name[n - 3] < '2') || (name[n - 3] > '4') || (name[n - 1] < '0') || (name[n - 1] > '3')) {
    return -1;
  }
  *cols = name[n - 3] - '0';
  *col = name[n - 1] - '0';
  return n - 7;
}

/* Splits the name of a matrix column uniform "m._bk3c1" or "m[2]._bk3c1": the length of the matrix name (without the element index) in *baseLen,
 * the element index in *elem (-1 for a single matrix), and C and J. Returns 0 when the name is not a matrix column. */
int gl2_splitColumn(name, baseLen, elem, cols, col)
  char * name;
  int * baseLen;
  int * elem;
  int * cols;
  int * col;
{
  int n;
  int i;
  int value;
  
  n = gl2_colSuffix(name,cols,col);
  if (n < 0) {
    return 0;
  }
  *baseLen = n;
  *elem = -1;
  if ((n > 2) && (name[n - 1] == ']')) {
    for (i = n - 2; (i > 0) && (name[i] != '['); i = i - 1) { }
    if (name[i] == '[') {
      value = 0;
      for (n = i + 1; name[n] != ']'; n = n + 1) {
        value = value * 10 + (name[n] - '0');
      }
      *baseLen = i;
      *elem = value;
    }
  }
  return 1;
}

/* 1 when the active uniform binding is reported to the application: not a column of a matrix (or an element of an array of matrices) whose
 * earlier column or element is also active. An array of matrices is one uniform named "m[0]", like any other array. */
int gl2_isReportedUniform(table, binding)
  unsigned char * table;
  unsigned char * binding;
{
  char * name;
  int cols;
  int col;
  int base;
  int elem;
  int i;
  int count;
  unsigned char * other;
  char * otherName;
  int otherCols;
  int otherCol;
  int otherBase;
  int otherElem;
  
  name = *(char **)(binding + 8);
  if (!gl2_splitColumn(name,&base,&elem,&cols,&col)) {
    return 1;
  }
  count = *(int *)(table + 0x20);
  for (i = 0; i < count; i = i + 1) {
    other = (unsigned char *)BindingTable__FindUniformBindingByIndex(table,i);
    if ((other == (unsigned char *)0x0) || (other == binding)) {
      continue;
    }
    otherName = *(char **)(other + 8);
    if (gl2_splitColumn(otherName,&otherBase,&otherElem,&otherCols,&otherCol) && (otherBase == base) && (otherCols == cols) &&
        (_memcmp(otherName,name,base) == 0) && ((otherElem < elem) || ((otherElem == elem) && (otherCol < col)))) {
      return 0;
    }
  }
  return 1;
}

/* Size glGetActiveUniform reports for a matrix: 1, or the highest active element index + 1 for an array of matrices. */
int gl2_matrixReportedSize(table, binding)
  unsigned char * table;
  unsigned char * binding;
{
  char * name;
  int cols;
  int col;
  int base;
  int elem;
  int i;
  int count;
  int size;
  unsigned char * other;
  char * otherName;
  int otherCols;
  int otherCol;
  int otherBase;
  int otherElem;
  
  name = *(char **)(binding + 8);
  if (!gl2_splitColumn(name,&base,&elem,&cols,&col) || (elem < 0)) {
    return 1;
  }
  size = elem + 1;
  count = *(int *)(table + 0x20);
  for (i = 0; i < count; i = i + 1) {
    other = (unsigned char *)BindingTable__FindUniformBindingByIndex(table,i);
    if (other == (unsigned char *)0x0) {
      continue;
    }
    otherName = *(char **)(other + 8);
    if (gl2_splitColumn(otherName,&otherBase,&otherElem,&otherCols,&otherCol) && (otherBase == base) && (otherCols == cols) &&
        (_memcmp(otherName,name,base) == 0) && (otherElem + 1 > size)) {
      size = otherElem + 1;
    }
  }
  return size;
}

/* Number of uniforms the application sees. */
int gl2_reportedUniformCount(table)
  unsigned char * table;
{
  int i;
  int count;
  int reported;
  unsigned char * binding;
  
  count = *(int *)(table + 0x20);
  reported = 0;
  for (i = 0; i < count; i = i + 1) {
    binding = (unsigned char *)BindingTable__FindUniformBindingByIndex(table,i);
    if ((binding != (unsigned char *)0x0) && (gl2_isReportedUniform(table,binding) != 0)) {
      reported = reported + 1;
    }
  }
  return reported;
}

/* The k-th uniform the application sees (the binding of the first active column for a matrix), or 0. */
unsigned char * gl2_reportedUniformAt(table, k)
  unsigned char * table;
  int k;
{
  int i;
  int count;
  unsigned char * binding;
  
  count = *(int *)(table + 0x20);
  for (i = 0; i < count; i = i + 1) {
    binding = (unsigned char *)BindingTable__FindUniformBindingByIndex(table,i);
    if ((binding != (unsigned char *)0x0) && (gl2_isReportedUniform(table,binding) != 0)) {
      if (k == 0) {
        return binding;
      }
      k = k - 1;
    }
  }
  return (unsigned char *)0;
}

/* GL_FLOAT_MATCxR for C columns of a vecR (columnType = GL_FLOAT_VEC2/3/4), or 0. */
unsigned int gl2_matrixGLType(cols, columnType)
  int cols;
  unsigned int columnType;
{
  int rows;
  
  rows = (int)columnType - 0x8b50 + 2;
  if ((rows < 2) || (rows > 4) || (rows == cols)) {
    return 0;
  }
  /* GL_FLOAT_MAT2x3 0x8B65, 2x4 0x8B66, 3x2 0x8B67, 3x4 0x8B68, 4x2 0x8B69, 4x3 0x8B6A */
  return 0x8b65 + (cols - 2) * 2 + ((rows < cols) ? rows - 2 : rows - 3);
}

/* 1 when node is a uniform or an element/member selected from one (m, m[1], m[1].c0): the type of an index node carries no storage qualifier, so the
 * chain of index and field-select nodes is followed down to the symbol. Used for the members of uniform structures and of arrays of them. */
int gl2_isUniformChain(node)
  unsigned char * node;
{
  int depth;
  int op;
  
  for (depth = 0; (depth < 8) && (node != (unsigned char *)0x0); depth = depth + 1) {
    if ((**(code **)(*(int *)node + 0x44))(node) == 6) {
      return 1;
    }
    if (!gl2_vtableHas(node,(int)TIntermBinary__getAsBinaryNode)) {
      return 0;
    }
    op = *(int *)(node + 0x30);
    if ((op != 0x2d) && (op != 0x2f)) {
      return 0;
    }
    node = *(unsigned char **)(node + 0x34);
  }
  return 0;
}

/* ===== OpenGL 2.1 backport (#15): non-square matrix varyings and attributes =====
 * A structure can not be a varying or an attribute, so a #version 120 shader declaring `varying mat2x3 m;` / `attribute mat3x4 m;` is rewritten
 * before it is parsed (_ShCompile calls gl2_prepassStrings):
 *     varying mat2x3 m;      ->   mat2x3 m;  varying vec3 _bkv_m_0;  varying vec3 _bkv_m_1;      (attribute: _bka_m_<j>)
 *     void main() {...}      ->   void _bk_main() {...}   and, appended:   void main(){ <copy in> _bk_main(); <copy out> }
 * The matrix stays an ordinary global of the lowered structure type; the vertex shader copies it into the column varyings after the user's main
 * (and the attribute columns into it before), the fragment shader copies the column varyings into it before. Line numbers do not move (the
 * replacement keeps the newlines of the declaration; the wrapper is appended at the end). Shaders without such a declaration are not touched. */
int gl2_isIdentChar(c)
  int c;
{
  return ((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z')) || ((c >= '0') && (c <= '9')) || (c == '_');
}

/* Non-square matrix type spelled at p ("mat2x3"): 1 and its columns/rows, else 0. */
int gl2_nonSquareAt(p, cols, rows)
  char * p;
  int * cols;
  int * rows;
{
  if ((p[0] == 'm') && (p[1] == 'a') && (p[2] == 't') && (p[3] >= '2') && (p[3] <= '4') && (p[4] == 'x') && (p[5] >= '2') && (p[5] <= '4') &&
      (p[3] != p[5]) && !gl2_isIdentChar(p[6])) {
    *cols = p[3] - '0';
    *rows = p[5] - '0';
    return 1;
  }
  return 0;
}

/* Appends text to the output. */
void gl2_put(out, o, text)
  char * out;
  int * o;
  const char * text;
{
  int n;
  
  n = _strlen(text);
  _memcpy(out + *o,text,n);
  *o = *o + n;
}

int gl2_isSpace(c)
  int c;
{
  return (c == ' ') || (c == '\t') || (c == '\n') || (c == '\r');
}

int gl2_isQualifier(text)
  char * text;
{
  return (_memcmp(text,"invariant",10) == 0) || (_memcmp(text,"centroid",9) == 0);
}

/* Rewrites one source string; declarations found are appended to the tables. Returns the new string (malloc) or the input when unchanged. */
char * gl2_prepassOne(src, language, names, colsTab, rowsTab, kindTab, arrTab, count, mainRenamed)
  char * src;
  int language;
  char * names;       /* 16 names of 64 bytes */
  int * colsTab;
  int * rowsTab;
  int * kindTab;      /* 0 varying, 1 attribute */
  int * arrTab;       /* 0 not an array, else the element count */
  int * count;
  int * mainRenamed;
{
  int length;
  int p;
  int o;
  int depth;
  int lineStart;
  int changed;
  int c;
  int qStart;         /* output offset where the invariant/centroid qualifiers in front of the current identifier began, or -1 */
  char * out;
  char prev [16];
  char text [160];
  
  length = _strlen(src);
  out = (char *)_malloc(length * 12 + 2048);
  if (out == (char *)0x0) {
    return src;
  }
  p = 0;
  o = 0;
  depth = 0;
  lineStart = 1;
  changed = 0;
  qStart = -1;
  prev[0] = 0;
  while (p < length) {
    c = src[p];
    if ((c == '/') && (src[p + 1] == '/')) {
      while ((p < length) && (src[p] != '\n')) { out[o++] = src[p++]; }
      continue;
    }
    if ((c == '/') && (src[p + 1] == '*')) {
      out[o++] = src[p++];
      out[o++] = src[p++];
      while ((p < length) && !((src[p] == '*') && (src[p + 1] == '/'))) { out[o++] = src[p++]; }
      if (p < length) { out[o++] = src[p++]; out[o++] = src[p++]; }
      continue;
    }
    if ((c == '#') && lineStart) {
      while (p < length) {
        if ((src[p] == '\\') && (src[p + 1] == '\n')) { out[o++] = src[p++]; }
        else if (src[p] == '\n') { break; }
        out[o++] = src[p++];
      }
      continue;
    }
    if (c == '\n') { lineStart = 1; }
    else if ((c != ' ') && (c != '\t') && (c != '\r')) { lineStart = 0; }
    if (!gl2_isIdentChar(c) || ((c >= '0') && (c <= '9'))) {
      if (c == '{') { depth = depth + 1; }
      if (c == '}') { depth = depth - 1; }
      if (!gl2_isSpace(c)) { prev[0] = 0; qStart = -1; }
      out[o++] = src[p++];
      continue;
    }
    {   /* identifier */
      int start;
      int n;
      start = p;
      while ((p < length) && gl2_isIdentChar(src[p])) { p = p + 1; }
      n = p - start;
      if (((n == 7) && (_memcmp(src + start,"varying",7) == 0)) || ((n == 9) && (_memcmp(src + start,"attribute",9) == 0))) {
        int kind;
        int q;
        int cols;
        int rows;
        int ndecl;
        int ok;
        int j;
        int lines;
        int first;
        int nameStart[4];
        int nameLen[4];
        int arrayN[4];
        kind = (n == 9) ? 1 : 0;
        q = p;
        ok = 0;
        ndecl = 0;
        cols = 0;
        rows = 0;
        while (gl2_isSpace(src[q])) { q = q + 1; }
        /* an optional precision qualifier */
        if (((_memcmp(src + q,"lowp",4) == 0) || (_memcmp(src + q,"highp",5) == 0) || (_memcmp(src + q,"mediump",7) == 0)) && !gl2_isIdentChar(src[q + ((src[q] == 'l') ? 4 : (src[q] == 'h' ? 5 : 7))])) {
          q = q + ((src[q] == 'l') ? 4 : (src[q] == 'h' ? 5 : 7));
          while (gl2_isSpace(src[q])) { q = q + 1; }
        }
        if (gl2_nonSquareAt(src + q,&cols,&rows) && ((kind == 0) || (language == 0)) && (*count < 16) && ((qStart < 0) || (kind == 0))) {
          q = q + 6;
          ok = 1;
          for (;;) {
            while (gl2_isSpace(src[q])) { q = q + 1; }
            if (!gl2_isIdentChar(src[q]) || ((src[q] >= '0') && (src[q] <= '9')) || (ndecl >= 4) || (*count + ndecl >= 16)) { ok = 0; break; }
            nameStart[ndecl] = q;
            while (gl2_isIdentChar(src[q])) { q = q + 1; }
            nameLen[ndecl] = q - nameStart[ndecl];
            arrayN[ndecl] = 0;
            if (nameLen[ndecl] > 40) { ok = 0; break; }
            while (gl2_isSpace(src[q])) { q = q + 1; }
            if (src[q] == '[') {
              /* a varying array: m[N] with an integer literal (attributes can not be arrays) */
              int v;
              q = q + 1;
              while (gl2_isSpace(src[q])) { q = q + 1; }
              v = 0;
              if ((kind == 1) || (src[q] < '0') || (src[q] > '9')) { ok = 0; break; }
              while ((src[q] >= '0') && (src[q] <= '9')) { v = v * 10 + (src[q] - '0'); q = q + 1; }
              while (gl2_isSpace(src[q])) { q = q + 1; }
              if ((src[q] != ']') || (v < 1) || (v > 8)) { ok = 0; break; }
              q = q + 1;
              arrayN[ndecl] = v;
              while (gl2_isSpace(src[q])) { q = q + 1; }
            }
            ndecl = ndecl + 1;
            if (src[q] == ',') { q = q + 1; continue; }
            if (src[q] == ';') { q = q + 1; break; }
            ok = 0;
            break;
          }
          if (ok) {
            char qual [48];
            qual[0] = 0;
            if (qStart >= 0) {
              /* invariant / centroid in front of the varying: they go on each column varying instead */
              int ql;
              ql = o - qStart;
              while ((ql > 0) && gl2_isSpace(out[qStart + ql - 1])) { ql = ql - 1; }
              if (ql > 46) { ql = 46; }
              _memcpy(qual,out + qStart,ql);
              qual[ql] = ' ';
              qual[ql + 1] = 0;
              o = qStart;
            }
            lines = 0;
            for (j = p; j < q; j = j + 1) { if (src[j] == '\n') { lines = lines + 1; } }
            for (first = 0; first < ndecl; first = first + 1) {
              char * nm;
              int col;
              int e;
              int elements;
              nm = names + (*count) * 64;
              _memcpy(nm,src + nameStart[first],nameLen[first]);
              nm[nameLen[first]] = 0;
              colsTab[*count] = cols;
              rowsTab[*count] = rows;
              kindTab[*count] = kind;
              arrTab[*count] = arrayN[first];
              *count = *count + 1;
              /* mat2x3 m[N]; varying vec3 _bkv_m_<e>_<j>; ... */
              if (arrayN[first] > 0) { _sprintf(text,"mat%dx%d %s[%d];",cols,rows,nm,arrayN[first]); }
              else { _sprintf(text,"mat%dx%d %s;",cols,rows,nm); }
              gl2_put(out,&o,text);
              elements = (arrayN[first] > 0) ? arrayN[first] : 1;
              for (e = 0; e < elements; e = e + 1) {
                for (col = 0; col < cols; col = col + 1) {
                  if (kind) { _sprintf(text," attribute vec%d _bka%d_%s_%d;",rows,cols,nm,col); }
                  else if (arrayN[first] > 0) { _sprintf(text," %svarying vec%d _bkv_%s_%d_%d;",qual,rows,nm,e,col); }
                  else { _sprintf(text," %svarying vec%d _bkv_%s_%d;",qual,rows,nm,col); }
                  gl2_put(out,&o,text);
                }
              }
              out[o++] = ' ';
            }
            for (j = 0; j < lines; j = j + 1) { out[o++] = '\n'; }
            p = q;
            changed = 1;
            prev[0] = 0;
            qStart = -1;
            continue;
          }
        }
      }
      /* main: `void main (`, outside any block */
      if ((n == 4) && (_memcmp(src + start,"main",4) == 0) && (depth == 0) && (_memcmp(prev,"void",5) == 0)) {
        int q2;
        q2 = p;
        while (gl2_isSpace(src[q2])) { q2 = q2 + 1; }
        if (src[q2] == '(') {
          _memcpy(out + o,"_bk_main",8);
          o = o + 8;
          *mainRenamed = 1;
          changed = 1;
          prev[0] = 0;
          qStart = -1;
          continue;
        }
      }
      /* invariant / centroid: remember where the run of qualifiers began */
      if (((n == 9) && (_memcmp(src + start,"invariant",9) == 0)) || ((n == 8) && (_memcmp(src + start,"centroid",8) == 0))) {
        if ((qStart < 0) || !gl2_isQualifier(prev)) { qStart = o; }
      }
      else {
        qStart = -1;
      }
      _memcpy(out + o,src + start,n);
      o = o + n;
      if (n < 15) {
        _memcpy(prev,src + start,n);
        prev[n] = 0;
      }
      else {
        prev[0] = 0;
      }
    }
  }
  out[o] = 0;
  if (!changed) {
    _free(out);
    return src;
  }
  return out;
}

/* The source strings to compile: the originals, or (when a #version 120 shader declares a non-square matrix varying/attribute) rewritten copies.
 * *owned receives the array to pass to gl2_prepassFree afterwards (0 when nothing was rewritten). */
char ** gl2_prepassStrings(str, numStrings, language, owned)
  char ** str;
  int numStrings;
  int language;
  char *** owned;
{
  gl2_tempReset();
  int i;
  int found;
  char ** copy;
  char names [16 * 64];
  int colsTab [16];
  int rowsTab [16];
  int kindTab [16];
  int arrTab [16];
  int count;
  int mainRenamed;
  int j;
  char text [160];
  
  *owned = (char **)0x0;
  found = 0;
  for (i = 0; (i < numStrings) && !found; i = i + 1) {
    char * s;
    s = str[i];
    if (s == (char *)0x0) { continue; }
    for (j = 0; s[j] != 0; j = j + 1) {
      if ((s[j] == '#') && (_memcmp(s + j,"#version",8) == 0)) {
        int q;
        q = j + 8;
        while ((s[q] == ' ') || (s[q] == '\t')) { q = q + 1; }
        if ((s[q] == '1') && (s[q + 1] == '2') && (s[q + 2] == '0')) { found = 1; }
        break;
      }
    }
  }
  if (!found) {
    return str;
  }
  copy = (char **)_malloc(numStrings * 2 * sizeof(char *));
  if (copy == (char **)0x0) {
    return str;
  }
  count = 0;
  mainRenamed = 0;
  for (i = 0; i < numStrings; i = i + 1) {
    copy[numStrings + i] = str[i];
    copy[i] = (str[i] != (char *)0x0) ? gl2_prepassOne(str[i],language,names,colsTab,rowsTab,kindTab,arrTab,&count,&mainRenamed) : str[i];
  }
  if ((count == 0) || !mainRenamed) {
    /* nothing to lower, or no main to wrap: leave the shader as written (the compiler reports whatever is wrong) */
    for (i = 0; i < numStrings; i = i + 1) { if (copy[i] != str[i]) { _free(copy[i]); } }
    _free(copy);
    return str;
  }
  {   /* append the wrapper main to the last string */
    char * last;
    char * wrapped;
    int base;
    int o;
    int d;
    int col;
    int e;
    int pass;
    last = copy[numStrings - 1];
    base = _strlen(last);
    wrapped = (char *)_malloc(base + count * 8 * 4 * 160 + 256);
    if (wrapped == (char *)0x0) {
      for (i = 0; i < numStrings; i = i + 1) { if (copy[i] != str[i]) { _free(copy[i]); } }
      _free(copy);
      return str;
    }
    _memcpy(wrapped,last,base);
    o = base;
    gl2_put(wrapped,&o,"\nvoid main(){ ");
    /* pass 0: copy in (attribute columns in the vertex shader, varying columns in the fragment shader); pass 1: the user's main; pass 2: copy out (varying columns, vertex shader) */
    for (pass = 0; pass < 3; pass = pass + 1) {
      if (pass == 1) {
        gl2_put(wrapped,&o," _bk_main(); ");
        continue;
      }
      for (d = 0; d < count; d = d + 1) {
        int elements;
        elements = (arrTab[d] > 0) ? arrTab[d] : 1;
        if ((pass == 0) && !(((language == 0) && (kindTab[d] == 1)) || ((language != 0) && (kindTab[d] == 0)))) { continue; }
        if ((pass == 2) && !((language == 0) && (kindTab[d] == 0))) { continue; }
        for (e = 0; e < elements; e = e + 1) {
          for (col = 0; col < colsTab[d]; col = col + 1) {
            char member [96];
            char hidden [96];
            if (arrTab[d] > 0) { _sprintf(member,"%s[%d]._bk%dc%d",names + d * 64,e,colsTab[d],col); _sprintf(hidden,"_bkv_%s_%d_%d",names + d * 64,e,col); }
            else { _sprintf(member,"%s._bk%dc%d",names + d * 64,colsTab[d],col);
                   if (kindTab[d]) { _sprintf(hidden,"_bka%d_%s_%d",colsTab[d],names + d * 64,col); } else { _sprintf(hidden,"_bkv_%s_%d",names + d * 64,col); } }
            if (pass == 0) { _sprintf(text,"%s=%s;",member,hidden); }
            else { _sprintf(text,"%s=%s;",hidden,member); }
            gl2_put(wrapped,&o,text);
          }
        }
      }
    }
    gl2_put(wrapped,&o,"}\n");
    wrapped[o] = 0;
    if (copy[numStrings - 1] != str[numStrings - 1]) {
      _free(copy[numStrings - 1]);
    }
    copy[numStrings - 1] = wrapped;
  }
  *owned = copy;
  return copy;
}

void gl2_prepassFree(copy, numStrings)
  char ** copy;
  int numStrings;
{
  int i;
  
  if (copy == (char **)0x0) {
    return;
  }
  for (i = 0; i < numStrings; i = i + 1) {
    if (copy[i] != copy[numStrings + i]) {
      _free(copy[i]);
    }
  }
  _free(copy);
}

/* ----- attribute columns "_bka<C>_<name>_<J>": reporting as one matrix attribute, and glBindAttribLocation / glGetAttribLocation of the matrix name ----- */

/* 1 when name is an attribute column; stores C, J, and the position/length of the matrix name inside it. */
int gl2_attribSplit(name, cols, col, nameStart, nameLen)
  char * name;
  int * cols;
  int * col;
  int * nameStart;
  int * nameLen;
{
  int n;
  
  n = _strlen(name);
  if ((n < 9) || (name[0] != '_') || (name[1] != 'b') || (name[2] != 'k') || (name[3] != 'a') || (name[4] < '2') || (name[4] > '4') || (name[5] != '_') ||
      (name[n - 2] != '_') || (name[n - 1] < '0') || (name[n - 1] > '3')) {
    return 0;
  }
  *cols = name[4] - '0';
  *col = name[n - 1] - '0';
  *nameStart = 6;
  *nameLen = n - 8;
  return 1;
}

int gl2_isReportedAttrib(table, binding)
  unsigned char * table;
  unsigned char * binding;
{
  char * name;
  int cols;
  int col;
  int start;
  int len;
  int i;
  int count;
  unsigned char * other;
  char * otherName;
  int oCols;
  int oCol;
  int oStart;
  int oLen;
  
  name = *(char **)(binding + 8);
  if (!gl2_attribSplit(name,&cols,&col,&start,&len)) {
    return 1;
  }
  count = *(int *)(table + 0x1c);
  for (i = 0; i < count; i = i + 1) {
    other = (unsigned char *)BindingTable__GetAttribBindingByIndex(table,i);
    if ((other == (unsigned char *)0x0) || (other == binding)) {
      continue;
    }
    otherName = *(char **)(other + 8);
    if (gl2_attribSplit(otherName,&oCols,&oCol,&oStart,&oLen) && (oCols == cols) && (oLen == len) && (oCol < col) && (_memcmp(otherName + 6,name + 6,len) == 0)) {
      return 0;
    }
  }
  return 1;
}

int gl2_reportedAttribCount(table)
  unsigned char * table;
{
  int i;
  int count;
  int reported;
  unsigned char * binding;
  
  count = *(int *)(table + 0x1c);
  reported = 0;
  for (i = 0; i < count; i = i + 1) {
    binding = (unsigned char *)BindingTable__GetAttribBindingByIndex(table,i);
    if ((binding != (unsigned char *)0x0) && (gl2_isReportedAttrib(table,binding) != 0)) {
      reported = reported + 1;
    }
  }
  return reported;
}

unsigned char * gl2_reportedAttribAt(table, k)
  unsigned char * table;
  int k;
{
  int i;
  int count;
  unsigned char * binding;
  
  count = *(int *)(table + 0x1c);
  for (i = 0; i < count; i = i + 1) {
    binding = (unsigned char *)BindingTable__GetAttribBindingByIndex(table,i);
    if ((binding != (unsigned char *)0x0) && (gl2_isReportedAttrib(table,binding) != 0)) {
      if (k == 0) {
        return binding;
      }
      k = k - 1;
    }
  }
  return (unsigned char *)0;
}

/* Name of attribute column J of matrix `str` with C columns, in buf (at least 128 bytes). */
void gl2_attribColumnName(buf, cols, str, col)
  char * buf;
  int cols;
  char * str;
  int col;
{
  int n;
  
  n = _strlen(str);
  if (n > 100) {
    n = 100;
  }
  buf[0] = '_'; buf[1] = 'b'; buf[2] = 'k'; buf[3] = 'a'; buf[4] = (char)('0' + cols); buf[5] = '_';
  _memcpy(buf + 6,str,n);
  buf[6 + n] = '_';
  buf[7 + n] = (char)('0' + col);
  buf[8 + n] = 0;
}

/* A glBindAttribLocation request for the matrix attribute `request` (name N, location L): binds its columns _bka<C>_N_<j> at L+j. Returns 1 when
 * the vertex shader declares such a matrix (the request is then not an attribute of its own). */
int gl2_bindMatrixAttrib(linker, request)
  unsigned char * linker;
  unsigned char * request;
{
  char name [128];
  int cols;
  int col;
  int symbol;
  unsigned char * binding;
  int location;
  
  if (*(unsigned char **)(linker + 0x28) == (unsigned char *)0x0) {
    return 0;
  }
  location = Binding__GetLocation(request);
  for (cols = 2; cols <= 4; cols = cols + 1) {
    gl2_attribColumnName(name,cols,*(char **)(request + 8),0);
    symbol = ParseSymbolTable__FindGlobalSymbolByName(*(unsigned char **)(linker + 0x28),name);
    if (symbol == 0) {
      continue;
    }
    for (col = 0; col < cols; col = col + 1) {
      gl2_attribColumnName(name,cols,*(char **)(request + 8),col);
      symbol = ParseSymbolTable__FindGlobalSymbolByName(*(unsigned char **)(linker + 0x28),name);
      if (symbol == 0) {
        continue;
      }
      binding = operator_new(0x38);
      __ZN7BindingC1Ev(binding);
      Binding__SetName(binding,name);
      Binding__SetLocation(binding,location + col);
      Binding__SetClientRequest(binding,1);
      Binding__SetOpenGLType(binding,*(ushort *)(symbol + 0x2c));
      Binding__SetActualSize(binding,1);
      Binding__SetDecSize(binding,1);
      Binding__SetBuiltIn(binding,*(int *)(symbol + 0x34));
      TGenericLinker__InsertClientAttribBinding(linker,binding);
    }
    return 1;
  }
  return 0;
}

/* ===== OpenGL 2.1 backport (#15): m[i] = v with a non-square matrix and a non-constant index =====
 * m[i] (see gl2_matIndex) is a chain of conditionals, which is not an l-value. The assignment is recognised by the shape of that chain and lowered to
 *     (m.c0 = (i == 0) ? v : m.c0, m.c1 = (i == 1) ? v : m.c1, ..., m[i])
 * for `=`, and with `m.ck op v` in place of v for `+= -= *= /=`. v is evaluated once per column that is tested, like every other operand of the lowering. */

/* Strips the leading assignments of a comma expression (the hoisted calls), returning the last operand; the stripped ones go to pre. */
unsigned char * gl2_dynPeel(node, pre, npre)
  unsigned char * node;
  unsigned char ** pre;
  int * npre;
{
  int * aggregate;
  int n;
  int i;
  
  while ((node != (unsigned char *)0x0) && ((aggregate = (int *)(**(code **)(*(uint *)node + 0x1c))(node)) != (int *)0x0) && (aggregate[0xc] == 0x25)) {
    n = gl2_seqCount(node);
    if (n < 2) {
      break;
    }
    for (i = 0; i < n - 1; i = i + 1) {
      if (*npre < 8) {
        pre[*npre] = gl2_seqChild(node,i);
        *npre = *npre + 1;
      }
    }
    node = gl2_seqChild(node,n - 1);
  }
  return node;
}

/* 1 when node is the conditional chain gl2_matIndex builds for a dynamic index; stores the matrix, the index expression and the column count. */
int gl2_dynChain(node, base, index, cols)
  unsigned char * node;
  unsigned char ** base;
  unsigned char ** index;
  int * cols;
{
  unsigned char * condition;
  unsigned char * trueBranch;
  unsigned char * falseBranch;
  int n;
  
  if ((node == (unsigned char *)0x0) || !gl2_vtableHas(node,(int)TIntermSelection__getAsSelectionNode)) {
    return 0;
  }
  condition = *(unsigned char **)(node + 0x30);
  trueBranch = *(unsigned char **)(node + 0x34);
  falseBranch = *(unsigned char **)(node + 0x38);
  if ((condition == (unsigned char *)0x0) || !gl2_vtableHas(condition,(int)TIntermBinary__getAsBinaryNode) || (*(int *)(condition + 0x30) != 0x1d)) {
    return 0;
  }
  if ((trueBranch == (unsigned char *)0x0) || !gl2_vtableHas(trueBranch,(int)TIntermBinary__getAsBinaryNode) || (*(int *)(trueBranch + 0x30) != 0x2f)) {
    return 0;
  }
  *base = *(unsigned char **)(trueBranch + 0x34);
  *index = *(unsigned char **)(condition + 0x34);
  n = 2;
  while ((falseBranch != (unsigned char *)0x0) && gl2_vtableHas(falseBranch,(int)TIntermSelection__getAsSelectionNode)) {
    n = n + 1;
    falseBranch = *(unsigned char **)(falseBranch + 0x38);
  }
  *cols = n;
  return 1;
}

/* Recognises the l-values m[i] (outer = 0) and m[i].x / m[i].xy / m[i][j] (outer = the swizzle/index node over m[i]), also when the hoisted
 * calls of the index put the chain inside a comma expression (those assignments go to pre). */
int gl2_dynParseFull(node, base, index, cols, outer, pre, npre)
  unsigned char * node;
  unsigned char ** base;
  unsigned char ** index;
  int * cols;
  unsigned char ** outer;
  unsigned char ** pre;
  int * npre;
{
  unsigned char * inner;
  int op;
  
  *outer = (unsigned char *)0x0;
  node = gl2_dynPeel(node,pre,npre);
  if (gl2_dynChain(node,base,index,cols)) {
    return 1;
  }
  if ((node != (unsigned char *)0x0) && gl2_vtableHas(node,(int)TIntermBinary__getAsBinaryNode)) {
    op = *(int *)(node + 0x30);
    if ((op == 0x2d) || (op == 0x2e) || (op == 0x30)) {
      inner = gl2_dynPeel(*(unsigned char **)(node + 0x34),pre,npre);
      if (gl2_dynChain(inner,base,index,cols)) {
        *outer = node;
        return 1;
      }
    }
  }
  return 0;
}

int gl2_dynParse(node, base, index, cols)
  unsigned char * node;
  unsigned char ** base;
  unsigned char ** index;
  int * cols;
{
  unsigned char * outer;
  unsigned char * pre [8];
  int npre;
  
  npre = 0;
  return gl2_dynParseFull(node,base,index,cols,&outer,pre,&npre);
}

/* The l-value / r-value m.c<k> with the outer component selection of the original expression applied to it. */
unsigned char * gl2_dynColumnRef(parseContext, outer, base, k, line)
  int parseContext;
  unsigned char * outer;
  unsigned char * base;
  int k;
  uint line;
{
  uint t [10];
  unsigned char * copy;
  
  if (outer == (unsigned char *)0x0) {
    return gl2_structField(parseContext,base,k,line);
  }
  (**(code **)(*(uint *)outer + 0x38))(t,outer);
  copy = (unsigned char *)TIntermediate__addIndex(*(unsigned char **)parseContext,*(int *)(outer + 0x30),gl2_structField(parseContext,base,k,line),
                                                  gl2_dup(parseContext,*(unsigned char **)(outer + 0x38),line),line);
  if (copy != (unsigned char *)0x0) {
    (**(code **)(*(uint *)copy + 0x34))(copy,(unsigned char *)t);
  }
  return copy;
}

unsigned char * gl2_dynMatAssignCore(parseContext, assignOp, base, index, cols, outer, value, line)
  int parseContext;
  uint assignOp;
  unsigned char * base;
  unsigned char * index;
  int cols;
  unsigned char * outer;
  unsigned char * value;
  uint line;
{
  int k;
  int binaryOp;
  unsigned char * acc;
  unsigned char * newValue;
  unsigned char * selection;
  unsigned char * assignment;
  unsigned char * condition;
  unsigned char * current;
  unsigned char * chain;
  uint t [10];
  
  binaryOp = 0;
  if (assignOp == 0x77) { binaryOp = 0x13; }
  else if (assignOp == 0x78) { binaryOp = 0x14; }
  else if (assignOp == 0x79) { binaryOp = 0x15; }
  else if (assignOp == 0x7e) { binaryOp = 0x16; }
  else if (assignOp != 0x76) {
    gl2_matError(parseContext,(char *)line," operator not supported for a non-square matrix column","assign");
    return (unsigned char *)0x0;
  }
  /* the value of the whole expression: the written column / component, read back */
  chain = gl2_matIndex(parseContext,base,index,line);
  acc = chain;
  if (outer != (unsigned char *)0x0) {
    (**(code **)(*(uint *)outer + 0x38))(t,outer);
    acc = (unsigned char *)TIntermediate__addIndex(*(unsigned char **)parseContext,*(int *)(outer + 0x30),chain,
                                                   gl2_dup(parseContext,*(unsigned char **)(outer + 0x38),line),line);
    if (acc != (unsigned char *)0x0) {
      (**(code **)(*(uint *)acc + 0x34))(acc,(unsigned char *)t);
    }
  }
  for (k = cols - 1; (0 <= k) && (acc != (unsigned char *)0x0); k = k - 1) {
    if (binaryOp == 0) {
      newValue = gl2_dup(parseContext,value,line);
    }
    else {
      newValue = gl2_binaryOp(parseContext,binaryOp,gl2_dynColumnRef(parseContext,outer,base,k,line),gl2_dup(parseContext,value,line),line);
    }
    condition = gl2_binaryOp(parseContext,0x1d,gl2_dup(parseContext,index,line),gl2_makeIntConst(parseContext,k,line),line);
    current = gl2_dynColumnRef(parseContext,outer,base,k,line);
    if ((newValue == (unsigned char *)0x0) || (condition == (unsigned char *)0x0) || (current == (unsigned char *)0x0)) {
      gl2_matError(parseContext,(char *)line," cannot build the column assignment (the value does not fit the matrix column or component)","assign");
      return (unsigned char *)0x0;
    }
    selection = (unsigned char *)__ZN13TIntermediate12addSelectionEP12TIntermTypedS1_S1_i
                  (*(unsigned char **)parseContext,(int *)condition,(int *)newValue,(int *)current,line);
    if (selection == (unsigned char *)0x0) {
      gl2_matError(parseContext,(char *)line," cannot convert the value to a column of the matrix","assign");
      return (unsigned char *)0x0;
    }
    assignment = (unsigned char *)TIntermediate__addAssign(*(unsigned char **)parseContext,0x76,gl2_dynColumnRef(parseContext,outer,base,k,line),selection,line);
    if (assignment == (unsigned char *)0x0) {
      gl2_matError(parseContext,(char *)line," cannot convert the value to a column of the matrix","assign");
      return (unsigned char *)0x0;
    }
    acc = (unsigned char *)TIntermediate__addComma(*(unsigned char **)parseContext,assignment,acc,line);
  }
  return acc;
}


/* ===== OpenGL 2.1 backport (#15): function calls used by a non-square matrix operation are evaluated once =====
 * The lowering reads an operand several times (a tree node has one parent, so each read is a copy). A function call (or an already lowered
 * comma expression) found in an operand is therefore assigned to a global temporary first,   (_bkt_<type><n> = call, ... , result)
 * and the temporary is read instead. The temporaries are declared in the helper text the lexer injects (part_003.c). Each type has
 * 16 of them per compile; when they are used up the operand is copied (evaluated more than once) as before. */
static int gl2_tempUsed[18];

void gl2_tempReset()
{
  int i;
  for (i = 0; i < 18; i = i + 1) {
    gl2_tempUsed[i] = 0;
  }
  gl2_tempFloorReset();
}

/* The temporary type slot of node (0 float, 1 int, 2-4 vec2-4, 5-7 mat2-4, 8+ non-square matrix structures), -1 when none fits. */
int gl2_tempSlot(node)
  unsigned char * node;
{
  uint t [10];
  int a;
  int b;
  int kind;
  uint basic;
  uint size;
  
  (**(code **)(*(uint *)node + 0x38))(t,node);
  if ((t[9] & 0x200) != 0) {
    return -1;
  }
  kind = gl2_classify(node,&a,&b);
  if (kind == 4) {
    return 8 + (a - 2) * 3 + (b - 2);
  }
  basic = t[9] >> 0x13 & 0x3f;
  size = t[9] >> 0xb & 0xff;
  if ((basic == 1) && (0 < size) && (size < 5)) {
    if ((t[9] & 0x400) != 0) {
      return 3 + size;
    }
    if (size == 1) {
      return 0;
    }
    return size;
  }
  if ((basic == 2) && (size == 1) && ((t[9] & 0x400) == 0)) {
    return 1;
  }
  return -1;
}

/* Name of temporary number n of a type slot into text (at least 12 bytes). */
void gl2_tempName(slot, n, text)
  int slot;
  int n;
  char * text;
{
  text[0] = '_'; text[1] = 'b'; text[2] = 'k'; text[3] = 't'; text[4] = '_';
  if (slot == 0) { text[5] = 'f'; text[6] = (char)(n < 10 ? '0' + n : 'a' + n - 10); text[7] = '\0'; }
  else if (slot == 1) { text[5] = 'i'; text[6] = (char)(n < 10 ? '0' + n : 'a' + n - 10); text[7] = '\0'; }
  else if (slot < 5) { text[5] = 'v'; text[6] = '0' + slot; text[7] = (char)(n < 10 ? '0' + n : 'a' + n - 10); text[8] = '\0'; }
  else if (slot < 8) { text[5] = 'm'; text[6] = '0' + (slot - 3); text[7] = (char)(n < 10 ? '0' + n : 'a' + n - 10); text[8] = '\0'; }
  else {
    text[5] = 's'; text[6] = '2' + (slot - 8) / 3; text[7] = '2' + (slot - 8) % 3; text[8] = (char)(n < 10 ? '0' + n : 'a' + n - 10); text[9] = '\0';
  }
}

unsigned char * gl2_tempSymbol(parseContext, text, line)
  int parseContext;
  char * text;
  uint line;
{
  unsigned char * nameString;
  uint allocatorArg [4];
  unsigned char * symbol;
  
  nameString = (unsigned char *)TPoolAllocator__allocate((unsigned char *)GetGlobalPoolAllocator(),8);
  allocatorArg[0] = GetGlobalPoolAllocator();
  __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC1EPKcRKS2_(nameString,text,(unsigned char *)allocatorArg);
  symbol = gl2_findVariable(parseContext,nameString);
  if (symbol == (unsigned char *)0x0) {
    return (unsigned char *)0x0;
  }
  return (unsigned char *)TIntermediate__addSymbol
                            (*(unsigned char **)parseContext,*(uint *)(symbol + 8),*(unsigned char **)(symbol + 4),symbol + 0xc,(int)line);
}

/* Replaces the call / comma expression in *slot by a temporary (and records the assignment in prefix); descends through the node kinds
 * gl2_dup can copy. */
void gl2_hoist(parseContext, slot, prefix, count, line)
  int parseContext;
  unsigned char ** slot;
  unsigned char ** prefix;
  int * count;
  uint line;
{
  unsigned char * node;
  int * aggregate;
  int op;
  int n;
  int kind;
  int i;
  char text [16];
  unsigned char * target;
  unsigned char * source;
  unsigned char * assignment;
  unsigned char * sequence;
  
  node = *slot;
  if (node == (unsigned char *)0x0) {
    return;
  }
  if (gl2_vtableHas(node,(int)TIntermSymbol__getAsSymbolNode)) {
    return;
  }
  if ((**(code **)(*(uint *)node + 0x18))(node) != 0) {
    return;
  }
  if (gl2_vtableHas(node,(int)TIntermBinary__getAsBinaryNode)) {
    gl2_hoist(parseContext,(unsigned char **)(node + 0x34),prefix,count,line);
    gl2_hoist(parseContext,(unsigned char **)(node + 0x38),prefix,count,line);
    return;
  }
  if (gl2_vtableHas(node,(int)TIntermUnary__compileNode)) {
    gl2_hoist(parseContext,(unsigned char **)(node + 0x34),prefix,count,line);
    return;
  }
  aggregate = (int *)(**(code **)(*(uint *)node + 0x1c))(node);
  if (aggregate == (int *)0x0) {
    return;
  }
  op = aggregate[0xc];
  if ((op == 2) || (op == 0x25)) {
    kind = gl2_tempSlot(node);
    if ((kind < 0) || (16 <= gl2_tempUsed[kind]) || (7 < *count)) {
      return;
    }
    n = gl2_tempUsed[kind];
    gl2_tempUsed[kind] = n + 1;
    gl2_tempName(kind,n,text);
    target = gl2_tempSymbol(parseContext,text,line);
    source = gl2_tempSymbol(parseContext,text,line);
    if ((target == (unsigned char *)0x0) || (source == (unsigned char *)0x0)) {
      return;
    }
    assignment = (unsigned char *)TIntermediate__addAssign(*(unsigned char **)parseContext,0x76,target,node,line);
    if (assignment == (unsigned char *)0x0) {
      return;
    }
    prefix[*count] = assignment;
    *count = *count + 1;
    *slot = source;
    return;
  }
  if ((op == 0) || ((0x65 < op) && (op < 0x76))) {
    n = gl2_seqCount(node);
    sequence = (unsigned char *)(**(code **)(*aggregate + 100))(aggregate);
    for (i = 0; i < n; i = i + 1) {
      gl2_hoist(parseContext,(unsigned char **)(*(int *)(sequence + 4) + i * 4),prefix,count,line);
    }
  }
}

/* result preceded by the recorded assignments, in order. */
unsigned char * gl2_hoistWrap(parseContext, result, prefix, count, line)
  int parseContext;
  unsigned char * result;
  unsigned char ** prefix;
  int count;
  uint line;
{
  int i;
  
  for (i = count - 1; (0 <= i) && (result != (unsigned char *)0x0); i = i - 1) {
    result = (unsigned char *)TIntermediate__addComma(*(unsigned char **)parseContext,prefix[i],result,line);
  }
  return result;
}

unsigned char * gl2_matBinary(parseContext, op, left, right, line)
  int parseContext;
  int op;
  unsigned char * left;
  unsigned char * right;
  uint line;
{
  unsigned char * prefix [8];
  int count;
  
  count = 0;
  gl2_hoist(parseContext,&left,prefix,&count,line);
  gl2_hoist(parseContext,&right,prefix,&count,line);
  return gl2_hoistWrap(parseContext,gl2_matBinaryCore(parseContext,op,left,right,line),prefix,count,line);
}

unsigned char * gl2_matIndex(parseContext, base, indexNode, line)
  int parseContext;
  unsigned char * base;
  unsigned char * indexNode;
  uint line;
{
  unsigned char * prefix [8];
  int count;
  
  count = 0;
  gl2_hoist(parseContext,&base,prefix,&count,line);
  gl2_hoist(parseContext,&indexNode,prefix,&count,line);
  return gl2_hoistWrap(parseContext,gl2_matIndexCore(parseContext,base,indexNode,line),prefix,count,line);
}

unsigned char * gl2_matCompound(parseContext, assignOp, target, value, line)
  int parseContext;
  uint assignOp;
  unsigned char * target;
  unsigned char * value;
  uint line;
{
  unsigned char * prefix [8];
  int count;
  
  count = 0;
  gl2_hoist(parseContext,&value,prefix,&count,line);
  return gl2_hoistWrap(parseContext,gl2_matCompoundCore(parseContext,assignOp,target,value,line),prefix,count,line);
}

unsigned char * gl2_matCtorCall(parseContext, argsNode, function, line)
  int parseContext;
  unsigned char * argsNode;
  unsigned char * function;
  uint line;
{
  unsigned char * prefix [8];
  int count;
  
  count = 0;
  gl2_hoist(parseContext,&argsNode,prefix,&count,line);
  return gl2_hoistWrap(parseContext,gl2_matCtorCallCore(parseContext,argsNode,function,line),prefix,count,line);
}

unsigned char * gl2_dynMatAssign(parseContext, assignOp, left, value, line)
  int parseContext;
  uint assignOp;
  unsigned char * left;
  unsigned char * value;
  uint line;
{
  unsigned char * prefix [16];
  unsigned char * base;
  unsigned char * index;
  unsigned char * outer;
  int cols;
  int count;
  int npre;
  
  count = 0;
  npre = 0;
  if (!gl2_dynParseFull(left,&base,&index,&cols,&outer,prefix,&npre)) {
    return (unsigned char *)0x0;
  }
  count = npre;
  gl2_hoist(parseContext,&value,prefix,&count,line);
  return gl2_hoistWrap(parseContext,gl2_dynMatAssignCore(parseContext,assignOp,base,index,cols,outer,value,line),prefix,count,line);
}
