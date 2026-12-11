#include "decls.h"

/* _gleFeedbackLineStrip @ 0xcc278 (284 bytes) */
void _gleFeedbackLineStrip(glContext, vertices, vertexCount, lineResetMode)
  undefined4 glContext;
  int vertices;
  int vertexCount;
  int lineResetMode;
{
  double intToDoubleBias;
  undefined4 firstSegmentToken;
  undefined4 nextSegmentToken;
  uint lastVertexAddr;
  uint segmentStartVertex;
  uint segmentEndVertex;
  
  intToDoubleBias = DOUBLE_00108d70;
  if (1 < vertexCount) {
    if (lineResetMode == 0) {
      nextSegmentToken = 0x702;
      firstSegmentToken = 0x702;
    }
    else if (lineResetMode == 1) {
      firstSegmentToken = 0x707;
      nextSegmentToken = 0x702;
    }
    else {
      nextSegmentToken = 0x707;
      firstSegmentToken = 0x707;
    }
    segmentStartVertex = vertices + 0x100;
    ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,firstSegmentToken) - DOUBLE_00108d70))
    ;
    _gleFeedbackHitRecord(glContext,vertices);
    _gleFeedbackHitRecord(glContext,segmentStartVertex);
    lastVertexAddr = (vertices + vertexCount * 0x100) - 0x100;
    if (segmentStartVertex < lastVertexAddr) {
      do {
        segmentEndVertex = segmentStartVertex + 0x100;
        ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,nextSegmentToken) - intToDoubleBias));
        _gleFeedbackHitRecord(glContext,segmentStartVertex);
        _gleFeedbackHitRecord(glContext,segmentEndVertex);
        segmentStartVertex = segmentEndVertex;
      } while (segmentEndVertex < lastVertexAddr);
    }
  }
  return;
}

/* _gleFeedbackLineLoop @ 0xcc394 (344 bytes) */
void _gleFeedbackLineLoop(glContext, vertices, vertexCount, lineResetMode)
  undefined4 glContext;
  int vertices;
  int vertexCount;
  int lineResetMode;
{
  double intToDoubleBias;
  undefined4 firstSegmentToken;
  undefined4 nextSegmentToken;
  uint lastVertexAddr;
  uint segmentEndVertex;
  uint segmentStartVertex;
  
  intToDoubleBias = DOUBLE_00108d70;
  if (0 < vertexCount) {
    if (lineResetMode == 0) {
      nextSegmentToken = 0x702;
      firstSegmentToken = 0x702;
    }
    else if (lineResetMode == 1) {
      firstSegmentToken = 0x707;
      nextSegmentToken = 0x702;
    }
    else {
      nextSegmentToken = 0x707;
      firstSegmentToken = 0x707;
    }
    segmentEndVertex = vertices + 0x100;
    ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,firstSegmentToken) - DOUBLE_00108d70))
    ;
    _gleFeedbackHitRecord(glContext,vertices);
    _gleFeedbackHitRecord(glContext,segmentEndVertex);
    lastVertexAddr = (vertices + vertexCount * 0x100) - 0x100;
    if (segmentEndVertex < lastVertexAddr) {
      segmentStartVertex = segmentEndVertex;
      do {
        segmentEndVertex = segmentStartVertex + 0x100;
        ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,nextSegmentToken) - intToDoubleBias));
        _gleFeedbackHitRecord(glContext,segmentStartVertex);
        _gleFeedbackHitRecord(glContext,segmentEndVertex);
        segmentStartVertex = segmentEndVertex;
      } while (segmentEndVertex < lastVertexAddr);
    }
    ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,nextSegmentToken) - DOUBLE_00108d70))
    ;
    _gleFeedbackHitRecord(glContext,segmentEndVertex);
    _gleFeedbackHitRecord(glContext,vertices);
  }
  return;
}

/* _gleFeedbackLinesPtr @ 0xcc4ec (276 bytes) */
void _gleFeedbackLinesPtr(glContext, vertexList, vertexCount, lineResetMode)
  undefined4 glContext;
  undefined4 *vertexList;
  int vertexCount;
  int lineResetMode;
{
  undefined4 *nextVertexPtr;
  double uintToDoubleBias;
  undefined4 firstToken;
  undefined4 restToken;
  undefined4 *vertexCursor;
  
  uintToDoubleBias = DOUBLE_00108d70;
  if (1 < vertexCount) {
    if (lineResetMode == 0) {
      restToken = 0x702;
      firstToken = 0x702;
    }
    else if (lineResetMode == 1) {
      firstToken = 0x707;
      restToken = 0x702;
    }
    else {
      restToken = 0x707;
      firstToken = 0x707;
    }
    vertexCursor = vertexList + 2;
    ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,firstToken) - DOUBLE_00108d70))
    ;
    _gleFeedbackHitRecord(glContext,*vertexList);
    _gleFeedbackHitRecord(glContext,vertexList[1]);
    if (vertexCursor < vertexList + vertexCount + -1) {
      do {
        ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,restToken) - uintToDoubleBias));
        _gleFeedbackHitRecord(glContext,*vertexCursor);
        nextVertexPtr = vertexCursor + 1;
        vertexCursor = vertexCursor + 2;
        _gleFeedbackHitRecord(glContext,*nextVertexPtr);
      } while (vertexCursor < vertexList + vertexCount + -1);
    }
  }
  return;
}

/* _gleFeedbackPolygon @ 0xcc600 (480 bytes) */
void _gleFeedbackPolygon(glContext, firstVertex, vertexCount, polygonModeIndex)
  undefined4 glContext;
  uint firstVertex;
  uint vertexCount;
  uint polygonModeIndex;
{
  uint edgeStart;
  double intToDoubleBias;
  undefined4 lineToken;
  uint polygonModeThenVertexEndThenLoopCursor;
  
  intToDoubleBias = DOUBLE_00108d70;
  polygonModeThenVertexEndThenLoopCursor = polygonModeIndex & 3;
  lineToken = 0x707;
  if (polygonModeThenVertexEndThenLoopCursor != 1) {
    if (polygonModeThenVertexEndThenLoopCursor == 0) {
      polygonModeThenVertexEndThenLoopCursor = firstVertex + vertexCount * 0x100;
      for (; firstVertex < polygonModeThenVertexEndThenLoopCursor; firstVertex = firstVertex + 0x100) {
        if ((*(char *)(firstVertex + 0x7c) != '\0') && (*(char *)(firstVertex + 0x7d) == '\0')) {
          ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f28);
          _gleFeedbackHitRecord(glContext,firstVertex);
        }
      }
      return;
    }
    if (polygonModeThenVertexEndThenLoopCursor == 2) {
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f30);
      ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,vertexCount ^ 0x80000000) -
                                               DOUBLE_00108d58));
      polygonModeThenVertexEndThenLoopCursor = firstVertex + vertexCount * 0x100;
      for (; firstVertex < polygonModeThenVertexEndThenLoopCursor; firstVertex = firstVertex + 0x100) {
        _gleFeedbackHitRecord(glContext,firstVertex);
      }
      return;
    }
    if (polygonModeThenVertexEndThenLoopCursor != 3) {
      return;
    }
    lineToken = 0x702;
  }
  polygonModeThenVertexEndThenLoopCursor = firstVertex;
  while (edgeStart = polygonModeThenVertexEndThenLoopCursor, edgeStart < (firstVertex + vertexCount * 0x100) - 0x100) {
    polygonModeThenVertexEndThenLoopCursor = edgeStart + 0x100;
    if (*(char *)(edgeStart + 0x7c) != '\0') {
      ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,lineToken) - intToDoubleBias));
      _gleFeedbackHitRecord(glContext,edgeStart);
      _gleFeedbackHitRecord(glContext,polygonModeThenVertexEndThenLoopCursor);
      lineToken = 0x702;
    }
  }
  if (*(char *)(edgeStart + 0x7c) != '\0') {
    ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f34);
    _gleFeedbackHitRecord(glContext,edgeStart);
    _gleFeedbackHitRecord(glContext,firstVertex);
  }
  return;
}

/* _gleFeedbackTriangles @ 0xcc7e0 (612 bytes) */
double _gleFeedbackTriangles(undefined4 glContext,int vertexCursor,int vertexCount,uint polygonModeIndex,double forwardedFloatArg1)
{
  uint polygonModeBits;
  double intToDoubleBias;
  double lineResetTokenValue;
  undefined4 lineToken;
  int lastTriangleStart;
  int triangleStart;
  
  lineResetTokenValue = DOUBLE_00108dd0;
  intToDoubleBias = DOUBLE_00108d70;
  polygonModeBits = polygonModeIndex & 3;
  lastTriangleStart = vertexCount + -3;
  triangleStart = 0;
  if (polygonModeBits == 1) {
    if (-1 < lastTriangleStart) {
      do {
        lineToken = 0x707;
        if (*(char *)(vertexCursor + 0x7c) != '\0') {
          ((void (*)())_gleFeedbackToken)(glContext,(double)(float)lineResetTokenValue);
          _gleFeedbackHitRecord(glContext,vertexCursor);
          forwardedFloatArg1 = (double)_gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
          lineToken = 0x702;
        }
        if (*(char *)(vertexCursor + 0x17c) != '\0') {
          ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,lineToken) - intToDoubleBias));
          _gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
          forwardedFloatArg1 = (double)_gleFeedbackHitRecord(glContext,vertexCursor + 0x200);
          lineToken = 0x702;
        }
        if (*(char *)(vertexCursor + 0x27c) != '\0') {
          ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,lineToken) - intToDoubleBias));
          _gleFeedbackHitRecord(glContext,vertexCursor + 0x200);
          forwardedFloatArg1 = (double)_gleFeedbackHitRecord(glContext,vertexCursor);
        }
        triangleStart = triangleStart + 3;
        vertexCursor = vertexCursor + 0x300;
      } while (triangleStart <= lastTriangleStart);
    }
  }
  else if (polygonModeBits == 0) {
    if (-1 < lastTriangleStart) {
      do {
        if (*(char *)(vertexCursor + 0x7c) != '\0') {
          ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f28);
          forwardedFloatArg1 = (double)_gleFeedbackHitRecord(glContext,vertexCursor);
        }
        if (*(char *)(vertexCursor + 0x17c) != '\0') {
          ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f28);
          forwardedFloatArg1 = (double)_gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
        }
        if (*(char *)(vertexCursor + 0x27c) != '\0') {
          ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f28);
          forwardedFloatArg1 = (double)_gleFeedbackHitRecord(glContext,vertexCursor + 0x200);
        }
        triangleStart = triangleStart + 3;
        vertexCursor = vertexCursor + 0x300;
      } while (triangleStart <= lastTriangleStart);
    }
  }
  else if ((polygonModeBits == 2) && (-1 < lastTriangleStart)) {
    do {
      triangleStart = triangleStart + 3;
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f30);
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f38);
      _gleFeedbackHitRecord(glContext,vertexCursor);
      _gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
      forwardedFloatArg1 = (double)_gleFeedbackHitRecord(glContext,vertexCursor + 0x200);
      vertexCursor = vertexCursor + 0x300;
    } while (triangleStart <= lastTriangleStart);
  }
  return forwardedFloatArg1;
}

/* _gleFeedbackTriangleFan @ 0xcca44 (472 bytes) */
double _gleFeedbackTriangleFan(glContext, centerVertex, vertexCursor, vertexCount, polygonModeIndex)
  undefined4 glContext;
  undefined4 centerVertex;
  int vertexCursor;
  int vertexCount;
  uint polygonModeIndex;
{
  uint polygonModeBits;
  int lastTriangleIndex;
  int trianglesRemaining;
  int triangleIndex;
  int nextVertex;
  float tokenValue;
  
  polygonModeBits = polygonModeIndex & 3;
  lastTriangleIndex = vertexCount + -2;
  triangleIndex = 0;
  if (polygonModeBits == 1) {
    if (-1 < lastTriangleIndex) {
      tokenValue = (double)FLOAT_00108f34;
      do {
        nextVertex = vertexCursor + 0x100;
        triangleIndex = triangleIndex + 1;
        ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f2c);
        _gleFeedbackHitRecord(glContext,centerVertex);
        _gleFeedbackHitRecord(glContext,vertexCursor);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,vertexCursor);
        _gleFeedbackHitRecord(glContext,nextVertex);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,nextVertex);
        _gleFeedbackHitRecord(glContext,centerVertex);
        vertexCursor = nextVertex;
      } while (triangleIndex <= lastTriangleIndex);
    }
  }
  else if (polygonModeBits == 0) {
    if (-1 < lastTriangleIndex) {
      tokenValue = (double)FLOAT_00108f28;
      do {
        triangleIndex = triangleIndex + 1;
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,centerVertex);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,vertexCursor);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
        vertexCursor = vertexCursor + 0x100;
      } while (triangleIndex <= lastTriangleIndex);
    }
  }
  else if ((polygonModeBits == 2) && (-1 < lastTriangleIndex)) {
    trianglesRemaining = vertexCount + -1;
    do {
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f30);
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f38);
      _gleFeedbackHitRecord(glContext,centerVertex);
      _gleFeedbackHitRecord(glContext,vertexCursor);
      _gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
      trianglesRemaining = trianglesRemaining + -1;
      vertexCursor = vertexCursor + 0x100;
    } while (trianglesRemaining != 0);
  }
  return;
}

/* _gleFeedbackTriangleStrip @ 0xccc1c (764 bytes) */
double _gleFeedbackTriangleStrip(glContext, firstVertexThenCursor, vertexCount, polygonMode)
  undefined4 glContext;
  int firstVertexThenCursor;
  int vertexCount;
  uint polygonMode;
{
  bool hasSecondTriangle;
  uint modeBits;
  int lastTriangleIndex;
  int pairIndex;
  int thirdVertex;
  int secondOrThirdVertex;
  float primitiveToken;
  
  modeBits = polygonMode & 3;
  lastTriangleIndex = vertexCount + -3;
  pairIndex = 0;
  if (modeBits == 1) {
    hasSecondTriangle = 0 < lastTriangleIndex;
    if (-1 < lastTriangleIndex) {
      primitiveToken = (double)FLOAT_00108f34;
      do {
        secondOrThirdVertex = firstVertexThenCursor + 0x100;
        thirdVertex = firstVertexThenCursor + 0x200;
        ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f2c);
        _gleFeedbackHitRecord(glContext,firstVertexThenCursor);
        _gleFeedbackHitRecord(glContext,secondOrThirdVertex);
        ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
        _gleFeedbackHitRecord(glContext,secondOrThirdVertex);
        _gleFeedbackHitRecord(glContext,thirdVertex);
        ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
        _gleFeedbackHitRecord(glContext,thirdVertex);
        _gleFeedbackHitRecord(glContext,firstVertexThenCursor);
        if (hasSecondTriangle) {
          ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
          _gleFeedbackHitRecord(glContext,thirdVertex);
          _gleFeedbackHitRecord(glContext,secondOrThirdVertex);
          ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
          _gleFeedbackHitRecord(glContext,secondOrThirdVertex);
          _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x300);
          ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
          _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x300);
          _gleFeedbackHitRecord(glContext,thirdVertex);
        }
        pairIndex = pairIndex + 2;
        hasSecondTriangle = pairIndex < lastTriangleIndex;
        firstVertexThenCursor = thirdVertex;
      } while (pairIndex <= lastTriangleIndex);
    }
  }
  else if (modeBits == 0) {
    hasSecondTriangle = 0 < lastTriangleIndex;
    if (-1 < lastTriangleIndex) {
      primitiveToken = (double)FLOAT_00108f28;
      do {
        secondOrThirdVertex = firstVertexThenCursor + 0x200;
        ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
        _gleFeedbackHitRecord(glContext,firstVertexThenCursor);
        ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
        _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x100);
        ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
        _gleFeedbackHitRecord(glContext,secondOrThirdVertex);
        if (hasSecondTriangle) {
          ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
          _gleFeedbackHitRecord(glContext,secondOrThirdVertex);
          ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
          _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x100);
          ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
          _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x300);
        }
        pairIndex = pairIndex + 2;
        hasSecondTriangle = pairIndex < lastTriangleIndex;
        firstVertexThenCursor = secondOrThirdVertex;
      } while (pairIndex <= lastTriangleIndex);
    }
  }
  else if ((modeBits == 2) && (hasSecondTriangle = 0 < lastTriangleIndex, -1 < lastTriangleIndex)) {
    primitiveToken = (double)FLOAT_00108f30;
    do {
      secondOrThirdVertex = firstVertexThenCursor + 0x200;
      ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f38);
      _gleFeedbackHitRecord(glContext,firstVertexThenCursor);
      _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x100);
      _gleFeedbackHitRecord(glContext,secondOrThirdVertex);
      if (hasSecondTriangle) {
        ((void (*)())_gleFeedbackToken)(glContext,(double)primitiveToken);
        ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f38);
        _gleFeedbackHitRecord(glContext,secondOrThirdVertex);
        _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x100);
        _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x300);
      }
      pairIndex = pairIndex + 2;
      hasSecondTriangle = pairIndex < lastTriangleIndex;
      firstVertexThenCursor = secondOrThirdVertex;
    } while (pairIndex <= lastTriangleIndex);
  }
  return;
}

