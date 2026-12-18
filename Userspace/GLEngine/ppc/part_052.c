#include "decls.h"

/* _gleBeginQuadsRenderFlat @ 0xeb680 (52 bytes) */
void _gleBeginQuadsRenderFlat(glContext)
  int glContext;
{
  undefined *flushAtomicFunc;
  
  flushAtomicFunc = PTR__gleFlushAtomicFunc_00112224;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushAtomicFunc;
  *(undefined **)(glContext + 0x4a08) = PTR__gleRenderFlatQuadsFunc_00112284;
  return;
}

/* _gleBeginQuadsRenderTCLRDirty @ 0xeb6b4 (60 bytes) */
void _gleBeginQuadsRenderTCLRDirty(glContext)
  int glContext;
{
  undefined *flushAtomicTCLRDirtyFunc;
  undefined *renderQuadsTCLFunc;
  
  renderQuadsTCLFunc = PTR__gleRenderQuadsTCLFunc_00112280;
  flushAtomicTCLRDirtyFunc = PTR__gleFlushAtomicTCLRDirtyFunc_00112210;
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(undefined **)(glContext + 0x4a0c) = flushAtomicTCLRDirtyFunc;
  *(undefined **)(glContext + 0x4a08) = renderQuadsTCLFunc;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  return;
}

/* _gleBeginQuadStripRenderSmooth @ 0xeb6f0 (52 bytes) */
void _gleBeginQuadStripRenderSmooth(glContext)
  int glContext;
{
  undefined *flushTriQuadStripFunc;
  
  flushTriQuadStripFunc = PTR__gleFlushTriQuadStripFunc_001122c8;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushTriQuadStripFunc;
  *(undefined **)(glContext + 0x4a08) = PTR__gleRenderSmoothQuadStripFunc_00112274;
  return;
}

/* _gleBeginQuadStripRenderFlat @ 0xeb724 (52 bytes) */
void _gleBeginQuadStripRenderFlat(glContext)
  int glContext;
{
  undefined *flushTriQuadStripFunc;
  
  flushTriQuadStripFunc = PTR__gleFlushTriQuadStripFunc_001122c8;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushTriQuadStripFunc;
  *(undefined **)(glContext + 0x4a08) = PTR__gleRenderFlatQuadStripFunc_00112270;
  return;
}

/* _gleBeginQuadStripRenderTCL @ 0xeb758 (52 bytes) */
void _gleBeginQuadStripRenderTCL(glContext)
  int glContext;
{
  undefined *flushTriQuadStripTCLFunc;
  
  flushTriQuadStripTCLFunc = PTR__gleFlushTriQuadStripTCLFunc_001122bc;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushTriQuadStripTCLFunc;
  *(undefined **)(glContext + 0x4a08) = PTR__gleRenderQuadStripTCLFunc_0011226c;
  return;
}

/* _gleBeginQuadStripRenderTCLRDirty @ 0xeb78c (60 bytes) */
void _gleBeginQuadStripRenderTCLRDirty(glContext)
  int glContext;
{
  undefined *renderQuadStripTCLFunc;
  undefined *flushTriQuadStripTCLRDirtyFunc;
  
  flushTriQuadStripTCLRDirtyFunc = PTR__gleFlushTriQuadStripTCLRDirtyFunc_001122b4;
  renderQuadStripTCLFunc = PTR__gleRenderQuadStripTCLFunc_0011226c;
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(undefined **)(glContext + 0x4a0c) = flushTriQuadStripTCLRDirtyFunc;
  *(undefined **)(glContext + 0x4a08) = renderQuadStripTCLFunc;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  return;
}

/* _gleBeginQuadStripSelectFeedback @ 0xeb7c8 (76 bytes) */
void _gleBeginQuadStripSelectFeedback(glContext)
  int glContext;
{
  undefined *renderFunc;
  
  *(undefined **)(glContext + 0x4a0c) = PTR__gleFlushTriQuadStripFunc_001122c8;
  renderFunc = PTR__gleFeedbackQuadStripFunc_00112264;
  if (*(int *)(glContext + 0x4e1c) == 0x1c02) {
    renderFunc = PTR__gleSelectQuadStripFunc_00112268;
  }
  *(undefined **)(glContext + 0x4a08) = renderFunc;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  return;
}

/* _gleBeginPolygonRenderSmooth @ 0xeb814 (60 bytes) */
void _gleBeginPolygonRenderSmooth(glContext)
  int glContext;
{
  undefined *renderSmoothPolygonFunc;
  undefined *flushPolygonFunc;
  
  *(undefined1 *)(glContext + 0x4a18) = 0;
  flushPolygonFunc = PTR__gleFlushPolygonFunc_00112260;
  renderSmoothPolygonFunc = PTR__gleRenderSmoothPolygonFunc_0011225c;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushPolygonFunc;
  *(undefined **)(glContext + 0x4a08) = renderSmoothPolygonFunc;
  return;
}

/* _gleBeginPolygonRenderFlat @ 0xeb850 (60 bytes) */
void _gleBeginPolygonRenderFlat(glContext)
  int glContext;
{
  undefined *renderFlatPolygonFunc;
  undefined *flushPolygonFunc;
  
  *(undefined1 *)(glContext + 0x4a18) = 0;
  flushPolygonFunc = PTR__gleFlushPolygonFunc_00112260;
  renderFlatPolygonFunc = PTR__gleRenderFlatPolygonFunc_00112258;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  *(undefined **)(glContext + 0x4a0c) = flushPolygonFunc;
  *(undefined **)(glContext + 0x4a08) = renderFlatPolygonFunc;
  return;
}

/* _gleBeginPolygonRenderTCLRDirty @ 0xeb88c (68 bytes) */
void _gleBeginPolygonRenderTCLRDirty(glContext)
  int glContext;
{
  undefined *flushPolygonTCLRDirtyFunc;
  undefined *renderPolygonTCLFunc;
  
  *(undefined1 *)(glContext + 0x4a18) = 0;
  renderPolygonTCLFunc = PTR__gleRenderPolygonTCLFunc_00112250;
  flushPolygonTCLRDirtyFunc = PTR__gleFlushPolygonTCLRDirtyFunc_0011224c;
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(undefined **)(glContext + 0x4a0c) = flushPolygonTCLRDirtyFunc;
  *(undefined **)(glContext + 0x4a08) = renderPolygonTCLFunc;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  return;
}

/* _gleBeginPolygonSelectFeedback @ 0xeb8d0 (76 bytes) */
void _gleBeginPolygonSelectFeedback(glContext)
  int glContext;
{
  undefined *feedbackOrSelectFunc;
  
  *(undefined **)(glContext + 0x4a0c) = PTR__gleFlushPolygonFunc_00112260;
  feedbackOrSelectFunc = PTR__gleFeedbackPolygonFunc_00112244;
  if (*(int *)(glContext + 0x4e1c) == 0x1c02) {
    feedbackOrSelectFunc = PTR__gleSelectPolygonFunc_00112248;
  }
  *(undefined **)(glContext + 0x4a08) = feedbackOrSelectFunc;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  return;
}

/* _glePolyCentroid @ 0xeb91c (244 bytes) */
void _glePolyCentroid(undefined4 unusedArg1,float *vertices,int vertexCount,float *centroidX,float *centroidY)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float crossTerm;
  float lastY;
  float firstX;
  float firstY;
  float areaSum;
  float centroidSumX;
  float centroidSumY;
  float closingCross;
  int remaining;
  float *vertexCursor;
  float *lastVertex;
  
  lastVertex = vertices;
  areaSum = FLOAT_00108e50;
  centroidSumX = FLOAT_00108e50;
  centroidSumY = FLOAT_00108e50;
  if (1 < vertexCount) {
    remaining = vertexCount + -1;
    vertexCursor = vertices;
    do {
      lastVertex = vertexCursor + 0x40;
      crossTerm = *vertexCursor * vertexCursor[0x41] - vertexCursor[0x40] * vertexCursor[1];
      centroidSumY = (vertexCursor[1] + vertexCursor[0x41]) * crossTerm + centroidSumY;
      centroidSumX = (*vertexCursor + vertexCursor[0x40]) * crossTerm + centroidSumX;
      areaSum = areaSum + crossTerm;
      remaining = remaining + -1;
      vertexCursor = lastVertex;
    } while (remaining != 0);
  }
  lastY = lastVertex[1];
  firstX = *vertices;
  firstY = vertices[1];
  closingCross = *lastVertex * firstY - firstX * lastY;
  areaSum = areaSum + closingCross;
  if ((areaSum < FLOAT_00108e80) && (FLOAT_00108f3c < areaSum)) {
    *centroidX = firstX;
    *centroidY = vertices[1];
    return;
  }
  areaSum = FLOAT_00108e54 / (areaSum * FLOAT_00108f38);
  *centroidX = ((*lastVertex + firstX) * closingCross + centroidSumX) * areaSum;
  *centroidY = ((lastY + firstY) * closingCross + centroidSumY) * areaSum;
  return;
}

/* _gleClipPolyPlane @ 0xeba10 (496 bytes) */
double _gleClipPolyPlane(int glContext,int *polygonList,int vertexCount,int *outputList,int *outVertexCount,double forwardedFloatArg1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9)
{
  double unusedFloatArg10;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float startWord09ThenDistance;
  float planeB;
  float planeA;
  float firstWord08;
  float distanceEnd;
  float planeC;
  float firstWord0a;
  float planeD;
  float firstWord0b;
  float floatZero;
  int resultCount;
  int nextVertex;
  int planeIndexThenEquation;
  int firstVertex;
  int activePlaneCount;
  int copyIndex;
  int *planeIndexPtr;
  int planePass;
  int copyRemaining;
  int newVertexCursor;
  int *passInputList;
  int *passInputEnd;
  int *outputCursor;
  int *edgeStart;
  
  activePlaneCount = *(int *)(glContext + 0x4dfc);
  resultCount = 0;
  passInputEnd = polygonList + vertexCount;
  newVertexCursor = *(int *)(glContext + 0x4858);
  planePass = 0;
  if (0 < activePlaneCount) {
    planeIndexPtr = (int *)(glContext + 0x4e00);
    outputCursor = outputList;
    passInputList = polygonList;
    do {
      polygonList = outputCursor;
      planeIndexThenEquation = *planeIndexPtr;
      firstVertex = *passInputList;
      planeIndexPtr = planeIndexPtr + 1;
      planeIndexThenEquation = glContext + planeIndexThenEquation * 0x10;
      startWord09ThenDistance = *(float *)(firstVertex + 0x24);
      planeB = *(float *)(planeIndexThenEquation + 0x4190);
      planeA = *(float *)(planeIndexThenEquation + 0x418c);
      firstWord08 = *(float *)(firstVertex + 0x20);
      planeC = *(float *)(planeIndexThenEquation + 0x4194);
      firstWord0a = *(float *)(firstVertex + 0x28);
      planeD = *(float *)(planeIndexThenEquation + 0x4198);
      firstWord0b = *(float *)(firstVertex + 0x2c);
      *passInputEnd = firstVertex;
      floatZero = FLOAT_00108e50;
      outputCursor = polygonList;
      startWord09ThenDistance = firstWord0b * planeD + (firstWord0a * planeC + (firstWord08 * planeA + startWord09ThenDistance * planeB));
      for (edgeStart = passInputList; edgeStart < passInputEnd; edgeStart = edgeStart + 1) {
        nextVertex = edgeStart[1];
        distanceEnd = *(float *)(nextVertex + 0x2c) * planeD +
                (*(float *)(nextVertex + 0x28) * planeC +
                (*(float *)(nextVertex + 0x20) * planeA + *(float *)(nextVertex + 0x24) * planeB));
        if (startWord09ThenDistance < floatZero) {
          if (floatZero <= distanceEnd) {
            forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int,double))(glContext + 0x49c8))
                                         (glContext, *edgeStart, nextVertex, newVertexCursor, (double)(startWord09ThenDistance / (startWord09ThenDistance - distanceEnd)));
storeClippedVertex:
            *outputCursor = newVertexCursor;
            newVertexCursor = newVertexCursor + 0x100;
            outputCursor = outputCursor + 1;
          }
        }
        else {
          *outputCursor = *edgeStart;
          outputCursor = outputCursor + 1;
          if (distanceEnd < floatZero) {
            forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int,double))(glContext + 0x49c8))
                                         (glContext, edgeStart[1], *edgeStart, newVertexCursor, (double)(distanceEnd / (distanceEnd - startWord09ThenDistance)));
            *(undefined1 *)(newVertexCursor + 0x7c) = 0;
            goto storeClippedVertex;
          }
        }
        startWord09ThenDistance = distanceEnd;
      }
      resultCount = (int)outputCursor - (int)polygonList >> 2;
      if (resultCount < 3) {
        *outVertexCount = 0;
        return forwardedFloatArg1;
      }
      planePass = planePass + 1;
      passInputEnd = polygonList + resultCount;
      outputCursor = passInputList;
      passInputList = polygonList;
    } while (planePass < activePlaneCount);
  }
  if ((polygonList != outputList) && (copyIndex = 0, copyRemaining = resultCount, 0 < resultCount)) {
    do {
      outputList[copyIndex] = polygonList[copyIndex];
      copyRemaining = copyRemaining + -1;
      copyIndex = copyIndex + 1;
    } while (copyRemaining != 0);
  }
  *outVertexCount = resultCount;
  *(int *)(glContext + 0x4858) = newVertexCursor;
  return forwardedFloatArg1;
}

/* _gleCullPolygonStack @ 0xebc00 (192 bytes) */
int _gleCullPolygonStack(glContext, vertexRecords, vertexCount, windingFlip, backFacing)
  int glContext;
  float *vertexRecords;
  int vertexCount;
  uint windingFlip;
  uint *backFacing;
{
  float firstX;
  float firstY;
  float lastY;
  float lastX;
  uint orientation;
  float lastXTimesPreviousY;
  float previousX;
  float signedAreaSum;
  int remaining;
  int vertexIndex;
  
  firstX = *vertexRecords;
  firstY = vertexRecords[1];
  lastY = firstY;
  lastX = firstX;
  signedAreaSum = FLOAT_00108e50;
  if (1 < vertexCount) {
    remaining = vertexCount + -1;
    vertexIndex = 1;
    previousX = firstX;
    do {
      lastX = vertexRecords[vertexIndex * 0x40];
      lastXTimesPreviousY = lastX * lastY;
      lastY = vertexRecords[vertexIndex * 0x40 + 1];
      signedAreaSum = signedAreaSum + ((previousX * lastY - lastXTimesPreviousY));
      remaining = remaining + -1;
      vertexIndex = vertexIndex + 1;
      previousX = lastX;
    } while (remaining != 0);
  }
  orientation = -(uint)((bool)*(char *)(glContext + 0x4fe1) ==
            FLOAT_00108e50 < signedAreaSum + ((lastX * firstY - firstX * lastY)) ^ windingFlip) >> 0x1f;
  if (*(byte *)(glContext + 0x4fe3) == orientation) {
    return 1;
  }
  *backFacing = orientation ^ 1;
  return 0;
}

/* _gleCullTriangle @ 0xebcc0 (152 bytes) */
undefined4 _gleCullTriangle(int glContext,float *vertex0,float *vertex1,float *vertex2,uint windingFlip,uint *backFacing)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  uint orientation;
  
  orientation = -(uint)((bool)*(char *)(glContext + 0x4fe1) ==
            FLOAT_00108e50 <
            (*vertex0 * vertex1[1] - *vertex1 * vertex0[1]) +
            ((*vertex1 * vertex2[1] - *vertex2 * vertex1[1])) +
            ((*vertex2 * vertex0[1] - *vertex0 * vertex2[1])) ^ windingFlip) >> 0x1f;
  if (*(byte *)(glContext + 0x4fe3) == orientation) {
    return 1;
  }
  *backFacing = orientation ^ 1;
  return 0;
}

/* _gleCullQuad @ 0xebd58 (160 bytes) */
undefined4 _gleCullQuad(int glContext,float *vertex0,float *vertex1,float *vertex2,float *vertex3,uint *backFacingOut)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  uint frontFacing;
  
  frontFacing = (uint)((bool)*(char *)(glContext + 0x4fe1) ==
                FLOAT_00108e50 <
                (*vertex0 * vertex1[1] - *vertex1 * vertex0[1]) +
                ((*vertex1 * vertex2[1] - *vertex2 * vertex1[1])) +
                ((*vertex2 * vertex3[1] - *vertex3 * vertex2[1])) +
                ((*vertex3 * vertex0[1] - *vertex0 * vertex3[1])));
  if (*(byte *)(glContext + 0x4fe3) == frontFacing) {
    return 1;
  }
  *backFacingOut = frontFacing ^ 1;
  return 0;
}

/* _gleCullPolygonPtrStack @ 0xebdf8 (184 bytes) */
int _gleCullPolygonPtrStack(glContext, polygonListThenCursor, vertexCount, backFacingOut)
  int glContext;
  undefined4 *polygonListThenCursor;
  int vertexCount;
  uint *backFacingOut;
{
  uint frontFacing;
  float lastPointX;
  float lastPointY;
  float previousPointX;
  float previousPointY;
  float areaSum;
  int edgesLeft;
  float *firstPoint;
  
  firstPoint = (float *)*polygonListThenCursor;
  lastPointX = *firstPoint;
  lastPointY = firstPoint[1];
  areaSum = FLOAT_00108e50;
  if (1 < vertexCount) {
    edgesLeft = vertexCount + -1;
    previousPointX = lastPointX;
    previousPointY = lastPointY;
    do {
      polygonListThenCursor = polygonListThenCursor + 1;
      lastPointX = *(float *)*polygonListThenCursor;
      lastPointY = ((float *)*polygonListThenCursor)[1];
      areaSum = areaSum + ((previousPointX * lastPointY - lastPointX * previousPointY));
      edgesLeft = edgesLeft + -1;
      previousPointX = lastPointX;
      previousPointY = lastPointY;
    } while (edgesLeft != 0);
  }
  frontFacing = (uint)((bool)*(char *)(glContext + 0x4fe1) ==
                FLOAT_00108e50 < areaSum + ((lastPointX * firstPoint[1] - *firstPoint * lastPointY)));
  if (*(byte *)(glContext + 0x4fe3) == frontFacing) {
    return 1;
  }
  *backFacingOut = frontFacing ^ 1;
  return 0;
}

/* _gleFeedbackPolygonFunc_body @ 0xebeb4 (1112 bytes) */
void _gleFeedbackPolygonFunc_body(glContext)
  int glContext;
{
  char cullEnabled;
  ushort facePolygonMode;
  bool vertexProgramThenFixedFunctionPath;
  bool lightingActive;
  bool twoSidedLighting;
  int *listCursorThenClipDestThenFlipCursor;
  uint clipFlagsThenFlipCount;
  int cullResultThenPolygonModeThenVertexPtr;
  undefined4 planeClippedFlag;
  code *lightingFunc;
  int *spareList;
  int *polygonList;
  uint vertexCountThenClippedCount;
  int firstVertexThenCursorThenCullResultThenPolygonMode;
  uint remainingVertices;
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
  uint clippedCount;
  int backFacing [5];
  
  vertexProgramThenFixedFunctionPath = false;
  backFacing[0] = 0;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    vertexProgramThenFixedFunctionPath = true;
  }
  vertexProgramThenFixedFunctionPath = !vertexProgramThenFixedFunctionPath;
  lightingActive = false;
  if ((vertexProgramThenFixedFunctionPath) && (*(char *)(glContext + 0x30aa) != '\0')) {
    lightingActive = true;
  }
  twoSidedLighting = false;
  if ((lightingActive) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  cullEnabled = *(char *)(glContext + 0x4fe0);
  firstVertexThenCursorThenCullResultThenPolygonMode = *(int *)(glContext + 0x4854);
  if ((int)*(short *)(glContext + 0x487c) == 0) {
    return;
  }
  vertexCountThenClippedCount = (uint)(*(int *)(glContext + 0x4858) - firstVertexThenCursorThenCullResultThenPolygonMode) / (uint)(int)*(short *)(glContext + 0x487c);
  if ((int)vertexCountThenClippedCount < 3) {
    return;
  }
  if (vertexProgramThenFixedFunctionPath) {
    clipFlagsThenFlipCount = (**(code **)(glContext + 0x5060))(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount);
  }
  else {
    clipFlagsThenFlipCount = _gleVPEmulate(glContext,vertexCountThenClippedCount);
  }
  if ((clipFlagsThenFlipCount & 0xff00) != 0) {
    return;
  }
  if (vertexProgramThenFixedFunctionPath) {
    if (*(char *)(glContext + 0x53e4) != '\0') {
      (**(code **)(glContext + 0x53dc))(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount);
    }
    if (*(char *)(glContext + 0x50b4) != '\0') {
      (**(code **)(glContext + 0x5064))(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount);
    }
    if ((lightingActive) || (*(char *)(glContext + 0x53e6) != '\0')) {
      (**(code **)(glContext + 0x5068))(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount);
    }
    if (*(char *)(glContext + 0x53e5) != '\0') {
      (**(code **)(glContext + 0x53e0))(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount);
    }
  }
  else {
    firstVertexThenCursorThenCullResultThenPolygonMode = *(int *)(glContext + 0x4864);
  }
  if (((clipFlagsThenFlipCount & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
    if ((cullEnabled != '\0') &&
       (cullResultThenPolygonModeThenVertexPtr = ((int (*)())_gleCullPolygonStack)(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount,0,backFacing), cullResultThenPolygonModeThenVertexPtr != 0)) {
      return;
    }
    (**(code **)(glContext + 0x506c))(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount,0);
    if (twoSidedLighting) {
      lightingFunc = *(code **)(backFacing[0] * 4 + glContext + 0x4de8);
    }
    else {
      if (!lightingActive) goto selectFacePolygonModeUnclipped;
      lightingFunc = *(code **)(glContext + 0x4de8);
    }
    (*lightingFunc)(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount);
selectFacePolygonModeUnclipped:
    if (backFacing[0] == 0) {
      facePolygonMode = *(ushort *)(glContext + 0x34d0);
    }
    else {
      facePolygonMode = *(ushort *)(glContext + 0x34d2);
    }
    cullResultThenPolygonModeThenVertexPtr = facePolygonMode - 0x1b00;
    if ((*(char *)(glContext + 0x4a18) != '\0') && (cullResultThenPolygonModeThenVertexPtr == 1)) {
      cullResultThenPolygonModeThenVertexPtr = 3;
    }
    if ((!vertexProgramThenFixedFunctionPath) && (lightingActive)) {
      _gleVPFlipColors(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount,backFacing[0]);
    }
    _gleFeedbackPolygon(glContext,firstVertexThenCursorThenCullResultThenPolygonMode,vertexCountThenClippedCount,cullResultThenPolygonModeThenVertexPtr);
    return;
  }
  forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, firstVertexThenCursorThenCullResultThenPolygonMode, vertexCountThenClippedCount, 0);
  polygonList = *(int **)(glContext + 0x4870);
  spareList = *(int **)(glContext + 0x4874);
  listCursorThenClipDestThenFlipCursor = polygonList;
  remainingVertices = vertexCountThenClippedCount;
  if (0 < (int)vertexCountThenClippedCount) {
    do {
      *listCursorThenClipDestThenFlipCursor = firstVertexThenCursorThenCullResultThenPolygonMode;
      firstVertexThenCursorThenCullResultThenPolygonMode = firstVertexThenCursorThenCullResultThenPolygonMode + 0x100;
      remainingVertices = remainingVertices - 1;
      listCursorThenClipDestThenFlipCursor = listCursorThenClipDestThenFlipCursor + 1;
    } while (remainingVertices != 0);
  }
  if (!vertexProgramThenFixedFunctionPath) {
    *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  }
  planeClippedFlag = 0;
  listCursorThenClipDestThenFlipCursor = spareList;
  if (*(char *)(glContext + 0x4e18) != '\0') {
    ((double (*)())_gleClipPolyPlane)(glContext,polygonList,vertexCountThenClippedCount,spareList,&clippedCount,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,
                      incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,incomingStackWord_ffffff90);
    if (clippedCount == 0) {
      return;
    }
    planeClippedFlag = 1;
    listCursorThenClipDestThenFlipCursor = polygonList;
    polygonList = spareList;
    vertexCountThenClippedCount = clippedCount;
  }
  if ((clipFlagsThenFlipCount & 0xff) != 0) {
    _gleClipPoly(glContext,polygonList,vertexCountThenClippedCount,clipFlagsThenFlipCount & 0xff,listCursorThenClipDestThenFlipCursor,&clippedCount,planeClippedFlag);
    if (clippedCount == 0) {
      return;
    }
    if (0 < (int)clippedCount) {
      polygonList = listCursorThenClipDestThenFlipCursor;
      vertexCountThenClippedCount = clippedCount;
    }
  }
  if ((cullEnabled != '\0') &&
     (firstVertexThenCursorThenCullResultThenPolygonMode = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,vertexCountThenClippedCount,backFacing), firstVertexThenCursorThenCullResultThenPolygonMode != 0)) {
    return;
  }
  if (twoSidedLighting) {
    lightingFunc = *(code **)(backFacing[0] * 4 + glContext + 0x4df0);
  }
  else {
    if (!lightingActive) goto selectFacePolygonModeClipped;
    lightingFunc = *(code **)(glContext + 0x4df0);
  }
  (*lightingFunc)(glContext,polygonList,vertexCountThenClippedCount);
selectFacePolygonModeClipped:
  if (backFacing[0] == 0) {
    facePolygonMode = *(ushort *)(glContext + 0x34d0);
  }
  else {
    facePolygonMode = *(ushort *)(glContext + 0x34d2);
  }
  firstVertexThenCursorThenCullResultThenPolygonMode = facePolygonMode - 0x1b00;
  if ((*(char *)(glContext + 0x4a18) != '\0') && (firstVertexThenCursorThenCullResultThenPolygonMode == 1)) {
    firstVertexThenCursorThenCullResultThenPolygonMode = 3;
  }
  if (((!vertexProgramThenFixedFunctionPath) && (lightingActive)) && (listCursorThenClipDestThenFlipCursor = polygonList, clipFlagsThenFlipCount = vertexCountThenClippedCount, 0 < (int)vertexCountThenClippedCount)) {
    do {
      cullResultThenPolygonModeThenVertexPtr = *listCursorThenClipDestThenFlipCursor;
      listCursorThenClipDestThenFlipCursor = listCursorThenClipDestThenFlipCursor + 1;
      _gleVPFlipColors(glContext,cullResultThenPolygonModeThenVertexPtr,1,backFacing[0]);
      clipFlagsThenFlipCount = clipFlagsThenFlipCount - 1;
    } while (clipFlagsThenFlipCount != 0);
  }
  _gleFeedbackPolygonPtr(glContext,polygonList,vertexCountThenClippedCount,firstVertexThenCursorThenCullResultThenPolygonMode);
  return;
}

