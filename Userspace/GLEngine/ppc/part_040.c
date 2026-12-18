#include "decls.h"

/* _gleInterpolEyeAllFlatw @ 0xb9c7c (640 bytes) */
void _gleInterpolEyeAllFlatw(int glContext,float *startVertex,int endVertex,float *outVertex,float edgeT)
{
  double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float clipWThenInvW;
  float startTexCoordQ;
  float startWord16;
  float startWord13;
  float clipYThenNdcY;
  float startTexCoordR;
  float windowBiasZ;
  float endWord0b;
  float clipZThenNdcZ;
  float endTexCoordQ;
  float startWord09;
  float endTexCoordT;
  float startWord0a;
  float endTexCoordR;
  float endWord09;
  float endWord0a;
  float startClipX;
  float endClipZ;
  float negClipW;
  float endClipX;
  float endClipY;
  float startClipZ;
  uint texMaskRemaining;
  float clipXThenNdcX;
  float startTexCoordT;
  float startWord1e;
  float endWord13;
  float windowScaleZ;
  float startWord0b;
  uint clipOutcode;
  uint texEnableMask;
  uint texUnit;
  int endVertexAtUnit;
  
  startWord0b = startVertex[0xb];
  endWord0b = *(float *)(endVertex + 0x2c);
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  clipOutcode = 0;
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  startClipX = startVertex[4];
  endClipX = *(float *)(endVertex + 0x10);
  clipWThenInvW = (edgeT * (*(float *)(endVertex + 0x1c) - startVertex[7]) + startVertex[7]);
  outVertex[8] = (edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8]);
  outVertex[0xb] = (edgeT * (endWord0b - startWord0b) + startWord0b);
  clipYThenNdcY = startVertex[5];
  endClipY = *(float *)(endVertex + 0x14);
  startClipZ = startVertex[6];
  clipXThenNdcX = (edgeT * (endClipX - startClipX) + startClipX);
  endClipZ = *(float *)(endVertex + 0x18);
  negClipW = -clipWThenInvW;
  outVertex[9] = (edgeT * (endWord09 - startWord09) + startWord09);
  outVertex[10] = (edgeT * (endWord0a - startWord0a) + startWord0a);
  outVertex[4] = clipXThenNdcX;
  clipYThenNdcY = (edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY);
  outVertex[7] = clipWThenInvW;
  clipZThenNdcZ = (edgeT * (endClipZ - startClipZ) + startClipZ);
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  if (clipXThenNdcX < negClipW) {
    clipOutcode = 0x10;
  }
  if (clipWThenInvW <= clipXThenNdcX) {
    clipOutcode = clipOutcode | 0x20;
  }
  if (clipYThenNdcY < negClipW) {
    clipOutcode = clipOutcode | 4;
  }
  if (clipWThenInvW <= clipYThenNdcY) {
    clipOutcode = clipOutcode | 8;
  }
  if (clipZThenNdcZ < negClipW) {
    clipOutcode = clipOutcode | 1;
  }
  if (clipWThenInvW < clipZThenNdcZ) {
    clipOutcode = clipOutcode | 2;
  }
  outVertex[0x1f] =
       GH_U2F((unsigned int)(((uint)*(byte *)(startVertex + 0x1f) << 0x18 | (uint)*(byte *)((int)startVertex + 0x7e) << 8 |
               clipOutcode | 0x10000)));
  if (clipOutcode == 0) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord13 = startVertex[0x13];
  endWord13 = *(float *)(endVertex + 0x4c);
  outVertex[0x17] =
       (edgeT * (*(float *)(endVertex + 0x5c) - startVertex[0x17]) + startVertex[0x17]);
  outVertex[0x13] =
       (edgeT * (endWord13 - startWord13) + startWord13);
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        if (startVertex == outVertex) {
          return;
        }
        *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
        *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
        *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
        outVertex[0x12] = startVertex[0x12];
        *(undefined8 *)(outVertex + 0x14) = *(undefined8 *)(startVertex + 0x14);
        startWord16 = startVertex[0x16];
        outVertex[0x1d] = startVertex[0x1d];
        startWord1e = startVertex[0x1e];
        outVertex[0x16] = startWord16;
        outVertex[0x1e] = startWord1e;
        return;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = startVertex[texUnit * 4 + 0x23];
      startTexCoordT = startVertex[texUnit * 4 + 0x21];
      startTexCoordR = startVertex[texUnit * 4 + 0x22];
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           (edgeT * (*(float *)(endVertexAtUnit + 0x80) - startVertex[texUnit * 4 + 0x20]) + startVertex[texUnit * 4 + 0x20]);
      outVertex[texUnit * 4 + 0x21] =
           (edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT);
      outVertex[texUnit * 4 + 0x22] =
           (edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR);
      outVertex[texUnit * 4 + 0x23] =
           (edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ);
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolEyeAllSmooth @ 0xb9efc (892 bytes) */
void _gleInterpolEyeAllSmooth(int glContext,float *startVertex,int endVertex,float *outVertex,float edgeT)
{
  double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float clipWThenInvW;
  float outTexCoordS;
  float startWord10;
  float endWord0d;
  float startWord13;
  char startFlagByte7f;
  float clipXThenNdcX;
  float outTexCoordT;
  float startWord11;
  float endWord0e;
  float endWord13;
  float windowScaleZ;
  float startWord0b;
  float clipYThenNdcY;
  float outTexCoordR;
  float endWord10;
  float startWord15;
  float startWord0c;
  float windowBiasZ;
  float endWord0b;
  float clipZThenNdcZ;
  float outTexCoordQ;
  float endWord11;
  float endWord15;
  float endWord0c;
  float startWord09;
  float startWord0a;
  float outInvW;
  float startWord0f;
  float endWord09;
  float startWord0e;
  float endWord0a;
  float startWord0d;
  float startClipX;
  float endWord0f;
  float endClipZ;
  float negClipW;
  float startWord14;
  float endClipX;
  float endClipY;
  float endWord14;
  float startClipZ;
  float startWord16;
  float endWord16;
  uint texMaskRemaining;
  int endVertexAtUnit;
  uint texEnableMask;
  uint clipOutcode;
  uint texUnit;
  float startClipW;
  float endTexCoordT;
  float endClipW;
  float startTexCoordS;
  float startTexCoordR;
  float startTexCoordT;
  float endTexCoordQ;
  float endTexCoordS;
  float endTexCoordR;
  float startTexCoordQ;
  
  startWord0b = startVertex[0xb];
  endWord0b = *(float *)(endVertex + 0x2c);
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  clipOutcode = 0;
  startClipX = startVertex[4];
  endClipX = *(float *)(endVertex + 0x10);
  clipWThenInvW = (edgeT * (*(float *)(endVertex + 0x1c) - startVertex[7]) + startVertex[7]);
  outVertex[8] = (edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8]);
  outVertex[0xb] = (edgeT * (endWord0b - startWord0b) + startWord0b);
  clipYThenNdcY = startVertex[5];
  endClipY = *(float *)(endVertex + 0x14);
  startClipZ = startVertex[6];
  clipXThenNdcX = (edgeT * (endClipX - startClipX) + startClipX);
  endClipZ = *(float *)(endVertex + 0x18);
  negClipW = -clipWThenInvW;
  outVertex[9] = (edgeT * (endWord09 - startWord09) + startWord09);
  outVertex[10] = (edgeT * (endWord0a - startWord0a) + startWord0a);
  outVertex[4] = clipXThenNdcX;
  clipYThenNdcY = (edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY);
  outVertex[7] = clipWThenInvW;
  clipZThenNdcZ = (edgeT * (endClipZ - startClipZ) + startClipZ);
  startFlagByte7f = *(char *)((int)startVertex + 0x7f);
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  if (clipXThenNdcX < negClipW) {
    clipOutcode = 0x10;
  }
  if (clipWThenInvW <= clipXThenNdcX) {
    clipOutcode = clipOutcode | 0x20;
  }
  if (clipYThenNdcY < negClipW) {
    clipOutcode = clipOutcode | 4;
  }
  if (clipWThenInvW <= clipYThenNdcY) {
    clipOutcode = clipOutcode | 8;
  }
  if (clipZThenNdcZ < negClipW) {
    clipOutcode = clipOutcode | 1;
  }
  if (clipWThenInvW < clipZThenNdcZ) {
    clipOutcode = clipOutcode | 2;
  }
  outVertex[0x1f] =
       GH_U2F((unsigned int)(((uint)*(byte *)(startVertex + 0x1f) << 0x18 | (uint)*(byte *)((int)startVertex + 0x7e) << 8 |
               clipOutcode | 0x10000)));
  if (clipOutcode == 0) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord13 = startVertex[0x13];
  texUnit = 0;
  endWord13 = *(float *)(endVertex + 0x4c);
  startWord0c = startVertex[0xc];
  endWord0c = *(float *)(endVertex + 0x30);
  startWord0f = startVertex[0xf];
  startWord0e = startVertex[0xe];
  startWord0d = startVertex[0xd];
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0x17] =
       (edgeT * (*(float *)(endVertex + 0x5c) - startVertex[0x17]) + startVertex[0x17]);
  outVertex[0x13] = (edgeT * (endWord13 - startWord13) + startWord13)
  ;
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  startWord14 = startVertex[0x14];
  endWord14 = *(float *)(endVertex + 0x50);
  outVertex[0xc] = (edgeT * (endWord0c - startWord0c) + startWord0c);
  startWord15 = startVertex[0x15];
  endWord15 = *(float *)(endVertex + 0x54);
  startWord16 = startVertex[0x16];
  endWord16 = *(float *)(endVertex + 0x58);
  outVertex[0xd] = (edgeT * (endWord0d - startWord0d) + startWord0d);
  outVertex[0xe] = (edgeT * (endWord0e - startWord0e) + startWord0e);
  outVertex[0xf] = (edgeT * (endWord0f - startWord0f) + startWord0f);
  outVertex[0x14] =
       (edgeT * (endWord14 - startWord14) + startWord14);
  outVertex[0x15] = (edgeT * (endWord15 - startWord15) + startWord15)
  ;
  outVertex[0x16] =
       (edgeT * (endWord16 - startWord16) + startWord16);
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        startWord10 = startVertex[0x10];
        startWord11 = startVertex[0x11];
        endWord10 = *(float *)(endVertex + 0x40);
        endWord11 = *(float *)(endVertex + 0x44);
        outVertex[0x12] =
             (edgeT * (*(float *)(endVertex + 0x48) - startVertex[0x12]) + startVertex[0x12]);
        outVertex[0x10] =
             (edgeT * (endWord10 - startWord10) + startWord10);
        outVertex[0x11] =
             (edgeT * (endWord11 - startWord11) + startWord11);
        if (startVertex != outVertex) {
          outVertex[0x1d] = startVertex[0x1d];
          outVertex[0x1e] = startVertex[0x1e];
        }
        return;
      }
    }
    else {
      startTexCoordQ = (double)startVertex[texUnit * 4 + 0x23];
      startTexCoordS = (double)startVertex[texUnit * 4 + 0x20];
      startTexCoordT = (double)startVertex[texUnit * 4 + 0x21];
      startTexCoordR = (double)startVertex[texUnit * 4 + 0x22];
      if (startFlagByte7f == '\0') {
        startClipW = (double)startVertex[7];
        startTexCoordQ = (double)(startTexCoordQ * startClipW);
        startTexCoordS = (double)(startTexCoordS * startClipW);
        startTexCoordT = (double)(startTexCoordT * startClipW);
        startTexCoordR = (double)(startTexCoordR * startClipW);
      }
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endTexCoordQ = (double)*(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = (double)*(float *)(endVertexAtUnit + 0x80);
      endTexCoordT = (double)*(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = (double)*(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = (double)*(float *)(endVertex + 0x1c);
        endTexCoordQ = (double)(endTexCoordQ * endClipW);
        endTexCoordS = (double)(endTexCoordS * endClipW);
        endTexCoordT = (double)(endTexCoordT * endClipW);
        endTexCoordR = (double)(endTexCoordR * endClipW);
      }
      outTexCoordS = (edgeT * (endTexCoordS - startTexCoordS) + startTexCoordS);
      outTexCoordT = (edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT);
      outTexCoordR = (edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR);
      outTexCoordQ = (edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ);
      if (clipOutcode == 0) {
        outInvW = outVertex[3];
        outTexCoordQ = outTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        outTexCoordT = outTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = outTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = outTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolEyeAllSmoothw @ 0xba278 (804 bytes) */
void _gleInterpolEyeAllSmoothw(int glContext,float *startVertex,int endVertex,float *outVertex,float edgeT)
{
  double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float clipWThenInvW;
  float startTexCoordQ;
  float startWord10;
  float endWord0d;
  float startWord13;
  float clipXThenNdcX;
  float startTexCoordT;
  float startWord11;
  float endWord0e;
  float endWord13;
  float windowScaleZ;
  float startWord0b;
  float clipYThenNdcY;
  float startTexCoordR;
  float endWord10;
  float startWord15;
  float startWord0c;
  float windowBiasZ;
  float endWord0b;
  float clipZThenNdcZ;
  float endTexCoordQ;
  float endWord11;
  float endWord15;
  float endWord0c;
  float startWord09;
  float endTexCoordT;
  float startWord0f;
  float startWord0a;
  float endTexCoordR;
  float startWord0e;
  float endWord09;
  float endWord0a;
  float startWord0d;
  float startClipX;
  float endWord0f;
  float endClipZ;
  float negClipW;
  float startWord14;
  float endClipX;
  float endClipY;
  float endWord14;
  float startClipZ;
  float startWord16;
  float endWord16;
  uint texMaskRemaining;
  uint clipOutcode;
  uint texEnableMask;
  uint texUnit;
  int endVertexAtUnit;
  
  startWord0b = startVertex[0xb];
  endWord0b = *(float *)(endVertex + 0x2c);
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  clipOutcode = 0;
  startClipX = startVertex[4];
  endClipX = *(float *)(endVertex + 0x10);
  clipWThenInvW = (edgeT * (*(float *)(endVertex + 0x1c) - startVertex[7]) + startVertex[7]);
  outVertex[8] = (edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8]);
  outVertex[0xb] = (edgeT * (endWord0b - startWord0b) + startWord0b);
  clipYThenNdcY = startVertex[5];
  endClipY = *(float *)(endVertex + 0x14);
  startClipZ = startVertex[6];
  clipXThenNdcX = (edgeT * (endClipX - startClipX) + startClipX);
  endClipZ = *(float *)(endVertex + 0x18);
  negClipW = -clipWThenInvW;
  outVertex[9] = (edgeT * (endWord09 - startWord09) + startWord09);
  outVertex[10] = (edgeT * (endWord0a - startWord0a) + startWord0a);
  outVertex[4] = clipXThenNdcX;
  clipYThenNdcY = (edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY);
  outVertex[7] = clipWThenInvW;
  clipZThenNdcZ = (edgeT * (endClipZ - startClipZ) + startClipZ);
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  if (clipXThenNdcX < negClipW) {
    clipOutcode = 0x10;
  }
  if (clipWThenInvW <= clipXThenNdcX) {
    clipOutcode = clipOutcode | 0x20;
  }
  if (clipYThenNdcY < negClipW) {
    clipOutcode = clipOutcode | 4;
  }
  if (clipWThenInvW <= clipYThenNdcY) {
    clipOutcode = clipOutcode | 8;
  }
  if (clipZThenNdcZ < negClipW) {
    clipOutcode = clipOutcode | 1;
  }
  if (clipWThenInvW < clipZThenNdcZ) {
    clipOutcode = clipOutcode | 2;
  }
  outVertex[0x1f] =
       GH_U2F((unsigned int)(((uint)*(byte *)(startVertex + 0x1f) << 0x18 | (uint)*(byte *)((int)startVertex + 0x7e) << 8 |
               clipOutcode | 0x10000)));
  if (clipOutcode == 0) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord13 = startVertex[0x13];
  endWord13 = *(float *)(endVertex + 0x4c);
  startWord0c = startVertex[0xc];
  endWord0c = *(float *)(endVertex + 0x30);
  startWord0f = startVertex[0xf];
  startWord0e = startVertex[0xe];
  startWord0d = startVertex[0xd];
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0x17] =
       (edgeT * (*(float *)(endVertex + 0x5c) - startVertex[0x17]) + startVertex[0x17]);
  outVertex[0x13] = (edgeT * (endWord13 - startWord13) + startWord13)
  ;
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  startWord14 = startVertex[0x14];
  endWord14 = *(float *)(endVertex + 0x50);
  outVertex[0xc] = (edgeT * (endWord0c - startWord0c) + startWord0c);
  startWord15 = startVertex[0x15];
  endWord15 = *(float *)(endVertex + 0x54);
  startWord16 = startVertex[0x16];
  endWord16 = *(float *)(endVertex + 0x58);
  outVertex[0xd] = (edgeT * (endWord0d - startWord0d) + startWord0d);
  outVertex[0xe] = (edgeT * (endWord0e - startWord0e) + startWord0e);
  outVertex[0xf] = (edgeT * (endWord0f - startWord0f) + startWord0f);
  outVertex[0x14] =
       (edgeT * (endWord14 - startWord14) + startWord14);
  outVertex[0x15] = (edgeT * (endWord15 - startWord15) + startWord15)
  ;
  outVertex[0x16] =
       (edgeT * (endWord16 - startWord16) + startWord16);
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        startWord10 = startVertex[0x10];
        startWord11 = startVertex[0x11];
        endWord10 = *(float *)(endVertex + 0x40);
        endWord11 = *(float *)(endVertex + 0x44);
        outVertex[0x12] =
             (edgeT * (*(float *)(endVertex + 0x48) - startVertex[0x12]) + startVertex[0x12]);
        outVertex[0x10] =
             (edgeT * (endWord10 - startWord10) + startWord10);
        outVertex[0x11] =
             (edgeT * (endWord11 - startWord11) + startWord11);
        if (startVertex != outVertex) {
          outVertex[0x1d] = startVertex[0x1d];
          outVertex[0x1e] = startVertex[0x1e];
        }
        return;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = startVertex[texUnit * 4 + 0x23];
      startTexCoordT = startVertex[texUnit * 4 + 0x21];
      startTexCoordR = startVertex[texUnit * 4 + 0x22];
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           (edgeT * (*(float *)(endVertexAtUnit + 0x80) - startVertex[texUnit * 4 + 0x20]) + startVertex[texUnit * 4 + 0x20]);
      outVertex[texUnit * 4 + 0x21] =
           (edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT);
      outVertex[texUnit * 4 + 0x22] =
           (edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR);
      outVertex[texUnit * 4 + 0x23] =
           (edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ);
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO0000 @ 0xba59c (732 bytes) */
uint _gleInterpolClipNO0000(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float endClipWThenOutClipWThenInverseW;
  float startWord12;
  float clipYThenNdcY;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startClipWThenOutClipXThenNdcX;
  float endClipX;
  float endClipYThenIntersectionT;
  float endClipZThenIntersectionT;
  float startClipXThenIntersectionTThenNegW;
  float startWord1e;
  float windowBiasZ;
  uint clipOutcode;
  
  endClipWThenOutClipWThenInverseW = *(float *)(endVertex + 0x1c);
  startClipXThenIntersectionTThenNegW = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  startClipWThenOutClipXThenNdcX = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipYThenIntersectionT = *(float *)(endVertex + 0x14);
  endClipZThenIntersectionT = *(float *)(endVertex + 0x18);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      endClipZThenIntersectionT = (startClipWThenOutClipXThenNdcX + clipZThenNdcZ) / ((startClipWThenOutClipXThenNdcX + clipZThenNdcZ) - (endClipWThenOutClipWThenInverseW + endClipZThenIntersectionT));
      endClipWThenOutClipWThenInverseW = endClipZThenIntersectionT * (endClipWThenOutClipWThenInverseW - startClipWThenOutClipXThenNdcX) + startClipWThenOutClipXThenNdcX;
      clipZThenNdcZ = -endClipWThenOutClipWThenInverseW;
      if (endClipWThenOutClipWThenInverseW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      endClipZThenIntersectionT = (startClipWThenOutClipXThenNdcX - clipZThenNdcZ) / ((startClipWThenOutClipXThenNdcX - clipZThenNdcZ) - (endClipWThenOutClipWThenInverseW - endClipZThenIntersectionT));
      endClipWThenOutClipWThenInverseW = endClipZThenIntersectionT * (endClipWThenOutClipWThenInverseW - startClipWThenOutClipXThenNdcX) + startClipWThenOutClipXThenNdcX;
      clipZThenNdcZ = endClipWThenOutClipWThenInverseW;
    }
    insideFrustum = clipOutcode == 0;
    startClipWThenOutClipXThenNdcX = endClipZThenIntersectionT * (endClipX - startClipXThenIntersectionTThenNegW) + startClipXThenIntersectionTThenNegW;
    clipYThenNdcY = endClipZThenIntersectionT * (endClipYThenIntersectionT - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    startClipXThenIntersectionTThenNegW = -endClipWThenOutClipWThenInverseW;
    if (clipYThenNdcY < startClipXThenIntersectionTThenNegW) {
      clipOutcode = 4;
    }
    else {
      if (!(endClipWThenOutClipWThenInverseW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        startClipXThenIntersectionTThenNegW = (startClipWThenOutClipXThenNdcX + startClipXThenIntersectionTThenNegW) / ((startClipWThenOutClipXThenNdcX + startClipXThenIntersectionTThenNegW) - (endClipWThenOutClipWThenInverseW + endClipX));
        endClipWThenOutClipWThenInverseW = startClipXThenIntersectionTThenNegW * (endClipWThenOutClipWThenInverseW - startClipWThenOutClipXThenNdcX) + startClipWThenOutClipXThenNdcX;
        startClipWThenOutClipXThenNdcX = -endClipWThenOutClipWThenInverseW;
        clipOutcode = (uint)(endClipWThenOutClipWThenInverseW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        startClipXThenIntersectionTThenNegW = (startClipWThenOutClipXThenNdcX - startClipXThenIntersectionTThenNegW) / ((startClipWThenOutClipXThenNdcX - startClipXThenIntersectionTThenNegW) - (endClipWThenOutClipWThenInverseW - endClipX));
        startClipWThenOutClipXThenNdcX = startClipXThenIntersectionTThenNegW * (endClipWThenOutClipWThenInverseW - startClipWThenOutClipXThenNdcX) + startClipWThenOutClipXThenNdcX;
        endClipWThenOutClipWThenInverseW = startClipWThenOutClipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = startClipXThenIntersectionTThenNegW * (endClipYThenIntersectionT - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = startClipXThenIntersectionTThenNegW * (endClipZThenIntersectionT - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      endClipYThenIntersectionT = (startClipWThenOutClipXThenNdcX + clipYThenNdcY) / ((startClipWThenOutClipXThenNdcX + clipYThenNdcY) - (endClipWThenOutClipWThenInverseW + endClipYThenIntersectionT));
      endClipWThenOutClipWThenInverseW = endClipYThenIntersectionT * (endClipWThenOutClipWThenInverseW - startClipWThenOutClipXThenNdcX) + startClipWThenOutClipXThenNdcX;
      clipYThenNdcY = -endClipWThenOutClipWThenInverseW;
      clipOutcode = (uint)(endClipWThenOutClipWThenInverseW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      endClipYThenIntersectionT = (startClipWThenOutClipXThenNdcX - clipYThenNdcY) / ((startClipWThenOutClipXThenNdcX - clipYThenNdcY) - (endClipWThenOutClipWThenInverseW - endClipYThenIntersectionT));
      clipYThenNdcY = endClipYThenIntersectionT * (endClipWThenOutClipWThenInverseW - startClipWThenOutClipXThenNdcX) + startClipWThenOutClipXThenNdcX;
      endClipWThenOutClipWThenInverseW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    startClipWThenOutClipXThenNdcX = endClipYThenIntersectionT * (endClipX - startClipXThenIntersectionTThenNegW) + startClipXThenIntersectionTThenNegW;
    clipZThenNdcZ = endClipYThenIntersectionT * (endClipZThenIntersectionT - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    startClipXThenIntersectionTThenNegW = -endClipWThenOutClipWThenInverseW;
testXBelowNegW:
    if (startClipWThenOutClipXThenNdcX < startClipXThenIntersectionTThenNegW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(endClipWThenOutClipWThenInverseW <= startClipWThenOutClipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = startClipWThenOutClipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = endClipWThenOutClipWThenInverseW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (endClipWThenOutClipWThenInverseW != FLOAT_00108e54) {
      endClipWThenOutClipWThenInverseW = FLOAT_00108e54 / endClipWThenOutClipWThenInverseW;
      startClipWThenOutClipXThenNdcX = startClipWThenOutClipXThenNdcX * endClipWThenOutClipWThenInverseW;
      clipYThenNdcY = clipYThenNdcY * endClipWThenOutClipWThenInverseW;
      clipZThenNdcZ = clipZThenNdcZ * endClipWThenOutClipWThenInverseW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * startClipWThenOutClipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = endClipWThenOutClipWThenInverseW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  if (startVertex != outVertex) {
    *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
    *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
    *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
    *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
    *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
    startWord12 = startVertex[0x12];
    outVertex[0x1d] = startVertex[0x1d];
    startWord1e = startVertex[0x1e];
    outVertex[0x12] = startWord12;
    outVertex[0x1e] = startWord1e;
  }
  return clipOutcode;
}

/* _gleInterpolClipNO0010 @ 0xba878 (752 bytes) */
uint _gleInterpolClipNO0010(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord12;
  float windowBiasZ;
  float clipZThenNdcZ;
  float clipWThenInvW;
  float negClipW;
  float endClipX;
  float endClipY;
  float endClipZ;
  float endClipW;
  float edgeT;
  float clipYThenNdcY;
  float startWord1e;
  float windowScaleZ;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  if (startVertex != outVertex) {
    *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
    *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
    *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
    *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
    *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
    startWord12 = startVertex[0x12];
    outVertex[0x1d] = startVertex[0x1d];
    startWord1e = startVertex[0x1e];
    outVertex[0x12] = startWord12;
    outVertex[0x1e] = startWord1e;
  }
  return clipOutcode;
}

/* _gleInterpolClipNO0100 @ 0xbab68 (868 bytes) */
uint _gleInterpolClipNO0100(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float outTexCoordR;
  float endTexCoordS;
  float startWord12;
  float windowBiasZ;
  float clipZThenNdcZ;
  float endTexCoordR;
  float outInvW;
  float clipWThenInvW;
  float endToOutTexCoordQ;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endClipX;
  float endClipY;
  float endClipZ;
  float endClipW2;
  float edgeT;
  float clipYThenNdcY;
  float endToOutTexCoordT;
  float startWord1e;
  float windowScaleZ;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  endTexCoordS = *(float *)(endVertex + 0x80);
  endToOutTexCoordT = *(float *)(endVertex + 0x84);
  endTexCoordR = *(float *)(endVertex + 0x88);
  endToOutTexCoordQ = *(float *)(endVertex + 0x8c);
  if (*(char *)(endVertex + 0x7f) == '\0') {
    endClipW = *(float *)(endVertex + 0x1c);
    endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
    endTexCoordS = endTexCoordS * endClipW;
    endToOutTexCoordT = endToOutTexCoordT * endClipW;
    endTexCoordR = endTexCoordR * endClipW;
  }
  outTexCoordS = edgeT * (endTexCoordS - startVertex[0x20]) + startVertex[0x20];
  endToOutTexCoordT = edgeT * (endToOutTexCoordT - startVertex[0x21]) + startVertex[0x21];
  endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - startVertex[0x23]) + startVertex[0x23];
  outTexCoordR = edgeT * (endTexCoordR - startVertex[0x22]) + startVertex[0x22];
  if (insideFrustum) {
    outInvW = outVertex[3];
    endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
    outTexCoordS = outTexCoordS * outInvW;
    endToOutTexCoordT = endToOutTexCoordT * outInvW;
    outTexCoordR = outTexCoordR * outInvW;
  }
  outVertex[0x20] = outTexCoordS;
  outVertex[0x21] = endToOutTexCoordT;
  outVertex[0x22] = outTexCoordR;
  outVertex[0x23] = endToOutTexCoordQ;
  if (startVertex != outVertex) {
    *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
    *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
    *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
    *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
    *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
    startWord12 = startVertex[0x12];
    outVertex[0x1d] = startVertex[0x1d];
    startWord1e = startVertex[0x1e];
    outVertex[0x12] = startWord12;
    outVertex[0x1e] = startWord1e;
  }
  return clipOutcode;
}

/* _gleInterpolClipNO0100w @ 0xbaecc (812 bytes) */
uint _gleInterpolClipNO0100w(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord12;
  float startWord21;
  float windowBiasZ;
  float clipZThenNdcZ;
  float startWord23;
  float clipWThenInvW;
  float endWord23;
  float negClipW;
  float endWord21;
  float endClipX;
  float endClipY;
  float endWord22;
  float endClipZ;
  float endClipW;
  float edgeT;
  float clipYThenNdcY;
  float startWord1e;
  float startWord22;
  float windowScaleZ;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord21 = startVertex[0x21];
  startWord22 = startVertex[0x22];
  startWord23 = startVertex[0x23];
  endWord23 = *(float *)(endVertex + 0x8c);
  endWord21 = *(float *)(endVertex + 0x84);
  endWord22 = *(float *)(endVertex + 0x88);
  outVertex[0x20] = edgeT * (*(float *)(endVertex + 0x80) - startVertex[0x20]) + startVertex[0x20];
  outVertex[0x23] = edgeT * (endWord23 - startWord23) + startWord23;
  outVertex[0x21] = edgeT * (endWord21 - startWord21) + startWord21;
  outVertex[0x22] = edgeT * (endWord22 - startWord22) + startWord22;
  if (startVertex != outVertex) {
    *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
    *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
    *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
    *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
    *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
    startWord12 = startVertex[0x12];
    outVertex[0x1d] = startVertex[0x1d];
    startWord1e = startVertex[0x1e];
    outVertex[0x12] = startWord12;
    outVertex[0x1e] = startWord1e;
  }
  return clipOutcode;
}

/* _gleInterpolClipNO0110 @ 0xbb1f8 (888 bytes) */
uint _gleInterpolClipNO0110(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  char endFlagByte7f;
  float clipXThenNdcX;
  float outTexCoordR;
  float endTexCoordS;
  float startWord12;
  float windowBiasZ;
  float clipZThenNdcZ;
  float endTexCoordR;
  float outInvW;
  float clipWThenInvW;
  float endToOutTexCoordQ;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endClipX;
  float endClipY;
  float endClipZ;
  float endClipW2;
  float edgeT;
  float clipYThenNdcY;
  float endToOutTexCoordT;
  float startWord1e;
  float windowScaleZ;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  endFlagByte7f = *(char *)(endVertex + 0x7f);
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  endTexCoordS = *(float *)(endVertex + 0x80);
  endToOutTexCoordT = *(float *)(endVertex + 0x84);
  endTexCoordR = *(float *)(endVertex + 0x88);
  endToOutTexCoordQ = *(float *)(endVertex + 0x8c);
  if (endFlagByte7f == '\0') {
    endClipW = *(float *)(endVertex + 0x1c);
    endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
    endTexCoordS = endTexCoordS * endClipW;
    endToOutTexCoordT = endToOutTexCoordT * endClipW;
    endTexCoordR = endTexCoordR * endClipW;
  }
  outTexCoordS = edgeT * (endTexCoordS - startVertex[0x20]) + startVertex[0x20];
  endToOutTexCoordT = edgeT * (endToOutTexCoordT - startVertex[0x21]) + startVertex[0x21];
  endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - startVertex[0x23]) + startVertex[0x23];
  outTexCoordR = edgeT * (endTexCoordR - startVertex[0x22]) + startVertex[0x22];
  if (insideFrustum) {
    outInvW = outVertex[3];
    endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
    outTexCoordS = outTexCoordS * outInvW;
    endToOutTexCoordT = endToOutTexCoordT * outInvW;
    outTexCoordR = outTexCoordR * outInvW;
  }
  outVertex[0x20] = outTexCoordS;
  outVertex[0x21] = endToOutTexCoordT;
  outVertex[0x22] = outTexCoordR;
  outVertex[0x23] = endToOutTexCoordQ;
  if (startVertex != outVertex) {
    *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
    *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
    *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
    *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
    *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
    startWord12 = startVertex[0x12];
    outVertex[0x1d] = startVertex[0x1d];
    startWord1e = startVertex[0x1e];
    outVertex[0x12] = startWord12;
    outVertex[0x1e] = startWord1e;
  }
  return clipOutcode;
}

/* _gleInterpolClipNO0110w @ 0xbb570 (832 bytes) */
uint _gleInterpolClipNO0110w(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord12;
  float startWord21;
  float windowBiasZ;
  float clipZThenNdcZ;
  float startWord23;
  float clipWThenInvW;
  float endWord23;
  float negClipW;
  float endWord21;
  float endClipX;
  float endClipY;
  float endWord22;
  float endClipZ;
  float endClipW;
  float edgeT;
  float clipYThenNdcY;
  float startWord1e;
  float startWord22;
  float windowScaleZ;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  startWord21 = startVertex[0x21];
  startWord22 = startVertex[0x22];
  startWord23 = startVertex[0x23];
  endWord23 = *(float *)(endVertex + 0x8c);
  endWord21 = *(float *)(endVertex + 0x84);
  endWord22 = *(float *)(endVertex + 0x88);
  outVertex[0x20] = edgeT * (*(float *)(endVertex + 0x80) - startVertex[0x20]) + startVertex[0x20];
  outVertex[0x21] = edgeT * (endWord21 - startWord21) + startWord21;
  outVertex[0x23] = edgeT * (endWord23 - startWord23) + startWord23;
  outVertex[0x22] = edgeT * (endWord22 - startWord22) + startWord22;
  if (startVertex != outVertex) {
    *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
    *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
    *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
    *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
    *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
    startWord12 = startVertex[0x12];
    outVertex[0x1d] = startVertex[0x1d];
    startWord1e = startVertex[0x1e];
    outVertex[0x12] = startWord12;
    outVertex[0x1e] = startWord1e;
  }
  return clipOutcode;
}

/* _gleInterpolClipNO0200 @ 0xbb8b0 (924 bytes) */
uint _gleInterpolClipNO0200(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float endToOutTexCoordQ;
  float startWord12;
  float windowScaleZ;
  float clipZThenNdcZ;
  float endToOutTexCoordT;
  float clipWThenInvW;
  float endTexCoordR;
  float outInvW;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endClipX;
  float endClipY;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint texMaskRemaining;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordS;
  float startWord1e;
  float windowBiasZ;
  uint texEnableMask;
  uint clipOutcode;
  int endVertexAtUnit;
  uint texUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texEnableMask = *(uint *)(glContext + 0x5150);
  texUnit = 0;
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        if (startVertex != outVertex) {
          *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
          *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
          *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
          *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
          *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
          startWord12 = startVertex[0x12];
          outVertex[0x1d] = startVertex[0x1d];
          startWord1e = startVertex[0x1e];
          outVertex[0x12] = startWord12;
          outVertex[0x1e] = startWord1e;
        }
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endToOutTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = *(float *)(endVertexAtUnit + 0x80);
      endToOutTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = *(float *)(endVertex + 0x1c);
        endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
        endTexCoordS = endTexCoordS * endClipW;
        endToOutTexCoordT = endToOutTexCoordT * endClipW;
        endTexCoordR = endTexCoordR * endClipW;
      }
      outTexCoordS = edgeT * (endTexCoordS - startVertex[texUnit * 4 + 0x20]) + startVertex[texUnit * 4 + 0x20];
      endToOutTexCoordT = edgeT * (endToOutTexCoordT - startVertex[texUnit * 4 + 0x21]) + startVertex[texUnit * 4 + 0x21];
      outTexCoordR = edgeT * (endTexCoordR - startVertex[texUnit * 4 + 0x22]) + startVertex[texUnit * 4 + 0x22];
      endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - startVertex[texUnit * 4 + 0x23]) + startVertex[texUnit * 4 + 0x23];
      if (insideFrustum) {
        outInvW = outVertex[3];
        endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        endToOutTexCoordT = endToOutTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = endToOutTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = endToOutTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO0200w @ 0xbbc4c (868 bytes) */
uint _gleInterpolClipNO0200w(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startTexCoordQ;
  float startWord12;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startTexCoordR;
  float clipWThenInvW;
  float endTexCoordQ;
  float negClipW;
  float endTexCoordT;
  float endClipX;
  float endTexCoordR;
  float endClipY;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint texMaskRemaining;
  float clipYThenNdcY;
  float startTexCoordT;
  float startWord1e;
  float windowBiasZ;
  uint texEnableMask;
  uint clipOutcode;
  uint texUnit;
  int endVertexAtUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texEnableMask = *(uint *)(glContext + 0x5150);
  texUnit = 0;
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        if (startVertex != outVertex) {
          *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
          *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
          *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
          *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
          *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
          startWord12 = startVertex[0x12];
          outVertex[0x1d] = startVertex[0x1d];
          startWord1e = startVertex[0x1e];
          outVertex[0x12] = startWord12;
          outVertex[0x1e] = startWord1e;
        }
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = startVertex[texUnit * 4 + 0x23];
      startTexCoordT = startVertex[texUnit * 4 + 0x21];
      startTexCoordR = startVertex[texUnit * 4 + 0x22];
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           edgeT * (*(float *)(endVertexAtUnit + 0x80) - startVertex[texUnit * 4 + 0x20]) +
           startVertex[texUnit * 4 + 0x20];
      outVertex[texUnit * 4 + 0x21] = edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT;
      outVertex[texUnit * 4 + 0x22] = edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR;
      outVertex[texUnit * 4 + 0x23] = edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO0210 @ 0xbbfb0 (944 bytes) */
uint _gleInterpolClipNO0210(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float endToOutTexCoordQ;
  float startWord12;
  float windowScaleZ;
  float clipZThenNdcZ;
  float endToOutTexCoordT;
  float clipWThenInvW;
  float endTexCoordR;
  float outInvW;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endClipX;
  float endClipY;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint texMaskRemaining;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordS;
  float startWord1e;
  float windowBiasZ;
  uint texEnableMask;
  uint clipOutcode;
  int endVertexAtUnit;
  uint texUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        if (startVertex != outVertex) {
          *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
          *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
          *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
          *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
          *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
          startWord12 = startVertex[0x12];
          outVertex[0x1d] = startVertex[0x1d];
          startWord1e = startVertex[0x1e];
          outVertex[0x12] = startWord12;
          outVertex[0x1e] = startWord1e;
        }
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endToOutTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = *(float *)(endVertexAtUnit + 0x80);
      endToOutTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = *(float *)(endVertex + 0x1c);
        endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
        endTexCoordS = endTexCoordS * endClipW;
        endToOutTexCoordT = endToOutTexCoordT * endClipW;
        endTexCoordR = endTexCoordR * endClipW;
      }
      outTexCoordS = edgeT * (endTexCoordS - startVertex[texUnit * 4 + 0x20]) + startVertex[texUnit * 4 + 0x20];
      endToOutTexCoordT = edgeT * (endToOutTexCoordT - startVertex[texUnit * 4 + 0x21]) + startVertex[texUnit * 4 + 0x21];
      outTexCoordR = edgeT * (endTexCoordR - startVertex[texUnit * 4 + 0x22]) + startVertex[texUnit * 4 + 0x22];
      endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - startVertex[texUnit * 4 + 0x23]) + startVertex[texUnit * 4 + 0x23];
      if (insideFrustum) {
        outInvW = outVertex[3];
        endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        endToOutTexCoordT = endToOutTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = endToOutTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = endToOutTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO0210w @ 0xbc360 (888 bytes) */
uint _gleInterpolClipNO0210w(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startTexCoordQ;
  float startWord12;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startTexCoordR;
  float clipWThenInvW;
  float endTexCoordQ;
  float negClipW;
  float endTexCoordT;
  float endClipX;
  float endTexCoordR;
  float endClipY;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint texMaskRemaining;
  float clipYThenNdcY;
  float startTexCoordT;
  float startWord1e;
  float windowBiasZ;
  uint texEnableMask;
  uint clipOutcode;
  uint texUnit;
  int endVertexAtUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        if (startVertex != outVertex) {
          *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
          *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
          *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
          *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
          *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
          startWord12 = startVertex[0x12];
          outVertex[0x1d] = startVertex[0x1d];
          startWord1e = startVertex[0x1e];
          outVertex[0x12] = startWord12;
          outVertex[0x1e] = startWord1e;
        }
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = startVertex[texUnit * 4 + 0x23];
      startTexCoordT = startVertex[texUnit * 4 + 0x21];
      startTexCoordR = startVertex[texUnit * 4 + 0x22];
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           edgeT * (*(float *)(endVertexAtUnit + 0x80) - startVertex[texUnit * 4 + 0x20]) +
           startVertex[texUnit * 4 + 0x20];
      outVertex[texUnit * 4 + 0x21] = edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT;
      outVertex[texUnit * 4 + 0x22] = edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR;
      outVertex[texUnit * 4 + 0x23] = edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO1000 @ 0xbc6d8 (740 bytes) */
uint _gleInterpolClipNO1000(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord0f;
  float windowBiasZ;
  float clipYThenNdcY;
  float startWord0d;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startWord0e;
  float clipWThenInvW;
  float endWord0f;
  float negClipW;
  float endWord0d;
  float endClipX;
  float endClipY;
  float endWord0e;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord0f = *(float *)(startVertex + 0x3c);
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  outVertex[0xc] = edgeT * (*(float *)(endVertex + 0x30) - *(float *)(startVertex + 0x30)) +
                 *(float *)(startVertex + 0x30);
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  return clipOutcode;
}

/* _gleInterpolClipNO1001 @ 0xbc9bc (824 bytes) */
uint _gleInterpolClipNO1001(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord0b;
  float startWord11;
  float windowBiasZ;
  float clipYThenNdcY;
  float startWord09;
  float startWord12;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startWord0a;
  float endWord11;
  float clipWThenInvW;
  float endWord0b;
  float endWord12;
  float negClipW;
  float endWord09;
  float endClipX;
  float endClipY;
  float endWord0a;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord11 = startVertex[0x11];
  startWord12 = startVertex[0x12];
  endWord11 = *(float *)(endVertex + 0x44);
  endWord12 = *(float *)(endVertex + 0x48);
  outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
  outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
  outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
  if (startVertex != outVertex) {
    outVertex[0x1d] = startVertex[0x1d];
    outVertex[0x1e] = startVertex[0x1e];
  }
  startWord0b = startVertex[0xb];
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  endWord0b = *(float *)(endVertex + 0x2c);
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
  outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
  outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
  outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
  return clipOutcode;
}

/* _gleInterpolClipNO1010 @ 0xbccf4 (760 bytes) */
uint _gleInterpolClipNO1010(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord0f;
  float windowBiasZ;
  float clipYThenNdcY;
  float startWord0c;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startWord0d;
  float clipWThenInvW;
  float endWord0f;
  float negClipW;
  float endWord0c;
  float endClipX;
  float endClipY;
  float startWord0e;
  float endClipZ;
  float endWord0d;
  float endClipW;
  float endWord0e;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord0f = *(float *)(startVertex + 0x3c);
  startWord0c = *(float *)(startVertex + 0x30);
  startWord0d = *(float *)(startVertex + 0x34);
  endWord0f = *(float *)(endVertex + 0x3c);
  endWord0c = *(float *)(endVertex + 0x30);
  startWord0e = *(float *)(startVertex + 0x38);
  endWord0d = *(float *)(endVertex + 0x34);
  outVertex[0x13] =
       edgeT * (*(float *)(endVertex + 0x4c) - *(float *)(startVertex + 0x4c)) +
       *(float *)(startVertex + 0x4c);
  endWord0e = *(float *)(endVertex + 0x38);
  outVertex[0xc] = edgeT * (endWord0c - startWord0c) + startWord0c;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  return clipOutcode;
}

/* _gleInterpolClipNO1011 @ 0xbcfec (844 bytes) */
uint _gleInterpolClipNO1011(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord0b;
  float startWord10;
  float windowBiasZ;
  float clipYThenNdcY;
  float startWord09;
  float startWord11;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startWord0a;
  float endWord10;
  float clipWThenInvW;
  float endWord0b;
  float endWord11;
  float negClipW;
  float endWord09;
  float startWord12;
  float endClipX;
  float endClipY;
  float endWord0a;
  float endWord12;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord10 = startVertex[0x10];
  startWord11 = startVertex[0x11];
  endWord10 = *(float *)(endVertex + 0x40);
  endWord11 = *(float *)(endVertex + 0x44);
  startWord12 = startVertex[0x12];
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  endWord12 = *(float *)(endVertex + 0x48);
  outVertex[0x10] = edgeT * (endWord10 - startWord10) + startWord10;
  outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
  outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
  if (startVertex != outVertex) {
    outVertex[0x1d] = startVertex[0x1d];
    outVertex[0x1e] = startVertex[0x1e];
  }
  startWord0b = startVertex[0xb];
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  endWord0b = *(float *)(endVertex + 0x2c);
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
  outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
  outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
  outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
  return clipOutcode;
}

/* _gleInterpolClipNO1100 @ 0xbd338 (876 bytes) */
uint _gleInterpolClipNO1100(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  char endFlagByte7f;
  float clipXThenNdcX;
  float outTexCoordR;
  float endTexCoordS;
  float startWord0d;
  float windowBiasZ;
  float clipYThenNdcY;
  float endToOutTexCoordT;
  float startWord0e;
  float windowScaleZ;
  float clipZThenNdcZ;
  float endTexCoordR;
  float outInvW;
  float startWord0f;
  float clipWThenInvW;
  float endToOutTexCoordQ;
  float endWord0d;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endWord0e;
  float endClipX;
  float endClipY;
  float endWord0f;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  startWord0f = *(float *)(startVertex + 0x3c);
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  endFlagByte7f = *(char *)(endVertex + 0x7f);
  outVertex[0xc] = edgeT * (*(float *)(endVertex + 0x30) - *(float *)(startVertex + 0x30)) +
                 *(float *)(startVertex + 0x30);
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  endTexCoordS = *(float *)(endVertex + 0x80);
  endToOutTexCoordT = *(float *)(endVertex + 0x84);
  endTexCoordR = *(float *)(endVertex + 0x88);
  endToOutTexCoordQ = *(float *)(endVertex + 0x8c);
  if (endFlagByte7f == '\0') {
    endClipW = *(float *)(endVertex + 0x1c);
    endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
    endTexCoordS = endTexCoordS * endClipW;
    endToOutTexCoordT = endToOutTexCoordT * endClipW;
    endTexCoordR = endTexCoordR * endClipW;
  }
  outTexCoordS = edgeT * (endTexCoordS - *(float *)(startVertex + 0x80)) + *(float *)(startVertex + 0x80);
  endToOutTexCoordT = edgeT * (endToOutTexCoordT - *(float *)(startVertex + 0x84)) + *(float *)(startVertex + 0x84);
  endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - *(float *)(startVertex + 0x8c)) + *(float *)(startVertex + 0x8c);
  outTexCoordR = edgeT * (endTexCoordR - *(float *)(startVertex + 0x88)) + *(float *)(startVertex + 0x88);
  if (insideFrustum) {
    outInvW = outVertex[3];
    endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
    outTexCoordS = outTexCoordS * outInvW;
    endToOutTexCoordT = endToOutTexCoordT * outInvW;
    outTexCoordR = outTexCoordR * outInvW;
  }
  outVertex[0x23] = endToOutTexCoordQ;
  outVertex[0x20] = outTexCoordS;
  outVertex[0x21] = endToOutTexCoordT;
  outVertex[0x22] = outTexCoordR;
  return clipOutcode;
}

/* _gleInterpolClipNO1100w @ 0xbd6a4 (820 bytes) */
uint _gleInterpolClipNO1100w(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord23;
  float startWord0d;
  float windowBiasZ;
  float clipYThenNdcY;
  float startWord21;
  float startWord0e;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startWord22;
  float startWord0f;
  float clipWThenInvW;
  float endWord23;
  float endWord0d;
  float negClipW;
  float endWord21;
  float endWord0e;
  float endClipX;
  float endClipY;
  float endWord22;
  float endWord0f;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  startWord0f = *(float *)(startVertex + 0x3c);
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0xc] = edgeT * (*(float *)(endVertex + 0x30) - *(float *)(startVertex + 0x30)) +
                 *(float *)(startVertex + 0x30);
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  startWord23 = *(float *)(startVertex + 0x8c);
  startWord21 = *(float *)(startVertex + 0x84);
  startWord22 = *(float *)(startVertex + 0x88);
  endWord23 = *(float *)(endVertex + 0x8c);
  endWord21 = *(float *)(endVertex + 0x84);
  endWord22 = *(float *)(endVertex + 0x88);
  outVertex[0x20] =
       edgeT * (*(float *)(endVertex + 0x80) - *(float *)(startVertex + 0x80)) +
       *(float *)(startVertex + 0x80);
  outVertex[0x21] = edgeT * (endWord21 - startWord21) + startWord21;
  outVertex[0x23] = edgeT * (endWord23 - startWord23) + startWord23;
  outVertex[0x22] = edgeT * (endWord22 - startWord22) + startWord22;
  return clipOutcode;
}

/* _gleInterpolClipNO1101 @ 0xbd9d8 (960 bytes) */
uint _gleInterpolClipNO1101(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float outTexCoordQ;
  float endTexCoordS;
  float startWord0b;
  float startWord11;
  float windowBiasZ;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordT;
  float startWord09;
  float startWord12;
  float windowScaleZ;
  float clipZThenNdcZ;
  float endTexCoordR;
  float startWord0a;
  float endWord11;
  float outInvW;
  float clipWThenInvW;
  float endTexCoordQ;
  float endWord0b;
  float endWord12;
  float negClipW;
  float outTexCoordT;
  float endWord09;
  float endClipW;
  float endClipX;
  float outTexCoordS;
  float endWord0a;
  float endClipY;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  endTexCoordS = *(float *)(endVertex + 0x80);
  endTexCoordT = *(float *)(endVertex + 0x84);
  endTexCoordR = *(float *)(endVertex + 0x88);
  endTexCoordQ = *(float *)(endVertex + 0x8c);
  if (*(char *)(endVertex + 0x7f) == '\0') {
    endClipW = *(float *)(endVertex + 0x1c);
    endTexCoordQ = endTexCoordQ * endClipW;
    endTexCoordS = endTexCoordS * endClipW;
    endTexCoordT = endTexCoordT * endClipW;
    endTexCoordR = endTexCoordR * endClipW;
  }
  outTexCoordS = edgeT * (endTexCoordS - startVertex[0x20]) + startVertex[0x20];
  outTexCoordT = edgeT * (endTexCoordT - startVertex[0x21]) + startVertex[0x21];
  outTexCoordR = edgeT * (endTexCoordR - startVertex[0x22]) + startVertex[0x22];
  outTexCoordQ = edgeT * (endTexCoordQ - startVertex[0x23]) + startVertex[0x23];
  if (insideFrustum) {
    outInvW = outVertex[3];
    outTexCoordQ = outTexCoordQ * outInvW;
    outTexCoordS = outTexCoordS * outInvW;
    outTexCoordT = outTexCoordT * outInvW;
    outTexCoordR = outTexCoordR * outInvW;
  }
  outVertex[0x20] = outTexCoordS;
  outVertex[0x21] = outTexCoordT;
  outVertex[0x22] = outTexCoordR;
  outVertex[0x23] = outTexCoordQ;
  startWord11 = startVertex[0x11];
  startWord12 = startVertex[0x12];
  endWord11 = *(float *)(endVertex + 0x44);
  endWord12 = *(float *)(endVertex + 0x48);
  outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
  outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
  outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
  if (startVertex != outVertex) {
    outVertex[0x1d] = startVertex[0x1d];
    outVertex[0x1e] = startVertex[0x1e];
  }
  startWord0b = startVertex[0xb];
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  endWord0b = *(float *)(endVertex + 0x2c);
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
  outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
  outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
  outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
  return clipOutcode;
}

/* _gleInterpolClipNO1101w @ 0xbdd98 (904 bytes) */
uint _gleInterpolClipNO1101w(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord0b;
  float startWord11;
  float startWord21;
  float windowBiasZ;
  float clipYThenNdcY;
  float startWord09;
  float startWord12;
  float startWord22;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startWord0a;
  float endWord11;
  float startWord23;
  float clipWThenInvW;
  float endWord0b;
  float endWord12;
  float endWord21;
  float negClipW;
  float endWord09;
  float endWord22;
  float endClipX;
  float endClipY;
  float endWord0a;
  float endWord23;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord21 = startVertex[0x21];
  startWord22 = startVertex[0x22];
  startWord23 = startVertex[0x23];
  endWord21 = *(float *)(endVertex + 0x84);
  endWord22 = *(float *)(endVertex + 0x88);
  endWord23 = *(float *)(endVertex + 0x8c);
  outVertex[0x20] = edgeT * (*(float *)(endVertex + 0x80) - startVertex[0x20]) + startVertex[0x20];
  outVertex[0x21] = edgeT * (endWord21 - startWord21) + startWord21;
  outVertex[0x22] = edgeT * (endWord22 - startWord22) + startWord22;
  outVertex[0x23] = edgeT * (endWord23 - startWord23) + startWord23;
  startWord11 = startVertex[0x11];
  startWord12 = startVertex[0x12];
  endWord11 = *(float *)(endVertex + 0x44);
  endWord12 = *(float *)(endVertex + 0x48);
  outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
  outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
  outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
  if (startVertex != outVertex) {
    outVertex[0x1d] = startVertex[0x1d];
    outVertex[0x1e] = startVertex[0x1e];
  }
  startWord0b = startVertex[0xb];
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  endWord0b = *(float *)(endVertex + 0x2c);
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
  outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
  outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
  outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
  return clipOutcode;
}

/* _gleInterpolClipNO1110 @ 0xbe120 (896 bytes) */
uint _gleInterpolClipNO1110(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  char endFlagByte7f;
  float clipXThenNdcX;
  float outTexCoordR;
  float endTexCoordS;
  float startWord0c;
  float windowBiasZ;
  float clipYThenNdcY;
  float endToOutTexCoordT;
  float startWord0d;
  float windowScaleZ;
  float clipZThenNdcZ;
  float endTexCoordR;
  float outInvW;
  float startWord0f;
  float clipWThenInvW;
  float endToOutTexCoordQ;
  float endWord0c;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endWord0d;
  float endClipX;
  float endClipY;
  float startWord0e;
  float endClipZ;
  float endWord0f;
  float endClipW2;
  float endWord0e;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord0c = *(float *)(startVertex + 0x30);
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0f = *(float *)(startVertex + 0x3c);
  endWord0c = *(float *)(endVertex + 0x30);
  endWord0d = *(float *)(endVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0x13] =
       edgeT * (*(float *)(endVertex + 0x4c) - *(float *)(startVertex + 0x4c)) +
       *(float *)(startVertex + 0x4c);
  endWord0e = *(float *)(endVertex + 0x38);
  endFlagByte7f = *(char *)(endVertex + 0x7f);
  outVertex[0xc] = edgeT * (endWord0c - startWord0c) + startWord0c;
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  endTexCoordS = *(float *)(endVertex + 0x80);
  endToOutTexCoordT = *(float *)(endVertex + 0x84);
  endTexCoordR = *(float *)(endVertex + 0x88);
  endToOutTexCoordQ = *(float *)(endVertex + 0x8c);
  if (endFlagByte7f == '\0') {
    endClipW = *(float *)(endVertex + 0x1c);
    endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
    endTexCoordS = endTexCoordS * endClipW;
    endToOutTexCoordT = endToOutTexCoordT * endClipW;
    endTexCoordR = endTexCoordR * endClipW;
  }
  outTexCoordS = edgeT * (endTexCoordS - *(float *)(startVertex + 0x80)) + *(float *)(startVertex + 0x80);
  endToOutTexCoordT = edgeT * (endToOutTexCoordT - *(float *)(startVertex + 0x84)) + *(float *)(startVertex + 0x84);
  endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - *(float *)(startVertex + 0x8c)) + *(float *)(startVertex + 0x8c);
  outTexCoordR = edgeT * (endTexCoordR - *(float *)(startVertex + 0x88)) + *(float *)(startVertex + 0x88);
  if (insideFrustum) {
    outInvW = outVertex[3];
    endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
    outTexCoordS = outTexCoordS * outInvW;
    endToOutTexCoordT = endToOutTexCoordT * outInvW;
    outTexCoordR = outTexCoordR * outInvW;
  }
  outVertex[0x23] = endToOutTexCoordQ;
  outVertex[0x20] = outTexCoordS;
  outVertex[0x21] = endToOutTexCoordT;
  outVertex[0x22] = outTexCoordR;
  return clipOutcode;
}

/* _gleInterpolClipNO1110w @ 0xbe4a0 (840 bytes) */
uint _gleInterpolClipNO1110w(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord23;
  float startWord0c;
  float windowBiasZ;
  float clipYThenNdcY;
  float startWord21;
  float startWord0d;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startWord22;
  float startWord0f;
  float clipWThenInvW;
  float endWord23;
  float endWord0c;
  float negClipW;
  float endWord21;
  float endWord0d;
  float endClipX;
  float endClipY;
  float endWord22;
  float startWord0e;
  float endClipZ;
  float endWord0f;
  float endClipW;
  float endWord0e;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  startWord0c = *(float *)(startVertex + 0x30);
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0f = *(float *)(startVertex + 0x3c);
  endWord0c = *(float *)(endVertex + 0x30);
  endWord0d = *(float *)(endVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0x13] =
       edgeT * (*(float *)(endVertex + 0x4c) - *(float *)(startVertex + 0x4c)) +
       *(float *)(startVertex + 0x4c);
  endWord0e = *(float *)(endVertex + 0x38);
  outVertex[0xc] = edgeT * (endWord0c - startWord0c) + startWord0c;
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  startWord23 = *(float *)(startVertex + 0x8c);
  startWord21 = *(float *)(startVertex + 0x84);
  startWord22 = *(float *)(startVertex + 0x88);
  endWord23 = *(float *)(endVertex + 0x8c);
  endWord21 = *(float *)(endVertex + 0x84);
  endWord22 = *(float *)(endVertex + 0x88);
  outVertex[0x20] =
       edgeT * (*(float *)(endVertex + 0x80) - *(float *)(startVertex + 0x80)) +
       *(float *)(startVertex + 0x80);
  outVertex[0x21] = edgeT * (endWord21 - startWord21) + startWord21;
  outVertex[0x23] = edgeT * (endWord23 - startWord23) + startWord23;
  outVertex[0x22] = edgeT * (endWord22 - startWord22) + startWord22;
  return clipOutcode;
}

/* _gleInterpolClipNO1111 @ 0xbe7e8 (980 bytes) */
uint _gleInterpolClipNO1111(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  char endFlagByte7f;
  float clipXThenNdcX;
  float outTexCoordQ;
  float endTexCoordS;
  float startWord0b;
  float startWord11;
  float windowBiasZ;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordT;
  float startWord09;
  float startWord12;
  float windowScaleZ;
  float clipZThenNdcZ;
  float endTexCoordR;
  float startWord0a;
  float endWord11;
  float outInvW;
  float clipWThenInvW;
  float endTexCoordQ;
  float endWord0b;
  float endWord12;
  float negClipW;
  float outTexCoordT;
  float endWord09;
  float endClipW;
  float endClipX;
  float outTexCoordS;
  float endWord0a;
  float endClipY;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  endFlagByte7f = *(char *)(endVertex + 0x7f);
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  endTexCoordS = *(float *)(endVertex + 0x80);
  endTexCoordT = *(float *)(endVertex + 0x84);
  endTexCoordR = *(float *)(endVertex + 0x88);
  endTexCoordQ = *(float *)(endVertex + 0x8c);
  if (endFlagByte7f == '\0') {
    endClipW = *(float *)(endVertex + 0x1c);
    endTexCoordQ = endTexCoordQ * endClipW;
    endTexCoordS = endTexCoordS * endClipW;
    endTexCoordT = endTexCoordT * endClipW;
    endTexCoordR = endTexCoordR * endClipW;
  }
  outTexCoordS = edgeT * (endTexCoordS - startVertex[0x20]) + startVertex[0x20];
  outTexCoordT = edgeT * (endTexCoordT - startVertex[0x21]) + startVertex[0x21];
  outTexCoordR = edgeT * (endTexCoordR - startVertex[0x22]) + startVertex[0x22];
  outTexCoordQ = edgeT * (endTexCoordQ - startVertex[0x23]) + startVertex[0x23];
  if (insideFrustum) {
    outInvW = outVertex[3];
    outTexCoordQ = outTexCoordQ * outInvW;
    outTexCoordS = outTexCoordS * outInvW;
    outTexCoordT = outTexCoordT * outInvW;
    outTexCoordR = outTexCoordR * outInvW;
  }
  outVertex[0x20] = outTexCoordS;
  outVertex[0x21] = outTexCoordT;
  outVertex[0x22] = outTexCoordR;
  outVertex[0x23] = outTexCoordQ;
  startWord11 = startVertex[0x11];
  startWord12 = startVertex[0x12];
  endWord11 = *(float *)(endVertex + 0x44);
  endWord12 = *(float *)(endVertex + 0x48);
  outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
  outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
  outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
  if (startVertex != outVertex) {
    outVertex[0x1d] = startVertex[0x1d];
    outVertex[0x1e] = startVertex[0x1e];
  }
  startWord0b = startVertex[0xb];
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  endWord0b = *(float *)(endVertex + 0x2c);
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
  outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
  outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
  outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
  return clipOutcode;
}

/* _gleInterpolClipNO1111w @ 0xbebbc (924 bytes) */
uint _gleInterpolClipNO1111w(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startWord0b;
  float startWord11;
  float startWord21;
  float windowBiasZ;
  float clipYThenNdcY;
  float startWord09;
  float startWord12;
  float startWord22;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startWord0a;
  float endWord11;
  float startWord23;
  float clipWThenInvW;
  float endWord0b;
  float endWord12;
  float endWord21;
  float negClipW;
  float endWord09;
  float endWord22;
  float endClipX;
  float endClipY;
  float endWord0a;
  float endWord23;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint clipOutcode;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  startWord21 = startVertex[0x21];
  startWord22 = startVertex[0x22];
  startWord23 = startVertex[0x23];
  endWord21 = *(float *)(endVertex + 0x84);
  endWord22 = *(float *)(endVertex + 0x88);
  endWord23 = *(float *)(endVertex + 0x8c);
  outVertex[0x20] = edgeT * (*(float *)(endVertex + 0x80) - startVertex[0x20]) + startVertex[0x20];
  outVertex[0x21] = edgeT * (endWord21 - startWord21) + startWord21;
  outVertex[0x22] = edgeT * (endWord22 - startWord22) + startWord22;
  outVertex[0x23] = edgeT * (endWord23 - startWord23) + startWord23;
  startWord11 = startVertex[0x11];
  startWord12 = startVertex[0x12];
  endWord11 = *(float *)(endVertex + 0x44);
  endWord12 = *(float *)(endVertex + 0x48);
  outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
  outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
  outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
  if (startVertex != outVertex) {
    outVertex[0x1d] = startVertex[0x1d];
    outVertex[0x1e] = startVertex[0x1e];
  }
  startWord0b = startVertex[0xb];
  startWord09 = startVertex[9];
  startWord0a = startVertex[10];
  endWord0b = *(float *)(endVertex + 0x2c);
  endWord09 = *(float *)(endVertex + 0x24);
  endWord0a = *(float *)(endVertex + 0x28);
  outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
  outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
  outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
  outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
  return clipOutcode;
}

/* _gleInterpolClipNO1200 @ 0xbef58 (932 bytes) */
uint _gleInterpolClipNO1200(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float endToOutTexCoordQ;
  float startWord0d;
  float windowScaleZ;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordS;
  float startWord0e;
  float windowBiasZ;
  float clipZThenNdcZ;
  float endToOutTexCoordT;
  float startWord0f;
  float clipWThenInvW;
  float endTexCoordR;
  float outInvW;
  float endWord0d;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endWord0e;
  float endClipX;
  float endClipY;
  float endWord0f;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint texMaskRemaining;
  int startVertexAtUnit;
  uint texEnableMask;
  uint clipOutcode;
  int endVertexAtUnit;
  uint texUnit;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  startWord0f = *(float *)(startVertex + 0x3c);
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0xc] = edgeT * (*(float *)(endVertex + 0x30) - *(float *)(startVertex + 0x30)) +
                 *(float *)(startVertex + 0x30);
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        return clipOutcode;
      }
    }
    else {
      startVertexAtUnit = texUnit * 0x10 + startVertex;
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endToOutTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = *(float *)(endVertexAtUnit + 0x80);
      endToOutTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = *(float *)(endVertex + 0x1c);
        endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
        endTexCoordS = endTexCoordS * endClipW;
        endToOutTexCoordT = endToOutTexCoordT * endClipW;
        endTexCoordR = endTexCoordR * endClipW;
      }
      outTexCoordS = edgeT * (endTexCoordS - *(float *)(startVertexAtUnit + 0x80)) + *(float *)(startVertexAtUnit + 0x80);
      endToOutTexCoordT = edgeT * (endToOutTexCoordT - *(float *)(startVertexAtUnit + 0x84)) + *(float *)(startVertexAtUnit + 0x84);
      outTexCoordR = edgeT * (endTexCoordR - *(float *)(startVertexAtUnit + 0x88)) + *(float *)(startVertexAtUnit + 0x88);
      endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - *(float *)(startVertexAtUnit + 0x8c)) + *(float *)(startVertexAtUnit + 0x8c);
      if (insideFrustum) {
        outInvW = outVertex[3];
        endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        endToOutTexCoordT = endToOutTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = endToOutTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = endToOutTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO1200w @ 0xbf2fc (876 bytes) */
uint _gleInterpolClipNO1200w(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startTexCoordQ;
  float startWord0d;
  float windowScaleZ;
  float clipYThenNdcY;
  float startTexCoordT;
  float startWord0e;
  float windowBiasZ;
  float clipZThenNdcZ;
  float startTexCoordR;
  float startWord0f;
  float clipWThenInvW;
  float endTexCoordQ;
  float endWord0d;
  float negClipW;
  float endTexCoordT;
  float endWord0e;
  float endClipX;
  float endTexCoordR;
  float endWord0f;
  float endClipY;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint texMaskRemaining;
  uint texEnableMask;
  uint clipOutcode;
  int startVertexAtUnit;
  uint texUnit;
  int endVertexAtUnit;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  startWord0f = *(float *)(startVertex + 0x3c);
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0xc] = edgeT * (*(float *)(endVertex + 0x30) - *(float *)(startVertex + 0x30)) +
                 *(float *)(startVertex + 0x30);
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        return clipOutcode;
      }
    }
    else {
      startVertexAtUnit = texUnit * 0x10 + startVertex;
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = *(float *)(startVertexAtUnit + 0x8c);
      startTexCoordT = *(float *)(startVertexAtUnit + 0x84);
      startTexCoordR = *(float *)(startVertexAtUnit + 0x88);
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           edgeT * (*(float *)(endVertexAtUnit + 0x80) - *(float *)(startVertexAtUnit + 0x80)) +
           *(float *)(startVertexAtUnit + 0x80);
      outVertex[texUnit * 4 + 0x21] = edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT;
      outVertex[texUnit * 4 + 0x22] = edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR;
      outVertex[texUnit * 4 + 0x23] = edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO1201 @ 0xbf668 (1016 bytes) */
uint _gleInterpolClipNO1201(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float endToOutTexCoordQ;
  float startWord0b;
  float startWord11;
  float windowScaleZ;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordS;
  float startWord09;
  float startWord12;
  float windowBiasZ;
  float clipZThenNdcZ;
  float endToOutTexCoordT;
  float startWord0a;
  float endWord11;
  float clipWThenInvW;
  float endTexCoordR;
  float outInvW;
  float endWord0b;
  float endWord12;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endWord09;
  float endClipX;
  float endClipY;
  float endWord0a;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint texMaskRemaining;
  uint texEnableMask;
  uint clipOutcode;
  int endVertexAtUnit;
  uint texUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texEnableMask = *(uint *)(glContext + 0x5150);
  texUnit = 0;
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        startWord11 = startVertex[0x11];
        startWord12 = startVertex[0x12];
        endWord11 = *(float *)(endVertex + 0x44);
        endWord12 = *(float *)(endVertex + 0x48);
        outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
        outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
        outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
        if (startVertex != outVertex) {
          outVertex[0x1d] = startVertex[0x1d];
          outVertex[0x1e] = startVertex[0x1e];
        }
        startWord0b = startVertex[0xb];
        startWord09 = startVertex[9];
        startWord0a = startVertex[10];
        endWord0b = *(float *)(endVertex + 0x2c);
        endWord09 = *(float *)(endVertex + 0x24);
        endWord0a = *(float *)(endVertex + 0x28);
        outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
        outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
        outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
        outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endToOutTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = *(float *)(endVertexAtUnit + 0x80);
      endToOutTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = *(float *)(endVertex + 0x1c);
        endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
        endTexCoordS = endTexCoordS * endClipW;
        endToOutTexCoordT = endToOutTexCoordT * endClipW;
        endTexCoordR = endTexCoordR * endClipW;
      }
      outTexCoordS = edgeT * (endTexCoordS - startVertex[texUnit * 4 + 0x20]) + startVertex[texUnit * 4 + 0x20];
      endToOutTexCoordT = edgeT * (endToOutTexCoordT - startVertex[texUnit * 4 + 0x21]) + startVertex[texUnit * 4 + 0x21];
      outTexCoordR = edgeT * (endTexCoordR - startVertex[texUnit * 4 + 0x22]) + startVertex[texUnit * 4 + 0x22];
      endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - startVertex[texUnit * 4 + 0x23]) + startVertex[texUnit * 4 + 0x23];
      if (insideFrustum) {
        outInvW = outVertex[3];
        endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        endToOutTexCoordT = endToOutTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = endToOutTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = endToOutTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO1201w @ 0xbfa60 (960 bytes) */
uint _gleInterpolClipNO1201w(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startTexCoordQ;
  float startWord0b;
  float startWord11;
  float windowScaleZ;
  float clipYThenNdcY;
  float startTexCoordT;
  float startWord09;
  float startWord12;
  float windowBiasZ;
  float clipZThenNdcZ;
  float startTexCoordR;
  float startWord0a;
  float endWord11;
  float clipWThenInvW;
  float endTexCoordQ;
  float endWord0b;
  float endWord12;
  float negClipW;
  float endTexCoordT;
  float endWord09;
  float endClipX;
  float endTexCoordR;
  float endWord0a;
  float endClipY;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint texMaskRemaining;
  uint texEnableMask;
  uint clipOutcode;
  uint texUnit;
  int endVertexAtUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texEnableMask = *(uint *)(glContext + 0x5150);
  texUnit = 0;
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        startWord11 = startVertex[0x11];
        startWord12 = startVertex[0x12];
        endWord11 = *(float *)(endVertex + 0x44);
        endWord12 = *(float *)(endVertex + 0x48);
        outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
        outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
        outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
        if (startVertex != outVertex) {
          outVertex[0x1d] = startVertex[0x1d];
          outVertex[0x1e] = startVertex[0x1e];
        }
        startWord0b = startVertex[0xb];
        startWord09 = startVertex[9];
        startWord0a = startVertex[10];
        endWord0b = *(float *)(endVertex + 0x2c);
        endWord09 = *(float *)(endVertex + 0x24);
        endWord0a = *(float *)(endVertex + 0x28);
        outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
        outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
        outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
        outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = startVertex[texUnit * 4 + 0x23];
      startTexCoordT = startVertex[texUnit * 4 + 0x21];
      startTexCoordR = startVertex[texUnit * 4 + 0x22];
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           edgeT * (*(float *)(endVertexAtUnit + 0x80) - startVertex[texUnit * 4 + 0x20]) +
           startVertex[texUnit * 4 + 0x20];
      outVertex[texUnit * 4 + 0x21] = edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT;
      outVertex[texUnit * 4 + 0x22] = edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR;
      outVertex[texUnit * 4 + 0x23] = edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO1210 @ 0xbfe20 (952 bytes) */
uint _gleInterpolClipNO1210(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float endToOutTexCoordQ;
  float startWord0c;
  float windowScaleZ;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordS;
  float startWord0d;
  float windowBiasZ;
  float clipZThenNdcZ;
  float endToOutTexCoordT;
  float startWord0f;
  float clipWThenInvW;
  float endTexCoordR;
  float outInvW;
  float endWord0c;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endWord0d;
  float endClipX;
  float endClipY;
  float startWord0e;
  float endClipZ;
  float endWord0f;
  float endClipW2;
  float endWord0e;
  float edgeT;
  uint texMaskRemaining;
  int startVertexAtUnit;
  uint texEnableMask;
  uint clipOutcode;
  int endVertexAtUnit;
  uint texUnit;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord0c = *(float *)(startVertex + 0x30);
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0f = *(float *)(startVertex + 0x3c);
  endWord0c = *(float *)(endVertex + 0x30);
  endWord0d = *(float *)(endVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0x13] =
       edgeT * (*(float *)(endVertex + 0x4c) - *(float *)(startVertex + 0x4c)) +
       *(float *)(startVertex + 0x4c);
  endWord0e = *(float *)(endVertex + 0x38);
  outVertex[0xc] = edgeT * (endWord0c - startWord0c) + startWord0c;
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        return clipOutcode;
      }
    }
    else {
      startVertexAtUnit = texUnit * 0x10 + startVertex;
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endToOutTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = *(float *)(endVertexAtUnit + 0x80);
      endToOutTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = *(float *)(endVertex + 0x1c);
        endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
        endTexCoordS = endTexCoordS * endClipW;
        endToOutTexCoordT = endToOutTexCoordT * endClipW;
        endTexCoordR = endTexCoordR * endClipW;
      }
      outTexCoordS = edgeT * (endTexCoordS - *(float *)(startVertexAtUnit + 0x80)) + *(float *)(startVertexAtUnit + 0x80);
      endToOutTexCoordT = edgeT * (endToOutTexCoordT - *(float *)(startVertexAtUnit + 0x84)) + *(float *)(startVertexAtUnit + 0x84);
      outTexCoordR = edgeT * (endTexCoordR - *(float *)(startVertexAtUnit + 0x88)) + *(float *)(startVertexAtUnit + 0x88);
      endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - *(float *)(startVertexAtUnit + 0x8c)) + *(float *)(startVertexAtUnit + 0x8c);
      if (insideFrustum) {
        outInvW = outVertex[3];
        endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        endToOutTexCoordT = endToOutTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = endToOutTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = endToOutTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO1210w @ 0xc01d8 (896 bytes) */
uint _gleInterpolClipNO1210w(int glContext,int startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startTexCoordQ;
  float startWord0c;
  float windowScaleZ;
  float clipYThenNdcY;
  float startTexCoordT;
  float startWord0d;
  float windowBiasZ;
  float clipZThenNdcZ;
  float startTexCoordR;
  float startWord0f;
  float clipWThenInvW;
  float endTexCoordQ;
  float endWord0c;
  float negClipW;
  float endTexCoordT;
  float endWord0d;
  float endClipX;
  float endTexCoordR;
  float startWord0e;
  float endClipY;
  float endClipZ;
  float endWord0f;
  float endClipW;
  float endWord0e;
  float edgeT;
  uint texMaskRemaining;
  uint texEnableMask;
  uint clipOutcode;
  int startVertexAtUnit;
  uint texUnit;
  int endVertexAtUnit;
  
  clipXThenNdcX = *(float *)(startVertex + 0x10);
  clipYThenNdcY = *(float *)(startVertex + 0x14);
  clipZThenNdcZ = *(float *)(startVertex + 0x18);
  clipWThenInvW = *(float *)(startVertex + 0x1c);
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x7c);
  startFlagByte7e = *(byte *)(startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord0c = *(float *)(startVertex + 0x30);
  startWord0d = *(float *)(startVertex + 0x34);
  startWord0f = *(float *)(startVertex + 0x3c);
  endWord0c = *(float *)(endVertex + 0x30);
  endWord0d = *(float *)(endVertex + 0x34);
  startWord0e = *(float *)(startVertex + 0x38);
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0x13] =
       edgeT * (*(float *)(endVertex + 0x4c) - *(float *)(startVertex + 0x4c)) +
       *(float *)(startVertex + 0x4c);
  endWord0e = *(float *)(endVertex + 0x38);
  outVertex[0xc] = edgeT * (endWord0c - startWord0c) + startWord0c;
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        return clipOutcode;
      }
    }
    else {
      startVertexAtUnit = texUnit * 0x10 + startVertex;
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = *(float *)(startVertexAtUnit + 0x8c);
      startTexCoordT = *(float *)(startVertexAtUnit + 0x84);
      startTexCoordR = *(float *)(startVertexAtUnit + 0x88);
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           edgeT * (*(float *)(endVertexAtUnit + 0x80) - *(float *)(startVertexAtUnit + 0x80)) +
           *(float *)(startVertexAtUnit + 0x80);
      outVertex[texUnit * 4 + 0x21] = edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT;
      outVertex[texUnit * 4 + 0x22] = edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR;
      outVertex[texUnit * 4 + 0x23] = edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO1211 @ 0xc0558 (1036 bytes) */
uint _gleInterpolClipNO1211(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float endToOutTexCoordQ;
  float startWord0b;
  float startWord11;
  float windowScaleZ;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordS;
  float startWord09;
  float startWord12;
  float windowBiasZ;
  float clipZThenNdcZ;
  float endToOutTexCoordT;
  float startWord0a;
  float endWord11;
  float clipWThenInvW;
  float endTexCoordR;
  float outInvW;
  float endWord0b;
  float endWord12;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endWord09;
  float endClipX;
  float endClipY;
  float endWord0a;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint texMaskRemaining;
  uint texEnableMask;
  uint clipOutcode;
  int endVertexAtUnit;
  uint texUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        startWord11 = startVertex[0x11];
        startWord12 = startVertex[0x12];
        endWord11 = *(float *)(endVertex + 0x44);
        endWord12 = *(float *)(endVertex + 0x48);
        outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
        outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
        outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
        if (startVertex != outVertex) {
          outVertex[0x1d] = startVertex[0x1d];
          outVertex[0x1e] = startVertex[0x1e];
        }
        startWord0b = startVertex[0xb];
        startWord09 = startVertex[9];
        startWord0a = startVertex[10];
        endWord0b = *(float *)(endVertex + 0x2c);
        endWord09 = *(float *)(endVertex + 0x24);
        endWord0a = *(float *)(endVertex + 0x28);
        outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
        outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
        outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
        outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endToOutTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = *(float *)(endVertexAtUnit + 0x80);
      endToOutTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = *(float *)(endVertex + 0x1c);
        endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
        endTexCoordS = endTexCoordS * endClipW;
        endToOutTexCoordT = endToOutTexCoordT * endClipW;
        endTexCoordR = endTexCoordR * endClipW;
      }
      outTexCoordS = edgeT * (endTexCoordS - startVertex[texUnit * 4 + 0x20]) + startVertex[texUnit * 4 + 0x20];
      endToOutTexCoordT = edgeT * (endToOutTexCoordT - startVertex[texUnit * 4 + 0x21]) + startVertex[texUnit * 4 + 0x21];
      outTexCoordR = edgeT * (endTexCoordR - startVertex[texUnit * 4 + 0x22]) + startVertex[texUnit * 4 + 0x22];
      endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - startVertex[texUnit * 4 + 0x23]) + startVertex[texUnit * 4 + 0x23];
      if (insideFrustum) {
        outInvW = outVertex[3];
        endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        endToOutTexCoordT = endToOutTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = endToOutTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = endToOutTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipNO1211w @ 0xc0964 (980 bytes) */
uint _gleInterpolClipNO1211w(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startTexCoordQ;
  float startWord0b;
  float startWord11;
  float windowScaleZ;
  float clipYThenNdcY;
  float startTexCoordT;
  float startWord09;
  float startWord12;
  float windowBiasZ;
  float clipZThenNdcZ;
  float startTexCoordR;
  float startWord0a;
  float endWord11;
  float clipWThenInvW;
  float endTexCoordQ;
  float endWord0b;
  float endWord12;
  float negClipW;
  float endTexCoordT;
  float endWord09;
  float endClipX;
  float endTexCoordR;
  float endWord0a;
  float endClipY;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint texMaskRemaining;
  uint texEnableMask;
  uint clipOutcode;
  uint texUnit;
  int endVertexAtUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  outVertex[0x13] = edgeT * (*(float *)(endVertex + 0x4c) - startVertex[0x13]) + startVertex[0x13];
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        startWord11 = startVertex[0x11];
        startWord12 = startVertex[0x12];
        endWord11 = *(float *)(endVertex + 0x44);
        endWord12 = *(float *)(endVertex + 0x48);
        outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
        outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
        outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
        if (startVertex != outVertex) {
          outVertex[0x1d] = startVertex[0x1d];
          outVertex[0x1e] = startVertex[0x1e];
        }
        startWord0b = startVertex[0xb];
        startWord09 = startVertex[9];
        startWord0a = startVertex[10];
        endWord0b = *(float *)(endVertex + 0x2c);
        endWord09 = *(float *)(endVertex + 0x24);
        endWord0a = *(float *)(endVertex + 0x28);
        outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
        outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
        outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
        outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = startVertex[texUnit * 4 + 0x23];
      startTexCoordT = startVertex[texUnit * 4 + 0x21];
      startTexCoordR = startVertex[texUnit * 4 + 0x22];
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           edgeT * (*(float *)(endVertexAtUnit + 0x80) - startVertex[texUnit * 4 + 0x20]) +
           startVertex[texUnit * 4 + 0x20];
      outVertex[texUnit * 4 + 0x21] = edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT;
      outVertex[texUnit * 4 + 0x22] = edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR;
      outVertex[texUnit * 4 + 0x23] = edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipAllFlat @ 0xc0d38 (980 bytes) */
uint _gleInterpolClipAllFlat(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float endToOutTexCoordQ;
  float startWord16;
  float startWord13;
  float windowScaleZ;
  float clipZThenNdcZ;
  float endToOutTexCoordT;
  float clipWThenInvW;
  float endTexCoordR;
  float outInvW;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endClipX;
  float endClipY;
  float endClipZ;
  float endClipW2;
  float edgeT;
  uint texMaskRemaining;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordS;
  float startWord1e;
  float endWord13;
  float windowBiasZ;
  uint texEnableMask;
  uint clipOutcode;
  int endVertexAtUnit;
  uint texUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord13 = startVertex[0x13];
  endWord13 = *(float *)(endVertex + 0x4c);
  outVertex[0x17] = edgeT * (*(float *)(endVertex + 0x5c) - startVertex[0x17]) + startVertex[0x17];
  outVertex[0x13] = edgeT * (endWord13 - startWord13) + startWord13;
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        if (startVertex != outVertex) {
          *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
          *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
          *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
          *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
          *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
          outVertex[0x12] = startVertex[0x12];
          *(undefined8 *)(outVertex + 0x14) = *(undefined8 *)(startVertex + 0x14);
          startWord16 = startVertex[0x16];
          outVertex[0x1d] = startVertex[0x1d];
          startWord1e = startVertex[0x1e];
          outVertex[0x16] = startWord16;
          outVertex[0x1e] = startWord1e;
        }
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endToOutTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = *(float *)(endVertexAtUnit + 0x80);
      endToOutTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = *(float *)(endVertex + 0x1c);
        endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
        endTexCoordS = endTexCoordS * endClipW;
        endToOutTexCoordT = endToOutTexCoordT * endClipW;
        endTexCoordR = endTexCoordR * endClipW;
      }
      outTexCoordS = edgeT * (endTexCoordS - startVertex[texUnit * 4 + 0x20]) + startVertex[texUnit * 4 + 0x20];
      endToOutTexCoordT = edgeT * (endToOutTexCoordT - startVertex[texUnit * 4 + 0x21]) + startVertex[texUnit * 4 + 0x21];
      outTexCoordR = edgeT * (endTexCoordR - startVertex[texUnit * 4 + 0x22]) + startVertex[texUnit * 4 + 0x22];
      endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - startVertex[texUnit * 4 + 0x23]) + startVertex[texUnit * 4 + 0x23];
      if (insideFrustum) {
        outInvW = outVertex[3];
        endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        endToOutTexCoordT = endToOutTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = endToOutTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = endToOutTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipAllFlatw @ 0xc110c (924 bytes) */
uint _gleInterpolClipAllFlatw(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startTexCoordQ;
  float startWord16;
  float startWord13;
  float windowScaleZ;
  float clipZThenNdcZ;
  float startTexCoordR;
  float clipWThenInvW;
  float endTexCoordQ;
  float negClipW;
  float endTexCoordT;
  float endClipX;
  float endTexCoordR;
  float endClipY;
  float endClipZ;
  float endClipW;
  float edgeT;
  uint texMaskRemaining;
  float clipYThenNdcY;
  float startTexCoordT;
  float startWord1e;
  float endWord13;
  float windowBiasZ;
  uint texEnableMask;
  uint clipOutcode;
  uint texUnit;
  int endVertexAtUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord13 = startVertex[0x13];
  endWord13 = *(float *)(endVertex + 0x4c);
  outVertex[0x17] = edgeT * (*(float *)(endVertex + 0x5c) - startVertex[0x17]) + startVertex[0x17];
  outVertex[0x13] = edgeT * (endWord13 - startWord13) + startWord13;
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        if (startVertex != outVertex) {
          *(undefined8 *)(outVertex + 8) = *(undefined8 *)(startVertex + 8);
          *(undefined8 *)(outVertex + 10) = *(undefined8 *)(startVertex + 10);
          *(undefined8 *)(outVertex + 0xc) = *(undefined8 *)(startVertex + 0xc);
          *(undefined8 *)(outVertex + 0xe) = *(undefined8 *)(startVertex + 0xe);
          *(undefined8 *)(outVertex + 0x10) = *(undefined8 *)(startVertex + 0x10);
          outVertex[0x12] = startVertex[0x12];
          *(undefined8 *)(outVertex + 0x14) = *(undefined8 *)(startVertex + 0x14);
          startWord16 = startVertex[0x16];
          outVertex[0x1d] = startVertex[0x1d];
          startWord1e = startVertex[0x1e];
          outVertex[0x16] = startWord16;
          outVertex[0x1e] = startWord1e;
        }
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = startVertex[texUnit * 4 + 0x23];
      startTexCoordT = startVertex[texUnit * 4 + 0x21];
      startTexCoordR = startVertex[texUnit * 4 + 0x22];
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           edgeT * (*(float *)(endVertexAtUnit + 0x80) - startVertex[texUnit * 4 + 0x20]) +
           startVertex[texUnit * 4 + 0x20];
      outVertex[texUnit * 4 + 0x21] = edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT;
      outVertex[texUnit * 4 + 0x22] = edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR;
      outVertex[texUnit * 4 + 0x23] = edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipAllSmooth @ 0xc14a8 (1196 bytes) */
uint _gleInterpolClipAllSmooth(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float endToOutTexCoordQ;
  float startWord0b;
  float startWord11;
  float endWord0d;
  float startWord13;
  float windowScaleZ;
  float clipYThenNdcY;
  float outTexCoordR;
  float endTexCoordS;
  float startWord09;
  float startWord12;
  float endWord0e;
  float endWord13;
  float windowBiasZ;
  float clipZThenNdcZ;
  float endToOutTexCoordT;
  float startWord0a;
  float endWord11;
  float startWord15;
  float startWord0c;
  float clipWThenInvW;
  float endTexCoordR;
  float outInvW;
  float endWord0b;
  float endWord12;
  float endWord15;
  float endWord0c;
  float negClipW;
  float outTexCoordS;
  float endClipW;
  float endWord09;
  float startWord0f;
  float endClipX;
  float endClipY;
  float endWord0a;
  float startWord0e;
  float endClipZ;
  float startWord0d;
  float endClipW2;
  float endWord0f;
  float startWord14;
  float endWord14;
  float startWord16;
  float endWord16;
  float edgeT;
  uint texMaskRemaining;
  uint texEnableMask;
  uint clipOutcode;
  int endVertexAtUnit;
  uint texUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW2 = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW2 + endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW2 - endClipZ));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW2 + endClipX));
        clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW2 - endClipX));
        clipXThenNdcX = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW2 + endClipY));
      clipWThenInvW = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW2 - endClipY));
      clipYThenNdcY = edgeT * (endClipW2 - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord13 = startVertex[0x13];
  endWord13 = *(float *)(endVertex + 0x4c);
  startWord0c = startVertex[0xc];
  endWord0c = *(float *)(endVertex + 0x30);
  startWord0f = startVertex[0xf];
  startWord0e = startVertex[0xe];
  startWord0d = startVertex[0xd];
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0x17] = edgeT * (*(float *)(endVertex + 0x5c) - startVertex[0x17]) + startVertex[0x17];
  outVertex[0x13] = edgeT * (endWord13 - startWord13) + startWord13;
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  startWord14 = startVertex[0x14];
  endWord14 = *(float *)(endVertex + 0x50);
  outVertex[0xc] = edgeT * (endWord0c - startWord0c) + startWord0c;
  startWord15 = startVertex[0x15];
  endWord15 = *(float *)(endVertex + 0x54);
  startWord16 = startVertex[0x16];
  endWord16 = *(float *)(endVertex + 0x58);
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  outVertex[0x14] = edgeT * (endWord14 - startWord14) + startWord14;
  outVertex[0x15] = edgeT * (endWord15 - startWord15) + startWord15;
  outVertex[0x16] = edgeT * (endWord16 - startWord16) + startWord16;
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        startWord11 = startVertex[0x11];
        startWord12 = startVertex[0x12];
        endWord11 = *(float *)(endVertex + 0x44);
        endWord12 = *(float *)(endVertex + 0x48);
        outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
        outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
        outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
        if (startVertex != outVertex) {
          outVertex[0x1d] = startVertex[0x1d];
          outVertex[0x1e] = startVertex[0x1e];
        }
        startWord0b = startVertex[0xb];
        startWord09 = startVertex[9];
        startWord0a = startVertex[10];
        endWord0b = *(float *)(endVertex + 0x2c);
        endWord09 = *(float *)(endVertex + 0x24);
        endWord0a = *(float *)(endVertex + 0x28);
        outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
        outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
        outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
        outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      endToOutTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordS = *(float *)(endVertexAtUnit + 0x80);
      endToOutTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      if (*(char *)(endVertex + 0x7f) == '\0') {
        endClipW = *(float *)(endVertex + 0x1c);
        endToOutTexCoordQ = endToOutTexCoordQ * endClipW;
        endTexCoordS = endTexCoordS * endClipW;
        endToOutTexCoordT = endToOutTexCoordT * endClipW;
        endTexCoordR = endTexCoordR * endClipW;
      }
      outTexCoordS = edgeT * (endTexCoordS - startVertex[texUnit * 4 + 0x20]) + startVertex[texUnit * 4 + 0x20];
      endToOutTexCoordT = edgeT * (endToOutTexCoordT - startVertex[texUnit * 4 + 0x21]) + startVertex[texUnit * 4 + 0x21];
      outTexCoordR = edgeT * (endTexCoordR - startVertex[texUnit * 4 + 0x22]) + startVertex[texUnit * 4 + 0x22];
      endToOutTexCoordQ = edgeT * (endToOutTexCoordQ - startVertex[texUnit * 4 + 0x23]) + startVertex[texUnit * 4 + 0x23];
      if (insideFrustum) {
        outInvW = outVertex[3];
        endToOutTexCoordQ = endToOutTexCoordQ * outInvW;
        outTexCoordS = outTexCoordS * outInvW;
        endToOutTexCoordT = endToOutTexCoordT * outInvW;
        outTexCoordR = outTexCoordR * outInvW;
      }
      outVertex[texUnit * 4 + 0x23] = endToOutTexCoordQ;
      outVertex[texUnit * 4 + 0x20] = outTexCoordS;
      outVertex[texUnit * 4 + 0x21] = endToOutTexCoordT;
      outVertex[texUnit * 4 + 0x22] = outTexCoordR;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleInterpolClipAllSmoothw @ 0xc1954 (1140 bytes) */
uint _gleInterpolClipAllSmoothw(int glContext,float *startVertex,int endVertex,float *outVertex,uint clipPlane)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  bool insideFrustum;
  byte startFlagByte7c;
  byte startFlagByte7e;
  float clipXThenNdcX;
  float startTexCoordQ;
  float startWord0b;
  float startWord11;
  float endWord0d;
  float startWord13;
  float windowScaleZ;
  float clipYThenNdcY;
  float startTexCoordT;
  float startWord09;
  float startWord12;
  float endWord0e;
  float endWord13;
  float windowBiasZ;
  float clipZThenNdcZ;
  float startTexCoordR;
  float startWord0a;
  float endWord11;
  float startWord15;
  float startWord0c;
  float clipWThenInvW;
  float endTexCoordQ;
  float endWord0b;
  float endWord12;
  float endWord15;
  float endWord0c;
  float negClipW;
  float endTexCoordT;
  float endWord09;
  float startWord0f;
  float endClipX;
  float endTexCoordR;
  float endWord0a;
  float startWord0e;
  float endClipY;
  float endClipZ;
  float startWord0d;
  float endClipW;
  float endWord0f;
  float startWord14;
  float endWord14;
  float startWord16;
  float endWord16;
  float edgeT;
  uint texMaskRemaining;
  uint texEnableMask;
  uint clipOutcode;
  uint texUnit;
  int endVertexAtUnit;
  
  clipXThenNdcX = startVertex[4];
  clipYThenNdcY = startVertex[5];
  clipZThenNdcZ = startVertex[6];
  clipWThenInvW = startVertex[7];
  endClipX = *(float *)(endVertex + 0x10);
  endClipY = *(float *)(endVertex + 0x14);
  endClipZ = *(float *)(endVertex + 0x18);
  endClipW = *(float *)(endVertex + 0x1c);
  if (clipPlane < 3) {
    if (clipPlane == 1) {
      edgeT = (clipWThenInvW + clipZThenNdcZ) / ((clipWThenInvW + clipZThenNdcZ) - (endClipW + endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = -clipWThenInvW;
      if (clipWThenInvW < FLOAT_00108e50) {
        clipOutcode = 2;
      }
      else {
        clipOutcode = 0;
      }
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipZThenNdcZ) / ((clipWThenInvW - clipZThenNdcZ) - (endClipW - endClipZ));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipZThenNdcZ = clipWThenInvW;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
    if (clipYThenNdcY < negClipW) {
      clipOutcode = 4;
    }
    else {
      if (!(clipWThenInvW <= clipYThenNdcY)) goto testXBelowNegW;
      clipOutcode = 8;
    }
  }
  else {
    if (8 < clipPlane) {
      if (clipPlane == 0x10) {
        edgeT = (clipWThenInvW + clipXThenNdcX) / ((clipWThenInvW + clipXThenNdcX) - (endClipW + endClipX));
        clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipXThenNdcX = -clipWThenInvW;
        clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 5;
      }
      else {
        clipOutcode = 0;
        edgeT = (clipWThenInvW - clipXThenNdcX) / ((clipWThenInvW - clipXThenNdcX) - (endClipW - endClipX));
        clipXThenNdcX = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
        clipWThenInvW = clipXThenNdcX;
      }
      insideFrustum = clipOutcode == 0;
      clipYThenNdcY = edgeT * (endClipY - clipYThenNdcY) + clipYThenNdcY;
      clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
      goto interpolateVertexAttributes;
    }
    if (clipPlane == 4) {
      edgeT = (clipWThenInvW + clipYThenNdcY) / ((clipWThenInvW + clipYThenNdcY) - (endClipW + endClipY));
      clipWThenInvW = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipYThenNdcY = -clipWThenInvW;
      clipOutcode = (uint)(clipWThenInvW <= FLOAT_00108e50) << 3;
    }
    else {
      clipOutcode = 0;
      edgeT = (clipWThenInvW - clipYThenNdcY) / ((clipWThenInvW - clipYThenNdcY) - (endClipW - endClipY));
      clipYThenNdcY = edgeT * (endClipW - clipWThenInvW) + clipWThenInvW;
      clipWThenInvW = clipYThenNdcY;
    }
    insideFrustum = clipOutcode == 0;
    clipXThenNdcX = edgeT * (endClipX - clipXThenNdcX) + clipXThenNdcX;
    clipZThenNdcZ = edgeT * (endClipZ - clipZThenNdcZ) + clipZThenNdcZ;
    if (!insideFrustum) goto interpolateVertexAttributes;
    negClipW = -clipWThenInvW;
testXBelowNegW:
    if (clipXThenNdcX < negClipW) {
      clipOutcode = 0x10;
    }
    else {
      if (!(clipWThenInvW <= clipXThenNdcX)) goto interpolateVertexAttributes;
      clipOutcode = 0x20;
    }
  }
  insideFrustum = clipOutcode == 0;
interpolateVertexAttributes:
  startFlagByte7c = *(byte *)(startVertex + 0x1f);
  startFlagByte7e = *(byte *)((int)startVertex + 0x7e);
  outVertex[4] = clipXThenNdcX;
  outVertex[5] = clipYThenNdcY;
  outVertex[6] = clipZThenNdcZ;
  outVertex[7] = clipWThenInvW;
  outVertex[0x1f] = GH_U2F((unsigned int)(((uint)startFlagByte7c << 0x18 | (uint)startFlagByte7e << 8 | clipOutcode | 0x10000)));
  if (insideFrustum) {
    if (clipWThenInvW != FLOAT_00108e54) {
      clipWThenInvW = FLOAT_00108e54 / clipWThenInvW;
      clipXThenNdcX = clipXThenNdcX * clipWThenInvW;
      clipYThenNdcY = clipYThenNdcY * clipWThenInvW;
      clipZThenNdcZ = clipZThenNdcZ * clipWThenInvW;
    }
    *outVertex = *(float *)(glContext + 0x1b70) * clipXThenNdcX + *(float *)(glContext + 0x1b80);
    outVertex[1] = *(float *)(glContext + 0x1b74) * clipYThenNdcY + *(float *)(glContext + 0x1b84);
    windowScaleZ = *(float *)(glContext + 0x1b78);
    windowBiasZ = *(float *)(glContext + 0x1b88);
    outVertex[3] = clipWThenInvW;
    outVertex[2] = windowScaleZ * clipZThenNdcZ + windowBiasZ;
  }
  texUnit = 0;
  startWord13 = startVertex[0x13];
  endWord13 = *(float *)(endVertex + 0x4c);
  startWord0c = startVertex[0xc];
  endWord0c = *(float *)(endVertex + 0x30);
  startWord0f = startVertex[0xf];
  startWord0e = startVertex[0xe];
  startWord0d = startVertex[0xd];
  endWord0f = *(float *)(endVertex + 0x3c);
  outVertex[0x17] = edgeT * (*(float *)(endVertex + 0x5c) - startVertex[0x17]) + startVertex[0x17];
  outVertex[0x13] = edgeT * (endWord13 - startWord13) + startWord13;
  endWord0d = *(float *)(endVertex + 0x34);
  endWord0e = *(float *)(endVertex + 0x38);
  startWord14 = startVertex[0x14];
  endWord14 = *(float *)(endVertex + 0x50);
  outVertex[0xc] = edgeT * (endWord0c - startWord0c) + startWord0c;
  startWord15 = startVertex[0x15];
  endWord15 = *(float *)(endVertex + 0x54);
  startWord16 = startVertex[0x16];
  endWord16 = *(float *)(endVertex + 0x58);
  outVertex[0xd] = edgeT * (endWord0d - startWord0d) + startWord0d;
  outVertex[0xe] = edgeT * (endWord0e - startWord0e) + startWord0e;
  outVertex[0xf] = edgeT * (endWord0f - startWord0f) + startWord0f;
  outVertex[0x14] = edgeT * (endWord14 - startWord14) + startWord14;
  outVertex[0x15] = edgeT * (endWord15 - startWord15) + startWord15;
  outVertex[0x16] = edgeT * (endWord16 - startWord16) + startWord16;
  texEnableMask = *(uint *)(glContext + 0x5150);
  do {
    texMaskRemaining = texEnableMask >> (texUnit & 0x3f);
    if ((texMaskRemaining & 1) == 0) {
      if (texMaskRemaining == 0) {
        startWord11 = startVertex[0x11];
        startWord12 = startVertex[0x12];
        endWord11 = *(float *)(endVertex + 0x44);
        endWord12 = *(float *)(endVertex + 0x48);
        outVertex[0x10] = edgeT * (*(float *)(endVertex + 0x40) - startVertex[0x10]) + startVertex[0x10];
        outVertex[0x11] = edgeT * (endWord11 - startWord11) + startWord11;
        outVertex[0x12] = edgeT * (endWord12 - startWord12) + startWord12;
        if (startVertex != outVertex) {
          outVertex[0x1d] = startVertex[0x1d];
          outVertex[0x1e] = startVertex[0x1e];
        }
        startWord0b = startVertex[0xb];
        startWord09 = startVertex[9];
        startWord0a = startVertex[10];
        endWord0b = *(float *)(endVertex + 0x2c);
        endWord09 = *(float *)(endVertex + 0x24);
        endWord0a = *(float *)(endVertex + 0x28);
        outVertex[8] = edgeT * (*(float *)(endVertex + 0x20) - startVertex[8]) + startVertex[8];
        outVertex[0xb] = edgeT * (endWord0b - startWord0b) + startWord0b;
        outVertex[9] = edgeT * (endWord09 - startWord09) + startWord09;
        outVertex[10] = edgeT * (endWord0a - startWord0a) + startWord0a;
        return clipOutcode;
      }
    }
    else {
      endVertexAtUnit = texUnit * 0x10 + endVertex;
      startTexCoordQ = startVertex[texUnit * 4 + 0x23];
      startTexCoordT = startVertex[texUnit * 4 + 0x21];
      startTexCoordR = startVertex[texUnit * 4 + 0x22];
      endTexCoordQ = *(float *)(endVertexAtUnit + 0x8c);
      endTexCoordT = *(float *)(endVertexAtUnit + 0x84);
      endTexCoordR = *(float *)(endVertexAtUnit + 0x88);
      outVertex[texUnit * 4 + 0x20] =
           edgeT * (*(float *)(endVertexAtUnit + 0x80) - startVertex[texUnit * 4 + 0x20]) +
           startVertex[texUnit * 4 + 0x20];
      outVertex[texUnit * 4 + 0x21] = edgeT * (endTexCoordT - startTexCoordT) + startTexCoordT;
      outVertex[texUnit * 4 + 0x22] = edgeT * (endTexCoordR - startTexCoordR) + startTexCoordR;
      outVertex[texUnit * 4 + 0x23] = edgeT * (endTexCoordQ - startTexCoordQ) + startTexCoordQ;
    }
    texUnit = texUnit + 1;
  } while( true );
}

/* _gleSelectArrayInterpFunc @ 0xc1dc8 (544 bytes) */
int _gleSelectArrayInterpFunc(glContext, clipSpaceFlag)
  int glContext;
  int clipSpaceFlag;
{
  undefined *allSmoothWFunc;
  undefined *allFlatWFunc;
  undefined *allSmoothFunc;
  undefined *allFlatFunc;
  undefined **interpFuncTable;
  uint renderModeIndexThenTexEnableBits;
  uint indexAfterShadeModel;
  uint interpFuncIndex;
  
  renderModeIndexThenTexEnableBits = 0;
  if ((*(int *)(glContext + 0x4e1c) != 0x1c00) ||
     ((*(uint *)(*(int *)(glContext + 0x468c) + 0x94) & 4) != 0)) {
    renderModeIndexThenTexEnableBits = 0x18;
  }
  indexAfterShadeModel = renderModeIndexThenTexEnableBits;
  if ((((*(int *)(glContext + 0x34f4) == 0x1d01) &&
       (indexAfterShadeModel = renderModeIndexThenTexEnableBits + 0xc, *(char *)(glContext + 0x30aa) != '\0')) &&
      (*(char *)(glContext + 0x4664) == '\0')) && (*(int *)(glContext + 0x5434) == 0)) {
    indexAfterShadeModel = renderModeIndexThenTexEnableBits + 0xd;
  }
  renderModeIndexThenTexEnableBits = _gleTexEnableBits(glContext);
  *(uint *)(glContext + 0x5150) = renderModeIndexThenTexEnableBits;
  if (((renderModeIndexThenTexEnableBits != 0) || (interpFuncIndex = indexAfterShadeModel, *(int *)(glContext + 0x4e1c) == 0x1c01)) &&
     ((interpFuncIndex = indexAfterShadeModel + 4, (renderModeIndexThenTexEnableBits & 0xfffffffe) != 0 && (*(int *)(glContext + 0x4e1c) == 0x1c00)))) {
    interpFuncIndex = indexAfterShadeModel + 8;
  }
  if ((*(char *)(glContext + 0x316a) != '\0') && (*(int *)(glContext + 0x4e1c) == 0x1c00)) {
    interpFuncIndex = interpFuncIndex + 2;
  }
  if ((*(short *)(0x3170 + glContext + 4) == 0x1102) ||
     ((*(char *)(glContext + 0x4fea) != '\0' &&
      (((*(char *)(glContext + 0x30aa) == '\0' || (*(char *)(glContext + 0x4664) != '\0')) ||
       (*(int *)(glContext + 0x5434) != 0)))))) {
    interpFuncIndex = interpFuncIndex / 0xc;
    allSmoothWFunc = PTR__gleInterpolClipAllSmoothw_00110678;
    allFlatWFunc = PTR__gleInterpolClipAllFlatw_0011067c;
    allSmoothFunc = PTR__gleInterpolClipAllSmooth_00110680;
    allFlatFunc = PTR__gleInterpolClipAllFlat_00110684;
    if (clipSpaceFlag == 0) {
      allSmoothWFunc = PTR__gleInterpolEyeAllSmoothw_00110688;
      allFlatWFunc = PTR__gleInterpolEyeAllFlatw_0011068c;
      allSmoothFunc = PTR__gleInterpolEyeAllSmooth_00110690;
      allFlatFunc = PTR__gleInterpolEyeAllFlat_00110694;
    }
    if (interpFuncIndex == 1) {
      return allSmoothFunc;
    }
    if (interpFuncIndex < 2) {
      if (interpFuncIndex == 0) {
        return allFlatFunc;
      }
    }
    else {
      if (interpFuncIndex == 2) {
        return allFlatWFunc;
      }
      if (interpFuncIndex == 3) {
        return allSmoothWFunc;
      }
    }
  }
  if (clipSpaceFlag == 0) {
    interpFuncTable = &_eye_interp_funcs;
  }
  else {
    interpFuncTable = &_clip_interp_funcs;
  }
  return interpFuncTable[interpFuncIndex];
}

/* _gleSetEyeInterpFunc @ 0xc1fe8 (104 bytes) */
void _gleSetEyeInterpFunc(int glContext,undefined4 forwardedArg2,undefined4 forwardedArg3,undefined4 forwardedArg4,undefined4 forwardedArg5,undefined4 forwardedArg6,undefined4 forwardedArg7,undefined4 forwardedArg8,double forwardedFloatArg1)
{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE =
       (code *)_gleBuildInterpolateFunc(glContext,0,forwardedArg3,forwardedArg4,forwardedArg5,forwardedArg6,forwardedArg7,forwardedArg8);
  *(code **)(glContext + 0x49c8) = UNRECOVERED_JUMPTABLE;
                    
                    
  (*((int (*)(int,int,int,int,double))UNRECOVERED_JUMPTABLE))(glContext, forwardedArg2, forwardedArg3, forwardedArg4, forwardedFloatArg1);
  return;
}

/* _gleShrinkFuncCache @ 0xc2054 (68 bytes) */
void _gleShrinkFuncCache(funcCache, deleteCount)
  int funcCache;
  int deleteCount;
{
  if (0 < deleteCount) {
    do {
      ((void (*)())_gleDeleteFuncCacheElem)(*(undefined4 *)(funcCache + 4));
      deleteCount = deleteCount + -1;
    } while (deleteCount != 0);
  }
  return;
}

/* _gleDeleteFuncCacheElem @ 0xc2098 (24 bytes) */
void _gleDeleteFuncCacheElem(glContext)
  int *glContext;
{
  int *previousElem;
  
  previousElem = (int *)glContext[1];
  *previousElem = *glContext;
  *(int **)(*glContext + 4) = previousElem;
  _gleDCBFree(glContext);
  return;
}

/* _gleRTCAddAChunk_c20b0 @ 0xc20b0 (48 bytes) */
int _gleRTCAddAChunk_c20b0(srcCursor, dstCursor)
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

/* _gleBuildInterpFunc @ 0xc20e0 (876 bytes) */
int _gleBuildInterpFunc(glContext, interpFeatureBits)
  int glContext;
  uint interpFeatureBits;
{
  bool noByteSwap;
  uint vertexArrayFlags;
  int cacheElem;
  undefined *pushInstructionsFunc;
  undefined *codeChunk;
  int emitCursorThenFunctionWordCount;
  int chunkWordCount;
  char flushDataMode;
  
  vertexArrayFlags = *(uint *)(glContext + 0x498c);
  flushDataMode = (*(uint *)(*(int *)(glContext + 0x468c) + 0x94) & 3) == 1;
  if (0x20 < *(ushort *)(glContext + 0x4990)) {
    flushDataMode = flushDataMode << 1;
  }
  cacheElem = _gleCreateFuncCacheElem(*(undefined4 *)(glContext + 0x49b8),0x130);
  if (cacheElem == 0) {
    return PTR__gleRTCNoop_00112058;
  }
  *(uint *)(cacheElem + 8) = interpFeatureBits;
  if (*(short *)(glContext + 0x49c2) == *(short *)(glContext + 0x49c0)) {
    ((void (*)())_gleDeleteFuncCacheElem)(*(undefined4 *)(cacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x49c2) = *(short *)(glContext + 0x49c2) + 1;
  }
  noByteSwap = (vertexArrayFlags >> 0xf & 1) == 0;
  if (noByteSwap) {
    codeChunk = &_gleVAPrologRTC_10b2d0;
  }
  else {
    codeChunk = &_gleVASwapPrologRTC;
  }
  emitCursorThenFunctionWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,cacheElem + 0x20);
  emitCursorThenFunctionWordCount = cacheElem + 0x20 + emitCursorThenFunctionWordCount * 4;
  if ((interpFeatureBits & 0x10) == 0) {
    if ((interpFeatureBits & 8) == 0) {
      if ((interpFeatureBits & 4) == 0) {
        codeChunk = &_gleVASetOffsetsGr;
      }
      else {
        codeChunk = &_gleVASetOffsetsFogGr;
      }
    }
    else if ((interpFeatureBits & 4) == 0) {
      codeChunk = &_gleVASetOffsetsTex;
    }
    else {
      codeChunk = &_gleVASetOffsetsFogTex;
    }
  }
  else if ((interpFeatureBits & 4) == 0) {
    codeChunk = &_gleVASetOffsetsTex2;
  }
  else {
    codeChunk = &_gleVASetOffsetsFogTex2;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
  emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
  if (noByteSwap) {
    codeChunk = &_gleVALoadVertices;
  }
  else {
    codeChunk = &_gleVASwapLoadVertices;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
  emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
  if ((*(uint *)PTR__gle_processor_0011204c & 0x10) == 0) {
    codeChunk = &_gleVAInterpVertex;
  }
  else {
    codeChunk = &_gleVAInterpVertexAV;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
  emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
  if (noByteSwap) {
    codeChunk = &_gleVAStoreVertex;
  }
  else {
    codeChunk = &_gleVASwapStoreVertex;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
  emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
  if ((interpFeatureBits & 2) != 0) {
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(&_gleVAInterpColor,emitCursorThenFunctionWordCount);
    emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
  }
  if ((interpFeatureBits & 4) == 0) {
    codeChunk = &_gleVANoFog;
  }
  else if (noByteSwap) {
    codeChunk = &_gleVAInterpFog;
  }
  else {
    codeChunk = &_gleVASwapInterpFog;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
  emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
  if ((interpFeatureBits & 8) != 0) {
    if (noByteSwap) {
      codeChunk = &_gleVAInterpTexCoord0;
    }
    else {
      codeChunk = &_gleVASwapInterpTexCoord0;
    }
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
    emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
  }
  if ((interpFeatureBits & 0x10) != 0) {
    if (noByteSwap) {
      codeChunk = &_gleVAInterpTexCoord1;
    }
    else {
      codeChunk = &_gleVASwapInterpTexCoord1;
    }
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
    emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
  }
  if (flushDataMode == '\x01') {
    codeChunk = &_gleVASingleFlushDataRTC_10b2f0;
  }
  else {
    if (flushDataMode != '\x02') goto emitEpilogChunk;
    codeChunk = &_gleVADoubleFlushDataRTC_10b318;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
  emitCursorThenFunctionWordCount = emitCursorThenFunctionWordCount + chunkWordCount * 4;
emitEpilogChunk:
  if (noByteSwap) {
    codeChunk = &_gleVAEpilogRTC_10b348;
  }
  else {
    codeChunk = &_gleVASwapEpilogRTC;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c20b0)(codeChunk,emitCursorThenFunctionWordCount);
  emitCursorThenFunctionWordCount = ((emitCursorThenFunctionWordCount + chunkWordCount * 4) - cacheElem) + -0x20 >> 2;
  if (emitCursorThenFunctionWordCount < 0x131) {
    cacheElem = _gleShrinkFuncCacheElem(cacheElem,emitCursorThenFunctionWordCount);
    pushInstructionsFunc = PTR__glePushInstructions_00112054;
    *(int *)(glContext + 0x49b8) = cacheElem;
    (**(code **)pushInstructionsFunc)(emitCursorThenFunctionWordCount,(undefined *)(cacheElem + 0x20));
    return (undefined *)(cacheElem + 0x20);
  }
                    
  _exit(1);
}

/* _gleRTCBuildABranch_c244c @ 0xc244c (12 bytes) */
int _gleRTCBuildABranch_c244c(branchInstruction, branchWordOffset)
  uint branchInstruction;
  uint branchWordOffset;
{
  return (branchWordOffset & 0x3fff) << 2 | branchInstruction & 0xffff0003;
}

/* _gleRTCAddAChunk_c2458 @ 0xc2458 (48 bytes) */
int _gleRTCAddAChunk_c2458(srcCursor, dstCursor)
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

/* _gleBuildCompileFuncTCLNO @ 0xc2488 (1528 bytes) */
int _gleBuildCompileFuncTCLNO(glContext, compileKey)
  int glContext;
  uint compileKey;
{
  bool singleFlush;
  bool usesCopyFuncs;
  uint flushUnitCount;
  bool noWComponent;
  bool noByteSwap;
  int negatedWFieldBits;
  int chunkWordCount2;
  int cacheElem;
  int chunkWordCountThenCodeCursor;
  int chunkWordCount3;
  int chunkWordCountThenCodeCursor2;
  int chunkWordCount;
  undefined *pushInstructionsFunc;
  undefined *codeChunk;
  undefined4 loopBranchWord;
  uint byteSwapFlag;
  uint tex1FieldBits;
  uint tex0FieldBits;
  uint colorFieldBits;
  undefined4 *loopEndSlot;
  
  usesCopyFuncs = false;
  negatedWFieldBits = -(compileKey >> 0x12 & 0x21);
  byteSwapFlag = *(uint *)(glContext + 0x498c) >> 0xf & 1;
  flushUnitCount = (uint)((*(uint *)(*(int *)(glContext + 0x468c) + 0x94) & 3) == 1) *
          ((int)(*(ushort *)(glContext + 0x4990) + 0x1f) >> 5) & 0xff;
  cacheElem = _gleCreateFuncCacheElem(*(undefined4 *)(glContext + 0x49b4),0x180);
  if (cacheElem == 0) {
    return PTR__gleRTCNoop_00112058;
  }
  *(uint *)(cacheElem + 8) = compileKey;
  if (*(short *)(glContext + 0x49be) == *(short *)(glContext + 0x49bc)) {
    ((void (*)())_gleDeleteFuncCacheElem)(*(undefined4 *)(cacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x49be) = *(short *)(glContext + 0x49be) + 1;
  }
  singleFlush = flushUnitCount == 1;
  chunkWordCountThenCodeCursor = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAPrologNoTransRTC,cacheElem + 0x20);
  chunkWordCountThenCodeCursor = cacheElem + 0x20 + chunkWordCountThenCodeCursor * 4;
  if (singleFlush) {
    codeChunk = &_gleVASingleFlushSetupRTC;
appendFlushSetupChunk:
    chunkWordCount3 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount3 * 4;
  }
  else if (flushUnitCount == 2) {
    codeChunk = &_gleVADoubleFlushSetupRTC;
    goto appendFlushSetupChunk;
  }
  if ((compileKey >> 0x10 & 0x21) == 0x21) {
    chunkWordCountThenCodeCursor2 = ((int (*)())_gleRTCAddAChunk_c2458)((&_vertex_load_array)[compileKey >> 0xc & 0xf],chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor + chunkWordCountThenCodeCursor2 * 4;
    if (negatedWFieldBits < 0) {
      chunkWordCount = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAStoreVertXYZWRTC,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount * 4;
      if (byteSwapFlag != 0) {
        codeChunk = &_gleVASwapStoreVertXYZWRTC;
        goto appendStoreVertexChunk;
      }
    }
    else {
      chunkWordCount = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAStoreVertXYZRTC,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount * 4;
      if (byteSwapFlag != 0) {
        codeChunk = &_gleVASwapStoreVertXYZRTC;
        goto appendStoreVertexChunk;
      }
    }
  }
  else {
    usesCopyFuncs = true;
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor;
    if (negatedWFieldBits < 0) {
      if (byteSwapFlag == 0) {
        codeChunk = &_gleVACopyVertXYZWRTC;
      }
      else {
        codeChunk = &_gleVASwapCopyVertXYZWRTC;
      }
    }
    else if (byteSwapFlag == 0) {
      codeChunk = &_gleVACopyVertXYZRTC;
    }
    else {
      codeChunk = &_gleVASwapCopyVertXYZRTC;
    }
appendStoreVertexChunk:
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount * 4;
  }
  noByteSwap = byteSwapFlag == 0;
  noWComponent = -1 < negatedWFieldBits;
  colorFieldBits = compileKey >> 0x11 & 0x21;
  if (colorFieldBits == 0x20) {
    usesCopyFuncs = true;
    if (noWComponent) {
      codeChunk = &_gleVAColorFuncCopy12;
    }
    else {
      codeChunk = &_gleVAColorFuncCopy16;
    }
appendColorLoadChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (colorFieldBits < 0x21) {
    if (colorFieldBits == 1) {
      codeChunk = &_gleVAColorFuncCurrent;
appendColorFuncChunk:
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (noWComponent) {
        if (noByteSwap) {
          codeChunk = &_gleVAStoreColor12;
        }
        else {
          codeChunk = &_gleVASwapColor12;
        }
      }
      else if (noByteSwap) {
        codeChunk = &_gleVAStoreColor16;
      }
      else {
        codeChunk = &_gleVASwapColor16;
      }
      goto appendColorLoadChunk;
    }
  }
  else if (colorFieldBits == 0x21) {
    codeChunk = *(undefined **)((int)&_color_func_array + (compileKey >> 6 & 0x3c));
    goto appendColorFuncChunk;
  }
  tex0FieldBits = compileKey >> 0x13 & 0x21;
  if (tex0FieldBits == 0x20) {
    usesCopyFuncs = true;
    if (noWComponent) {
      codeChunk = &_gleVATex0FuncCopyST16;
    }
    else {
      codeChunk = &_gleVATex0FuncCopySTQ20;
    }
    goto appendTex0StoreChunk;
  }
  if (tex0FieldBits < 0x21) {
    if (tex0FieldBits == 1) {
      codeChunk = &_gleVATex0LoadCurrent;
appendTex0FuncChunk:
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (noWComponent) {
        chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAStoreTex0ST16,chunkWordCountThenCodeCursor2);
        chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
        if (!noByteSwap) {
          codeChunk = &_gleVASwapTex0ST16;
          goto appendTex0StoreChunk;
        }
      }
      else {
        chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAStoreTex0STQ20,chunkWordCountThenCodeCursor2);
        chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
        if (!noByteSwap) {
          codeChunk = &_gleVASwapTex0STQ20;
appendTex0StoreChunk:
          chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
          chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
        }
      }
    }
  }
  else if (tex0FieldBits == 0x21) {
    codeChunk = *(undefined **)((int)&_tex0_func_array + (compileKey >> 2 & 0x3c));
    goto appendTex0FuncChunk;
  }
  tex1FieldBits = compileKey >> 0x14 & 0x21;
  if (tex1FieldBits == 0x20) {
    usesCopyFuncs = true;
    if (noWComponent) {
      codeChunk = &_gleVATex1FuncCopyST24;
    }
    else {
      codeChunk = &_gleVATex1FuncCopySTQ32;
    }
appendTex1StoreChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (tex1FieldBits < 0x21) {
    if (tex1FieldBits == 1) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVATex1LoadCurrent,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (!noWComponent) goto appendStoreTex1STQ;
appendStoreTex1ST:
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAStoreTex1ST24,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (!noByteSwap) {
        codeChunk = &_gleVASwapTex1ST24;
        goto appendTex1StoreChunk;
      }
    }
  }
  else if (tex1FieldBits == 0x21) {
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)((&_tex1_func_array)[compileKey & 0xf],chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (noWComponent) goto appendStoreTex1ST;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(*(undefined4 *)((int)&_tex1_tcl_array + (compileKey & 0xc)),chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
appendStoreTex1STQ:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAStoreTex1STQ32,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (!noByteSwap) {
      codeChunk = &_gleVASwapTex1STQ32;
      goto appendTex1StoreChunk;
    }
  }
  if (singleFlush) {
    codeChunk = &_gleVASingleFlushDataRTC_10c068;
appendFlushDataChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (flushUnitCount == 2) {
    codeChunk = &_gleVADoubleFlushDataRTC_10c070;
    goto appendFlushDataChunk;
  }
  if (usesCopyFuncs) {
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAIncOldDataRTC,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAEndLoopRTC,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  loopEndSlot = (undefined4 *)(chunkWordCountThenCodeCursor2 + -4);
  if (singleFlush) {
    codeChunk = &_gleVASingleFlushDataRTC_10c068;
  }
  else {
    if (flushUnitCount != 2) goto appendEpilogNoTrans;
    codeChunk = &_gleVADoubleCompleteDataRTC;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVACompleteFlushDataRTC_10c098,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
appendEpilogNoTrans:
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAEpilogNoTransRTC,chunkWordCountThenCodeCursor2);
  loopBranchWord = ((int (*)())_gleRTCBuildABranch_c244c)(*loopEndSlot,chunkWordCountThenCodeCursor - (int)loopEndSlot >> 2);
  *loopEndSlot = loopBranchWord;
  chunkWordCount2 = ((chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4) - cacheElem) + -0x20 >> 2;
  if (chunkWordCount2 < 0x181) {
    cacheElem = _gleShrinkFuncCacheElem(cacheElem,chunkWordCount2);
    pushInstructionsFunc = PTR__glePushInstructions_00112054;
    *(int *)(glContext + 0x49b4) = cacheElem;
    (**(code **)pushInstructionsFunc)(chunkWordCount2,(undefined *)(cacheElem + 0x20));
    return (undefined *)(cacheElem + 0x20);
  }
                    
  _exit(1);
}

/* _gleBuildCompileFuncNO @ 0xc2a80 (1512 bytes) */
int _gleBuildCompileFuncNO(glContext, funcKey)
  int glContext;
  uint funcKey;
{
  bool singleFlushSetup;
  uint vertexFieldBits;
  bool usesCopyFuncs;
  bool noByteSwap;
  int funcCacheElem;
  undefined *pushInstructionsFunc;
  undefined *codeChunk;
  int chunkWordCountThenCodeCursor;
  int emittedWordCount;
  int chunkWordCount;
  int chunkWordCountThenCodeCursor2;
  int chunkWordCount2;
  undefined4 loopBranchInstruction;
  char flushSetupKind;
  uint byteSwapFlag;
  uint tex1FieldBits;
  uint tex0FuncIndex;
  uint tex0FieldBits;
  uint colorFieldBits;
  undefined4 *loopBranchWord;
  
  usesCopyFuncs = false;
  byteSwapFlag = *(uint *)(glContext + 0x498c) >> 0xf & 1;
  flushSetupKind = (*(uint *)(*(int *)(glContext + 0x468c) + 0x94) & 3) == 1;
  if (0x20 < *(ushort *)(glContext + 0x4990)) {
    flushSetupKind = flushSetupKind << 1;
  }
  funcCacheElem = _gleCreateFuncCacheElem(*(undefined4 *)(glContext + 0x49b4),0x180);
  if (funcCacheElem == 0) {
    return PTR__gleRTCNoop_00112058;
  }
  *(uint *)(funcCacheElem + 8) = funcKey;
  if (*(short *)(glContext + 0x49be) == *(short *)(glContext + 0x49bc)) {
    ((void (*)())_gleDeleteFuncCacheElem)(*(undefined4 *)(funcCacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x49be) = *(short *)(glContext + 0x49be) + 1;
  }
  vertexFieldBits = funcKey >> 0x10;
  if ((vertexFieldBits & 0x21) == 0x21) {
    codeChunk = &_gleVAPrologRTC_10bb18;
  }
  else {
    codeChunk = &_gleVAPrologNoTransRTC;
  }
  singleFlushSetup = flushSetupKind == '\x01';
  chunkWordCountThenCodeCursor = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,funcCacheElem + 0x20);
  chunkWordCountThenCodeCursor = funcCacheElem + 0x20 + chunkWordCountThenCodeCursor * 4;
  if (singleFlushSetup) {
    codeChunk = &_gleVASingleFlushSetupRTC;
appendFlushSetupChunk:
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount * 4;
  }
  else if (flushSetupKind == '\x02') {
    codeChunk = &_gleVADoubleFlushSetupRTC;
    goto appendFlushSetupChunk;
  }
  if ((vertexFieldBits & 0x21) == 0x21) {
    chunkWordCountThenCodeCursor2 = ((int (*)())_gleRTCAddAChunk_c2458)(*(undefined4 *)((int)&_vertex_func_array + (funcKey >> 10 & 0x3c)),chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor + chunkWordCountThenCodeCursor2 * 4;
    if ((funcKey & 0x10000000) == 0) {
      codeChunk = &_gleVALoadClipVertRTC;
    }
    else {
      codeChunk = &_gleVALoadVertRTC;
    }
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (byteSwapFlag != 0) {
      codeChunk = &_gleVASwapStoreVertXYZWRTC;
      goto appendStoreVertexChunk;
    }
  }
  else {
    usesCopyFuncs = true;
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor;
    if (byteSwapFlag == 0) {
      codeChunk = &_gleVACopyVertXYZWRTC;
    }
    else {
      codeChunk = &_gleVASwapCopyVertXYZWRTC;
    }
appendStoreVertexChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  noByteSwap = byteSwapFlag == 0;
  colorFieldBits = funcKey >> 0x11 & 0x21;
  if (colorFieldBits == 0x20) {
    codeChunk = &_gleVAColorFuncCopy16;
    usesCopyFuncs = true;
appendColorChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (colorFieldBits < 0x21) {
    if (colorFieldBits == 1) {
      codeChunk = &_gleVAColorFuncCurrent;
appendColorFuncChunk:
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (noByteSwap) {
        codeChunk = &_gleVAStoreColor16;
      }
      else {
        codeChunk = &_gleVASwapColor16;
      }
      goto appendColorChunk;
    }
  }
  else if (colorFieldBits == 0x21) {
    codeChunk = *(undefined **)((int)&_color_func_array + (funcKey >> 6 & 0x3c));
    goto appendColorFuncChunk;
  }
  tex0FieldBits = funcKey >> 0x13 & 0x21;
  if (tex0FieldBits == 0x20) {
    codeChunk = &_gleVATex0FuncCopyST;
    usesCopyFuncs = true;
appendTex0Chunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (tex0FieldBits < 0x21) {
    if (tex0FieldBits == 1) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVATex0LoadCurrent,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVATexWDivideSTQ,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAStoreTex0STQ,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (!noByteSwap) {
        chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVASwapTex0ST,chunkWordCountThenCodeCursor2);
        chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
selectTex0SwapQ:
        codeChunk = &_gleVASwapTex0Q;
        goto appendTex0Chunk;
      }
    }
  }
  else if (tex0FieldBits == 0x21) {
    tex0FuncIndex = funcKey >> 4 & 0xf;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)((&_tex0_func_array)[tex0FuncIndex],chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(*(undefined4 *)((int)&_tex0_divide_array + (funcKey >> 4 & 0xc)),chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (tex0FuncIndex < 0xc) {
      codeChunk = &_gleVAStoreTex0ST;
    }
    else {
      codeChunk = &_gleVAStoreTex0STQ;
    }
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (!noByteSwap) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVASwapTex0ST,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (tex0FuncIndex >= 0xc) goto selectTex0SwapQ;
    }
  }
  tex1FieldBits = funcKey >> 0x14 & 0x21;
  if (tex1FieldBits == 0x20) {
    codeChunk = &_gleVATex1FuncCopySTQ;
    usesCopyFuncs = true;
appendTex1Chunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (tex1FieldBits < 0x21) {
    if (tex1FieldBits == 1) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVATex1LoadCurrent,chunkWordCountThenCodeCursor2);
      codeChunk = &_gleVATexWDivideSTQ;
appendTexWDivideChunk:
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAStoreTex1STQ,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (!noByteSwap) {
        codeChunk = &_gleVASwapTex1STQ;
        goto appendTex1Chunk;
      }
    }
  }
  else if (tex1FieldBits == 0x21) {
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)((&_tex1_func_array)[funcKey & 0xf],chunkWordCountThenCodeCursor2);
    codeChunk = *(undefined **)((int)&_tex1_divide_array + (funcKey & 0xc));
    goto appendTexWDivideChunk;
  }
  if (singleFlushSetup) {
    codeChunk = &_gleVASingleFlushDataRTC_10c068;
appendFlushDataChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (flushSetupKind == '\x02') {
    codeChunk = &_gleVADoubleFlushDataRTC_10c070;
    goto appendFlushDataChunk;
  }
  if (usesCopyFuncs) {
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAIncOldDataRTC,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVAEndLoopRTC,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  loopBranchWord = (undefined4 *)(chunkWordCountThenCodeCursor2 + -4);
  if (singleFlushSetup) {
    codeChunk = &_gleVASingleFlushDataRTC_10c068;
  }
  else {
    if (flushSetupKind != '\x02') goto selectEpilogChunk;
    codeChunk = &_gleVADoubleCompleteDataRTC;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(&_gleVACompleteFlushDataRTC_10c098,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
selectEpilogChunk:
  if ((vertexFieldBits & 0x21) == 0x21) {
    codeChunk = &_gleVAEpilogRTC_10bd34;
  }
  else {
    codeChunk = &_gleVAEpilogNoTransRTC;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c2458)(codeChunk,chunkWordCountThenCodeCursor2);
  loopBranchInstruction = ((int (*)())_gleRTCBuildABranch_c244c)(*loopBranchWord,chunkWordCountThenCodeCursor - (int)loopBranchWord >> 2);
  *loopBranchWord = loopBranchInstruction;
  emittedWordCount = ((chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4) - funcCacheElem) + -0x20 >> 2;
  if (emittedWordCount < 0x181) {
    funcCacheElem = _gleShrinkFuncCacheElem(funcCacheElem,emittedWordCount);
    pushInstructionsFunc = PTR__glePushInstructions_00112054;
    *(int *)(glContext + 0x49b4) = funcCacheElem;
    (**(code **)pushInstructionsFunc)(emittedWordCount,(undefined *)(funcCacheElem + 0x20));
    return (undefined *)(funcCacheElem + 0x20);
  }
                    
  _exit(1);
}

/* _gleRTCBuildABranch_c3068 @ 0xc3068 (12 bytes) */
int _gleRTCBuildABranch_c3068(branchInstruction, branchWordOffset)
  uint branchInstruction;
  uint branchWordOffset;
{
  return (branchWordOffset & 0x3fff) << 2 | branchInstruction & 0xffff0003;
}

/* _gleRTCAddAChunk_c3074 @ 0xc3074 (48 bytes) */
int _gleRTCAddAChunk_c3074(srcCursor, dstCursor)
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

/* _gleBuildCompileFuncTCLAV @ 0xc30a4 (1992 bytes) */
int _gleBuildCompileFuncTCLAV(glContext, compileFuncKey)
  int glContext;
  uint compileFuncKey;
{
  bool positionIsXYZ;
  bool vertexDataNotSwapped;
  bool texCoordHasRQ;
  bool needsOldDataIncrement;
  uint cacheLinesToFlush;
  undefined **colorStoreFuncTable;
  int vertexRecordBytes;
  int funcCacheElem;
  undefined *colorStoreChunk;
  undefined *pushInstructionsFuncSlot;
  undefined *codeChunk;
  int chunkWordCountThenCodeCursor2;
  int emittedWordCount;
  int chunkWordCount;
  int chunkWordCountThenCodeCursor;
  int chunkWordCount2;
  undefined4 loopBackBranchInstruction;
  uint glStateFlags498c;
  uint tex1ArrayType;
  uint tex1SourceKind;
  uint tex0ArrayType;
  uint tex0SourceKind;
  uint colorFuncOffset;
  uint colorSourceKind;
  uint positionArrayType;
  uint rendererInfoFlags94;
  undefined4 *loopBackBranchWord;
  
  needsOldDataIncrement = false;
  rendererInfoFlags94 = *(uint *)(*(int *)(glContext + 0x468c) + 0x94);
  vertexRecordBytes = (uint)*(ushort *)(glContext + 0x4990) * 2;
  glStateFlags498c = *(uint *)(glContext + 0x498c);
  cacheLinesToFlush = vertexRecordBytes + 0x1fU >> 5;
  if ((*(uint *)PTR__gle_processor_0011204c & 0x40) != 0) {
    cacheLinesToFlush = vertexRecordBytes + 0x7fU >> 7;
  }
  cacheLinesToFlush = (uint)((rendererInfoFlags94 & 3) == 1) * (cacheLinesToFlush & 0xff);
  positionIsXYZ = -1 < (int)-(compileFuncKey >> 0x12 & 0x21);
  texCoordHasRQ = false;
  if ((!positionIsXYZ) && ((rendererInfoFlags94 & 8) != 0)) {
    texCoordHasRQ = true;
  }
  funcCacheElem = _gleCreateFuncCacheElem(*(undefined4 *)(glContext + 0x49b4),0x310);
  if (funcCacheElem == 0) {
    return PTR__gleRTCNoop_00112058;
  }
  *(uint *)(funcCacheElem + 8) = compileFuncKey;
  if (*(short *)(glContext + 0x49be) == *(short *)(glContext + 0x49bc)) {
    ((void (*)())_gleDeleteFuncCacheElem)(*(undefined4 *)(funcCacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x49be) = *(short *)(glContext + 0x49be) + 1;
  }
  if ((*(uint *)PTR__gle_processor_0011204c & 0x40) == 0) {
    codeChunk = &_gleVAPrologNoTransAVRTC;
  }
  else {
    codeChunk = &_gleVAPrologNoTransAVRTC_128;
  }
  vertexDataNotSwapped = (glStateFlags498c >> 0xf & 1) == 0;
  chunkWordCountThenCodeCursor2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,funcCacheElem + 0x20);
  chunkWordCountThenCodeCursor2 = funcCacheElem + 0x20 + chunkWordCountThenCodeCursor2 * 4;
  if (!vertexDataNotSwapped) {
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVALoadSwapVectAVRTC,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount * 4;
  }
  chunkWordCountThenCodeCursor = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAStartLoopAVRTC,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor2 + chunkWordCountThenCodeCursor * 4;
  if ((compileFuncKey >> 0x10 & 0x21) == 0x21) {
    positionArrayType = compileFuncKey >> 0xc & 0xf;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)((&_vertex_load_array_av)[positionArrayType],chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    if (positionIsXYZ) {
      if (positionArrayType < 4) {
        codeChunk = &_gleVAVertFillZAV;
        goto appendVertFillChunk;
      }
    }
    else {
      codeChunk = *(undefined **)((int)&_vertex_fill_array_av + (compileFuncKey >> 0xc & 0xc));
appendVertFillChunk:
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    }
    if ((*(uint *)PTR__gle_processor_0011204c & 0x40) == 0) {
      codeChunk = &_gleVAIncVertAVRTC;
    }
    else {
      codeChunk = &_gleVAIncVertAVRTC_128;
    }
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    if (!vertexDataNotSwapped) {
      codeChunk = &_gleVASwapVertAVRTC;
      goto appendSwapVertChunk;
    }
  }
  else {
    codeChunk = &_gleVALoadOldVertAVRTC;
    needsOldDataIncrement = true;
appendSwapVertChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  }
  if (positionIsXYZ) {
    codeChunk = &_gleVAStoreVertXYZAVRTC;
  }
  else {
    codeChunk = &_gleVAStoreVertXYZWAVRTC;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
  colorSourceKind = compileFuncKey >> 0x11 & 0x21;
  chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  if (colorSourceKind == 0x20) {
    needsOldDataIncrement = true;
    if (positionIsXYZ) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAColorLoadCopyInt12AV,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
      colorStoreChunk = &_gleVAStoreColorInt12AV;
    }
    else {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAColorLoadCopyInt16AV,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
      colorStoreChunk = &_gleVAStoreColorInt16AV;
    }
appendColorStoreChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(colorStoreChunk,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  }
  else if (colorSourceKind < 0x21) {
    if (colorSourceKind == 1) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAColorLoadCurrentAV,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
      if (vertexDataNotSwapped) {
        if (positionIsXYZ) {
          colorStoreChunk = &_gleVAStoreColor12AV;
        }
        else {
          colorStoreChunk = &_gleVAStoreColor16AV;
        }
      }
      else if (positionIsXYZ) {
        colorStoreChunk = &_gleVASwapStoreColor12AV;
      }
      else {
        colorStoreChunk = &_gleVASwapStoreColor16AV;
      }
      goto appendColorStoreChunk;
    }
  }
  else if (colorSourceKind == 0x21) {
    colorFuncOffset = compileFuncKey >> 6 & 0x3c;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(*(undefined4 *)((int)&_color_func_array_av + colorFuncOffset),chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    if (vertexDataNotSwapped) {
      if (positionIsXYZ) {
        colorStoreFuncTable = &_color_func_store_12av;
      }
      else {
        colorStoreFuncTable = &_color_func_store_16av;
      }
    }
    else if (positionIsXYZ) {
      colorStoreFuncTable = &_color_func_swap_store_12av;
    }
    else {
      colorStoreFuncTable = &_color_func_swap_store_16av;
    }
    colorStoreChunk = *(undefined **)(colorFuncOffset + (int)colorStoreFuncTable);
    goto appendColorStoreChunk;
  }
  tex0SourceKind = compileFuncKey >> 0x13 & 0x21;
  if (tex0SourceKind == 0x20) {
    needsOldDataIncrement = true;
    if (texCoordHasRQ) {
      codeChunk = &_gleVATex0FuncCopySTRQ20AV;
    }
    else if (positionIsXYZ) {
      codeChunk = &_gleVATex0FuncCopyST16AV;
    }
    else {
      codeChunk = &_gleVATex0FuncCopySTQ20AV;
    }
appendTex0StoreChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  }
  else if (tex0SourceKind < 0x21) {
    if (tex0SourceKind == 1) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVATex0LoadCurrentAV,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
      if (!vertexDataNotSwapped) {
        chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVASwapTexAV,chunkWordCountThenCodeCursor);
        chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
      }
      if (texCoordHasRQ) goto selectTex0STRQ20;
selectTex0StoreNoRQ:
      if (positionIsXYZ) {
        codeChunk = &_gleVAStoreTex0ST16AV;
      }
      else {
        codeChunk = &_gleVAStoreTex0STQ20AV;
      }
      goto appendTex0StoreChunk;
    }
  }
  else if (tex0SourceKind == 0x21) {
    tex0ArrayType = compileFuncKey >> 4 & 0xf;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)((&_tex0_func_array_av)[tex0ArrayType],chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    if (!texCoordHasRQ) {
      if (!positionIsXYZ) goto selectTex0QToOne;
    }
    else {
      if (tex0ArrayType < 8) {
        codeChunk = &_gleVATexSetRTo0AndQTo1AV;
      }
      else {
selectTex0QToOne:
        if (0xb < tex0ArrayType) goto appendTex0SwapIfNeeded;
        codeChunk = &_gleVATexSetQTo1AV;
      }
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    }
appendTex0SwapIfNeeded:
    if (!vertexDataNotSwapped) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVASwapTexAV,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    }
    if (!texCoordHasRQ) goto selectTex0StoreNoRQ;
selectTex0STRQ20:
    codeChunk = &_gleVAStoreTex0STRQ20AV;
    goto appendTex0StoreChunk;
  }
  tex1SourceKind = compileFuncKey >> 0x14 & 0x21;
  if (tex1SourceKind == 0x20) {
    needsOldDataIncrement = true;
    if (texCoordHasRQ) {
      codeChunk = &_gleVATex1FuncCopySTRQ36AV;
    }
    else if (positionIsXYZ) {
      codeChunk = &_gleVATex1FuncCopyST24AV;
    }
    else {
      codeChunk = &_gleVATex1FuncCopySTQ32AV;
    }
appendTex1StoreChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  }
  else if (tex1SourceKind < 0x21) {
    if (tex1SourceKind == 1) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVATex1FuncCurrentAV,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
      if (!vertexDataNotSwapped) {
        chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVASwapTexAV,chunkWordCountThenCodeCursor);
        chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
      }
      if (texCoordHasRQ) goto selectTex1STRQ36;
selectTex1StoreNoRQ:
      if (positionIsXYZ) {
        codeChunk = &_gleVAStoreTex1ST24AV;
      }
      else {
        codeChunk = &_gleVAStoreTex1STQ32AV;
      }
      goto appendTex1StoreChunk;
    }
  }
  else if (tex1SourceKind == 0x21) {
    tex1ArrayType = compileFuncKey & 0xf;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)((&_tex1_func_array_av)[tex1ArrayType],chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    if (!texCoordHasRQ) {
      if (!positionIsXYZ) goto selectTex1QToOne;
    }
    else {
      if (tex1ArrayType < 8) {
        codeChunk = &_gleVATexSetRTo0AndQTo1AV;
      }
      else {
selectTex1QToOne:
        if (0xb < tex1ArrayType) goto appendTex1SwapIfNeeded;
        codeChunk = &_gleVATexSetQTo1AV;
      }
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    }
appendTex1SwapIfNeeded:
    if (!vertexDataNotSwapped) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVASwapTexAV,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
    }
    if (!texCoordHasRQ) goto selectTex1StoreNoRQ;
selectTex1STRQ36:
    codeChunk = &_gleVAStoreTex1STRQ36AV;
    goto appendTex1StoreChunk;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAIncDataAVRTC,chunkWordCountThenCodeCursor);
  chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  if (cacheLinesToFlush == 2) {
    codeChunk = &_gleVADoubleFlushDataAVRTC;
  }
  else if (cacheLinesToFlush < 3) {
    if (cacheLinesToFlush != 1) goto appendIncOldDataIfNeeded;
    if ((*(uint *)PTR__gle_processor_0011204c & 0x40) == 0) {
      codeChunk = &_gleVASingleFlushDataAVRTC;
    }
    else {
      codeChunk = &_gleVASingleFlushDataAVRTC_128;
    }
  }
  else {
    if (cacheLinesToFlush != 3) goto appendIncOldDataIfNeeded;
    codeChunk = &_gleVATripleFlushDataAVRTC;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
  chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
appendIncOldDataIfNeeded:
  if (needsOldDataIncrement) {
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAIncOldDataAVRTC,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAEndLoopAVRTC,chunkWordCountThenCodeCursor);
  chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  loopBackBranchWord = (undefined4 *)(chunkWordCountThenCodeCursor + -4);
  if (cacheLinesToFlush - 1 < 3) {
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVACompleteFlushDataRTC_10d8a4,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount2 * 4;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAEpilogNoTransAVRTC,chunkWordCountThenCodeCursor);
  loopBackBranchInstruction = ((int (*)())_gleRTCBuildABranch_c3068)(*loopBackBranchWord,chunkWordCountThenCodeCursor2 - (int)loopBackBranchWord >> 2);
  *loopBackBranchWord = loopBackBranchInstruction;
  emittedWordCount = ((chunkWordCountThenCodeCursor + chunkWordCount2 * 4) - funcCacheElem) + -0x20 >> 2;
  if (emittedWordCount < 0x311) {
    funcCacheElem = _gleShrinkFuncCacheElem(funcCacheElem,emittedWordCount);
    pushInstructionsFuncSlot = PTR__glePushInstructions_00112054;
    *(int *)(glContext + 0x49b4) = funcCacheElem;
    (**(code **)pushInstructionsFuncSlot)(emittedWordCount,(undefined *)(funcCacheElem + 0x20));
    return (undefined *)(funcCacheElem + 0x20);
  }
                    
  _exit(1);
}

/* _gleBuildCompileFuncAV @ 0xc386c (2036 bytes) */
int _gleBuildCompileFuncAV(glContext, funcKey)
  int glContext;
  uint funcKey;
{
  bool noByteSwap;
  uint funcKeyBits16;
  uint funcKeyBits18;
  bool sawAttribState20;
  uint contextFlagsThenKeyFieldSelector;
  uint keyStateThenFogMode;
  int vertexSizeSelectorThenCodeWordCount;
  int chunkWordCount3;
  undefined **colorStoreTable;
  int funcCacheElem;
  undefined *storeChunkThenPushInstructionsFunc;
  undefined *codeChunk;
  int chunkWordCountThenCodeCursor;
  int chunkWordCount;
  int chunkWordCountThenCodeCursor2;
  int addedChunkWordCount;
  int chunkWordCount2;
  undefined4 loopBranchInstruction;
  undefined4 *loopBranchWord;
  
  sawAttribState20 = false;
  vertexSizeSelectorThenCodeWordCount = (uint)((*(uint *)(*(int *)(glContext + 0x468c) + 0x94) & 3) == 1) *
          ((uint)*(ushort *)(glContext + 0x4990) * 2 + 0x1f >> 5 & 0xff);
  contextFlagsThenKeyFieldSelector = *(uint *)(glContext + 0x498c);
  funcCacheElem = _gleCreateFuncCacheElem(*(undefined4 *)(glContext + 0x49b4),0x310);
  if (funcCacheElem == 0) {
    return PTR__gleRTCNoop_00112058;
  }
  *(uint *)(funcCacheElem + 8) = funcKey;
  if (*(short *)(glContext + 0x49be) == *(short *)(glContext + 0x49bc)) {
    ((void (*)())_gleDeleteFuncCacheElem)(*(undefined4 *)(funcCacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x49be) = *(short *)(glContext + 0x49be) + 1;
  }
  funcKeyBits16 = funcKey >> 0x10;
  if ((funcKeyBits16 & 0x21) == 0x21) {
    codeChunk = &_gleVAPrologAVRTC;
  }
  else {
    codeChunk = &_gleVAPrologNoTransAVRTC;
  }
  funcKeyBits18 = funcKey >> 0x12;
  chunkWordCountThenCodeCursor = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,funcCacheElem + 0x20);
  keyStateThenFogMode = funcKeyBits18 & 0x21;
  chunkWordCountThenCodeCursor = funcCacheElem + 0x20 + chunkWordCountThenCodeCursor * 4;
  if (((keyStateThenFogMode != 0x20) && (0x20 < keyStateThenFogMode)) && (keyStateThenFogMode == 0x21)) {
    keyStateThenFogMode = funcKey >> 0x18 & 0xc;
    if (keyStateThenFogMode == 8) {
      codeChunk = &_gleVAFogExpInitAVRTC;
appendFogInitChunk:
      chunkWordCount = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor);
      chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount * 4;
    }
    else if (keyStateThenFogMode < 9) {
      if (keyStateThenFogMode == 4) {
        codeChunk = &_gleVAFogLinearInitAVRTC;
        goto appendFogInitChunk;
      }
    }
    else if (keyStateThenFogMode == 0xc) {
      codeChunk = &_gleVAFogExp2InitAVRTC;
      goto appendFogInitChunk;
    }
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAFogAllInitAVRTC,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount * 4;
  }
  noByteSwap = (contextFlagsThenKeyFieldSelector >> 0xf & 1) == 0;
  if (!noByteSwap) {
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVALoadSwapVectAVRTC,chunkWordCountThenCodeCursor);
    chunkWordCountThenCodeCursor = chunkWordCountThenCodeCursor + chunkWordCount * 4;
  }
  chunkWordCountThenCodeCursor2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAStartLoopAVRTC,chunkWordCountThenCodeCursor);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor + chunkWordCountThenCodeCursor2 * 4;
  if (((funcKeyBits16 & 0x21) == 0x21) || ((funcKeyBits18 & 0x21) == 0x21)) {
    addedChunkWordCount = ((int (*)())_gleRTCAddAChunk_c3074)(*(undefined4 *)((int)&_vertex_load_array_av + (funcKey >> 10 & 0x3c)),chunkWordCountThenCodeCursor2
                       );
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + addedChunkWordCount * 4;
  }
  if ((funcKeyBits18 & 0x21) == 0x20) {
    codeChunk = &_gleVAFogFuncCopyAV;
appendFogCopyChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if ((funcKeyBits18 & 0x21) == 0x21) {
    addedChunkWordCount = ((int (*)())_gleRTCAddAChunk_c3074)(*(undefined4 *)((int)&_vertex_fill_array_av + (funcKey >> 0xc & 0xc)),chunkWordCountThenCodeCursor2
                       );
    contextFlagsThenKeyFieldSelector = funcKey >> 0x18 & 0xc;
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + addedChunkWordCount * 4;
    if (contextFlagsThenKeyFieldSelector == 8) {
      codeChunk = &_gleVAFogExpCalcAVRTC;
appendFogCalcChunk:
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    }
    else if (contextFlagsThenKeyFieldSelector < 9) {
      if (contextFlagsThenKeyFieldSelector == 4) {
        codeChunk = &_gleVAFogLinearCalcAVRTC;
        goto appendFogCalcChunk;
      }
    }
    else if (contextFlagsThenKeyFieldSelector == 0xc) {
      codeChunk = &_gleVAFogExp2CalcAVRTC;
      goto appendFogCalcChunk;
    }
    if (noByteSwap) {
      codeChunk = &_gleVAFogStoreAV;
    }
    else {
      codeChunk = &_gleVAFogSwapAV;
    }
    goto appendFogCopyChunk;
  }
  if ((funcKeyBits16 & 0x21) == 0x21) {
    addedChunkWordCount = ((int (*)())_gleRTCAddAChunk_c3074)(*(undefined4 *)((int)&_vertex_func_array_av + (funcKey >> 0xc & 0xc)),chunkWordCountThenCodeCursor2
                       );
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + addedChunkWordCount * 4;
    if ((funcKey & 0x10000000) == 0) {
      codeChunk = &_gleVALoadClipVertAVRTC;
    }
    else {
      codeChunk = &_gleVALoadVertAVRTC;
    }
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (!noByteSwap) {
      codeChunk = &_gleVASwapVertAVRTC;
      goto appendSwapVertChunk;
    }
  }
  else {
    sawAttribState20 = true;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVALoadOldVertAVRTC,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (noByteSwap) {
      codeChunk = &_gleVASplatOOWAVRTC;
    }
    else {
      codeChunk = &_gleVASplatSwapOOWAVRTC;
    }
appendSwapVertChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAStoreVertXYZWAVRTC,chunkWordCountThenCodeCursor2);
  contextFlagsThenKeyFieldSelector = funcKey >> 0x11 & 0x21;
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  if (contextFlagsThenKeyFieldSelector == 0x20) {
    sawAttribState20 = true;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAColorLoadCopyInt16AV,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    storeChunkThenPushInstructionsFunc = &_gleVAStoreColorInt16AV;
appendColorStoreChunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(storeChunkThenPushInstructionsFunc,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (contextFlagsThenKeyFieldSelector < 0x21) {
    if (contextFlagsThenKeyFieldSelector == 1) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAColorLoadCurrentAV,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (noByteSwap) {
        storeChunkThenPushInstructionsFunc = &_gleVAStoreColor16AV;
      }
      else {
        storeChunkThenPushInstructionsFunc = &_gleVASwapStoreColor16AV;
      }
      goto appendColorStoreChunk;
    }
  }
  else if (contextFlagsThenKeyFieldSelector == 0x21) {
    contextFlagsThenKeyFieldSelector = funcKey >> 6 & 0x3c;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(*(undefined4 *)((int)&_color_func_array_av + contextFlagsThenKeyFieldSelector),chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (noByteSwap) {
      colorStoreTable = &_color_func_store_16av;
    }
    else {
      colorStoreTable = &_color_func_swap_store_16av;
    }
    storeChunkThenPushInstructionsFunc = *(undefined **)(contextFlagsThenKeyFieldSelector + (int)colorStoreTable);
    goto appendColorStoreChunk;
  }
  contextFlagsThenKeyFieldSelector = funcKey >> 0x13 & 0x21;
  if (contextFlagsThenKeyFieldSelector == 0x20) {
    sawAttribState20 = true;
    if ((funcKeyBits18 & 0x21) == 0) {
      codeChunk = &_gleVATex0FuncCopyST20AV;
    }
    else {
      codeChunk = &_gleVATex0FuncCopyST24AV;
    }
appendTex0Chunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (contextFlagsThenKeyFieldSelector < 0x21) {
    if (contextFlagsThenKeyFieldSelector == 1) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVATex0LoadCurrentAV,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVATexWDivideAV,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (!noByteSwap) {
        chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVASwapTexAV,chunkWordCountThenCodeCursor2);
        chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      }
selectTex0QW20:
      if ((funcKeyBits18 & 0x21) == 0) {
        codeChunk = &_gleVAStoreTex0AndQW20AV;
      }
      else {
        codeChunk = &_gleVAStoreTex0AndQW24AV;
      }
      goto appendTex0Chunk;
    }
  }
  else if (contextFlagsThenKeyFieldSelector == 0x21) {
    contextFlagsThenKeyFieldSelector = funcKey >> 4 & 0xf;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)((&_tex0_func_array_av)[contextFlagsThenKeyFieldSelector],chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVATexWDivideAV,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if (!noByteSwap) {
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVASwapTexAV,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    }
    if (0xb < contextFlagsThenKeyFieldSelector) goto selectTex0QW20;
    if ((funcKeyBits18 & 0x21) == 0) {
      codeChunk = &_gleVAStoreTex0ST20AV;
    }
    else {
      codeChunk = &_gleVAStoreTex0ST24AV;
    }
    goto appendTex0Chunk;
  }
  contextFlagsThenKeyFieldSelector = funcKey >> 0x14 & 0x21;
  if (contextFlagsThenKeyFieldSelector == 0x20) {
    sawAttribState20 = true;
    if ((funcKeyBits18 & 0x21) == 0) {
      codeChunk = &_gleVATex1FuncCopySTQ28AV;
    }
    else {
      codeChunk = &_gleVATex1FuncCopySTQ32AV;
    }
appendTex1Chunk:
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  else if (contextFlagsThenKeyFieldSelector < 0x21) {
    if (contextFlagsThenKeyFieldSelector == 1) {
      codeChunk = &_gleVATex1FuncCurrentAV;
appendTex1FuncChunk:
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
appendTexWDivide:
      chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVATexWDivideAV,chunkWordCountThenCodeCursor2);
      chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      if (!noByteSwap) {
        chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVASwapTexAV,chunkWordCountThenCodeCursor2);
        chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
      }
      if ((funcKeyBits18 & 0x21) == 0) {
        codeChunk = &_gleVAStoreTex1STQ28AV;
      }
      else {
        codeChunk = &_gleVAStoreTex1STQ32AV;
      }
      goto appendTex1Chunk;
    }
  }
  else if (contextFlagsThenKeyFieldSelector == 0x21) {
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)((&_tex1_func_array_av)[funcKey & 0xf],chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
    if ((funcKey & 0xf) < 0xc) {
      codeChunk = &_gleVATexSetQTo1AV;
      goto appendTex1FuncChunk;
    }
    goto appendTexWDivide;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAIncDataAVRTC,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  if (vertexSizeSelectorThenCodeWordCount == 2) {
    codeChunk = &_gleVADoubleFlushDataAVRTC;
  }
  else {
    if (vertexSizeSelectorThenCodeWordCount != 3) goto appendIncOldDataIfNeeded;
    codeChunk = &_gleVATripleFlushDataAVRTC;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
appendIncOldDataIfNeeded:
  if (sawAttribState20) {
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAIncOldDataAVRTC,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  }
  chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVAEndLoopAVRTC,chunkWordCountThenCodeCursor2);
  chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount2 * 4;
  loopBranchWord = (undefined4 *)(chunkWordCountThenCodeCursor2 + -4);
  if (vertexSizeSelectorThenCodeWordCount - 2U < 2) {
    chunkWordCount3 = ((int (*)())_gleRTCAddAChunk_c3074)(&_gleVACompleteFlushDataRTC_10d8a4,chunkWordCountThenCodeCursor2);
    chunkWordCountThenCodeCursor2 = chunkWordCountThenCodeCursor2 + chunkWordCount3 * 4;
  }
  if ((funcKeyBits16 & 0x21) == 0x21) {
    codeChunk = &_gleVAEpilogAVRTC;
  }
  else {
    codeChunk = &_gleVAEpilogNoTransAVRTC;
  }
  vertexSizeSelectorThenCodeWordCount = ((int (*)())_gleRTCAddAChunk_c3074)(codeChunk,chunkWordCountThenCodeCursor2);
  loopBranchInstruction = ((int (*)())_gleRTCBuildABranch_c3068)(*loopBranchWord,chunkWordCountThenCodeCursor - (int)loopBranchWord >> 2);
  *loopBranchWord = loopBranchInstruction;
  vertexSizeSelectorThenCodeWordCount = ((chunkWordCountThenCodeCursor2 + vertexSizeSelectorThenCodeWordCount * 4) - funcCacheElem) + -0x20 >> 2;
  if (vertexSizeSelectorThenCodeWordCount < 0x311) {
    funcCacheElem = _gleShrinkFuncCacheElem(funcCacheElem,vertexSizeSelectorThenCodeWordCount);
    storeChunkThenPushInstructionsFunc = PTR__glePushInstructions_00112054;
    *(int *)(glContext + 0x49b4) = funcCacheElem;
    (**(code **)storeChunkThenPushInstructionsFunc)(vertexSizeSelectorThenCodeWordCount,(undefined *)(funcCacheElem + 0x20));
    return (undefined *)(funcCacheElem + 0x20);
  }
                    
  _exit(1);
}

/* _gleEmitTransformInstructions @ 0xc4060 (1100 bytes) */
int _gleEmitTransformInstructions(codeCursor, entryClassBits, matrixRegisterMap, srcVectorBaseReg, dstVectorBaseReg, sourceWIsOne)
  uint *codeCursor;
  uint entryClassBits;
  int matrixRegisterMap;
  int srcVectorBaseReg;
  int dstVectorBaseReg;
  int sourceWIsOne;
{
  uint entryBitShiftThenMaskThenInstructionWord;
  uint maskedEntryThenSrcRegisterField;
  int *srcCursor;
  uint destRegisterFieldThenEntryBitShift;
  uint entryStateThenDestRegisterFields;
  uint entryMaskThenSrcRegisterField;
  uint fieldShiftThenInstructionWord;
  uint candidateEntryState;
  uint candidateFieldShift;
  int remaining;
  int *srcCursor2;
  int matrixMapRowCursorThenPassIndex;
  int destRegisterThenMatrixMapCursor;
  int operandRegisterThenRemaining2;
  int destRowThenDestRegister;
  
  destRegisterFieldThenEntryBitShift = dstVectorBaseReg * 0x200000 + 0x600000;
  destRowThenDestRegister = 3;
  srcCursor2 = (int *)(matrixRegisterMap + 0x3c);
  destRegisterThenMatrixMapCursor = dstVectorBaseReg + 3;
  matrixMapRowCursorThenPassIndex = matrixRegisterMap + 0xc;
  do {
    entryBitShiftThenMaskThenInstructionWord = destRowThenDestRegister << 1;
    operandRegisterThenRemaining2 = -1;
    entryMaskThenSrcRegisterField = 0xc0;
    remaining = 3;
    fieldShiftThenInstructionWord = 6;
    do {
      maskedEntryThenSrcRegisterField = entryClassBits << (entryBitShiftThenMaskThenInstructionWord & 0x3e) & entryMaskThenSrcRegisterField;
      entryStateThenDestRegisterFields = maskedEntryThenSrcRegisterField >> (fieldShiftThenInstructionWord & 0x3f);
      if (entryStateThenDestRegisterFields - 1 < 2) {
        operandRegisterThenRemaining2 = srcVectorBaseReg + remaining;
        entryClassBits = entryClassBits | entryMaskThenSrcRegisterField >> (entryBitShiftThenMaskThenInstructionWord & 0x3e);
        break;
      }
      if (((remaining == 3) && (sourceWIsOne != 0)) && (maskedEntryThenSrcRegisterField == 0)) {
        entryStateThenDestRegisterFields = 2;
        entryClassBits = entryClassBits | entryMaskThenSrcRegisterField >> (entryBitShiftThenMaskThenInstructionWord & 0x3e);
        operandRegisterThenRemaining2 = *srcCursor2;
        break;
      }
      remaining = remaining + -1;
      entryMaskThenSrcRegisterField = entryMaskThenSrcRegisterField << 8;
      fieldShiftThenInstructionWord = fieldShiftThenInstructionWord + 8;
    } while (-1 < remaining);
    if (remaining == -1) {
      entryMaskThenSrcRegisterField = 0xc0;
      remaining = 3;
      do {
        if ((entryClassBits << (entryBitShiftThenMaskThenInstructionWord & 0x3e) & entryMaskThenSrcRegisterField) == 0) {
          entryClassBits = entryClassBits | entryMaskThenSrcRegisterField >> (entryBitShiftThenMaskThenInstructionWord & 0x3e);
          *codeCursor = destRegisterFieldThenEntryBitShift | (srcVectorBaseReg + remaining) * 0x10000 |
                     *(int *)((remaining * 4 + destRowThenDestRegister) * 4 + matrixRegisterMap) << 6 | 0xec000032;
          codeCursor = codeCursor + 1;
          break;
        }
        remaining = remaining + -1;
        entryMaskThenSrcRegisterField = entryMaskThenSrcRegisterField << 8;
      } while (-1 < remaining);
    }
    if (-1 < operandRegisterThenRemaining2) {
      entryMaskThenSrcRegisterField = 0xc0;
      remaining = 3;
      maskedEntryThenSrcRegisterField = srcVectorBaseReg * 0x10000 + 0x30000;
      fieldShiftThenInstructionWord = srcVectorBaseReg * 0x800 + 0x1800;
      candidateFieldShift = 6;
      do {
        candidateEntryState = (entryClassBits << (entryBitShiftThenMaskThenInstructionWord & 0x3e) & entryMaskThenSrcRegisterField) >> (candidateFieldShift & 0x3f);
        if (candidateEntryState - 1 < 2) {
          entryClassBits = entryClassBits | entryMaskThenSrcRegisterField >> (entryBitShiftThenMaskThenInstructionWord & 0x3e);
          if (entryStateThenDestRegisterFields == 2) {
            fieldShiftThenInstructionWord = destRegisterFieldThenEntryBitShift | operandRegisterThenRemaining2 << 0x10 | fieldShiftThenInstructionWord;
            if (candidateEntryState == 2) {
              fieldShiftThenInstructionWord = destRegisterFieldThenEntryBitShift | (srcVectorBaseReg + remaining) * 0x10000 | operandRegisterThenRemaining2 << 0xb | 0xec00002a;
            }
            else {
finishInstructionWord:
              fieldShiftThenInstructionWord = fieldShiftThenInstructionWord | 0xec000028;
            }
            *codeCursor = fieldShiftThenInstructionWord;
          }
          else {
            if (candidateEntryState == 2) {
              fieldShiftThenInstructionWord = destRegisterFieldThenEntryBitShift | (srcVectorBaseReg + remaining) * 0x10000 | operandRegisterThenRemaining2 << 0xb;
              goto finishInstructionWord;
            }
            *codeCursor = destRegisterFieldThenEntryBitShift | maskedEntryThenSrcRegisterField | operandRegisterThenRemaining2 << 0xb | 0xec00002a;
            codeCursor = codeCursor + 1;
            *codeCursor = destRegisterFieldThenEntryBitShift | destRegisterThenMatrixMapCursor << 0xb | 0xfc000050;
          }
          codeCursor = codeCursor + 1;
          break;
        }
        remaining = remaining + -1;
        entryMaskThenSrcRegisterField = entryMaskThenSrcRegisterField << 8;
        candidateFieldShift = candidateFieldShift + 8;
        fieldShiftThenInstructionWord = fieldShiftThenInstructionWord - 0x800;
        maskedEntryThenSrcRegisterField = maskedEntryThenSrcRegisterField - 0x10000;
      } while (-1 < remaining);
      if (remaining == -1) {
        entryMaskThenSrcRegisterField = 0xc0;
        remaining = 3;
        srcCursor = (int *)(matrixMapRowCursorThenPassIndex + 0x30);
        fieldShiftThenInstructionWord = srcVectorBaseReg * 0x10000 + 0x30000;
        do {
          if ((entryClassBits << (entryBitShiftThenMaskThenInstructionWord & 0x3e) & entryMaskThenSrcRegisterField) == 0) {
            entryClassBits = entryClassBits | entryMaskThenSrcRegisterField >> (entryBitShiftThenMaskThenInstructionWord & 0x3e);
            if (entryStateThenDestRegisterFields == 2) {
              entryBitShiftThenMaskThenInstructionWord = destRegisterFieldThenEntryBitShift | (srcVectorBaseReg + remaining) * 0x10000 | operandRegisterThenRemaining2 << 0xb |
                      *(int *)((remaining * 4 + destRowThenDestRegister) * 4 + matrixRegisterMap) << 6 | 0xec00003a;
            }
            else {
              entryBitShiftThenMaskThenInstructionWord = destRegisterFieldThenEntryBitShift | fieldShiftThenInstructionWord | operandRegisterThenRemaining2 << 0xb | *srcCursor << 6 | 0xec000038;
            }
            *codeCursor = entryBitShiftThenMaskThenInstructionWord;
            codeCursor = codeCursor + 1;
            break;
          }
          remaining = remaining + -1;
          entryMaskThenSrcRegisterField = entryMaskThenSrcRegisterField << 8;
          fieldShiftThenInstructionWord = fieldShiftThenInstructionWord - 0x10000;
          srcCursor = srcCursor + -4;
        } while (-1 < remaining);
        if (remaining == -1) {
          if (entryStateThenDestRegisterFields == 2) {
            entryBitShiftThenMaskThenInstructionWord = destRegisterFieldThenEntryBitShift | operandRegisterThenRemaining2 << 0xb | 0xfc000090;
          }
          else {
            entryBitShiftThenMaskThenInstructionWord = destRegisterFieldThenEntryBitShift | operandRegisterThenRemaining2 << 0xb | 0xfc000050;
          }
          *codeCursor = entryBitShiftThenMaskThenInstructionWord;
          codeCursor = codeCursor + 1;
        }
      }
    }
    destRowThenDestRegister = destRowThenDestRegister + -1;
    matrixMapRowCursorThenPassIndex = matrixMapRowCursorThenPassIndex + -4;
    destRegisterThenMatrixMapCursor = destRegisterThenMatrixMapCursor + -1;
    destRegisterFieldThenEntryBitShift = destRegisterFieldThenEntryBitShift - 0x200000;
    srcCursor2 = srcCursor2 + -1;
    if (destRowThenDestRegister < 0) {
      matrixMapRowCursorThenPassIndex = 0;
      do {
        remaining = 3;
        destRowThenDestRegister = dstVectorBaseReg + 3;
        destRegisterThenMatrixMapCursor = matrixRegisterMap + 0xc;
        do {
          maskedEntryThenSrcRegisterField = srcVectorBaseReg * 0x800 + 0x1800;
          entryStateThenDestRegisterFields = destRowThenDestRegister << 0x15 | destRowThenDestRegister << 0x10;
          entryBitShiftThenMaskThenInstructionWord = 0xc0;
          operandRegisterThenRemaining2 = 3;
          destRegisterFieldThenEntryBitShift = remaining << 1;
          fieldShiftThenInstructionWord = 6;
          entryMaskThenSrcRegisterField = maskedEntryThenSrcRegisterField;
          do {
            candidateFieldShift = (entryClassBits << (destRegisterFieldThenEntryBitShift & 0x3e) & entryBitShiftThenMaskThenInstructionWord) >> (fieldShiftThenInstructionWord & 0x3f);
            if (candidateFieldShift - 1 < 2) {
              entryClassBits = entryClassBits | entryBitShiftThenMaskThenInstructionWord >> (destRegisterFieldThenEntryBitShift & 0x3e);
              if (candidateFieldShift == 2) {
                entryBitShiftThenMaskThenInstructionWord = entryStateThenDestRegisterFields | entryMaskThenSrcRegisterField | 0xec00002a;
              }
              else {
                entryBitShiftThenMaskThenInstructionWord = entryStateThenDestRegisterFields | maskedEntryThenSrcRegisterField | 0xec000028;
              }
              *codeCursor = entryBitShiftThenMaskThenInstructionWord;
              codeCursor = codeCursor + 1;
              break;
            }
            operandRegisterThenRemaining2 = operandRegisterThenRemaining2 + -1;
            entryBitShiftThenMaskThenInstructionWord = entryBitShiftThenMaskThenInstructionWord << 8;
            fieldShiftThenInstructionWord = fieldShiftThenInstructionWord + 8;
            entryMaskThenSrcRegisterField = entryMaskThenSrcRegisterField - 0x800;
            maskedEntryThenSrcRegisterField = maskedEntryThenSrcRegisterField - 0x800;
          } while (-1 < operandRegisterThenRemaining2);
          if (operandRegisterThenRemaining2 == -1) {
            entryBitShiftThenMaskThenInstructionWord = 0xc0;
            operandRegisterThenRemaining2 = 3;
            srcCursor2 = (int *)(destRegisterThenMatrixMapCursor + 0x30);
            entryMaskThenSrcRegisterField = srcVectorBaseReg * 0x10000 + 0x30000;
            do {
              if ((entryClassBits << (destRegisterFieldThenEntryBitShift & 0x3e) & entryBitShiftThenMaskThenInstructionWord) == 0) {
                entryClassBits = entryClassBits | entryBitShiftThenMaskThenInstructionWord >> (destRegisterFieldThenEntryBitShift & 0x3e);
                *codeCursor = destRowThenDestRegister << 0x15 | entryMaskThenSrcRegisterField | destRowThenDestRegister << 0xb | *srcCursor2 << 6 | 0xec00003a;
                codeCursor = codeCursor + 1;
                break;
              }
              operandRegisterThenRemaining2 = operandRegisterThenRemaining2 + -1;
              entryBitShiftThenMaskThenInstructionWord = entryBitShiftThenMaskThenInstructionWord << 8;
              entryMaskThenSrcRegisterField = entryMaskThenSrcRegisterField - 0x10000;
              srcCursor2 = srcCursor2 + -4;
            } while (-1 < operandRegisterThenRemaining2);
          }
          remaining = remaining + -1;
          destRegisterThenMatrixMapCursor = destRegisterThenMatrixMapCursor + -4;
          destRowThenDestRegister = destRowThenDestRegister + -1;
        } while (-1 < remaining);
        matrixMapRowCursorThenPassIndex = matrixMapRowCursorThenPassIndex + 1;
        if (2 < matrixMapRowCursorThenPassIndex) {
          return codeCursor;
        }
      } while( true );
    }
  } while( true );
}

/* _gleRTCBuildABranch_c44ac @ 0xc44ac (12 bytes) */
int _gleRTCBuildABranch_c44ac(branchInstruction, branchWordOffset)
  uint branchInstruction;
  uint branchWordOffset;
{
  return (branchWordOffset & 0x3fff) << 2 | branchInstruction & 0xffff0003;
}

/* _gleRTCAddAChunk_c44b8 @ 0xc44b8 (48 bytes) */
int _gleRTCAddAChunk_c44b8(srcCursor, dstCursor)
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

/* _gleSetModelviewFuncAll @ 0xc44e8 (100 bytes) */
int _gleSetModelviewFuncAll(glContext, forwardedArg2, forwardedArg3)
  int glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code *)(*_gleBuildModelviewTransformFunc)(glContext,0,forwardedArg3);
  *(code **)(glContext + 0x5064) = UNRECOVERED_JUMPTABLE;
                    
                    
  return (int)(*UNRECOVERED_JUMPTABLE)(glContext,forwardedArg2,forwardedArg3);
}

/* _gleSetModelviewFuncW1 @ 0xc454c (100 bytes) */
int _gleSetModelviewFuncW1(glContext, forwardedArg2, forwardedArg3)
  int glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code *)(*_gleBuildModelviewTransformFunc)(glContext,1,forwardedArg3);
  *(code **)(glContext + 0x5064) = UNRECOVERED_JUMPTABLE;
                    
                    
  return (int)(*UNRECOVERED_JUMPTABLE)(glContext,forwardedArg2,forwardedArg3);
}

/* _gleSetModelviewFuncZ0W1 @ 0xc45b0 (100 bytes) */
int _gleSetModelviewFuncZ0W1(glContext, forwardedArg2, forwardedArg3)
  int glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code *)(*_gleBuildModelviewTransformFunc)(glContext,3,forwardedArg3);
  *(code **)(glContext + 0x5064) = UNRECOVERED_JUMPTABLE;
                    
                    
  return (int)(*UNRECOVERED_JUMPTABLE)(glContext,forwardedArg2,forwardedArg3);
}

/* _gleTransformModelviewBlend @ 0xc4614 (76 bytes) */
void _gleTransformModelviewBlend(unusedArg1, vertexCursor, vertexCount)
  undefined4 unusedArg1;
  uint vertexCursor;
  int vertexCount;
{
  uint vertexEndThenRemaining;
  
  vertexEndThenRemaining = vertexCursor + vertexCount * 0x100;
  if (vertexEndThenRemaining <= vertexCursor) {
    return;
  }
  vertexEndThenRemaining = (vertexEndThenRemaining - vertexCursor) + 0xff >> 8;
  do {
    *(undefined4 *)(vertexCursor + 0x20) = *(undefined4 *)(vertexCursor + 0xf0);
    *(undefined4 *)(vertexCursor + 0x24) = *(undefined4 *)(vertexCursor + 0xf4);
    *(undefined4 *)(vertexCursor + 0x28) = *(undefined4 *)(vertexCursor + 0xf8);
    *(undefined4 *)(vertexCursor + 0x2c) = *(undefined4 *)(vertexCursor + 0xfc);
    vertexCursor = vertexCursor + 0x100;
    vertexEndThenRemaining = vertexEndThenRemaining - 1;
  } while (vertexEndThenRemaining != 0);
  return;
}

/* _gleBuildModelviewTransformFuncAV_body @ 0xc4664 (1236 bytes) */
int _gleBuildModelviewTransformFuncAV_body(glContext, inputFlags)
  int glContext;
  uint inputFlags;
{
  uint matrixClassKey;
  uint matrixIdentifier;
  uint variantFlags;
  int funcCacheElem;
  int codeWordCount;
  int chunkWordCount;
  undefined *pushInstructionsSlot;
  undefined *codeChunk;
  int chunkWordCount2;
  undefined4 branchInstruction;
  undefined4 *loopStart;
  undefined4 *codeEnd;
  undefined4 *codeCursor;
  undefined4 *bodyCursor;
  uint matrixShapeBits;
  uint fogMode;
  int *cacheHead;
  int *cacheScan;
  
  if (*(char *)(glContext + 0x4661) != '\0') {
    return (int *)PTR__gleTransformModelviewBlend_001109f8;
  }
  matrixIdentifier = (**(code **)PTR__gleGenerateMatrixIdentifier_00112060)(glContext,glContext + 0x1cc0);
  *(uint *)(glContext + 0x5090) = matrixIdentifier;
  matrixShapeBits = matrixIdentifier;
  if (((inputFlags & 2) != 0) && (matrixShapeBits = matrixIdentifier | 0xff00, (matrixIdentifier & 0xc0c000c) == 0xc0c000c)) {
    matrixShapeBits = matrixIdentifier & 0xffff00ff | 0xfb00;
  }
  variantFlags = inputFlags | *(ushort *)(glContext + 0x4fe8);
  if (*(short *)(0x3170 + glContext + 4) == 0x1102) {
    variantFlags = variantFlags | 0x20;
  }
  if ((*(byte *)(glContext + 0x50b4) & 1) == 0) {
    if ((variantFlags & 0x10) == 0) {
      matrixShapeBits = matrixShapeBits & 0xc0c0c0c | 0xb3e3f3f2;
    }
    else {
      matrixShapeBits = 0xbfeffbfe;
    }
  }
  matrixClassKey = matrixShapeBits;
  if ((matrixShapeBits != 0xbfeffbfe) && (matrixClassKey = 0x3fcff3fc, (matrixShapeBits & 0x3fcff3fc) != 0x3fcff3fc)) {
    matrixClassKey = 0;
  }
  cacheHead = *(int **)(glContext + 0x5094);
  cacheScan = cacheHead;
  do {
    if (matrixClassKey == cacheScan[2] && variantFlags == cacheScan[3]) {
      if (cacheScan != cacheHead) {
        _gleMoveFuncCacheElem(cacheHead,cacheScan);
        *(int **)(glContext + 0x5094) = cacheScan;
      }
      return cacheScan + 8;
    }
    cacheScan = (int *)*cacheScan;
  } while (cacheScan != cacheHead);
  funcCacheElem = _gleCreateFuncCacheElem(cacheScan,0x70);
  if (funcCacheElem == 0) {
    return (int *)PTR__gleRTCNoop_00112058;
  }
  *(uint *)(funcCacheElem + 8) = matrixClassKey;
  *(uint *)(funcCacheElem + 0xc) = variantFlags;
  if (*(short *)(glContext + 0x509a) == *(short *)(glContext + 0x5098)) {
    ((void (*)())_gleDeleteFuncCacheElem)(*(undefined4 *)(funcCacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x509a) = *(short *)(glContext + 0x509a) + 1;
  }
  codeEnd = (undefined4 *)(funcCacheElem + 0x20);
  if ((matrixClassKey == 0xbfeffbfe) && ((variantFlags & 0xc) == 0)) goto finishCodeBlock;
  fogMode = variantFlags & 0xc;
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_glePrologAVRTC_10f1c8,codeEnd);
  loopStart = codeEnd + chunkWordCount;
  if (matrixClassKey != 0xbfeffbfe) {
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleLoadMatrixPtrRTC_10f0a4,loopStart);
    if ((variantFlags & 2) == 0) {
      codeChunk = &_gleLoadMatrixVectorsRTC_10f20c;
    }
    else {
      codeChunk = &_gleLoadMatrixVectorsZ0RTC_10f22c;
    }
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c44b8)(codeChunk,loopStart + chunkWordCount);
    loopStart = loopStart + chunkWordCount + chunkWordCount2;
  }
  if (fogMode == 8) {
    codeChunk = &_gleFogExpInitAVRTC;
appendFogInitChunk:
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(codeChunk,loopStart);
    loopStart = loopStart + chunkWordCount;
  }
  else if (fogMode < 9) {
    if (fogMode == 4) {
      codeChunk = &_gleFogLinearInitAVRTC;
      goto appendFogInitChunk;
    }
  }
  else if (fogMode == 0xc) {
    codeChunk = &_gleFogExp2InitAVRTC;
    goto appendFogInitChunk;
  }
  if (matrixClassKey == 0) {
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleLoadVectorsRTC_10f248,loopStart);
    codeCursor = loopStart + chunkWordCount;
    if ((variantFlags & 1) == 0) {
      if ((variantFlags & 2) == 0) {
        codeChunk = &_gleFullMatrixMultRTC_10f274;
      }
      else {
        codeChunk = &_gleFullMatrixMultZ0RTC_10f2b8;
      }
    }
    else if ((variantFlags & 2) == 0) {
      codeChunk = &_gleFullMatrixMultW1RTC_10f2ec;
    }
    else {
      codeChunk = &_gleFullMatrixMultZ0W1RTC_10f320;
    }
appendMatrixMultChunk:
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(codeChunk,codeCursor);
    chunkWordCount2 = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleStoreVectorsRTC_10f260,codeCursor + chunkWordCount);
    bodyCursor = codeCursor + chunkWordCount + chunkWordCount2;
  }
  else {
    bodyCursor = loopStart;
    if (matrixClassKey == 0x3fcff3fc) {
      chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleDiagMatrixSetupRTC_10f344,loopStart);
      loopStart = loopStart + chunkWordCount;
      chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleLoadVectorsRTC_10f248,loopStart);
      codeCursor = loopStart + chunkWordCount;
      codeChunk = &_gleDiagMatrixMultRTC_10f35c;
      goto appendMatrixMultChunk;
    }
  }
  if (fogMode != 0) {
    if ((variantFlags & 0x10) == 0) {
      if (matrixClassKey == 0xbfeffbfe) {
        chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleLoadVectorsToDstRTC,bodyCursor);
        bodyCursor = bodyCursor + chunkWordCount;
      }
      if ((variantFlags & 0x20) == 0) goto selectFogChunk;
      codeChunk = &_gleFogStoreCoordAVRTC;
    }
    else {
      codeChunk = &_gleFogLoadCoordAVRTC;
    }
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(codeChunk,bodyCursor);
    bodyCursor = bodyCursor + chunkWordCount;
  }