/* _gleFeedbackQuads @ 0xccf18 (508 bytes) */
double _gleFeedbackQuads(glContext, firstVertexThenCursor, vertexCount, polygonMode)
  undefined4 glContext;
  int firstVertexThenCursor;
  int vertexCount;
  uint polygonMode;
{
  uint modeBits;
  double intToDoubleBias;
  undefined4 segmentTokenType;
  int lastQuadIndex;
  int vertexIndex;
  int quadStartThenVerticesLeft;
  int edgeStartVertex;
  int edgeCounterThenPointVertex;
  
  intToDoubleBias = DOUBLE_00108d70;
  modeBits = polygonMode & 3;
  lastQuadIndex = vertexCount + -4;
  vertexIndex = 0;
  if (modeBits == 1) {
    quadStartThenVerticesLeft = firstVertexThenCursor;
    if (-1 < lastQuadIndex) {
      do {
        segmentTokenType = 0x707;
        edgeStartVertex = vertexIndex * 0x100 + firstVertexThenCursor;
        edgeCounterThenPointVertex = 2;
        do {
          if (*(char *)(edgeStartVertex + 0x7c) != '\0') {
            ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,segmentTokenType) - intToDoubleBias));
            _gleFeedbackHitRecord(glContext,edgeStartVertex);
            _gleFeedbackHitRecord(glContext,edgeStartVertex + 0x100);
            segmentTokenType = 0x702;
          }
          edgeCounterThenPointVertex = edgeCounterThenPointVertex + -1;
          edgeStartVertex = edgeStartVertex + 0x100;
        } while (-1 < edgeCounterThenPointVertex);
        if (*(char *)(quadStartThenVerticesLeft + 0x37c) != '\0') {
          ((void (*)())_gleFeedbackToken)(glContext,(double)(float)((double)CONCAT44(0x43300000,segmentTokenType) - intToDoubleBias));
          _gleFeedbackHitRecord(glContext,quadStartThenVerticesLeft + 0x300);
          _gleFeedbackHitRecord(glContext,quadStartThenVerticesLeft);
        }
        vertexIndex = vertexIndex + 4;
        quadStartThenVerticesLeft = quadStartThenVerticesLeft + 0x400;
      } while (vertexIndex <= lastQuadIndex);
    }
  }
  else if (modeBits == 0) {
    if (-1 < lastQuadIndex) {
      do {
        quadStartThenVerticesLeft = 3;
        edgeCounterThenPointVertex = vertexIndex * 0x100 + firstVertexThenCursor;
        do {
          if (*(char *)(edgeCounterThenPointVertex + 0x7c) != '\0') {
            ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f28);
            _gleFeedbackHitRecord(glContext,edgeCounterThenPointVertex);
          }
          quadStartThenVerticesLeft = quadStartThenVerticesLeft + -1;
          edgeCounterThenPointVertex = edgeCounterThenPointVertex + 0x100;
        } while (-1 < quadStartThenVerticesLeft);
        vertexIndex = vertexIndex + 4;
      } while (vertexIndex <= lastQuadIndex);
    }
  }
  else if ((modeBits == 2) && (-1 < lastQuadIndex)) {
    do {
      vertexIndex = vertexIndex + 4;
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f30);
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108ea8);
      _gleFeedbackHitRecord(glContext,firstVertexThenCursor);
      _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x100);
      _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x200);
      _gleFeedbackHitRecord(glContext,firstVertexThenCursor + 0x300);
      firstVertexThenCursor = firstVertexThenCursor + 0x400;
    } while (vertexIndex <= lastQuadIndex);
  }
  return;
}

/* _gleFeedbackQuadStrip @ 0xcd114 (552 bytes) */
double _gleFeedbackQuadStrip(glContext, vertexCursor, vertexCount, polygonModeIndex)
  undefined4 glContext;
  int vertexCursor;
  int vertexCount;
  uint polygonModeIndex;
{
  uint polygonModeBits;
  int lastQuadStart;
  int quadStart;
  int nextQuadVertex;
  float tokenValue;
  
  polygonModeBits = polygonModeIndex & 3;
  lastQuadStart = vertexCount + -4;
  quadStart = 0;
  if (polygonModeBits == 1) {
    if (-1 < lastQuadStart) {
      tokenValue = (double)FLOAT_00108f34;
      do {
        ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f2c);
        quadStart = quadStart + 2;
        _gleFeedbackHitRecord(glContext,vertexCursor);
        _gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        nextQuadVertex = vertexCursor + 0x200;
        _gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
        _gleFeedbackHitRecord(glContext,vertexCursor + 0x300);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,vertexCursor + 0x300);
        _gleFeedbackHitRecord(glContext,nextQuadVertex);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,nextQuadVertex);
        _gleFeedbackHitRecord(glContext,vertexCursor);
        vertexCursor = nextQuadVertex;
      } while (quadStart <= lastQuadStart);
    }
  }
  else if (polygonModeBits == 0) {
    if (-1 < lastQuadStart) {
      tokenValue = (double)FLOAT_00108f28;
      do {
        quadStart = quadStart + 2;
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,vertexCursor);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,vertexCursor + 0x300);
        ((void (*)())_gleFeedbackToken)(glContext,(double)tokenValue);
        _gleFeedbackHitRecord(glContext,vertexCursor + 0x200);
        vertexCursor = vertexCursor + 0x200;
      } while (quadStart <= lastQuadStart);
    }
  }
  else if ((polygonModeBits == 2) && (-1 < lastQuadStart)) {
    do {
      quadStart = quadStart + 2;
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108f30);
      ((void (*)())_gleFeedbackToken)(glContext,(double)FLOAT_00108ea8);
      _gleFeedbackHitRecord(glContext,vertexCursor);
      _gleFeedbackHitRecord(glContext,vertexCursor + 0x100);
      _gleFeedbackHitRecord(glContext,vertexCursor + 0x300);
      _gleFeedbackHitRecord(glContext,vertexCursor + 0x200);
      vertexCursor = vertexCursor + 0x200;
    } while (quadStart <= lastQuadStart);
  }
  return;
}

/* _gleTestFence @ 0xcd33c (212 bytes) */
int _gleTestFence(glContext, fenceByNameSelector, fence)
  int glContext;
  int fenceByNameSelector;
  undefined4 fence;
{
  bool previousRenderersComplete;
  int fenceObject;
  int initialOneThenRendererTestResult;
  int allRenderersComplete;
  int rendererRecordCursor;
  uint rendererIndex;
  undefined4 *rendererFenceHandlePtr;
  
  initialOneThenRendererTestResult = 1;
  allRenderersComplete = 0;
  if (fenceByNameSelector == 0) {
    fenceObject = _gleLookupHashObject(glContext + 0x543c,fence);
    allRenderersComplete = initialOneThenRendererTestResult;
    if (fenceObject == 0) {
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x502;
      }
    }
    else {
      rendererRecordCursor = glContext + 0x10000;
      rendererIndex = 0;
      if (*(char *)(glContext + 0x85a4) != '\0') {
        rendererFenceHandlePtr = (undefined4 *)(fenceObject + 0x10);
        do {
          previousRenderersComplete = allRenderersComplete != 0;
          allRenderersComplete = 0;
          if ((previousRenderersComplete) &&
             (initialOneThenRendererTestResult = (**(code **)(*(int *)(rendererRecordCursor + -0x777c) + 0x1c0))
                                (*(undefined4 *)(rendererRecordCursor + -0x7a54),0,*rendererFenceHandlePtr), initialOneThenRendererTestResult != 0)) {
            allRenderersComplete = 1;
          }
          rendererIndex = rendererIndex + 1;
          rendererRecordCursor = rendererRecordCursor + 0x2e0;
          rendererFenceHandlePtr = rendererFenceHandlePtr + 1;
        } while (rendererIndex < *(byte *)(glContext + 0x85a4));
      }
    }
  }
  return allRenderersComplete;
}

/* _gleFinishFence @ 0xcd410 (172 bytes) */
void _gleFinishFence(glContext, skipFenceFinish, fence)
  int glContext;
  int skipFenceFinish;
  undefined4 fence;
{
  int *rendererCallbacks;
  undefined4 *rendererHandlePtr;
  int fenceObject;
  undefined4 rendererFenceHandle;
  int rendererRecordCursor;
  uint loopIndex;
  undefined4 *fenceHandleCursor;
  
  if (skipFenceFinish == 0) {
    fenceObject = _gleLookupHashObject(glContext + 0x543c,fence);
    if (fenceObject == 0) {
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x502;
      }
    }
    else {
      rendererRecordCursor = glContext + 0x10000;
      loopIndex = 0;
      if (*(char *)(glContext + 0x85a4) != '\0') {
        fenceHandleCursor = (undefined4 *)(fenceObject + 0x10);
        do {
          rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
          rendererFenceHandle = *fenceHandleCursor;
          loopIndex = loopIndex + 1;
          fenceHandleCursor = fenceHandleCursor + 1;
          rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
          rendererRecordCursor = rendererRecordCursor + 0x2e0;
          (**(code **)(*rendererCallbacks + 0x1c4))(*rendererHandlePtr,0,rendererFenceHandle);
        } while (loopIndex < *(byte *)(glContext + 0x85a4));
      }
    }
  }
  return;
}

/* _gleBindRenderbuffer @ 0xcd4bc (268 bytes) */
void _gleBindRenderbuffer(glContext, renderbuffer)
  int glContext;
  int renderbuffer;
{
  undefined *freeTextureObject;
  int sharedStateThenOldRenderbuffer;
  int newRefCount;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  undefined4 *renderbufferObject;
  
  sharedStateThenOldRenderbuffer = *(int *)(glContext + 0x5148);
  renderbufferObject = (undefined4 *)0x0;
  if (renderbuffer != 0) {
    renderbufferObject = (undefined4 *)_gleLookupHashObject(((unsigned char *)0x00001004) + sharedStateThenOldRenderbuffer,renderbuffer);
    if (renderbufferObject == (undefined4 *)0x0) {
      renderbufferObject = (undefined4 *)_malloc(0xaac);
      freeTextureObject = PTR__gleFreeTextureObject_00112154;
      *renderbufferObject = 0;
      renderbufferObject[2] = 1;
      renderbufferObject[3] = freeTextureObject;
      renderbufferObject[1] = renderbuffer;
      _gleInitializeGLTexture(0x2000,1,renderbufferObject + 4,incomingR6,incomingR7,incomingR8,1);
      *(undefined2 *)((int)renderbufferObject + 0x4e) = 0x85bf;
      *(undefined2 *)(renderbufferObject + 0x12) = 0x812f;
      *(undefined2 *)(renderbufferObject + 0x13) = 0x2600;
      *(undefined2 *)(renderbufferObject + 0x11) = 0x812f;
      *(undefined2 *)((int)renderbufferObject + 0x46) = 0x812f;
      *(undefined2 *)((int)renderbufferObject + 0x4a) = 0x2600;
      _gleCreatePluginTexture(glContext,renderbufferObject + 4);
      _gleAddHashNameAndObject(glContext,((unsigned char *)0x00001004) + sharedStateThenOldRenderbuffer,renderbufferObject);
    }
    renderbufferObject[2] = renderbufferObject[2] + 1;
  }
  sharedStateThenOldRenderbuffer = *(int *)(glContext + 0x7448);
  if ((sharedStateThenOldRenderbuffer != 0) && (newRefCount = *(int *)(sharedStateThenOldRenderbuffer + 8) + -1, *(int *)(sharedStateThenOldRenderbuffer + 8) = newRefCount, newRefCount == 0)) {
    _gleFreeTextureObject(glContext,sharedStateThenOldRenderbuffer);
  }
  *(undefined4 **)(glContext + 0x7448) = renderbufferObject;
  return;
}