/* _gleFeedbackTrianglesFunc_body @ 0xec310 (1276 bytes) */
void _gleFeedbackTrianglesFunc_body(glContext)
  int glContext;
{
  char cullEnabled;
  ushort facePolygonMode;
  bool fixedFunctionPath;
  bool facingChanged;
  bool lightingActive;
  bool twoSidedLighting;
  uint *newPolygonList;
  undefined4 bufferEnd;
  uint clipFlagsThenResumeCursor;
  int cullResultThenBackFacing;
  code *lightingFunc;
  int previousBackFacingThenVertexArrayEnd;
  uint *spareList;
  uint *oldPolygonListThenVertexPtrCursor;
  uint vertexCountThenLastTriangleStart;
  uint *polygonList;
  uint nextRunStart;
  uint runStart;
  uint vertexCursor;
  int runVertexCountThenPolygonVertexCount;
  int remainingVertices;
  double forwardedFloatArg1;
  double f1AfterCall;
  double f1AfterCall1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clipCount [4];
  
  previousBackFacingThenVertexArrayEnd = -1;
  fixedFunctionPath = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    fixedFunctionPath = true;
  }
  fixedFunctionPath = !fixedFunctionPath;
  lightingActive = false;
  if ((fixedFunctionPath) && (*(char *)(glContext + 0x30aa) != '\0')) {
    lightingActive = true;
  }
  twoSidedLighting = false;
  if (((fixedFunctionPath) && (*(char *)(glContext + 0x30aa) != '\0')) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  cullEnabled = *(char *)(glContext + 0x4fe0);
  vertexCursor = *(uint *)(glContext + 0x4854);
  if (((int)*(short *)(glContext + 0x487c) != 0) &&
     (vertexCountThenLastTriangleStart = (*(int *)(glContext + 0x4858) - vertexCursor) / (uint)(int)*(short *)(glContext + 0x487c),
     2 < (int)vertexCountThenLastTriangleStart)) {
    if (fixedFunctionPath) {
      clipFlagsThenResumeCursor = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCountThenLastTriangleStart);
    }
    else {
      clipFlagsThenResumeCursor = _gleVPEmulate(glContext,vertexCountThenLastTriangleStart);
    }
    if ((clipFlagsThenResumeCursor & 0xff00) == 0) {
      if (fixedFunctionPath) {
        if (*(char *)(glContext + 0x53e4) != '\0') {
          (**(code **)(glContext + 0x53dc))(glContext,vertexCursor,vertexCountThenLastTriangleStart);
        }
        if (*(char *)(glContext + 0x50b4) != '\0') {
          (**(code **)(glContext + 0x5064))(glContext,vertexCursor,vertexCountThenLastTriangleStart);
        }
        if ((lightingActive) || (*(char *)(glContext + 0x53e6) != '\0')) {
          (**(code **)(glContext + 0x5068))(glContext,vertexCursor,vertexCountThenLastTriangleStart);
        }
        if (*(char *)(glContext + 0x53e5) != '\0') {
          (**(code **)(glContext + 0x53e0))(glContext,vertexCursor,vertexCountThenLastTriangleStart);
        }
      }
      else {
        vertexCursor = *(uint *)(glContext + 0x4864);
      }
      if (((clipFlagsThenResumeCursor & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
        forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCountThenLastTriangleStart, 0);
        if (cullEnabled == '\0') {
          if (lightingActive) {
            forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x4de8))(glContext, vertexCursor, vertexCountThenLastTriangleStart);
          }
          ((double (*)())_gleFeedbackTriangles)(glContext,vertexCursor,vertexCountThenLastTriangleStart,*(ushort *)(glContext + 0x34d0) - 0x1b00,forwardedFloatArg1)
          ;
        }
        else {
          vertexCountThenLastTriangleStart = (vertexCursor + vertexCountThenLastTriangleStart * 0x100) - 0x300;
          do {
            facingChanged = false;
            runVertexCountThenPolygonVertexCount = 0;
            clipFlagsThenResumeCursor = vertexCursor;
            runStart = vertexCursor;
            if (vertexCursor <= vertexCountThenLastTriangleStart) {
              do {
                cullResultThenBackFacing = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x200,0,&backFacing,
                                          forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                          incomingStackWord_ffffff78,incomingStackWord_ffffff80);
                forwardedFloatArg1 = forwardedFloatArg1;
                if (cullResultThenBackFacing == 0) {
                  if (previousBackFacingThenVertexArrayEnd != backFacing) {
                    facingChanged = true;
                  }
                  if ((facingChanged) && (clipFlagsThenResumeCursor = vertexCursor, 0 < runVertexCountThenPolygonVertexCount)) break;
                  runVertexCountThenPolygonVertexCount = runVertexCountThenPolygonVertexCount + 3;
                  previousBackFacingThenVertexArrayEnd = backFacing;
                  nextRunStart = runStart;
                }
                else {
                  nextRunStart = vertexCursor + 0x300;
                  clipFlagsThenResumeCursor = nextRunStart;
                  if (0 < runVertexCountThenPolygonVertexCount) break;
                }
                vertexCursor = vertexCursor + 0x300;
                clipFlagsThenResumeCursor = vertexCursor;
                runStart = nextRunStart;
              } while (vertexCursor <= vertexCountThenLastTriangleStart);
              if (2 < runVertexCountThenPolygonVertexCount) {
                if (twoSidedLighting) {
                  lightingFunc = *(code **)(previousBackFacingThenVertexArrayEnd * 4 + glContext + 0x4de8);
lightRunVertices:
                  forwardedFloatArg1 = (double)(*((double (*)(int,int,int))lightingFunc))(glContext, runStart, runVertexCountThenPolygonVertexCount);
                }
                else if (lightingActive) {
                  lightingFunc = *(code **)(glContext + 0x4de8);
                  goto lightRunVertices;
                }
                if ((!fixedFunctionPath) && (lightingActive)) {
                  forwardedFloatArg1 = (double)_gleVPFlipColors(glContext,runStart,runVertexCountThenPolygonVertexCount,previousBackFacingThenVertexArrayEnd);
                }
                if (previousBackFacingThenVertexArrayEnd == 0) {
                  facePolygonMode = *(ushort *)(glContext + 0x34d0);
                }
                else {
                  facePolygonMode = *(ushort *)(glContext + 0x34d2);
                }
                forwardedFloatArg1 = (double)((double (*)())_gleFeedbackTriangles)(glContext,runStart,runVertexCountThenPolygonVertexCount,facePolygonMode - 0x1b00,forwardedFloatArg1);
              }
            }
            vertexCursor = clipFlagsThenResumeCursor;
          } while (clipFlagsThenResumeCursor <= vertexCountThenLastTriangleStart);
        }
      }
      else {
        forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCountThenLastTriangleStart, 0);
        previousBackFacingThenVertexArrayEnd = vertexCursor + vertexCountThenLastTriangleStart * 0x100;
        polygonList = *(uint **)(glContext + 0x4870);
        spareList = *(uint **)(glContext + 0x4874);
        for (; vertexCursor <= previousBackFacingThenVertexArrayEnd - 0x300U; vertexCursor = vertexCursor + 0x300) {
          polygonList[1] = vertexCursor + 0x100;
          polygonList[2] = vertexCursor + 0x200;
          *polygonList = vertexCursor;
          if (fixedFunctionPath) {
            bufferEnd = *(undefined4 *)(glContext + 0x485c);
          }
          else {
            bufferEnd = *(undefined4 *)(glContext + 0x4854);
          }
          *(undefined4 *)(glContext + 0x4858) = bufferEnd;
          oldPolygonListThenVertexPtrCursor = spareList;
          runVertexCountThenPolygonVertexCount = 3;
          newPolygonList = polygonList;
          if ((*(char *)(glContext + 0x4e18) == '\0') ||
             (forwardedFloatArg1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clipCount,forwardedFloatArg1,incomingFpr2,
                                                 incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                 incomingStackWord_ffffff78,incomingStackWord_ffffff80),
             oldPolygonListThenVertexPtrCursor = polygonList, runVertexCountThenPolygonVertexCount = clipCount[0], newPolygonList = spareList, clipCount[0] != 0)) {
            polygonList = newPolygonList;
            spareList = oldPolygonListThenVertexPtrCursor;
            if ((clipFlagsThenResumeCursor & 0xff) != 0) {
              forwardedFloatArg1 = (double)_gleClipPoly(glContext,polygonList,runVertexCountThenPolygonVertexCount,clipFlagsThenResumeCursor & 0xff,oldPolygonListThenVertexPtrCursor,clipCount,1);
              if (clipCount[0] == 0) goto nextTriangle;
              if (0 < clipCount[0]) {
                spareList = polygonList;
                runVertexCountThenPolygonVertexCount = clipCount[0];
                polygonList = oldPolygonListThenVertexPtrCursor;
              }
            }
            if ((cullEnabled == '\0') ||
               (cullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,runVertexCountThenPolygonVertexCount,&backFacing),
               forwardedFloatArg1 = f1AfterCall1, cullResultThenBackFacing == 0)) {
              cullResultThenBackFacing = backFacing;
              if (twoSidedLighting) {
                lightingFunc = *(code **)(backFacing * 4 + glContext + 0x4df0);
lightClippedPolygon:
                (*lightingFunc)(glContext,polygonList,runVertexCountThenPolygonVertexCount);
              }
              else if (lightingActive) {
                lightingFunc = *(code **)(glContext + 0x4df0);
                goto lightClippedPolygon;
              }
              if (((!fixedFunctionPath) && (lightingActive)) && (oldPolygonListThenVertexPtrCursor = polygonList, remainingVertices = runVertexCountThenPolygonVertexCount, 0 < runVertexCountThenPolygonVertexCount)) {
                do {
                  _gleVPFlipColors(glContext,*oldPolygonListThenVertexPtrCursor,1,cullResultThenBackFacing);
                  remainingVertices = remainingVertices + -1;
                  oldPolygonListThenVertexPtrCursor = oldPolygonListThenVertexPtrCursor + 1;
                } while (remainingVertices != 0);
              }
              if (cullResultThenBackFacing == 0) {
                facePolygonMode = *(ushort *)(glContext + 0x34d0);
              }
              else {
                facePolygonMode = *(ushort *)(glContext + 0x34d2);
              }
              forwardedFloatArg1 = (double)_gleFeedbackPolygonPtr(glContext,polygonList,runVertexCountThenPolygonVertexCount,facePolygonMode - 0x1b00);
            }
          }
nextTriangle: ;
        }
      }
    }
  }
  return;
}

/* _gleFeedbackTriangleStripFunc_body @ 0xec810 (1544 bytes) */
void _gleFeedbackTriangleStripFunc_body(glContext)
  int glContext;
{
  char cullEnabled;
  ushort facePolygonMode;
  bool noVertexProgram;
  bool facingChanged;
  bool lightingEnabled;
  bool twoSidedLighting;
  bool windingFlip;
  uint runStart;
  uint *nextPolygonList;
  undefined4 batchEndReset;
  uint stripParity;
  uint emitStart;
  uint flipCursor;
  uint batchClipCodes;
  uint lastTriangleStart;
  int cullResultThenRunVertexCountThenPolygonVertexCount;
  int polygonCullResult;
  uint *nextSpareList;
  uint *flipColorsCursor;
  uint *flipVertexCursor;
  code *lightFunc;
  int previousFacing;
  int flipColorsVerticesLeft;
  int flipVerticesLeft;
  int *triangleVertexList;
  uint *spareList;
  uint runStartStripParityThenLastTriangleStartVertex;
  uint vertexCountThenNextRunStripParity;
  uint newRunStart;
  int runTriangleCountThenPolygonFacing;
  uint *polygonVertexList;
  uint nextVertex;
  uint vertexCursor;
  double lastCalleeF1;
  double f1AfterCall;
  double f1AfterCall1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clippedCount [3];
  
  previousFacing = -1;
  noVertexProgram = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    noVertexProgram = true;
  }
  noVertexProgram = !noVertexProgram;
  lightingEnabled = false;
  if ((noVertexProgram) && (*(char *)(glContext + 0x30aa) != '\0')) {
    lightingEnabled = true;
  }
  twoSidedLighting = false;
  if (((noVertexProgram) && (*(char *)(glContext + 0x30aa) != '\0')) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  runStartStripParityThenLastTriangleStartVertex = 0;
  cullEnabled = *(char *)(glContext + 0x4fe0);
  vertexCursor = *(uint *)(glContext + 0x4854);
  if (((int)*(short *)(glContext + 0x487c) != 0) &&
     (vertexCountThenNextRunStripParity = (*(int *)(glContext + 0x4858) - vertexCursor) / (uint)(int)*(short *)(glContext + 0x487c),
     2 < (int)vertexCountThenNextRunStripParity)) {
    if (noVertexProgram) {
      batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCountThenNextRunStripParity);
    }
    else {
      batchClipCodes = _gleVPEmulate(glContext,vertexCountThenNextRunStripParity);
    }
    if ((batchClipCodes & 0xff00) == 0) {
      if (noVertexProgram) {
        if (*(char *)(glContext + 0x53e4) != '\0') {
          (**(code **)(glContext + 0x53dc))(glContext,vertexCursor,vertexCountThenNextRunStripParity);
        }
        if (*(char *)(glContext + 0x50b4) != '\0') {
          (**(code **)(glContext + 0x5064))(glContext,vertexCursor,vertexCountThenNextRunStripParity);
        }
        if ((lightingEnabled) || (*(char *)(glContext + 0x53e6) != '\0')) {
          (**(code **)(glContext + 0x5068))(glContext,vertexCursor,vertexCountThenNextRunStripParity);
        }
        if (*(char *)(glContext + 0x53e5) != '\0') {
          (**(code **)(glContext + 0x53e0))(glContext,vertexCursor,vertexCountThenNextRunStripParity);
        }
      }
      else {
        vertexCursor = *(uint *)(glContext + 0x4864);
      }
      if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCountThenNextRunStripParity, 0);
        if (cullEnabled == '\0') {
          if (lightingEnabled) {
            (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,vertexCountThenNextRunStripParity);
          }
          _gleFeedbackTriangleStrip(glContext,vertexCursor,vertexCountThenNextRunStripParity,*(ushort *)(glContext + 0x34d0) - 0x1b00);
        }
        else {
          triangleVertexList = *(int **)(glContext + 0x4870);
          lastTriangleStart = (vertexCursor + vertexCountThenNextRunStripParity * 0x100) - 0x300;
          vertexCountThenNextRunStripParity = 0;
          do {
            facingChanged = false;
            runTriangleCountThenPolygonFacing = 0;
            stripParity = vertexCountThenNextRunStripParity;
            runStart = vertexCursor;
            while (vertexCountThenNextRunStripParity = stripParity, vertexCursor <= lastTriangleStart) {
              nextVertex = vertexCursor + 0x100;
              cullResultThenRunVertexCountThenPolygonVertexCount = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,nextVertex,vertexCursor + 0x200,stripParity,&backFacing,lastCalleeF1
                                        ,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78
                                        ,incomingStackWord_ffffff80);
              lastCalleeF1 = f1AfterCall;
              if (cullResultThenRunVertexCountThenPolygonVertexCount == 0) {
                if (previousFacing != backFacing) {
                  facingChanged = true;
                }
                if ((facingChanged) && (0 < runTriangleCountThenPolygonFacing)) break;
                if (runTriangleCountThenPolygonFacing == 0) {
                  runStartStripParityThenLastTriangleStartVertex = stripParity;
                }
                runTriangleCountThenPolygonFacing = runTriangleCountThenPolygonFacing + 1;
                previousFacing = backFacing;
                newRunStart = runStart;
              }
              else {
                newRunStart = nextVertex;
                vertexCountThenNextRunStripParity = stripParity ^ 1;
                vertexCursor = nextVertex;
                if (0 < runTriangleCountThenPolygonFacing) break;
              }
              stripParity = stripParity ^ 1;
              vertexCursor = nextVertex;
              runStart = newRunStart;
            }
            cullResultThenRunVertexCountThenPolygonVertexCount = runTriangleCountThenPolygonFacing + 2;
            if (2 < cullResultThenRunVertexCountThenPolygonVertexCount) {
              if (twoSidedLighting) {
                if (facingChanged) {
                  flipCursor = runStart;
                  do {
                    *(byte *)(flipCursor + 0x7e) = *(byte *)(flipCursor + 0x7e) | 6;
                    flipCursor = flipCursor + 0x100;
                  } while ((int)flipCursor <= (int)(runStart + 0x100));
                }
                lightFunc = *(code **)(previousFacing * 4 + glContext + 0x4de8);
lightRunVertices:
                (*lightFunc)(glContext,runStart,cullResultThenRunVertexCountThenPolygonVertexCount);
              }
              else if (lightingEnabled) {
                lightFunc = *(code **)(glContext + 0x4de8);
                goto lightRunVertices;
              }
              if ((!noVertexProgram) && (lightingEnabled)) {
                _gleVPFlipColors(glContext,runStart,cullResultThenRunVertexCountThenPolygonVertexCount,previousFacing);
              }
              emitStart = runStart;
              if (runStartStripParityThenLastTriangleStartVertex != 0) {
                emitStart = runStart + 0x100;
                *triangleVertexList = runStart + 0x200;
                triangleVertexList[2] = runStart;
                triangleVertexList[1] = emitStart;
                if (previousFacing != 0) {
                  facePolygonMode = *(ushort *)(glContext + 0x34d2);
                }
                else {
                  facePolygonMode = *(ushort *)(glContext + 0x34d0);
                }
                cullResultThenRunVertexCountThenPolygonVertexCount = runTriangleCountThenPolygonFacing + 1;
                lastCalleeF1 = (double)_gleFeedbackPolygonPtr(glContext,triangleVertexList,3,facePolygonMode - 0x1b00);
                if (cullResultThenRunVertexCountThenPolygonVertexCount < 3) goto nextStripTriangle;
              }
              if (previousFacing != 0) {
                facePolygonMode = *(ushort *)(glContext + 0x34d2);
              }
              else {
                facePolygonMode = *(ushort *)(glContext + 0x34d0);
              }
              lastCalleeF1 = (double)_gleFeedbackTriangleStrip(glContext,emitStart,cullResultThenRunVertexCountThenPolygonVertexCount,facePolygonMode - 0x1b00);
            }
nextStripTriangle: ;
          } while (vertexCursor <= lastTriangleStart);
        }
      }
      else {
        facingChanged = false;
        lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCountThenNextRunStripParity, 0);
        polygonVertexList = *(uint **)(glContext + 0x4870);
        runStartStripParityThenLastTriangleStartVertex = (vertexCursor + vertexCountThenNextRunStripParity * 0x100) - 0x300;
        spareList = *(uint **)(glContext + 0x4874);
        if (vertexCursor <= runStartStripParityThenLastTriangleStartVertex) {
          windingFlip = false;
          do {
            windingFlip = !windingFlip;
            if (windingFlip) {
              polygonVertexList[2] = vertexCursor + 0x200;
              *polygonVertexList = vertexCursor;
            }
            else {
              *polygonVertexList = vertexCursor + 0x200;
              polygonVertexList[2] = vertexCursor;
            }
            vertexCursor = vertexCursor + 0x100;
            polygonVertexList[1] = vertexCursor;
            if (noVertexProgram) {
              batchEndReset = *(undefined4 *)(glContext + 0x485c);
            }
            else {
              batchEndReset = *(undefined4 *)(glContext + 0x4854);
            }
            *(undefined4 *)(glContext + 0x4858) = batchEndReset;
            nextSpareList = spareList;
            cullResultThenRunVertexCountThenPolygonVertexCount = 3;
            nextPolygonList = polygonVertexList;
            runTriangleCountThenPolygonFacing = previousFacing;
            if ((*(char *)(glContext + 0x4e18) == '\0') ||
               (lastCalleeF1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonVertexList,3,spareList,clippedCount,lastCalleeF1,incomingFpr2,
                                                   incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                   incomingStackWord_ffffff78,incomingStackWord_ffffff80),
               nextSpareList = polygonVertexList, cullResultThenRunVertexCountThenPolygonVertexCount = clippedCount[0], nextPolygonList = spareList, clippedCount[0] != 0)) {
              polygonVertexList = nextPolygonList;
              spareList = nextSpareList;
              if ((batchClipCodes & 0xff) != 0) {
                lastCalleeF1 = (double)_gleClipPoly(glContext,polygonVertexList,cullResultThenRunVertexCountThenPolygonVertexCount,batchClipCodes & 0xff,nextSpareList,clippedCount,
                                              1);
                if (clippedCount[0] == 0) goto nextStripTriangleAfterClip;
                if (0 < clippedCount[0]) {
                  spareList = polygonVertexList;
                  cullResultThenRunVertexCountThenPolygonVertexCount = clippedCount[0];
                  polygonVertexList = nextSpareList;
                }
              }
              if ((cullEnabled == '\0') ||
                 (polygonCullResult = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonVertexList,cullResultThenRunVertexCountThenPolygonVertexCount,&backFacing),
                 lastCalleeF1 = f1AfterCall1, polygonCullResult == 0)) {
                runTriangleCountThenPolygonFacing = backFacing;
                if (previousFacing != backFacing) {
                  facingChanged = true;
                }
                if (twoSidedLighting) {
                  if (facingChanged) {
                    flipVertexCursor = polygonVertexList;
                    flipVerticesLeft = cullResultThenRunVertexCountThenPolygonVertexCount;
                    if (0 < cullResultThenRunVertexCountThenPolygonVertexCount) {
                      do {
                        *(byte *)(*flipVertexCursor + 0x7e) = *(byte *)(*flipVertexCursor + 0x7e) | 6;
                        flipVerticesLeft = flipVerticesLeft + -1;
                        flipVertexCursor = flipVertexCursor + 1;
                      } while (flipVerticesLeft != 0);
                    }
                    facingChanged = false;
                  }
                  lightFunc = *(code **)(backFacing * 4 + glContext + 0x4df0);
lightClippedPolygon:
                  (*lightFunc)(glContext,polygonVertexList,cullResultThenRunVertexCountThenPolygonVertexCount);
                }
                else if (lightingEnabled) {
                  lightFunc = *(code **)(glContext + 0x4df0);
                  goto lightClippedPolygon;
                }
                if (((!noVertexProgram) && (lightingEnabled)) && (flipColorsCursor = polygonVertexList, flipColorsVerticesLeft = cullResultThenRunVertexCountThenPolygonVertexCount, 0 < cullResultThenRunVertexCountThenPolygonVertexCount)) {
                  do {
                    _gleVPFlipColors(glContext,*flipColorsCursor,1,runTriangleCountThenPolygonFacing);
                    flipColorsVerticesLeft = flipColorsVerticesLeft + -1;
                    flipColorsCursor = flipColorsCursor + 1;
                  } while (flipColorsVerticesLeft != 0);
                }
                if (runTriangleCountThenPolygonFacing == 0) {
                  facePolygonMode = *(ushort *)(glContext + 0x34d0);
                }
                else {
                  facePolygonMode = *(ushort *)(glContext + 0x34d2);
                }
                lastCalleeF1 = (double)_gleFeedbackPolygonPtr(glContext,polygonVertexList,cullResultThenRunVertexCountThenPolygonVertexCount,facePolygonMode - 0x1b00);
              }
            }
nextStripTriangleAfterClip:
            previousFacing = runTriangleCountThenPolygonFacing;
          } while (vertexCursor <= runStartStripParityThenLastTriangleStartVertex);
        }
      }
    }
  }
  return;
}

/* _gleFeedbackTriangleFanFunc_body @ 0xece1c (1448 bytes) */
void _gleFeedbackTriangleFanFunc_body(glContext)
  int glContext;
{
  char cullEnabled;
  ushort facePolygonMode;
  bool fixedFunctionPath;
  bool facingChanged;
  bool lightingActive;
  bool twoSidedLighting;
  undefined4 bufferEnd;
  uint clipFlags;
  uint lastTriangleLimit;
  int cullResult;
  int cullResultThenBackFacing;
  int facingTableSlot;
  int *oldPolygonList;
  int *vertexPtrCursor;
  code *lightingFunc;
  int previousBackFacing;
  int remainingVertices;
  int *spareList;
  uint fanThirdVertex;
  uint runEndVertex;
  int vertexCursor;
  uint vertexCount;
  uint fanCursor;
  int polygonVertexCount;
  int runTriangleCount;
  int *newPolygonList;
  int *polygonList;
  uint fanSecondVertex;
  uint nextFanVertex;
  double forwardedFloatArg1;
  double f1AfterCall;
  double f1AfterCall1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff68;
  double incomingStackWord_ffffff70;
  int backFacing;
  int clipCount [6];
  
  previousBackFacing = -1;
  fixedFunctionPath = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    fixedFunctionPath = true;
  }
  fixedFunctionPath = !fixedFunctionPath;
  lightingActive = false;
  if ((fixedFunctionPath) && (*(char *)(glContext + 0x30aa) != '\0')) {
    lightingActive = true;
  }
  twoSidedLighting = false;
  if (((fixedFunctionPath) && (*(char *)(glContext + 0x30aa) != '\0')) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  cullEnabled = *(char *)(glContext + 0x4fe0);
  vertexCursor = *(int *)(glContext + 0x4854);
  if (((int)*(short *)(glContext + 0x487c) != 0) &&
     (vertexCount = (uint)(*(int *)(glContext + 0x4858) - vertexCursor) / (uint)(int)*(short *)(glContext + 0x487c)
     , 2 < (int)vertexCount)) {
    if (fixedFunctionPath) {
      clipFlags = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount);
    }
    else {
      clipFlags = _gleVPEmulate(glContext,vertexCount);
    }
    if ((clipFlags & 0xff00) == 0) {
      if (fixedFunctionPath) {
        if (*(char *)(glContext + 0x53e4) != '\0') {
          (**(code **)(glContext + 0x53dc))(glContext,vertexCursor,vertexCount);
        }
        if (*(char *)(glContext + 0x50b4) != '\0') {
          (**(code **)(glContext + 0x5064))(glContext,vertexCursor,vertexCount);
        }
        if ((lightingActive) || (*(char *)(glContext + 0x53e6) != '\0')) {
          (**(code **)(glContext + 0x5068))(glContext,vertexCursor,vertexCount);
        }
        if (*(char *)(glContext + 0x53e5) != '\0') {
          (**(code **)(glContext + 0x53e0))(glContext,vertexCursor,vertexCount);
        }
      }
      else {
        vertexCursor = *(int *)(glContext + 0x4864);
      }
      if (((clipFlags & 0xff) != 0) || (*(char *)(glContext + 0x4e18) != '\0')) {
        facingChanged = false;
        forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
        fanSecondVertex = vertexCursor + 0x100;
        polygonList = *(int **)(glContext + 0x4870);
        spareList = *(int **)(glContext + 0x4874);
joined_r0x000ed1dc:
        do {
          if ((vertexCursor + vertexCount * 0x100) - 0x200 < fanSecondVertex) {
            return;
          }
          fanThirdVertex = fanSecondVertex + 0x100;
          *polygonList = vertexCursor;
          polygonList[1] = fanSecondVertex;
          polygonList[2] = fanThirdVertex;
          if (fixedFunctionPath) {
            bufferEnd = *(undefined4 *)(glContext + 0x485c);
          }
          else {
            bufferEnd = *(undefined4 *)(glContext + 0x4854);
          }
          *(undefined4 *)(glContext + 0x4858) = bufferEnd;
          oldPolygonList = spareList;
          polygonVertexCount = 3;
          newPolygonList = polygonList;
          fanSecondVertex = fanThirdVertex;
        } while ((*(char *)(glContext + 0x4e18) != '\0') &&
                (forwardedFloatArg1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clipCount,forwardedFloatArg1,incomingFpr2,
                                                    incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                    incomingStackWord_ffffff68,incomingStackWord_ffffff70),
                oldPolygonList = polygonList, polygonVertexCount = clipCount[0], newPolygonList = spareList, clipCount[0] == 0));
        spareList = oldPolygonList;
        polygonList = newPolygonList;
        if ((clipFlags & 0xff) != 0) goto code_r0x000ed254;
        goto cullTestPolygon;
      }
      forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
      if (cullEnabled == '\0') {
        if (lightingActive) {
          (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,vertexCount);
        }
        _gleFeedbackTriangleFan
                  (glContext,vertexCursor,vertexCursor + 0x100,vertexCount - 1,*(ushort *)(glContext + 0x34d0) - 0x1b00);
      }
      else {
        lastTriangleLimit = (vertexCursor + vertexCount * 0x100) - 0x200;
        fanCursor = vertexCursor + 0x100;
        do {
          facingChanged = false;
          runTriangleCount = 0;
          nextFanVertex = fanCursor;
          do {
            while( true ) {
              runEndVertex = nextFanVertex;
              if (lastTriangleLimit < fanCursor) goto flushRunVertices;
              nextFanVertex = fanCursor + 0x100;
              cullResult = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,fanCursor,nextFanVertex,0,&backFacing,forwardedFloatArg1,incomingFpr2,incomingFpr3,
                                       incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff68,
                                       incomingStackWord_ffffff70);
              forwardedFloatArg1 = f1AfterCall;
              if (cullResult != 0) break;
              if (previousBackFacing != backFacing) {
                facingChanged = true;
              }
              if ((facingChanged) && (0 < runTriangleCount)) goto flushRunVertices;
              runTriangleCount = runTriangleCount + 1;
              previousBackFacing = backFacing;
              fanCursor = nextFanVertex;
              nextFanVertex = runEndVertex;
            }
            fanCursor = nextFanVertex;
          } while (runTriangleCount < 1);
flushRunVertices:
          runTriangleCount = runTriangleCount + 1;
          if (1 < runTriangleCount) {
            if (twoSidedLighting) {
              if (facingChanged) {
                *(byte *)(vertexCursor + 0x7e) = *(byte *)(vertexCursor + 0x7e) | 6;
                *(byte *)(runEndVertex + 0x7e) = *(byte *)(runEndVertex + 0x7e) | 6;
              }
              facingTableSlot = previousBackFacing * 4 + glContext;
              (**(code **)(facingTableSlot + 0x4de8))(glContext,vertexCursor,1);
              lightingFunc = *(code **)(facingTableSlot + 0x4de8);
lightRunVertices:
              (*lightingFunc)(glContext,runEndVertex,runTriangleCount);
            }
            else if (lightingActive) {
              (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,1);
              lightingFunc = *(code **)(glContext + 0x4de8);
              goto lightRunVertices;
            }
            if ((!fixedFunctionPath) && (lightingActive)) {
              _gleVPFlipColors(glContext,runEndVertex,runTriangleCount,previousBackFacing);
            }
            if (previousBackFacing == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFloatArg1 = (double)_gleFeedbackTriangleFan(glContext,vertexCursor,runEndVertex,runTriangleCount,facePolygonMode - 0x1b00);
          }
        } while (fanCursor <= lastTriangleLimit);
      }
    }
  }
  return;
code_r0x000ed254:
  forwardedFloatArg1 = (double)_gleClipPoly(glContext,newPolygonList,polygonVertexCount,clipFlags & 0xff,oldPolygonList,clipCount,1);
  if (clipCount[0] == 0) goto joined_r0x000ed1dc;
  if (0 < clipCount[0]) {
    spareList = newPolygonList;
    polygonVertexCount = clipCount[0];
    polygonList = oldPolygonList;
  }
cullTestPolygon:
  if ((cullEnabled != '\0') &&
     (cullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,polygonVertexCount,&backFacing), forwardedFloatArg1 = f1AfterCall1,
     cullResultThenBackFacing != 0)) goto joined_r0x000ed1dc;
  cullResultThenBackFacing = backFacing;
  if (previousBackFacing != backFacing) {
    facingChanged = true;
  }
  if (twoSidedLighting) {
    if (facingChanged) {
      vertexPtrCursor = polygonList;
      remainingVertices = polygonVertexCount;
      if (0 < polygonVertexCount) {
        do {
          *(byte *)(*vertexPtrCursor + 0x7e) = *(byte *)(*vertexPtrCursor + 0x7e) | 6;
          remainingVertices = remainingVertices + -1;
          vertexPtrCursor = vertexPtrCursor + 1;
        } while (remainingVertices != 0);
      }
      facingChanged = false;
    }
    lightingFunc = *(code **)(backFacing * 4 + glContext + 0x4df0);
  }
  else {
    if (!lightingActive) goto flipVertexProgramColors;
    lightingFunc = *(code **)(glContext + 0x4df0);
  }
  (*lightingFunc)(glContext,polygonList,polygonVertexCount);
flipVertexProgramColors:
  if (((!fixedFunctionPath) && (lightingActive)) && (remainingVertices = polygonVertexCount, vertexPtrCursor = polygonList, 0 < polygonVertexCount)) {
    do {
      _gleVPFlipColors(glContext,*vertexPtrCursor,1,cullResultThenBackFacing);
      remainingVertices = remainingVertices + -1;
      vertexPtrCursor = vertexPtrCursor + 1;
    } while (remainingVertices != 0);
  }
  if (cullResultThenBackFacing == 0) {
    facePolygonMode = *(ushort *)(glContext + 0x34d0);
  }
  else {
    facePolygonMode = *(ushort *)(glContext + 0x34d2);
  }
  forwardedFloatArg1 = (double)_gleFeedbackPolygonPtr(glContext,polygonList,polygonVertexCount,facePolygonMode - 0x1b00);
  previousBackFacing = cullResultThenBackFacing;
  goto joined_r0x000ed1dc;
}