selectFogChunk:
  if (fogMode == 8) {
    codeChunk = &_gleFogExpAVRTC;
appendFogChunk:
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(codeChunk,bodyCursor);
    bodyCursor = bodyCursor + chunkWordCount;
  }
  else if (fogMode < 9) {
    if (fogMode == 4) {
      codeChunk = &_gleFogLinearAVRTC;
      goto appendFogChunk;
    }
  }
  else if (fogMode == 0xc) {
    codeChunk = &_gleFogExp2AVRTC;
    goto appendFogChunk;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleIncVertex2PtrRTC,bodyCursor);
  bodyCursor = bodyCursor + chunkWordCount;
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleEpilogAVRTC_10f1fc,bodyCursor);
  codeEnd = bodyCursor + chunkWordCount;
  branchInstruction = ((int (*)())_gleRTCBuildABranch_c44ac)(*bodyCursor,(int)loopStart - (int)bodyCursor >> 2);
  *bodyCursor = branchInstruction;
finishCodeBlock:
  codeWordCount = (int)codeEnd + (-0x1c - funcCacheElem) >> 2;
  *codeEnd = 0x4e800020;
  if (codeWordCount < 0x71) {
    funcCacheElem = _gleShrinkFuncCacheElem(funcCacheElem,codeWordCount);
    pushInstructionsSlot = PTR__glePushInstructions_00112054;
    *(int *)(glContext + 0x5094) = funcCacheElem;
    (**(code **)pushInstructionsSlot)(codeWordCount,(int *)(funcCacheElem + 0x20));
    return (int *)(funcCacheElem + 0x20);
  }
                    
  _exit(1);
}