/* _gleRenderbufferStorage @ 0xcd5c8 (612 bytes) */
void _gleRenderbufferStorage(glContext, target, internalformat, width, height)
  int glContext;
  undefined4 target;
  uint internalformat;
  int width;
  int height;
{
  byte levelFlags;
  int attachedObject;
  int rendererIndex;
  int *attachmentCursor;
  int attachmentNameBase;
  undefined4 *srcCursor;
  undefined4 *dstCursor;
  undefined4 dataType;
  undefined4 dataFormat;
  undefined4 copiedWord;
  int renderbufferBody;
  int attachmentRecordCursor;
  int framebufferObject;
  int renderbuffer;
  int levelImage;
  int attachmentIndex;
  
  renderbuffer = *(int *)(glContext + 0x7448);
  if (renderbuffer == 0) {
    return;
  }
  renderbufferBody = renderbuffer + 0x10;
  if ((((internalformat == 0x1902) || (internalformat == 0x81a5)) || (internalformat == 0x81a6)) || (internalformat == 0x81a7))
  {
    dataFormat = 0x1902;
  }
  else {
    if (((internalformat != 0x1901) && (internalformat != 0x8d46)) &&
       ((internalformat != 0x8d47 && ((internalformat != 0x8d48 && (internalformat != 0x8d49)))))) {
      dataFormat = 0x80e1;
      dataType = 0x8367;
      goto setupRenderbufferLevelImage;
    }
    dataFormat = 0x1901;
  }
  dataType = 0x1405;
setupRenderbufferLevelImage:
  levelImage = renderbuffer + 0xd4;
  if ((*(byte *)(renderbuffer + 0xdf) & 0x20) != 0) {
    _gleDeletePluginTextureLevel(glContext,renderbufferBody,levelImage,0,0);
    if (*(int *)(renderbuffer + 0xe8) != 0) {
      levelFlags = *(byte *)(renderbuffer + 0xdf);
      if ((levelFlags & 1) == 0) {
        _gleFreeTextureLevel(glContext,renderbufferBody,levelImage);
        levelFlags = *(byte *)(renderbuffer + 0xdf);
      }
      else {
        *(undefined4 *)(renderbuffer + 0xe8) = 0;
      }
      *(byte *)(renderbuffer + 0xdf) = levelFlags & 0xef;
    }
    *(byte *)(renderbuffer + 0xdf) = *(byte *)(renderbuffer + 0xdf) & 0xdf;
  }
  _gleCreateTextureLevel(glContext,renderbufferBody,levelImage,internalformat & 0xffff,width,height,1,0,dataFormat,dataType,0,0);
  if ((width != 0) && (height != 0)) {
    _gleCreatePluginTextureLevel(glContext,renderbufferBody,levelImage,0,0,internalformat & 0xffff);
  }
  framebufferObject = *(int *)(glContext + 0x744c);
  if (framebufferObject != 0) {
    attachmentNameBase = framebufferObject + 0x10;
    attachmentCursor = (int *)(framebufferObject + 0xd4);
    attachmentIndex = 0;
    attachmentRecordCursor = attachmentNameBase;
    do {
      attachedObject = *attachmentCursor;
      attachmentCursor = attachmentCursor + 1;
      if (attachedObject == renderbuffer) {
        *(undefined4 *)(attachmentRecordCursor + 0x20) = target;
        rendererIndex = 0;
        *(undefined4 *)(attachmentRecordCursor + 0x28) = 0;
        *(undefined4 *)(attachmentRecordCursor + 0x24) = 0;
        *(undefined4 *)(attachmentRecordCursor + 0x2c) = 0;
        if (*(char *)(glContext + 0x85a4) != '\0') {
          dstCursor = (undefined4 *)(attachmentNameBase + 0xe0);
          srcCursor = (undefined4 *)(renderbuffer + 0x10);
          do {
            copiedWord = *srcCursor;
            rendererIndex = rendererIndex + 1;
            srcCursor = srcCursor + 1;
            *dstCursor = copiedWord;
            dstCursor = dstCursor + 8;
          } while (rendererIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
        }
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      }
      attachmentIndex = attachmentIndex + 1;
      attachmentNameBase = attachmentNameBase + 4;
      attachmentRecordCursor = attachmentRecordCursor + 0x18;
    } while (attachmentIndex < 6);
  }
  return;
}

/* _gleCreatePluginFramebuffer @ 0xcd82c (132 bytes) */
void _gleCreatePluginFramebuffer(glContext, pluginHandleArray)
  int glContext;
  int pluginHandleArray;
{
  int *rendererDispatch;
  undefined4 *rendererContextPtr;
  int rendererRecord;
  int loopIndex;
  int handleCursor;
  int rendererBlockCursor;
  
  rendererRecord = glContext + 0x10000;
  loopIndex = 0;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    handleCursor = pluginHandleArray;
    rendererBlockCursor = pluginHandleArray + 0xe0;
    do {
      rendererDispatch = (int *)(rendererRecord + -0x777c);
      rendererContextPtr = (undefined4 *)(rendererRecord + -0x7a54);
      rendererRecord = rendererRecord + 0x2e0;
      loopIndex = loopIndex + 1;
      (**(code **)(*rendererDispatch + 0x1fc))(*rendererContextPtr,handleCursor,pluginHandleArray + 0x20,rendererBlockCursor);
      handleCursor = handleCursor + 4;
      rendererBlockCursor = rendererBlockCursor + 0x20;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  return;
}

/* _gleDestroyPluginFramebuffer @ 0xcd8b0 (120 bytes) */
void _gleDestroyPluginFramebuffer(glContext, pluginHandleArray)
  int glContext;
  int pluginHandleArray;
{
  int *rendererDispatch;
  undefined4 *rendererContextPtr;
  int handleOffset;
  int rendererRecord;
  int loopIndex;
  
  rendererRecord = glContext + 0x10000;
  loopIndex = 0;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    do {
      rendererDispatch = (int *)(rendererRecord + -0x777c);
      handleOffset = loopIndex * 4;
      rendererContextPtr = (undefined4 *)(rendererRecord + -0x7a54);
      rendererRecord = rendererRecord + 0x2e0;
      loopIndex = loopIndex + 1;
      (**(code **)(*rendererDispatch + 0x204))(*rendererContextPtr,*(undefined4 *)(handleOffset + pluginHandleArray));
      *(undefined4 *)(handleOffset + pluginHandleArray) = 0;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  return;
}

/* _gleCreateFramebufferObject @ 0xcd928 (344 bytes) */
int _gleCreateFramebufferObject(glContext, framebuffer)
  int glContext;
  undefined4 framebuffer;
{
  undefined *freeFramebufferObject;
  undefined2 *halfwordCursor;
  undefined4 *clearCursor;
  undefined4 *rendererCursor;
  undefined4 *attachmentCursor;
  undefined4 *clearCursor2;
  undefined4 *rendererClearCursor;
  undefined4 *newObjectThenCursor;
  int remaining;
  int loopIndex;
  int remaining4;
  int remaining3;
  int remaining2;
  int innerRemaining;
  undefined4 *framebufferObject;
  
  newObjectThenCursor = (undefined4 *)_gleVecAlloc((uint)*(byte *)(glContext + 0x85a4) * 0x20 + 0xf0);
  framebufferObject = newObjectThenCursor;
  freeFramebufferObject = PTR__gleFreeFramebufferObject_00110e20;
  newObjectThenCursor[2] = 1;
  newObjectThenCursor[3] = freeFramebufferObject;
  newObjectThenCursor[1] = framebuffer;
  clearCursor = newObjectThenCursor + 0x35;
  *newObjectThenCursor = 0;
  remaining = 6;
  do {
    *clearCursor = 0;
    clearCursor = clearCursor + 1;
    remaining = remaining + -1;
  } while (remaining != 0);
  remaining2 = 8;
  newObjectThenCursor[0x3b] = 1;
  clearCursor2 = newObjectThenCursor + 4;
  do {
    *clearCursor2 = 0;
    clearCursor2 = clearCursor2 + 1;
    remaining2 = remaining2 + -1;
  } while (remaining2 != 0);
  remaining3 = 3;
  *(undefined2 *)(newObjectThenCursor + 0x30) = 0x8ce0;
  halfwordCursor = (undefined2 *)((int)newObjectThenCursor + 0xc2);
  do {
    *halfwordCursor = 0;
    halfwordCursor = halfwordCursor + 1;
    remaining3 = remaining3 + -1;
  } while (remaining3 != 0);
  remaining4 = 6;
  *(undefined2 *)(newObjectThenCursor + 0x32) = 0x8ce0;
  newObjectThenCursor[0x34] = 0;
  attachmentCursor = newObjectThenCursor;
  do {
    attachmentCursor[0xc] = 0;
    attachmentCursor[0xd] = 0;
    attachmentCursor[0xe] = 0;
    attachmentCursor[0xf] = 0;
    attachmentCursor[0x11] = 0;
    attachmentCursor[0x10] = 0;
    attachmentCursor = attachmentCursor + 6;
    remaining4 = remaining4 + -1;
  } while (remaining4 != 0);
  loopIndex = 0;
  rendererCursor = newObjectThenCursor;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    do {
      rendererClearCursor = rendererCursor + 0x3c;
      innerRemaining = 6;
      do {
        *rendererClearCursor = 0;
        rendererClearCursor = rendererClearCursor + 1;
        innerRemaining = innerRemaining + -1;
      } while (innerRemaining != 0);
      newObjectThenCursor[0x42] = 0;
      loopIndex = loopIndex + 1;
      newObjectThenCursor[0x43] = 0;
      newObjectThenCursor = newObjectThenCursor + 8;
      rendererCursor = rendererCursor + 8;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  return (int)framebufferObject;
}

/* _gleFreeFramebufferObject @ 0xcda80 (116 bytes) */
void _gleFreeFramebufferObject(glContext, framebufferObject)
  undefined4 glContext;
  int framebufferObject;
{
  int newRefCount;
  int attachedObject;
  int remaining;
  int *attachmentCursor;
  
  remaining = 5;
  ((void (*)())_gleDestroyPluginFramebuffer)(glContext,framebufferObject + 0x10);
  attachmentCursor = (int *)(framebufferObject + 0xd4);
  do {
    attachedObject = *attachmentCursor;
    attachmentCursor = attachmentCursor + 1;
    if ((attachedObject != 0) && (newRefCount = *(int *)(attachedObject + 8) + -1, *(int *)(attachedObject + 8) = newRefCount, newRefCount == 0))
    {
      _gleFreeTextureObject(glContext,attachedObject);
    }
    remaining = remaining + -1;
  } while (-1 < remaining);
  _gleVecFree(framebufferObject);
  return;
}

/* _gleUpdateFramebufferDirtyBits @ 0xcdaf4 (192 bytes) */
void _gleUpdateFramebufferDirtyBits(glContext, framebufferState)
  int glContext;
  int framebufferState;
{
  int attachmentIndexThenRendererIndex;
  int attachedObject;
  int attachmentRecord;
  
  if (*(int *)(framebufferState + 0xdc) != 0) {
    return;
  }
  attachmentIndexThenRendererIndex = 0;
  while ((attachedObject = *(int *)(attachmentIndexThenRendererIndex * 4 + framebufferState + 0xc4), attachedObject == 0 ||
         (attachmentRecord = framebufferState + attachmentIndexThenRendererIndex * 0x18,
         *(int *)(attachmentRecord + 0x30) ==
         *(int *)(attachedObject + *(int *)(attachmentRecord + 0x24) * 0x168 + *(int *)(attachmentRecord + 0x28) * 0x18 + 0xd4))))
  {
    attachmentIndexThenRendererIndex = attachmentIndexThenRendererIndex + 1;
    if (5 < attachmentIndexThenRendererIndex) {
      return;
    }
  }
  attachmentIndexThenRendererIndex = 0;
  *(undefined4 *)(framebufferState + 0xdc) = 1;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    do {
      *(undefined4 *)(framebufferState + 0xf8) = 1;
      attachmentIndexThenRendererIndex = attachmentIndexThenRendererIndex + 1;
      *(undefined4 *)(framebufferState + 0xfc) = 0;
      framebufferState = framebufferState + 0x20;
    } while (attachmentIndexThenRendererIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
  return;
}

/* _gleBindFramebuffer @ 0xcdbb4 (1100 bytes) */
void _gleBindFramebuffer(glContext, framebuffer)
  int glContext;
  int framebuffer;
{
  bool noFramebuffer;
  int attachedTexture;
  int oldAttachedTexture;
  int levelBase;
  int faceMaskBase;
  int framebufferObject;
  int sharedObjectsReloaded;
  int maskBase;
  undefined4 *tableCursor;
  undefined4 *pluginHandleCursor;
  byte levelFlags;
  undefined4 *tableDest;
  int pluginHandleArray;
  int previousFramebuffer;
  int *slotCursor;
  int *oldSlotCursor;
  int attachmentFace;
  int slotRecord;
  int slotsLeft;
  uint rendererIndex;
  uint slotIndex;
  uint attachmentLevelThenMip;
  undefined4 sharedObjects;
  undefined4 boundPluginHandle;
  undefined4 pluginHandle;
  int textureBase;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  sharedObjects = *(undefined4 *)(glContext + 0x5148);
  if (framebuffer == 0) {
    rendererIndex = 0;
    framebufferObject = 0;
    noFramebuffer = true;
    if (*(char *)(glContext + 0x85a4) != '\0') {
      tableCursor = (undefined4 *)(glContext + 0x8880);
      do {
        *tableCursor = 0;
        rendererIndex = rendererIndex + 1;
        tableCursor = tableCursor + 0xb8;
        noFramebuffer = true;
      } while (rendererIndex < *(byte *)(glContext + 0x85a4));
    }
  }
  else {
    framebufferObject = _gleLookupHashObject(sharedObjects,framebuffer);
    noFramebuffer = framebufferObject == 0;
    if (noFramebuffer) {
      framebufferObject = ((int (*)())_gleCreateFramebufferObject)(glContext,framebuffer);
      pluginHandleArray = framebufferObject + 0x10;
      ((void (*)())_gleCreatePluginFramebuffer)(glContext,pluginHandleArray);
      _gleAddHashNameAndObject(glContext,sharedObjects,framebufferObject);
      noFramebuffer = framebufferObject == 0;
    }
    else {
      pluginHandleArray = framebufferObject + 0x10;
    }
    slotIndex = 0;
    slotCursor = (int *)(framebufferObject + 0xd4);
    slotRecord = framebufferObject;
    do {
      attachedTexture = *slotCursor;
      slotCursor = slotCursor + 1;
      if (attachedTexture != 0) {
        textureBase = attachedTexture + 0x10;
        attachmentFace = *(int *)(slotRecord + 0x34);
        attachmentLevelThenMip = *(uint *)(slotRecord + 0x38);
        levelBase = textureBase + attachmentFace * 0x168 + attachmentLevelThenMip * 0x18;
        if (*(int *)(attachedTexture + 0x30) == 0) {
reloadSharedObjects:
          sharedObjectsReloaded = *(int *)(glContext + 0x5148);
        }
        else {
          sharedObjectsReloaded = *(int *)(glContext + 0x5148);
          if (*(int *)(attachedTexture + 0x30) !=
              *(int *)((uint)*(byte *)(glContext + 0x85a8) * 4 + sharedObjectsReloaded + 0x8054)) {
            _gleSynchronizePluginTextureLevels(glContext,textureBase);
            goto reloadSharedObjects;
          }
        }
        *(undefined4 *)(attachedTexture + 0x30) =
             *(undefined4 *)((uint)*(byte *)(glContext + 0x85a8) * 4 + sharedObjectsReloaded + 0x8054);
        *(byte *)(levelBase + 0xcf) = *(byte *)(levelBase + 0xcf) | 0x80;
        if (*(int *)(levelBase + 0xd8) != 0) {
          levelFlags = *(byte *)(levelBase + 0xcf);
          if (((levelFlags & 1) == 0) && (*(short *)(attachedTexture + 0x4e) == -0x7a43)) {
            _gleFreeTextureLevel(glContext,textureBase,levelBase + 0xc4);
            levelFlags = *(byte *)(levelBase + 0xcf);
          }
          maskBase = attachmentFace * 2 + textureBase;
          *(byte *)(levelBase + 0xcf) = levelFlags & 0xef;
          *(ushort *)(maskBase + 0xa0) =
               *(ushort *)(maskBase + 0xa0) &
               ((ushort)(-2 << (attachmentLevelThenMip & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (attachmentLevelThenMip & 0x1f)));
        }
        *(byte *)(levelBase + 0xcf) = *(byte *)(levelBase + 0xcf) | 0x40;
        if ((((*(uint *)(attachedTexture + 0x7c) & 0x8000) != 0) && ((int)*(short *)(attachedTexture + 0x70) == attachmentLevelThenMip))
           && (attachmentLevelThenMip = attachmentLevelThenMip + 1, (int)attachmentLevelThenMip <= (int)(uint)*(byte *)(attachedTexture + 0x93))) {
          faceMaskBase = attachmentFace * 2 + textureBase;
          attachmentFace = attachmentLevelThenMip * 0x18 + attachmentFace * 0x168 + textureBase + 0xc4;
          do {
            if (*(int *)(attachmentFace + 0x14) != 0) {
              if (((*(byte *)(attachmentFace + 0xb) & 1) == 0) && (*(short *)(attachedTexture + 0x4e) == -0x7a43)) {
                _gleFreeTextureLevel(glContext,textureBase,attachmentFace);
              }
              *(byte *)(attachmentFace + 0xb) = *(byte *)(attachmentFace + 0xb) & 0xef;
              *(ushort *)(faceMaskBase + 0xa0) =
                   *(ushort *)(faceMaskBase + 0xa0) & ~(ushort)(1 << (attachmentLevelThenMip & 0x3f));
            }
            attachmentLevelThenMip = attachmentLevelThenMip + 1;
            *(byte *)(attachmentFace + 0xb) = *(byte *)(attachmentFace + 0xb) | 0x40;
            attachmentFace = attachmentFace + 0x18;
          } while ((int)attachmentLevelThenMip <= (int)(uint)*(byte *)(attachedTexture + 0x93));
        }
      }
      slotIndex = slotIndex + 1;
      slotRecord = slotRecord + 0x18;
    } while (slotIndex < 6);
    rendererIndex = 0;
    if (*(char *)(glContext + 0x85a4) != '\0') {
      pluginHandleCursor = (undefined4 *)(framebufferObject + 0x10);
      tableDest = (undefined4 *)(glContext + 0x8880);
      do {
        pluginHandle = *pluginHandleCursor;
        rendererIndex = rendererIndex + 1;
        pluginHandleCursor = pluginHandleCursor + 1;
        *tableDest = pluginHandle;
        tableDest = tableDest + 0xb8;
      } while (rendererIndex < *(byte *)(glContext + 0x85a4));
    }
    ((void (*)())_gleUpdateFramebufferDirtyBits)(glContext,pluginHandleArray);
    *(int *)(framebufferObject + 8) = *(int *)(framebufferObject + 8) + 1;
  }
  previousFramebuffer = *(int *)(glContext + 0x744c);
  *(int *)(glContext + 0x744c) = framebufferObject;
  if (noFramebuffer) {
    boundPluginHandle = 0;
  }
  else {
    boundPluginHandle = *(undefined4 *)((uint)*(byte *)(glContext + 0x85a8) * 4 + framebufferObject + 0x10);
  }
  forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x4778))
                               (*(undefined4 *)(glContext + 0x4688), 0x5b, boundPluginHandle, 0);
  *(undefined1 *)(glContext + 0x7582) = *(undefined1 *)(*(int *)(glContext + 0x468c) + 0x25);
  if ((noFramebuffer) ||
     ((*(int *)(framebufferObject + 0xec) == 0 &&
      (((previousFramebuffer == 0 || (*(short *)(previousFramebuffer + 0xca) != *(short *)(framebufferObject + 0xca))) ||
       (*(short *)(previousFramebuffer + 0xcc) != *(short *)(framebufferObject + 0xcc))))))) {
    ((void (*)())_gleUpdateViewScissorData)(glContext,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  }
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000180;
  if (previousFramebuffer != 0) {
    slotsLeft = 6;
    oldSlotCursor = (int *)(previousFramebuffer + 0xd4);
    framebufferObject = previousFramebuffer;
    do {
      oldAttachedTexture = *oldSlotCursor;
      oldSlotCursor = oldSlotCursor + 1;
      if (oldAttachedTexture != 0) {
        oldAttachedTexture = oldAttachedTexture + *(int *)(framebufferObject + 0x34) * 0x168 + *(int *)(framebufferObject + 0x38) * 0x18;
        *(byte *)(oldAttachedTexture + 0xdf) = *(byte *)(oldAttachedTexture + 0xdf) & 0x7f;
      }
      framebufferObject = framebufferObject + 0x18;
      slotsLeft = slotsLeft + -1;
    } while (slotsLeft != 0);
    framebufferObject = *(int *)(previousFramebuffer + 8) + -1;
    *(int *)(previousFramebuffer + 8) = framebufferObject;
    if (framebufferObject == 0) {
      ((void (*)())_gleFreeFramebufferObject)(glContext,previousFramebuffer);
      return;
    }
  }
  return;
}

/* _gleFramebufferTexture @ 0xce000 (852 bytes) */
void _gleFramebufferTexture(glContext, attachmentIndex, targetIndex, textureObject, face, level, zoffset)
  int glContext;
  int attachmentIndex;
  undefined4 targetIndex;
  int textureObject;
  int face;
  uint level;
  undefined4 zoffset;
{
  undefined4 copiedWord;
  undefined4 *dstCursor;
  int attachmentBaseThenTemp;
  uint loopIndex;
  uint loopIndexThenMipLevel;
  undefined4 *srcCursor;
  undefined4 *nextLevelCursor;
  int attachmentSlotPtr;
  int levelOffset;
  int attachmentRecord;
  int oldAttachmentRecord;
  byte levelFlags;
  int oldTexture;
  undefined4 *dstCursor2;
  undefined4 *textureBody;
  
  attachmentBaseThenTemp = *(int *)(glContext + 0x744c) + 0x10;
  attachmentSlotPtr = attachmentIndex * 4 + attachmentBaseThenTemp;
  *(undefined4 *)(*(int *)(glContext + 0x744c) + 0xec) = 1;
  oldTexture = *(int *)(attachmentSlotPtr + 0xc4);
  *(int *)(attachmentSlotPtr + 0xc4) = textureObject;
  if (oldTexture != 0) {
    oldAttachmentRecord = attachmentIndex * 0x18 + attachmentBaseThenTemp;
    oldAttachmentRecord = oldTexture + *(int *)(oldAttachmentRecord + 0x24) * 0x168 + *(int *)(oldAttachmentRecord + 0x28) * 0x18;
    *(byte *)(oldAttachmentRecord + 0xdf) = *(byte *)(oldAttachmentRecord + 0xdf) & 0x7f;
  }
  if (textureObject == 0) {
    attachmentRecord = attachmentBaseThenTemp + attachmentIndex * 0x18;
    *(undefined4 *)(attachmentRecord + 0x20) = 0;
    *(undefined4 *)(attachmentRecord + 0x30) = 0;
    loopIndex = 0;
    *(undefined4 *)(attachmentRecord + 0x24) = 0;
    *(undefined4 *)(attachmentRecord + 0x28) = 0;
    *(undefined4 *)(attachmentRecord + 0x2c) = 0;
    if (*(char *)(glContext + 0x85a4) != '\0') {
      dstCursor2 = (undefined4 *)(attachmentIndex * 4 + attachmentBaseThenTemp + 0xe0);
      do {
        *dstCursor2 = 0;
        loopIndex = loopIndex + 1;
        *(undefined4 *)(attachmentBaseThenTemp + 0xf8) = 1;
        dstCursor2 = dstCursor2 + 8;
        *(undefined4 *)(attachmentBaseThenTemp + 0xfc) = 0;
        attachmentBaseThenTemp = attachmentBaseThenTemp + 0x20;
      } while (loopIndex < *(byte *)(glContext + 0x85a4));
    }
  }
  else {
    attachmentRecord = attachmentBaseThenTemp + attachmentIndex * 0x18;
    *(undefined4 *)(attachmentRecord + 0x20) = targetIndex;
    *(undefined4 *)(attachmentRecord + 0x2c) = zoffset;
    *(undefined4 *)(attachmentRecord + 0x30) = 0;
    *(int *)(attachmentRecord + 0x24) = face;
    loopIndexThenMipLevel = 0;
    *(uint *)(attachmentRecord + 0x28) = level;
    textureBody = (undefined4 *)(textureObject + 0x10);
    levelOffset = level * 0x18 + face * 0x168;
    if (*(char *)(glContext + 0x85a4) != '\0') {
      dstCursor = (undefined4 *)(attachmentIndex * 4 + attachmentBaseThenTemp + 0xe0);
      srcCursor = textureBody;
      do {
        copiedWord = *srcCursor;
        loopIndexThenMipLevel = loopIndexThenMipLevel + 1;
        *(undefined4 *)(attachmentBaseThenTemp + 0xf8) = 1;
        srcCursor = srcCursor + 1;
        *dstCursor = copiedWord;
        dstCursor = dstCursor + 8;
        *(undefined4 *)(attachmentBaseThenTemp + 0xfc) = 0;
        attachmentBaseThenTemp = attachmentBaseThenTemp + 0x20;
      } while (loopIndexThenMipLevel < *(byte *)(glContext + 0x85a4));
    }
    *(undefined4 *)(textureObject + 0x30) =
         *(undefined4 *)
          ((uint)*(byte *)(glContext + 0x85a8) * 4 + *(int *)(glContext + 0x5148) + 0x8054);
    attachmentBaseThenTemp = textureBody[face * 0x5a + level * 6 + 0x36];
    *(byte *)((int)textureBody + levelOffset + 0xcf) = *(byte *)((int)textureBody + levelOffset + 0xcf) | 0x80;
    if (attachmentBaseThenTemp != 0) {
      levelFlags = *(byte *)((int)textureBody + levelOffset + 0xcf);
      if (((levelFlags & 1) == 0) && (*(short *)(textureObject + 0x4e) == -0x7a43)) {
        _gleFreeTextureLevel(glContext,textureBody,textureBody + face * 0x5a + level * 6 + 0x31);
        levelFlags = *(byte *)((int)textureBody + levelOffset + 0xcf);
      }
      *(byte *)((int)textureBody + levelOffset + 0xcf) = levelFlags & 0xef;
      *(ushort *)((int)textureBody + face * 2 + 0xa0) =
           *(ushort *)((int)textureBody + face * 2 + 0xa0) &
           ((ushort)(-2 << (level & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (level & 0x1f)));
    }
    *(byte *)((int)textureBody + levelOffset + 0xcf) = *(byte *)((int)textureBody + levelOffset + 0xcf) | 0x40;
    if ((((*(uint *)(textureObject + 0x7c) & 0x8000) != 0) && ((int)*(short *)(textureObject + 0x70) == level)
        ) && (loopIndexThenMipLevel = level + 1, (int)loopIndexThenMipLevel <= (int)(uint)*(byte *)(textureObject + 0x93))) {
      nextLevelCursor = textureBody + face * 0x5a + loopIndexThenMipLevel * 6 + 0x31;
      do {
        if (nextLevelCursor[5] != 0) {
          if (((*(byte *)((int)nextLevelCursor + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x4e) == -0x7a43))
          {
            _gleFreeTextureLevel(glContext,textureBody,nextLevelCursor);
          }
          *(byte *)((int)nextLevelCursor + 0xb) = *(byte *)((int)nextLevelCursor + 0xb) & 0xef;
          *(ushort *)((int)textureBody + face * 2 + 0xa0) =
               *(ushort *)((int)textureBody + face * 2 + 0xa0) & ~(ushort)(1 << (loopIndexThenMipLevel & 0x3f));
        }
        loopIndexThenMipLevel = loopIndexThenMipLevel + 1;
        *(byte *)((int)nextLevelCursor + 0xb) = *(byte *)((int)nextLevelCursor + 0xb) | 0x40;
        nextLevelCursor = nextLevelCursor + 6;
      } while ((int)loopIndexThenMipLevel <= (int)(uint)*(byte *)(textureObject + 0x93));
    }
    *(int *)(textureObject + 8) = *(int *)(textureObject + 8) + 1;
  }
  if ((oldTexture != 0) && (attachmentBaseThenTemp = *(int *)(oldTexture + 8) + -1, *(int *)(oldTexture + 8) = attachmentBaseThenTemp, attachmentBaseThenTemp == 0)) {
    _gleFreeTextureObject(glContext,oldTexture);
  }
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
  return;
}

/* _gleCheckFramebufferAttachmentCompleteness @ 0xce354 (196 bytes) */
double _gleCheckFramebufferAttachmentCompleteness(unusedArg1, textureObject, attachmentRecord, attachmentSlot)
  undefined4 unusedArg1;
  int textureObject;
  int *attachmentRecord;
  int attachmentSlot;
{
  int levelRecord;
  
  attachmentRecord[5] = 1;
  levelRecord = textureObject + attachmentRecord[1] * 0x168 + attachmentRecord[2] * 0x18;
  attachmentRecord[4] = *(int *)(levelRecord + 0xc4);
  if (*(short *)(levelRecord + 200) == 0) {
    return;
  }
  if (*(short *)(levelRecord + 0xca) == 0) {
    return;
  }
  if (*attachmentRecord == 1) {
    if ((int)((uint)*(ushort *)(levelRecord + 0xcc) + (uint)*(byte *)(levelRecord + 0xce)) <= attachmentRecord[3]) {
      return;
    }
    if (attachmentRecord[3] < (int)-(uint)*(byte *)(levelRecord + 0xce)) {
      return;
    }
  }
  if (((attachmentSlot < 4) && (*(short *)(textureObject + 0x26) != 0x1907)) &&
     (*(short *)(textureObject + 0x26) != 0x1908)) {
    return;
  }
  if ((attachmentSlot == 4) && (*(short *)(textureObject + 0x26) != 0x1902)) {
    return;
  }
  if ((attachmentSlot == 5) && (*(short *)(textureObject + 0x26) != 0x1901)) {
    return;
  }
  attachmentRecord[5] = 0;
  return;
}

/* _gleUpdateFramebufferCompleteness @ 0xce418 (588 bytes) */
void _gleUpdateFramebufferCompleteness(int glContext,int framebufferObject,undefined4 unusedArg3,undefined4 unusedArg4,undefined4 unusedArg5,undefined4 unusedArg6,undefined4 unusedArg7,double forwardedFloatArg1ThenCalleeResult,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  ushort drawBufferEnum;
  undefined4 framebufferStatus;
  int attachedImage;
  uint distinctCountThenScanIndex;
  int attachmentObjectThenSeenImage;
  int *seenImageCursor;
  ushort *drawBufferPtr;
  short colorAttachmentFormat;
  int attachmentIndex;
  uint distinctImageCount;
  int *attachmentSlotPtr;
  int attachmentRecordCursorThenDrawBufferIndex;
  int seenImages [8];
  
  colorAttachmentFormat = 0;
  *(undefined1 *)(glContext + 0x759d) = 0;
  *(undefined4 *)(framebufferObject + 0xdc) = 0;
  *(undefined2 *)(framebufferObject + 0xba) = 0;
  attachmentIndex = 0;
  *(undefined2 *)(framebufferObject + 0xbc) = 0;
  attachmentSlotPtr = (int *)(framebufferObject + 0xc4);
  distinctImageCount = 0;
  attachmentRecordCursorThenDrawBufferIndex = framebufferObject;
  do {
    attachmentObjectThenSeenImage = *attachmentSlotPtr;
    attachmentSlotPtr = attachmentSlotPtr + 1;
    distinctCountThenScanIndex = distinctImageCount;
    if (attachmentObjectThenSeenImage != 0) {
      attachedImage = attachmentObjectThenSeenImage + 0x10 + *(int *)(attachmentRecordCursorThenDrawBufferIndex + 0x24) * 0x168 + *(int *)(attachmentRecordCursorThenDrawBufferIndex + 0x28) * 0x18;
      if (*(int *)(attachmentRecordCursorThenDrawBufferIndex + 0x30) != *(int *)(attachedImage + 0xc4)) {
        forwardedFloatArg1ThenCalleeResult = (double)((double (*)())_gleCheckFramebufferAttachmentCompleteness)(glContext,attachmentObjectThenSeenImage + 0x10,attachmentRecordCursorThenDrawBufferIndex + 0x20,attachmentIndex);
      }
      if (*(int *)(attachmentRecordCursorThenDrawBufferIndex + 0x34) != 0) {
        framebufferStatus = 0x8cd6;
        goto storeFramebufferStatus;
      }
      if (*(short *)(framebufferObject + 0xba) == 0) {
        *(undefined2 *)(framebufferObject + 0xba) = *(undefined2 *)(attachedImage + 200);
        *(undefined2 *)(framebufferObject + 0xbc) = *(undefined2 *)(attachedImage + 0xca);
      }
      else if ((*(short *)(framebufferObject + 0xba) != *(short *)(attachedImage + 200)) ||
              (*(short *)(framebufferObject + 0xbc) != *(short *)(attachedImage + 0xca))) {
        *(undefined4 *)(framebufferObject + 0xc0) = 0x8cd9;
        return;
      }
      if (attachmentIndex < 4) {
        if (colorAttachmentFormat == 0) {
          colorAttachmentFormat = *(short *)(attachmentObjectThenSeenImage + 0x88);
        }
        else if (colorAttachmentFormat != *(short *)(attachmentObjectThenSeenImage + 0x88)) {
          framebufferStatus = 0x8cda;
          goto storeFramebufferStatus;
        }
      }
      distinctCountThenScanIndex = 0;
      if (distinctImageCount != 0) {
        seenImageCursor = seenImages;
        do {
          attachmentObjectThenSeenImage = *seenImageCursor;
          seenImageCursor = seenImageCursor + 1;
          if (attachmentObjectThenSeenImage == attachedImage + 0xc4) {
            framebufferStatus = 0x8cd8;
            goto storeFramebufferStatus;
          }
          distinctCountThenScanIndex = distinctCountThenScanIndex + 1;
        } while (distinctCountThenScanIndex < distinctImageCount);
      }
      distinctCountThenScanIndex = distinctImageCount + 1;
      seenImages[distinctImageCount] = attachedImage + 0xc4;
    }
    attachmentIndex = attachmentIndex + 1;
    attachmentRecordCursorThenDrawBufferIndex = attachmentRecordCursorThenDrawBufferIndex + 0x18;
    distinctImageCount = distinctCountThenScanIndex;
  } while (attachmentIndex < 6);
  if (distinctCountThenScanIndex == 0) {
    framebufferStatus = 0x8cd7;
  }
  else {
    attachmentRecordCursorThenDrawBufferIndex = 0;
    drawBufferPtr = (ushort *)(framebufferObject + 0xb0);
    do {
      drawBufferEnum = *drawBufferPtr;
      drawBufferPtr = drawBufferPtr + 1;
      if ((drawBufferEnum != 0) && (*(int *)((drawBufferEnum - 0x8ce0) * 4 + framebufferObject + 0xc4) == 0)) {
        framebufferStatus = 0x8cdb;
        goto storeFramebufferStatus;
      }
      attachmentRecordCursorThenDrawBufferIndex = attachmentRecordCursorThenDrawBufferIndex + 1;
    } while (attachmentRecordCursorThenDrawBufferIndex < 4);
    if ((*(ushort *)(framebufferObject + 0xb8) == 0) ||
       (*(int *)((*(ushort *)(framebufferObject + 0xb8) - 0x8ce0) * 4 + framebufferObject + 0xc4) != 0)) {
      ((void (*)())_gleUpdateViewScissorData)(glContext,forwardedFloatArg1ThenCalleeResult,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
      *(undefined4 *)(framebufferObject + 0xc0) = 0;
      *(undefined1 *)(glContext + 0x759d) = 1;
      return;
    }
    framebufferStatus = 0x8cdc;
  }
storeFramebufferStatus:
  *(undefined4 *)(framebufferObject + 0xc0) = framebufferStatus;
  return;
}

/* _gleCheckFramebufferStatus @ 0xce664 (1200 bytes) */
int _gleCheckFramebufferStatus(int glContext,int framebufferRecord,int *forwardedArg3ThenClearCursor,undefined4 forwardedArg4,undefined4 forwardedArg5,undefined4 forwardedArg6,undefined4 forwardedArg7,double forwardedFloatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  char rendererInfoByte79;
  int *dirtyBitArrayCursor;
  int dirtyBitArrayWord;
  int framebufferObject;
  int matrixFuncDirty;
  int statusCode;
  int remaining;
  int clearIndex;
  int loopIndex;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterCall3;
  double f1AfterCall4;
  
  if (*(int *)(framebufferRecord + 0xdc) != 0) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferRecord,forwardedArg3ThenClearCursor,forwardedArg4,forwardedArg5,forwardedArg6,forwardedArg7,forwardedFloatArg1,floatArg2,floatArg3,
               floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
    forwardedFloatArg1 = forwardedFloatArg1;
  }
  if (*(int *)(framebufferRecord + 0xc0) != 0) {
    return *(int *)(framebufferRecord + 0xc0);
  }
  matrixFuncDirty = *(int *)(glContext + 0x50ac);
  if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1 = f1AfterCall1;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    dirtyFlagWords = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedArg3ThenClearCursor,forwardedArg4,forwardedArg5,forwardedArg6,matrixFuncDirty,forwardedFloatArg1,floatArg2,
                 floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      forwardedFloatArg1 = forwardedFloatArg1;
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
          forwardedFloatArg1 = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          forwardedFloatArg1 = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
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
    if (rendererInfoByte79Clear) {
      stateClean = ((*dirtyFlagWords == 0 && *(int *)(glContext + 0x314) == 0) && dirtyWord3ThenMasked == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    else {
      stateClean = (((*dirtyFlagWords == 0 && *(int *)(glContext + 0x314) == 0) &&
               (*(uint *)(glContext + 0x318) & 0xfffffffd) == 0) && dirtyWord3ThenMasked == 0) &&
              *(int *)(glContext + 800) == 0;
    }
    if (!stateClean) {
      if (*(char *)(glContext + 0x85a8) == *(char *)(glContext + 0x85a6)) {
        dispatchFlags = (**(code **)(glContext + 0x4788))
                          (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,dirtyFlagWords);
        if ((((dispatchFlags & 3) != (uint)*(byte *)(glContext + 0x7580)) ||
            ((dispatchFlags & 4) != (uint)*(byte *)(glContext + 0x7581))) ||
           (forwardedFloatArg1 = f1AfterCall3, (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0')))
        {
          if ((dispatchFlags & 4) == 0) {
            dispatchFlags = dispatchFlags & 0xfffffffe;
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
          }
          forwardedFloatArg1 = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
        }
      }
      else {
        forwardedFloatArg1 = (double)_gleSwitchToNonRevertRenderer(glContext);
      }
    }
    clearIndex = 0;
    forwardedArg3ThenClearCursor = dirtyFlagWords;
    do {
      clearIndex = clearIndex + 1;
      *forwardedArg3ThenClearCursor = 0;
      forwardedArg3ThenClearCursor = forwardedArg3ThenClearCursor + 1;
    } while (clearIndex < 0x13);
  }
  if (-1 < *(int *)((uint)*(byte *)(glContext + 0x85a8) * 0x20 + framebufferRecord + 0xfc)) goto computeStatusFromDrawBuffer;
  matrixFuncDirty = *(int *)(glContext + 0x50ac);
  if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1 = f1AfterCall4;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto computeStatusFromDrawBuffer;
  framebufferObject = *(int *)(glContext + 0x744c);
  dirtyFlagWords = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedArg3ThenClearCursor,forwardedArg4,forwardedArg5,forwardedArg6,matrixFuncDirty,forwardedFloatArg1,floatArg2,floatArg3
               ,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
  }
  if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadDirtyWord3Alt:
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
      goto loadDirtyWord3Alt;
    }
  }
  rendererInfoByte79Clear = rendererInfoByte79 == '\0';
  if (rendererInfoByte79Clear) {
    dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
  }
  else {
    dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
  }
  if (rendererInfoByte79Clear) {
    stateClean = ((*dirtyFlagWords == 0 && *(int *)(glContext + 0x314) == 0) && dirtyWord3ThenMasked == 0) &&
            *(int *)(glContext + 800) == 0;
  }
  else {
    stateClean = (((*dirtyFlagWords == 0 && *(int *)(glContext + 0x314) == 0) &&
             (*(uint *)(glContext + 0x318) & 0xfffffffd) == 0) && dirtyWord3ThenMasked == 0) &&
            *(int *)(glContext + 800) == 0;
  }
  if (!stateClean) {
    if (*(char *)(glContext + 0x85a8) == *(char *)(glContext + 0x85a6)) {
      dispatchFlags = (**(code **)(glContext + 0x4788))
                        (*(undefined4 *)(glContext + 0x4688),glContext + 0x4698,dirtyFlagWords);
      if ((((dispatchFlags & 3) != (uint)*(byte *)(glContext + 0x7580)) ||
          ((dispatchFlags & 4) != (uint)*(byte *)(glContext + 0x7581))) ||
         ((dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0'))) {
        if ((dispatchFlags & 4) == 0) {
          dispatchFlags = dispatchFlags & 0xfffffffe;
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
        }
        _gleUpdateDispatchCodeChange(glContext,dispatchFlags);
      }
    }
    else {
      _gleSwitchToNonRevertRenderer(glContext);
    }
  }
  remaining = 0x13;
  do {
    *dirtyFlagWords = 0;
    dirtyFlagWords = dirtyFlagWords + 1;
    remaining = remaining + -1;
  } while (remaining != 0);
computeStatusFromDrawBuffer:
  statusCode = 0x8cdd;
  if ((*(uint *)((uint)*(byte *)(glContext + 0x85a8) * 0x20 + framebufferRecord + 0xfc) & 1) == 0) {
    statusCode = 0x8cd5;
  }
  return statusCode;
}

/* _gleSynchronizePluginFramebuffer @ 0xceb14 (172 bytes) */
int _gleSynchronizePluginFramebuffer(glContext)
  int glContext;
{
  int attachedObject;
  int rendererHandleSlot;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int glContextThenRendererRecordThenResult;
  int remaining;
  int *attachmentCursor;
  
  glContextThenRendererRecordThenResult = glContext;
  if (*(int *)(glContext + 0x744c) != 0) {
    attachmentCursor = (int *)(*(int *)(glContext + 0x744c) + 0xd4);
    remaining = 5;
    do {
      attachedObject = *attachmentCursor;
      attachmentCursor = attachmentCursor + 1;
      if (attachedObject != 0) {
        _gleSynchronizePluginTextureLevels(glContext,attachedObject + 0x10);
      }
      remaining = remaining + -1;
    } while (-1 < remaining);
    rendererHandleSlot = (uint)*(byte *)(glContext + 0x85a6) * 4 + *(int *)(glContext + 0x744c);
    glContextThenRendererRecordThenResult = (uint)*(byte *)(glContext + 0x85a6) * 0x2e0 + glContext;
    glContextThenRendererRecordThenResult = (**(code **)(*(int *)(glContextThenRendererRecordThenResult + 0x8884) + 0x138))
                      (*(undefined4 *)(glContextThenRendererRecordThenResult + 0x85ac),0x5b,*(undefined4 *)(rendererHandleSlot + 0x10),0,incomingR7,
                       incomingR8,rendererHandleSlot);
  }
  *(undefined1 *)(glContext + 0x7582) = *(undefined1 *)(*(int *)(glContext + 0x468c) + 0x25);
  return glContextThenRendererRecordThenResult;
}

/* _gleFreeFramebufferState @ 0xcebc0 (256 bytes) */
void _gleFreeFramebufferState(glContext)
  int glContext;
{
  int framebufferRefCount;
  int textureObject;
  int framebufferObjectThenRefCount;
  
  framebufferObjectThenRefCount = *(int *)(glContext + 0x744c);
  textureObject = *(int *)(glContext + 0x7448);
  if (framebufferObjectThenRefCount != 0) {
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    framebufferRefCount = *(int *)(framebufferObjectThenRefCount + 8) + -1;
    *(int *)(framebufferObjectThenRefCount + 8) = framebufferRefCount;
    if (framebufferRefCount == 0) {
      ((void (*)())_gleFreeFramebufferObject)(glContext,framebufferObjectThenRefCount);
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
  }
  if (textureObject != 0) {
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    framebufferObjectThenRefCount = *(int *)(textureObject + 8) + -1;
    *(int *)(textureObject + 8) = framebufferObjectThenRefCount;
    if (framebufferObjectThenRefCount == 0) {
      _gleFreeTextureObject(glContext,textureObject);
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return;
    }
  }
  return;
}

/* _gleGenerateMipmap @ 0xcecc0 (208 bytes) */
void _gleGenerateMipmap(glContext, target)
  int glContext;
  undefined4 target;
{
  int *rendererFuncs;
  undefined4 *rendererContext;
  undefined4 *textureObjectThenRendererHandleCursor;
  undefined4 rendererTextureHandle;
  int faceCountThenRendererRecordCursor;
  int faceIndexThenRendererIndex;
  int nextFaceIndex;
  
  textureObjectThenRendererHandleCursor = (undefined4 *)_gleLookUpNonProxyTexture(glContext,target);
  if ((*(ushort *)(textureObjectThenRendererHandleCursor + 9) & 0xf) != 2) {
    faceCountThenRendererRecordCursor = 6;
    if ((*(ushort *)(textureObjectThenRendererHandleCursor + 9) & 0xf) != 0) {
      faceCountThenRendererRecordCursor = 1;
    }
    faceIndexThenRendererIndex = 0;
    if (faceCountThenRendererRecordCursor != 0) {
      do {
        nextFaceIndex = faceIndexThenRendererIndex + 1;
        _gleGenMipmapsToLevel
                  (glContext,textureObjectThenRendererHandleCursor,faceIndexThenRendererIndex,(int)*(short *)(textureObjectThenRendererHandleCursor + 0x18),
                   (int)*(short *)((int)textureObjectThenRendererHandleCursor + 0x62),0);
        faceIndexThenRendererIndex = nextFaceIndex;
      } while (nextFaceIndex < faceCountThenRendererRecordCursor);
    }
    faceCountThenRendererRecordCursor = glContext + 0x10000;
    faceIndexThenRendererIndex = 0;
    if (*(char *)(glContext + 0x85a4) != '\0') {
      do {
        rendererFuncs = (int *)(faceCountThenRendererRecordCursor + -0x777c);
        rendererTextureHandle = *textureObjectThenRendererHandleCursor;
        faceIndexThenRendererIndex = faceIndexThenRendererIndex + 1;
        textureObjectThenRendererHandleCursor = textureObjectThenRendererHandleCursor + 1;
        rendererContext = (undefined4 *)(faceCountThenRendererRecordCursor + -0x7a54);
        faceCountThenRendererRecordCursor = faceCountThenRendererRecordCursor + 0x2e0;
        (**(code **)(*rendererFuncs + 0x154))(*rendererContext,rendererTextureHandle,0x80);
      } while (faceIndexThenRendererIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
    }
  }
  return;
}

/* _gleFogExp2 @ 0xced90 (56 bytes) */
double _gleFogExp2(int glContext,float floatArg1)
{
  float densityDistanceThenNegSquare;
  float one;
  
  densityDistanceThenNegSquare = (*(float *)(glContext + 0x3150) * floatArg1);
  one = *(float *)(glContext + 0x24);
  densityDistanceThenNegSquare = densityDistanceThenNegSquare * -densityDistanceThenNegSquare;
  return (double)(one / ((((*(float *)(glContext + 0x38) * densityDistanceThenNegSquare - *(float *)(glContext + 0x34)) *
                             densityDistanceThenNegSquare + *(float *)(glContext + 0x30)) * densityDistanceThenNegSquare - one) * densityDistanceThenNegSquare + one));
}

/* _gleLFSParse @ 0xcedc8 (612 bytes) */
void _gleLFSParse(glContext)
  int glContext;
{
  uint usageFlags;
  int slotCursor;
  int stream;
  int parseStatus;
  int chunk;
  uint listIndex;
  uint newUsageFlags;
  undefined4 sourceString;
  undefined4 streamBuffer;
  int *chunkList;
  int oldStream;
  int parser;
  int programObject;
  int remaining;
  int streamSize [7];
  
  programObject = *(int *)(glContext + 0x5424);
  chunkList = (int *)0x0;
  sourceString = *(undefined4 *)(programObject + 0x14);
  oldStream = *(int *)(programObject + 0x4e4);
  if (*(int *)(programObject + 0x4cc) != 0) {
    _gleVecFree(*(int *)(programObject + 0x4cc));
    *(undefined4 *)(programObject + 0x4cc) = 0;
  }
  if (oldStream != 0) {
    _LFSStreamFree(oldStream);
  }
  parser = ((int (*)())_LFSParserCreate)();
  ((int (*)())_LFSParserAttachString)(parser,sourceString,1);
  stream = _LFSStreamCreate();
  ((void (*)())_LFSParserAttachStream)(parser,stream);
  parseStatus = ((int (*)())_LFSParserParse)(parser);
  if (parseStatus == 0) {
    *(undefined4 *)(programObject + 0x4e8) = 0;
    listIndex = 0;
    do {
      if (listIndex == 0) {
        chunkList = *(int **)(stream + 4);
      }
      if (listIndex == 1) {
        chunkList = *(int **)(stream + 0xc);
      }
      for (chunk = *chunkList; chunk != 0; chunk = *(int *)(chunk + 0x4c)) {
        if (*(int *)(chunk + 8) == 5) {
          switch(*(undefined4 *)(chunk + 0xc)) {
          case 0:
            usageFlags = *(uint *)(programObject + 0x4e8) | 1;
            break;
          case 1:
            usageFlags = *(uint *)(programObject + 0x4e8) | 2;
            break;
          case 2:
            usageFlags = *(uint *)(programObject + 0x4e8) | 4;
            break;
          case 3:
            usageFlags = *(uint *)(programObject + 0x4e8) | 8;
            break;
          case 4:
            usageFlags = *(uint *)(programObject + 0x4e8) | 0x10;
            break;
          case 5:
            usageFlags = *(uint *)(programObject + 0x4e8) | 0x20;
            break;
          case 6:
            usageFlags = *(uint *)(programObject + 0x4e8) | 0x40;
            break;
          case 7:
            usageFlags = *(uint *)(programObject + 0x4e8) | 0x80;
            break;
          default:
            goto switchD_000ceebc_default;
          }
          *(uint *)(programObject + 0x4e8) = usageFlags;
        }
switchD_000ceebc_default: ;
      }
      listIndex = listIndex + 1;
    } while (listIndex < 2);
    for (chunk = **(int **)(stream + 0x10); chunk != 0; chunk = *(int *)(chunk + 0x4c)) {
      slotCursor = chunk + 4;
      remaining = 3;
      do {
        if (*(int *)(slotCursor + 0x14) == 4) {
          if (*(int *)(slotCursor + 0x18) == 0) {
            newUsageFlags = *(uint *)(programObject + 0x4e8) | 0x100;
          }
          else {
            if (*(int *)(slotCursor + 0x18) != 1) goto nextSlot;
            newUsageFlags = *(uint *)(programObject + 0x4e8) | 0x200;
          }
          *(uint *)(programObject + 0x4e8) = newUsageFlags;
        }
nextSlot:
        slotCursor = slotCursor + 0x10;
        remaining = remaining + -1;
      } while (remaining != 0);
    }
    *(int *)(programObject + 0x4e4) = stream;
    _LFSStreamGetStream(stream,0,streamSize);
    streamBuffer = _gleVecAlloc(streamSize[0] << 2);
    *(undefined4 *)(programObject + 0x4cc) = streamBuffer;
    _LFSStreamGetStream(stream,streamBuffer,streamSize);
    **(undefined1 **)(glContext + 0x5418) = 0;
    *(undefined4 *)(glContext + 0x541c) = 0xffffffff;
  }
  else {
    _snprintf(*(char **)(glContext + 0x5418),0x600,"Error on line %i: %s;",*(int *)(parser + 0x460) + 1
              ,parser + 0x5c);
    *(undefined4 *)(glContext + 0x541c) = 0;
  }
  ((void (*)())_LFSParserFree)(parser);
  return;
}

/* _LFSParserCreate @ 0xcf04c (60 bytes) */
int _LFSParserCreate()
{
  undefined4 parser;
  
  parser = _calloc(0x46c,1);
  ((int (*)())_LFSParserInit)(parser);
  return parser;
}

/* _LFSParserInit @ 0xcf088 (12 bytes) */
int _LFSParserInit(parser)
  undefined4 parser;
{
  undefined4 memsetResult;
  
  memsetResult = _memset(parser,0,0x46c);
  return memsetResult;
}

/* _LFSParserShutdown @ 0xcf094 (12 bytes) */
int _LFSParserShutdown(parser)
  undefined4 parser;
{
  undefined4 attachResult;
  
  attachResult = ((int (*)())_LFSParserAttachString)(parser,0,0);
  return attachResult;
}

/* _LFSParserFree @ 0xcf0a0 (48 bytes) */
void _LFSParserFree(parser)
  undefined4 parser;
{
  ((int (*)())_LFSParserShutdown)(parser);
  _free(parser);
  return;
}

/* _LFSParserAttachStream @ 0xcf0d0 (64 bytes) */
void _LFSParserAttachStream(parser, stream)
  int parser;
  undefined4 stream;
{
  if (*(int *)(parser + 0x14) != 0) {
    _LFSStreamFree(*(int *)(parser + 0x14));
  }
  *(undefined4 *)(parser + 0x14) = stream;
  return;
}

/* _LFSParserCheckForNewline @ 0xcf110 (96 bytes) */
int _LFSParserCheckForNewline(unusedArg1, text, position, textLength, newlineLengthOut)
  undefined4 unusedArg1;
  int text;
  int position;
  uint textLength;
  undefined4 *newlineLengthOut;
{
  char currentChar;
  
  if (position + 1U < textLength) {
    currentChar = *(char *)(text + position);
    if ((currentChar == '\r') && (*(char *)(text + position + 1) == '\n')) {
      *newlineLengthOut = 2;
      return true;
    }
  }
  else {
    currentChar = *(char *)(text + position);
  }
  if (currentChar == '\n') {
    return true;
  }
  return currentChar == '\r';
}

/* _LFSParserPreprocessString @ 0xcf170 (568 bytes) */
int _LFSParserPreprocessString(forwardedArg1, sourceString)
  undefined4 forwardedArg1;
  int sourceString;
{
  char currentChar;
  bool inComment;
  uint sourceLength;
  int newlineFound;
  undefined1 *processedString;
  uint sourceIndex;
  int outputLengthThenNewlineResult;
  undefined1 *outputCursor;
  int sourceAdvance [5];
  
  sourceIndex = 0;
  sourceLength = _strlen(sourceString);
  inComment = false;
  outputLengthThenNewlineResult = 0;
  if (sourceLength != 0) {
    do {
      sourceAdvance[0] = 1;
      if (inComment) {
        newlineFound = ((int (*)())_LFSParserCheckForNewline)(forwardedArg1,sourceString,sourceIndex,sourceLength,sourceAdvance);
        if ((newlineFound != 0) || (*(char *)(sourceString + sourceIndex) == '\0')) {
          inComment = false;
        }
countOutputChar:
        outputLengthThenNewlineResult = outputLengthThenNewlineResult + 1;
      }
      else {
        currentChar = *(char *)(sourceString + sourceIndex);
        if (currentChar != '#') {
          if (((((currentChar == '[') || (currentChar == ']')) || (currentChar == '=')) ||
              ((currentChar == '{' || (currentChar == '}')))) ||
             ((currentChar == ';' || ((currentChar == '.' || (currentChar == ',')))))) {
            outputLengthThenNewlineResult = outputLengthThenNewlineResult + 2;
          }
          goto countOutputChar;
        }
        inComment = true;
      }
      sourceIndex = sourceIndex + sourceAdvance[0];
    } while (sourceIndex < sourceLength);
  }
  sourceIndex = 0;
  processedString = (undefined1 *)_calloc(outputLengthThenNewlineResult + 1,1);
  inComment = false;
  outputCursor = processedString;
  if (sourceLength != 0) {
    do {
      sourceAdvance[0] = 1;
      if (inComment) {
        outputLengthThenNewlineResult = ((int (*)())_LFSParserCheckForNewline)(forwardedArg1,sourceString,sourceIndex,sourceLength,sourceAdvance);
        if (outputLengthThenNewlineResult != 0) {
          *outputCursor = 10;
          inComment = false;
          outputCursor = outputCursor + 1;
        }
        if (*(char *)(sourceString + sourceIndex) == '\0') {
          inComment = false;
          *outputCursor = 0;
          goto advanceOutputCursor;
        }
      }
      else {
        currentChar = *(char *)(sourceString + sourceIndex);
        if (currentChar == '#') {
          inComment = true;
        }
        else {
          if ((((currentChar == '[') || (currentChar == ']')) || (currentChar == '=')) ||
             (((currentChar == '{' || (currentChar == '}')) ||
              ((currentChar == ';' || ((currentChar == '.' || (currentChar == ',')))))))) {
            *outputCursor = 0x20;
            outputCursor[1] = currentChar;
            outputCursor = outputCursor + 2;
            *outputCursor = 0x20;
          }
          else {
            outputLengthThenNewlineResult = ((int (*)())_LFSParserCheckForNewline)(forwardedArg1,sourceString,sourceIndex,sourceLength,sourceAdvance);
            if (outputLengthThenNewlineResult == 0) {
              *outputCursor = *(undefined1 *)(sourceString + sourceIndex);
            }
            else {
              *outputCursor = 10;
            }
          }
advanceOutputCursor:
          outputCursor = outputCursor + 1;
        }
      }
      sourceIndex = sourceIndex + sourceAdvance[0];
    } while (sourceIndex < sourceLength);
  }
  return processedString;
}

/* _LFSParserAttachString @ 0xcf3a8 (252 bytes) */
int _LFSParserAttachString(parser, sourceString, preprocessFlag)
  int *parser;
  int sourceString;
  int preprocessFlag;
{
  int sourceLengthThenPreprocessedTextThenNewlineResult;
  int textCopy;
  uint textLength;
  uint scanPosition;
  int stepLength [4];
  
  if (*parser == 0) {
    if (sourceString != 0) {
      if (preprocessFlag == 0) {
        sourceLengthThenPreprocessedTextThenNewlineResult = _strlen(sourceString);
        textCopy = _calloc(sourceLengthThenPreprocessedTextThenNewlineResult + 1,1);
        *parser = textCopy;
        _memmove(textCopy,sourceString,sourceLengthThenPreprocessedTextThenNewlineResult);
      }
      else {
        sourceLengthThenPreprocessedTextThenNewlineResult = ((int (*)())_LFSParserPreprocessString)(parser,sourceString);
        *parser = sourceLengthThenPreprocessedTextThenNewlineResult;
      }
      scanPosition = 0;
      textLength = _strlen(*parser);
      parser[2] = 0;
      parser[1] = textLength;
      if (textLength != 0) {
        do {
          stepLength[0] = 1;
          sourceLengthThenPreprocessedTextThenNewlineResult = ((int (*)())_LFSParserCheckForNewline)(parser,*parser,scanPosition,textLength,stepLength);
          if (sourceLengthThenPreprocessedTextThenNewlineResult != 0) {
            parser[2] = parser[2] + 1;
          }
          textLength = parser[1];
          scanPosition = scanPosition + stepLength[0];
        } while (scanPosition < textLength);
      }
    }
  }
  else {
    _free(*parser);
    parser[1] = 0;
    *parser = 0;
  }
  return;
}

/* _LFSParserEatWhiteSpace @ 0xcf4a4 (76 bytes) */
void _LFSParserEatWhiteSpace(parser)
  int *parser;
{
  uint currentChar;
  int position;
  
  while( true ) {
    position = parser[3];
    if (position == parser[1]) {
      return;
    }
    currentChar = (uint)*(byte *)(*parser + position);
    if ((1 < currentChar - 9) && (currentChar != 0x20)) break;
    parser[3] = position + 1;
    if (currentChar == 10) {
      parser[4] = parser[4] + 1;
    }
  }
  return;
}

/* _LFSParserGetCharacter @ 0xcf4f0 (252 bytes) */
int _LFSParserGetCharacter(parser, outChar, backward)
  int *parser;
  byte *outChar;
  int backward;
{
  bool forward;
  bool pendingWhitespace;
  bool charProduced;
  int cursor;
  uint charValue;
  
  forward = backward == 0;
  charProduced = false;
  pendingWhitespace = false;
  do {
    if (forward) {
      cursor = parser[3];
      if (cursor == parser[1]) {
        return 1;
      }
    }
    else {
      if (parser[3] == 0) {
        return 1;
      }
      cursor = parser[3] + -1;
      parser[3] = cursor;
    }
    *outChar = *(byte *)(*parser + cursor);
    if (forward) {
      parser[3] = parser[3] + 1;
    }
    charValue = (uint)*outChar;
    if (charValue == 10) {
      if (forward) {
        cursor = parser[4] + 1;
      }
      else {
        cursor = parser[4] + -1;
      }
      parser[4] = cursor;
      charValue = (uint)*outChar;
    }
    if ((charValue - 9 < 2) || ((char)charValue == ' ')) {
      if (parser[3] == parser[1]) {
        *outChar = 0x20;
        goto emitPendingWhitespace;
      }
      pendingWhitespace = true;
    }
    else {
emitPendingWhitespace:
      if (pendingWhitespace) {
        *outChar = 0x20;
        if (forward) {
          cursor = parser[3] + -1;
        }
        else {
          cursor = parser[3] + 1;
        }
        parser[3] = cursor;
      }
      charProduced = true;
    }
    if (charProduced) {
      return 0;
    }
  } while( true );
}

/* _LFSParserRewind @ 0xcf5ec (92 bytes) */
int _LFSParserRewind(parser, stepCount)
  undefined4 parser;
  int stepCount;
{
  int stepResult;
  undefined1 discardedChar [20];
  
  stepResult = 0;
  if (stepCount != 0) {
    do {
      stepCount = stepCount + -1;
      stepResult = ((int (*)())_LFSParserGetCharacter)(parser,discardedChar,1);
      if (stepCount == 0) {
        return stepResult;
      }
    } while (stepResult == 0);
  }
  return stepResult;
}

/* _LFSParserGetPart @ 0xcf648 (188 bytes) */
int _LFSParserGetPart(parser, tokenBuffer)
  int parser;
  int tokenBuffer;
{
  int getCharacterStatus;
  uint partLength;
  char currentChar [16];
  undefined4 savedCursorWord0;
  undefined4 savedCursorWord1;
  
  savedCursorWord0 = *(undefined4 *)(parser + 0xc);
  savedCursorWord1 = *(undefined4 *)(parser + 0x10);
  *(undefined4 *)(parser + 0x45c) = savedCursorWord0;
  *(undefined4 *)(parser + 0x460) = savedCursorWord1;
  currentChar[0] = '\0';
  ((void (*)())_LFSParserEatWhiteSpace)(parser);
  partLength = 0;
  do {
    getCharacterStatus = ((int (*)())_LFSParserGetCharacter)(parser,currentChar,0);
    if (getCharacterStatus != 0) break;
    if (currentChar[0] == ' ') {
      ((int (*)())_LFSParserRewind)(parser,1);
      break;
    }
    *(char *)(tokenBuffer + partLength) = currentChar[0];
    partLength = partLength + 1;
  } while (partLength < 0xff);
  *(undefined1 *)(tokenBuffer + partLength) = 0;
  if ((partLength == 0) || (partLength == 0xff)) {
    partLength = 0;
  }
  return partLength;
}

/* _LFSParserGetScalars @ 0xcf704 (400 bytes) */
int _LFSParserGetScalars(parser, outScalars, scalarCount)
  int parser;
  float *outScalars;
  int *scalarCount;
{
  undefined4 status;
  int partLength;
  int parsedCount;
  double scalarValue;
  char numberText [256];
  char separatorToken [256];
  undefined1 fractionToken [256];
  undefined4 savedParserWord0c;
  undefined4 savedParserWord10;
  char *strtodEnd [7];
  
  status = 0;
  if (*scalarCount != 0) {
    savedParserWord0c = *(undefined4 *)(parser + 0xc);
    savedParserWord10 = *(undefined4 *)(parser + 0x10);
    parsedCount = 0;
    do {
      partLength = ((int (*)())_LFSParserGetPart)(parser,numberText);
      if (partLength == 0) {
        return 8;
      }
      savedParserWord0c = *(undefined4 *)(parser + 0xc);
      savedParserWord10 = *(undefined4 *)(parser + 0x10);
      partLength = ((int (*)())_LFSParserGetPart)(parser,separatorToken);
      if (partLength == 0) {
        return 8;
      }
      if (separatorToken[0] == '.') {
        partLength = ((int (*)())_LFSParserGetPart)(parser,fractionToken);
        if (partLength == 0) {
          return 8;
        }
        _strcat(numberText,separatorToken);
        _strcat(numberText,fractionToken);
      }
      else {
        *(undefined4 *)(parser + 0x10) = savedParserWord10;
        *(undefined4 *)(parser + 0xc) = savedParserWord0c;
      }
      scalarValue = (double)((double (*)())_gle_strtod)(numberText,strtodEnd);
      *outScalars = (float)scalarValue;
      if (strtodEnd[0] == numberText) {
        status = 9;
        goto restoreParserPosition;
      }
      parsedCount = parsedCount + 1;
      outScalars = outScalars + 1;
      status = 0;
      if (parsedCount == *scalarCount) goto storeScalarCount;
      savedParserWord0c = *(undefined4 *)(parser + 0xc);
      savedParserWord10 = *(undefined4 *)(parser + 0x10);
      partLength = ((int (*)())_LFSParserGetPart)(parser,numberText);
      if (partLength == 0) {
        return 8;
      }
    } while (numberText[0] == ',');
    status = 10;
restoreParserPosition:
    *(undefined4 *)(parser + 0x10) = savedParserWord10;
    *(undefined4 *)(parser + 0xc) = savedParserWord0c;
storeScalarCount:
    *scalarCount = parsedCount;
  }
  return status;
}

/* _LFSParserParseArray @ 0xcf894 (188 bytes) */
int _LFSParserParseArray(parser, outValue)
  undefined4 parser;
  undefined4 *outValue;
{
  int partLength;
  int status;
  char tokenBuffer [256];
  undefined4 scalars [4];
  int scalarCount [5];
  
  scalarCount[0] = 1;
  partLength = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
  status = 8;
  if ((((partLength != 0) && (status = 0x10, tokenBuffer[0] == '[')) &&
      (status = ((int (*)())_LFSParserGetScalars)(parser,scalars,scalarCount), status == 0)) &&
     (status = 0x10, scalarCount[0] == 1)) {
    *outValue = scalars[0];
    partLength = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
    status = 8;
    if (partLength != 0) {
      status = (uint)(tokenBuffer[0] != ']') * 0x10;
    }
  }
  return status;
}

/* _LFSParserParseRegister @ 0xcf950 (356 bytes) */
int _LFSParserParseRegister(parser, registerKind, registerIndex)
  undefined4 parser;
  undefined4 *registerKind;
  uint *registerIndex;
{
  bool registerNumberTooLarge;
  undefined4 registerKindThenRangeErrorCode;
  uint registerNumber;
  int getPartResultThenMemcmpResult;
  char tokenBuffer;
  undefined1 tokenAfterPrefix [259];
  
  getPartResultThenMemcmpResult = ((int (*)())_LFSParserGetPart)(parser,&tokenBuffer);
  if (getPartResultThenMemcmpResult == 0) {
    return 8;
  }
  getPartResultThenMemcmpResult = _memcmp(&tokenBuffer,"color0",7);
  if (getPartResultThenMemcmpResult == 0) {
    *registerKind = 4;
    *registerIndex = 0;
    return 0;
  }
  getPartResultThenMemcmpResult = _memcmp(&tokenBuffer,"color1",7);
  registerKindThenRangeErrorCode = 4;
  if (getPartResultThenMemcmpResult == 0) {
setRegisterKindAndIndexOne:
    *registerKind = registerKindThenRangeErrorCode;
    registerNumber = 1;
storeRegisterIndex:
    *registerIndex = registerNumber;
  }
  else {
    if (tokenBuffer == 'c') {
      *registerKind = 2;
      registerNumber = _atoi(tokenAfterPrefix);
      registerNumberTooLarge = 8 < registerNumber;
      *registerIndex = registerNumber;
      registerKindThenRangeErrorCode = 5;
    }
    else {
      if (tokenBuffer < 'd') {
        if (tokenBuffer != '0') {
          if (tokenBuffer != '1') {
            return 5;
          }
          registerKindThenRangeErrorCode = 3;
          goto setRegisterKindAndIndexOne;
        }
        registerNumber = 0;
        *registerKind = 3;
        goto storeRegisterIndex;
      }
      if (tokenBuffer == 'r') {
        *registerKind = 1;
        registerNumber = _atoi(tokenAfterPrefix);
        registerNumberTooLarge = 6 < registerNumber;
        *registerIndex = registerNumber;
        registerKindThenRangeErrorCode = 0x1d;
      }
      else {
        if (tokenBuffer != 't') {
          return 5;
        }
        *registerKind = 5;
        registerNumber = _atoi(tokenAfterPrefix);
        registerNumberTooLarge = 6 < registerNumber;
        *registerIndex = registerNumber;
        registerKindThenRangeErrorCode = 0x1e;
      }
    }
    if (registerNumberTooLarge) {
      return registerKindThenRangeErrorCode;
    }
  }
  return 0;
}

/* _LFSParserParseDestinationMask @ 0xcfab4 (244 bytes) */
int _LFSParserParseDestinationMask(parser, destination)
  undefined4 parser;
  int destination;
{
  char maskChar;
  uint maskBits;
  uint charIndex;
  uint partLength;
  int status;
  char tokenBuffer [264];
  
  partLength = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
  status = 8;
  if (partLength != 0) {
    *(undefined4 *)(destination + 8) = 0;
    charIndex = 0;
    status = 0;
    if (partLength != 0) {
      do {
        maskChar = tokenBuffer[charIndex];
        if (maskChar == 'b') {
          if ((*(uint *)(destination + 8) & 0x40000) == 0) {
            maskBits = *(uint *)(destination + 8) | 0x40000;
            goto storeDestinationMask;
          }
errorDuplicateMaskComponent:
          status = 6;
        }
        else {
          if (maskChar < 'c') {
            if ((maskChar == 'a') && ((*(uint *)(destination + 8) & 0x80000) == 0)) {
              maskBits = *(uint *)(destination + 8) | 0x80000;
              goto storeDestinationMask;
            }
            goto errorDuplicateMaskComponent;
          }
          if (maskChar != 'g') {
            if ((maskChar == 'r') && ((*(uint *)(destination + 8) & 0x10000) == 0)) {
              maskBits = *(uint *)(destination + 8) | 0x10000;
              goto storeDestinationMask;
            }
            goto errorDuplicateMaskComponent;
          }
          if ((*(uint *)(destination + 8) & 0x20000) != 0) goto errorDuplicateMaskComponent;
          maskBits = *(uint *)(destination + 8) | 0x20000;
storeDestinationMask:
          *(uint *)(destination + 8) = maskBits;
        }
        charIndex = charIndex + 1;
      } while ((charIndex < partLength) && (status == 0));
    }
  }
  return status;
}

/* _LFSParserParseDestinationModifiers @ 0xcfba8 (460 bytes) */
int _LFSParserParseDestinationModifiers(parser, destination)
  int parser;
  int destination;
{
  uint modifierBits;
  int partOrCompareResult;
  undefined4 status;
  char tokenBuffer [256];
  undefined4 savedCursor;
  undefined4 savedLine;
  
  partOrCompareResult = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
  status = 8;
  if (partOrCompareResult != 0) {
    partOrCompareResult = _memcmp(tokenBuffer,"2x",3);
    modifierBits = 0x1000;
    if (partOrCompareResult != 0) {
      partOrCompareResult = _memcmp(tokenBuffer,"4x",3);
      modifierBits = 0x2000;
      if (partOrCompareResult != 0) {
        partOrCompareResult = _memcmp(tokenBuffer,"8x",3);
        modifierBits = 0x3000;
        if (partOrCompareResult != 0) {
          partOrCompareResult = _memcmp(tokenBuffer,"half",5);
          modifierBits = 0x4000;
          if (partOrCompareResult != 0) {
            partOrCompareResult = _memcmp(tokenBuffer,"quarter",8);
            modifierBits = 0x5000;
            if (partOrCompareResult != 0) {
              partOrCompareResult = _memcmp(tokenBuffer,"eighth",7);
              modifierBits = 0x6000;
              if (partOrCompareResult != 0) {
                partOrCompareResult = _memcmp(tokenBuffer,"sat",4);
                if (partOrCompareResult != 0) {
                  return 7;
                }
                modifierBits = *(uint *)(destination + 0xc) | 0x8000;
              }
            }
          }
        }
      }
    }
    *(uint *)(destination + 0xc) = modifierBits;
    savedCursor = *(undefined4 *)(parser + 0xc);
    savedLine = *(undefined4 *)(parser + 0x10);
    partOrCompareResult = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
    status = 8;
    if (partOrCompareResult != 0) {
      if (tokenBuffer[0] == '.') {
        partOrCompareResult = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
        status = 8;
        if (partOrCompareResult != 0) {
          partOrCompareResult = _memcmp(tokenBuffer,"sat",4);
          status = 7;
          if (partOrCompareResult == 0) {
            status = 0;
            *(uint *)(destination + 0xc) = *(uint *)(destination + 0xc) | 0x8000;
          }
        }
      }
      else {
        status = 0;
        *(undefined4 *)(parser + 0x10) = savedLine;
        *(undefined4 *)(parser + 0xc) = savedCursor;
      }
    }
  }
  return status;
}

/* _LFSParserParseDestination @ 0xcfd74 (308 bytes) */
int _LFSParserParseDestination(parser, destination)
  int parser;
  int *destination;
{
  int status;
  char tokenBuffer [256];
  undefined4 savedCursor;
  undefined4 savedLine;
  int registerKind;
  int registerIndex [4];
  
  status = ((int (*)())_LFSParserParseRegister)(parser,&registerKind,registerIndex);
  if (status != 0) {
    return status;
  }
  destination[2] = 0xf0000;
  destination[1] = registerIndex[0];
  *destination = registerKind;
  if (registerKind != 1) {
    return 5;
  }
  savedCursor = *(undefined4 *)(parser + 0xc);
  savedLine = *(undefined4 *)(parser + 0x10);
  status = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
  if (status == 0) {
    return 8;
  }
  if (tokenBuffer[0] == '.') {
    savedCursor = *(undefined4 *)(parser + 0xc);
    savedLine = *(undefined4 *)(parser + 0x10);
    status = ((int (*)())_LFSParserParseDestinationMask)(parser,destination);
    if (status == 0) {
      savedCursor = *(undefined4 *)(parser + 0xc);
      savedLine = *(undefined4 *)(parser + 0x10);
      status = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
      if (status == 0) {
        return 8;
      }
      if (tokenBuffer[0] != '.') goto restoreParserPositionNoMask;
    }
    else {
      *(undefined4 *)(parser + 0x10) = savedLine;
      *(undefined4 *)(parser + 0xc) = savedCursor;
    }
    status = ((int (*)())_LFSParserParseDestinationModifiers)(parser,destination);
    if (status != 0) {
      return status;
    }
  }
  else {
restoreParserPositionNoMask:
    *(undefined4 *)(parser + 0x10) = savedLine;
    *(undefined4 *)(parser + 0xc) = savedCursor;
  }
  return 0;
}

/* _LFSParserParseSourceModifier @ 0xcfea8 (336 bytes) */
int _LFSParserParseSourceModifier(parser, sourceVar)
  int parser;
  int sourceVar;
{
  uint modifierFlags;
  int getPartThenMemcmpResult;
  uint modifierCount;
  char tokenBuffer [256];
  undefined4 savedCursorWord0;
  undefined4 savedCursorWord1;
  
  modifierCount = 0;
  do {
    getPartThenMemcmpResult = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
    if (getPartThenMemcmpResult == 0) {
      return 8;
    }
    getPartThenMemcmpResult = _memcmp(tokenBuffer,"neg",4);
    if (getPartThenMemcmpResult == 0) {
      modifierFlags = *(uint *)(sourceVar + 0xc) | 0x100;
    }
    else {
      getPartThenMemcmpResult = _memcmp(tokenBuffer,"2x",3);
      if (getPartThenMemcmpResult == 0) {
        modifierFlags = *(uint *)(sourceVar + 0xc) | 0x200;
      }
      else {
        getPartThenMemcmpResult = _memcmp(tokenBuffer,"bias",5);
        if (getPartThenMemcmpResult == 0) {
          modifierFlags = *(uint *)(sourceVar + 0xc) | 0x400;
        }
        else {
          getPartThenMemcmpResult = _memcmp(tokenBuffer,"comp",5);
          if (getPartThenMemcmpResult != 0) {
            return 0xb;
          }
          modifierFlags = *(uint *)(sourceVar + 0xc) | 0x800;
        }
      }
    }
    *(uint *)(sourceVar + 0xc) = modifierFlags;
    savedCursorWord0 = *(undefined4 *)(parser + 0xc);
    savedCursorWord1 = *(undefined4 *)(parser + 0x10);
    getPartThenMemcmpResult = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
    if (getPartThenMemcmpResult == 0) {
      return 8;
    }
    if (tokenBuffer[0] != '.') {
      *(undefined4 *)(parser + 0x10) = savedCursorWord1;
      *(undefined4 *)(parser + 0xc) = savedCursorWord0;
      return 0;
    }
    modifierCount = modifierCount + 1;
  } while (modifierCount < 4);
  return 0;
}

/* _LFSParserParseSourceVar @ 0xcfff8 (540 bytes) */
int _LFSParserParseSourceVar(parser, sourceVar)
  int parser;
  int *sourceVar;
{
  int statusOrSwizzle;
  int bindingOrCompareResult;
  char tokenBuffer [256];
  undefined4 savedCursor;
  undefined4 savedLine;
  int registerKind;
  int registerIndex [4];
  
  statusOrSwizzle = ((int (*)())_LFSParserParseRegister)(parser,&registerKind,registerIndex);
  if (statusOrSwizzle != 0) {
    return statusOrSwizzle;
  }
  *sourceVar = registerKind;
  sourceVar[1] = registerIndex[0];
  if (registerKind == 2) {
    statusOrSwizzle = *(int *)**(undefined4 **)(parser + 0x14);
    while( true ) {
      if (statusOrSwizzle == 0) {
        return 0x12;
      }
      if (*(int *)(statusOrSwizzle + 8) == registerIndex[0]) break;
      statusOrSwizzle = *(int *)(statusOrSwizzle + 0x4c);
    }
  }
  savedCursor = *(undefined4 *)(parser + 0xc);
  savedLine = *(undefined4 *)(parser + 0x10);
  statusOrSwizzle = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
  if (statusOrSwizzle == 0) {
    return 8;
  }
  if (tokenBuffer[0] != '.') goto restoreParserPositionNoSwizzle;
  savedCursor = *(undefined4 *)(parser + 0xc);
  savedLine = *(undefined4 *)(parser + 0x10);
  statusOrSwizzle = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
  if (statusOrSwizzle == 0) {
    return 8;
  }
  bindingOrCompareResult = _memcmp(tokenBuffer,"r",2);
  statusOrSwizzle = 0x1000;
  if (bindingOrCompareResult == 0) {
storeSourceSwizzle:
    sourceVar[2] = statusOrSwizzle;
  }
  else {
    bindingOrCompareResult = _memcmp(tokenBuffer,"g",2);
    statusOrSwizzle = 0x2000;
    if (bindingOrCompareResult == 0) goto storeSourceSwizzle;
    bindingOrCompareResult = _memcmp(tokenBuffer,"b",2);
    statusOrSwizzle = 0x3000;
    if (bindingOrCompareResult == 0) goto storeSourceSwizzle;
    statusOrSwizzle = _memcmp(tokenBuffer,"a",2);
    if (statusOrSwizzle == 0) {
      statusOrSwizzle = 0x4000;
      goto storeSourceSwizzle;
    }
    *(undefined4 *)(parser + 0x10) = savedLine;
    *(undefined4 *)(parser + 0xc) = savedCursor;
    statusOrSwizzle = ((int (*)())_LFSParserParseSourceModifier)(parser,sourceVar);
    if (statusOrSwizzle != 0) {
      return statusOrSwizzle;
    }
  }
  if (sourceVar[2] == 0) {
    return 0;
  }
  savedCursor = *(undefined4 *)(parser + 0xc);
  savedLine = *(undefined4 *)(parser + 0x10);
  statusOrSwizzle = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
  if (statusOrSwizzle == 0) {
    return 8;
  }
  if (tokenBuffer[0] == '.') {
    statusOrSwizzle = ((int (*)())_LFSParserParseSourceModifier)(parser,sourceVar);
    if (statusOrSwizzle == 0) {
      return 0;
    }
    return statusOrSwizzle;
  }
restoreParserPositionNoSwizzle:
  *(undefined4 *)(parser + 0x10) = savedLine;
  *(undefined4 *)(parser + 0xc) = savedCursor;
  return 0;
}

/* _LFSParserParseOperation @ 0xd0214 (1192 bytes) */
int _LFSParserParseOperation(parser)
  int parser;
{
  bool alphaPairsWithRgb;
  int swizzle;
  int statusOrCompareOrPart;
  uint sourceCount;
  uint passIndex;
  uint constantRegCount;
  uint pendingMask;
  uint sourceIndex;
  int *sourceCursor;
  char tokenBuffer [256];
  /* One stock frame object at r1+0x140 (0x70 bytes): the stock memsets its first 0x44 bytes
     (opcode, destination, destWriteMask, sources[0..8]); constantUseCount is the zeroed
     words at r1+0x190; word at r1+0x18c is padding. */
  struct {
    uint opcodeWord;
    undefined1 destinationBytes [8];
    uint destWriteMaskWord;
    int sourcesArr [15];
    int stockPad18cWord;
    int constantUseCountArr [8];
  } op;
  
  constantRegCount = 0;
  _memset(&op.opcodeWord,0,0x44);
  op.constantUseCountArr[0] = 0;
  op.constantUseCountArr[1] = 0;
  sourceCount = 0;
  op.constantUseCountArr[2] = 0;
  op.constantUseCountArr[3] = 0;
  op.constantUseCountArr[4] = 0;
  op.constantUseCountArr[5] = 0;
  op.constantUseCountArr[6] = 0;
  op.constantUseCountArr[7] = 0;
  statusOrCompareOrPart = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
  if (statusOrCompareOrPart == 0) {
    return 8;
  }
  statusOrCompareOrPart = _memcmp(tokenBuffer,"MOV",4);
  if (statusOrCompareOrPart == 0) {
    op.opcodeWord = 0;
  }
  else {
    statusOrCompareOrPart = _memcmp(tokenBuffer,"ADD",4);
    op.opcodeWord = 0x100;
    if (statusOrCompareOrPart != 0) {
      statusOrCompareOrPart = _memcmp(tokenBuffer,"MUL",4);
      op.opcodeWord = 0x200;
      if (statusOrCompareOrPart != 0) {
        statusOrCompareOrPart = _memcmp(tokenBuffer,"SUB",4);
        op.opcodeWord = 0x300;
        if (statusOrCompareOrPart != 0) {
          statusOrCompareOrPart = _memcmp(tokenBuffer,"DOT3",5);
          op.opcodeWord = 0x400;
          if (statusOrCompareOrPart != 0) {
            statusOrCompareOrPart = _memcmp(tokenBuffer,"DOT4",5);
            op.opcodeWord = 0x500;
            if (statusOrCompareOrPart != 0) {
              statusOrCompareOrPart = _memcmp(tokenBuffer,"MAD",4);
              op.opcodeWord = 0x600;
              if (statusOrCompareOrPart != 0) {
                statusOrCompareOrPart = _memcmp(tokenBuffer,"LERP",5);
                op.opcodeWord = 0x700;
                if (statusOrCompareOrPart != 0) {
                  statusOrCompareOrPart = _memcmp(tokenBuffer,"CND",4);
                  op.opcodeWord = 0x800;
                  if (statusOrCompareOrPart != 0) {
                    statusOrCompareOrPart = _memcmp(tokenBuffer,"CND0",5);
                    op.opcodeWord = 0x900;
                    if (statusOrCompareOrPart != 0) {
                      statusOrCompareOrPart = _memcmp(tokenBuffer,"DOT2ADD",8);
                      if (statusOrCompareOrPart != 0) {
                        return 3;
                      }
                      op.opcodeWord = 0xa00;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  if (op.opcodeWord == 0) {
    sourceCount = 1;
  }
  else if (op.opcodeWord < 0x501) {
    sourceCount = 2;
  }
  else if (op.opcodeWord < 0xa01) {
    sourceCount = 3;
  }
  statusOrCompareOrPart = ((int (*)())_LFSParserParseDestination)(parser,op.destinationBytes);
  if (statusOrCompareOrPart != 0) {
    return statusOrCompareOrPart;
  }
  sourceIndex = 0;
  if (sourceCount != 0) {
    sourceCursor = op.sourcesArr;
    do {
      statusOrCompareOrPart = ((int (*)())_LFSParserGetPart)(parser,tokenBuffer);
      if (statusOrCompareOrPart == 0) {
        return 8;
      }
      if (tokenBuffer[0] != ',') {
        return 10;
      }
      statusOrCompareOrPart = ((int (*)())_LFSParserParseSourceVar)(parser,sourceCursor);
      if (op.sourcesArr[sourceIndex * 4] == 2) {
        if (op.constantUseCountArr[op.sourcesArr[sourceIndex * 4 + 1]] == 0) {
          constantRegCount = constantRegCount + 1;
        }
        op.constantUseCountArr[op.sourcesArr[sourceIndex * 4 + 1]] = op.constantUseCountArr[op.sourcesArr[sourceIndex * 4 + 1]] + 1;
      }
      if ((*(char *)(parser + 0x19) != '\x03') && (op.sourcesArr[sourceIndex * 4] == 4)) {
        return 0x14;
      }
      if ((op.sourcesArr[sourceIndex * 4] == 4) && (op.sourcesArr[sourceIndex * 4 + 1] == 1)) {
        if ((op.destWriteMaskWord & 0x80000) == 0) {
          if (op.sourcesArr[sourceIndex * 4 + 2] == 0x4000) {
            return 0x1c;
          }
        }
        else {
          swizzle = op.sourcesArr[sourceIndex * 4 + 2];
          if (((swizzle != 0x1000) && (swizzle != 0x2000)) && (swizzle != 0x3000)) {
            return 0x1c;
          }
        }
      }
      if (statusOrCompareOrPart != 0) {
        return statusOrCompareOrPart;
      }
      sourceIndex = sourceIndex + 1;
      sourceCursor = sourceCursor + 4;
    } while (sourceIndex < sourceCount);
    if (2 < constantRegCount) {
      return 0x13;
    }
  }
  passIndex = (uint)*(byte *)(parser + 0x19);
  alphaPairsWithRgb = false;
  pendingMask = *(uint *)(passIndex * 0x10 + parser + 0x1c);
  if (pendingMask != 0) {
    if (((((pendingMask & 0x10000) != 0) || ((pendingMask & 0x20000) != 0)) || ((pendingMask & 0x40000) != 0)) &&
       (((*(uint *)(passIndex * 0x10 + parser + 0x1c) & 0x80000) == 0 && (op.destWriteMaskWord == 0x80000)))) {
      alphaPairsWithRgb = true;
    }
    statusOrCompareOrPart = passIndex * 0x10 + parser;
    *(int *)(statusOrCompareOrPart + 0x20) = *(int *)(statusOrCompareOrPart + 0x20) + 1;
    *(undefined4 *)((uint)*(byte *)(parser + 0x19) * 0x10 + parser + 0x1c) = 0;
    passIndex = (uint)*(byte *)(parser + 0x19);
    if (alphaPairsWithRgb) goto checkOperationPassLimit;
  }
  if (((op.destWriteMaskWord & 0x70000) == 0) || ((op.destWriteMaskWord & 0x80000) != 0)) {
    statusOrCompareOrPart = passIndex * 0x10 + parser;
    *(int *)(statusOrCompareOrPart + 0x20) = *(int *)(statusOrCompareOrPart + 0x20) + 1;
  }
  else {
    statusOrCompareOrPart = passIndex * 0x10 + parser;
    if (7 < *(uint *)(statusOrCompareOrPart + 0x20)) {
      return 0x16;
    }
    *(uint *)(statusOrCompareOrPart + 0x1c) = op.destWriteMaskWord;
  }
  passIndex = (uint)*(byte *)(parser + 0x19);
checkOperationPassLimit:
  statusOrCompareOrPart = 0x16;
  if (*(uint *)(passIndex * 0x10 + parser + 0x20) < 9) {
    if (passIndex == 2) {
      _LFSStreamAddPreliminaryPassOperation(*(undefined4 *)(parser + 0x14),&op.opcodeWord);
    }
    else {
      if (passIndex != 3) {
        return 0xc;
      }
      _LFSStreamAddOutputPassOperation(*(undefined4 *)(parser + 0x14),&op.opcodeWord);
    }
    statusOrCompareOrPart = 0;
  }
  return statusOrCompareOrPart;
}

/* _LFSParserParseRegisterInit @ 0xd06bc (940 bytes) */
int _LFSParserParseRegisterInit(parser)
  int parser;
{
  char passKind;
  int getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode;
  int parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat;
  uint listIndex;
  int *registerListHead;
  /* the stock frame of this function as ONE object (#323): layout = the stock frame slots at their stock offsets (struct offset = stock distance below the caller r1 + 320), size and alignment as the link step's ghidra_frame array; slots are accessed as (*(T *)((char *)&fr + K)) exactly as rewrites.mirror_frame writes them */
  struct {
    char tokenBufferSlot [256];   /* -0x140 */
    undefined4 initOperationSlot;   /* -0x40 */
    int sourceRegisterKindSlot;   /* -0x3c */
    int sourceRegisterIndexSlot;   /* -0x38 */
    int destRegisterIndexSlot;   /* -0x34 */
    int coordFormatSlot;   /* -0x30 */
    undefined1 pad_114 [12];
    int destRegisterKindSlot [5];   /* -0x20 */
    undefined1 tail_pad [68];
  } fr __attribute__((aligned(8)));
  
  registerListHead = (int *)0x0;
  (*((unsigned int *)((char *)&fr + 256))) = 0;
  (*((int *)((char *)&fr + 260))) = 0;
  (*((int *)((char *)&fr + 264))) = 0;
  (*((int *)((char *)&fr + 268))) = 0;
  (*((int *)((char *)&fr + 272))) = 0;
  getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
  parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 8;
  if (getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode != 0) {
    getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = _memcmp(((char *)((char *)&fr + 0)),"PassTexCoord",0xd);
    if (getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode == 0) {
      (*((unsigned int *)((char *)&fr + 256))) = 0;
    }
    else {
      getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = _memcmp(((char *)((char *)&fr + 0)),"SampleMap",10);
      if (getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode != 0) {
        return 3;
      }
      (*((unsigned int *)((char *)&fr + 256))) = 0x10;
    }
    parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = ((int (*)())_LFSParserParseRegister)(parser,((int *)((char *)&fr + 288)),((int *)((char *)&fr + 268)));
    if ((parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat == 0) && (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 5, ((int *)((char *)&fr + 288))[0] == 1)) {
      parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 0x17;
      getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = (uint)*(byte *)(parser + 0x19) * 0x10 + parser + (*((int *)((char *)&fr + 268)));
      if (*(char *)(getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode + 0x24) == '\0') {
        *(undefined1 *)(getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode + 0x24) = 1;
        getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
        parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 8;
        if (((((getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode != 0) && (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 10, ((char *)((char *)&fr + 0))[0] == ',')) &&
             (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = ((int (*)())_LFSParserParseRegister)(parser,((int *)((char *)&fr + 260)),((int *)((char *)&fr + 264))), parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat == 0)) &&
            (((*((int *)((char *)&fr + 260))) == 1 || (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 5, (*((int *)((char *)&fr + 260))) == 5)))) &&
           ((*(char *)(parser + 0x19) != '\x02' || (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 0x18, (*((int *)((char *)&fr + 260))) != 1)))) {
          getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
          parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 8;
          if ((getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode != 0) && (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 0xe, ((char *)((char *)&fr + 0))[0] == '.')) {
            getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
            parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 8;
            if (getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode != 0) {
              getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = _memcmp(((char *)((char *)&fr + 0)),"str",4);
              if (getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode == 0) {
                getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = 0;
              }
              else {
                parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = _memcmp(((char *)((char *)&fr + 0)),"stq",4);
                getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = 0x100;
                if (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat != 0) {
                  parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = _memcmp(((char *)((char *)&fr + 0)),"str_dr",7);
                  getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = 0x200;
                  if (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat != 0) {
                    getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = _memcmp(((char *)((char *)&fr + 0)),"stq_dq",7);
                    if (getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode != 0) {
                      return 0xe;
                    }
                    getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = 0x300;
                  }
                }
              }
              (*((int *)((char *)&fr + 272))) = getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode;
              if ((*((int *)((char *)&fr + 260))) == 5) {
                listIndex = 0;
                do {
                  if (listIndex == 0) {
                    registerListHead = *(int **)(*(int *)(parser + 0x14) + 4);
                  }
                  else if (listIndex == 1) {
                    registerListHead = *(int **)(*(int *)(parser + 0x14) + 0xc);
                  }
                  for (getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = *registerListHead; getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode != 0; getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode = *(int *)(getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode + 0x4c)) {
                    if ((*(int *)(getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode + 8) == 5) && (*(int *)(getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode + 0xc) == (*((int *)((char *)&fr + 264))))) {
                      if ((*((int *)((char *)&fr + 272))) == 0) {
                        parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = *(int *)(getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode + 0x14);
                        if ((parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat != 0x200) && (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat != 0)) {
                          return 0x19;
                        }
                      }
                      else {
                        parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = *(int *)(getPartResultThenMemcmpResultThenRegisterInitFlagAddrThenCoordFormatCodeThenRegisterNode + 0x14);
                      }
                      if ((((*((int *)((char *)&fr + 272))) == 0x100) && (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat != 0x300)) && (parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat != 0x100)) {
                        return 0x19;
                      }
                      if (((parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat == 0) && ((*((int *)((char *)&fr + 272))) != 0x200)) && ((*((int *)((char *)&fr + 272))) != 0)) {
                        return 0x19;
                      }
                      if (((parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat == 0x100) && ((*((int *)((char *)&fr + 272))) != 0x300)) && ((*((int *)((char *)&fr + 272))) != 0x100)) {
                        return 0x19;
                      }
                    }
                  }
                  listIndex = listIndex + 1;
                } while (listIndex < 2);
              }
              passKind = *(char *)(parser + 0x19);
              if (((passKind == '\x03') && ((*((int *)((char *)&fr + 260))) == 1)) &&
                 (((*((int *)((char *)&fr + 272))) == 0x100 || ((*((int *)((char *)&fr + 272))) == 0x300)))) {
                parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 0x1a;
              }
              else {
                if (passKind == '\x02') {
                  _LFSStreamAddPreliminaryPassRegisterInit
                            (*(undefined4 *)(parser + 0x14),((unsigned int *)((char *)&fr + 256)));
                }
                else {
                  if (passKind != '\x03') {
                    return 0xc;
                  }
                  _LFSStreamAddOutputPassRegisterInit(*(undefined4 *)(parser + 0x14),((unsigned int *)((char *)&fr + 256)));
                }
                parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat = 0;
              }
            }
          }
        }
      }
    }
  }
  return parseStatusThenStqCompareResultThenStrDrCompareResultThenExistingCoordFormat;
}

/* _LFSParserParseConstantBinding @ 0xd0a68 (748 bytes) */
int _LFSParserParseConstantBinding(parser)
  int parser;
{
  int status;
  int partLength;
  int compareResult;
  int bindingNode;
  int tokenLength;
  /* the stock frame of this function as ONE object (#323): layout = the stock frame slots at their stock offsets (struct offset = stock distance below the caller r1 + 352), size and alignment as the link step's ghidra_frame array; slots are accessed as (*(T *)((char *)&fr + K)) exactly as rewrites.mirror_frame writes them */
  struct {
    char tokenBufferSlot [256];   /* -0x160 */
    int bindingKindSlot;   /* -0x60 */
    int registerIndexSlot;   /* -0x5c */
    uint envIndexSlot;   /* -0x58 */
    undefined4 constantIndexSlot;   /* -0x54 */
    uint localIndexSlot;   /* -0x50 */
    undefined1 pad_114 [12];
    float literalValueSlot [4];   /* -0x40 */
    longlong floatToIntTempSlot;   /* -0x30 */
    longlong floatToIntTemp2Slot;   /* -0x28 */
    int registerInfoSlot [5];   /* -0x20 */
    undefined1 tail_pad [68];
  } fr __attribute__((aligned(8)));
  
  (*((int *)((char *)&fr + 256))) = 0;
  (*((unsigned int *)((char *)&fr + 272))) = 0;
  (*((int *)((char *)&fr + 260))) = 0;
  (*((unsigned int *)((char *)&fr + 264))) = 0;
  (*((unsigned int *)((char *)&fr + 268))) = 0;
  status = ((int (*)())_LFSParserParseRegister)(parser,((int *)((char *)&fr + 320)),((int *)((char *)&fr + 260)));
  if ((status == 0) && (status = 5, ((int *)((char *)&fr + 320))[0] == 2)) {
    for (bindingNode = *(int *)**(undefined4 **)(parser + 0x14); bindingNode != 0;
        bindingNode = *(int *)(bindingNode + 0x4c)) {
      if (*(int *)(bindingNode + 8) == (*((int *)((char *)&fr + 260)))) {
        return 0x11;
      }
    }
    tokenLength = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
    status = 8;
    if ((tokenLength != 0) && (status = 0xf, ((char *)((char *)&fr + 0))[0] == '=')) {
      tokenLength = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
      status = 8;
      if (tokenLength != 0) {
        compareResult = _memcmp(((char *)((char *)&fr + 0)),"program",8);
        if (compareResult == 0) {
          partLength = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
          if (partLength == 0) {
            return 8;
          }
          if (((char *)((char *)&fr + 0))[0] != '.') {
            return 0xf;
          }
          partLength = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
          if (partLength == 0) {
            return 8;
          }
          compareResult = _memcmp(((char *)((char *)&fr + 0)),"env",4);
          if (compareResult == 0) {
            (*((int *)((char *)&fr + 256))) = compareResult;
            status = ((int (*)())_LFSParserParseArray)(parser,((float *)((char *)&fr + 288)));
            if (status != 0) {
              return status;
            }
            if (DOUBLE_00108d80 <= (double)((float *)((char *)&fr + 288))[0]) {
              (*((unsigned int *)((char *)&fr + 264))) = (uint)(int)((double)((float *)((char *)&fr + 288))[0] - DOUBLE_00108d80);
              (*((longlong *)((char *)&fr + 312))) = (longlong)(int)(*((unsigned int *)((char *)&fr + 264)));
              (*((unsigned int *)((char *)&fr + 264))) = (*((unsigned int *)((char *)&fr + 264))) ^ 0x80000000;
            }
            else {
              (*((unsigned int *)((char *)&fr + 264))) = (uint)(int)((float *)((char *)&fr + 288))[0];
              (*((longlong *)((char *)&fr + 304))) = (longlong)(int)(*((unsigned int *)((char *)&fr + 264)));
            }
          }
          else {
            compareResult = _memcmp(((char *)((char *)&fr + 0)),"local",6);
            if (compareResult != 0) {
              return 0xf;
            }
            (*((int *)((char *)&fr + 256))) = 2;
            status = ((int (*)())_LFSParserParseArray)(parser,((float *)((char *)&fr + 288)));
            if (status != 0) {
              return status;
            }
            if (DOUBLE_00108d80 <= (double)((float *)((char *)&fr + 288))[0]) {
              (*((unsigned int *)((char *)&fr + 272))) = (uint)(int)((double)((float *)((char *)&fr + 288))[0] - DOUBLE_00108d80);
              (*((longlong *)((char *)&fr + 304))) = (longlong)(int)(*((unsigned int *)((char *)&fr + 272)));
              (*((unsigned int *)((char *)&fr + 272))) = (*((unsigned int *)((char *)&fr + 272))) ^ 0x80000000;
            }
            else {
              (*((unsigned int *)((char *)&fr + 272))) = (uint)(int)((float *)((char *)&fr + 288))[0];
              (*((longlong *)((char *)&fr + 312))) = (longlong)(int)(*((unsigned int *)((char *)&fr + 272)));
            }
          }
        }
        else {
          compareResult = _memcmp(((char *)((char *)&fr + 0)),"{",2);
          if (compareResult != 0) {
            return 0xf;
          }
          (*((int *)((char *)&fr + 256))) = 1;
          ((int *)((char *)&fr + 320))[1] = 4;
          ((float *)((char *)&fr + 288))[0] = 0.0;
          ((float *)((char *)&fr + 288))[3] = 0.0;
          ((float *)((char *)&fr + 288))[2] = 0.0;
          ((float *)((char *)&fr + 288))[1] = 0.0;
          ((int (*)())_LFSParserGetScalars)(parser,((float *)((char *)&fr + 288)),((int *)((char *)&fr + 320)) + 1);
          partLength = ((int (*)())_LFSParserGetPart)(parser,((char *)((char *)&fr + 0)));
          if (partLength == 0) {
            return 8;
          }
          if (((char *)((char *)&fr + 0))[0] != '}') {
            return 0xf;
          }
          (*((unsigned int *)((char *)&fr + 268))) = *(undefined4 *)(*(int *)(*(int *)(parser + 0x14) + 0x14) + 8);
          _LFSStreamAddConstant(*(int *)(parser + 0x14),((float *)((char *)&fr + 288)));
        }
        _LFSStreamAddConstantBinding(*(undefined4 *)(parser + 0x14),((int *)((char *)&fr + 256)));
        status = 0;
      }
    }
  }
  return status;
}

/* _LFSParserParseInstruction @ 0xd0d54 (516 bytes) */
int _LFSParserParseInstruction(parser)
  int parser;
{
  int getPartResult;
  int parseResult;
  int memcmpResult;
  char partText [256];
  undefined4 savedPosition0;
  undefined4 savedPosition1;
  
  savedPosition0 = *(undefined4 *)(parser + 0xc);
  savedPosition1 = *(undefined4 *)(parser + 0x10);
  getPartResult = ((int (*)())_LFSParserGetPart)(parser,partText);
  if (getPartResult == 0) {
    return 1;
  }
  memcmpResult = _memcmp(partText,"StartConstants",0xf);
  if (memcmpResult == 0) {
    *(undefined1 *)(parser + 0x3a) = 1;
    *(undefined1 *)(parser + 0x19) = 1;
    goto readNextInstructionPart;
  }
  memcmpResult = _memcmp(partText,"EndConstants",0xd);
  if (memcmpResult != 0) {
    memcmpResult = _memcmp(partText,"StartPrelimPass",0x10);
    if (memcmpResult == 0) {
      *(undefined1 *)(parser + 0x19) = 2;
      *(undefined1 *)(parser + 0x4a) = 1;
      goto readNextInstructionPart;
    }
    memcmpResult = _memcmp(partText,"EndPass",8);
    if (memcmpResult != 0) {
      memcmpResult = _memcmp(partText,"StartOutputPass",0x10);
      if (memcmpResult == 0) {
        *(undefined1 *)(parser + 0x19) = 3;
        *(undefined1 *)(parser + 0x5a) = 1;
      }
      else {
        memcmpResult = _memcmp(partText,"CONSTANT",9);
        if (memcmpResult == 0) {
          if (*(char *)(parser + 0x19) != '\x01') {
            return 0xd;
          }
          parseResult = ((int (*)())_LFSParserParseConstantBinding)(parser);
        }
        else {
          memcmpResult = _memcmp(partText,"PassTexCoord",0xd);
          if ((memcmpResult == 0) || (memcmpResult = _memcmp(partText,"SampleMap",10), memcmpResult == 0)) {
            *(undefined4 *)(parser + 0x10) = savedPosition1;
            *(undefined4 *)(parser + 0xc) = savedPosition0;
            parseResult = ((int (*)())_LFSParserParseRegisterInit)(parser);
          }
          else {
            *(undefined4 *)(parser + 0x10) = savedPosition1;
            *(undefined4 *)(parser + 0xc) = savedPosition0;
            parseResult = ((int (*)())_LFSParserParseOperation)(parser);
          }
        }
        if (parseResult != 0) {
          return parseResult;
        }
      }
      goto readNextInstructionPart;
    }
  }
  *(undefined1 *)(parser + 0x19) = 0;
readNextInstructionPart:
  getPartResult = ((int (*)())_LFSParserGetPart)(parser,partText);
  if (getPartResult == 0) {
    return 8;
  }
  if (partText[0] == ';') {
    return 0;
  }
  return 2;
}

/* _LFSParserParseVersion @ 0xd0f58 (160 bytes) */
int _LFSParserParseVersion(parser)
  undefined4 parser;
{
  int getCharacterResult;
  undefined4 parseResult;
  char *versionWriteCursor;
  uint charsRead;
  char charBuffer [16];
  char versionText [256];
  
  charsRead = 0;
  versionWriteCursor = versionText;
  do {
    getCharacterResult = ((int (*)())_LFSParserGetCharacter)(parser,charBuffer,0);
    if (getCharacterResult != 0) {
      return 8;
    }
    *versionWriteCursor = charBuffer[0];
    if (charBuffer[0] != ' ') {
      versionWriteCursor = versionWriteCursor + 1;
    }
    charsRead = charsRead + 1;
  } while (charsRead < 0xc);
  getCharacterResult = _memcmp(versionText,"!!ATIfs1.0",10);
  parseResult = 0x1f;
  if (getCharacterResult == 0) {
    parseResult = 0;
  }
  return parseResult;
}

/* _LFSParserParse @ 0xd0ff8 (136 bytes) */
int _LFSParserParse(parser)
  int parser;
{
  int parseStatus;
  
  parseStatus = ((int (*)())_LFSParserParseVersion)(parser);
  while (parseStatus == 0) {
    parseStatus = ((int (*)())_LFSParserParseInstruction)(parser);
  }
  if ((parseStatus == 1) &&
     ((*(char *)(parser + 0x4a) == '\0' ||
      (parseStatus = 0x15, *(int *)(*(int *)(*(int *)(parser + 0x14) + 8) + 8) != 0)))) {
    parseStatus = 0;
  }
  else {
    ((void (*)())_LFSParserBuildErrorString)(parser,parseStatus);
  }
  return parseStatus;
}

/* _LFSParserBuildErrorString @ 0xd1080 (580 bytes) */
void _LFSParserBuildErrorString(parser, errorCode)
  int parser;
  undefined4 errorCode;
{
  int hintPartFound;
  char *errorMessage;
  undefined1 hintBuffer [256];
  undefined4 savedParserWord0c;
  undefined4 savedParserWord10;
  
  switch(errorCode) {
  default:
    errorMessage = "";
    break;
  case 1:
    errorMessage = "end of stream";
    break;
  case 2:
    errorMessage = "missing semicolon";
    break;
  case 3:
    errorMessage = "unrecognised instruction";
    break;
  case 4:
    errorMessage = "invalid program header";
    break;
  case 5:
    errorMessage = "invalid register";
    break;
  case 6:
    errorMessage = "malformed destination mask";
    break;
  case 7:
    errorMessage = "malformed destination modifier";
    break;
  case 8:
    errorMessage = "unexpected end of file";
    break;
  case 9:
    errorMessage = "invalid identifier name";
    break;
  case 10:
    errorMessage = "missing comma";
    break;
  case 0xb:
    errorMessage = "malformed source modifier";
    break;
  case 0xc:
    errorMessage = "operation outside of pass block";
    break;
  case 0xd:
    errorMessage = "constant binding outside of constant block";
    break;
  case 0xe:
    errorMessage = "malformed source selector";
    break;
  case 0xf:
    errorMessage = "malformed constant binding";
    break;
  case 0x10:
    errorMessage = "malformed array specifier";
    break;
  case 0x11:
    errorMessage = "SEMANTIC RESTRICTION #1 - constant already bound";
    break;
  case 0x12:
    errorMessage = "SEMANTIC RESTRICTION #1 - constant not bound";
    break;
  case 0x13:
    errorMessage = "SEMANTIC RESTRICTION #2 - greater than 2 constant arguments";
    break;
  case 0x14:
    errorMessage = "SEMANTIC RESTRICTION #3 - color arguments used in non output pass";
    break;
  case 0x15:
    errorMessage = "SEMANTIC RESTRICTION #4 - no alu operations in preliminary pass";
    break;
  case 0x16:
    errorMessage = "SEMANTIC RESTRICTION #5 - excess color/alpha pairs in pass";
    break;
  case 0x17:
    errorMessage = "SEMANTIC RESTRICTION #6 - destination register overwritten in same pass";
    break;
  case 0x18:
    errorMessage = "SEMANTIC RESTRICTION #7 - register init with register argument in preliminary pass";
    break;
  case 0x19:
    errorMessage = "SEMANTIC RESTRICTION #8 - same texture coordinate with selector exists";
    break;
  case 0x1a:
    errorMessage = "SEMANTIC RESTRICTION #9 - this selector is not allowed in the output pass";
    break;
  case 0x1b:
    errorMessage = "SEMANTIC RESTRICTION #10 - no writemask is allowed for this instruction";
    break;
  case 0x1c:
    errorMessage = "SEMANTIC RESTRICTION #11 - alpha component cannot be read for secondary color";
    break;
  case 0x1d:
    errorMessage = "SEMANTIC RESTRICTION #12 - register number exceeds supported";
    break;
  case 0x1e:
    errorMessage = "SEMANTIC RESTRICTION #13 - texture unit number exceeds supported";
    break;
  case 0x1f:
    errorMessage = "missing or invalid version token";
  }
  savedParserWord0c = *(undefined4 *)(parser + 0xc);
  savedParserWord10 = *(undefined4 *)(parser + 0x10);
  *(undefined4 *)(parser + 0xc) = *(undefined4 *)(parser + 0x45c);
  *(undefined4 *)(parser + 0x10) = *(undefined4 *)(parser + 0x460);
  hintPartFound = ((int (*)())_LFSParserGetPart)(parser,hintBuffer);
  if (hintPartFound == 0) {
    _sprintf((char *)(parser + 0x5c),"%s",errorMessage);
  }
  else {
    _sprintf((char *)(parser + 0x5c),"%s (hint: \'%s\')",errorMessage,hintBuffer);
  }
  *(undefined4 *)(parser + 0xc) = savedParserWord0c;
  *(undefined4 *)(parser + 0x10) = savedParserWord10;
  return;
}

/* _LFSStreamChunkCreate @ 0xd1344 (12 bytes) */
int _LFSStreamChunkCreate()
{
  undefined4 chunk;
  
  chunk = _calloc(0x50,1);
  return chunk;
}

/* _LFSStreamChunkCreateFromChunk @ 0xd1350 (64 bytes) */
int _LFSStreamChunkCreateFromChunk(sourceChunk)
  undefined4 sourceChunk;
{
  undefined4 newChunk;
  
  newChunk = ((int (*)())_LFSStreamChunkCreate)();
  _memcpy(newChunk,sourceChunk,0x50);
  return newChunk;
}

/* _LFSStreamChunkGetStream @ 0xd1394 (408 bytes) */
int _LFSStreamChunkGetStream(chunk, unusedArg2, chunkWordCount, subIndex)
  byte *chunk;
  undefined4 unusedArg2;
  undefined4 *chunkWordCount;
  int subIndex;
{
  byte chunkType;
  undefined4 chunkWordCountValue;
  int operandFieldThenPrevSubIndex;
  uint chunkField4ThenEncodedWord;
  uint encodedType3Word;
  uint wordBuffer [8];
  
  *chunkWordCount = 1;
  chunkType = *chunk;
  wordBuffer[0] = 0;
  if (chunkType != 2) {
    if (2 < chunkType) {
      if (chunkType != 3) {
        if (chunkType != 4) {
          return 0;
        }
        *chunkWordCount = 4;
        _memmove(wordBuffer,chunk + subIndex * 4 + 4,4);
        return wordBuffer[0];
      }
      chunkField4ThenEncodedWord = *(uint *)(chunk + 4);
      encodedType3Word = *(int *)(chunk + 8) << 0x14 | chunkField4ThenEncodedWord | 0x60000000;
      if (chunkField4ThenEncodedWord == 1) {
        operandFieldThenPrevSubIndex = *(int *)(chunk + 0x10);
      }
      else if (chunkField4ThenEncodedWord == 0) {
        operandFieldThenPrevSubIndex = *(int *)(chunk + 0xc);
      }
      else {
        if (chunkField4ThenEncodedWord != 2) {
          return encodedType3Word;
        }
        operandFieldThenPrevSubIndex = *(int *)(chunk + 0x14);
      }
      return encodedType3Word | operandFieldThenPrevSubIndex << 0xc;
    }
    if (chunkType != 1) {
      return 0;
    }
    return *(int *)(chunk + 0xc) << 0x14 | *(int *)(chunk + 0x10) << 0xc |
           *(uint *)(chunk + 0x14) | *(uint *)(chunk + 4) | *(uint *)(chunk + 8) | 0x20000000;
  }
  chunkField4ThenEncodedWord = *(uint *)(chunk + 4);
  chunkWordCountValue = 2;
  if ((chunkField4ThenEncodedWord != 0) && (chunkWordCountValue = 3, 0x500 < chunkField4ThenEncodedWord)) {
    if (0xa00 < chunkField4ThenEncodedWord) goto encodeStreamChunkWord;
    chunkWordCountValue = 4;
  }
  *chunkWordCount = chunkWordCountValue;
encodeStreamChunkWord:
  if (subIndex == 0) {
    chunkField4ThenEncodedWord = *(int *)(chunk + 0xc) << 0x14 | *(uint *)(chunk + 0x10) | *(uint *)(chunk + 0x14)
            | *(uint *)(chunk + 4) | 0x30000000;
  }
  else {
    operandFieldThenPrevSubIndex = subIndex + -1;
    chunkField4ThenEncodedWord = *(int *)(chunk + operandFieldThenPrevSubIndex * 0x10 + 0x1c) << 0x14 |
            *(uint *)(chunk + operandFieldThenPrevSubIndex * 0x10 + 0x20) | *(uint *)(chunk + operandFieldThenPrevSubIndex * 0x10 + 0x24) |
            *(uint *)(chunk + operandFieldThenPrevSubIndex * 0x10 + 0x18) | 0x40000000;
  }
  return chunkField4ThenEncodedWord;
}

/* _LFSStreamChunkCompare @ 0xd152c (124 bytes) */
int _LFSStreamChunkCompare(chunkA, chunkB)
  char *chunkA;
  char *chunkB;
{
  int memcmpResult;
  bool chunksDiffer;
  
  chunksDiffer = true;
  if (*chunkA == *chunkB) {
    memcmpResult = _memcmp(chunkA + 4,chunkB + 4,0x14);
    chunksDiffer = true;
    if (memcmpResult == 0) {
      memcmpResult = _memcmp(chunkA + 4,chunkB + 4,0x44);
      chunksDiffer = memcmpResult != 0;
    }
  }
  return chunksDiffer;
}

/* _LFSStreamChunkOutputDebugInfo @ 0xd15a8 (684 bytes) */
void _LFSStreamChunkOutputDebugInfo(chunk)
  byte *chunk;
{
  byte chunkKind;
  undefined4 constantXHighWord;
  undefined4 constantYHighWord;
  undefined4 constantXLowWord;
  undefined4 constantYLowWord;
  char *lastFormat;
  undefined4 lastValue;
  uint sourceIndex;
  uint nextSourceIndex;
  byte *sourceVarCursor;
  float constantX;
  float constantZ;
  float constantY;
  undefined4 constantWHighWord;
  undefined4 constantZHighWord;
  undefined4 constantYHighStaging;
  undefined4 constantXHighStaging;
  undefined4 constantXLowStaging;
  undefined4 constantZLowWord;
  undefined4 constantYLowStaging;
  
  _puts("LFSStreamChunk {");
  chunkKind = *chunk;
  if (chunkKind == 2) {
    _puts("      operation {");
    _printf("         type = 0x%lx;\n",*(undefined4 *)(chunk + 4));
    sourceIndex = 0;
    sourceVarCursor = chunk;
    do {
      nextSourceIndex = sourceIndex + 1;
      _printf("         sourcevar[%i] {\n",sourceIndex);
      _printf("            registertype = 0x%lx;\n",*(undefined4 *)(sourceVarCursor + 0x18));
      _printf("            registerindex = %i;\n",*(undefined4 *)(sourceVarCursor + 0x1c));
      _printf("            replicate = 0x%lx;\n",*(undefined4 *)(sourceVarCursor + 0x20));
      _printf("            modifiers = 0x%lx;\n",*(undefined4 *)(sourceVarCursor + 0x24));
      _puts("         };");
      sourceVarCursor = sourceVarCursor + 0x10;
      sourceIndex = nextSourceIndex;
    } while (nextSourceIndex < 3);
    _puts("         destvar {");
    _printf("            registertype = 0x%lx;\n",*(undefined4 *)(chunk + 8));
    _printf("            registerindex = %i;\n",*(undefined4 *)(chunk + 0xc));
    _printf("            mask = 0x%lx;\n",*(undefined4 *)(chunk + 0x10));
    _printf("            modifiers = 0x%lx;\n",*(undefined4 *)(chunk + 0x14));
    _puts("         };");
  }
  else {
    if (chunkKind < 3) {
      if (chunkKind != 1) goto finishDebugOutput;
      _puts("      registerinit {");
      _printf("         type = 0x%lx;\n",*(undefined4 *)(chunk + 4));
      _puts("         source {");
      _printf("            registertype = 0x%lx;\n",*(undefined4 *)(chunk + 8));
      _printf("            registerindex = %i;\n",*(undefined4 *)(chunk + 0xc));
      _puts("         };");
      _printf("         destregisterindex = %i;\n",*(undefined4 *)(chunk + 0x10));
      lastValue = *(undefined4 *)(chunk + 0x14);
      lastFormat = "         selector = 0x%lx;\n";
    }
    else {
      if (chunkKind != 3) {
        if (chunkKind == 4) {
          constantX = (double)*(float *)(chunk + 4);
          constantY = (double)*(float *)(chunk + 8);
          constantZ = (double)*(float *)(chunk + 0xc);
          constantWHighWord = (undefined4)((ulonglong)(double)*(float *)(chunk + 0x10) >> 0x20);
          lastValue = constantWHighWord;
          constantXHighStaging = (undefined4)((ulonglong)(double)constantX >> 0x20);
          constantXHighWord = constantXHighStaging;
          constantXLowStaging = SUB84((double)constantX,0);
          constantXLowWord = constantXLowStaging;
          constantYHighStaging = (undefined4)((ulonglong)(double)constantY >> 0x20);
          constantYHighWord = constantYHighStaging;
          constantYLowStaging = SUB84((double)constantY,0);
          constantYLowWord = constantYLowStaging;
          constantZHighWord = (undefined4)((ulonglong)(double)constantZ >> 0x20);
          constantZLowWord = SUB84((double)constantZ,0);
          _printf("      constant = { %f, %f, %f, %f }\n;",(double)constantX,(double)constantY,(double)constantZ,
                  (double)*(float *)(chunk + 0x10),constantXHighWord,constantXLowWord,constantYHighWord,constantYLowWord,constantZHighWord,constantZLowWord,
                  lastValue);
        }
        goto finishDebugOutput;
      }
      _puts("      constantbinding {");
      _printf("         type = 0x%lx;\n",*(undefined4 *)(chunk + 4));
      _printf("         constantindex = %i;\n",*(undefined4 *)(chunk + 8));
      _printf("         envparameterindex = %i;\n",*(undefined4 *)(chunk + 0xc));
      _printf("         inlineconstantindex = %i;\n",*(undefined4 *)(chunk + 0x10));
      lastValue = *(undefined4 *)(chunk + 0x14);
      lastFormat = "         localparameterindex = %i;\n";
    }
    _printf(lastFormat,lastValue);
  }
  _puts("      };");
finishDebugOutput:
  _puts("   };");
  return;
}