/* _gleFeedbackQuadStripFunc_body @ 0xed3c8 (1396 bytes) */
void _gleFeedbackQuadStripFunc_body(glContext)
  int glContext;
{
  char cullEnabled;
  ushort facePolygonMode;
  bool fixedFunctionPath;
  bool facingChanged;
  bool lightingActive;
  bool twoSidedLighting;
  uint quadStartThenRunStart;
  undefined4 bufferEnd;
  uint clipFlagsThenRunStartOrNextQuadStart;
  int cullResultThenBackFacing;
  uint *oldPolygonListThenVertexPtrCursor;
  code *lightingHook;
  int previousBackFacingThenRemainingVertices;
  uint *spareList;
  uint nextQuadStart;
  uint vertexCountThenLastQuadStart;
  int runVertexCount;
  int polygonVertexCount;
  uint *newPolygonList;
  uint *polygonList;
  uint vertexCursor;
  double forwardedFloatArg1;
  double f1AfterCall;
  double f1AfterCall1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  int backFacing;
  int clipCount [3];
  
  previousBackFacingThenRemainingVertices = -1;
  fixedFunctionPath = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    fixedFunctionPath = true;
  }
  fixedFunctionPath = !fixedFunctionPath;
  lightingActive = false;
  if ((fixedFunctionPath) && (*(char *)(glContext + 0x30aa) != '\0')) {
    lightingActive = true;
  }
  twoSidedLighting = false;
  if (((fixedFunctionPath) && (*(char *)(glContext + 0x30aa) != '\0')) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  cullEnabled = *(char *)(glContext + 0x4fe0);
  vertexCursor = *(uint *)(glContext + 0x4854);
  if (((int)*(short *)(glContext + 0x487c) != 0) &&
     (vertexCountThenLastQuadStart = (*(int *)(glContext + 0x4858) - vertexCursor) / (uint)(int)*(short *)(glContext + 0x487c),
     3 < (int)vertexCountThenLastQuadStart)) {
    if (fixedFunctionPath) {
      clipFlagsThenRunStartOrNextQuadStart = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCountThenLastQuadStart);
    }
    else {
      clipFlagsThenRunStartOrNextQuadStart = _gleVPEmulate(glContext,vertexCountThenLastQuadStart);
    }
    if ((clipFlagsThenRunStartOrNextQuadStart & 0xff00) == 0) {
      if (fixedFunctionPath) {
        if (*(char *)(glContext + 0x53e4) != '\0') {
          (**(code **)(glContext + 0x53dc))(glContext,vertexCursor,vertexCountThenLastQuadStart);
        }
        if (*(char *)(glContext + 0x50b4) != '\0') {
          (**(code **)(glContext + 0x5064))(glContext,vertexCursor,vertexCountThenLastQuadStart);
        }
        if ((lightingActive) || (*(char *)(glContext + 0x53e6) != '\0')) {
          (**(code **)(glContext + 0x5068))(glContext,vertexCursor,vertexCountThenLastQuadStart);
        }
        if (*(char *)(glContext + 0x53e5) != '\0') {
          (**(code **)(glContext + 0x53e0))(glContext,vertexCursor,vertexCountThenLastQuadStart);
        }
      }
      else {
        vertexCursor = *(uint *)(glContext + 0x4864);
      }
      if (((clipFlagsThenRunStartOrNextQuadStart & 0xff) != 0) || (*(char *)(glContext + 0x4e18) != '\0')) {
        facingChanged = false;
        forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCountThenLastQuadStart, 0);
        polygonList = *(uint **)(glContext + 0x4870);
        spareList = *(uint **)(glContext + 0x4874);
        quadStartThenRunStart = vertexCursor;
joined_r0x000ed748:
        do {
          if ((vertexCursor + vertexCountThenLastQuadStart * 0x100) - 0x400 < quadStartThenRunStart) {
            return;
          }
          nextQuadStart = quadStartThenRunStart + 0x200;
          polygonList[1] = quadStartThenRunStart + 0x100;
          polygonList[2] = quadStartThenRunStart + 0x300;
          *polygonList = quadStartThenRunStart;
          polygonList[3] = nextQuadStart;
          if (fixedFunctionPath) {
            bufferEnd = *(undefined4 *)(glContext + 0x485c);
          }
          else {
            bufferEnd = *(undefined4 *)(glContext + 0x4854);
          }
          *(undefined4 *)(glContext + 0x4858) = bufferEnd;
          oldPolygonListThenVertexPtrCursor = spareList;
          polygonVertexCount = 4;
          newPolygonList = polygonList;
          quadStartThenRunStart = nextQuadStart;
        } while ((*(char *)(glContext + 0x4e18) != '\0') &&
                (forwardedFloatArg1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,4,spareList,clipCount,forwardedFloatArg1,incomingFpr2,
                                                    incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                    incomingStackWord_ffffff78,incomingStackWord_ffffff80),
                oldPolygonListThenVertexPtrCursor = polygonList, polygonVertexCount = clipCount[0], newPolygonList = spareList, clipCount[0] == 0));
        spareList = oldPolygonListThenVertexPtrCursor;
        polygonList = newPolygonList;
        if ((clipFlagsThenRunStartOrNextQuadStart & 0xff) != 0) goto code_r0x000ed7cc;
        goto cullTestPolygon;
      }
      forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCountThenLastQuadStart, 0);
      if (cullEnabled == '\0') {
        if (lightingActive) {
          (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,vertexCountThenLastQuadStart);
        }
        _gleFeedbackQuadStrip(glContext,vertexCursor,vertexCountThenLastQuadStart,*(ushort *)(glContext + 0x34d0) - 0x1b00);
      }
      else {
        vertexCountThenLastQuadStart = (vertexCursor + vertexCountThenLastQuadStart * 0x100) - 0x400;
        do {
          facingChanged = false;
          runVertexCount = 0;
          clipFlagsThenRunStartOrNextQuadStart = vertexCursor;
          do {
            while( true ) {
              quadStartThenRunStart = clipFlagsThenRunStartOrNextQuadStart;
              if (vertexCountThenLastQuadStart < vertexCursor) goto flushRunVertices;
              clipFlagsThenRunStartOrNextQuadStart = vertexCursor + 0x200;
              cullResultThenBackFacing = ((undefined4 (*)())_gleCullQuad)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x300,clipFlagsThenRunStartOrNextQuadStart,&backFacing,
                                    forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                    incomingStackWord_ffffff78,incomingStackWord_ffffff80,incomingStackWord_ffffff88);
              forwardedFloatArg1 = f1AfterCall;
              if (cullResultThenBackFacing != 0) break;
              if (previousBackFacingThenRemainingVertices != backFacing) {
                facingChanged = true;
              }
              if ((facingChanged) && (0 < runVertexCount)) goto flushRunVertices;
              runVertexCount = runVertexCount + 2;
              previousBackFacingThenRemainingVertices = backFacing;
              vertexCursor = clipFlagsThenRunStartOrNextQuadStart;
              clipFlagsThenRunStartOrNextQuadStart = quadStartThenRunStart;
            }
            vertexCursor = clipFlagsThenRunStartOrNextQuadStart;
          } while (runVertexCount < 1);
flushRunVertices:
          runVertexCount = runVertexCount + 2;
          if (3 < runVertexCount) {
            if (twoSidedLighting) {
              if (facingChanged) {
                clipFlagsThenRunStartOrNextQuadStart = quadStartThenRunStart;
                do {
                  *(byte *)(clipFlagsThenRunStartOrNextQuadStart + 0x7e) = *(byte *)(clipFlagsThenRunStartOrNextQuadStart + 0x7e) | 6;
                  clipFlagsThenRunStartOrNextQuadStart = clipFlagsThenRunStartOrNextQuadStart + 0x100;
                } while ((int)clipFlagsThenRunStartOrNextQuadStart <= (int)(quadStartThenRunStart + 0x100));
              }
              lightingHook = *(code **)(previousBackFacingThenRemainingVertices * 4 + glContext + 0x4de8);
lightRunVertices:
              (*lightingHook)(glContext,quadStartThenRunStart,runVertexCount);
            }
            else if (lightingActive) {
              lightingHook = *(code **)(glContext + 0x4de8);
              goto lightRunVertices;
            }
            if ((!fixedFunctionPath) && (lightingActive)) {
              _gleVPFlipColors(glContext,quadStartThenRunStart,runVertexCount,previousBackFacingThenRemainingVertices);
            }
            if (previousBackFacingThenRemainingVertices == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFloatArg1 = (double)_gleFeedbackQuadStrip(glContext,quadStartThenRunStart,runVertexCount,facePolygonMode - 0x1b00);
          }
        } while (vertexCursor <= vertexCountThenLastQuadStart);
      }
    }
  }
  return;
code_r0x000ed7cc:
  forwardedFloatArg1 = (double)_gleClipPoly(glContext,newPolygonList,polygonVertexCount,clipFlagsThenRunStartOrNextQuadStart & 0xff,oldPolygonListThenVertexPtrCursor,clipCount,1);
  if (clipCount[0] == 0) goto joined_r0x000ed748;
  if (0 < clipCount[0]) {
    spareList = newPolygonList;
    polygonVertexCount = clipCount[0];
    polygonList = oldPolygonListThenVertexPtrCursor;
  }
cullTestPolygon:
  if ((cullEnabled != '\0') &&
     (cullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,polygonVertexCount,&backFacing), forwardedFloatArg1 = f1AfterCall1,
     cullResultThenBackFacing != 0)) goto joined_r0x000ed748;
  cullResultThenBackFacing = backFacing;
  if (previousBackFacingThenRemainingVertices != backFacing) {
    facingChanged = true;
  }
  if (twoSidedLighting) {
    if (facingChanged) {
      oldPolygonListThenVertexPtrCursor = polygonList;
      previousBackFacingThenRemainingVertices = polygonVertexCount;
      if (0 < polygonVertexCount) {
        do {
          *(byte *)(*oldPolygonListThenVertexPtrCursor + 0x7e) = *(byte *)(*oldPolygonListThenVertexPtrCursor + 0x7e) | 6;
          previousBackFacingThenRemainingVertices = previousBackFacingThenRemainingVertices + -1;
          oldPolygonListThenVertexPtrCursor = oldPolygonListThenVertexPtrCursor + 1;
        } while (previousBackFacingThenRemainingVertices != 0);
      }
      facingChanged = false;
    }
    lightingHook = *(code **)(backFacing * 4 + glContext + 0x4df0);
  }
  else {
    if (!lightingActive) goto flipVertexProgramColors;
    lightingHook = *(code **)(glContext + 0x4df0);
  }
  (*lightingHook)(glContext,polygonList,polygonVertexCount);
flipVertexProgramColors:
  if (((!fixedFunctionPath) && (lightingActive)) && (oldPolygonListThenVertexPtrCursor = polygonList, previousBackFacingThenRemainingVertices = polygonVertexCount, 0 < polygonVertexCount)) {
    do {
      _gleVPFlipColors(glContext,*oldPolygonListThenVertexPtrCursor,1,cullResultThenBackFacing);
      previousBackFacingThenRemainingVertices = previousBackFacingThenRemainingVertices + -1;
      oldPolygonListThenVertexPtrCursor = oldPolygonListThenVertexPtrCursor + 1;
    } while (previousBackFacingThenRemainingVertices != 0);
  }
  if (cullResultThenBackFacing == 0) {
    facePolygonMode = *(ushort *)(glContext + 0x34d0);
  }
  else {
    facePolygonMode = *(ushort *)(glContext + 0x34d2);
  }
  forwardedFloatArg1 = (double)_gleFeedbackPolygonPtr(glContext,polygonList,polygonVertexCount,facePolygonMode - 0x1b00);
  previousBackFacingThenRemainingVertices = cullResultThenBackFacing;
  goto joined_r0x000ed748;
}

/* _gleRenderSmoothPolygonFunc_body @ 0xed940 (956 bytes) */
void _gleRenderSmoothPolygonFunc_body(glContext)
  int glContext;
{
  bool lightingEnabled;
  bool texturingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  int *polygonListCursor;
  int *clipOutputList;
  int texEnableBitsThenCullResult;
  int remainingThenCullResult;
  int polygonModeIndex;
  uint batchClipCodes;
  undefined4 planeClipRan;
  code *faceLightFunc;
  code *drawPolygonFunc;
  int *spareList;
  int *polygonList;
  int *polygonVertices;
  int polygonVertexCount;
  double f1AfterCall;
  double f1AfterHookCall;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  int clippedVertexCount;
  int backFacing [4];
  
  backFacing[0] = 0;
  texEnableBitsThenCullResult = _gleTexEnableBits(glContext);
  twoSidedLighting = false;
  lightingEnabled = (int)-(uint)*(byte *)(glContext + 0x30aa) < 0;
  if ((lightingEnabled) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  polygonVertices = *(int **)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  polygonVertexCount = *(int *)(glContext + 0x4858) - (int)polygonVertices >> 8;
  if (polygonVertexCount < 3) {
    return;
  }
  batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,polygonVertices,polygonVertexCount);
  if ((batchClipCodes & 0xff00) != 0) {
    return;
  }
  texturingEnabled = texEnableBitsThenCullResult != 0;
  f1AfterHookCall = f1AfterCall;
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
    f1AfterHookCall = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, polygonVertices, polygonVertexCount);
  }
  if (*(char *)(glContext + 0x50b4) != '\0') {
    f1AfterHookCall = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, polygonVertices, polygonVertexCount);
  }
  if (lightingEnabled) {
applyLightingTexturingHook:
    f1AfterHookCall = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, polygonVertices, polygonVertexCount);
applyTexturingHook:
    if ((texturingEnabled) && (*(char *)(glContext + 0x53e5) != '\0')) {
      f1AfterHookCall = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, polygonVertices, polygonVertexCount);
    }
  }
  else if (texturingEnabled) {
    if (*(char *)(glContext + 0x53e6) != '\0') goto applyLightingTexturingHook;
    goto applyTexturingHook;
  }
  if (((batchClipCodes & 0xff) != 0) || (*(char *)(glContext + 0x4e18) != '\0')) {
    if (texturingEnabled) {
      f1AfterHookCall = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, polygonVertices, polygonVertexCount, 0);
    }
    polygonList = *(int **)(glContext + 0x4870);
    spareList = *(int **)(glContext + 0x4874);
    polygonListCursor = polygonList;
    remainingThenCullResult = polygonVertexCount;
    if (0 < polygonVertexCount) {
      do {
        *polygonListCursor = (int)polygonVertices;
        polygonVertices = polygonVertices + 0x40;
        remainingThenCullResult = remainingThenCullResult + -1;
        polygonListCursor = polygonListCursor + 1;
      } while (remainingThenCullResult != 0);
    }
    planeClipRan = 0;
    clipOutputList = spareList;
    if (*(char *)(glContext + 0x4e18) != '\0') {
      ((double (*)())_gleClipPolyPlane)(glContext,polygonList,polygonVertexCount,spareList,&clippedVertexCount,f1AfterHookCall,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,
                        incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,incomingStackWord_ffffff90);
      if (clippedVertexCount == 0) {
        return;
      }
      planeClipRan = 1;
      clipOutputList = polygonList;
      polygonVertexCount = clippedVertexCount;
      polygonList = spareList;
    }
    polygonVertices = polygonList;
    if ((batchClipCodes & 0xff) != 0) {
      _gleClipPoly(glContext,polygonList,polygonVertexCount,batchClipCodes & 0xff,clipOutputList,&clippedVertexCount,planeClipRan);
      if (clippedVertexCount == 0) {
        return;
      }
      if (0 < clippedVertexCount) {
        polygonVertexCount = clippedVertexCount;
        polygonVertices = clipOutputList;
      }
    }
    if ((faceTestNeeded != '\0') &&
       (remainingThenCullResult = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonVertices,polygonVertexCount,backFacing), remainingThenCullResult != 0)) {
      return;
    }
    if (twoSidedLighting) {
      faceLightFunc = *(code **)(backFacing[0] * 4 + glContext + 0x4df0);
lightClippedPolygon:
      (*faceLightFunc)(glContext,polygonVertices,polygonVertexCount);
    }
    else if (lightingEnabled) {
      faceLightFunc = *(code **)(glContext + 0x4df0);
      goto lightClippedPolygon;
    }
    if (backFacing[0] == 0) {
      facePolygonMode = *(ushort *)(glContext + 0x34d0);
    }
    else {
      facePolygonMode = *(ushort *)(glContext + 0x34d2);
    }
    polygonModeIndex = facePolygonMode - 0x1b00;
    if ((*(char *)(glContext + 0x4a18) != '\0') && (polygonModeIndex == 1)) {
      polygonModeIndex = 3;
    }
    drawPolygonFunc = *(code **)(glContext + 0x46e0);
    goto drawPolygon;
  }
  if ((faceTestNeeded != '\0') &&
     (texEnableBitsThenCullResult = ((int (*)())_gleCullPolygonStack)(glContext,polygonVertices,polygonVertexCount,0,backFacing), texEnableBitsThenCullResult != 0)) {
    return;
  }
  if (texturingEnabled) {
    (**(code **)(glContext + 0x506c))(glContext,polygonVertices,polygonVertexCount,0);
  }
  if (twoSidedLighting) {
    faceLightFunc = *(code **)(backFacing[0] * 4 + glContext + 0x4de8);
lightRunVertices:
    (*faceLightFunc)(glContext,polygonVertices,polygonVertexCount);
  }
  else if (lightingEnabled) {
    faceLightFunc = *(code **)(glContext + 0x4de8);
    goto lightRunVertices;
  }
  if (backFacing[0] == 0) {
    facePolygonMode = *(ushort *)(glContext + 0x34d0);
  }
  else {
    facePolygonMode = *(ushort *)(glContext + 0x34d2);
  }
  polygonModeIndex = facePolygonMode - 0x1b00;
  if ((*(char *)(glContext + 0x4a18) != '\0') && (polygonModeIndex == 1)) {
    polygonModeIndex = 3;
  }
  drawPolygonFunc = *(code **)(glContext + 0x46c0);
drawPolygon:
  (*drawPolygonFunc)(*(undefined4 *)(glContext + 0x4688),polygonVertices,polygonVertexCount,polygonModeIndex);
  return;
}

/* _gleRenderFlatPolygonFunc_body @ 0xedd00 (984 bytes) */
void _gleRenderFlatPolygonFunc_body(glContext)
  int glContext;
{
  bool lightingEnabled;
  bool texturingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  int *polygonListCursor;
  int *clipOutputList;
  int texEnableBitsThenCullResultThenRemaining;
  int polygonModeIndex;
  int lightFuncTableOffset;
  uint batchClipCodes;
  undefined4 computeClipCodes;
  code *drawPolygonFunc;
  int *spareList;
  char lightingPending;
  int *polygonList;
  int *polygonVertices;
  int polygonVertexCount;
  double f1AfterCall;
  double lastCalleeF1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  int clippedVertexCount;
  int backFacing [3];
  
  backFacing[0] = 0;
  texEnableBitsThenCullResultThenRemaining = _gleTexEnableBits(glContext);
  lightingPending = *(char *)(glContext + 0x30aa);
  twoSidedLighting = false;
  lightingEnabled = lightingPending != '\0';
  if ((lightingEnabled) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  polygonVertices = *(int **)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  polygonVertexCount = *(int *)(glContext + 0x4858) - (int)polygonVertices >> 8;
  if ((2 < polygonVertexCount) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,polygonVertices,polygonVertexCount), (batchClipCodes & 0xff00) == 0)) {
    texturingEnabled = texEnableBitsThenCullResultThenRemaining != 0;
    lastCalleeF1 = f1AfterCall;
    if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, polygonVertices, polygonVertexCount);
    }
    if (*(char *)(glContext + 0x50b4) != '\0') {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, polygonVertices, polygonVertexCount);
    }
    if (texturingEnabled) {
      if (*(char *)(glContext + 0x53e6) != '\0') {
        lightingPending = '\0';
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, polygonVertices, polygonVertexCount);
      }
      if (*(char *)(glContext + 0x53e5) != '\0') {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, polygonVertices, polygonVertexCount);
      }
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if ((faceTestNeeded != '\0') &&
         (texEnableBitsThenCullResultThenRemaining = ((int (*)())_gleCullPolygonStack)(glContext,polygonVertices,polygonVertexCount,0,backFacing), texEnableBitsThenCullResultThenRemaining != 0)) {
        return;
      }
      if (texturingEnabled) {
        (**(code **)(glContext + 0x506c))(glContext,polygonVertices,polygonVertexCount,0);
      }
      if (lightingPending != '\0') {
        (**(code **)(glContext + 0x5068))(glContext,polygonVertices,1);
      }
      if (lightingEnabled) {
        lightFuncTableOffset = 0x4de0;
        if (twoSidedLighting) {
          lightFuncTableOffset = backFacing[0] * 4 + 0x4de0;
        }
        (**(code **)(glContext + lightFuncTableOffset + 8))(glContext,polygonVertices,1);
      }
      if (backFacing[0] == 0) {
        facePolygonMode = *(ushort *)(glContext + 0x34d0);
      }
      else {
        facePolygonMode = *(ushort *)(glContext + 0x34d2);
      }
      polygonModeIndex = facePolygonMode - 0x1b00;
      if ((*(char *)(glContext + 0x4a18) != '\0') && (polygonModeIndex == 1)) {
        polygonModeIndex = 3;
      }
      drawPolygonFunc = *(code **)(glContext + 0x46c0);
    }
    else {
      if (texturingEnabled) {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, polygonVertices, polygonVertexCount, 0);
      }
      polygonList = *(int **)(glContext + 0x4870);
      spareList = *(int **)(glContext + 0x4874);
      polygonListCursor = polygonList;
      texEnableBitsThenCullResultThenRemaining = polygonVertexCount;
      if (0 < polygonVertexCount) {
        do {
          *polygonListCursor = (int)polygonVertices;
          polygonVertices = polygonVertices + 0x40;
          texEnableBitsThenCullResultThenRemaining = texEnableBitsThenCullResultThenRemaining + -1;
          polygonListCursor = polygonListCursor + 1;
        } while (texEnableBitsThenCullResultThenRemaining != 0);
      }
      computeClipCodes = 0;
      clipOutputList = spareList;
      if (*(char *)(glContext + 0x4e18) != '\0') {
        ((double (*)())_gleClipPolyPlane)(glContext,polygonList,polygonVertexCount,spareList,&clippedVertexCount,lastCalleeF1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,
                          incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,incomingStackWord_ffffff90);
        if (clippedVertexCount == 0) {
          return;
        }
        computeClipCodes = 1;
        clipOutputList = polygonList;
        polygonVertexCount = clippedVertexCount;
        polygonList = spareList;
      }
      polygonVertices = polygonList;
      if ((batchClipCodes & 0xff) != 0) {
        _gleClipPoly(glContext,polygonList,polygonVertexCount,batchClipCodes & 0xff,clipOutputList,&clippedVertexCount,computeClipCodes);
        if (clippedVertexCount == 0) {
          return;
        }
        if (0 < clippedVertexCount) {
          polygonVertexCount = clippedVertexCount;
          polygonVertices = clipOutputList;
        }
      }
      if ((faceTestNeeded != '\0') &&
         (texEnableBitsThenCullResultThenRemaining = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonVertices,polygonVertexCount,backFacing), texEnableBitsThenCullResultThenRemaining != 0)) {
        return;
      }
      if (lightingPending != '\0') {
        (**(code **)(glContext + 0x5068))(glContext,*polygonVertices,1);
      }
      if (lightingEnabled) {
        lightFuncTableOffset = 0x4de0;
        if (twoSidedLighting) {
          lightFuncTableOffset = backFacing[0] * 4 + 0x4de0;
        }
        (**(code **)(glContext + lightFuncTableOffset + 8))(glContext,*polygonVertices,1);
      }
      if (backFacing[0] == 0) {
        facePolygonMode = *(ushort *)(glContext + 0x34d0);
      }
      else {
        facePolygonMode = *(ushort *)(glContext + 0x34d2);
      }
      polygonModeIndex = facePolygonMode - 0x1b00;
      if ((*(char *)(glContext + 0x4a18) != '\0') && (polygonModeIndex == 1)) {
        polygonModeIndex = 3;
      }
      drawPolygonFunc = *(code **)(glContext + 0x46e0);
    }
    (*drawPolygonFunc)(*(undefined4 *)(glContext + 0x4688),polygonVertices,polygonVertexCount,polygonModeIndex);
  }
  return;
}

/* _gleRenderSmoothTrianglesFunc_body @ 0xee104 (1140 bytes) */
void _gleRenderSmoothTrianglesFunc_body(glContext)
  int glContext;
{
  bool facingChanged;
  bool texturingEnabled;
  bool lightingActive;
  byte lightingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  uint *newPolygonList;
  int texEnableBitsThenRunCountThenCullResultThenBackFacing;
  uint lastTriangleStart;
  uint batchClipCodes;
  code *lightingFunc;
  int previousBackFacingThenPolygonVertexCount;
  uint *spareList;
  uint *oldPolygonList;
  uint *polygonList;
  uint runStart;
  uint vertexCursor;
  uint nextRunStartThenLastTriangleStart;
  int cullResult;
  int vertexCount;
  double f1AfterCall;
  double forwardedFloatArg1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  int backFacing;
  int clipCount [3];
  
  previousBackFacingThenPolygonVertexCount = -1;
  texEnableBitsThenRunCountThenCullResultThenBackFacing = _gleTexEnableBits(glContext);
  lightingEnabled = *(byte *)(glContext + 0x30aa);
  twoSidedLighting = false;
  if ((lightingEnabled != 0) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(uint *)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = (int)(*(int *)(glContext + 0x4858) - vertexCursor) >> 8;
  if (vertexCount < 3) {
    return;
  }
  batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount);
  if ((batchClipCodes & 0xff00) != 0) {
    return;
  }
  texturingEnabled = texEnableBitsThenRunCountThenCullResultThenBackFacing != 0;
  forwardedFloatArg1 = f1AfterCall;
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
  }
  if (*(char *)(glContext + 0x50b4) != '\0') {
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
  }
  lightingActive = (int)-(uint)lightingEnabled < 0;
  if (lightingActive) {
applyLightingTexturingHook:
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
  }
  else {
    if (!texturingEnabled) goto chooseClippedOrUnclippedDraw;
    if (*(char *)(glContext + 0x53e6) != '\0') goto applyLightingTexturingHook;
  }
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e5) != '\0')) {
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
  }
chooseClippedOrUnclippedDraw:
  if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
    if (texturingEnabled) {
      forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
    }
    if (faceTestNeeded == '\0') {
      if (lightingActive) {
        (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,vertexCount);
      }
      (**(code **)(glContext + 0x46c4))
                (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCount,
                 *(ushort *)(glContext + 0x34d0) - 0x1b00);
    }
    else {
      lastTriangleStart = (vertexCursor + vertexCount * 0x100) - 0x300;
      do {
        facingChanged = false;
        texEnableBitsThenRunCountThenCullResultThenBackFacing = 0;
        runStart = vertexCursor;
        nextRunStartThenLastTriangleStart = vertexCursor;
        if (vertexCursor <= lastTriangleStart) {
          do {
            cullResult = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x200,0,&backFacing,
                                      forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                      incomingStackWord_ffffff88,incomingStackWord_ffffff90);
            forwardedFloatArg1 = forwardedFloatArg1;
            if (cullResult == 0) {
              if (previousBackFacingThenPolygonVertexCount != backFacing) {
                facingChanged = true;
              }
              if ((facingChanged) && (nextRunStartThenLastTriangleStart = vertexCursor, 0 < texEnableBitsThenRunCountThenCullResultThenBackFacing)) break;
              texEnableBitsThenRunCountThenCullResultThenBackFacing = texEnableBitsThenRunCountThenCullResultThenBackFacing + 3;
              previousBackFacingThenPolygonVertexCount = backFacing;
              nextRunStartThenLastTriangleStart = runStart;
            }
            else {
              nextRunStartThenLastTriangleStart = vertexCursor + 0x300;
              if (0 < texEnableBitsThenRunCountThenCullResultThenBackFacing) break;
            }
            vertexCursor = vertexCursor + 0x300;
            runStart = nextRunStartThenLastTriangleStart;
            nextRunStartThenLastTriangleStart = vertexCursor;
          } while (vertexCursor <= lastTriangleStart);
          if (2 < texEnableBitsThenRunCountThenCullResultThenBackFacing) {
            if (twoSidedLighting) {
              lightingFunc = *(code **)(previousBackFacingThenPolygonVertexCount * 4 + glContext + 0x4de8);
lightRunVertices:
              (*lightingFunc)(glContext,runStart,texEnableBitsThenRunCountThenCullResultThenBackFacing);
            }
            else if (lightingActive) {
              lightingFunc = *(code **)(glContext + 0x4de8);
              goto lightRunVertices;
            }
            if (previousBackFacingThenPolygonVertexCount == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46c4))
                                       (*(undefined4 *)(glContext + 0x4688), runStart, texEnableBitsThenRunCountThenCullResultThenBackFacing, facePolygonMode - 0x1b00);
          }
        }
        vertexCursor = nextRunStartThenLastTriangleStart;
      } while (nextRunStartThenLastTriangleStart <= lastTriangleStart);
    }
  }
  else {
    if (texturingEnabled) {
      forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
    }
    polygonList = *(uint **)(glContext + 0x4870);
    spareList = *(uint **)(glContext + 0x4874);
    nextRunStartThenLastTriangleStart = (vertexCursor + vertexCount * 0x100) - 0x300;
    if (vertexCursor <= nextRunStartThenLastTriangleStart) {
      do {
        polygonList[1] = vertexCursor + 0x100;
        polygonList[2] = vertexCursor + 0x200;
        *polygonList = vertexCursor;
        *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
        oldPolygonList = spareList;
        newPolygonList = polygonList;
        previousBackFacingThenPolygonVertexCount = 3;
        if ((*(char *)(glContext + 0x4e18) == '\0') ||
           (forwardedFloatArg1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clipCount,forwardedFloatArg1,incomingFpr2,incomingFpr3
                                               ,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,
                                               incomingStackWord_ffffff90), oldPolygonList = polygonList,
           newPolygonList = spareList, previousBackFacingThenPolygonVertexCount = clipCount[0], clipCount[0] != 0)) {
          polygonList = newPolygonList;
          spareList = oldPolygonList;
          if ((batchClipCodes & 0xff) != 0) {
            forwardedFloatArg1 = (double)_gleClipPoly(glContext,polygonList,previousBackFacingThenPolygonVertexCount,batchClipCodes & 0xff,oldPolygonList,clipCount,1);
            if (clipCount[0] == 0) goto nextTriangle;
            if (0 < clipCount[0]) {
              spareList = polygonList;
              polygonList = oldPolygonList;
              previousBackFacingThenPolygonVertexCount = clipCount[0];
            }
          }
          if ((faceTestNeeded == '\0') ||
             (texEnableBitsThenRunCountThenCullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,previousBackFacingThenPolygonVertexCount,&backFacing),
             forwardedFloatArg1 = f1AfterCall2, texEnableBitsThenRunCountThenCullResultThenBackFacing == 0)) {
            texEnableBitsThenRunCountThenCullResultThenBackFacing = backFacing;
            if (twoSidedLighting) {
              lightingFunc = *(code **)(backFacing * 4 + glContext + 0x4df0);
lightClippedPolygon:
              (*lightingFunc)(glContext,polygonList,previousBackFacingThenPolygonVertexCount);
            }
            else if (lightingActive) {
              lightingFunc = *(code **)(glContext + 0x4df0);
              goto lightClippedPolygon;
            }
            if (texEnableBitsThenRunCountThenCullResultThenBackFacing == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                       (*(undefined4 *)(glContext + 0x4688), polygonList, previousBackFacingThenPolygonVertexCount, facePolygonMode - 0x1b00);
          }
        }
nextTriangle:
        vertexCursor = vertexCursor + 0x300;
      } while (vertexCursor <= nextRunStartThenLastTriangleStart);
    }
  }
  return;
}