/* _gleBuildModelviewTransformFuncNO @ 0xc4b38 (1852 bytes) */
int _gleBuildModelviewTransformFuncNO(glContext, transformFlags)
  int glContext;
  uint transformFlags;
{
  bool needsMatrixLoadChunk;
  uint instructionWordThenMaskShiftCounter;
  uint matrixIdThenFlagsThenLoopIndex;
  int funcCacheElem;
  undefined *pushInstructionsFunc;
  undefined *codeChunk;
  uint loopIndexThenFirstRowThenKeyCopyThenStoreOffset;
  uint rowIndexThenStateThenStoreOffset;
  int elementRegisterThenLoopCounterThenCodeWordCount;
  int chunkWordCount;
  uint componentKeyMask;
  uint storeOffsetThenRegisterFieldThenComponentIndex;
  uint fogModeThenStoreOffset;
  int *funcCacheHead;
  int *funcCacheElemThenElementRegisterCursor;
  uint matrixKey;
  uint *branchPatchWordPtr;
  uint *codeWritePtr;
  uint *codeCursor;
  int elementLoopRemaining;
  int elementRegisters [16];
  
  if (*(char *)(glContext + 0x4661) != '\0') {
    return (int *)PTR__gleTransformModelviewBlend_001109f8;
  }
  matrixIdThenFlagsThenLoopIndex = (**(code **)PTR__gleGenerateMatrixIdentifier_00112060)(glContext,glContext + 0x1cc0);
  *(uint *)(glContext + 0x5090) = matrixIdThenFlagsThenLoopIndex;
  matrixKey = matrixIdThenFlagsThenLoopIndex;
  if (((transformFlags & 2) != 0) && (matrixKey = matrixIdThenFlagsThenLoopIndex | 0xff00, (matrixIdThenFlagsThenLoopIndex & 0xc0c000c) == 0xc0c000c)) {
    matrixKey = matrixIdThenFlagsThenLoopIndex & 0xffff00ff | 0xfb00;
  }
  matrixIdThenFlagsThenLoopIndex = transformFlags | *(ushort *)(glContext + 0x4fe8);
  if (*(short *)(0x3170 + glContext + 4) == 0x1102) {
    matrixIdThenFlagsThenLoopIndex = matrixIdThenFlagsThenLoopIndex | 0x20;
  }
  if ((*(byte *)(glContext + 0x50b4) & 1) == 0) {
    if ((matrixIdThenFlagsThenLoopIndex & 0x10) == 0) {
      matrixKey = matrixKey & 0xc0c0c0c | 0xb3e3f3f2;
    }
    else {
      matrixKey = 0xbfeffbfe;
    }
  }
  funcCacheHead = *(int **)(glContext + 0x5094);
  funcCacheElemThenElementRegisterCursor = funcCacheHead;
  do {
    if (matrixKey == funcCacheElemThenElementRegisterCursor[2] && matrixIdThenFlagsThenLoopIndex == funcCacheElemThenElementRegisterCursor[3]) {
      if (funcCacheElemThenElementRegisterCursor != funcCacheHead) {
        _gleMoveFuncCacheElem(funcCacheHead,funcCacheElemThenElementRegisterCursor);
        *(int **)(glContext + 0x5094) = funcCacheElemThenElementRegisterCursor;
      }
      return funcCacheElemThenElementRegisterCursor + 8;
    }
    funcCacheElemThenElementRegisterCursor = (int *)*funcCacheElemThenElementRegisterCursor;
  } while (funcCacheElemThenElementRegisterCursor != funcCacheHead);
  funcCacheElem = _gleCreateFuncCacheElem(funcCacheElemThenElementRegisterCursor,0x60);
  if (funcCacheElem == 0) {
    return (int *)PTR__gleRTCNoop_00112058;
  }
  *(uint *)(funcCacheElem + 8) = matrixKey;
  *(uint *)(funcCacheElem + 0xc) = matrixIdThenFlagsThenLoopIndex;
  if (*(short *)(glContext + 0x509a) == *(short *)(glContext + 0x5098)) {
    ((void (*)())_gleDeleteFuncCacheElem)(*(undefined4 *)(funcCacheElem + 4));
  }
  else {
    *(short *)(glContext + 0x509a) = *(short *)(glContext + 0x509a) + 1;
  }
  codeWritePtr = (uint *)(funcCacheElem + 0x20);
  if ((matrixKey == 0xbfeffbfe) && ((matrixIdThenFlagsThenLoopIndex & 0xc) == 0)) goto finishCodeBlock;
  fogModeThenStoreOffset = matrixIdThenFlagsThenLoopIndex & 0xc;
  elementRegisterThenLoopCounterThenCodeWordCount = 8;
  if (fogModeThenStoreOffset == 8) {
setFogRegisterCount14:
    elementRegisterThenLoopCounterThenCodeWordCount = 0xe;
  }
  else if (fogModeThenStoreOffset < 9) {
    if (fogModeThenStoreOffset == 4) {
      elementRegisterThenLoopCounterThenCodeWordCount = 0xc;
    }
  }
  else if (fogModeThenStoreOffset == 0xc) goto setFogRegisterCount14;
  storeOffsetThenRegisterFieldThenComponentIndex = 0;
  elementLoopRemaining = 0x10;
  needsMatrixLoadChunk = false;
  loopIndexThenFirstRowThenKeyCopyThenStoreOffset = 0;
  funcCacheElemThenElementRegisterCursor = elementRegisters;
  do {
    if ((matrixKey << ((loopIndexThenFirstRowThenKeyCopyThenStoreOffset & 0x1f) << 1) & 0xc0000000) == 0) {
      *funcCacheElemThenElementRegisterCursor = elementRegisterThenLoopCounterThenCodeWordCount;
      needsMatrixLoadChunk = true;
      if (0xd < elementRegisterThenLoopCounterThenCodeWordCount) {
        storeOffsetThenRegisterFieldThenComponentIndex = storeOffsetThenRegisterFieldThenComponentIndex - 8;
        *codeWritePtr = elementRegisterThenLoopCounterThenCodeWordCount << 0x15 | storeOffsetThenRegisterFieldThenComponentIndex & 0xffff | 0xd8010000;
        codeWritePtr = codeWritePtr + 1;
      }
      elementRegisterThenLoopCounterThenCodeWordCount = elementRegisterThenLoopCounterThenCodeWordCount + 1;
    }
    loopIndexThenFirstRowThenKeyCopyThenStoreOffset = loopIndexThenFirstRowThenKeyCopyThenStoreOffset + 1;
    funcCacheElemThenElementRegisterCursor = funcCacheElemThenElementRegisterCursor + 1;
    elementLoopRemaining = elementLoopRemaining + -1;
  } while (elementLoopRemaining != 0);
  if (needsMatrixLoadChunk) {
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleLoadMatrixPtrRTC_10f0a4,codeWritePtr);
    codeWritePtr = codeWritePtr + chunkWordCount;
  }
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleLoadCounterRTC_10f0ac,codeWritePtr);
  codeCursor = codeWritePtr + chunkWordCount;
  storeOffsetThenRegisterFieldThenComponentIndex = 0;
  loopIndexThenFirstRowThenKeyCopyThenStoreOffset = 0;
  elementRegisterThenLoopCounterThenCodeWordCount = 0x10;
  do {
    if ((matrixKey << (loopIndexThenFirstRowThenKeyCopyThenStoreOffset & 0x3f) & 0xc0000000) == 0) {
      *codeCursor = *(int *)((int)elementRegisters + storeOffsetThenRegisterFieldThenComponentIndex) << 0x15 | storeOffsetThenRegisterFieldThenComponentIndex & 0xffff | 0xc0060000;
      codeCursor = codeCursor + 1;
    }
    loopIndexThenFirstRowThenKeyCopyThenStoreOffset = loopIndexThenFirstRowThenKeyCopyThenStoreOffset + 2;
    storeOffsetThenRegisterFieldThenComponentIndex = storeOffsetThenRegisterFieldThenComponentIndex + 4;
    elementRegisterThenLoopCounterThenCodeWordCount = elementRegisterThenLoopCounterThenCodeWordCount + -1;
  } while (elementRegisterThenLoopCounterThenCodeWordCount != 0);
  elementRegisterThenLoopCounterThenCodeWordCount = 4;
  loopIndexThenFirstRowThenKeyCopyThenStoreOffset = 0;
  rowIndexThenStateThenStoreOffset = 3;
  storeOffsetThenRegisterFieldThenComponentIndex = 0xe00000;
  do {
    if ((matrixKey << ((rowIndexThenStateThenStoreOffset & 0x1f) << 1) & 0xc0c0c0c0) == 0xc0c0c0c0) {
      if (loopIndexThenFirstRowThenKeyCopyThenStoreOffset == 0) {
        instructionWordThenMaskShiftCounter = storeOffsetThenRegisterFieldThenComponentIndex | 0xc0030020;
        loopIndexThenFirstRowThenKeyCopyThenStoreOffset = rowIndexThenStateThenStoreOffset;
      }
      else {
        instructionWordThenMaskShiftCounter = storeOffsetThenRegisterFieldThenComponentIndex | (loopIndexThenFirstRowThenKeyCopyThenStoreOffset + 4) * 0x800 | 0xfc000090;
      }
      *codeCursor = instructionWordThenMaskShiftCounter;
      codeCursor = codeCursor + 1;
    }
    rowIndexThenStateThenStoreOffset = rowIndexThenStateThenStoreOffset - 1;
    storeOffsetThenRegisterFieldThenComponentIndex = storeOffsetThenRegisterFieldThenComponentIndex - 0x200000;
    elementRegisterThenLoopCounterThenCodeWordCount = elementRegisterThenLoopCounterThenCodeWordCount + -1;
  } while (elementRegisterThenLoopCounterThenCodeWordCount != 0);
  loopIndexThenFirstRowThenKeyCopyThenStoreOffset = matrixKey;
  if ((matrixIdThenFlagsThenLoopIndex & 1) == 0) {
    storeOffsetThenRegisterFieldThenComponentIndex = 3;
  }
  else {
    storeOffsetThenRegisterFieldThenComponentIndex = matrixKey & 0x3030303;
    if (storeOffsetThenRegisterFieldThenComponentIndex == 0x3030302) {
setUniformMatrixKey:
      rowIndexThenStateThenStoreOffset = 1;
      loopIndexThenFirstRowThenKeyCopyThenStoreOffset = matrixKey | 0x3030303;
    }
    else if (storeOffsetThenRegisterFieldThenComponentIndex == 0x3030301) {
      *codeCursor = 0xc064002c;
      codeCursor[1] = 0xfce01850;
      rowIndexThenStateThenStoreOffset = 4;
      codeCursor = codeCursor + 2;
      loopIndexThenFirstRowThenKeyCopyThenStoreOffset = matrixKey | 0x3030303;
    }
    else {
      rowIndexThenStateThenStoreOffset = 0;
      if (storeOffsetThenRegisterFieldThenComponentIndex == 0x3030300) {
        *codeCursor = elementRegisters[15] << 0xb | 0xfce00090;
        codeCursor = codeCursor + 1;
        goto setUniformMatrixKey;
      }
    }
    if (rowIndexThenStateThenStoreOffset < 4) {
      do {
        if ((loopIndexThenFirstRowThenKeyCopyThenStoreOffset >> ((rowIndexThenStateThenStoreOffset & 0x1f) << 1) & 3) - 1 < 2) {
          *codeCursor = 0xc064002c;
          codeCursor = codeCursor + 1;
          break;
        }
        rowIndexThenStateThenStoreOffset = rowIndexThenStateThenStoreOffset + 1;
      } while ((int)rowIndexThenStateThenStoreOffset < 4);
    }
    storeOffsetThenRegisterFieldThenComponentIndex = 2;
  }
  if (fogModeThenStoreOffset == 8) {
selectFogExpInit:
    codeChunk = &_gleFogExpInitRTC;
appendFogInitChunk:
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(codeChunk,codeCursor);
    codeCursor = codeCursor + chunkWordCount;
  }
  else if (fogModeThenStoreOffset < 9) {
    if (fogModeThenStoreOffset == 4) {
      codeChunk = &_gleFogLinearInitRTC;
      goto appendFogInitChunk;
    }
  }
  else if (fogModeThenStoreOffset == 0xc) goto selectFogExpInit;
  instructionWordThenMaskShiftCounter = storeOffsetThenRegisterFieldThenComponentIndex * 10;
  rowIndexThenStateThenStoreOffset = storeOffsetThenRegisterFieldThenComponentIndex * 4 + 0x20;
  codeWritePtr = codeCursor;
  do {
    componentKeyMask = 0xc0c0c0c0 >> ((storeOffsetThenRegisterFieldThenComponentIndex & 0x1f) << 1);
    if (((loopIndexThenFirstRowThenKeyCopyThenStoreOffset & componentKeyMask) == (componentKeyMask & ~(0x40000000 >> (instructionWordThenMaskShiftCounter & 0x3f)))) &&
       (((storeOffsetThenRegisterFieldThenComponentIndex != 2 || (fogModeThenStoreOffset == 0)) || ((matrixIdThenFlagsThenLoopIndex & 0x10) != 0)))) {
      loopIndexThenFirstRowThenKeyCopyThenStoreOffset = loopIndexThenFirstRowThenKeyCopyThenStoreOffset | componentKeyMask;
    }
    componentKeyMask = 0xff000000 >> ((storeOffsetThenRegisterFieldThenComponentIndex & 7) << 3);
    if ((loopIndexThenFirstRowThenKeyCopyThenStoreOffset & componentKeyMask) != componentKeyMask) {
      *codeWritePtr = storeOffsetThenRegisterFieldThenComponentIndex << 0x15 | rowIndexThenStateThenStoreOffset & 0xffff | 0xc0040000;
      codeWritePtr = codeWritePtr + 1;
    }
    storeOffsetThenRegisterFieldThenComponentIndex = storeOffsetThenRegisterFieldThenComponentIndex - 1;
    instructionWordThenMaskShiftCounter = instructionWordThenMaskShiftCounter - 10;
    rowIndexThenStateThenStoreOffset = rowIndexThenStateThenStoreOffset - 4;
  } while (-1 < (int)storeOffsetThenRegisterFieldThenComponentIndex);
  codeWritePtr = (uint *)((int (*)())_gleEmitTransformInstructions)(codeWritePtr,loopIndexThenFirstRowThenKeyCopyThenStoreOffset,elementRegisters,0,4,matrixIdThenFlagsThenLoopIndex & 1);
  elementRegisterThenLoopCounterThenCodeWordCount = 4;
  rowIndexThenStateThenStoreOffset = 3;
  loopIndexThenFirstRowThenKeyCopyThenStoreOffset = 0x2c;
  storeOffsetThenRegisterFieldThenComponentIndex = 0xe00000;
  instructionWordThenMaskShiftCounter = 0x1e;
  do {
    componentKeyMask = 0xc0c0c0c0 >> ((rowIndexThenStateThenStoreOffset & 0x1f) << 1);
    if ((matrixKey & componentKeyMask) != (componentKeyMask & ~(0x40000000 >> (instructionWordThenMaskShiftCounter & 0x3f)))) {
      *codeWritePtr = storeOffsetThenRegisterFieldThenComponentIndex | loopIndexThenFirstRowThenKeyCopyThenStoreOffset & 0xffff | 0xd0040000;
      codeWritePtr = codeWritePtr + 1;
    }
    rowIndexThenStateThenStoreOffset = rowIndexThenStateThenStoreOffset - 1;
    instructionWordThenMaskShiftCounter = instructionWordThenMaskShiftCounter - 10;
    storeOffsetThenRegisterFieldThenComponentIndex = storeOffsetThenRegisterFieldThenComponentIndex - 0x200000;
    loopIndexThenFirstRowThenKeyCopyThenStoreOffset = loopIndexThenFirstRowThenKeyCopyThenStoreOffset - 4;
    elementRegisterThenLoopCounterThenCodeWordCount = elementRegisterThenLoopCounterThenCodeWordCount + -1;
  } while (elementRegisterThenLoopCounterThenCodeWordCount != 0);
  if ((matrixIdThenFlagsThenLoopIndex & 0x10) == 0) {
    if ((matrixIdThenFlagsThenLoopIndex & 0x20) != 0) {
      codeChunk = &_gleFogStoreCoordRTC;
      goto appendFogCoordChunk;
    }
  }
  else {
    codeChunk = &_gleFogLoadCoordRTC;
appendFogCoordChunk:
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(codeChunk,codeWritePtr);
    codeWritePtr = codeWritePtr + chunkWordCount;
  }
  if (fogModeThenStoreOffset == 8) {
    if ((*(uint *)PTR__gle_processor_0011204c & 1) == 0) {
      codeChunk = &_gleFogExpNORTC;
    }
    else {
      codeChunk = &_gleFogExpGRRTC;
    }
appendFogChunk:
    chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(codeChunk,codeWritePtr);
    codeWritePtr = codeWritePtr + chunkWordCount;
  }
  else if (fogModeThenStoreOffset < 9) {
    if (fogModeThenStoreOffset == 4) {
      codeChunk = &_gleFogLinearNORTC;
      goto appendFogChunk;
    }
  }
  else if (fogModeThenStoreOffset == 0xc) {
    if ((*(uint *)PTR__gle_processor_0011204c & 1) == 0) {
      codeChunk = &_gleFogExp2NORTC;
    }
    else {
      codeChunk = &_gleFogExp2GRRTC;
    }
    goto appendFogChunk;
  }
  fogModeThenStoreOffset = 0;
  chunkWordCount = ((int (*)())_gleRTCAddAChunk_c44b8)(&_gleEndLoopRTC_10f0b4,codeWritePtr);
  matrixIdThenFlagsThenLoopIndex = 0;
  codeWritePtr = codeWritePtr + chunkWordCount;
  funcCacheElemThenElementRegisterCursor = elementRegisters;
  branchPatchWordPtr = codeWritePtr + -1;
  elementRegisterThenLoopCounterThenCodeWordCount = 0x10;
  do {
    if (((matrixKey << ((matrixIdThenFlagsThenLoopIndex & 0x1f) << 1) & 0xc0000000) == 0) && (0xd < *funcCacheElemThenElementRegisterCursor)) {
      fogModeThenStoreOffset = fogModeThenStoreOffset - 8;
      *codeWritePtr = *funcCacheElemThenElementRegisterCursor << 0x15 | fogModeThenStoreOffset & 0xffff | 0xc8010000;
      codeWritePtr = codeWritePtr + 1;
    }
    matrixIdThenFlagsThenLoopIndex = matrixIdThenFlagsThenLoopIndex + 1;
    funcCacheElemThenElementRegisterCursor = funcCacheElemThenElementRegisterCursor + 1;
    elementRegisterThenLoopCounterThenCodeWordCount = elementRegisterThenLoopCounterThenCodeWordCount + -1;
  } while (elementRegisterThenLoopCounterThenCodeWordCount != 0);
  matrixKey = ((int (*)())_gleRTCBuildABranch_c44ac)(*branchPatchWordPtr,(int)codeCursor - (int)branchPatchWordPtr >> 2);
  *branchPatchWordPtr = matrixKey;
finishCodeBlock:
  elementRegisterThenLoopCounterThenCodeWordCount = (int)codeWritePtr + (-0x1c - funcCacheElem) >> 2;
  *codeWritePtr = 0x4e800020;
  if (elementRegisterThenLoopCounterThenCodeWordCount < 0x61) {
    funcCacheElem = _gleShrinkFuncCacheElem(funcCacheElem,elementRegisterThenLoopCounterThenCodeWordCount);
    pushInstructionsFunc = PTR__glePushInstructions_00112054;
    *(int *)(glContext + 0x5094) = funcCacheElem;
    (**(code **)pushInstructionsFunc)(elementRegisterThenLoopCounterThenCodeWordCount,(int *)(funcCacheElem + 0x20));
    return (int *)(funcCacheElem + 0x20);
  }
                    
  _exit(1);
}