/* _gleRenderFlatTrianglesFunc_body @ 0xee57c (1312 bytes) */
void _gleRenderFlatTrianglesFunc_body(glContext)
  int glContext;
{
  bool lightingEnabled;
  bool facingChanged;
  bool texturingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  uint *nextPolygonList;
  int texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount;
  uint batchClipCodesThenLastTriangleStart;
  int runLightVertex;
  int runFacing;
  int batchEnd;
  int lightedVertices;
  uint *spareList;
  uint *nextSpareList;
  int runLightedVertices;
  char lightingPending;
  uint runStart;
  uint *polygonList;
  int vertexCount;
  int lightFuncIndex;
  int cullResult;
  uint triangleCursor;
  uint resumeCursorThenTriangleThirdVertex;
  double f1AfterCall;
  double forwardedFpr1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clippedCount [6];
  
  runFacing = -1;
  texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount = _gleTexEnableBits(glContext);
  lightingPending = *(char *)(glContext + 0x30aa);
  twoSidedLighting = false;
  lightingEnabled = lightingPending != '\0';
  if ((lightingEnabled) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  triangleCursor = *(uint *)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = (int)(*(int *)(glContext + 0x4858) - triangleCursor) >> 8;
  if ((2 < vertexCount) &&
     (batchClipCodesThenLastTriangleStart = (**(code **)(glContext + 0x5060))(glContext,triangleCursor,vertexCount), (batchClipCodesThenLastTriangleStart & 0xff00) == 0)) {
    texturingEnabled = texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount != 0;
    forwardedFpr1 = f1AfterCall;
    if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, triangleCursor, vertexCount);
    }
    if (*(char *)(glContext + 0x50b4) != '\0') {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, triangleCursor, vertexCount);
    }
    if (texturingEnabled) {
      if (*(char *)(glContext + 0x53e6) != '\0') {
        lightingPending = '\0';
        forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, triangleCursor, vertexCount);
      }
      if (*(char *)(glContext + 0x53e5) != '\0') {
        forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, triangleCursor, vertexCount);
      }
    }
    if (((batchClipCodesThenLastTriangleStart & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (texturingEnabled) {
        forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, triangleCursor, vertexCount, 0);
      }
      if (faceTestNeeded == '\0') {
        if (lightingEnabled) {
          lightedVertices = 0;
          if (-1 < vertexCount + -3) {
            texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount = triangleCursor + 0x200;
            do {
              if (lightingPending != '\0') {
                (**(code **)(glContext + 0x5068))(glContext,texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount,1);
              }
              lightedVertices = lightedVertices + 3;
              (**(code **)(glContext + 0x4de8))(glContext,texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount,1);
              texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount = texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount + 0x300;
            } while (lightedVertices <= vertexCount + -3);
          }
        }
        (**(code **)(glContext + 0x46c4))
                  (*(undefined4 *)(glContext + 0x4688),triangleCursor,vertexCount,
                   *(ushort *)(glContext + 0x34d0) - 0x1b00);
      }
      else {
        batchClipCodesThenLastTriangleStart = (triangleCursor + vertexCount * 0x100) - 0x300;
        do {
          texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount = 0;
          facingChanged = false;
          runStart = triangleCursor;
          resumeCursorThenTriangleThirdVertex = triangleCursor;
          if (triangleCursor <= batchClipCodesThenLastTriangleStart) {
            do {
              cullResult = ((undefined4 (*)())_gleCullTriangle)(glContext,triangleCursor,triangleCursor + 0x100,triangleCursor + 0x200,0,&backFacing,
                                        forwardedFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                        incomingStackWord_ffffff78,incomingStackWord_ffffff80);
              forwardedFpr1 = forwardedFpr1;
              if (cullResult == 0) {
                if (runFacing != backFacing) {
                  facingChanged = true;
                }
                if ((facingChanged) && (resumeCursorThenTriangleThirdVertex = triangleCursor, 0 < texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount)) break;
                texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount = texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount + 3;
                runFacing = backFacing;
                resumeCursorThenTriangleThirdVertex = runStart;
              }
              else {
                resumeCursorThenTriangleThirdVertex = triangleCursor + 0x300;
                if (0 < texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount) break;
              }
              triangleCursor = triangleCursor + 0x300;
              runStart = resumeCursorThenTriangleThirdVertex;
              resumeCursorThenTriangleThirdVertex = triangleCursor;
            } while (triangleCursor <= batchClipCodesThenLastTriangleStart);
            if (2 < texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount) {
              if (lightingEnabled) {
                lightFuncIndex = runFacing;
                if (!twoSidedLighting) {
                  lightFuncIndex = 0;
                }
                runLightedVertices = 0;
                if (-1 < texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount + -3) {
                  runLightVertex = runStart + 0x200;
                  do {
                    if (lightingPending != '\0') {
                      (**(code **)(glContext + 0x5068))(glContext,runLightVertex,1);
                    }
                    runLightedVertices = runLightedVertices + 3;
                    (**(code **)(lightFuncIndex * 4 + glContext + 0x4de8))(glContext,runLightVertex,1);
                    runLightVertex = runLightVertex + 0x300;
                  } while (runLightedVertices <= texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount + -3);
                }
              }
              if (runFacing == 0) {
                facePolygonMode = *(ushort *)(glContext + 0x34d0);
              }
              else {
                facePolygonMode = *(ushort *)(glContext + 0x34d2);
              }
              forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46c4))
                                         (*(undefined4 *)(glContext + 0x4688), runStart, texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount, facePolygonMode - 0x1b00);
            }
          }
          triangleCursor = resumeCursorThenTriangleThirdVertex;
        } while (resumeCursorThenTriangleThirdVertex <= batchClipCodesThenLastTriangleStart);
      }
    }
    else {
      if (texturingEnabled) {
        forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, triangleCursor, vertexCount, 0);
      }
      polygonList = *(uint **)(glContext + 0x4870);
      batchEnd = triangleCursor + vertexCount * 0x100;
      spareList = *(uint **)(glContext + 0x4874);
      for (; triangleCursor <= batchEnd - 0x300U; triangleCursor = triangleCursor + 0x300) {
        resumeCursorThenTriangleThirdVertex = triangleCursor + 0x200;
        polygonList[1] = triangleCursor + 0x100;
        *polygonList = triangleCursor;
        polygonList[2] = resumeCursorThenTriangleThirdVertex;
        *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
        nextSpareList = spareList;
        nextPolygonList = polygonList;
        texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount = 3;
        if ((*(char *)(glContext + 0x4e18) == '\0') ||
           (forwardedFpr1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clippedCount,forwardedFpr1,incomingFpr2,incomingFpr3
                                               ,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                               incomingStackWord_ffffff80), nextSpareList = polygonList,
           nextPolygonList = spareList, texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount = clippedCount[0], clippedCount[0] != 0)) {
          polygonList = nextPolygonList;
          spareList = nextSpareList;
          if ((batchClipCodesThenLastTriangleStart & 0xff) != 0) {
            forwardedFpr1 = (double)_gleClipPoly(glContext,polygonList,texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount,batchClipCodesThenLastTriangleStart & 0xff,nextSpareList,clippedCount,1);
            if (clippedCount[0] == 0) goto nextTriangle;
            if (0 < clippedCount[0]) {
              spareList = polygonList;
              polygonList = nextSpareList;
              texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount = clippedCount[0];
            }
          }
          if ((faceTestNeeded == '\0') ||
             (vertexCount = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount,&backFacing),
             forwardedFpr1 = f1AfterCall2, vertexCount == 0)) {
            if (lightingPending != '\0') {
              (**(code **)(glContext + 0x5068))(glContext,resumeCursorThenTriangleThirdVertex,1);
            }
            if (lightingEnabled) {
              vertexCount = 0x4de0;
              if (twoSidedLighting) {
                vertexCount = backFacing * 4 + 0x4de0;
              }
              (**(code **)(glContext + vertexCount + 8))(glContext,resumeCursorThenTriangleThirdVertex,1);
            }
            *(undefined8 *)(*polygonList + 0x30) = *(undefined8 *)(triangleCursor + 0x230);
            *(undefined8 *)(*polygonList + 0x38) = *(undefined8 *)(triangleCursor + 0x238);
            if (backFacing == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                       (*(undefined4 *)(glContext + 0x4688), polygonList, texEnableBitsThenLightVertexThenRunVertexCountThenPolygonVertexCount, facePolygonMode - 0x1b00);
          }
        }
nextTriangle: ;
      }
    }
  }
  return;
}

/* _gleRenderSmoothTriangleStripFunc_body @ 0xeeac8 (1412 bytes) */
void _gleRenderSmoothTriangleStripFunc_body(glContext)
  int glContext;
{
  bool facingChanged;
  bool texturingEnabled;
  bool lightingActive;
  byte lightingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  bool windingFlip;
  uint runStart;
  uint *newPolygonList;
  uint stripParityOrRunCursor;
  int texBitsOrRunCountOrBackFacing;
  uint parityCarry;
  uint batchClipCodes;
  int polygonCullResult;
  uint *oldListOrVertexPtrCursor;
  code *lightingFunc;
  uint runStartParityOrLastLimit;
  int *polygonScratch;
  int previousBackFacingOrRemaining;
  uint lastTriangleLimit;
  uint nextRunStart;
  uint *spareList;
  uint vertexCursor;
  uint nextVertex;
  uint *polygonVerts;
  int cullResultOrVertexCount;
  int vertexCount;
  double f1AfterCall;
  double forwardedFloatArg1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clipCount [4];
  
  previousBackFacingOrRemaining = -1;
  texBitsOrRunCountOrBackFacing = _gleTexEnableBits(glContext);
  lightingEnabled = *(byte *)(glContext + 0x30aa);
  twoSidedLighting = false;
  if ((lightingEnabled != 0) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(uint *)(glContext + 0x4854);
  runStartParityOrLastLimit = 0;
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = (int)(*(int *)(glContext + 0x4858) - vertexCursor) >> 8;
  if (vertexCount < 3) {
    return;
  }
  batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount);
  if ((batchClipCodes & 0xff00) != 0) {
    return;
  }
  texturingEnabled = texBitsOrRunCountOrBackFacing != 0;
  forwardedFloatArg1 = f1AfterCall;
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
  }
  if (*(char *)(glContext + 0x50b4) != '\0') {
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
  }
  lightingActive = (int)-(uint)lightingEnabled < 0;
  if (lightingActive) {
applyLightingTexturingHook:
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
  }
  else {
    if (!texturingEnabled) goto chooseClippedOrUnclippedDraw;
    if (*(char *)(glContext + 0x53e6) != '\0') goto applyLightingTexturingHook;
  }
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e5) != '\0')) {
    forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
  }
chooseClippedOrUnclippedDraw:
  if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
    if (texturingEnabled) {
      forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
    }
    if (faceTestNeeded == '\0') {
      if (lightingActive) {
        (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,vertexCount);
      }
      (**(code **)(glContext + 0x46cc))
                (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCount,
                 *(ushort *)(glContext + 0x34d0) - 0x1b00);
    }
    else {
      polygonScratch = *(int **)(glContext + 0x4870);
      lastTriangleLimit = (vertexCursor + vertexCount * 0x100) - 0x300;
      parityCarry = 0;
      do {
        facingChanged = false;
        texBitsOrRunCountOrBackFacing = 0;
        stripParityOrRunCursor = parityCarry;
        runStart = vertexCursor;
        while (parityCarry = stripParityOrRunCursor, vertexCursor <= lastTriangleLimit) {
          nextVertex = vertexCursor + 0x100;
          cullResultOrVertexCount = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,nextVertex,vertexCursor + 0x200,stripParityOrRunCursor,&backFacing,forwardedFloatArg1,
                                    incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                    incomingStackWord_ffffff80);
          forwardedFloatArg1 = f1AfterCall1;
          if (cullResultOrVertexCount == 0) {
            if (previousBackFacingOrRemaining != backFacing) {
              facingChanged = true;
            }
            if ((facingChanged) && (0 < texBitsOrRunCountOrBackFacing)) break;
            if (texBitsOrRunCountOrBackFacing == 0) {
              runStartParityOrLastLimit = stripParityOrRunCursor;
            }
            texBitsOrRunCountOrBackFacing = texBitsOrRunCountOrBackFacing + 1;
            previousBackFacingOrRemaining = backFacing;
            nextRunStart = runStart;
          }
          else {
            nextRunStart = nextVertex;
            parityCarry = stripParityOrRunCursor ^ 1;
            vertexCursor = nextVertex;
            if (0 < texBitsOrRunCountOrBackFacing) break;
          }
          stripParityOrRunCursor = stripParityOrRunCursor ^ 1;
          vertexCursor = nextVertex;
          runStart = nextRunStart;
        }
        cullResultOrVertexCount = texBitsOrRunCountOrBackFacing + 2;
        if (2 < cullResultOrVertexCount) {
          if (twoSidedLighting) {
            if (facingChanged) {
              stripParityOrRunCursor = runStart;
              do {
                *(byte *)(stripParityOrRunCursor + 0x7e) = *(byte *)(stripParityOrRunCursor + 0x7e) | 6;
                stripParityOrRunCursor = stripParityOrRunCursor + 0x100;
              } while ((int)stripParityOrRunCursor <= (int)(runStart + 0x100));
            }
            lightingFunc = *(code **)(previousBackFacingOrRemaining * 4 + glContext + 0x4de8);
lightRunVertices:
            (*lightingFunc)(glContext,runStart,cullResultOrVertexCount);
          }
          else if (lightingActive) {
            lightingFunc = *(code **)(glContext + 0x4de8);
            goto lightRunVertices;
          }
          stripParityOrRunCursor = runStart;
          if (runStartParityOrLastLimit != 0) {
            stripParityOrRunCursor = runStart + 0x100;
            *polygonScratch = runStart + 0x200;
            polygonScratch[2] = runStart;
            polygonScratch[1] = stripParityOrRunCursor;
            if (previousBackFacingOrRemaining != 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            cullResultOrVertexCount = texBitsOrRunCountOrBackFacing + 1;
            forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                       (*(undefined4 *)(glContext + 0x4688), polygonScratch, 3, facePolygonMode - 0x1b00);
            if (cullResultOrVertexCount < 3) goto nextStripTriangle;
          }
          if (previousBackFacingOrRemaining != 0) {
            facePolygonMode = *(ushort *)(glContext + 0x34d2);
          }
          else {
            facePolygonMode = *(ushort *)(glContext + 0x34d0);
          }
          forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46cc))
                                     (*(undefined4 *)(glContext + 0x4688), stripParityOrRunCursor, cullResultOrVertexCount, facePolygonMode - 0x1b00);
        }
nextStripTriangle: ;
      } while (vertexCursor <= lastTriangleLimit);
    }
  }
  else {
    if (texturingEnabled) {
      forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
    }
    facingChanged = false;
    runStartParityOrLastLimit = (vertexCursor + vertexCount * 0x100) - 0x300;
    spareList = *(uint **)(glContext + 0x4874);
    polygonVerts = *(uint **)(glContext + 0x4870);
    if (vertexCursor <= runStartParityOrLastLimit) {
      windingFlip = false;
      do {
        windingFlip = !windingFlip;
        if (windingFlip) {
          polygonVerts[2] = vertexCursor + 0x200;
          *polygonVerts = vertexCursor;
        }
        else {
          *polygonVerts = vertexCursor + 0x200;
          polygonVerts[2] = vertexCursor;
        }
        vertexCursor = vertexCursor + 0x100;
        polygonVerts[1] = vertexCursor;
        *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
        oldListOrVertexPtrCursor = spareList;
        newPolygonList = polygonVerts;
        cullResultOrVertexCount = 3;
        texBitsOrRunCountOrBackFacing = previousBackFacingOrRemaining;
        if ((*(char *)(glContext + 0x4e18) == '\0') ||
           (forwardedFloatArg1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonVerts,3,spareList,clipCount,forwardedFloatArg1,incomingFpr2,incomingFpr3
                                               ,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                               incomingStackWord_ffffff80), oldListOrVertexPtrCursor = polygonVerts,
           newPolygonList = spareList, cullResultOrVertexCount = clipCount[0], clipCount[0] != 0)) {
          polygonVerts = newPolygonList;
          spareList = oldListOrVertexPtrCursor;
          if ((batchClipCodes & 0xff) != 0) {
            forwardedFloatArg1 = (double)_gleClipPoly(glContext,polygonVerts,cullResultOrVertexCount,batchClipCodes & 0xff,oldListOrVertexPtrCursor,clipCount,1);
            if (clipCount[0] == 0) goto nextStripTriangleAfterClip;
            if (0 < clipCount[0]) {
              spareList = polygonVerts;
              polygonVerts = oldListOrVertexPtrCursor;
              cullResultOrVertexCount = clipCount[0];
            }
          }
          if ((faceTestNeeded == '\0') ||
             (polygonCullResult = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonVerts,cullResultOrVertexCount,&backFacing),
             forwardedFloatArg1 = f1AfterCall2, polygonCullResult == 0)) {
            texBitsOrRunCountOrBackFacing = backFacing;
            if (previousBackFacingOrRemaining != backFacing) {
              facingChanged = true;
            }
            if (twoSidedLighting) {
              if (facingChanged) {
                oldListOrVertexPtrCursor = polygonVerts;
                previousBackFacingOrRemaining = cullResultOrVertexCount;
                if (0 < cullResultOrVertexCount) {
                  do {
                    *(byte *)(*oldListOrVertexPtrCursor + 0x7e) = *(byte *)(*oldListOrVertexPtrCursor + 0x7e) | 6;
                    previousBackFacingOrRemaining = previousBackFacingOrRemaining + -1;
                    oldListOrVertexPtrCursor = oldListOrVertexPtrCursor + 1;
                  } while (previousBackFacingOrRemaining != 0);
                }
                facingChanged = false;
              }
              lightingFunc = *(code **)(backFacing * 4 + glContext + 0x4df0);
lightClippedPolygon:
              (*lightingFunc)(glContext,polygonVerts,cullResultOrVertexCount);
            }
            else if (lightingActive) {
              lightingFunc = *(code **)(glContext + 0x4df0);
              goto lightClippedPolygon;
            }
            if (texBitsOrRunCountOrBackFacing == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFloatArg1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                       (*(undefined4 *)(glContext + 0x4688), polygonVerts, cullResultOrVertexCount, facePolygonMode - 0x1b00);
          }
        }
nextStripTriangleAfterClip:
        previousBackFacingOrRemaining = texBitsOrRunCountOrBackFacing;
      } while (vertexCursor <= runStartParityOrLastLimit);
    }
  }
  return;
}

/* _gleRenderFlatTriangleStripFunc_body @ 0xef050 (1396 bytes) */
void _gleRenderFlatTriangleStripFunc_body(glContext)
  int glContext;
{
  bool lightingEnabled;
  bool orientationChanged;
  bool windingFlip;
  bool texturingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  uint runStart;
  uint *nextPolygonList;
  int lightFaceIndex;
  int texEnableBits;
  int runTriangleCount;
  int triangleCount;
  uint carriedParity;
  uint batchClipCodes;
  uint stripParity;
  uint drawStart;
  uint runStartParity;
  uint lastTriangleStartClip;
  int *firstTrianglePolygon;
  int previousFacingOrLitVertexCursor;
  int polygonVertexCount;
  uint lastTriangleStart;
  uint nextCursor;
  uint nextRunStart;
  uint *spareList;
  uint *nextSpareList;
  char lightingPending;
  int remaining;
  uint vertexCursor;
  uint nextVertexCursor;
  int runLitVertex;
  uint *polygonList;
  int cullResult;
  int runVertexCount;
  int vertexCount;
  double f1AfterCall;
  double lastCalleeF1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clippedVertexCount [5];
  
  previousFacingOrLitVertexCursor = -1;
  texEnableBits = _gleTexEnableBits(glContext);
  lightingPending = *(char *)(glContext + 0x30aa);
  twoSidedLighting = false;
  lightingEnabled = lightingPending != '\0';
  if ((lightingEnabled) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(uint *)(glContext + 0x4854);
  runStartParity = 0;
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = (int)(*(int *)(glContext + 0x4858) - vertexCursor) >> 8;
  if ((2 < vertexCount) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount), (batchClipCodes & 0xff00) == 0)) {
    texturingEnabled = texEnableBits != 0;
    lastCalleeF1 = f1AfterCall;
    if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
    }
    if (*(char *)(glContext + 0x50b4) != '\0') {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
    }
    if (texturingEnabled) {
      if (*(char *)(glContext + 0x53e6) != '\0') {
        lightingPending = '\0';
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
      }
      if (*(char *)(glContext + 0x53e5) != '\0') {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
      }
    }
    if (lightingPending != '\0') {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor + 0x200, vertexCount + -2);
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (texturingEnabled) {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
      }
      if (faceTestNeeded == '\0') {
        if ((lightingEnabled) && (-1 < vertexCount + -3)) {
          triangleCount = vertexCount + -2;
          previousFacingOrLitVertexCursor = vertexCursor + 0x200;
          do {
            (**(code **)(glContext + 0x4de8))(glContext,previousFacingOrLitVertexCursor,1);
            triangleCount = triangleCount + -1;
            previousFacingOrLitVertexCursor = previousFacingOrLitVertexCursor + 0x100;
          } while (triangleCount != 0);
        }
        (**(code **)(glContext + 0x46cc))
                  (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCount,
                   *(ushort *)(glContext + 0x34d0) - 0x1b00);
      }
      else {
        firstTrianglePolygon = *(int **)(glContext + 0x4870);
        lastTriangleStart = (vertexCursor + vertexCount * 0x100) - 0x300;
        carriedParity = 0;
        do {
          runTriangleCount = 0;
          orientationChanged = false;
          stripParity = carriedParity;
          runStart = vertexCursor;
          while (carriedParity = stripParity, vertexCursor <= lastTriangleStart) {
            nextVertexCursor = vertexCursor + 0x100;
            cullResult = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,nextVertexCursor,vertexCursor + 0x200,stripParity,&backFacing,lastCalleeF1,
                                      incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                      incomingStackWord_ffffff80);
            lastCalleeF1 = f1AfterCall1;
            if (cullResult == 0) {
              if (previousFacingOrLitVertexCursor != backFacing) {
                orientationChanged = true;
              }
              if ((orientationChanged) && (0 < runTriangleCount)) break;
              if (runTriangleCount == 0) {
                runStartParity = stripParity;
              }
              runTriangleCount = runTriangleCount + 1;
              previousFacingOrLitVertexCursor = backFacing;
              nextRunStart = runStart;
            }
            else {
              nextRunStart = nextVertexCursor;
              carriedParity = stripParity ^ 1;
              vertexCursor = nextVertexCursor;
              if (0 < runTriangleCount) break;
            }
            stripParity = stripParity ^ 1;
            vertexCursor = nextVertexCursor;
            runStart = nextRunStart;
          }
          runVertexCount = runTriangleCount + 2;
          if (2 < runVertexCount) {
            if (lightingEnabled) {
              lightFaceIndex = previousFacingOrLitVertexCursor;
              if (!twoSidedLighting) {
                lightFaceIndex = 0;
              }
              if (-1 < runTriangleCount + -1) {
                remaining = runTriangleCount;
                runLitVertex = runStart + 0x200;
                do {
                  (**(code **)(lightFaceIndex * 4 + glContext + 0x4de8))(glContext,runLitVertex,1);
                  remaining = remaining + -1;
                  runLitVertex = runLitVertex + 0x100;
                } while (remaining != 0);
              }
            }
            drawStart = runStart;
            if (runStartParity != 0) {
              drawStart = runStart + 0x100;
              *firstTrianglePolygon = runStart + 0x200;
              firstTrianglePolygon[2] = runStart;
              firstTrianglePolygon[1] = drawStart;
              if (previousFacingOrLitVertexCursor != 0) {
                facePolygonMode = *(ushort *)(glContext + 0x34d2);
              }
              else {
                facePolygonMode = *(ushort *)(glContext + 0x34d0);
              }
              runVertexCount = runTriangleCount + 1;
              lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                         (*(undefined4 *)(glContext + 0x4688), firstTrianglePolygon, 3, facePolygonMode - 0x1b00);
              if (runVertexCount < 3) goto nextStripTriangle;
            }
            if (previousFacingOrLitVertexCursor != 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46cc))
                                       (*(undefined4 *)(glContext + 0x4688), drawStart, runVertexCount, facePolygonMode - 0x1b00);
          }
nextStripTriangle: ;
        } while (vertexCursor <= lastTriangleStart);
      }
    }
    else {
      if (texturingEnabled) {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
      }
      lastTriangleStartClip = (vertexCursor + vertexCount * 0x100) - 0x300;
      spareList = *(uint **)(glContext + 0x4874);
      polygonList = *(uint **)(glContext + 0x4870);
      if (vertexCursor <= lastTriangleStartClip) {
        windingFlip = false;
        do {
          windingFlip = !windingFlip;
          if (windingFlip) {
            *polygonList = vertexCursor;
            polygonList[1] = vertexCursor + 0x100;
            polygonList[2] = vertexCursor + 0x200;
          }
          else {
            polygonList[2] = vertexCursor;
            *polygonList = vertexCursor + 0x200;
            polygonList[1] = vertexCursor + 0x100;
          }
          nextCursor = vertexCursor + 0x100;
          *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
          nextSpareList = spareList;
          nextPolygonList = polygonList;
          polygonVertexCount = 3;
          if ((*(char *)(glContext + 0x4e18) == '\0') ||
             (lastCalleeF1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clippedVertexCount,lastCalleeF1,incomingFpr2,
                                                 incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                 incomingStackWord_ffffff78,incomingStackWord_ffffff80),
             nextSpareList = polygonList, nextPolygonList = spareList, polygonVertexCount = clippedVertexCount[0], clippedVertexCount[0] != 0)) {
            polygonList = nextPolygonList;
            spareList = nextSpareList;
            if ((batchClipCodes & 0xff) != 0) {
              lastCalleeF1 = (double)_gleClipPoly(glContext,polygonList,polygonVertexCount,batchClipCodes & 0xff,nextSpareList,clippedVertexCount,1)
              ;
              if (clippedVertexCount[0] == 0) goto nextStripTriangleAfterClip;
              if (0 < clippedVertexCount[0]) {
                spareList = polygonList;
                polygonList = nextSpareList;
                polygonVertexCount = clippedVertexCount[0];
              }
            }
            if ((faceTestNeeded == '\0') ||
               (texEnableBits = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,polygonVertexCount,&backFacing),
               lastCalleeF1 = f1AfterCall2, texEnableBits == 0)) {
              if (lightingEnabled) {
                texEnableBits = 0x4de0;
                if (twoSidedLighting) {
                  texEnableBits = backFacing * 4 + 0x4de0;
                }
                (**(code **)(glContext + texEnableBits + 8))(glContext,vertexCursor + 0x200,1);
              }
              *(undefined8 *)(*polygonList + 0x30) = *(undefined8 *)(vertexCursor + 0x230);
              *(undefined8 *)(*polygonList + 0x38) = *(undefined8 *)(vertexCursor + 0x238);
              if (backFacing == 0) {
                facePolygonMode = *(ushort *)(glContext + 0x34d0);
              }
              else {
                facePolygonMode = *(ushort *)(glContext + 0x34d2);
              }
              lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                         (*(undefined4 *)(glContext + 0x4688), polygonList, polygonVertexCount, facePolygonMode - 0x1b00);
            }
          }
nextStripTriangleAfterClip:
          vertexCursor = nextCursor;
        } while (nextCursor <= lastTriangleStartClip);
      }
    }
  }
  return;
}

/* _gleRenderSmoothTriangleFanFunc_body @ 0xef5f4 (1300 bytes) */
void _gleRenderSmoothTriangleFanFunc_body(glContext)
  int glContext;
{
  bool orientationChanged;
  bool texturingEnabled;
  bool lightingActive;
  byte lightingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  uint runRimStart;
  int texEnableBitsThenPolygonVertexCountThenRunVertexCount;
  uint rimCursor;
  uint batchClipCodes;
  int cullResultThenBackFacing;
  int *nextSpareList;
  int *polygonVertexCursor;
  code *faceLightFunc;
  int runBackFacing;
  int remaining;
  int *spareList;
  uint clipRimCursor;
  uint lastRimStart;
  int vertexCursor;
  int *nextPolygonList;
  int *polygonList;
  int vertexCount;
  int faceTableBase;
  int cullResult;
  uint clipRimNext;
  uint nextRimVertex;
  double f1AfterCall;
  double forwardedFpr1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clippedVertexCount [4];
  
  runBackFacing = -1;
  texEnableBitsThenPolygonVertexCountThenRunVertexCount = _gleTexEnableBits(glContext);
  lightingEnabled = *(byte *)(glContext + 0x30aa);
  twoSidedLighting = false;
  if ((lightingEnabled != 0) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(int *)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = *(int *)(glContext + 0x4858) - vertexCursor >> 8;
  if (vertexCount < 3) {
    return;
  }
  batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount);
  if ((batchClipCodes & 0xff00) != 0) {
    return;
  }
  texturingEnabled = texEnableBitsThenPolygonVertexCountThenRunVertexCount != 0;
  forwardedFpr1 = f1AfterCall;
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
  }
  if (*(char *)(glContext + 0x50b4) != '\0') {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
  }
  lightingActive = (int)-(uint)lightingEnabled < 0;
  if (lightingActive) {
applyLightingTexturingHook:
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
  }
  else {
    if (!texturingEnabled) goto chooseClippedOrUnclippedDraw;
    if (*(char *)(glContext + 0x53e6) != '\0') goto applyLightingTexturingHook;
  }
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e5) != '\0')) {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
  }
chooseClippedOrUnclippedDraw:
  if (((batchClipCodes & 0xff) != 0) || (*(char *)(glContext + 0x4e18) != '\0')) {
    if (texturingEnabled) {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
    }
    orientationChanged = false;
    clipRimCursor = vertexCursor + 0x100;
    polygonList = *(int **)(glContext + 0x4870);
    spareList = *(int **)(glContext + 0x4874);
joined_r0x000ef960:
    do {
      if ((vertexCursor + vertexCount * 0x100) - 0x200U < clipRimCursor) {
        return;
      }
      clipRimNext = clipRimCursor + 0x100;
      *polygonList = vertexCursor;
      polygonList[1] = clipRimCursor;
      polygonList[2] = clipRimNext;
      *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
      nextSpareList = spareList;
      nextPolygonList = polygonList;
      texEnableBitsThenPolygonVertexCountThenRunVertexCount = 3;
      clipRimCursor = clipRimNext;
    } while ((*(char *)(glContext + 0x4e18) != '\0') &&
            (forwardedFpr1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clippedVertexCount,forwardedFpr1,incomingFpr2,
                                                incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                incomingStackWord_ffffff78,incomingStackWord_ffffff80),
            nextSpareList = polygonList, nextPolygonList = spareList, texEnableBitsThenPolygonVertexCountThenRunVertexCount = clippedVertexCount[0], clippedVertexCount[0] == 0));
    spareList = nextSpareList;
    polygonList = nextPolygonList;
    if ((batchClipCodes & 0xff) != 0) goto code_r0x000ef9c8;
    goto cullTestPolygon;
  }
  if (texturingEnabled) {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
  }
  if (faceTestNeeded == '\0') {
    if (lightingActive) {
      (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,vertexCount);
    }
    (**(code **)(glContext + 0x46c8))
              (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCursor + 0x100,vertexCount + -1,
               *(ushort *)(glContext + 0x34d0) - 0x1b00);
  }
  else {
    rimCursor = vertexCursor + 0x100;
    lastRimStart = (vertexCursor + vertexCount * 0x100) - 0x200;
    do {
      orientationChanged = false;
      texEnableBitsThenPolygonVertexCountThenRunVertexCount = 0;
      nextRimVertex = rimCursor;
      do {
        while( true ) {
          runRimStart = nextRimVertex;
          if (lastRimStart < rimCursor) goto flushRunVertices;
          nextRimVertex = rimCursor + 0x100;
          cullResult = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,rimCursor,nextRimVertex,0,&backFacing,forwardedFpr1,incomingFpr2,incomingFpr3,incomingFpr4
                                    ,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,incomingStackWord_ffffff80);
          forwardedFpr1 = f1AfterCall1;
          if (cullResult != 0) break;
          if (runBackFacing != backFacing) {
            orientationChanged = true;
          }
          if ((orientationChanged) && (0 < texEnableBitsThenPolygonVertexCountThenRunVertexCount)) goto flushRunVertices;
          texEnableBitsThenPolygonVertexCountThenRunVertexCount = texEnableBitsThenPolygonVertexCountThenRunVertexCount + 1;
          runBackFacing = backFacing;
          rimCursor = nextRimVertex;
          nextRimVertex = runRimStart;
        }
        rimCursor = nextRimVertex;
      } while (texEnableBitsThenPolygonVertexCountThenRunVertexCount < 1);
flushRunVertices:
      texEnableBitsThenPolygonVertexCountThenRunVertexCount = texEnableBitsThenPolygonVertexCountThenRunVertexCount + 1;
      if (1 < texEnableBitsThenPolygonVertexCountThenRunVertexCount) {
        if (twoSidedLighting) {
          if (orientationChanged) {
            *(byte *)(vertexCursor + 0x7e) = *(byte *)(vertexCursor + 0x7e) | 6;
            *(byte *)(runRimStart + 0x7e) = *(byte *)(runRimStart + 0x7e) | 6;
          }
          faceTableBase = runBackFacing * 4 + glContext;
          (**(code **)(faceTableBase + 0x4de8))(glContext,vertexCursor,1);
          faceLightFunc = *(code **)(faceTableBase + 0x4de8);
lightRunVertices:
          (*faceLightFunc)(glContext,runRimStart,texEnableBitsThenPolygonVertexCountThenRunVertexCount);
        }
        else if (lightingActive) {
          (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,1);
          faceLightFunc = *(code **)(glContext + 0x4de8);
          goto lightRunVertices;
        }
        if (runBackFacing == 0) {
          facePolygonMode = *(ushort *)(glContext + 0x34d0);
        }
        else {
          facePolygonMode = *(ushort *)(glContext + 0x34d2);
        }
        forwardedFpr1 = (double)(**(double ( **)(int,int,int,int,int))(glContext + 0x46c8))
                                   (*(undefined4 *)(glContext + 0x4688), vertexCursor, runRimStart, texEnableBitsThenPolygonVertexCountThenRunVertexCount, facePolygonMode - 0x1b00);
      }
    } while (rimCursor <= lastRimStart);
  }
  return;
code_r0x000ef9c8:
  forwardedFpr1 = (double)_gleClipPoly(glContext,nextPolygonList,texEnableBitsThenPolygonVertexCountThenRunVertexCount,batchClipCodes & 0xff,nextSpareList,clippedVertexCount,1);
  if (clippedVertexCount[0] == 0) goto joined_r0x000ef960;
  if (0 < clippedVertexCount[0]) {
    spareList = nextPolygonList;
    polygonList = nextSpareList;
    texEnableBitsThenPolygonVertexCountThenRunVertexCount = clippedVertexCount[0];
  }
cullTestPolygon:
  if ((faceTestNeeded != '\0') &&
     (cullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,texEnableBitsThenPolygonVertexCountThenRunVertexCount,&backFacing), forwardedFpr1 = f1AfterCall2,
     cullResultThenBackFacing != 0)) goto joined_r0x000ef960;
  cullResultThenBackFacing = backFacing;
  if (runBackFacing != backFacing) {
    orientationChanged = true;
  }
  if (twoSidedLighting) {
    if (orientationChanged) {
      polygonVertexCursor = polygonList;
      remaining = texEnableBitsThenPolygonVertexCountThenRunVertexCount;
      if (0 < texEnableBitsThenPolygonVertexCountThenRunVertexCount) {
        do {
          *(byte *)(*polygonVertexCursor + 0x7e) = *(byte *)(*polygonVertexCursor + 0x7e) | 6;
          remaining = remaining + -1;
          polygonVertexCursor = polygonVertexCursor + 1;
        } while (remaining != 0);
      }
      orientationChanged = false;
    }
    faceLightFunc = *(code **)(backFacing * 4 + glContext + 0x4df0);
  }
  else {
    if (!lightingActive) goto selectFacePolygonMode;
    faceLightFunc = *(code **)(glContext + 0x4df0);
  }
  (*faceLightFunc)(glContext,polygonList,texEnableBitsThenPolygonVertexCountThenRunVertexCount);
selectFacePolygonMode:
  if (cullResultThenBackFacing == 0) {
    facePolygonMode = *(ushort *)(glContext + 0x34d0);
  }
  else {
    facePolygonMode = *(ushort *)(glContext + 0x34d2);
  }
  forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                             (*(undefined4 *)(glContext + 0x4688), polygonList, texEnableBitsThenPolygonVertexCountThenRunVertexCount, facePolygonMode - 0x1b00);
  runBackFacing = cullResultThenBackFacing;
  goto joined_r0x000ef960;
}

/* _gleRenderFlatTriangleFanFunc_body @ 0xefb0c (1244 bytes) */
void _gleRenderFlatTriangleFanFunc_body(glContext)
  int glContext;
{
  bool lightingEnabled;
  bool orientationChanged;
  bool texturingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  int *nextPolygonList;
  int lightFaceIndex;
  int texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset;
  uint triangleSecondVertex;
  uint batchClipCodes;
  int runBackFacingThenLightLoopCountThenPolygonVertexCount;
  uint lastRimStart;
  int *spareList;
  int *nextSpareList;
  int vertexCursor;
  uint runStartRimVertexThenClipNextVertex;
  int *polygonList;
  int vertexCount;
  int runVertexCount;
  int cullResult;
  uint triangleThirdVertexThenLightCursorThenClipRimCursor;
  char lightingPending;
  double f1AfterCall;
  double forwardedFpr1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clippedVertexCount [6];
  
  runBackFacingThenLightLoopCountThenPolygonVertexCount = -1;
  texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = _gleTexEnableBits(glContext);
  lightingPending = *(char *)(glContext + 0x30aa);
  twoSidedLighting = false;
  lightingEnabled = lightingPending != '\0';
  if ((lightingEnabled) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(int *)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = *(int *)(glContext + 0x4858) - vertexCursor >> 8;
  if ((2 < vertexCount) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount), (batchClipCodes & 0xff00) == 0)) {
    texturingEnabled = texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset != 0;
    forwardedFpr1 = f1AfterCall;
    if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
    }
    if (*(char *)(glContext + 0x50b4) != '\0') {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
    }
    if (texturingEnabled) {
      if (*(char *)(glContext + 0x53e6) != '\0') {
        lightingPending = '\0';
        forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
      }
      if (*(char *)(glContext + 0x53e5) != '\0') {
        forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
      }
    }
    if (lightingPending != '\0') {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor + 0x200, vertexCount + -2);
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (texturingEnabled) {
        forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
      }
      if (faceTestNeeded == '\0') {
        if ((lightingEnabled) && (runBackFacingThenLightLoopCountThenPolygonVertexCount = vertexCount + -2, 0 < runBackFacingThenLightLoopCountThenPolygonVertexCount)) {
          texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = vertexCursor + 0x200;
          do {
            (**(code **)(glContext + 0x4de8))(glContext,texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset,1);
            runBackFacingThenLightLoopCountThenPolygonVertexCount = runBackFacingThenLightLoopCountThenPolygonVertexCount + -1;
            texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset + 0x100;
          } while (runBackFacingThenLightLoopCountThenPolygonVertexCount != 0);
        }
        (**(code **)(glContext + 0x46c8))
                  (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCursor + 0x100,vertexCount + -1,
                   *(ushort *)(glContext + 0x34d0) - 0x1b00);
      }
      else {
        triangleSecondVertex = vertexCursor + 0x100;
        lastRimStart = (vertexCursor + vertexCount * 0x100) - 0x200;
        do {
          texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = 0;
          orientationChanged = false;
          triangleThirdVertexThenLightCursorThenClipRimCursor = triangleSecondVertex;
          do {
            while( true ) {
              runStartRimVertexThenClipNextVertex = triangleThirdVertexThenLightCursorThenClipRimCursor;
              if (lastRimStart < triangleSecondVertex) goto flushRunVertices;
              triangleThirdVertexThenLightCursorThenClipRimCursor = triangleSecondVertex + 0x100;
              cullResult = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,triangleSecondVertex,triangleThirdVertexThenLightCursorThenClipRimCursor,0,&backFacing,forwardedFpr1,incomingFpr2,incomingFpr3,
                                        incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                        incomingStackWord_ffffff80);
              forwardedFpr1 = f1AfterCall1;
              if (cullResult != 0) break;
              if (runBackFacingThenLightLoopCountThenPolygonVertexCount != backFacing) {
                orientationChanged = true;
              }
              if ((orientationChanged) && (0 < texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset)) goto flushRunVertices;
              texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset + 1;
              runBackFacingThenLightLoopCountThenPolygonVertexCount = backFacing;
              triangleSecondVertex = triangleThirdVertexThenLightCursorThenClipRimCursor;
              triangleThirdVertexThenLightCursorThenClipRimCursor = runStartRimVertexThenClipNextVertex;
            }
            triangleSecondVertex = triangleThirdVertexThenLightCursorThenClipRimCursor;
          } while (texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset < 1);
flushRunVertices:
          runVertexCount = texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset + 1;
          if (1 < runVertexCount) {
            if (lightingEnabled) {
              lightFaceIndex = runBackFacingThenLightLoopCountThenPolygonVertexCount;
              if (!twoSidedLighting) {
                lightFaceIndex = 0;
              }
              if (-1 < texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset + -1) {
                triangleThirdVertexThenLightCursorThenClipRimCursor = runStartRimVertexThenClipNextVertex;
                do {
                  triangleThirdVertexThenLightCursorThenClipRimCursor = triangleThirdVertexThenLightCursorThenClipRimCursor + 0x100;
                  (**(code **)(lightFaceIndex * 4 + glContext + 0x4de8))(glContext,triangleThirdVertexThenLightCursorThenClipRimCursor,1);
                  texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset + -1;
                } while (texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset != 0);
              }
            }
            if (runBackFacingThenLightLoopCountThenPolygonVertexCount == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFpr1 = (double)(**(double ( **)(int,int,int,int,int))(glContext + 0x46c8))
                                       (*(undefined4 *)(glContext + 0x4688), vertexCursor, runStartRimVertexThenClipNextVertex, runVertexCount, facePolygonMode - 0x1b00);
          }
        } while (triangleSecondVertex <= lastRimStart);
      }
    }
    else {
      if (texturingEnabled) {
        forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
      }
      polygonList = *(int **)(glContext + 0x4870);
      lastRimStart = (vertexCursor + vertexCount * 0x100) - 0x200;
      spareList = *(int **)(glContext + 0x4874);
      if (vertexCursor + 0x100U <= lastRimStart) {
        triangleThirdVertexThenLightCursorThenClipRimCursor = vertexCursor + 0x100U;
        do {
          runStartRimVertexThenClipNextVertex = triangleThirdVertexThenLightCursorThenClipRimCursor + 0x100;
          *polygonList = vertexCursor;
          polygonList[1] = triangleThirdVertexThenLightCursorThenClipRimCursor;
          polygonList[2] = runStartRimVertexThenClipNextVertex;
          *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
          nextSpareList = spareList;
          nextPolygonList = polygonList;
          runBackFacingThenLightLoopCountThenPolygonVertexCount = 3;
          if ((*(char *)(glContext + 0x4e18) == '\0') ||
             (forwardedFpr1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clippedVertexCount,forwardedFpr1,incomingFpr2,
                                                 incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                 incomingStackWord_ffffff78,incomingStackWord_ffffff80),
             nextSpareList = polygonList, nextPolygonList = spareList, runBackFacingThenLightLoopCountThenPolygonVertexCount = clippedVertexCount[0], clippedVertexCount[0] != 0)) {
            polygonList = nextPolygonList;
            spareList = nextSpareList;
            if ((batchClipCodes & 0xff) != 0) {
              forwardedFpr1 = (double)_gleClipPoly(glContext,polygonList,runBackFacingThenLightLoopCountThenPolygonVertexCount,batchClipCodes & 0xff,nextSpareList,clippedVertexCount,1);
              if (clippedVertexCount[0] == 0) goto nextFanTriangle;
              if (0 < clippedVertexCount[0]) {
                spareList = polygonList;
                polygonList = nextSpareList;
                runBackFacingThenLightLoopCountThenPolygonVertexCount = clippedVertexCount[0];
              }
            }
            if ((faceTestNeeded == '\0') ||
               (texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,runBackFacingThenLightLoopCountThenPolygonVertexCount,&backFacing),
               forwardedFpr1 = f1AfterCall2, texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset == 0)) {
              if (lightingEnabled) {
                if (twoSidedLighting) {
                  texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = backFacing * 4 + 0x4de0;
                }
                else {
                  texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset = 0x4de0;
                }
                (**(code **)(glContext + texEnableBitsThenLightCursorThenRunCountThenCullResultThenLightOffset + 8))(glContext,runStartRimVertexThenClipNextVertex,1);
              }
              *(undefined8 *)(*polygonList + 0x30) = *(undefined8 *)(triangleThirdVertexThenLightCursorThenClipRimCursor + 0x130);
              *(undefined8 *)(*polygonList + 0x38) = *(undefined8 *)(triangleThirdVertexThenLightCursorThenClipRimCursor + 0x138);
              if (backFacing == 0) {
                facePolygonMode = *(ushort *)(glContext + 0x34d0);
              }
              else {
                facePolygonMode = *(ushort *)(glContext + 0x34d2);
              }
              forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                         (*(undefined4 *)(glContext + 0x4688), polygonList, runBackFacingThenLightLoopCountThenPolygonVertexCount, facePolygonMode - 0x1b00);
            }
          }
nextFanTriangle:
          triangleThirdVertexThenLightCursorThenClipRimCursor = runStartRimVertexThenClipNextVertex;
        } while (runStartRimVertexThenClipNextVertex <= lastRimStart);
      }
    }
  }
  return;
}

/* _gleRenderSmoothQuadsFunc_body @ 0xeffec (1148 bytes) */
void _gleRenderSmoothQuadsFunc_body(glContext)
  int glContext;
{
  bool facingChanged;
  bool texturingEnabled;
  bool lightingActive;
  byte lightingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  uint *nextPolygonList;
  int texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing;
  uint lastQuadStart;
  uint batchClipCodes;
  code *faceLightFunc;
  int runBackFacingThenPolygonVertexCount;
  uint *spareList;
  uint *nextSpareList;
  uint *polygonList;
  uint runStart;
  int cullResult;
  int vertexCount;
  uint vertexCursor;
  uint resumeCursorThenLastQuadStart;
  double f1AfterCall;
  double forwardedFpr1;
  double f1AfterCall1;
  double f1AfterCall2;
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
  int backFacing;
  int clippedCount [3];
  
  runBackFacingThenPolygonVertexCount = -1;
  texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing = _gleTexEnableBits(glContext);
  lightingEnabled = *(byte *)(glContext + 0x30aa);
  twoSidedLighting = false;
  if ((lightingEnabled != 0) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(uint *)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = (int)(*(int *)(glContext + 0x4858) - vertexCursor) >> 8;
  if (vertexCount < 4) {
    return;
  }
  batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount);
  if ((batchClipCodes & 0xff00) != 0) {
    return;
  }
  texturingEnabled = texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing != 0;
  forwardedFpr1 = f1AfterCall;
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
  }
  if (*(char *)(glContext + 0x50b4) != '\0') {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
  }
  lightingActive = (int)-(uint)lightingEnabled < 0;
  if (lightingActive) {
applyLightingTexturingHook:
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
  }
  else {
    if (!texturingEnabled) goto chooseClippedOrUnclippedDraw;
    if (*(char *)(glContext + 0x53e6) != '\0') goto applyLightingTexturingHook;
  }
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e5) != '\0')) {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
  }
chooseClippedOrUnclippedDraw:
  if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
    if (texturingEnabled) {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
    }
    if (faceTestNeeded == '\0') {
      if (lightingActive) {
        (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,vertexCount);
      }
      (**(code **)(glContext + 0x46d0))
                (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCount,
                 *(ushort *)(glContext + 0x34d0) - 0x1b00);
    }
    else {
      lastQuadStart = (vertexCursor + vertexCount * 0x100) - 0x400;
      do {
        facingChanged = false;
        texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing = 0;
        runStart = vertexCursor;
        resumeCursorThenLastQuadStart = vertexCursor;
        if (vertexCursor <= lastQuadStart) {
          do {
            cullResult = ((undefined4 (*)())_gleCullQuad)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x200,vertexCursor + 0x300,
                                  &backFacing,forwardedFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                  incomingStackWord_ffffff88,incomingStackWord_ffffff90,incomingStackWord_ffffff98);
            forwardedFpr1 = forwardedFpr1;
            if (cullResult == 0) {
              if (runBackFacingThenPolygonVertexCount != backFacing) {
                facingChanged = true;
              }
              if ((facingChanged) && (resumeCursorThenLastQuadStart = vertexCursor, 0 < texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing)) break;
              texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing = texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing + 4;
              runBackFacingThenPolygonVertexCount = backFacing;
              resumeCursorThenLastQuadStart = runStart;
            }
            else {
              resumeCursorThenLastQuadStart = vertexCursor + 0x400;
              if (0 < texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing) break;
            }
            vertexCursor = vertexCursor + 0x400;
            runStart = resumeCursorThenLastQuadStart;
            resumeCursorThenLastQuadStart = vertexCursor;
          } while (vertexCursor <= lastQuadStart);
          if (3 < texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing) {
            if (twoSidedLighting) {
              faceLightFunc = *(code **)(runBackFacingThenPolygonVertexCount * 4 + glContext + 0x4de8);
lightRunVertices:
              (*faceLightFunc)(glContext,runStart,texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing);
            }
            else if (lightingActive) {
              faceLightFunc = *(code **)(glContext + 0x4de8);
              goto lightRunVertices;
            }
            if (runBackFacingThenPolygonVertexCount == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46d0))
                                       (*(undefined4 *)(glContext + 0x4688), runStart, texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing, facePolygonMode - 0x1b00);
          }
        }
        vertexCursor = resumeCursorThenLastQuadStart;
      } while (resumeCursorThenLastQuadStart <= lastQuadStart);
    }
  }
  else {
    if (texturingEnabled) {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
    }
    polygonList = *(uint **)(glContext + 0x4870);
    spareList = *(uint **)(glContext + 0x4874);
    resumeCursorThenLastQuadStart = (vertexCursor + vertexCount * 0x100) - 0x400;
    if (vertexCursor <= resumeCursorThenLastQuadStart) {
      do {
        polygonList[1] = vertexCursor + 0x100;
        polygonList[2] = vertexCursor + 0x200;
        polygonList[3] = vertexCursor + 0x300;
        *polygonList = vertexCursor;
        *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
        nextSpareList = spareList;
        nextPolygonList = polygonList;
        runBackFacingThenPolygonVertexCount = 4;
        if ((*(char *)(glContext + 0x4e18) == '\0') ||
           (forwardedFpr1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,4,spareList,clippedCount,forwardedFpr1,incomingFpr2,incomingFpr3
                                               ,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,
                                               incomingStackWord_ffffff90), nextSpareList = polygonList,
           nextPolygonList = spareList, runBackFacingThenPolygonVertexCount = clippedCount[0], clippedCount[0] != 0)) {
          polygonList = nextPolygonList;
          spareList = nextSpareList;
          if ((batchClipCodes & 0xff) != 0) {
            forwardedFpr1 = (double)_gleClipPoly(glContext,polygonList,runBackFacingThenPolygonVertexCount,batchClipCodes & 0xff,nextSpareList,clippedCount,1);
            if (clippedCount[0] == 0) goto nextQuad;
            if (0 < clippedCount[0]) {
              spareList = polygonList;
              polygonList = nextSpareList;
              runBackFacingThenPolygonVertexCount = clippedCount[0];
            }
          }
          if ((faceTestNeeded == '\0') ||
             (texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,runBackFacingThenPolygonVertexCount,&backFacing),
             forwardedFpr1 = f1AfterCall2, texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing == 0)) {
            texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing = backFacing;
            if (twoSidedLighting) {
              faceLightFunc = *(code **)(backFacing * 4 + glContext + 0x4df0);
lightClippedPolygon:
              (*faceLightFunc)(glContext,polygonList,runBackFacingThenPolygonVertexCount);
            }
            else if (lightingActive) {
              faceLightFunc = *(code **)(glContext + 0x4df0);
              goto lightClippedPolygon;
            }
            if (texEnableBitsThenRunVertexCountThenCullResultThenPolygonBackFacing == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                       (*(undefined4 *)(glContext + 0x4688), polygonList, runBackFacingThenPolygonVertexCount, facePolygonMode - 0x1b00);
          }
        }
nextQuad:
        vertexCursor = vertexCursor + 0x400;
      } while (vertexCursor <= resumeCursorThenLastQuadStart);
    }
  }
  return;
}

/* _gleRenderFlatQuadsFunc_body @ 0xf046c (1320 bytes) */
void _gleRenderFlatQuadsFunc_body(glContext)
  int glContext;
{
  bool lightingEnabled;
  bool orientationChanged;
  bool texturingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  uint *nextPolygonList;
  int texEnableBits;
  int polygonVertexCount;
  int quadLastVertex;
  uint lastQuadStart;
  uint batchClipCodes;
  int litVertex;
  int runBackFacing;
  int batchEnd;
  int litQuadCount;
  uint *spareList;
  uint *nextSpareList;
  int litVertexCount;
  char lightingPending;
  uint runStart;
  uint *polygonList;
  int vertexCount;
  int lightFaceIndex;
  int cullResult;
  uint vertexCursor;
  uint nextRunStart;
  uint quadLastVertexPtr;
  double f1AfterCall;
  double lastCalleeF1;
  double f1AfterCallUnreferenced;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  int backFacing;
  int clippedVertexCount [6];
  
  runBackFacing = -1;
  texEnableBits = _gleTexEnableBits(glContext);
  lightingPending = *(char *)(glContext + 0x30aa);
  twoSidedLighting = false;
  lightingEnabled = lightingPending != '\0';
  if ((lightingEnabled) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(uint *)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = (int)(*(int *)(glContext + 0x4858) - vertexCursor) >> 8;
  if ((3 < vertexCount) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount), (batchClipCodes & 0xff00) == 0)) {
    texturingEnabled = texEnableBits != 0;
    lastCalleeF1 = f1AfterCall;
    if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
    }
    if (*(char *)(glContext + 0x50b4) != '\0') {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
    }
    if (texturingEnabled) {
      if (*(char *)(glContext + 0x53e6) != '\0') {
        lightingPending = '\0';
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
      }
      if (*(char *)(glContext + 0x53e5) != '\0') {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
      }
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (texturingEnabled) {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
      }
      if (faceTestNeeded == '\0') {
        if (lightingEnabled) {
          litQuadCount = 0;
          if (-1 < vertexCount + -4) {
            quadLastVertex = vertexCursor + 0x300;
            do {
              if (lightingPending != '\0') {
                (**(code **)(glContext + 0x5068))(glContext,quadLastVertex,1);
              }
              litQuadCount = litQuadCount + 4;
              (**(code **)(glContext + 0x4de8))(glContext,quadLastVertex,1);
              quadLastVertex = quadLastVertex + 0x400;
            } while (litQuadCount <= vertexCount + -4);
          }
        }
        (**(code **)(glContext + 0x46d0))
                  (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCount,
                   *(ushort *)(glContext + 0x34d0) - 0x1b00);
      }
      else {
        lastQuadStart = (vertexCursor + vertexCount * 0x100) - 0x400;
        do {
          polygonVertexCount = 0;
          orientationChanged = false;
          runStart = vertexCursor;
          nextRunStart = vertexCursor;
          if (vertexCursor <= lastQuadStart) {
            do {
              cullResult = ((undefined4 (*)())_gleCullQuad)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x200,vertexCursor + 0x300,
                                    &backFacing,lastCalleeF1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                    incomingStackWord_ffffff78,incomingStackWord_ffffff80,incomingStackWord_ffffff88);
              lastCalleeF1 = lastCalleeF1;
              if (cullResult == 0) {
                if (runBackFacing != backFacing) {
                  orientationChanged = true;
                }
                if ((orientationChanged) && (nextRunStart = vertexCursor, 0 < polygonVertexCount)) break;
                polygonVertexCount = polygonVertexCount + 4;
                runBackFacing = backFacing;
                nextRunStart = runStart;
              }
              else {
                nextRunStart = vertexCursor + 0x400;
                if (0 < polygonVertexCount) break;
              }
              vertexCursor = vertexCursor + 0x400;
              runStart = nextRunStart;
              nextRunStart = vertexCursor;
            } while (vertexCursor <= lastQuadStart);
            if (3 < polygonVertexCount) {
              if (lightingEnabled) {
                lightFaceIndex = runBackFacing;
                if (!twoSidedLighting) {
                  lightFaceIndex = 0;
                }
                litVertexCount = 0;
                if (-1 < polygonVertexCount + -4) {
                  litVertex = runStart + 0x300;
                  do {
                    if (lightingPending != '\0') {
                      (**(code **)(glContext + 0x5068))(glContext,litVertex,1);
                    }
                    litVertexCount = litVertexCount + 4;
                    (**(code **)(lightFaceIndex * 4 + glContext + 0x4de8))(glContext,litVertex,1);
                    litVertex = litVertex + 0x400;
                  } while (litVertexCount <= polygonVertexCount + -4);
                }
              }
              if (runBackFacing == 0) {
                facePolygonMode = *(ushort *)(glContext + 0x34d0);
              }
              else {
                facePolygonMode = *(ushort *)(glContext + 0x34d2);
              }
              lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46d0))
                                         (*(undefined4 *)(glContext + 0x4688), runStart, polygonVertexCount, facePolygonMode - 0x1b00);
            }
          }
          vertexCursor = nextRunStart;
        } while (nextRunStart <= lastQuadStart);
      }
    }
    else {
      if (texturingEnabled) {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
      }
      polygonList = *(uint **)(glContext + 0x4870);
      batchEnd = vertexCursor + vertexCount * 0x100;
      spareList = *(uint **)(glContext + 0x4874);
      for (; vertexCursor <= batchEnd - 0x400U; vertexCursor = vertexCursor + 0x400) {
        quadLastVertexPtr = vertexCursor + 0x300;
        polygonList[1] = vertexCursor + 0x100;
        polygonList[2] = vertexCursor + 0x200;
        *polygonList = vertexCursor;
        polygonList[3] = quadLastVertexPtr;
        *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
        nextSpareList = spareList;
        nextPolygonList = polygonList;
        polygonVertexCount = 4;
        if ((*(char *)(glContext + 0x4e18) == '\0') ||
           (lastCalleeF1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,4,spareList,clippedVertexCount,lastCalleeF1,incomingFpr2,incomingFpr3
                                               ,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                               incomingStackWord_ffffff80), nextSpareList = polygonList,
           nextPolygonList = spareList, polygonVertexCount = clippedVertexCount[0], clippedVertexCount[0] != 0)) {
          polygonList = nextPolygonList;
          spareList = nextSpareList;
          if ((batchClipCodes & 0xff) != 0) {
            lastCalleeF1 = (double)_gleClipPoly(glContext,polygonList,polygonVertexCount,batchClipCodes & 0xff,nextSpareList,clippedVertexCount,1);
            if (clippedVertexCount[0] == 0) goto nextQuad;
            if (0 < clippedVertexCount[0]) {
              spareList = polygonList;
              polygonList = nextSpareList;
              polygonVertexCount = clippedVertexCount[0];
            }
          }
          if ((faceTestNeeded == '\0') ||
             (vertexCount = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,polygonVertexCount,&backFacing),
             lastCalleeF1 = f1AfterCall2, vertexCount == 0)) {
            if (lightingPending != '\0') {
              (**(code **)(glContext + 0x5068))(glContext,quadLastVertexPtr,1);
            }
            if (lightingEnabled) {
              vertexCount = 0x4de0;
              if (twoSidedLighting) {
                vertexCount = backFacing * 4 + 0x4de0;
              }
              (**(code **)(glContext + vertexCount + 8))(glContext,quadLastVertexPtr,1);
            }
            *(undefined8 *)(*polygonList + 0x30) = *(undefined8 *)(vertexCursor + 0x330);
            *(undefined8 *)(*polygonList + 0x38) = *(undefined8 *)(vertexCursor + 0x338);
            if (backFacing == 0) {
              facePolygonMode = *(ushort *)(glContext + 0x34d0);
            }
            else {
              facePolygonMode = *(ushort *)(glContext + 0x34d2);
            }
            lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                       (*(undefined4 *)(glContext + 0x4688), polygonList, polygonVertexCount, facePolygonMode - 0x1b00);
          }
        }
nextQuad: ;
      }
    }
  }
  return;
}

/* _gleRenderSmoothQuadStripFunc_body @ 0xf09c0 (1256 bytes) */
void _gleRenderSmoothQuadStripFunc_body(glContext)
  int glContext;
{
  bool facingChanged;
  bool texturingEnabled;
  bool lightingActive;
  byte lightingEnabled;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  int texEnableBitsThenPolygonVertexCountThenRunVertexCount;
  uint lastQuadStart;
  uint batchClipCodes;
  int cullResultThenBackFacing;
  uint *nextSpareListThenPolygonVertexCursor;
  code *faceLightFunc;
  int runBackFacingThenFlipRemaining;
  uint *spareList;
  uint nextQuadStartThenRunStart;
  uint vertexCursor;
  uint quadCursorThenNextQuadStartThenFlipCursor;
  uint *nextPolygonList;
  uint *polygonList;
  int cullResult;
  int vertexCount;
  double f1AfterCall;
  double forwardedFpr1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  int backFacing;
  int clippedCount [5];
  
  runBackFacingThenFlipRemaining = -1;
  texEnableBitsThenPolygonVertexCountThenRunVertexCount = _gleTexEnableBits(glContext);
  lightingEnabled = *(byte *)(glContext + 0x30aa);
  twoSidedLighting = false;
  if ((lightingEnabled != 0) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(uint *)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = (int)(*(int *)(glContext + 0x4858) - vertexCursor) >> 8;
  if (vertexCount < 4) {
    return;
  }
  batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount);
  if ((batchClipCodes & 0xff00) != 0) {
    return;
  }
  texturingEnabled = texEnableBitsThenPolygonVertexCountThenRunVertexCount != 0;
  forwardedFpr1 = f1AfterCall;
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e4) != '\0')) {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
  }
  if (*(char *)(glContext + 0x50b4) != '\0') {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
  }
  lightingActive = (int)-(uint)lightingEnabled < 0;
  if (lightingActive) {
applyLightingTexturingHook:
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
  }
  else {
    if (!texturingEnabled) goto chooseClippedOrUnclippedDraw;
    if (*(char *)(glContext + 0x53e6) != '\0') goto applyLightingTexturingHook;
  }
  if ((texturingEnabled) && (*(char *)(glContext + 0x53e5) != '\0')) {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
  }
chooseClippedOrUnclippedDraw:
  if (((batchClipCodes & 0xff) != 0) || (*(char *)(glContext + 0x4e18) != '\0')) {
    if (texturingEnabled) {
      forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
    }
    facingChanged = false;
    quadCursorThenNextQuadStartThenFlipCursor = vertexCursor;
    spareList = *(uint **)(glContext + 0x4874);
    polygonList = *(uint **)(glContext + 0x4870);
joined_r0x000f0cf4:
    do {
      if ((vertexCursor + vertexCount * 0x100) - 0x400 < quadCursorThenNextQuadStartThenFlipCursor) {
        return;
      }
      nextQuadStartThenRunStart = quadCursorThenNextQuadStartThenFlipCursor + 0x200;
      *polygonList = quadCursorThenNextQuadStartThenFlipCursor;
      polygonList[1] = quadCursorThenNextQuadStartThenFlipCursor + 0x100;
      polygonList[2] = quadCursorThenNextQuadStartThenFlipCursor + 0x300;
      polygonList[3] = nextQuadStartThenRunStart;
      *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
      nextSpareListThenPolygonVertexCursor = spareList;
      nextPolygonList = polygonList;
      texEnableBitsThenPolygonVertexCountThenRunVertexCount = 4;
      quadCursorThenNextQuadStartThenFlipCursor = nextQuadStartThenRunStart;
    } while ((*(char *)(glContext + 0x4e18) != '\0') &&
            (forwardedFpr1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,4,spareList,clippedCount,forwardedFpr1,incomingFpr2,
                                                incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                incomingStackWord_ffffff78,incomingStackWord_ffffff80),
            nextSpareListThenPolygonVertexCursor = polygonList, nextPolygonList = spareList, texEnableBitsThenPolygonVertexCountThenRunVertexCount = clippedCount[0], clippedCount[0] == 0));
    spareList = nextSpareListThenPolygonVertexCursor;
    polygonList = nextPolygonList;
    if ((batchClipCodes & 0xff) != 0) goto code_r0x000f0d68;
    goto cullTestPolygon;
  }
  if (texturingEnabled) {
    forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
  }
  if (faceTestNeeded == '\0') {
    if (lightingActive) {
      (**(code **)(glContext + 0x4de8))(glContext,vertexCursor,vertexCount);
    }
    (**(code **)(glContext + 0x46d4))
              (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCount,
               *(ushort *)(glContext + 0x34d0) - 0x1b00);
  }
  else {
    lastQuadStart = (vertexCursor + vertexCount * 0x100) - 0x400;
    do {
      facingChanged = false;
      texEnableBitsThenPolygonVertexCountThenRunVertexCount = 0;
      quadCursorThenNextQuadStartThenFlipCursor = vertexCursor;
      do {
        while( true ) {
          nextQuadStartThenRunStart = quadCursorThenNextQuadStartThenFlipCursor;
          if (lastQuadStart < vertexCursor) goto flushRunVertices;
          quadCursorThenNextQuadStartThenFlipCursor = vertexCursor + 0x200;
          cullResult = ((undefined4 (*)())_gleCullQuad)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x300,quadCursorThenNextQuadStartThenFlipCursor,&backFacing,forwardedFpr1
                                ,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                incomingStackWord_ffffff80,incomingStackWord_ffffff88);
          forwardedFpr1 = f1AfterCall1;
          if (cullResult != 0) break;
          if (runBackFacingThenFlipRemaining != backFacing) {
            facingChanged = true;
          }
          if ((facingChanged) && (0 < texEnableBitsThenPolygonVertexCountThenRunVertexCount)) goto flushRunVertices;
          texEnableBitsThenPolygonVertexCountThenRunVertexCount = texEnableBitsThenPolygonVertexCountThenRunVertexCount + 2;
          runBackFacingThenFlipRemaining = backFacing;
          vertexCursor = quadCursorThenNextQuadStartThenFlipCursor;
          quadCursorThenNextQuadStartThenFlipCursor = nextQuadStartThenRunStart;
        }
        vertexCursor = quadCursorThenNextQuadStartThenFlipCursor;
      } while (texEnableBitsThenPolygonVertexCountThenRunVertexCount < 1);
flushRunVertices:
      texEnableBitsThenPolygonVertexCountThenRunVertexCount = texEnableBitsThenPolygonVertexCountThenRunVertexCount + 2;
      if (3 < texEnableBitsThenPolygonVertexCountThenRunVertexCount) {
        if (twoSidedLighting) {
          if (facingChanged) {
            quadCursorThenNextQuadStartThenFlipCursor = nextQuadStartThenRunStart;
            do {
              *(byte *)(quadCursorThenNextQuadStartThenFlipCursor + 0x7e) = *(byte *)(quadCursorThenNextQuadStartThenFlipCursor + 0x7e) | 6;
              quadCursorThenNextQuadStartThenFlipCursor = quadCursorThenNextQuadStartThenFlipCursor + 0x100;
            } while ((int)quadCursorThenNextQuadStartThenFlipCursor <= (int)(nextQuadStartThenRunStart + 0x100));
          }
          faceLightFunc = *(code **)(runBackFacingThenFlipRemaining * 4 + glContext + 0x4de8);
lightRunVertices:
          (*faceLightFunc)(glContext,nextQuadStartThenRunStart,texEnableBitsThenPolygonVertexCountThenRunVertexCount);
        }
        else if (lightingActive) {
          faceLightFunc = *(code **)(glContext + 0x4de8);
          goto lightRunVertices;
        }
        if (runBackFacingThenFlipRemaining == 0) {
          facePolygonMode = *(ushort *)(glContext + 0x34d0);
        }
        else {
          facePolygonMode = *(ushort *)(glContext + 0x34d2);
        }
        forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46d4))
                                   (*(undefined4 *)(glContext + 0x4688), nextQuadStartThenRunStart, texEnableBitsThenPolygonVertexCountThenRunVertexCount, facePolygonMode - 0x1b00);
      }
    } while (vertexCursor <= lastQuadStart);
  }
  return;
code_r0x000f0d68:
  forwardedFpr1 = (double)_gleClipPoly(glContext,nextPolygonList,texEnableBitsThenPolygonVertexCountThenRunVertexCount,batchClipCodes & 0xff,nextSpareListThenPolygonVertexCursor,clippedCount,1);
  if (clippedCount[0] == 0) goto joined_r0x000f0cf4;
  if (0 < clippedCount[0]) {
    spareList = nextPolygonList;
    polygonList = nextSpareListThenPolygonVertexCursor;
    texEnableBitsThenPolygonVertexCountThenRunVertexCount = clippedCount[0];
  }
cullTestPolygon:
  if ((faceTestNeeded != '\0') &&
     (cullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,texEnableBitsThenPolygonVertexCountThenRunVertexCount,&backFacing), forwardedFpr1 = f1AfterCall2,
     cullResultThenBackFacing != 0)) goto joined_r0x000f0cf4;
  cullResultThenBackFacing = backFacing;
  if (runBackFacingThenFlipRemaining != backFacing) {
    facingChanged = true;
  }
  if (twoSidedLighting) {
    if (facingChanged) {
      nextSpareListThenPolygonVertexCursor = polygonList;
      runBackFacingThenFlipRemaining = texEnableBitsThenPolygonVertexCountThenRunVertexCount;
      if (0 < texEnableBitsThenPolygonVertexCountThenRunVertexCount) {
        do {
          *(byte *)(*nextSpareListThenPolygonVertexCursor + 0x7e) = *(byte *)(*nextSpareListThenPolygonVertexCursor + 0x7e) | 6;
          runBackFacingThenFlipRemaining = runBackFacingThenFlipRemaining + -1;
          nextSpareListThenPolygonVertexCursor = nextSpareListThenPolygonVertexCursor + 1;
        } while (runBackFacingThenFlipRemaining != 0);
      }
      facingChanged = false;
    }
    faceLightFunc = *(code **)(backFacing * 4 + glContext + 0x4df0);
  }
  else {
    if (!lightingActive) goto selectFacePolygonMode;
    faceLightFunc = *(code **)(glContext + 0x4df0);
  }
  (*faceLightFunc)(glContext,polygonList,texEnableBitsThenPolygonVertexCountThenRunVertexCount);
selectFacePolygonMode:
  if (cullResultThenBackFacing == 0) {
    facePolygonMode = *(ushort *)(glContext + 0x34d0);
  }
  else {
    facePolygonMode = *(ushort *)(glContext + 0x34d2);
  }
  forwardedFpr1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                             (*(undefined4 *)(glContext + 0x4688), polygonList, texEnableBitsThenPolygonVertexCountThenRunVertexCount, facePolygonMode - 0x1b00);
  runBackFacingThenFlipRemaining = cullResultThenBackFacing;
  goto joined_r0x000f0cf4;
}

/* _gleRenderFlatQuadStripFunc_body @ 0xf0eac (1336 bytes) */
void _gleRenderFlatQuadStripFunc_body(glContext)
  int glContext;
{
  bool lightingEnabled;
  bool texturingEnabledThenFacingChanged;
  char faceTestNeeded;
  ushort facePolygonMode;
  bool twoSidedLighting;
  uint runStart;
  int texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset;
  uint lastQuadStart;
  uint batchClipCodes;
  int litVertex;
  int runBackFacingThenPolygonVertexCount;
  uint *nextSpareList;
  uint *spareList;
  char lightingPending;
  int litVertexIndex;
  uint quadLastVertexPtr;
  uint vertexCursor;
  uint runStartThenNextQuadStart;
  uint cullPathNextQuadStart;
  uint *nextPolygonList;
  uint *polygonList;
  int cullResult;
  int lightFaceIndex;
  int vertexCount;
  double f1AfterCall;
  double lastCalleeF1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  int backFacing;
  int clippedVertexCount [5];
  
  runBackFacingThenPolygonVertexCount = -1;
  texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset = _gleTexEnableBits(glContext);
  lightingPending = *(char *)(glContext + 0x30aa);
  twoSidedLighting = false;
  lightingEnabled = lightingPending != '\0';
  if ((lightingEnabled) && (*(char *)(glContext + 0x30ac) != '\0')) {
    twoSidedLighting = true;
  }
  vertexCursor = *(uint *)(glContext + 0x4854);
  faceTestNeeded = *(char *)(glContext + 0x34de);
  vertexCount = (int)(*(int *)(glContext + 0x4858) - vertexCursor) >> 8;
  if ((3 < vertexCount) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCount), (batchClipCodes & 0xff00) == 0)) {
    texturingEnabledThenFacingChanged = texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset != 0;
    lastCalleeF1 = f1AfterCall;
    if ((texturingEnabledThenFacingChanged) && (*(char *)(glContext + 0x53e4) != '\0')) {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53dc))(glContext, vertexCursor, vertexCount);
    }
    if (*(char *)(glContext + 0x50b4) != '\0') {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCount);
    }
    if (texturingEnabledThenFacingChanged) {
      if (*(char *)(glContext + 0x53e6) != '\0') {
        lightingPending = '\0';
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5068))(glContext, vertexCursor, vertexCount);
      }
      if (*(char *)(glContext + 0x53e5) != '\0') {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x53e0))(glContext, vertexCursor, vertexCount);
      }
    }
    if (((batchClipCodes & 0xff) != 0) || (*(char *)(glContext + 0x4e18) != '\0')) {
      if (texturingEnabledThenFacingChanged) {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x5074))(glContext, vertexCursor, vertexCount, 0);
      }
      runStartThenNextQuadStart = vertexCursor;
      spareList = *(uint **)(glContext + 0x4874);
      polygonList = *(uint **)(glContext + 0x4870);
joined_r0x000f1240:
      do {
        runStart = runStartThenNextQuadStart;
        if ((vertexCursor + vertexCount * 0x100) - 0x400 < runStart) {
          return;
        }
        runStartThenNextQuadStart = runStart + 0x200;
        quadLastVertexPtr = runStart + 0x300;
        *polygonList = runStart;
        polygonList[1] = runStart + 0x100;
        polygonList[2] = quadLastVertexPtr;
        polygonList[3] = runStartThenNextQuadStart;
        *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x485c);
        nextSpareList = spareList;
        nextPolygonList = polygonList;
        runBackFacingThenPolygonVertexCount = 4;
      } while ((*(char *)(glContext + 0x4e18) != '\0') &&
              (lastCalleeF1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,4,spareList,clippedVertexCount,lastCalleeF1,incomingFpr2,
                                                  incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                  incomingStackWord_ffffff78,incomingStackWord_ffffff80),
              nextSpareList = polygonList, nextPolygonList = spareList, runBackFacingThenPolygonVertexCount = clippedVertexCount[0], clippedVertexCount[0] == 0));
      spareList = nextSpareList;
      polygonList = nextPolygonList;
      if ((batchClipCodes & 0xff) != 0) goto code_r0x000f12b4;
      goto cullTestPolygon;
    }
    if (texturingEnabledThenFacingChanged) {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x506c))(glContext, vertexCursor, vertexCount, 0);
    }
    if (faceTestNeeded == '\0') {
      if (lightingEnabled) {
        runBackFacingThenPolygonVertexCount = 0;
        if (-1 < vertexCount + -4) {
          texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset = vertexCursor + 0x300;
          do {
            if (lightingPending != '\0') {
              (**(code **)(glContext + 0x5068))(glContext,texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset,1);
            }
            runBackFacingThenPolygonVertexCount = runBackFacingThenPolygonVertexCount + 2;
            (**(code **)(glContext + 0x4de8))(glContext,texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset,1);
            texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset = texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset + 0x200;
          } while (runBackFacingThenPolygonVertexCount <= vertexCount + -4);
        }
      }
      (**(code **)(glContext + 0x46d4))
                (*(undefined4 *)(glContext + 0x4688),vertexCursor,vertexCount,
                 *(ushort *)(glContext + 0x34d0) - 0x1b00);
    }
    else {
      lastQuadStart = (vertexCursor + vertexCount * 0x100) - 0x400;
      do {
        texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset = 0;
        texturingEnabledThenFacingChanged = false;
        cullPathNextQuadStart = vertexCursor;
        do {
          while( true ) {
            runStart = cullPathNextQuadStart;
            if (lastQuadStart < vertexCursor) goto flushRunVertices;
            cullPathNextQuadStart = vertexCursor + 0x200;
            cullResult = ((undefined4 (*)())_gleCullQuad)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x300,cullPathNextQuadStart,&backFacing,
                                  lastCalleeF1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78
                                  ,incomingStackWord_ffffff80,incomingStackWord_ffffff88);
            lastCalleeF1 = f1AfterCall1;
            if (cullResult != 0) break;
            if (runBackFacingThenPolygonVertexCount != backFacing) {
              texturingEnabledThenFacingChanged = true;
            }
            if ((texturingEnabledThenFacingChanged) && (0 < texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset)) goto flushRunVertices;
            texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset = texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset + 2;
            runBackFacingThenPolygonVertexCount = backFacing;
            vertexCursor = cullPathNextQuadStart;
            cullPathNextQuadStart = runStart;
          }
          vertexCursor = cullPathNextQuadStart;
        } while (texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset < 1);
flushRunVertices:
        if (3 < texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset + 2) {
          if (lightingEnabled) {
            lightFaceIndex = runBackFacingThenPolygonVertexCount;
            if (!twoSidedLighting) {
              lightFaceIndex = 0;
            }
            litVertexIndex = 0;
            if (-1 < texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset + -2) {
              litVertex = runStart + 0x300;
              do {
                if (lightingPending != '\0') {
                  (**(code **)(glContext + 0x5068))(glContext,litVertex,1);
                }
                litVertexIndex = litVertexIndex + 2;
                (**(code **)(lightFaceIndex * 4 + glContext + 0x4de8))(glContext,litVertex,1);
                litVertex = litVertex + 0x200;
              } while (litVertexIndex <= texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset + -2);
            }
          }
          if (runBackFacingThenPolygonVertexCount == 0) {
            facePolygonMode = *(ushort *)(glContext + 0x34d0);
          }
          else {
            facePolygonMode = *(ushort *)(glContext + 0x34d2);
          }
          lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46d4))
                                     (*(undefined4 *)(glContext + 0x4688), runStart, texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset + 2, facePolygonMode - 0x1b00);
        }
      } while (vertexCursor <= lastQuadStart);
    }
  }
  return;
code_r0x000f12b4:
  lastCalleeF1 = (double)_gleClipPoly(glContext,nextPolygonList,runBackFacingThenPolygonVertexCount,batchClipCodes & 0xff,nextSpareList,clippedVertexCount,1);
  if (clippedVertexCount[0] != 0) {
    if (0 < clippedVertexCount[0]) {
      spareList = nextPolygonList;
      polygonList = nextSpareList;
      runBackFacingThenPolygonVertexCount = clippedVertexCount[0];
    }
cullTestPolygon:
    if ((faceTestNeeded == '\0') ||
       (texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,runBackFacingThenPolygonVertexCount,&backFacing), lastCalleeF1 = f1AfterCall2,
       texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset == 0)) {
      if (lightingPending != '\0') {
        (**(code **)(glContext + 0x5068))(glContext,quadLastVertexPtr,1);
      }
      if (lightingEnabled) {
        texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset = 0x4de0;
        if (twoSidedLighting) {
          texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset = backFacing * 4 + 0x4de0;
        }
        (**(code **)(glContext + texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset + 8))(glContext,quadLastVertexPtr,1);
      }
      *(undefined8 *)(*polygonList + 0x30) = *(undefined8 *)(runStart + 0x330);
      *(undefined8 *)(*polygonList + 0x38) = *(undefined8 *)(runStart + 0x338);
      if (backFacing == 0) {
        facePolygonMode = *(ushort *)(glContext + 0x34d0);
      }
      else {
        facePolygonMode = *(ushort *)(glContext + 0x34d2);
      }
      lastCalleeF1 = (double)(**(double ( **)(int,int,int,int))(glContext + 0x46e0))
                                 (*(undefined4 *)(glContext + 0x4688), polygonList, runBackFacingThenPolygonVertexCount, facePolygonMode - 0x1b00);
    }
  }
  goto joined_r0x000f1240;
}

/* _gleSelectPolygonFunc_body @ 0xf13e8 (664 bytes) */
void _gleSelectPolygonFunc_body(glContext)
  int glContext;
{
  char cullFaceEnabled;
  bool vertexProgramPath;
  bool vertexProgramTwoSide;
  int *polygonListCursor;
  int *polygonVertexCursor;
  int *clipOutputList;
  uint flipRemaining;
  uint batchClipCodes;
  int cullResult;
  undefined4 computeClipCodes;
  int *spareList;
  int *polygonList;
  uint polygonVertexCount;
  int vertexCursorThenCullResultThenFlippedVertex;
  uint remaining;
  double f1AfterCall;
  double lastCalleeF1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff88;
  double incomingStackWord_ffffff90;
  uint clippedVertexCount;
  undefined4 backFacing [5];
  
  vertexProgramPath = false;
  backFacing[0] = 0;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    vertexProgramPath = true;
  }
  vertexProgramTwoSide = false;
  if ((vertexProgramPath) && (*(char *)(glContext + 0x4666) != '\0')) {
    vertexProgramTwoSide = true;
  }
  cullFaceEnabled = *(char *)(glContext + 0x34da);
  vertexCursorThenCullResultThenFlippedVertex = *(int *)(glContext + 0x4854);
  if ((((int)*(short *)(glContext + 0x487c) != 0) &&
      (polygonVertexCount = (uint)(*(int *)(glContext + 0x4858) - vertexCursorThenCullResultThenFlippedVertex) /
                (uint)(int)*(short *)(glContext + 0x487c), 2 < (int)polygonVertexCount)) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursorThenCullResultThenFlippedVertex,polygonVertexCount), (batchClipCodes & 0xff00) == 0)) {
    lastCalleeF1 = f1AfterCall;
    if (vertexProgramPath) {
      vertexCursorThenCullResultThenFlippedVertex = *(int *)(glContext + 0x4864);
    }
    else if (*(char *)(glContext + 0x4e18) != '\0') {
      lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursorThenCullResultThenFlippedVertex, polygonVertexCount);
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if ((cullFaceEnabled == '\0') ||
         (cullResult = ((int (*)())_gleCullPolygonStack)(glContext,vertexCursorThenCullResultThenFlippedVertex,polygonVertexCount,0,backFacing), cullResult == 0)) {
        if ((vertexProgramPath) && (vertexProgramTwoSide)) {
          _gleVPFlipColors(glContext,vertexCursorThenCullResultThenFlippedVertex,polygonVertexCount,backFacing[0]);
        }
        _gleSelectPolygon(glContext,vertexCursorThenCullResultThenFlippedVertex,polygonVertexCount);
      }
    }
    else {
      polygonList = *(int **)(glContext + 0x4870);
      spareList = *(int **)(glContext + 0x4874);
      polygonListCursor = polygonList;
      remaining = polygonVertexCount;
      if (0 < (int)polygonVertexCount) {
        do {
          *polygonListCursor = vertexCursorThenCullResultThenFlippedVertex;
          vertexCursorThenCullResultThenFlippedVertex = vertexCursorThenCullResultThenFlippedVertex + 0x100;
          remaining = remaining - 1;
          polygonListCursor = polygonListCursor + 1;
        } while (remaining != 0);
      }
      if (vertexProgramPath) {
        *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
      }
      computeClipCodes = 0;
      clipOutputList = spareList;
      if (*(char *)(glContext + 0x4e18) != '\0') {
        ((double (*)())_gleClipPolyPlane)(glContext,polygonList,polygonVertexCount,spareList,&clippedVertexCount,lastCalleeF1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,
                          incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff88,incomingStackWord_ffffff90);
        if (clippedVertexCount == 0) {
          return;
        }
        computeClipCodes = 1;
        clipOutputList = polygonList;
        polygonList = spareList;
        polygonVertexCount = clippedVertexCount;
      }
      if ((batchClipCodes & 0xff) != 0) {
        _gleClipPoly(glContext,polygonList,polygonVertexCount,batchClipCodes & 0xff,clipOutputList,&clippedVertexCount,computeClipCodes);
        if (clippedVertexCount == 0) {
          return;
        }
        if (0 < (int)clippedVertexCount) {
          polygonList = clipOutputList;
          polygonVertexCount = clippedVertexCount;
        }
      }
      if ((cullFaceEnabled == '\0') ||
         (vertexCursorThenCullResultThenFlippedVertex = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,polygonVertexCount,backFacing), vertexCursorThenCullResultThenFlippedVertex == 0)) {
        if ((vertexProgramPath) && ((vertexProgramTwoSide && (polygonVertexCursor = polygonList, flipRemaining = polygonVertexCount, 0 < (int)polygonVertexCount)))) {
          do {
            vertexCursorThenCullResultThenFlippedVertex = *polygonVertexCursor;
            polygonVertexCursor = polygonVertexCursor + 1;
            _gleVPFlipColors(glContext,vertexCursorThenCullResultThenFlippedVertex,1,backFacing[0]);
            flipRemaining = flipRemaining - 1;
          } while (flipRemaining != 0);
        }
        _gleSelectPolygonPtr(glContext,polygonList,polygonVertexCount);
      }
    }
  }
  return;
}

/* _gleSelectTrianglesFunc_body @ 0xf1684 (848 bytes) */
void _gleSelectTrianglesFunc_body(glContext)
  int glContext;
{
  char cullFaceEnabled;
  bool fixedFunctionPath;
  bool orientationChanged;
  bool vertexProgramTwoSide;
  uint *nextPolygonList;
  undefined4 vertexEndValue;
  uint resumeCursor;
  uint batchClipCodes;
  int cullResult;
  int flipRemaining;
  int runBackFacingThenPolygonVertexCount;
  uint *spareList;
  uint *nextSpareList;
  uint *polygonVertexCursor;
  uint *polygonList;
  uint vertexCountThenLastTriangleStart;
  uint nextRunStart;
  uint runStart;
  uint vertexCursor;
  int runVertexCount;
  int cullResultThenBackFacing;
  double f1AfterCall;
  double f1AfterHookCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clippedVertexCount [6];
  
  runBackFacingThenPolygonVertexCount = -1;
  fixedFunctionPath = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    fixedFunctionPath = true;
  }
  fixedFunctionPath = !fixedFunctionPath;
  vertexProgramTwoSide = false;
  if ((!fixedFunctionPath) && (*(char *)(glContext + 0x4666) != '\0')) {
    vertexProgramTwoSide = true;
  }
  cullFaceEnabled = *(char *)(glContext + 0x34da);
  vertexCursor = *(uint *)(glContext + 0x4854);
  if ((((int)*(short *)(glContext + 0x487c) != 0) &&
      (vertexCountThenLastTriangleStart = (*(int *)(glContext + 0x4858) - vertexCursor) / (uint)(int)*(short *)(glContext + 0x487c),
      2 < (int)vertexCountThenLastTriangleStart)) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCountThenLastTriangleStart), (batchClipCodes & 0xff00) == 0)) {
    f1AfterHookCall = f1AfterCall;
    if (fixedFunctionPath) {
      if (*(char *)(glContext + 0x4e18) != '\0') {
        f1AfterHookCall = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCountThenLastTriangleStart);
      }
    }
    else {
      vertexCursor = *(uint *)(glContext + 0x4864);
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (cullFaceEnabled == '\0') {
        _gleSelectTriangles(glContext,vertexCursor,vertexCountThenLastTriangleStart);
      }
      else {
        vertexCountThenLastTriangleStart = (vertexCursor + vertexCountThenLastTriangleStart * 0x100) - 0x300;
        do {
          orientationChanged = false;
          runVertexCount = 0;
          resumeCursor = vertexCursor;
          runStart = vertexCursor;
          if (vertexCursor <= vertexCountThenLastTriangleStart) {
            do {
              cullResult = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x200,0,&backFacing,
                                       f1AfterHookCall,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                       incomingStackWord_ffffff78,incomingStackWord_ffffff80);
              f1AfterHookCall = f1AfterHookCall;
              if (cullResult == 0) {
                if (runBackFacingThenPolygonVertexCount != backFacing) {
                  orientationChanged = true;
                }
                if ((orientationChanged) && (resumeCursor = vertexCursor, 0 < runVertexCount)) break;
                runVertexCount = runVertexCount + 3;
                runBackFacingThenPolygonVertexCount = backFacing;
                nextRunStart = runStart;
              }
              else {
                nextRunStart = vertexCursor + 0x300;
                resumeCursor = nextRunStart;
                if (0 < runVertexCount) break;
              }
              vertexCursor = vertexCursor + 0x300;
              resumeCursor = vertexCursor;
              runStart = nextRunStart;
            } while (vertexCursor <= vertexCountThenLastTriangleStart);
            if (2 < runVertexCount) {
              if ((!fixedFunctionPath) && (vertexProgramTwoSide)) {
                _gleVPFlipColors(glContext,runStart,runVertexCount,runBackFacingThenPolygonVertexCount);
              }
              f1AfterHookCall = (double)_gleSelectTriangles(glContext,runStart,runVertexCount);
            }
          }
          vertexCursor = resumeCursor;
        } while (resumeCursor <= vertexCountThenLastTriangleStart);
      }
    }
    else {
      polygonList = *(uint **)(glContext + 0x4870);
      vertexCountThenLastTriangleStart = (vertexCursor + vertexCountThenLastTriangleStart * 0x100) - 0x300;
      spareList = *(uint **)(glContext + 0x4874);
      if (vertexCursor <= vertexCountThenLastTriangleStart) {
        do {
          polygonList[1] = vertexCursor + 0x100;
          polygonList[2] = vertexCursor + 0x200;
          *polygonList = vertexCursor;
          if (fixedFunctionPath) {
            vertexEndValue = *(undefined4 *)(glContext + 0x485c);
          }
          else {
            vertexEndValue = *(undefined4 *)(glContext + 0x4854);
          }
          *(undefined4 *)(glContext + 0x4858) = vertexEndValue;
          nextSpareList = spareList;
          nextPolygonList = polygonList;
          runBackFacingThenPolygonVertexCount = 3;
          if ((*(char *)(glContext + 0x4e18) == '\0') ||
             (f1AfterHookCall = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clippedVertexCount,f1AfterHookCall,incomingFpr2,
                                                 incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                 incomingStackWord_ffffff78,incomingStackWord_ffffff80),
             nextSpareList = polygonList, nextPolygonList = spareList, runBackFacingThenPolygonVertexCount = clippedVertexCount[0], clippedVertexCount[0] != 0)) {
            polygonList = nextPolygonList;
            spareList = nextSpareList;
            if ((batchClipCodes & 0xff) != 0) {
              f1AfterHookCall = (double)_gleClipPoly(glContext,polygonList,runBackFacingThenPolygonVertexCount,batchClipCodes & 0xff,nextSpareList,clippedVertexCount,1);
              if (clippedVertexCount[0] == 0) goto nextTriangle;
              if (0 < clippedVertexCount[0]) {
                spareList = polygonList;
                polygonList = nextSpareList;
                runBackFacingThenPolygonVertexCount = clippedVertexCount[0];
              }
            }
            if ((cullFaceEnabled == '\0') ||
               (cullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,runBackFacingThenPolygonVertexCount,&backFacing),
               f1AfterHookCall = f1AfterCall2, cullResultThenBackFacing == 0)) {
              cullResultThenBackFacing = backFacing;
              if ((!fixedFunctionPath) && ((vertexProgramTwoSide && (polygonVertexCursor = polygonList, flipRemaining = runBackFacingThenPolygonVertexCount, 0 < runBackFacingThenPolygonVertexCount)))) {
                do {
                  _gleVPFlipColors(glContext,*polygonVertexCursor,1,cullResultThenBackFacing);
                  flipRemaining = flipRemaining + -1;
                  polygonVertexCursor = polygonVertexCursor + 1;
                } while (flipRemaining != 0);
              }
              f1AfterHookCall = (double)_gleSelectPolygonPtr(glContext,polygonList,runBackFacingThenPolygonVertexCount);
            }
          }
nextTriangle:
          vertexCursor = vertexCursor + 0x300;
        } while (vertexCursor <= vertexCountThenLastTriangleStart);
      }
    }
  }
  return;
}

/* _gleSelectTriangleStripFunc_body @ 0xf19d8 (996 bytes) */
void _gleSelectTriangleStripFunc_body(glContext)
  int glContext;
{
  char cullFaceEnabled;
  bool noVertexProgram;
  bool facingChanged;
  bool windingFlip;
  bool vertexProgramTwoSide;
  uint runStart;
  uint *nextPolygonList;
  undefined4 batchEndReset;
  uint batchClipCodesThenLastTriangleStartVertex;
  int runVertexCount;
  int remaining;
  int cullResult;
  int lastBackFacingThenPolygonVertexCount;
  uint runStartStripParityThenLastTriangleStartVertex;
  uint *spareList;
  uint *nextSpareList;
  uint *flipCursor;
  int *triangleVertexList;
  uint newRunStart;
  uint vertexCountThenNextRunStripParity;
  int runTriangleCountThenCullResultThenBackFacing;
  uint *polygonVertexList;
  uint nextVertex;
  uint stripParityThenDrawStartVertex;
  uint vertexCursor;
  double f1AfterCall;
  double lastCalleeF1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clippedCount [5];
  
  lastBackFacingThenPolygonVertexCount = -1;
  noVertexProgram = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    noVertexProgram = true;
  }
  noVertexProgram = !noVertexProgram;
  vertexProgramTwoSide = false;
  if ((!noVertexProgram) && (*(char *)(glContext + 0x4666) != '\0')) {
    vertexProgramTwoSide = true;
  }
  runStartStripParityThenLastTriangleStartVertex = 0;
  cullFaceEnabled = *(char *)(glContext + 0x34da);
  vertexCursor = *(uint *)(glContext + 0x4854);
  if ((((int)*(short *)(glContext + 0x487c) != 0) &&
      (vertexCountThenNextRunStripParity = (*(int *)(glContext + 0x4858) - vertexCursor) / (uint)(int)*(short *)(glContext + 0x487c),
      2 < (int)vertexCountThenNextRunStripParity)) &&
     (batchClipCodesThenLastTriangleStartVertex = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCountThenNextRunStripParity), (batchClipCodesThenLastTriangleStartVertex & 0xff00) == 0)) {
    lastCalleeF1 = f1AfterCall;
    if (noVertexProgram) {
      if (*(char *)(glContext + 0x4e18) != '\0') {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCountThenNextRunStripParity);
      }
    }
    else {
      vertexCursor = *(uint *)(glContext + 0x4864);
    }
    if (((batchClipCodesThenLastTriangleStartVertex & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (cullFaceEnabled == '\0') {
        _gleSelectTriangleStrip(glContext,vertexCursor,vertexCountThenNextRunStripParity);
      }
      else {
        triangleVertexList = *(int **)(glContext + 0x4870);
        batchClipCodesThenLastTriangleStartVertex = (vertexCursor + vertexCountThenNextRunStripParity * 0x100) - 0x300;
        vertexCountThenNextRunStripParity = 0;
        do {
          facingChanged = false;
          runTriangleCountThenCullResultThenBackFacing = 0;
          stripParityThenDrawStartVertex = vertexCountThenNextRunStripParity;
          runStart = vertexCursor;
          while (vertexCountThenNextRunStripParity = stripParityThenDrawStartVertex, vertexCursor <= batchClipCodesThenLastTriangleStartVertex) {
            nextVertex = vertexCursor + 0x100;
            cullResult = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,nextVertex,vertexCursor + 0x200,stripParityThenDrawStartVertex,&backFacing,lastCalleeF1,
                                     incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                     incomingStackWord_ffffff80);
            lastCalleeF1 = f1AfterCall1;
            if (cullResult == 0) {
              if (lastBackFacingThenPolygonVertexCount != backFacing) {
                facingChanged = true;
              }
              if ((facingChanged) && (0 < runTriangleCountThenCullResultThenBackFacing)) break;
              if (runTriangleCountThenCullResultThenBackFacing == 0) {
                runStartStripParityThenLastTriangleStartVertex = stripParityThenDrawStartVertex;
              }
              runTriangleCountThenCullResultThenBackFacing = runTriangleCountThenCullResultThenBackFacing + 1;
              lastBackFacingThenPolygonVertexCount = backFacing;
              newRunStart = runStart;
            }
            else {
              newRunStart = nextVertex;
              vertexCountThenNextRunStripParity = stripParityThenDrawStartVertex ^ 1;
              vertexCursor = nextVertex;
              if (0 < runTriangleCountThenCullResultThenBackFacing) break;
            }
            stripParityThenDrawStartVertex = stripParityThenDrawStartVertex ^ 1;
            vertexCursor = nextVertex;
            runStart = newRunStart;
          }
          runVertexCount = runTriangleCountThenCullResultThenBackFacing + 2;
          if (2 < runVertexCount) {
            if ((!noVertexProgram) && (vertexProgramTwoSide)) {
              _gleVPFlipColors(glContext,runStart,runVertexCount,lastBackFacingThenPolygonVertexCount);
            }
            stripParityThenDrawStartVertex = runStart;
            if (runStartStripParityThenLastTriangleStartVertex != 0) {
              stripParityThenDrawStartVertex = runStart + 0x100;
              triangleVertexList[2] = runStart;
              runVertexCount = runTriangleCountThenCullResultThenBackFacing + 1;
              *triangleVertexList = runStart + 0x200;
              triangleVertexList[1] = stripParityThenDrawStartVertex;
              lastCalleeF1 = (double)_gleSelectPolygonPtr(glContext,triangleVertexList,3);
              if (runVertexCount < 3) goto nextStripTriangle;
            }
            lastCalleeF1 = (double)_gleSelectTriangleStrip(glContext,stripParityThenDrawStartVertex,runVertexCount);
          }
nextStripTriangle: ;
        } while (vertexCursor <= batchClipCodesThenLastTriangleStartVertex);
      }
    }
    else {
      polygonVertexList = *(uint **)(glContext + 0x4870);
      runStartStripParityThenLastTriangleStartVertex = (vertexCursor + vertexCountThenNextRunStripParity * 0x100) - 0x300;
      spareList = *(uint **)(glContext + 0x4874);
      if (vertexCursor <= runStartStripParityThenLastTriangleStartVertex) {
        windingFlip = false;
        do {
          windingFlip = !windingFlip;
          if (windingFlip) {
            polygonVertexList[2] = vertexCursor + 0x200;
            *polygonVertexList = vertexCursor;
          }
          else {
            *polygonVertexList = vertexCursor + 0x200;
            polygonVertexList[2] = vertexCursor;
          }
          vertexCursor = vertexCursor + 0x100;
          polygonVertexList[1] = vertexCursor;
          if (noVertexProgram) {
            batchEndReset = *(undefined4 *)(glContext + 0x485c);
          }
          else {
            batchEndReset = *(undefined4 *)(glContext + 0x4854);
          }
          *(undefined4 *)(glContext + 0x4858) = batchEndReset;
          nextSpareList = spareList;
          lastBackFacingThenPolygonVertexCount = 3;
          nextPolygonList = polygonVertexList;
          if ((*(char *)(glContext + 0x4e18) == '\0') ||
             (lastCalleeF1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonVertexList,3,spareList,clippedCount,lastCalleeF1,incomingFpr2,
                                                 incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                 incomingStackWord_ffffff78,incomingStackWord_ffffff80),
             nextSpareList = polygonVertexList, lastBackFacingThenPolygonVertexCount = clippedCount[0], nextPolygonList = spareList, clippedCount[0] != 0)) {
            polygonVertexList = nextPolygonList;
            spareList = nextSpareList;
            if ((batchClipCodesThenLastTriangleStartVertex & 0xff) != 0) {
              lastCalleeF1 = (double)_gleClipPoly(glContext,polygonVertexList,lastBackFacingThenPolygonVertexCount,batchClipCodesThenLastTriangleStartVertex & 0xff,nextSpareList,clippedCount,1);
              if (clippedCount[0] == 0) goto nextStripTriangleAfterClip;
              if (0 < clippedCount[0]) {
                spareList = polygonVertexList;
                lastBackFacingThenPolygonVertexCount = clippedCount[0];
                polygonVertexList = nextSpareList;
              }
            }
            if ((cullFaceEnabled == '\0') ||
               (runTriangleCountThenCullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonVertexList,lastBackFacingThenPolygonVertexCount,&backFacing),
               lastCalleeF1 = f1AfterCall2, runTriangleCountThenCullResultThenBackFacing == 0)) {
              runTriangleCountThenCullResultThenBackFacing = backFacing;
              if ((!noVertexProgram) && ((vertexProgramTwoSide && (remaining = lastBackFacingThenPolygonVertexCount, flipCursor = polygonVertexList, 0 < lastBackFacingThenPolygonVertexCount)))) {
                do {
                  _gleVPFlipColors(glContext,*flipCursor,1,runTriangleCountThenCullResultThenBackFacing);
                  remaining = remaining + -1;
                  flipCursor = flipCursor + 1;
                } while (remaining != 0);
              }
              lastCalleeF1 = (double)_gleSelectPolygonPtr(glContext,polygonVertexList,lastBackFacingThenPolygonVertexCount);
            }
          }
nextStripTriangleAfterClip: ;
        } while (vertexCursor <= runStartStripParityThenLastTriangleStartVertex);
      }
    }
  }
  return;
}

/* _gleSelectTriangleFanFunc_body @ 0xf1dc0 (860 bytes) */
void _gleSelectTriangleFanFunc_body(glContext)
  int glContext;
{
  char cullFaceEnabled;
  bool noVertexProgram;
  bool facingChanged;
  bool vertexProgramTwoSide;
  int *nextPolygonList;
  undefined4 batchEndReset;
  uint fanVertexCursor;
  uint batchClipCodes;
  int cullTriangleResult;
  int remainingFlipCount;
  int runBackFacingThenPolygonVertexCount;
  int *spareList;
  int *swapTargetListThenFlipCursor;
  uint runStart;
  uint nextFanVertex;
  int vertexCursor;
  int *polygonList;
  uint vertexCountThenSecondLastVertexAddr;
  int runVertexCountThenCullResultThenBackFacing;
  uint nextFanVertexThenRunStart;
  uint secondFanVertex;
  double f1AfterCall;
  double lastCalleeF1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  int backFacing;
  int clippedVertexCount [5];
  
  runBackFacingThenPolygonVertexCount = -1;
  noVertexProgram = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    noVertexProgram = true;
  }
  noVertexProgram = !noVertexProgram;
  vertexProgramTwoSide = false;
  if ((!noVertexProgram) && (*(char *)(glContext + 0x4666) != '\0')) {
    vertexProgramTwoSide = true;
  }
  cullFaceEnabled = *(char *)(glContext + 0x34da);
  vertexCursor = *(int *)(glContext + 0x4854);
  if ((((int)*(short *)(glContext + 0x487c) != 0) &&
      (vertexCountThenSecondLastVertexAddr = (uint)(*(int *)(glContext + 0x4858) - vertexCursor) /
                (uint)(int)*(short *)(glContext + 0x487c), 2 < (int)vertexCountThenSecondLastVertexAddr)) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCountThenSecondLastVertexAddr), (batchClipCodes & 0xff00) == 0)) {
    lastCalleeF1 = f1AfterCall;
    if (noVertexProgram) {
      if (*(char *)(glContext + 0x4e18) != '\0') {
        lastCalleeF1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCountThenSecondLastVertexAddr);
      }
    }
    else {
      vertexCursor = *(int *)(glContext + 0x4864);
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (cullFaceEnabled == '\0') {
        _gleSelectTriangleFan(glContext,vertexCursor,vertexCursor + 0x100,vertexCountThenSecondLastVertexAddr - 1);
      }
      else {
        fanVertexCursor = vertexCursor + 0x100;
        vertexCountThenSecondLastVertexAddr = (vertexCursor + vertexCountThenSecondLastVertexAddr * 0x100) - 0x200;
        do {
          facingChanged = false;
          runVertexCountThenCullResultThenBackFacing = 0;
          nextFanVertexThenRunStart = fanVertexCursor;
          do {
            while( true ) {
              runStart = nextFanVertexThenRunStart;
              if (vertexCountThenSecondLastVertexAddr < fanVertexCursor) goto flushRunVertices;
              nextFanVertexThenRunStart = fanVertexCursor + 0x100;
              cullTriangleResult = ((undefined4 (*)())_gleCullTriangle)(glContext,vertexCursor,fanVertexCursor,nextFanVertexThenRunStart,0,&backFacing,lastCalleeF1,incomingFpr2,incomingFpr3,
                                       incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,incomingStackWord_ffffff78,
                                       incomingStackWord_ffffff80);
              lastCalleeF1 = f1AfterCall1;
              if (cullTriangleResult != 0) break;
              if (runBackFacingThenPolygonVertexCount != backFacing) {
                facingChanged = true;
              }
              if ((facingChanged) && (0 < runVertexCountThenCullResultThenBackFacing)) goto flushRunVertices;
              runVertexCountThenCullResultThenBackFacing = runVertexCountThenCullResultThenBackFacing + 1;
              runBackFacingThenPolygonVertexCount = backFacing;
              fanVertexCursor = nextFanVertexThenRunStart;
              nextFanVertexThenRunStart = runStart;
            }
            fanVertexCursor = nextFanVertexThenRunStart;
          } while (runVertexCountThenCullResultThenBackFacing < 1);
flushRunVertices:
          runVertexCountThenCullResultThenBackFacing = runVertexCountThenCullResultThenBackFacing + 1;
          if (1 < runVertexCountThenCullResultThenBackFacing) {
            if ((!noVertexProgram) && (vertexProgramTwoSide)) {
              _gleVPFlipColors(glContext,runStart,runVertexCountThenCullResultThenBackFacing,runBackFacingThenPolygonVertexCount);
            }
            lastCalleeF1 = (double)_gleSelectTriangleFan(glContext,vertexCursor,runStart,runVertexCountThenCullResultThenBackFacing);
          }
        } while (fanVertexCursor <= vertexCountThenSecondLastVertexAddr);
      }
    }
    else {
      polygonList = *(int **)(glContext + 0x4870);
      vertexCountThenSecondLastVertexAddr = (vertexCursor + vertexCountThenSecondLastVertexAddr * 0x100) - 0x200;
      spareList = *(int **)(glContext + 0x4874);
      if (vertexCursor + 0x100U <= vertexCountThenSecondLastVertexAddr) {
        secondFanVertex = vertexCursor + 0x100U;
        do {
          nextFanVertex = secondFanVertex + 0x100;
          *polygonList = vertexCursor;
          polygonList[1] = secondFanVertex;
          polygonList[2] = nextFanVertex;
          if (noVertexProgram) {
            batchEndReset = *(undefined4 *)(glContext + 0x485c);
          }
          else {
            batchEndReset = *(undefined4 *)(glContext + 0x4854);
          }
          *(undefined4 *)(glContext + 0x4858) = batchEndReset;
          swapTargetListThenFlipCursor = spareList;
          nextPolygonList = polygonList;
          runBackFacingThenPolygonVertexCount = 3;
          if ((*(char *)(glContext + 0x4e18) == '\0') ||
             (lastCalleeF1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,3,spareList,clippedVertexCount,lastCalleeF1,incomingFpr2,
                                                 incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                 incomingStackWord_ffffff78,incomingStackWord_ffffff80),
             swapTargetListThenFlipCursor = polygonList, nextPolygonList = spareList, runBackFacingThenPolygonVertexCount = clippedVertexCount[0], clippedVertexCount[0] != 0)) {
            polygonList = nextPolygonList;
            spareList = swapTargetListThenFlipCursor;
            if ((batchClipCodes & 0xff) != 0) {
              lastCalleeF1 = (double)_gleClipPoly(glContext,polygonList,runBackFacingThenPolygonVertexCount,batchClipCodes & 0xff,swapTargetListThenFlipCursor,clippedVertexCount,1);
              if (clippedVertexCount[0] == 0) goto nextFanTriangle;
              if (0 < clippedVertexCount[0]) {
                spareList = polygonList;
                polygonList = swapTargetListThenFlipCursor;
                runBackFacingThenPolygonVertexCount = clippedVertexCount[0];
              }
            }
            if ((cullFaceEnabled == '\0') ||
               (runVertexCountThenCullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,runBackFacingThenPolygonVertexCount,&backFacing),
               lastCalleeF1 = f1AfterCall2, runVertexCountThenCullResultThenBackFacing == 0)) {
              runVertexCountThenCullResultThenBackFacing = backFacing;
              if ((!noVertexProgram) && ((vertexProgramTwoSide && (swapTargetListThenFlipCursor = polygonList, remainingFlipCount = runBackFacingThenPolygonVertexCount, 0 < runBackFacingThenPolygonVertexCount)))) {
                do {
                  _gleVPFlipColors(glContext,*swapTargetListThenFlipCursor,1,runVertexCountThenCullResultThenBackFacing);
                  remainingFlipCount = remainingFlipCount + -1;
                  swapTargetListThenFlipCursor = swapTargetListThenFlipCursor + 1;
                } while (remainingFlipCount != 0);
              }
              lastCalleeF1 = (double)_gleSelectPolygonPtr(glContext,polygonList,runBackFacingThenPolygonVertexCount);
            }
          }
nextFanTriangle:
          secondFanVertex = nextFanVertex;
        } while (nextFanVertex <= vertexCountThenSecondLastVertexAddr);
      }
    }
  }
  return;
}

/* _gleSelectQuadsFunc_body @ 0xf2120 (856 bytes) */
void _gleSelectQuadsFunc_body(glContext)
  int glContext;
{
  char cullFaceEnabled;
  bool vertexProgramThenFixedFunctionPath;
  bool facingChanged;
  bool flipColorsNeeded;
  uint *newPolygonList;
  undefined4 bufferEnd;
  uint nextRunStartThenResumeCursor;
  uint batchClipCodes;
  int cullResultThenFlipCount;
  int lastBackFacingThenPolygonVertexCount;
  uint *spareList;
  uint *oldPolygonListThenVertexPtrCursor;
  uint vertexCountThenLastQuadStart;
  uint *polygonList;
  uint runStart;
  uint vertexCursor;
  int runVertexCountThenCullResultThenBackFacing;
  double f1AfterCall;
  double forwardedFloatArg1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  int backFacing;
  int clipCount [6];
  
  lastBackFacingThenPolygonVertexCount = -1;
  vertexProgramThenFixedFunctionPath = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    vertexProgramThenFixedFunctionPath = true;
  }
  vertexProgramThenFixedFunctionPath = !vertexProgramThenFixedFunctionPath;
  flipColorsNeeded = false;
  if ((!vertexProgramThenFixedFunctionPath) && (*(char *)(glContext + 0x4666) != '\0')) {
    flipColorsNeeded = true;
  }
  cullFaceEnabled = *(char *)(glContext + 0x34da);
  vertexCursor = *(uint *)(glContext + 0x4854);
  if ((((int)*(short *)(glContext + 0x487c) != 0) &&
      (vertexCountThenLastQuadStart = (*(int *)(glContext + 0x4858) - vertexCursor) / (uint)(int)*(short *)(glContext + 0x487c),
      3 < (int)vertexCountThenLastQuadStart)) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCountThenLastQuadStart), (batchClipCodes & 0xff00) == 0)) {
    forwardedFloatArg1 = f1AfterCall;
    if (vertexProgramThenFixedFunctionPath) {
      if (*(char *)(glContext + 0x4e18) != '\0') {
        forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCountThenLastQuadStart);
      }
    }
    else {
      vertexCursor = *(uint *)(glContext + 0x4864);
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (cullFaceEnabled == '\0') {
        _gleSelectQuads(glContext,vertexCursor,vertexCountThenLastQuadStart);
      }
      else {
        vertexCountThenLastQuadStart = (vertexCursor + vertexCountThenLastQuadStart * 0x100) - 0x400;
        do {
          facingChanged = false;
          runVertexCountThenCullResultThenBackFacing = 0;
          runStart = vertexCursor;
          nextRunStartThenResumeCursor = vertexCursor;
          if (vertexCursor <= vertexCountThenLastQuadStart) {
            do {
              cullResultThenFlipCount = ((undefined4 (*)())_gleCullQuad)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x200,vertexCursor + 0x300,
                                   &backFacing,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                   incomingStackWord_ffffff78,incomingStackWord_ffffff80,incomingStackWord_ffffff88);
              forwardedFloatArg1 = forwardedFloatArg1;
              if (cullResultThenFlipCount == 0) {
                if (lastBackFacingThenPolygonVertexCount != backFacing) {
                  facingChanged = true;
                }
                if ((facingChanged) && (nextRunStartThenResumeCursor = vertexCursor, 0 < runVertexCountThenCullResultThenBackFacing)) break;
                runVertexCountThenCullResultThenBackFacing = runVertexCountThenCullResultThenBackFacing + 4;
                lastBackFacingThenPolygonVertexCount = backFacing;
                nextRunStartThenResumeCursor = runStart;
              }
              else {
                nextRunStartThenResumeCursor = vertexCursor + 0x400;
                if (0 < runVertexCountThenCullResultThenBackFacing) break;
              }
              vertexCursor = vertexCursor + 0x400;
              runStart = nextRunStartThenResumeCursor;
              nextRunStartThenResumeCursor = vertexCursor;
            } while (vertexCursor <= vertexCountThenLastQuadStart);
            if (3 < runVertexCountThenCullResultThenBackFacing) {
              if ((!vertexProgramThenFixedFunctionPath) && (flipColorsNeeded)) {
                _gleVPFlipColors(glContext,runStart,runVertexCountThenCullResultThenBackFacing,lastBackFacingThenPolygonVertexCount);
              }
              forwardedFloatArg1 = (double)_gleSelectQuads(glContext,runStart,runVertexCountThenCullResultThenBackFacing);
            }
          }
          vertexCursor = nextRunStartThenResumeCursor;
        } while (nextRunStartThenResumeCursor <= vertexCountThenLastQuadStart);
      }
    }
    else {
      polygonList = *(uint **)(glContext + 0x4870);
      vertexCountThenLastQuadStart = (vertexCursor + vertexCountThenLastQuadStart * 0x100) - 0x400;
      spareList = *(uint **)(glContext + 0x4874);
      if (vertexCursor <= vertexCountThenLastQuadStart) {
        do {
          polygonList[1] = vertexCursor + 0x100;
          polygonList[2] = vertexCursor + 0x200;
          polygonList[3] = vertexCursor + 0x300;
          *polygonList = vertexCursor;
          if (vertexProgramThenFixedFunctionPath) {
            bufferEnd = *(undefined4 *)(glContext + 0x485c);
          }
          else {
            bufferEnd = *(undefined4 *)(glContext + 0x4854);
          }
          *(undefined4 *)(glContext + 0x4858) = bufferEnd;
          oldPolygonListThenVertexPtrCursor = spareList;
          lastBackFacingThenPolygonVertexCount = 4;
          newPolygonList = polygonList;
          if ((*(char *)(glContext + 0x4e18) == '\0') ||
             (forwardedFloatArg1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,4,spareList,clipCount,forwardedFloatArg1,incomingFpr2,
                                                 incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                 incomingStackWord_ffffff78,incomingStackWord_ffffff80),
             oldPolygonListThenVertexPtrCursor = polygonList, lastBackFacingThenPolygonVertexCount = clipCount[0], newPolygonList = spareList, clipCount[0] != 0)) {
            polygonList = newPolygonList;
            spareList = oldPolygonListThenVertexPtrCursor;
            if ((batchClipCodes & 0xff) != 0) {
              forwardedFloatArg1 = (double)_gleClipPoly(glContext,polygonList,lastBackFacingThenPolygonVertexCount,batchClipCodes & 0xff,oldPolygonListThenVertexPtrCursor,clipCount,1);
              if (clipCount[0] == 0) goto nextQuad;
              if (0 < clipCount[0]) {
                spareList = polygonList;
                lastBackFacingThenPolygonVertexCount = clipCount[0];
                polygonList = oldPolygonListThenVertexPtrCursor;
              }
            }
            if ((cullFaceEnabled == '\0') ||
               (runVertexCountThenCullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,lastBackFacingThenPolygonVertexCount,&backFacing),
               forwardedFloatArg1 = f1AfterCall2, runVertexCountThenCullResultThenBackFacing == 0)) {
              runVertexCountThenCullResultThenBackFacing = backFacing;
              if ((!vertexProgramThenFixedFunctionPath) && ((flipColorsNeeded && (oldPolygonListThenVertexPtrCursor = polygonList, cullResultThenFlipCount = lastBackFacingThenPolygonVertexCount, 0 < lastBackFacingThenPolygonVertexCount)))) {
                do {
                  _gleVPFlipColors(glContext,*oldPolygonListThenVertexPtrCursor,1,runVertexCountThenCullResultThenBackFacing);
                  cullResultThenFlipCount = cullResultThenFlipCount + -1;
                  oldPolygonListThenVertexPtrCursor = oldPolygonListThenVertexPtrCursor + 1;
                } while (cullResultThenFlipCount != 0);
              }
              forwardedFloatArg1 = (double)_gleSelectPolygonPtr(glContext,polygonList,lastBackFacingThenPolygonVertexCount);
            }
          }
nextQuad:
          vertexCursor = vertexCursor + 0x400;
        } while (vertexCursor <= vertexCountThenLastQuadStart);
      }
    }
  }
  return;
}

/* _gleSelectQuadStripFunc_body @ 0xf247c (856 bytes) */
void _gleSelectQuadStripFunc_body(glContext)
  int glContext;
{
  char cullFaceEnabled;
  bool vertexProgramThenFixedFunctionPath;
  bool facingChanged;
  bool flipColorsNeeded;
  uint *newPolygonList;
  undefined4 bufferEnd;
  uint nextQuadStartThenRunStart;
  uint batchClipCodes;
  int cullResultThenFlipCount;
  int runBackFacingThenPolygonVertexCount;
  uint *spareList;
  uint *oldPolygonListThenVertexPtrCursor;
  uint runStartThenNextQuadStart;
  uint vertexCountThenLastQuadStart;
  int runVertexCountThenCullResultThenBackFacing;
  uint *polygonList;
  uint vertexCursor;
  double f1AfterCall;
  double forwardedFloatArg1;
  double f1AfterCall1;
  double f1AfterCall2;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  double incomingStackWord_ffffff78;
  double incomingStackWord_ffffff80;
  double incomingStackWord_ffffff88;
  int backFacing;
  int clipCount [6];
  
  runBackFacingThenPolygonVertexCount = -1;
  vertexProgramThenFixedFunctionPath = false;
  if ((*(char *)(glContext + 0x4664) != '\0') || (*(int *)(glContext + 0x5434) != 0)) {
    vertexProgramThenFixedFunctionPath = true;
  }
  vertexProgramThenFixedFunctionPath = !vertexProgramThenFixedFunctionPath;
  flipColorsNeeded = false;
  if ((!vertexProgramThenFixedFunctionPath) && (*(char *)(glContext + 0x4666) != '\0')) {
    flipColorsNeeded = true;
  }
  cullFaceEnabled = *(char *)(glContext + 0x34da);
  vertexCursor = *(uint *)(glContext + 0x4854);
  if ((((int)*(short *)(glContext + 0x487c) != 0) &&
      (vertexCountThenLastQuadStart = (*(int *)(glContext + 0x4858) - vertexCursor) / (uint)(int)*(short *)(glContext + 0x487c),
      3 < (int)vertexCountThenLastQuadStart)) &&
     (batchClipCodes = (**(code **)(glContext + 0x5060))(glContext,vertexCursor,vertexCountThenLastQuadStart), (batchClipCodes & 0xff00) == 0)) {
    forwardedFloatArg1 = f1AfterCall;
    if (vertexProgramThenFixedFunctionPath) {
      if (*(char *)(glContext + 0x4e18) != '\0') {
        forwardedFloatArg1 = (double)(**(double ( **)(int,int,int))(glContext + 0x5064))(glContext, vertexCursor, vertexCountThenLastQuadStart);
      }
    }
    else {
      vertexCursor = *(uint *)(glContext + 0x4864);
    }
    if (((batchClipCodes & 0xff) == 0) && (*(char *)(glContext + 0x4e18) == '\0')) {
      if (cullFaceEnabled == '\0') {
        _gleSelectQuadStrip(glContext,vertexCursor,vertexCountThenLastQuadStart);
      }
      else {
        vertexCountThenLastQuadStart = (vertexCursor + vertexCountThenLastQuadStart * 0x100) - 0x400;
        do {
          facingChanged = false;
          runVertexCountThenCullResultThenBackFacing = 0;
          nextQuadStartThenRunStart = vertexCursor;
          do {
            while( true ) {
              runStartThenNextQuadStart = nextQuadStartThenRunStart;
              if (vertexCountThenLastQuadStart < vertexCursor) goto flushRunVertices;
              nextQuadStartThenRunStart = vertexCursor + 0x200;
              cullResultThenFlipCount = ((undefined4 (*)())_gleCullQuad)(glContext,vertexCursor,vertexCursor + 0x100,vertexCursor + 0x300,nextQuadStartThenRunStart,&backFacing,
                                   forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                   incomingStackWord_ffffff78,incomingStackWord_ffffff80,incomingStackWord_ffffff88);
              forwardedFloatArg1 = f1AfterCall1;
              if (cullResultThenFlipCount != 0) break;
              if (runBackFacingThenPolygonVertexCount != backFacing) {
                facingChanged = true;
              }
              if ((facingChanged) && (0 < runVertexCountThenCullResultThenBackFacing)) goto flushRunVertices;
              runVertexCountThenCullResultThenBackFacing = runVertexCountThenCullResultThenBackFacing + 2;
              runBackFacingThenPolygonVertexCount = backFacing;
              vertexCursor = nextQuadStartThenRunStart;
              nextQuadStartThenRunStart = runStartThenNextQuadStart;
            }
            vertexCursor = nextQuadStartThenRunStart;
          } while (runVertexCountThenCullResultThenBackFacing < 1);
flushRunVertices:
          runVertexCountThenCullResultThenBackFacing = runVertexCountThenCullResultThenBackFacing + 2;
          if (3 < runVertexCountThenCullResultThenBackFacing) {
            if ((!vertexProgramThenFixedFunctionPath) && (flipColorsNeeded)) {
              _gleVPFlipColors(glContext,runStartThenNextQuadStart,runVertexCountThenCullResultThenBackFacing,runBackFacingThenPolygonVertexCount);
            }
            forwardedFloatArg1 = (double)_gleSelectQuadStrip(glContext,runStartThenNextQuadStart,runVertexCountThenCullResultThenBackFacing);
          }
        } while (vertexCursor <= vertexCountThenLastQuadStart);
      }
    }
    else {
      polygonList = *(uint **)(glContext + 0x4870);
      spareList = *(uint **)(glContext + 0x4874);
      vertexCountThenLastQuadStart = (vertexCursor + vertexCountThenLastQuadStart * 0x100) - 0x400;
      if (vertexCursor <= vertexCountThenLastQuadStart) {
        do {
          runStartThenNextQuadStart = vertexCursor + 0x200;
          polygonList[1] = vertexCursor + 0x100;
          polygonList[2] = vertexCursor + 0x300;
          *polygonList = vertexCursor;
          polygonList[3] = runStartThenNextQuadStart;
          if (vertexProgramThenFixedFunctionPath) {
            bufferEnd = *(undefined4 *)(glContext + 0x485c);
          }
          else {
            bufferEnd = *(undefined4 *)(glContext + 0x4854);
          }
          *(undefined4 *)(glContext + 0x4858) = bufferEnd;
          oldPolygonListThenVertexPtrCursor = spareList;
          runBackFacingThenPolygonVertexCount = 4;
          newPolygonList = polygonList;
          if ((*(char *)(glContext + 0x4e18) == '\0') ||
             (forwardedFloatArg1 = (double)((double (*)())_gleClipPolyPlane)(glContext,polygonList,4,spareList,clipCount,forwardedFloatArg1,incomingFpr2,
                                                 incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                                                 incomingStackWord_ffffff78,incomingStackWord_ffffff80),
             oldPolygonListThenVertexPtrCursor = polygonList, runBackFacingThenPolygonVertexCount = clipCount[0], newPolygonList = spareList, clipCount[0] != 0)) {
            polygonList = newPolygonList;
            spareList = oldPolygonListThenVertexPtrCursor;
            if ((batchClipCodes & 0xff) != 0) {
              forwardedFloatArg1 = (double)_gleClipPoly(glContext,polygonList,runBackFacingThenPolygonVertexCount,batchClipCodes & 0xff,oldPolygonListThenVertexPtrCursor,clipCount,1);
              if (clipCount[0] == 0) goto nextQuadStripQuad;
              if (0 < clipCount[0]) {
                spareList = polygonList;
                runBackFacingThenPolygonVertexCount = clipCount[0];
                polygonList = oldPolygonListThenVertexPtrCursor;
              }
            }
            if ((cullFaceEnabled == '\0') ||
               (runVertexCountThenCullResultThenBackFacing = ((int (*)())_gleCullPolygonPtrStack)(glContext,polygonList,runBackFacingThenPolygonVertexCount,&backFacing),
               forwardedFloatArg1 = f1AfterCall2, runVertexCountThenCullResultThenBackFacing == 0)) {
              runVertexCountThenCullResultThenBackFacing = backFacing;
              if ((!vertexProgramThenFixedFunctionPath) && ((flipColorsNeeded && (oldPolygonListThenVertexPtrCursor = polygonList, cullResultThenFlipCount = runBackFacingThenPolygonVertexCount, 0 < runBackFacingThenPolygonVertexCount)))) {
                do {
                  _gleVPFlipColors(glContext,*oldPolygonListThenVertexPtrCursor,1,runVertexCountThenCullResultThenBackFacing);
                  cullResultThenFlipCount = cullResultThenFlipCount + -1;
                  oldPolygonListThenVertexPtrCursor = oldPolygonListThenVertexPtrCursor + 1;
                } while (cullResultThenFlipCount != 0);
              }
              forwardedFloatArg1 = (double)_gleSelectPolygonPtr(glContext,polygonList,runBackFacingThenPolygonVertexCount);
            }
          }
nextQuadStripQuad:
          vertexCursor = runStartThenNextQuadStart;
        } while (runStartThenNextQuadStart <= vertexCountThenLastQuadStart);
      }
    }
  }
  return;
}

/* _gleFlushAtomicFunc @ 0xf27d4 (64 bytes) */
void _gleFlushAtomicFunc(glContext)
  int glContext;
{
  (**(code **)(glContext + 0x4a08))(glContext);
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  _glePopMaterials(glContext);
  return;
}

/* _gleFlushAtomicTCLRDirtyFunc @ 0xf2814 (172 bytes) */
void _gleFlushAtomicTCLRDirtyFunc(int glContext,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  if ((((*(char *)(glContext + 0x7580) != '\0') && ((*(uint *)(glContext + 0x486c) & 1) != 0)) &&
      (*(char *)(*(int *)(glContext + 0x468c) + 0x7a) == '\0')) &&
     ((*(char *)(glContext + 0x4664) == '\0' && (*(int *)(glContext + 0x5434) == 0)))) {
    ((undefined4 (*)())_gleForceToSoftwareTCL)(glContext,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
                    
                    
    (**(code **)(glContext + 0x4a0c))(glContext);
    return;
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  return;
}

/* _gleFlushLineLoopFunc @ 0xf28c0 (212 bytes) */
void _gleFlushLineLoopFunc(glContext)
  int glContext;
{
  int byteOffset;
  short vertexSizeBytes;
  undefined8 *srcCursor;
  undefined8 *dstCursor;
  int copyIndexThenRemaining;
  undefined8 copyWord;
  undefined8 lastVertexCopy [33];
  
  if (*(char *)(glContext + 0x4a18) == '\0') {
    vertexSizeBytes = *(short *)(glContext + 0x487c);
    copyIndexThenRemaining = 0;
    if ((int)vertexSizeBytes >> 3 < 1) goto computeVertexCopyCount;
    do {
      byteOffset = copyIndexThenRemaining * 8;
      copyIndexThenRemaining = copyIndexThenRemaining + 1;
      *(undefined8 *)(byteOffset + *(int *)(glContext + 0x4854) + -0x100) =
           *(undefined8 *)(byteOffset + *(int *)(glContext + 0x4854));
    } while (copyIndexThenRemaining < (int)vertexSizeBytes >> 3);
  }
  vertexSizeBytes = *(short *)(glContext + 0x487c);
computeVertexCopyCount:
  copyIndexThenRemaining = (int)vertexSizeBytes >> 3;
  if (0 < copyIndexThenRemaining) {
    dstCursor = lastVertexCopy;
    srcCursor = (undefined8 *)(*(int *)(glContext + 0x4858) + -0x100);
    do {
      copyWord = *srcCursor;
      srcCursor = srcCursor + 1;
      *dstCursor = copyWord;
      dstCursor = dstCursor + 1;
      copyIndexThenRemaining = copyIndexThenRemaining + -1;
    } while (copyIndexThenRemaining != 0);
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  *(undefined1 *)(glContext + 0x4a18) = 1;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  _glePopMaterials(glContext);
  _gleSubmitVertexCopy(glContext,lastVertexCopy);
  return;
}

/* _gleFlushLineLoopTCLFunc @ 0xf2994 (180 bytes) */
void _gleFlushLineLoopTCLFunc(glContext)
  int glContext;
{
  int copyByteOffset;
  int vertexBufferEnd;
  int vertexStride;
  int vertexBufferStart;
  uint doublewordsLeft;
  
  (**(code **)(glContext + 0x4a08))(glContext);
  vertexStride = (int)*(short *)(glContext + 0x487c);
  vertexBufferStart = *(int *)(glContext + 0x4854);
  if (*(char *)(glContext + 0x4a18) == '\0') {
    copyByteOffset = 0;
    if (0 < vertexStride) {
      doublewordsLeft = vertexStride + 7U >> 3;
      do {
        *(undefined8 *)(vertexBufferStart + -0x100 + copyByteOffset) = *(undefined8 *)(vertexBufferStart + copyByteOffset);
        copyByteOffset = copyByteOffset + 8;
        doublewordsLeft = doublewordsLeft - 1;
      } while (doublewordsLeft != 0);
    }
    *(undefined1 *)(glContext + 0x4a18) = 1;
  }
  copyByteOffset = 0;
  vertexBufferEnd = *(int *)(glContext + 0x4858);
  if (0 < vertexStride) {
    doublewordsLeft = vertexStride + 7U >> 3;
    do {
      *(undefined8 *)(vertexBufferStart + copyByteOffset) = *(undefined8 *)((vertexBufferEnd - vertexStride) + copyByteOffset);
      copyByteOffset = copyByteOffset + 8;
      doublewordsLeft = doublewordsLeft - 1;
    } while (doublewordsLeft != 0);
  }
  *(int *)(glContext + 0x4858) = vertexBufferStart + vertexStride;
  return;
}

/* _gleFlushLineLoopTCLRDirtyFunc @ 0xf2a48 (292 bytes) */
void _gleFlushLineLoopTCLRDirtyFunc(int glContext,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  int vertexBufferBase;
  int copyByteOffset;
  int vertexSize;
  int vertexWriteCursor;
  uint remainingQwords;
  
  if ((((*(char *)(glContext + 0x7580) != '\0') && ((*(uint *)(glContext + 0x486c) & 1) != 0)) &&
      (*(char *)(*(int *)(glContext + 0x468c) + 0x7a) == '\0')) &&
     ((*(char *)(glContext + 0x4664) == '\0' && (*(int *)(glContext + 0x5434) == 0)))) {
    ((undefined4 (*)())_gleForceToSoftwareTCL)(glContext,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
                    
                    
    (**(code **)(glContext + 0x4a0c))(glContext);
    return;
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  vertexSize = (int)*(short *)(glContext + 0x487c);
  vertexBufferBase = *(int *)(glContext + 0x4854);
  if (*(char *)(glContext + 0x4a18) == '\0') {
    copyByteOffset = 0;
    if (0 < vertexSize) {
      remainingQwords = vertexSize + 7U >> 3;
      do {
        *(undefined8 *)(vertexBufferBase + -0x100 + copyByteOffset) = *(undefined8 *)(vertexBufferBase + copyByteOffset);
        copyByteOffset = copyByteOffset + 8;
        remainingQwords = remainingQwords - 1;
      } while (remainingQwords != 0);
    }
    *(undefined1 *)(glContext + 0x4a18) = 1;
  }
  copyByteOffset = 0;
  vertexWriteCursor = *(int *)(glContext + 0x4858);
  if (0 < vertexSize) {
    remainingQwords = vertexSize + 7U >> 3;
    do {
      *(undefined8 *)(vertexBufferBase + copyByteOffset) = *(undefined8 *)((vertexWriteCursor - vertexSize) + copyByteOffset);
      copyByteOffset = copyByteOffset + 8;
      remainingQwords = remainingQwords - 1;
    } while (remainingQwords != 0);
  }
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(int *)(glContext + 0x4858) = vertexBufferBase + vertexSize;
  return;
}

/* _gleFlushLineStripFunc @ 0xf2b6c (140 bytes) */
void _gleFlushLineStripFunc(glContext)
  int glContext;
{
  int doubleWordCountThenRemaining;
  undefined8 *srcCursor;
  undefined8 *dstCursor;
  undefined8 copiedWord;
  undefined8 lastVertexCopy [33];
  
  doubleWordCountThenRemaining = (int)*(short *)(glContext + 0x487c) >> 3;
  if (0 < doubleWordCountThenRemaining) {
    dstCursor = lastVertexCopy;
    srcCursor = (undefined8 *)(*(int *)(glContext + 0x4858) + -0x100);
    do {
      copiedWord = *srcCursor;
      srcCursor = srcCursor + 1;
      *dstCursor = copiedWord;
      dstCursor = dstCursor + 1;
      doubleWordCountThenRemaining = doubleWordCountThenRemaining + -1;
    } while (doubleWordCountThenRemaining != 0);
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  *(undefined1 *)(glContext + 0x4a18) = 1;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  _glePopMaterials(glContext);
  _gleSubmitVertexCopy(glContext,lastVertexCopy);
  return;
}

/* _gleFlushLineStripTCLFunc @ 0xf2bf8 (124 bytes) */
void _gleFlushLineStripTCLFunc(glContext)
  int glContext;
{
  int copyOffset;
  int vertexBufferEnd;
  int vertexSize;
  int vertexBufferStart;
  uint remaining;
  
  (**(code **)(glContext + 0x4a08))(glContext);
  vertexSize = (int)*(short *)(glContext + 0x487c);
  copyOffset = 0;
  vertexBufferEnd = *(int *)(glContext + 0x4858);
  *(undefined1 *)(glContext + 0x4a18) = 1;
  vertexBufferStart = *(int *)(glContext + 0x4854);
  if (0 < vertexSize) {
    remaining = vertexSize + 7U >> 3;
    do {
      *(undefined8 *)(vertexBufferStart + copyOffset) = *(undefined8 *)((vertexBufferEnd - vertexSize) + copyOffset);
      copyOffset = copyOffset + 8;
      remaining = remaining - 1;
    } while (remaining != 0);
  }
  *(int *)(glContext + 0x4858) = vertexBufferStart + vertexSize;
  return;
}

/* _gleFlushLineStripTCLRDirtyFunc @ 0xf2c74 (236 bytes) */
void _gleFlushLineStripTCLRDirtyFunc(int glContext,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  int bufferStart;
  int copyOffset;
  int vertexStride;
  int oldWriteCursor;
  uint remaining;
  
  if ((((*(char *)(glContext + 0x7580) != '\0') && ((*(uint *)(glContext + 0x486c) & 1) != 0)) &&
      (*(char *)(*(int *)(glContext + 0x468c) + 0x7a) == '\0')) &&
     ((*(char *)(glContext + 0x4664) == '\0' && (*(int *)(glContext + 0x5434) == 0)))) {
    ((undefined4 (*)())_gleForceToSoftwareTCL)(glContext,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
                    
                    
    (**(code **)(glContext + 0x4a0c))(glContext);
    return;
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  vertexStride = (int)*(short *)(glContext + 0x487c);
  copyOffset = 0;
  oldWriteCursor = *(int *)(glContext + 0x4858);
  *(undefined1 *)(glContext + 0x4a18) = 1;
  bufferStart = *(int *)(glContext + 0x4854);
  if (0 < vertexStride) {
    remaining = vertexStride + 7U >> 3;
    do {
      *(undefined8 *)(bufferStart + copyOffset) = *(undefined8 *)((oldWriteCursor - vertexStride) + copyOffset);
      copyOffset = copyOffset + 8;
      remaining = remaining - 1;
    } while (remaining != 0);
  }
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(int *)(glContext + 0x4858) = bufferStart + vertexStride;
  return;
}

/* _gleFlushTriQuadStripFunc @ 0xf2d60 (196 bytes) */
void _gleFlushTriQuadStripFunc(glContext)
  int glContext;
{
  short vertexSizeBytes;
  int copyRemaining;
  undefined8 *srcCursor;
  undefined8 *dstCursor;
  undefined8 copyWord;
  undefined8 secondLastVertexCopy [32];
  undefined8 lastVertexCopy [33];
  
  vertexSizeBytes = *(short *)(glContext + 0x487c);
  copyRemaining = (int)vertexSizeBytes >> 3;
  if (0 < copyRemaining) {
    dstCursor = secondLastVertexCopy;
    srcCursor = (undefined8 *)(*(int *)(glContext + 0x4858) + -0x200);
    do {
      copyWord = *srcCursor;
      srcCursor = srcCursor + 1;
      *dstCursor = copyWord;
      dstCursor = dstCursor + 1;
      copyRemaining = copyRemaining + -1;
    } while (copyRemaining != 0);
  }
  copyRemaining = (int)vertexSizeBytes >> 3;
  if (0 < copyRemaining) {
    dstCursor = lastVertexCopy;
    srcCursor = (undefined8 *)(*(int *)(glContext + 0x4858) + -0x100);
    do {
      copyWord = *srcCursor;
      srcCursor = srcCursor + 1;
      *dstCursor = copyWord;
      dstCursor = dstCursor + 1;
      copyRemaining = copyRemaining + -1;
    } while (copyRemaining != 0);
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  _glePopMaterials(glContext);
  _gleSubmitVertexCopy(glContext,secondLastVertexCopy);
  _gleSubmitVertexCopy(glContext,lastVertexCopy);
  return;
}

/* _gleFlushTriQuadStripTCLFunc @ 0xf2e24 (120 bytes) */
void _gleFlushTriQuadStripTCLFunc(glContext)
  int glContext;
{
  short vertexSize;
  int copyBytes;
  int copyOffset;
  int vertexBufferEnd;
  int vertexBufferStart;
  uint remaining;
  
  (**(code **)(glContext + 0x4a08))(glContext);
  vertexSize = *(short *)(glContext + 0x487c);
  copyOffset = 0;
  vertexBufferEnd = *(int *)(glContext + 0x4858);
  copyBytes = vertexSize * 2;
  vertexBufferStart = *(int *)(glContext + 0x4854);
  if (0 < copyBytes) {
    remaining = copyBytes + 7U >> 3;
    do {
      *(undefined8 *)(vertexBufferStart + copyOffset) = *(undefined8 *)(vertexBufferEnd + vertexSize * -2 + copyOffset);
      copyOffset = copyOffset + 8;
      remaining = remaining - 1;
    } while (remaining != 0);
  }
  *(int *)(glContext + 0x4858) = vertexBufferStart + copyBytes;
  return;
}

/* _gleFlushTriQuadStripTCLRDirtyFunc @ 0xf2e9c (232 bytes) */
void _gleFlushTriQuadStripTCLRDirtyFunc(int glContext,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  short vertexStride;
  int carriedBytes;
  int bufferStart;
  int copyOffset;
  int oldWriteCursor;
  uint remaining;
  
  if ((((*(char *)(glContext + 0x7580) != '\0') && ((*(uint *)(glContext + 0x486c) & 1) != 0)) &&
      (*(char *)(*(int *)(glContext + 0x468c) + 0x7a) == '\0')) &&
     ((*(char *)(glContext + 0x4664) == '\0' && (*(int *)(glContext + 0x5434) == 0)))) {
    ((undefined4 (*)())_gleForceToSoftwareTCL)(glContext,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
                    
                    
    (**(code **)(glContext + 0x4a0c))(glContext);
    return;
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  vertexStride = *(short *)(glContext + 0x487c);
  copyOffset = 0;
  oldWriteCursor = *(int *)(glContext + 0x4858);
  carriedBytes = vertexStride * 2;
  bufferStart = *(int *)(glContext + 0x4854);
  if (0 < carriedBytes) {
    remaining = carriedBytes + 7U >> 3;
    do {
      *(undefined8 *)(bufferStart + copyOffset) = *(undefined8 *)(oldWriteCursor + vertexStride * -2 + copyOffset);
      copyOffset = copyOffset + 8;
      remaining = remaining - 1;
    } while (remaining != 0);
  }
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(int *)(glContext + 0x4858) = bufferStart + carriedBytes;
  return;
}

/* _gleFlushTriangleFanFunc @ 0xf2f84 (200 bytes) */
void _gleFlushTriangleFanFunc(glContext)
  int glContext;
{
  short vertexSize;
  int vertexQwordCountThenRemaining;
  undefined8 *vertexSrcCursor;
  int qwordIndex;
  undefined8 *vertexDstCursor;
  int vertexBufferBase;
  undefined8 copiedQword;
  undefined8 firstVertexCopy [32];
  undefined8 lastVertexCopy [33];
  
  vertexSize = *(short *)(glContext + 0x487c);
  vertexQwordCountThenRemaining = (int)vertexSize >> 3;
  if (0 < vertexQwordCountThenRemaining) {
    vertexBufferBase = *(int *)(glContext + 0x4854);
    qwordIndex = 0;
    do {
      firstVertexCopy[qwordIndex] = *(undefined8 *)(qwordIndex * 8 + vertexBufferBase);
      vertexQwordCountThenRemaining = vertexQwordCountThenRemaining + -1;
      qwordIndex = qwordIndex + 1;
    } while (vertexQwordCountThenRemaining != 0);
  }
  vertexQwordCountThenRemaining = (int)vertexSize >> 3;
  if (0 < vertexQwordCountThenRemaining) {
    vertexDstCursor = lastVertexCopy;
    vertexSrcCursor = (undefined8 *)(*(int *)(glContext + 0x4858) + -0x100);
    do {
      copiedQword = *vertexSrcCursor;
      vertexSrcCursor = vertexSrcCursor + 1;
      *vertexDstCursor = copiedQword;
      vertexDstCursor = vertexDstCursor + 1;
      vertexQwordCountThenRemaining = vertexQwordCountThenRemaining + -1;
    } while (vertexQwordCountThenRemaining != 0);
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  _glePopMaterials(glContext);
  _gleSubmitVertexCopy(glContext,firstVertexCopy);
  _gleSubmitVertexCopy(glContext,lastVertexCopy);
  return;
}

/* _gleFlushTriangleFanTCLFunc @ 0xf304c (120 bytes) */
void _gleFlushTriangleFanTCLFunc(glContext)
  int glContext;
{
  int copyOffset;
  int copyDestination;
  int vertexStride;
  int oldWriteCursor;
  uint remaining;
  
  (**(code **)(glContext + 0x4a08))(glContext);
  vertexStride = (int)*(short *)(glContext + 0x487c);
  copyOffset = 0;
  oldWriteCursor = *(int *)(glContext + 0x4858);
  copyDestination = *(int *)(glContext + 0x4854) + vertexStride;
  if (0 < vertexStride) {
    remaining = vertexStride + 7U >> 3;
    do {
      *(undefined8 *)(copyDestination + copyOffset) = *(undefined8 *)((oldWriteCursor - vertexStride) + copyOffset);
      copyOffset = copyOffset + 8;
      remaining = remaining - 1;
    } while (remaining != 0);
  }
  *(int *)(glContext + 0x4858) = copyDestination + vertexStride;
  return;
}

/* _gleFlushTriangleFanTCLRDirtyFunc @ 0xf30c4 (232 bytes) */
void _gleFlushTriangleFanTCLRDirtyFunc(int glContext,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  int copyDestination;
  int copyByteOffset;
  int copyByteCount;
  int vertexWriteCursor;
  uint copyUnitCount;
  
  if ((((*(char *)(glContext + 0x7580) != '\0') && ((*(uint *)(glContext + 0x486c) & 1) != 0)) &&
      (*(char *)(*(int *)(glContext + 0x468c) + 0x7a) == '\0')) &&
     ((*(char *)(glContext + 0x4664) == '\0' && (*(int *)(glContext + 0x5434) == 0)))) {
    ((undefined4 (*)())_gleForceToSoftwareTCL)(glContext,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
                    
                    
    (**(code **)(glContext + 0x4a0c))(glContext);
    return;
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  copyByteCount = (int)*(short *)(glContext + 0x487c);
  copyByteOffset = 0;
  vertexWriteCursor = *(int *)(glContext + 0x4858);
  copyDestination = *(int *)(glContext + 0x4854) + copyByteCount;
  if (0 < copyByteCount) {
    copyUnitCount = copyByteCount + 7U >> 3;
    do {
      *(undefined8 *)(copyDestination + copyByteOffset) = *(undefined8 *)((vertexWriteCursor - copyByteCount) + copyByteOffset);
      copyByteOffset = copyByteOffset + 8;
      copyUnitCount = copyUnitCount - 1;
    } while (copyUnitCount != 0);
  }
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(int *)(glContext + 0x4858) = copyDestination + copyByteCount;
  return;
}

/* _gleFlushPolygonFunc @ 0xf31ac (240 bytes) */
void _gleFlushPolygonFunc(glContext)
  int glContext;
{
  short vertexSize;
  int vertexQwordCountThenRemaining;
  undefined8 *vertexSrcCursor;
  undefined8 *vertexDstCursor;
  int vertexBufferStartThenWriteCursor;
  int copyIndex;
  undefined8 copiedQword;
  undefined8 firstVertexCopy [15];
  undefined1 firstVertexCopyTailByte;
  undefined8 lastVertexCopy [32];
  
  vertexSize = *(short *)(glContext + 0x487c);
  vertexQwordCountThenRemaining = (int)vertexSize >> 3;
  if (0 < vertexQwordCountThenRemaining) {
    vertexBufferStartThenWriteCursor = *(int *)(glContext + 0x4854);
    copyIndex = 0;
    do {
      firstVertexCopy[copyIndex] = *(undefined8 *)(copyIndex * 8 + vertexBufferStartThenWriteCursor);
      vertexQwordCountThenRemaining = vertexQwordCountThenRemaining + -1;
      copyIndex = copyIndex + 1;
    } while (vertexQwordCountThenRemaining != 0);
  }
  copyIndex = 0;
  vertexQwordCountThenRemaining = (int)vertexSize >> 3;
  if (vertexQwordCountThenRemaining < 1) {
    vertexBufferStartThenWriteCursor = *(int *)(glContext + 0x4858);
  }
  else {
    vertexBufferStartThenWriteCursor = *(int *)(glContext + 0x4858);
    vertexDstCursor = lastVertexCopy;
    vertexSrcCursor = (undefined8 *)(vertexBufferStartThenWriteCursor + -0x100);
    do {
      copyIndex = copyIndex + 1;
      copiedQword = *vertexSrcCursor;
      vertexSrcCursor = vertexSrcCursor + 1;
      *vertexDstCursor = copiedQword;
      vertexDstCursor = vertexDstCursor + 1;
    } while (copyIndex < vertexQwordCountThenRemaining);
  }
  *(undefined1 *)(vertexBufferStartThenWriteCursor + -0x84) = 0;
  (**(code **)(glContext + 0x4a08))(glContext);
  *(undefined1 *)(glContext + 0x4a18) = 1;
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  _glePopMaterials(glContext);
  firstVertexCopyTailByte = 0;
  _gleSubmitVertexCopy(glContext,firstVertexCopy);
  _gleSubmitVertexCopy(glContext,lastVertexCopy);
  return;
}

/* _gleFlushPolygonTCLFunc @ 0xf329c (220 bytes) */
void _gleFlushPolygonTCLFunc(glContext)
  int glContext;
{
  int copyOffset;
  int bufferStartThenCopyDestination;
  undefined1 savedVertexFlagByte;
  int vertexStride;
  int lastVertex;
  uint remaining;
  
  savedVertexFlagByte = 0;
  vertexStride = (int)*(short *)(glContext + 0x487c);
  lastVertex = *(int *)(glContext + 0x4858) - vertexStride;
  if ((*(short *)(glContext + 0x34d2) == 0x1b01) || (*(short *)(glContext + 0x34d0) == 0x1b01)) {
    savedVertexFlagByte = *(undefined1 *)(lastVertex + *(short *)(glContext + 0x487e));
    *(undefined1 *)(lastVertex + *(short *)(glContext + 0x487e)) = 0;
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  bufferStartThenCopyDestination = *(int *)(glContext + 0x4854);
  *(undefined1 *)(glContext + 0x4a18) = 1;
  if ((*(short *)(glContext + 0x34d2) == 0x1b01) || (*(short *)(glContext + 0x34d0) == 0x1b01)) {
    *(undefined1 *)(lastVertex + *(short *)(glContext + 0x487e)) = savedVertexFlagByte;
    *(undefined1 *)(bufferStartThenCopyDestination + *(short *)(glContext + 0x487e)) = 0;
  }
  copyOffset = 0;
  bufferStartThenCopyDestination = bufferStartThenCopyDestination + vertexStride;
  if (0 < vertexStride) {
    remaining = vertexStride + 7U >> 3;
    do {
      *(undefined8 *)(bufferStartThenCopyDestination + copyOffset) = *(undefined8 *)(lastVertex + copyOffset);
      copyOffset = copyOffset + 8;
      remaining = remaining - 1;
    } while (remaining != 0);
  }
  *(int *)(glContext + 0x4858) = bufferStartThenCopyDestination + vertexStride;
  return;
}

/* _gleFlushPolygonTCLRDirtyFunc @ 0xf3378 (328 bytes) */
void _gleFlushPolygonTCLRDirtyFunc(int glContext,double floatArg1,double floatArg2,double floatArg3,double floatArg4,double floatArg5,double floatArg6,double floatArg7,double floatArg8)
{
  int copyOffset;
  int bufferStartThenCopyDest;
  undefined1 savedRecordByte;
  int carriedByteCount;
  int carriedStart;
  uint copyChunksRemaining;
  
  savedRecordByte = 0;
  if ((((*(char *)(glContext + 0x7580) != '\0') && ((*(uint *)(glContext + 0x486c) & 1) != 0)) &&
      (*(char *)(*(int *)(glContext + 0x468c) + 0x7a) == '\0')) &&
     ((*(char *)(glContext + 0x4664) == '\0' && (*(int *)(glContext + 0x5434) == 0)))) {
    ((undefined4 (*)())_gleForceToSoftwareTCL)(glContext,floatArg1,floatArg2,floatArg3,floatArg4,floatArg5,floatArg6,floatArg7,floatArg8);
                    
                    
    (**(code **)(glContext + 0x4a0c))(glContext);
    return;
  }
  carriedByteCount = (int)*(short *)(glContext + 0x487c);
  carriedStart = *(int *)(glContext + 0x4858) - carriedByteCount;
  if ((*(short *)(glContext + 0x34d2) == 0x1b01) || (*(short *)(glContext + 0x34d0) == 0x1b01)) {
    savedRecordByte = *(undefined1 *)(carriedStart + *(short *)(glContext + 0x487e));
    *(undefined1 *)(carriedStart + *(short *)(glContext + 0x487e)) = 0;
  }
  (**(code **)(glContext + 0x4a08))(glContext);
  bufferStartThenCopyDest = *(int *)(glContext + 0x4854);
  *(undefined1 *)(glContext + 0x4a18) = 1;
  if ((*(short *)(glContext + 0x34d2) == 0x1b01) || (*(short *)(glContext + 0x34d0) == 0x1b01)) {
    *(undefined1 *)(carriedStart + *(short *)(glContext + 0x487e)) = savedRecordByte;
    *(undefined1 *)(bufferStartThenCopyDest + *(short *)(glContext + 0x487e)) = 0;
  }
  copyOffset = 0;
  bufferStartThenCopyDest = bufferStartThenCopyDest + carriedByteCount;
  if (0 < carriedByteCount) {
    copyChunksRemaining = carriedByteCount + 7U >> 3;
    do {
      *(undefined8 *)(bufferStartThenCopyDest + copyOffset) = *(undefined8 *)(carriedStart + copyOffset);
      copyOffset = copyOffset + 8;
      copyChunksRemaining = copyChunksRemaining - 1;
    } while (copyChunksRemaining != 0);
  }
  *(undefined4 *)(glContext + 0x486c) = 0;
  *(int *)(glContext + 0x4858) = bufferStartThenCopyDest + carriedByteCount;
  return;
}

/* _gleInitPrimitiveData @ 0xf34c0 (4 bytes) */
int _gleInitPrimitiveData(arg0)
  int arg0;
{
  return arg0;
}

/* _gleRenderNoop @ 0xf34c4 (4 bytes) */
int _gleRenderNoop(arg0)
  int arg0;
{
  return arg0;
}

/* _gleFlushNoop @ 0xf34c8 (12 bytes) */
void _gleFlushNoop(glContext)
  int glContext;
{
  *(undefined4 *)(glContext + 0x4858) = *(undefined4 *)(glContext + 0x4854);
  return;
}

