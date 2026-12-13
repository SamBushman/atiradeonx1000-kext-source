#include "decls.h"

/* _InterpreterTextureSamplerAttachDerivatives @ 0x97bd3614 (12 bytes) */
int _InterpreterTextureSamplerAttachDerivatives(int sampler,undefined4 derivatives,double derivativeScale)
{
  *(float *)(sampler + 0x10) = (float)derivativeScale;
  *(undefined4 *)(sampler + 0xc) = derivatives;
  return (int)sampler;
}

/* _InterpreterTextureSamplerSampleTexel1D @ 0x97bd3620 (512 bytes) */
void _InterpreterTextureSamplerSampleTexel1D(int *sampler,int textureUnit,undefined4 unusedArg3,undefined4 texCoord,float *texelOut,double lodBias,double scratchF2,double scratchF3,double scratchF4,double scratchF5,double scratchF6,double scratchF7,double scratchF8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12)
{
  double lodFrac;
  double clampedLod;
  double lambda;
  float oneMinusLodFrac;
  int *textureObject;
  uint baseLevel;
  double levelSampleResult;
  double leftoverStackArg0;
  double leftoverStackArg1;
  double leftoverStackArg2;
  double leftoverStackArg3;
  float texelBaseLevelr;
  float texelBaseLevelg;
  float texelBaseLevelb;
  float texelBaseLevela;
  float texelNextLevelr;
  float texelNextLevelg;
  float texelNextLevelb;
  float texelNextLevela;
  longlong intCastScratchA;
  longlong intCastScratchB;
  float lodBiasedClamped;
  
  textureObject = *(int **)(*sampler + textureUnit * 4);
  if ((uint)(*(ushort *)(*textureObject + 0x16) - 0x2700) < 4) {
    sampler[10] = 1;
    lambda = (double)((double (*)())_InterpreterTextureSamplerCalculateLambda1D)(sampler,texCoord,textureUnit,lodBias,scratchF2,scratchF3,scratchF4,scratchF5,
                               scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,
                               leftoverStackArg2,leftoverStackArg3);
    lodBiasedClamped = (float)((double)(float)(lambda + (double)GH_U2F((unsigned int)(textureObject[0x10]))) + lodBias);
    if (lodBiasedClamped < GH_U2F((unsigned int)(textureObject[0xc]))) {
      lodBiasedClamped = GH_U2F((unsigned int)(textureObject[0xc]));
    }
    lodBias = (double)lodBiasedClamped;
    clampedLod = lodBias;
    if ((double)GH_U2F((unsigned int)(textureObject[8])) < lodBias) {
      clampedLod = (double)GH_U2F((unsigned int)(textureObject[8]));
    }
    if (DOUBLE_97c30a78 <= clampedLod) {
      intCastScratchB = (longlong)(int)(clampedLod - DOUBLE_97c30a78);
      baseLevel = (int)(clampedLod - DOUBLE_97c30a78) ^ 0x80000000;
    }
    else {
      baseLevel = (uint)(int)clampedLod;
      intCastScratchA = (longlong)(int)baseLevel;
    }
    if (1 < *(ushort *)(*textureObject + 0x16) - 0x2700) {
      levelSampleResult = (double)((double (*)())_InterpreterTextureSamplerSampleTexel1DFromLevel)(sampler,textureUnit,baseLevel,texCoord,&texelBaseLevelr,lodBias,scratchF2,
                                       scratchF3,scratchF4,scratchF5,scratchF6,scratchF7,scratchF8,
                                       leftoverStackArg0,leftoverStackArg1,leftoverStackArg2);
      ((double (*)())_InterpreterTextureSamplerSampleTexel1DFromLevel)(sampler,textureUnit,baseLevel + 1,texCoord,&texelNextLevelr,levelSampleResult,scratchF2,scratchF3,scratchF4,
                 scratchF5,scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,
                 leftoverStackArg2);
      lodFrac = (double)(float)(clampedLod - (double)(float)((double)CONCAT44(0x43300000,baseLevel) -
                                                     DOUBLE_97c30a68));
      oneMinusLodFrac = (float)(DOUBLE_97c30a60 - lodFrac);
      *texelOut = oneMinusLodFrac * texelBaseLevelr + (float)(lodFrac * (double)texelNextLevelr);
      texelOut[3] = oneMinusLodFrac * texelBaseLevela + (float)(lodFrac * (double)texelNextLevela);
      texelOut[1] = oneMinusLodFrac * texelBaseLevelg + (float)(lodFrac * (double)texelNextLevelg);
      texelOut[2] = oneMinusLodFrac * texelBaseLevelb + (float)(lodFrac * (double)texelNextLevelb);
      return;
    }
  }
  else {
    baseLevel = 0;
    sampler[10] = 0;
  }
  ((double (*)())_InterpreterTextureSamplerSampleTexel1DFromLevel)(sampler,textureUnit,baseLevel,texCoord,texelOut,lodBias,scratchF2,scratchF3,scratchF4,scratchF5,
             scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,leftoverStackArg2);
  return;
}

/* _InterpreterTextureSamplerSampleTexel2D @ 0x97bd3820 (512 bytes) */
void _InterpreterTextureSamplerSampleTexel2D(int *sampler,int textureUnit,undefined4 unusedArg3,undefined4 texCoord,float *texelOut,double lodBias,double scratchF2,double scratchF3,double scratchF4,double scratchF5,double scratchF6,double scratchF7,double scratchF8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  double lodFrac;
  double clampedLod;
  double lambda;
  float oneMinusLodFrac;
  int *textureObject;
  uint baseLevel;
  double levelSampleResult;
  double leftoverStackArg0;
  double leftoverStackArg1;
  double leftoverStackArg2;
  double leftoverStackArg3;
  double leftoverStackArg4;
  float texelBaseLevelr;
  float texelBaseLevelg;
  float texelBaseLevelb;
  float texelBaseLevela;
  float texelNextLevelr;
  float texelNextLevelg;
  float texelNextLevelb;
  float texelNextLevela;
  longlong intCastScratchA;
  longlong intCastScratchB;
  float lodBiasedClamped;
  
  textureObject = *(int **)(*sampler + textureUnit * 4);
  if ((uint)(*(ushort *)(*textureObject + 0x16) - 0x2700) < 4) {
    sampler[10] = 1;
    lambda = (double)((double (*)())_InterpreterTextureSamplerCalculateLambda2D)(sampler,texCoord,textureUnit,lodBias,scratchF2,scratchF3,scratchF4,scratchF5,
                               scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,
                               leftoverStackArg2,leftoverStackArg3);
    lodBiasedClamped = (float)((double)(float)(lambda + (double)GH_U2F((unsigned int)(textureObject[0x10]))) + lodBias);
    if (lodBiasedClamped < GH_U2F((unsigned int)(textureObject[0xc]))) {
      lodBiasedClamped = GH_U2F((unsigned int)(textureObject[0xc]));
    }
    lodBias = (double)lodBiasedClamped;
    clampedLod = lodBias;
    if ((double)GH_U2F((unsigned int)(textureObject[8])) < lodBias) {
      clampedLod = (double)GH_U2F((unsigned int)(textureObject[8]));
    }
    if (DOUBLE_97c30a78 <= clampedLod) {
      intCastScratchB = (longlong)(int)(clampedLod - DOUBLE_97c30a78);
      baseLevel = (int)(clampedLod - DOUBLE_97c30a78) ^ 0x80000000;
    }
    else {
      baseLevel = (uint)(int)clampedLod;
      intCastScratchA = (longlong)(int)baseLevel;
    }
    if (1 < *(ushort *)(*textureObject + 0x16) - 0x2700) {
      levelSampleResult = (double)((double (*)())_InterpreterTextureSamplerSampleTexel2DFromLevel)(sampler,textureUnit,baseLevel,texCoord,&texelBaseLevelr,lodBias,scratchF2,
                                       scratchF3,scratchF4,scratchF5,scratchF6,scratchF7,scratchF8,
                                       leftoverStackArg0,leftoverStackArg1,leftoverStackArg2,
                                       leftoverStackArg3,leftoverStackArg4);
      ((double (*)())_InterpreterTextureSamplerSampleTexel2DFromLevel)(sampler,textureUnit,baseLevel + 1,texCoord,&texelNextLevelr,levelSampleResult,scratchF2,scratchF3,scratchF4,
                 scratchF5,scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,
                 leftoverStackArg2,leftoverStackArg3,leftoverStackArg4);
      lodFrac = (double)(float)(clampedLod - (double)(float)((double)CONCAT44(0x43300000,baseLevel) -
                                                     DOUBLE_97c30a68));
      oneMinusLodFrac = (float)(DOUBLE_97c30a60 - lodFrac);
      *texelOut = oneMinusLodFrac * texelBaseLevelr + (float)(lodFrac * (double)texelNextLevelr);
      texelOut[3] = oneMinusLodFrac * texelBaseLevela + (float)(lodFrac * (double)texelNextLevela);
      texelOut[1] = oneMinusLodFrac * texelBaseLevelg + (float)(lodFrac * (double)texelNextLevelg);
      texelOut[2] = oneMinusLodFrac * texelBaseLevelb + (float)(lodFrac * (double)texelNextLevelb);
      return;
    }
  }
  else {
    baseLevel = 0;
    sampler[10] = 0;
  }
  ((double (*)())_InterpreterTextureSamplerSampleTexel2DFromLevel)(sampler,textureUnit,baseLevel,texCoord,texelOut,lodBias,scratchF2,scratchF3,scratchF4,scratchF5,
             scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,leftoverStackArg2,
             leftoverStackArg3,leftoverStackArg4);
  return;
}

/* _InterpreterTextureSamplerSampleTexel3D @ 0x97bd3a20 (512 bytes) */
void _InterpreterTextureSamplerSampleTexel3D(int *sampler,int textureUnit,undefined4 unusedArg3,undefined4 texCoord,float *texelOut,double lodBias,double scratchF2,double scratchF3,double scratchF4,double scratchF5,double scratchF6,double scratchF7,double scratchF8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12)
{
  double lodFrac;
  double clampedLod;
  double lambda;
  float oneMinusLodFrac;
  int *textureObject;
  uint baseLevel;
  double levelSampleResult;
  double leftoverStackArg0;
  double leftoverStackArg1;
  double leftoverStackArg2;
  double leftoverStackArg3;
  float texelBaseLevelr;
  float texelBaseLevelg;
  float texelBaseLevelb;
  float texelBaseLevela;
  float texelNextLevelr;
  float texelNextLevelg;
  float texelNextLevelb;
  float texelNextLevela;
  longlong intCastScratchA;
  longlong intCastScratchB;
  float lodBiasedClamped;
  
  textureObject = *(int **)(*sampler + textureUnit * 4);
  if ((uint)(*(ushort *)(*textureObject + 0x16) - 0x2700) < 4) {
    sampler[10] = 1;
    lambda = (double)((double (*)())_InterpreterTextureSamplerCalculateLambda3D)(sampler,texCoord,textureUnit,lodBias,scratchF2,scratchF3,scratchF4,scratchF5,
                               scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,
                               leftoverStackArg2,leftoverStackArg3);
    lodBiasedClamped = (float)((double)(float)(lambda + (double)GH_U2F((unsigned int)(textureObject[0x10]))) + lodBias);
    if (lodBiasedClamped < GH_U2F((unsigned int)(textureObject[0xc]))) {
      lodBiasedClamped = GH_U2F((unsigned int)(textureObject[0xc]));
    }
    lodBias = (double)lodBiasedClamped;
    clampedLod = lodBias;
    if ((double)GH_U2F((unsigned int)(textureObject[8])) < lodBias) {
      clampedLod = (double)GH_U2F((unsigned int)(textureObject[8]));
    }
    if (DOUBLE_97c30a78 <= clampedLod) {
      intCastScratchB = (longlong)(int)(clampedLod - DOUBLE_97c30a78);
      baseLevel = (int)(clampedLod - DOUBLE_97c30a78) ^ 0x80000000;
    }
    else {
      baseLevel = (uint)(int)clampedLod;
      intCastScratchA = (longlong)(int)baseLevel;
    }
    if (1 < *(ushort *)(*textureObject + 0x16) - 0x2700) {
      levelSampleResult = (double)((double (*)())_InterpreterTextureSamplerSampleTexel3DFromLevel)(sampler,textureUnit,baseLevel,texCoord,&texelBaseLevelr,lodBias,scratchF2,
                                       scratchF3,scratchF4,scratchF5,scratchF6,scratchF7,scratchF8,
                                       leftoverStackArg0,leftoverStackArg1,leftoverStackArg2);
      ((double (*)())_InterpreterTextureSamplerSampleTexel3DFromLevel)(sampler,textureUnit,baseLevel + 1,texCoord,&texelNextLevelr,levelSampleResult,scratchF2,scratchF3,scratchF4,
                 scratchF5,scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,
                 leftoverStackArg2);
      lodFrac = (double)(float)(clampedLod - (double)(float)((double)CONCAT44(0x43300000,baseLevel) -
                                                     DOUBLE_97c30a68));
      oneMinusLodFrac = (float)(DOUBLE_97c30a60 - lodFrac);
      *texelOut = oneMinusLodFrac * texelBaseLevelr + (float)(lodFrac * (double)texelNextLevelr);
      texelOut[3] = oneMinusLodFrac * texelBaseLevela + (float)(lodFrac * (double)texelNextLevela);
      texelOut[1] = oneMinusLodFrac * texelBaseLevelg + (float)(lodFrac * (double)texelNextLevelg);
      texelOut[2] = oneMinusLodFrac * texelBaseLevelb + (float)(lodFrac * (double)texelNextLevelb);
      return;
    }
  }
  else {
    baseLevel = 0;
    sampler[10] = 0;
  }
  ((double (*)())_InterpreterTextureSamplerSampleTexel3DFromLevel)(sampler,textureUnit,baseLevel,texCoord,texelOut,lodBias,scratchF2,scratchF3,scratchF4,scratchF5,
             scratchF6,scratchF7,scratchF8,leftoverStackArg0,leftoverStackArg1,leftoverStackArg2);
  return;
}

/* _InterpreterTextureSamplerWrapCoordinate @ 0x97bd3c28 (528 bytes) */
int _InterpreterTextureSamplerWrapCoordinate(sampler, texelCoord)
  int sampler;
  uint *texelCoord;
{
  uint clampLimitR;
  uint clampLimitT;
  uint wrappedR;
  uint wrappedT;
  uint wrappedS;
  int textureState;
  uint clampLimitS;
  int levelRecord;
  ushort wrapModeS;
  ushort wrapModeR;
  ushort wrapModeT;
  
  levelRecord = *(int *)(sampler + 8);
  textureState = **(int **)(sampler + 4);
  wrapModeS = *(ushort *)(textureState + 0x10);
  wrapModeT = *(ushort *)(textureState + 0x12);
  wrapModeR = *(ushort *)(textureState + 0x14);
  if ((*(short *)(textureState + 0x16) == 0x2600) || (*(short *)(textureState + 0x16) == 0x2700)) {
    if (wrapModeS == 0x2900) {
      wrapModeS = 0x812f;
    }
    if (wrapModeT == 0x2900) {
      wrapModeT = 0x812f;
    }
    if (wrapModeR == 0x2900) {
      wrapModeR = 0x812f;
    }
  }
  if (wrapModeS == 0x2901) {
    wrappedS = *texelCoord & *(uint *)(levelRecord + 0x40);
loopStoreTexelCoord:
    *texelCoord = wrappedS;
  }
  else {
    if (wrapModeS < 0x2902) {
      if (wrapModeS != 0x2900) goto checkWrapModeT;
loopSetWrappedS:
      wrappedS = *texelCoord;
      if ((int)wrappedS < 0) {
loopSetWrappedS2:
        wrappedS = 0;
        goto loopStoreTexelCoord;
      }
      clampLimitS = *(uint *)(levelRecord + 0x80);
    }
    else {
      if (wrapModeS == 0x812d) goto loopSetWrappedS;
      if (wrapModeS != 0x812f) goto checkWrapModeT;
      wrappedS = *texelCoord;
      if ((int)wrappedS < 0) goto loopSetWrappedS2;
      clampLimitS = *(uint *)(levelRecord + 0x30);
    }
    if (clampLimitS < wrappedS) {
      *texelCoord = clampLimitS;
    }
  }
checkWrapModeT:
  if (wrapModeT == 0x2901) {
    wrappedT = texelCoord[1] & *(uint *)(levelRecord + 0x44);
loopStoreTexelCoord2:
    texelCoord[1] = wrappedT;
  }
  else {
    if (wrapModeT < 0x2902) {
      if (wrapModeT != 0x2900) goto checkWrapModeR;
loopSetWrappedT:
      wrappedT = texelCoord[1];
      if ((int)wrappedT < 0) {
loopSetWrappedT2:
        wrappedT = 0;
        goto loopStoreTexelCoord2;
      }
      clampLimitT = *(uint *)(levelRecord + 0x84);
    }
    else {
      if (wrapModeT == 0x812d) goto loopSetWrappedT;
      if (wrapModeT != 0x812f) goto checkWrapModeR;
      wrappedT = texelCoord[1];
      if ((int)wrappedT < 0) goto loopSetWrappedT2;
      clampLimitT = *(uint *)(levelRecord + 0x34);
    }
    if (clampLimitT < wrappedT) {
      texelCoord[1] = clampLimitT;
    }
  }
checkWrapModeR:
  if (wrapModeR == 0x2901) {
    wrappedR = texelCoord[2] & *(uint *)(levelRecord + 0x48);
    goto storeTexelCoord;
  }
  if (wrapModeR < 0x2902) {
    if (wrapModeR != 0x2900) {
      return (int)sampler;
    }
loopSetWrappedR:
    wrappedR = texelCoord[2];
    if (-1 < (int)wrappedR) {
      clampLimitR = *(uint *)(levelRecord + 0x88);
loopCheckClampLimitR:
      if (clampLimitR < wrappedR) {
        texelCoord[2] = clampLimitR;
        return (int)sampler;
      }
      return (int)sampler;
    }
  }
  else {
    if (wrapModeR == 0x812d) goto loopSetWrappedR;
    if (wrapModeR != 0x812f) {
      return (int)sampler;
    }
    wrappedR = texelCoord[2];
    if (-1 < (int)wrappedR) {
      clampLimitR = *(uint *)(levelRecord + 0x38);
      goto loopCheckClampLimitR;
    }
  }
  wrappedR = 0;
storeTexelCoord:
  texelCoord[2] = wrappedR;
  return (int)sampler;
}

/* _InterpreterTextureSamplerCalculateLambda1D @ 0x97bd3e38 (276 bytes) */
double _InterpreterTextureSamplerCalculateLambda1D(int *sampler,float *texCoord,int textureUnit,double unusedFloatArg1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12)
{
  float dsdy;
  float dsdx;
  float maxGradientLength;
  double lambda;
  float q;
  float neighbourXQ;
  float neighbourYQ;
  float coordS;
  float neighbourXS;
  float neighbourYS;
  float baseWidth;
  int neighbourY;
  int neighbourX;
  double gradientLengthX;
  double gradientLengthY;
  
  q = texCoord[3];
  neighbourX = textureUnit * 0x10 + sampler[3];
  neighbourXQ = *(float *)(neighbourX + 0x4c);
  neighbourY = textureUnit * 0x10 + sampler[3] + 0xc0;
  neighbourYQ = *(float *)(neighbourY + 0x4c);
  coordS = *texCoord;
  neighbourXS = *(float *)(neighbourX + 0x40);
  neighbourYS = *(float *)(neighbourY + 0x40);
  baseWidth = *(float *)(*(int *)(textureUnit * 4 + *sampler) + 0x120);
  dsdx = -((coordS - neighbourXS) * (float)(DOUBLE_97c30a60 / (double)(q - neighbourXQ)) -
           (coordS + neighbourXS) * (float)(DOUBLE_97c30a60 / (double)(q + neighbourXQ))) * baseWidth;
  dsdy = -((coordS - neighbourYS) * (float)(DOUBLE_97c30a60 / (double)(q - neighbourYQ)) -
           (coordS + neighbourYS) * (float)(DOUBLE_97c30a60 / (double)(q + neighbourYQ))) * baseWidth;
  gradientLengthX = _sqrt((double)(dsdx * dsdx));
  gradientLengthY = _sqrt((double)(dsdy * dsdy));
  maxGradientLength = (float)gradientLengthY;
  if ((float)gradientLengthY < (float)gradientLengthX) {
    maxGradientLength = (float)gradientLengthX;
  }
  lambda = _log2((double)(maxGradientLength * GH_U2F((unsigned int)(sampler[4]))));
  return (double)(float)lambda;
}

/* _InterpreterTextureSamplerCalculateLambda2D @ 0x97bd3f4c (348 bytes) */
double _InterpreterTextureSamplerCalculateLambda2D(int *sampler,float *texCoord,int textureUnit,double unusedFloatArg1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12)
{
  float dtdy;
  float dsdy;
  float invQMinusY;
  float maxGradientLength;
  float dsdx;
  float invQPlusX;
  double lambda;
  float invQMinusX;
  float invQPlusY;
  float q;
  float coordS;
  float coordT;
  float baseHeight;
  float baseWidth;
  float dtdx;
  int textureObject;
  int neighbourX;
  int neighbourY;
  double gradientLengthX;
  double gradientLengthY;
  
  q = texCoord[3];
  neighbourX = textureUnit * 0x10 + sampler[3];
  neighbourY = textureUnit * 0x10 + sampler[3] + 0xc0;
  coordS = *texCoord;
  coordT = texCoord[1];
  textureObject = *(int *)(textureUnit * 4 + *sampler);
  baseHeight = *(float *)(textureObject + 0x124);
  baseWidth = *(float *)(textureObject + 0x120);
  invQPlusX = (float)(DOUBLE_97c30a60 / (double)(q + *(float *)(neighbourX + 0x4c)));
  invQMinusX = (float)(DOUBLE_97c30a60 / (double)(q - *(float *)(neighbourX + 0x4c)));
  invQPlusY = (float)(DOUBLE_97c30a60 / (double)(q + *(float *)(neighbourY + 0x4c)));
  invQMinusY = (float)(DOUBLE_97c30a60 / (double)(q - *(float *)(neighbourY + 0x4c)));
  dtdx = -((coordT - *(float *)(neighbourX + 0x44)) * invQMinusX -
           (coordT + *(float *)(neighbourX + 0x44)) * invQPlusX) * baseHeight;
  dsdx = -((coordS - *(float *)(neighbourX + 0x40)) * invQMinusX -
           (coordS + *(float *)(neighbourX + 0x40)) * invQPlusX) * baseWidth;
  dsdy = -((coordS - *(float *)(neighbourY + 0x40)) * invQMinusY -
           (coordS + *(float *)(neighbourY + 0x40)) * invQPlusY) * baseWidth;
  dtdy = -((coordT - *(float *)(neighbourY + 0x44)) * invQMinusY -
           (coordT + *(float *)(neighbourY + 0x44)) * invQPlusY) * baseHeight;
  gradientLengthX = _sqrt((double)(dsdx * dsdx + dtdx * dtdx));
  gradientLengthY = _sqrt((double)(dsdy * dsdy + dtdy * dtdy));
  maxGradientLength = (float)gradientLengthY;
  if ((float)gradientLengthY < (float)gradientLengthX) {
    maxGradientLength = (float)gradientLengthX;
  }
  lambda = _log2((double)(maxGradientLength * GH_U2F((unsigned int)(sampler[4]))));
  return (double)(float)lambda;
}

/* _InterpreterTextureSamplerCalculateLambda3D @ 0x97bd40a8 (360 bytes) */
double _InterpreterTextureSamplerCalculateLambda3D(int *sampler,float *texCoord,int textureUnit,double unusedFloatArg1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12)
{
  float drdxSquared;
  float invQMinusY;
  float dsdy;
  float dsdx;
  float maxGradientLength;
  float dtdy;
  float invQPlusX;
  double lambda;
  float invQMinusX;
  float invQPlusY;
  float q;
  float coordS;
  float coordT;
  float dtdx;
  float drdx;
  int textureObject;
  int neighbourX;
  int neighbourY;
  double gradientLengthX;
  double gradientLengthY;
  
  q = texCoord[3];
  neighbourX = textureUnit * 0x10 + sampler[3];
  neighbourY = textureUnit * 0x10 + sampler[3] + 0xc0;
  coordS = *texCoord;
  coordT = texCoord[1];
  textureObject = *(int *)(textureUnit * 4 + *sampler);
  invQPlusX = (float)(DOUBLE_97c30a60 / (double)(q + *(float *)(neighbourX + 0x4c)));
  invQMinusX = (float)(DOUBLE_97c30a60 / (double)(q - *(float *)(neighbourX + 0x4c)));
  invQPlusY = (float)(DOUBLE_97c30a60 / (double)(q + *(float *)(neighbourY + 0x4c)));
  invQMinusY = (float)(DOUBLE_97c30a60 / (double)(q - *(float *)(neighbourY + 0x4c)));
  dtdx = -((coordT - *(float *)(neighbourX + 0x44)) * invQMinusX -
           (coordT + *(float *)(neighbourX + 0x44)) * invQPlusX) * *(float *)(textureObject + 0x124);
  drdx = -((texCoord[2] - *(float *)(neighbourX + 0x48)) * invQMinusX -
           (texCoord[2] + *(float *)(neighbourX + 0x48)) * invQPlusX) * *(float *)(textureObject + 0x128);
  dsdx = -((coordS - *(float *)(neighbourX + 0x40)) * invQMinusX -
           (coordS + *(float *)(neighbourX + 0x40)) * invQPlusX) * *(float *)(textureObject + 0x120);
  drdxSquared = drdx * drdx;
  dtdy = -((coordT - *(float *)(neighbourY + 0x44)) * invQMinusY -
           (coordT + *(float *)(neighbourY + 0x44)) * invQPlusY) * *(float *)(textureObject + 0x124);
  dsdy = -((coordS - *(float *)(neighbourY + 0x40)) * invQMinusY -
           (coordS + *(float *)(neighbourY + 0x40)) * invQPlusY) * *(float *)(textureObject + 0x120);
  gradientLengthX = _sqrt((double)(dsdx * dsdx + dtdx * dtdx + drdxSquared));
  gradientLengthY = _sqrt((double)(dsdy * dsdy + dtdy * dtdy + drdxSquared));
  maxGradientLength = (float)gradientLengthY;
  if ((float)gradientLengthY < (float)gradientLengthX) {
    maxGradientLength = (float)gradientLengthX;
  }
  lambda = _log2((double)(maxGradientLength * GH_U2F((unsigned int)(sampler[4]))));
  return (double)(float)lambda;
}

/* _InterpreterTextureSamplerSampleTexel1DFromLevel @ 0x97bd4210 (876 bytes) */
double _InterpreterTextureSamplerSampleTexel1DFromLevel(int *sampler,uint textureUnit,int level,float *texCoord,float *texelOut,double scratchF1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11)
{
  int linearRecordIndex;
  int linearTexelData;
  int nearestRecordIndex;
  double loadTexelResult;
  double oneConst;
  float weightL;
  double floorResult;
  bool isLinearFilterCode;
  float coordS;
  float levelWidthF;
  ushort minFilter;
  int textureState;
  int *textureObject;
  float *levelInfo;
  int nearestTexelData;
  double scaledR;
  double fracS;
  double scaledT;
  uint texelCoordS;
  int texelCoordT;
  int texelCoordR;
  longlong intCastScratch;
  float texelHr;
  float texelHg;
  float texelHb;
  float texelHa;
  float texelLr;
  float texelLg;
  float texelLb;
  float texelLa;
  uint sampleCoordS;
  int sampleCoordT;
  int sampleCoordR;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  if (7 < textureUnit) {
    textureUnit = 7;
  }
  textureObject = *(int **)(*sampler + textureUnit * 4);
  if (textureObject == (int *)0x0) {
    return scratchF1;
  }
  sampler[1] = (int)textureObject;
  levelInfo = (float *)(textureObject + level * 0x34 + 0x48);
  sampler[2] = (int)levelInfo;
  if (sampler[8] == 0) {
    coordS = *texCoord;
  }
  else {
    coordS = *texCoord / texCoord[3];
  }
  textureState = *textureObject;
  minFilter = *(ushort *)(textureState + 0x16);
  if (minFilter == 0x2700) {
loopCheckTextureState:
    if (*(short *)(textureState + 0x10) == -0x7ed3) {
      levelWidthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
      nearestRecordIndex = level * 0x34 + 100;
      nearestTexelData = textureObject[level * 0x34 + 0x71];
    }
    else {
      levelWidthF = *levelInfo;
      nearestRecordIndex = level * 0x34 + 0x50;
      nearestTexelData = textureObject[level * 0x34 + 0x70];
    }
    texelCoordS = (uint)(int)(coordS * levelWidthF);   /* #236: the stock converts with a plain signed fctiwz (0x97bd432c); (uint)float is a 2^31-split conversion */
    intCastScratch = 0;
    texelCoordT = 0;
    texelCoordR = 0;
    ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&texelCoordS);
    loadTexelResult = (double)((int (*)())_InterpreterTextureSamplerLoadTexel1D)(sampler,nearestTexelData,textureObject + nearestRecordIndex,&texelCoordS,texelOut);
    return loadTexelResult;
  }
  if (minFilter < 0x2701) {
    if (minFilter == 0x2600) goto loopCheckTextureState;
    isLinearFilterCode = minFilter == 0x2601;
loopCheckIsLinearFilterCode:
    if (!isLinearFilterCode) {
      return scratchF1;
    }
  }
  else {
    if (minFilter == 0x2702) goto loopCheckTextureState;
    if (0x2701 < minFilter) {
      isLinearFilterCode = minFilter == 0x2703;
      goto loopCheckIsLinearFilterCode;
    }
  }
  if (*(short *)(textureState + 0x10) == -0x7ed3) {
    levelWidthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
    linearTexelData = textureObject[level * 0x34 + 0x71];
  }
  else {
    if (*(short *)(textureState + 0x10) != 0x2900) {
      levelWidthF = *levelInfo;
      linearRecordIndex = level * 0x34 + 0x50;
      linearTexelData = textureObject[level * 0x34 + 0x70];
      goto setCoordS;
    }
    levelWidthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
    linearTexelData = textureObject[level * 0x34 + 0x72];
  }
  linearRecordIndex = level * 0x34 + 100;
setCoordS:
  coordS = (float)((double)(coordS * levelWidthF) + DOUBLE_97c30a88);
  scaledT = DOUBLE_97c30a88 + 0.0;
  scaledR = DOUBLE_97c30a88 + 0.0;
  floorResult = _floor((double)coordS);
  texelCoordS = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)texelCoordS;
  floorResult = _floor((double)(float)scaledT);
  texelCoordT = (int)floorResult;
  intCastScratch = (longlong)texelCoordT;
  floorResult = _floor((double)(float)scaledR);
  oneConst = DOUBLE_97c30a60;
  i2dHi1 = 0x43300000;
  texelCoordR = (int)floorResult;
  intCastScratch = (longlong)texelCoordR;
  i2dLo1 = texelCoordS ^ 0x80000000;
  sampleCoordS = texelCoordS;
  sampleCoordT = texelCoordT;
  fracS = (double)(coordS - (float)((double)CONCAT44(0x43300000,i2dLo1) - DOUBLE_97c30a58));
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel1D)(sampler,linearTexelData,textureObject + linearRecordIndex,&sampleCoordS,&texelHr);
  sampleCoordS = texelCoordS - 1;
  weightL = (float)(oneConst - fracS);
  sampleCoordT = texelCoordT;
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  loadTexelResult = (double)((int (*)())_InterpreterTextureSamplerLoadTexel1D)(sampler,linearTexelData,textureObject + linearRecordIndex,&sampleCoordS,&texelLr);
  *texelOut = GH_FMADDS((float)fracS,texelHr,weightL * texelLr);   /* #244: stock fmuls + fmadds */
  texelOut[3] = GH_FMADDS((float)fracS,texelHa,weightL * texelLa);   /* #244: stock fmuls + fmadds */
  texelOut[1] = GH_FMADDS((float)fracS,texelHg,weightL * texelLg);   /* #244: stock fmuls + fmadds */
  texelOut[2] = GH_FMADDS((float)fracS,texelHb,weightL * texelLb);   /* #244: stock fmuls + fmadds */
  return loadTexelResult;
}

/* _InterpreterTextureSamplerSampleTexel2DFromLevel @ 0x97bd457c (1196 bytes) */
double _InterpreterTextureSamplerSampleTexel2DFromLevel(int *sampler,uint textureUnit,int level,float *texCoord,float *texelOut,double scratchF1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  int linearRecordIndex;
  int linearTexelData;
  int nearestRecordIndex;
  double loadTexelResult;
  float linearWidthF;
  float nearestWidthF;
  float weightHH;
  float weightLH;
  float linearHeightF;
  float nearestHeightF;
  double floorResult;
  double floorResult2;
  bool isLinearFilterCode;
  float coordS;
  float coordT;
  float weightHL;
  float weightLL;
  ushort minFilter;
  int *textureObject;
  int textureState;
  float *levelInfo;
  int nearestTexelData;
  double scaledR;
  double fracT;
  double fracS;
  uint texelCoordS;
  uint texelCoordT;
  int texelCoordR;
  longlong intCastScratch;
  float texelHHr;
  float texelHHg;
  float texelHHb;
  float texelHHa;
  float texelHLr;
  float texelHLg;
  float texelHLb;
  float texelHLa;
  float texelLHr;
  float texelLHg;
  float texelLHb;
  float texelLHa;
  float texelLLr;
  float texelLLg;
  float texelLLb;
  float texelLLa;
  uint sampleCoordS;
  uint sampleCoordT;
  int sampleCoordR;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  if (7 < textureUnit) {
    textureUnit = 7;
  }
  textureObject = *(int **)(*sampler + textureUnit * 4);
  if (textureObject == (int *)0x0) {
    return scratchF1;
  }
  sampler[1] = (int)textureObject;
  levelInfo = (float *)(textureObject + level * 0x34 + 0x48);
  sampler[2] = (int)levelInfo;
  if (sampler[8] == 0) {
    coordT = texCoord[1];
    coordS = *texCoord;
  }
  else {
    coordT = texCoord[1] / texCoord[3];
    coordS = *texCoord / texCoord[3];
  }
  textureState = *textureObject;
  minFilter = *(ushort *)(textureState + 0x16);
  if (minFilter == 0x2700) {
loopCheckTextureState:
    if ((*(short *)(textureState + 0x10) == -0x7ed3) || (*(short *)(textureState + 0x12) == -0x7ed3)) {
      nearestWidthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
      nearestRecordIndex = level * 0x34 + 100;
      nearestTexelData = textureObject[level * 0x34 + 0x71];
      nearestHeightF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5d]));
    }
    else {
      nearestWidthF = *levelInfo;
      nearestRecordIndex = level * 0x34 + 0x50;
      nearestTexelData = textureObject[level * 0x34 + 0x70];
      nearestHeightF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x49]));
    }
    texelCoordS = (uint)(int)(coordS * nearestWidthF);   /* #236: plain signed fctiwz in the stock (0x97bd46c4) */
    texelCoordT = (uint)(int)(coordT * nearestHeightF);
    intCastScratch = 0;
    texelCoordR = 0;
    ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&texelCoordS);
    loadTexelResult = (double)((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,nearestTexelData,textureObject + nearestRecordIndex,&texelCoordS,texelOut);
    return loadTexelResult;
  }
  if (minFilter < 0x2701) {
    if (minFilter == 0x2600) goto loopCheckTextureState;
    isLinearFilterCode = minFilter == 0x2601;
loopCheckIsLinearFilterCode:
    if (!isLinearFilterCode) {
      return scratchF1;
    }
  }
  else {
    if (minFilter == 0x2702) goto loopCheckTextureState;
    if (0x2701 < minFilter) {
      isLinearFilterCode = minFilter == 0x2703;
      goto loopCheckIsLinearFilterCode;
    }
  }
  if ((*(short *)(textureState + 0x10) == -0x7ed3) || (*(short *)(textureState + 0x12) == -0x7ed3)) {
    linearWidthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
    linearTexelData = textureObject[level * 0x34 + 0x71];
  }
  else {
    if ((*(short *)(textureState + 0x10) != 0x2900) && (*(short *)(textureState + 0x12) != 0x2900)) {
      linearWidthF = *levelInfo;
      linearRecordIndex = level * 0x34 + 0x50;
      linearTexelData = textureObject[level * 0x34 + 0x70];
      linearHeightF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x49]));
      goto setTextureObject;
    }
    linearWidthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
    linearTexelData = textureObject[level * 0x34 + 0x72];
  }
  linearRecordIndex = level * 0x34 + 100;
  linearHeightF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5d]));
setTextureObject:
  textureObject = textureObject + linearRecordIndex;
  coordS = (float)((double)(coordS * linearWidthF) + DOUBLE_97c30a88);
  scaledR = DOUBLE_97c30a88 + 0.0;
  coordT = (float)((double)(coordT * linearHeightF) + DOUBLE_97c30a88);
  floorResult = _floor((double)coordS);
  texelCoordS = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)texelCoordS;
  floorResult = _floor((double)coordT);
  texelCoordT = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)texelCoordT;
  floorResult2 = _floor((double)(float)scaledR);
  i2dHi1 = 0x43300000;
  i2dLo1 = texelCoordT ^ 0x80000000;
  sampleCoordT = texelCoordT;
  sampleCoordS = texelCoordS;
  fracS = (double)(coordS - (float)((double)CONCAT44(0x43300000,texelCoordS ^ 0x80000000) -
                                   DOUBLE_97c30a58));
  fracT = (double)(coordT - (float)((double)CONCAT44(0x43300000,i2dLo1) - DOUBLE_97c30a58));
  texelCoordR = (int)floorResult2;
  intCastScratch = (longlong)texelCoordR;
  weightHH = (float)(fracS * fracT);
  weightLH = (float)((double)(float)(DOUBLE_97c30a60 - fracS) * fracT);
  weightHL = (float)(fracS * (double)(float)(DOUBLE_97c30a60 - fracT));
  weightLL = (float)((double)(float)(DOUBLE_97c30a60 - fracS) *
                 (double)(float)(DOUBLE_97c30a60 - fracT));
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelHHr);
  sampleCoordS = texelCoordS;
  sampleCoordT = texelCoordT - 1;
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelHLr);
  sampleCoordS = texelCoordS - 1;
  sampleCoordT = texelCoordT - 1;
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelLLr);
  sampleCoordS = texelCoordS - 1;
  sampleCoordT = texelCoordT;
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  loadTexelResult = (double)((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelLHr);
  *texelOut = weightLL * texelLLr + (weightLH * texelLHr + (weightHH * texelHHr + weightHL * texelHLr));
  texelOut[3] = weightLL * texelLLa + (weightLH * texelLHa + (weightHH * texelHHa + weightHL * texelHLa));
  texelOut[1] = weightLL * texelLLg + (weightLH * texelLHg + (weightHH * texelHHg + weightHL * texelHLg));
  texelOut[2] = weightLL * texelLLb + (weightLH * texelLHb + (weightHH * texelHHb + weightHL * texelHLb));
  return loadTexelResult;
}

/* _InterpreterTextureSamplerSampleTexel3DFromLevel @ 0x97bd4a28 (1768 bytes) */
double _InterpreterTextureSamplerSampleTexel3DFromLevel(int *sampler,uint textureUnit,int level,float *texCoord,float *texelOut,double scratchF1,double unusedFloatArg2,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11)
{
  float weightHHL;
  float scaledS;
  float levelWidth;
  float scaledR;
  float scaledT;
  float nearestDepthF;
  float nearestWidthF;
  int linearRecordIndex;
  int linearTexelData;
  int nearestRecordIndex;
  double fracR;
  float floatValue;
  float linearHeightF;
  double floorResult;
  bool isLinearFilterCode;
  float weightLHH;
  float weightLLL;
  float weightLLH;
  float weightHLL;
  float weightHLH;
  float weightHHH;
  float weightLHL;
  ushort minFilter;
  int textureState;
  int *textureObject;
  float *levelInfo;
  int nearestTexelData;
  double interpreterTextureSamplerLoadTexel3DResult;
  double fracT;
  double weight2dLH;
  double fracS;
  double weight2dHL;
  double oneMinusFracR;
  double weight2dLL;
  float coordS;
  float coordT;
  float coordR;
  uint texelCoordS;
  uint texelCoordT;
  uint texelCoordR;
  longlong intCastScratch;
  float texelHHHr;
  float texelHHHg;
  float texelHHHb;
  float texelHHHa;
  float texelHLHr;
  float texelHLHg;
  float texelHLHb;
  float texelHLHa;
  float texelLHHr;
  float texelLHHg;
  float texelLHHb;
  float texelLHHa;
  float texelLLHr;
  float texelLLHg;
  float texelLLHb;
  float texelLLHa;
  float texelHHLr;
  float texelHHLg;
  float texelHHLb;
  float texelHHLa;
  float texelHLLr;
  float texelHLLg;
  float texelHLLb;
  float texelHLLa;
  float texelLHLr;
  float texelLHLg;
  float texelLHLb;
  float texelLHLa;
  float texelLLLr;
  float texelLLLg;
  float texelLLLb;
  float texelLLLa;
  uint sampleCoordS;
  uint sampleCoordT;
  uint sampleCoordR;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  if (7 < textureUnit) {
    textureUnit = 7;
  }
  textureObject = *(int **)(*sampler + textureUnit * 4);
  if (textureObject == (int *)0x0) {
    return scratchF1;
  }
  sampler[1] = (int)textureObject;
  levelInfo = (float *)(textureObject + level * 0x34 + 0x48);
  sampler[2] = (int)levelInfo;
  if (sampler[8] == 0) {
    coordR = texCoord[2];
    coordS = *texCoord;
    coordT = texCoord[1];
  }
  else {
    coordT = texCoord[3];
    coordS = *texCoord / coordT;
    coordR = texCoord[2] / coordT;
    coordT = texCoord[1] / coordT;
  }
  textureState = *textureObject;
  minFilter = *(ushort *)(textureState + 0x16);
  if (minFilter == 0x2700) {
loopCheckTextureState:
    if (((*(short *)(textureState + 0x10) == -0x7ed3) || (*(short *)(textureState + 0x12) == -0x7ed3)) ||
       (*(short *)(textureState + 0x14) == -0x7ed3)) {
      nearestWidthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
      nearestRecordIndex = level * 0x34 + 100;
      nearestTexelData = textureObject[level * 0x34 + 0x71];
      floatValue = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5d]));
      nearestDepthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5e]));
    }
    else {
      nearestWidthF = *levelInfo;
      nearestRecordIndex = level * 0x34 + 0x50;
      nearestTexelData = textureObject[level * 0x34 + 0x70];
      floatValue = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x49]));
      nearestDepthF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x4a]));
    }
    texelCoordS = (uint)(int)(coordS * nearestWidthF);
    texelCoordT = (uint)(int)(coordT * floatValue);
    texelCoordR = (uint)(int)(coordR * nearestDepthF);
    intCastScratch = (longlong)(int)texelCoordR;
    ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&texelCoordS);
    interpreterTextureSamplerLoadTexel3DResult = (double)((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,nearestTexelData,textureObject + nearestRecordIndex,&texelCoordS,texelOut);
    return interpreterTextureSamplerLoadTexel3DResult;
  }
  if (minFilter < 0x2701) {
    if (minFilter == 0x2600) goto loopCheckTextureState;
    isLinearFilterCode = minFilter == 0x2601;
loopCheckIsLinearFilterCode:
    if (!isLinearFilterCode) {
      return scratchF1;
    }
  }
  else {
    if (minFilter == 0x2702) goto loopCheckTextureState;
    if (0x2701 < minFilter) {
      isLinearFilterCode = minFilter == 0x2703;
      goto loopCheckIsLinearFilterCode;
    }
  }
  if (((*(short *)(textureState + 0x10) == -0x7ed3) || (*(short *)(textureState + 0x12) == -0x7ed3)) ||
     (*(short *)(textureState + 0x14) == -0x7ed3)) {
    levelWidth = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
    linearTexelData = textureObject[level * 0x34 + 0x71];
  }
  else {
    if (((*(short *)(textureState + 0x10) != 0x2900) && (*(short *)(textureState + 0x12) != 0x2900)) &&
       (*(short *)(textureState + 0x14) != 0x2900)) {
      levelWidth = *levelInfo;
      linearRecordIndex = level * 0x34 + 0x50;
      linearTexelData = textureObject[level * 0x34 + 0x70];
      linearHeightF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x49]));
      floatValue = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x4a]));
      goto setTextureObject;
    }
    levelWidth = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5c]));
    linearTexelData = textureObject[level * 0x34 + 0x72];
  }
  linearRecordIndex = level * 0x34 + 100;
  linearHeightF = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5d]));
  floatValue = GH_U2F((unsigned int)(textureObject[level * 0x34 + 0x5e]));
setTextureObject:
  textureObject = textureObject + linearRecordIndex;
  scaledS = (float)((double)(coordS * levelWidth) + DOUBLE_97c30a88);
  scaledT = (float)((double)(coordT * linearHeightF) + DOUBLE_97c30a88);
  scaledR = (float)((double)(coordR * floatValue) + DOUBLE_97c30a88);
  floorResult = _floor((double)scaledS);
  texelCoordS = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)texelCoordS;
  floorResult = _floor((double)scaledT);
  texelCoordT = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)texelCoordT;
  floorResult = _floor((double)scaledR);
  texelCoordR = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)texelCoordR;
  i2dHi1 = 0x43300000;
  i2dLo1 = texelCoordR ^ 0x80000000;
  sampleCoordT = texelCoordT;
  fracS = (double)(scaledS - (float)((double)CONCAT44(0x43300000,texelCoordS ^ 0x80000000) -
                                   DOUBLE_97c30a58));
  sampleCoordS = texelCoordS;
  fracT = (double)(scaledT - (float)((double)CONCAT44(0x43300000,texelCoordT ^ 0x80000000) -
                                   DOUBLE_97c30a58));
  fracR = (double)(scaledR - (float)((double)CONCAT44(0x43300000,i2dLo1) - DOUBLE_97c30a58));
  oneMinusFracR = (double)(float)(DOUBLE_97c30a60 - fracR);
  weight2dHL = (double)(float)(fracS * (double)(float)(DOUBLE_97c30a60 - fracT));
  weight2dLH = (double)(float)((double)(float)(DOUBLE_97c30a60 - fracS) * fracT);
  weight2dLL = (double)(float)((double)(float)(DOUBLE_97c30a60 - fracS) *
                          (double)(float)(DOUBLE_97c30a60 - fracT));
  weightHHL = (float)((double)(float)(fracS * fracT) * oneMinusFracR);
  weightLHL = (float)(weight2dLH * oneMinusFracR);
  weightHHH = (float)((double)(float)(fracS * fracT) * fracR);
  weightLHH = (float)(weight2dLH * fracR);
  weightLLL = (float)(weight2dLL * oneMinusFracR);
  weightLLH = (float)(weight2dLL * fracR);
  weightHLL = (float)(weight2dHL * oneMinusFracR);
  weightHLH = (float)(weight2dHL * fracR);
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelHHHr);
  sampleCoordS = texelCoordS;
  sampleCoordT = texelCoordT - 1;
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelHLHr);
  sampleCoordS = texelCoordS - 1;
  sampleCoordT = texelCoordT - 1;
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelLLHr);
  sampleCoordS = texelCoordS - 1;
  sampleCoordT = texelCoordT;
  sampleCoordR = texelCoordR;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelLHHr);
  sampleCoordR = texelCoordR - 1;
  sampleCoordS = texelCoordS;
  sampleCoordT = texelCoordT;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelHHLr);
  sampleCoordT = texelCoordT - 1;
  sampleCoordR = texelCoordR - 1;
  sampleCoordS = texelCoordS;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelHLLr);
  sampleCoordS = texelCoordS - 1;
  sampleCoordT = texelCoordT - 1;
  sampleCoordR = texelCoordR - 1;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  ((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelLLLr);
  sampleCoordS = texelCoordS - 1;
  sampleCoordR = texelCoordR - 1;
  sampleCoordT = texelCoordT;
  ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
  interpreterTextureSamplerLoadTexel3DResult = (double)((int (*)())_InterpreterTextureSamplerLoadTexel3D)(sampler,linearTexelData,textureObject,&sampleCoordS,&texelLHLr)
  ;
  *texelOut = weightLLL * texelLLLr +
             (weightLHL * texelLHLr +
             (weightHLL * texelHLLr +
             (weightHHL * texelHHLr +
             (weightLLH * texelLLHr + (weightLHH * texelLHHr + (weightHHH * texelHHHr + weightHLH * texelHLHr))))));
  texelOut[1] = weightLLL * texelLLLg +
               (weightLHL * texelLHLg +
               (weightHLL * texelHLLg +
               (weightHHL * texelHHLg +
               (weightLLH * texelLLHg + (weightLHH * texelLHHg + (weightHHH * texelHHHg + weightHLH * texelHLHg))))));
  texelOut[2] = weightLLL * texelLLLb +
               (weightLHL * texelLHLb +
               (weightHLL * texelHLLb +
               (weightHHL * texelHHLb +
               (weightLLH * texelLLHb + (weightLHH * texelLHHb + (weightHHH * texelHHHb + weightHLH * texelHLHb))))));
  texelOut[3] = weightLLL * texelLLLa +
               (weightLHL * texelLHLa +
               (weightHLL * texelHLLa +
               (weightHHL * texelHHLa +
               (weightLLH * texelLLHa + (weightLHH * texelLHHa + (weightHHH * texelHHHa + weightHLH * texelHLHa))))));
  return interpreterTextureSamplerLoadTexel3DResult;
}

/* _InterpreterTextureSamplerSampleTexelRECTFromLevel @ 0x97bd5110 (1056 bytes) */
int _InterpreterTextureSamplerSampleTexelRECTFromLevel(sampler, textureUnit, level, texCoord, texelOut)
  int *sampler;
  uint textureUnit;
  int level;
  float *texCoord;
  float *texelOut;
{
  int linearTexelData;
  int nearestRecordIndex;
  float weightLH;
  float weightHH;
  double floorResult;
  double floorResult2;
  bool isLinearFilterCode;
  float weightHL;
  float weightLL;
  float scaledS;
  float scaledT;
  ushort minFilter;
  int *textureObject;
  int textureState;
  int *linearRecord;
  int nearestTexelData;
  double scaledR;
  double fracT;
  double fracS;
  uint texelCoordS;
  uint texelCoordT;
  int texelCoordR;
  longlong intCastScratch;
  float texelHHr;
  float texelHHg;
  float texelHHb;
  float texelHHa;
  float texelHLr;
  float texelHLg;
  float texelHLb;
  float texelHLa;
  float texelLHr;
  float texelLHg;
  float texelLHb;
  float texelLHa;
  float texelLLr;
  float texelLLg;
  float texelLLb;
  float texelLLa;
  uint sampleCoordS;
  uint sampleCoordT;
  int sampleCoordR;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  if (7 < textureUnit) {
    textureUnit = 7;
  }
  textureObject = *(int **)(*sampler + textureUnit * 4);
  if (textureObject == (int *)0x0) {
    return;
  }
  sampler[1] = (int)textureObject;
  sampler[2] = (int)(textureObject + level * 0x34 + 0x48);
  textureState = *textureObject;
  minFilter = *(ushort *)(textureState + 0x16);
  if (minFilter == 0x2700) {
loopCheckTextureState:
    if ((*(short *)(textureState + 0x10) == -0x7ed3) || (*(short *)(textureState + 0x12) == -0x7ed3)) {
      nearestRecordIndex = level * 0x34 + 100;
      nearestTexelData = textureObject[level * 0x34 + 0x71];
    }
    else {
      nearestTexelData = textureObject[level * 0x34 + 0x70];
      nearestRecordIndex = level * 0x34 + 0x50;
    }
    texelCoordS = (uint)(int)*texCoord;   /* #236: plain signed fctiwz in the stock (0x97bd5204) */
    texelCoordT = (uint)(int)texCoord[1];
    intCastScratch = 0;
    texelCoordR = 0;
    ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&texelCoordS);
    ((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,nearestTexelData,textureObject + nearestRecordIndex,&texelCoordS,texelOut);
  }
  else {
    if (minFilter < 0x2701) {
      if (minFilter == 0x2600) goto loopCheckTextureState;
      isLinearFilterCode = minFilter == 0x2601;
loopCheckIsLinearFilterCode:
      if (!isLinearFilterCode) {
        return;
      }
    }
    else {
      if (minFilter == 0x2702) goto loopCheckTextureState;
      if (0x2701 < minFilter) {
        isLinearFilterCode = minFilter == 0x2703;
        goto loopCheckIsLinearFilterCode;
      }
    }
    if ((*(short *)(textureState + 0x10) == -0x7ed3) || (*(short *)(textureState + 0x12) == -0x7ed3)) {
      linearRecord = textureObject + level * 0x34 + 100;
      linearTexelData = textureObject[level * 0x34 + 0x71];
    }
    else if ((*(short *)(textureState + 0x10) == 0x2900) || (*(short *)(textureState + 0x12) == 0x2900)) {
      linearRecord = textureObject + level * 0x34 + 100;
      linearTexelData = textureObject[level * 0x34 + 0x72];
    }
    else {
      linearTexelData = textureObject[level * 0x34 + 0x70];
      linearRecord = textureObject + level * 0x34 + 0x50;
    }
    scaledS = (float)((double)*texCoord + DOUBLE_97c30a88);
    scaledR = DOUBLE_97c30a88 + 0.0;
    scaledT = (float)((double)texCoord[1] + DOUBLE_97c30a88);
    floorResult = _floor((double)scaledS);
    texelCoordS = (uint)(int)floorResult;
    intCastScratch = (longlong)(int)texelCoordS;
    floorResult = _floor((double)scaledT);
    texelCoordT = (uint)(int)floorResult;
    intCastScratch = (longlong)(int)texelCoordT;
    floorResult2 = _floor((double)(float)scaledR);
    i2dHi1 = 0x43300000;
    i2dLo1 = texelCoordT ^ 0x80000000;
    sampleCoordT = texelCoordT;
    sampleCoordS = texelCoordS;
    fracS = (double)(scaledS - (float)((double)CONCAT44(0x43300000,texelCoordS ^ 0x80000000) -
                                     DOUBLE_97c30a58));
    fracT = (double)(scaledT - (float)((double)CONCAT44(0x43300000,i2dLo1) - DOUBLE_97c30a58));
    texelCoordR = (int)floorResult2;
    intCastScratch = (longlong)texelCoordR;
    weightHH = (float)(fracS * fracT);
    weightLH = (float)((double)(float)(DOUBLE_97c30a60 - fracS) * fracT);
    weightHL = (float)(fracS * (double)(float)(DOUBLE_97c30a60 - fracT));
    weightLL = (float)((double)(float)(DOUBLE_97c30a60 - fracS) *
                   (double)(float)(DOUBLE_97c30a60 - fracT));
    sampleCoordR = texelCoordR;
    ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
    ((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,linearTexelData,linearRecord,&sampleCoordS,&texelHHr);
    sampleCoordS = texelCoordS;
    sampleCoordT = texelCoordT - 1;
    sampleCoordR = texelCoordR;
    ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
    ((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,linearTexelData,linearRecord,&sampleCoordS,&texelHLr);
    sampleCoordS = texelCoordS - 1;
    sampleCoordT = texelCoordT - 1;
    sampleCoordR = texelCoordR;
    ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
    ((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,linearTexelData,linearRecord,&sampleCoordS,&texelLLr);
    sampleCoordS = texelCoordS - 1;
    sampleCoordT = texelCoordT;
    sampleCoordR = texelCoordR;
    ((int (*)())_InterpreterTextureSamplerWrapCoordinate)(sampler,&sampleCoordS);
    ((int (*)())_InterpreterTextureSamplerLoadTexel2D)(sampler,linearTexelData,linearRecord,&sampleCoordS,&texelLHr);
    *texelOut = weightLL * texelLLr + (weightLH * texelLHr + (weightHH * texelHHr + weightHL * texelHLr));
    texelOut[3] = weightLL * texelLLa + (weightLH * texelLHa + (weightHH * texelHHa + weightHL * texelHLa));
    texelOut[1] = weightLL * texelLLg + (weightLH * texelLHg + (weightHH * texelHHg + weightHL * texelHLg));
    texelOut[2] = weightLL * texelLLb + (weightLH * texelLHb + (weightHH * texelHHb + weightHL * texelHLb));
  }
  return;
}

/* _InterpreterTextureSamplerLoadTexel1D @ 0x97bd5530 (172 bytes) */
int _InterpreterTextureSamplerLoadTexel1D(sampler, texelData, unusedLevelRecord, texelCoord, texelOut)
  int sampler;
  int texelData;
  undefined4 unusedLevelRecord;
  int *texelCoord;
  undefined4 *texelOut;
{
  undefined4 *texelPtr;
  uint texelType;
  
  texelType = *(uint *)(*(int *)(sampler + 4) + 0xae4);
  if (texelType < 0x8368) {
    if (0x8365 < texelType) {
      return (int)sampler;
    }
    if (texelType != 0x1406) {
      if (texelType < 0x1407) {
        if (texelType == 0x1401) {
          return (int)sampler;
        }
      }
      else {
        if (texelType == 0x8033) {
          return (int)sampler;
        }
        if (texelType == 0x8363) {
          return (int)sampler;
        }
      }
    }
  }
  else {
    if (texelType == 0x8815) {
      return (int)sampler;
    }
    if ((0x8815 < texelType) && (texelType - 0x881a < 2)) {
      return (int)sampler;
    }
  }
  texelPtr = (undefined4 *)(texelData + *texelCoord * 0x10);
  *texelOut = *texelPtr;
  texelOut[1] = texelPtr[1];
  texelOut[2] = texelPtr[2];
  texelOut[3] = texelPtr[3];
  return (int)sampler;
}

/* _InterpreterTextureSamplerLoadTexel2D @ 0x97bd55dc (188 bytes) */
int _InterpreterTextureSamplerLoadTexel2D(sampler, texelData, levelRecord, texelCoord, texelOut)
  int sampler;
  int texelData;
  int *levelRecord;
  int *texelCoord;
  undefined4 *texelOut;
{
  undefined4 *texelPtr;
  uint texelType;
  
  texelType = *(uint *)(*(int *)(sampler + 4) + 0xae4);
  if (texelType < 0x8368) {
    if (0x8365 < texelType) {
      return (int)sampler;
    }
    if (texelType != 0x1406) {
      if (texelType < 0x1407) {
        if (texelType == 0x1401) {
          return (int)sampler;
        }
      }
      else {
        if (texelType == 0x8033) {
          return (int)sampler;
        }
        if (texelType == 0x8363) {
          return (int)sampler;
        }
      }
    }
  }
  else {
    if (texelType == 0x8815) {
      return (int)sampler;
    }
    if ((0x8815 < texelType) && (texelType - 0x881a < 2)) {
      return (int)sampler;
    }
  }
  texelPtr = (undefined4 *)(texelData + (texelCoord[1] * *levelRecord + *texelCoord) * 0x10);
  *texelOut = *texelPtr;
  texelOut[1] = texelPtr[1];
  texelOut[2] = texelPtr[2];
  texelOut[3] = texelPtr[3];
  return (int)sampler;
}

/* _InterpreterTextureSamplerLoadTexel3D @ 0x97bd5698 (204 bytes) */
int _InterpreterTextureSamplerLoadTexel3D(sampler, texelData, levelRecord, texelCoord, texelOut)
  int sampler;
  int texelData;
  int *levelRecord;
  int *texelCoord;
  undefined4 *texelOut;
{
  undefined4 *texelPtr;
  uint texelType;
  
  texelType = *(uint *)(*(int *)(sampler + 4) + 0xae4);
  if (texelType < 0x8368) {
    if (0x8365 < texelType) {
      return (int)sampler;
    }
    if (texelType != 0x1406) {
      if (texelType < 0x1407) {
        if (texelType == 0x1401) {
          return (int)sampler;
        }
      }
      else {
        if (texelType == 0x8033) {
          return (int)sampler;
        }
        if (texelType == 0x8363) {
          return (int)sampler;
        }
      }
    }
  }
  else {
    if (texelType == 0x8815) {
      return (int)sampler;
    }
    if ((0x8815 < texelType) && (texelType - 0x881a < 2)) {
      return (int)sampler;
    }
  }
  texelPtr = (undefined4 *)
           (texelData + ((texelCoord[2] * levelRecord[1] + texelCoord[1]) * *levelRecord + *texelCoord) * 0x10);
  *texelOut = *texelPtr;
  texelOut[1] = texelPtr[1];
  texelOut[2] = texelPtr[2];
  texelOut[3] = texelPtr[3];
  return (int)sampler;
}

/* _InterpreterNoiseGeneratorCreate @ 0x97bd5764 (60 bytes) */
int _InterpreterNoiseGeneratorCreate()
{
  undefined4 allocation;
  
  allocation = _calloc(0xa20,1);
  ((int (*)())_InterpreterNoiseGeneratorInitialise)(allocation);
  return allocation;
}

/* _InterpreterNoiseGeneratorInitialise @ 0x97bd57a0 (280 bytes) */
int _InterpreterNoiseGeneratorInitialise(noise)
  undefined1 *noise;
{
  uint loopIndex;
  undefined1 swapTemp;
  undefined4 gradientCopy;
  uint randomValue;
  int swapIndex;
  float *gradientPtr;
  uint shuffleRandom;
  undefined1 *permPtr;
  
  _memset(noise,0,0xa20);
  loopIndex = 0;
  gradientPtr = (float *)(noise + 0x210);
  do {
    noise[loopIndex] = (char)loopIndex;
    randomValue = _random();
    loopIndex = loopIndex + 1;
    *gradientPtr = (float)(((double)CONCAT44(0x43300000,
                                        (randomValue + (((int)randomValue >> 9) +
                                                 (uint)((int)randomValue < 0 && (randomValue & 0x1ff) != 0)) *
                                                 -0x200) - 0x100 ^ 0x80000000) - 4503601774854144.0)
                     * 0.00390625);
    gradientPtr = gradientPtr + 1;
  } while (loopIndex < 0x100);
  permPtr = noise + 0xff;
  do {
    swapTemp = *permPtr;
    shuffleRandom = _random();
    swapIndex = shuffleRandom + (((int)shuffleRandom >> 8) + (uint)((int)shuffleRandom < 0 && (shuffleRandom & 0xff) != 0)) * -0x100;
    *permPtr = noise[swapIndex];
    permPtr = permPtr + -1;
    noise[swapIndex] = swapTemp;
  } while (permPtr != noise);
  swapIndex = 0x102;
  permPtr = noise;
  do {
    gradientCopy = *(undefined4 *)(permPtr + 0x210);
    noise[0x100] = *noise;
    noise = noise + 1;
    *(undefined4 *)(permPtr + 0x610) = gradientCopy;
    permPtr = permPtr + 4;
    swapIndex = swapIndex + -1;
  } while (swapIndex != 0);
  return permPtr;
}

/* _InterpreterNoiseGeneratorSmoothHermiteCurve @ 0x97bd58bc (156 bytes) */
int _InterpreterNoiseGeneratorSmoothHermiteCurve(noise, fraction, curve)
  undefined4 noise;
  float *fraction;
  float *curve;
{
  double threeConst;
  double fractionD;
  double twiceD;
  
  threeConst = DOUBLE_97c30a80;
  /* #244: the stock computes 3 - (f + f) with fadd + fsub (no fused multiply-add); GH_NOFUSE keeps gcc from rewriting f + f into f * 2 fused with the subtract */
  fractionD = (double)*fraction;
  twiceD = fractionD + fractionD; GH_NOFUSE(twiceD);
  *curve = (float)((double)(float)(fractionD * fractionD) * (DOUBLE_97c30a80 - twiceD));
  fractionD = (double)fraction[1];
  twiceD = fractionD + fractionD; GH_NOFUSE(twiceD);
  curve[1] = (float)((double)(float)(fractionD * fractionD) * (threeConst - twiceD));
  fractionD = (double)fraction[2];
  twiceD = fractionD + fractionD; GH_NOFUSE(twiceD);
  curve[2] = (float)((double)(float)(fractionD * fractionD) * (threeConst - twiceD));
  fractionD = (double)fraction[3];
  twiceD = fractionD + fractionD; GH_NOFUSE(twiceD);
  curve[3] = (float)((double)(float)(fractionD * fractionD) * (threeConst - twiceD));
  return (int)noise;
}

/* _InterpreterNoiseGeneratorInterpolate @ 0x97bd5958 (100 bytes) */
int _InterpreterNoiseGeneratorInterpolate(noise, vecA, vecB, weight, result)
  undefined4 noise;
  float *vecA;
  float *vecB;
  float *weight;
  float *result;
{
  *result = *weight * (*vecB - *vecA) + *vecA;
  result[1] = weight[1] * (vecB[1] - vecA[1]) + vecA[1];
  result[2] = weight[2] * (vecB[2] - vecA[2]) + vecA[2];
  result[3] = weight[3] * (vecB[3] - vecA[3]) + vecA[3];
  return (int)noise;
}

/* _InterpreterNoiseGeneratorInterpolatedNoise1D @ 0x97bd59bc (476 bytes) */
double _InterpreterNoiseGeneratorInterpolatedNoise1D(int noise,float *point)
{
  uint cellX;
  double floorResult;
  double floorResult2;
  float fracX;
  float fracY;
  float fracZ;
  undefined4 fracPad;
  undefined4 smooth [4];
  undefined4 lerpWeight0;
  undefined4 lerpWeight1;
  undefined4 lerpWeight2;
  undefined4 lerpWeight3;
  float lerpA0;
  undefined4 lerpA1;
  undefined4 lerpA2;
  undefined4 lerpA3;
  undefined4 lerpB0;
  undefined4 lerpB1;
  undefined4 lerpB2;
  float lerpB3;
  longlong intCastScratch;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  floorResult = _floor((double)*point);
  cellX = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)cellX;
  floorResult = _floor((double)point[1]);
  intCastScratch = (longlong)(int)floorResult;
  floorResult2 = _floor((double)point[2]);
  intCastScratch = (longlong)(int)floorResult2;
  i2dHi1 = 0x43300000;
  i2dLo1 = (int)floorResult2 ^ 0x80000000;
  fracX = *point - (float)((double)CONCAT44(0x43300000,cellX ^ 0x80000000) - DOUBLE_97c30a58);
  fracZ = point[2] - (float)((double)CONCAT44(0x43300000,i2dLo1) - DOUBLE_97c30a58);
  fracY = point[1] -
             (float)((double)CONCAT44(0x43300000,(int)floorResult ^ 0x80000000) - DOUBLE_97c30a58);
  fracPad = 0;
  ((int (*)())_InterpreterNoiseGeneratorSmoothHermiteCurve)(noise,&fracX,smooth);
  lerpA0 = *(float *)((uint)*(byte *)(noise + (cellX & 0xff)) * 4 + noise + 0x210);
  lerpA1 = *(undefined4 *)
              ((uint)*(byte *)(noise + ((cellX & 0xff) + 1 & 0xff)) * 4 + noise + 0x210);
  lerpB2 = 0;
  lerpA2 = 0;
  lerpA3 = 0;
  lerpB1 = 0;
  lerpWeight3 = smooth[0];
  lerpWeight0 = smooth[0];
  lerpWeight1 = smooth[0];
  lerpWeight2 = smooth[0];
  lerpB0 = lerpA1;
  lerpB3 = lerpA0;
  ((int (*)())_InterpreterNoiseGeneratorInterpolate)(noise,&lerpA0,&lerpB0,&lerpWeight0,&lerpA0);
  return (double)lerpA0;
}

/* _InterpreterNoiseGeneratorInterpolatedNoise2D @ 0x97bd5b98 (544 bytes) */
double _InterpreterNoiseGeneratorInterpolatedNoise2D(int noise,float *point)
{
  uint cellY1;
  uint cellX;
  uint cellY;
  uint permX0;
  uint permX1;
  double floorResult;
  float fracX;
  float fracY;
  undefined4 fracPad2;
  undefined4 fracPad;
  undefined4 smoothX;
  undefined4 smoothY;
  undefined4 lerpWeight0;
  undefined4 lerpWeight1;
  undefined4 lerpWeight2;
  undefined4 lerpWeight3;
  float lerpA0;
  undefined4 lerpA1;
  undefined4 lerpA2;
  undefined4 lerpA3;
  undefined4 lerpB0;
  undefined4 lerpB1;
  float lerpB2;
  float lerpB3;
  longlong intCastScratch;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  floorResult = _floor((double)*point);
  cellX = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)cellX;
  floorResult = _floor((double)point[1]);
  cellY = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)cellY;
  i2dHi1 = 0x43300000;
  i2dLo1 = cellY ^ 0x80000000;
  cellY = cellY & 0xff;
  fracPad = 0;
  fracX = *point - (float)((double)CONCAT44(0x43300000,cellX ^ 0x80000000) - DOUBLE_97c30a58);
  fracY = point[1] - (float)((double)CONCAT44(0x43300000,i2dLo1) - DOUBLE_97c30a58);
  fracPad2 = 0;
  ((int (*)())_InterpreterNoiseGeneratorSmoothHermiteCurve)(noise,&fracX,&smoothX);
  permX0 = (uint)*(byte *)(noise + (cellX & 0xff));
  permX1 = (uint)*(byte *)(noise + ((cellX & 0xff) + 1 & 0xff));
  cellY1 = cellY + 1 & 0xff;
  lerpA0 = *(float *)(((permX0 + cellY) * 4 & 0x3fc) + noise + 0x210);
  lerpA1 = *(undefined4 *)(((permX1 + cellY) * 4 & 0x3fc) + noise + 0x210);
  lerpA2 = *(undefined4 *)(((permX0 + cellY1) * 4 & 0x3fc) + noise + 0x210);
  lerpA3 = *(undefined4 *)(((permX1 + cellY1) * 4 & 0x3fc) + noise + 0x210);
  lerpWeight3 = smoothX;
  lerpWeight0 = smoothX;
  lerpWeight1 = smoothX;
  lerpWeight2 = smoothX;
  lerpB0 = lerpA1;
  lerpB1 = lerpA2;
  lerpB2 = GH_U2F((unsigned int)(lerpA3));
  lerpB3 = lerpA0;
  ((int (*)())_InterpreterNoiseGeneratorInterpolate)(noise,&lerpA0,&lerpB0,&lerpWeight0,&lerpA0);
  lerpB0 = lerpA2;
  lerpB1 = lerpA3;
  lerpB2 = lerpA0;
  lerpB3 = GH_U2F((unsigned int)(lerpA1));
  lerpWeight3 = smoothY;
  lerpWeight0 = smoothY;
  lerpWeight1 = smoothY;
  lerpWeight2 = smoothY;
  ((int (*)())_InterpreterNoiseGeneratorInterpolate)(noise,&lerpA0,&lerpB0,&lerpWeight0,&lerpA0);
  return (double)lerpA0;
}

/* _InterpreterNoiseGeneratorInterpolatedNoise3D @ 0x97bd5db8 (784 bytes) */
double _InterpreterNoiseGeneratorInterpolatedNoise3D(int noise,float *point)
{
  uint permX1Y1;
  uint cellY1;
  int permRow1;
  uint cellY;
  uint permX1Y0;
  uint cellZ;
  uint cellY0;
  uint cellZ1;
  uint permX0Y0;
  uint cellX;
  uint permX0Y1;
  int permRow0;
  double floorResult;
  float fracX;
  float fracY;
  float fracZ;
  undefined4 fracPad;
  undefined4 smoothX;
  undefined4 smoothY;
  undefined4 smoothZ;
  undefined4 lerpWeight0;
  undefined4 lerpWeight1;
  undefined4 lerpWeight2;
  undefined4 lerpWeight3;
  float lerpA0;
  undefined4 lerpA1;
  undefined4 lerpA2;
  undefined4 lerpA3;
  undefined4 lerpB0;
  undefined4 lerpB1;
  float lerpB2;
  float lerpB3;
  longlong intCastScratch;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  floorResult = _floor((double)*point);
  cellX = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)cellX;
  floorResult = _floor((double)point[1]);
  cellY = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)cellY;
  floorResult = _floor((double)point[2]);
  cellZ = (uint)(int)floorResult;
  intCastScratch = (longlong)(int)cellZ;
  i2dHi1 = 0x43300000;
  i2dLo1 = cellZ ^ 0x80000000;
  cellZ = cellZ & 0xff;
  cellY0 = cellY & 0xff;
  fracX = *point - (float)((double)CONCAT44(0x43300000,cellX ^ 0x80000000) - DOUBLE_97c30a58);
  fracZ = point[2] - (float)((double)CONCAT44(0x43300000,i2dLo1) - DOUBLE_97c30a58);
  fracPad = 0;
  fracY = point[1] - (float)((double)CONCAT44(0x43300000,cellY ^ 0x80000000) - DOUBLE_97c30a58)
  ;
  ((int (*)())_InterpreterNoiseGeneratorSmoothHermiteCurve)(noise,&fracX,&smoothX);
  cellY1 = cellY0 + 1 & 0xff;
  cellZ1 = cellZ + 1 & 0xff;
  permRow0 = (uint)*(byte *)(noise + (cellX & 0xff)) + noise;
  permX0Y0 = (uint)*(byte *)(permRow0 + cellY0);
  permX0Y1 = (uint)*(byte *)(permRow0 + cellY1);
  lerpA0 = *(float *)(((permX0Y0 + cellZ) * 4 & 0x3fc) + noise + 0x210);
  lerpA1 = *(undefined4 *)(((permX0Y1 + cellZ) * 4 & 0x3fc) + noise + 0x210);
  lerpA2 = *(undefined4 *)(((permX0Y0 + cellZ1) * 4 & 0x3fc) + noise + 0x210);
  lerpA3 = *(undefined4 *)(((permX0Y1 + cellZ1) * 4 & 0x3fc) + noise + 0x210);
  permRow1 = (uint)*(byte *)(noise + ((cellX & 0xff) + 1 & 0xff)) + noise;
  permX1Y0 = (uint)*(byte *)(permRow1 + cellY0);
  permX1Y1 = (uint)*(byte *)(permRow1 + cellY1);
  lerpB0 = *(undefined4 *)(((permX1Y0 + cellZ) * 4 & 0x3fc) + noise + 0x210);
  lerpB1 = *(undefined4 *)(((permX1Y1 + cellZ) * 4 & 0x3fc) + noise + 0x210);
  lerpB2 = *(float *)(((permX1Y0 + cellZ1) * 4 & 0x3fc) + noise + 0x210);
  lerpB3 = *(float *)(((permX1Y1 + cellZ1) * 4 & 0x3fc) + noise + 0x210);
  lerpWeight3 = smoothX;
  lerpWeight0 = smoothX;
  lerpWeight1 = smoothX;
  lerpWeight2 = smoothX;
  ((int (*)())_InterpreterNoiseGeneratorInterpolate)(noise,&lerpA0,&lerpB0,&lerpWeight0,&lerpA0);
  lerpB0 = lerpA1;
  lerpB1 = lerpA2;
  lerpWeight3 = smoothY;
  lerpB2 = GH_U2F((unsigned int)(lerpA3));
  lerpB3 = lerpA0;
  lerpWeight0 = smoothY;
  lerpWeight1 = smoothY;
  lerpWeight2 = smoothY;
  ((int (*)())_InterpreterNoiseGeneratorInterpolate)(noise,&lerpA0,&lerpB0,&lerpWeight0,&lerpA0);
  lerpB0 = lerpA2;
  lerpB1 = lerpA3;
  lerpWeight3 = smoothZ;
  lerpB2 = lerpA0;
  lerpB3 = GH_U2F((unsigned int)(lerpA1));
  lerpWeight0 = smoothZ;
  lerpWeight1 = smoothZ;
  lerpWeight2 = smoothZ;
  ((int (*)())_InterpreterNoiseGeneratorInterpolate)(noise,&lerpA0,&lerpB0,&lerpWeight0,&lerpA0);
  return (double)lerpA0;
}

/* _InterpreterNoiseGeneratorCalculate1D @ 0x97bd60c8 (240 bytes) */
int _InterpreterNoiseGeneratorCalculate1D(noise, point, result)
  undefined4 noise;
  float *point;
  float *result;
{
  uint loopIndex;
  double frequency;
  float noiseSum;
  double i2dBias;
  uint nextOctave;
  double octaveNoise;
  double amplitude;
  float samplePoint [5];
  uint i2dLo1;
  
  i2dBias = DOUBLE_97c30a68;
  loopIndex = 0;
  noiseSum = TAllocation__guardBlockSize;
  do {
    nextOctave = loopIndex + 1;
    samplePoint[4] = 176.0;
    frequency = _exp2((double)(float)((double)CONCAT44(0x43300000,loopIndex) - i2dBias));
    samplePoint[4] = 176.0;
    i2dLo1 = nextOctave;
    amplitude = _pow(DOUBLE_97c30a88,(double)CONCAT44(0x43300000,nextOctave) - i2dBias);
    samplePoint[0] = *point * (float)frequency;
    samplePoint[1] = 0.0;
    samplePoint[2] = 0.0;
    samplePoint[3] = 0.0;
    octaveNoise = (double)((double (*)())_InterpreterNoiseGeneratorInterpolatedNoise1D)(noise,samplePoint);
    noiseSum = GH_FMADDS((float)octaveNoise,(float)amplitude,noiseSum);   /* #244: the stock single fmadds (one rounding) */
    loopIndex = nextOctave;
  } while (nextOctave < 8);
  result[3] = noiseSum;
  *result = noiseSum;
  result[1] = noiseSum;
  result[2] = noiseSum;
  return;
}

/* _InterpreterNoiseGeneratorCalculate2D @ 0x97bd61b8 (248 bytes) */
int _InterpreterNoiseGeneratorCalculate2D(noise, point, result)
  undefined4 noise;
  float *point;
  float *result;
{
  uint loopIndex;
  double frequency;
  float noiseSum;
  double i2dBias;
  uint nextOctave;
  double octaveNoise;
  double amplitude;
  float samplePointX;
  float samplePointY;
  undefined4 samplePointZ;
  undefined4 samplePointW;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  i2dBias = DOUBLE_97c30a68;
  loopIndex = 0;
  noiseSum = TAllocation__guardBlockSize;
  do {
    nextOctave = loopIndex + 1;
    i2dHi1 = 0x43300000;
    frequency = _exp2((double)(float)((double)CONCAT44(0x43300000,loopIndex) - i2dBias));
    i2dHi1 = 0x43300000;
    i2dLo1 = nextOctave;
    amplitude = _pow(DOUBLE_97c30a88,(double)CONCAT44(0x43300000,nextOctave) - i2dBias);
    samplePointX = *point * (float)frequency;
    samplePointY = point[1] * (float)frequency;
    samplePointZ = 0;
    samplePointW = 0;
    octaveNoise = (double)((double (*)())_InterpreterNoiseGeneratorInterpolatedNoise2D)(noise,&samplePointX);
    noiseSum = GH_FMADDS((float)octaveNoise,(float)amplitude,noiseSum);   /* #244: the stock single fmadds (one rounding) */
    loopIndex = nextOctave;
  } while (nextOctave < 8);
  result[3] = noiseSum;
  *result = noiseSum;
  result[1] = noiseSum;
  result[2] = noiseSum;
  return;
}

/* _InterpreterNoiseGeneratorCalculate3D @ 0x97bd62b0 (256 bytes) */
int _InterpreterNoiseGeneratorCalculate3D(noise, point, result)
  undefined4 noise;
  float *point;
  float *result;
{
  uint loopIndex;
  double amplitude;
  float noiseSum;
  float frequencyF;
  double i2dBias;
  uint nextOctave;
  double frequency;
  double octaveNoise;
  float samplePointX;
  float samplePointY;
  float samplePointZ;
  undefined4 samplePointW;
  undefined4 i2dHi1;
  uint i2dLo1;
  
  i2dBias = DOUBLE_97c30a68;
  loopIndex = 0;
  noiseSum = TAllocation__guardBlockSize;
  do {
    nextOctave = loopIndex + 1;
    i2dHi1 = 0x43300000;
    frequency = _exp2((double)(float)((double)CONCAT44(0x43300000,loopIndex) - i2dBias));
    i2dHi1 = 0x43300000;
    frequencyF = (float)frequency;
    i2dLo1 = nextOctave;
    amplitude = _pow(DOUBLE_97c30a88,(double)CONCAT44(0x43300000,nextOctave) - i2dBias);
    samplePointX = *point * frequencyF;
    samplePointY = point[1] * frequencyF;
    samplePointZ = point[2] * frequencyF;
    samplePointW = 0;
    octaveNoise = (double)((double (*)())_InterpreterNoiseGeneratorInterpolatedNoise3D)(noise,&samplePointX);
    noiseSum = GH_FMADDS((float)octaveNoise,(float)amplitude,noiseSum);   /* #244: the stock single fmadds (one rounding) */
    loopIndex = nextOctave;
  } while (nextOctave < 8);
  result[3] = noiseSum;
  *result = noiseSum;
  result[1] = noiseSum;
  result[2] = noiseSum;
  return;
}

/* _InterpreterRasterOpMachineCreate @ 0x97bd63b4 (60 bytes) */
int _InterpreterRasterOpMachineCreate()
{
  undefined4 allocation;
  
  allocation = _calloc(8,1);
  ((int (*)())_InterpreterRasterOpMachineInitialise)(allocation);
  return allocation;
}

/* _InterpreterRasterOpMachineInitialise @ 0x97bd63f0 (16 bytes) */
int _InterpreterRasterOpMachineInitialise(rasterOp)
  undefined4 *rasterOp;
{
  int rr_;
  rr_ = (int)rasterOp;
  rasterOp[1] = 0;
  *rasterOp = 0;
  return rr_;

}

/* _InterpreterRasterOpMachineAttachEmulatorContext @ 0x97bd6404 (8 bytes) */
int _InterpreterRasterOpMachineAttachEmulatorContext(rasterOp, emulator)
  undefined4 *rasterOp;
  undefined4 emulator;
{
  int rr_;
  rr_ = (int)rasterOp;
  *rasterOp = emulator;
  return rr_;

}

/* _InterpreterRasterOpMachineAttachRuntimeCompiler @ 0x97bd640c (8 bytes) */
int _InterpreterRasterOpMachineAttachRuntimeCompiler(rasterOp, compiler)
  int rasterOp;
  undefined4 compiler;
{
  *(undefined4 *)(rasterOp + 4) = compiler;
  return (int)rasterOp;
}

/* _InterpreterRasterOpMachine_DepthTest @ 0x97bd6414 (236 bytes) */
int _InterpreterRasterOpMachine_DepthTest(machine)
  int *machine;
{
  float fragDepth;
  int emulator;
  float *depthBufferPtr;
  bool passed;
  
  emulator = *machine;
  fragDepth = *(float *)(*(int *)(emulator + 0xdf0) + 0xa38);
  depthBufferPtr = *(float **)(emulator + 0xda8);
  switch(*(uint *)(*(int *)(emulator + 0xd80) + 0x50) & 7) {
  case 0:
    return true;
  case 1:
    passed = fragDepth < *depthBufferPtr;
    break;
  case 2:
    return fragDepth != *depthBufferPtr;
  case 3:
    passed = fragDepth <= *depthBufferPtr;
    break;
  case 4:
    passed = *depthBufferPtr < fragDepth;
    break;
  case 5:
    return fragDepth == *depthBufferPtr;
  case 6:
    passed = *depthBufferPtr <= fragDepth;
    break;
  default:
    return false;
  }
  return (bool)(passed ^ 1);
}

/* _InterpreterRasterOpMachine_DepthAndStencilTest @ 0x97bd6520 (732 bytes) */
int _InterpreterRasterOpMachine_DepthAndStencilTest(machine)
  int *machine;
{
  bool writeMasksUnrestricted;
  bool depthOrEqualPassed;
  float fragDepth;
  uint stencilRef;
  bool stencilEnabled;
  uint stencilFuncAndOps;
  int state;
  byte *stencilBufferPtr;
  uint stencilWriteMask;
  uint stencilCompareMask;
  uint writeMaskWord;
  uint stateFlags;
  int emulator;
  float *depthBufferPtr;
  uint testPassed;
  
  testPassed = 0;
  emulator = *machine;
  state = *(int *)(emulator + 0xd80);
  stencilFuncAndOps = *(uint *)(state + 0x48);
  stateFlags = *(uint *)(state + 0x3c);
  stencilRef = *(uint *)(state + 0x4c) >> 0x18;
  fragDepth = *(float *)(*(int *)(emulator + 0xdf0) + 0xa38);
  depthBufferPtr = *(float **)(emulator + 0xda8);
  stencilBufferPtr = *(byte **)(emulator + 0xdac);
  writeMasksUnrestricted = (stateFlags >> 6 & 1) == 0;
  stencilCompareMask = *(uint *)(state + 0x4c) >> 8 & 0xff;
  writeMaskWord = *(uint *)(*(int *)(emulator + 0xd80) + 0x70);
  if (writeMasksUnrestricted) {
    stencilWriteMask = 0xff;
  }
  else {
    stencilWriteMask = writeMaskWord >> 8 & 0xff;
  }
  stencilEnabled = (stateFlags & 2) != 0;
  if (stencilEnabled) {
    switch(stencilFuncAndOps >> 0xc & 7) {
    case 0:
      testPassed = 0;
      break;
    case 1:
      testPassed = (uint)((stencilRef & stencilCompareMask) < (stencilCompareMask & *stencilBufferPtr));
      break;
    case 2:
      testPassed = (uint)((stencilRef & stencilCompareMask) == (stencilCompareMask & *stencilBufferPtr));
      break;
    case 3:
      testPassed = (uint)((stencilRef & stencilCompareMask) <= (stencilCompareMask & *stencilBufferPtr));
      break;
    case 4:
      testPassed = (uint)((stencilCompareMask & *stencilBufferPtr) < (stencilRef & stencilCompareMask));
      break;
    case 5:
      testPassed = -(uint)((*stencilBufferPtr ^ stencilRef) & stencilCompareMask) >> 0x1f;
      break;
    case 6:
      testPassed = (uint)((stencilCompareMask & *stencilBufferPtr) <= (stencilRef & stencilCompareMask));
      break;
    case 7:
      testPassed = 1;
    }
    if (testPassed == 0) {
      ((int (*)())_InterpreterRasterOpMachineUpdateStencilBuffer)(stencilFuncAndOps >> 0xf & 7,stencilRef,stencilBufferPtr,stencilWriteMask);
      return true;
    }
  }
  if ((stateFlags & 4) == 0) {
    if (stencilEnabled) {
      ((int (*)())_InterpreterRasterOpMachineUpdateStencilBuffer)(stencilFuncAndOps >> 0x15 & 7,stencilRef,stencilBufferPtr,stencilWriteMask);
    }
    return testPassed == 0;
  }
  switch(*(uint *)(*(int *)(emulator + 0xd80) + 0x50) & 7) {
  case 0:
    testPassed = 0;
    break;
  case 1:
    testPassed = (uint)(fragDepth < *depthBufferPtr);
    break;
  case 2:
    testPassed = (uint)(fragDepth == *depthBufferPtr);
    break;
  case 3:
    depthOrEqualPassed = fragDepth <= *depthBufferPtr;
    goto setTestPassed;
  case 4:
    testPassed = (uint)(*depthBufferPtr < fragDepth);
    break;
  case 5:
    testPassed = (uint)(fragDepth != *depthBufferPtr);
    break;
  case 6:
    depthOrEqualPassed = *depthBufferPtr <= fragDepth;
setTestPassed:
    testPassed = (uint)depthOrEqualPassed;
    break;
  case 7:
    testPassed = 1;
  }
  if (testPassed == 0) {
    if (stencilEnabled) {
      ((int (*)())_InterpreterRasterOpMachineUpdateStencilBuffer)(stencilFuncAndOps >> 0x12 & 7,stencilRef,stencilBufferPtr,stencilWriteMask);
    }
  }
  else {
    if (stencilEnabled) {
      ((int (*)())_InterpreterRasterOpMachineUpdateStencilBuffer)(stencilFuncAndOps >> 0x15 & 7,stencilRef,stencilBufferPtr,stencilWriteMask);
    }
    if ((writeMasksUnrestricted) || ((writeMaskWord & 0x10000) != 0)) {
      *depthBufferPtr = fragDepth;
    }
  }
  return testPassed == 0;
}

/* _InterpreterRasterOpMachine_AlphaTest @ 0x97bd683c (1548 bytes) */
int _InterpreterRasterOpMachine_AlphaTest(machine, fragment)
  int *machine;
  int fragment;
{
  uint alphaRefFixed;
  uint framebufferFormat;
  float alphaRef;
  int state;
  uint fragAlphaFixed;
  float fragAlpha;
  uint alphaFunc;
  bool passed;
  double fixedScratch;
  
  state = *(int *)(*machine + 0xd80);
  alphaRef = *(float *)(state + 0x44);
  alphaFunc = *(uint *)(state + 0x40);
  framebufferFormat = _PPEmulatorFramebufferFormat(*machine);
  passed = false;
  if ((framebufferFormat & 0x1c000) == 0) {
    switch(alphaFunc & 7) {
    case 0:
alphaFuncCase0:
      passed = false;
      break;
    case 1:
      passed = *(float *)(fragment + 0xc) < alphaRef;
      break;
    case 2:
      passed = *(float *)(fragment + 0xc) == alphaRef;
      break;
    case 3:
      passed = *(float *)(fragment + 0xc) <= alphaRef;
      break;
    case 4:
      passed = alphaRef < *(float *)(fragment + 0xc);
      break;
    case 5:
      passed = *(float *)(fragment + 0xc) != alphaRef;
      break;
    case 6:
      passed = alphaRef <= *(float *)(fragment + 0xc);
      break;
    case 7:
alphaFuncCase7:
      passed = true;
    }
  }
  else {
    fragAlpha = *(float *)(fragment + 0xc);
    if (!(fragAlpha < TAllocation__guardBlockSize)) {
      if (FLOAT_97c3acd8 < fragAlpha) {
        fragAlpha = 1.0;
      }
    }
    else {
      fragAlpha = 0.0;
    }
    if (!(alphaRef < TAllocation__guardBlockSize)) {
      if (FLOAT_97c3acd8 < alphaRef) {
        alphaRef = 1.0;
      }
    }
    else {
      alphaRef = 0.0;
    }
    switch(alphaFunc & 7) {
    case 0:
      goto alphaFuncCase0;
    case 1:
      fragAlpha = fragAlpha * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)fragAlpha;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        fragAlphaFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        fragAlphaFixed = (uint)(int)fragAlpha;
      }
      alphaRef = alphaRef * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)alphaRef;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        alphaRefFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        alphaRefFixed = (uint)(int)alphaRef;
      }
      passed = fragAlphaFixed < alphaRefFixed;
      break;
    case 2:
      fragAlpha = fragAlpha * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)fragAlpha;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        fragAlphaFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        fragAlphaFixed = (uint)(int)fragAlpha;
      }
      alphaRef = alphaRef * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)alphaRef;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        alphaRefFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        alphaRefFixed = (uint)(int)alphaRef;
      }
      passed = fragAlphaFixed == alphaRefFixed;
      break;
    case 3:
      fragAlpha = fragAlpha * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)fragAlpha;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        fragAlphaFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        fragAlphaFixed = (uint)(int)fragAlpha;
      }
      alphaRef = alphaRef * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)alphaRef;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        alphaRefFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        alphaRefFixed = (uint)(int)alphaRef;
      }
      passed = fragAlphaFixed <= alphaRefFixed;
      break;
    case 4:
      fragAlpha = fragAlpha * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)fragAlpha;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        fragAlphaFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        fragAlphaFixed = (uint)(int)fragAlpha;
      }
      alphaRef = alphaRef * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)alphaRef;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        alphaRefFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        alphaRefFixed = (uint)(int)alphaRef;
      }
      passed = alphaRefFixed < fragAlphaFixed;
      break;
    case 5:
      fragAlpha = fragAlpha * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)fragAlpha;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        fragAlphaFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        fragAlphaFixed = (uint)(int)fragAlpha;
      }
      alphaRef = alphaRef * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)alphaRef;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        alphaRefFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        alphaRefFixed = (uint)(int)alphaRef;
      }
      passed = fragAlphaFixed != alphaRefFixed;
      break;
    case 6:
      fragAlpha = fragAlpha * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)fragAlpha;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        fragAlphaFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        fragAlphaFixed = (uint)(int)fragAlpha;
      }
      alphaRef = alphaRef * FLOAT_97c3acbc + FLOAT_97c3acc0;
      fixedScratch = (double)alphaRef;
      if (DOUBLE_97c30a78 <= fixedScratch) {
        alphaRefFixed = (int)(fixedScratch - DOUBLE_97c30a78) ^ 0x80000000;
      }
      else {
        alphaRefFixed = (uint)(int)alphaRef;
      }
      passed = alphaRefFixed <= fragAlphaFixed;
      break;
    case 7:
      goto alphaFuncCase7;
    }
  }
  return passed ^ 1;
}

/* _InterpreterRasterOpMachine_Blending @ 0x97bd6e88 (1252 bytes) */
int _InterpreterRasterOpMachine_Blending(machine, srcColor, dstColor, result)
  int *machine;
  float *srcColor;
  float *dstColor;
  float *result;
{
  float selectedFactorB;
  float clampLowerLimitB;
  float clampUpperLimitA;
  float srcComponent3;
  float srcComponent2;
  float srcComponent;
  float clampValue;
  float clampLimit1;
  float clampLimit2;
  float clampValueSelect;
  int emulator;
  uint framebufferFormat;
  uint blendState;
  int blendConstant;
  float srcFactorR;
  float srcFactorG;
  float srcFactorB;
  float srcFactorA;
  float dstFactorR;
  float dstFactorG;
  float dstFactorB;
  float dstFactorA;
  undefined1 factorScratchRGB [12];
  float factorAlphaScratch;
  float clampValueCarry;
  
  emulator = *machine;
  blendState = *(uint *)(*(int *)(emulator + 0xd80) + 0x58);
  blendConstant = *(int *)(*(int *)(emulator + 0xd9c) + 0xd8) + 0x2d70;
  framebufferFormat = _PPEmulatorFramebufferFormat(emulator);
  clampLimit1 = FLOAT_97c3acd8;
  if ((framebufferFormat & 0x8000000) == 0) {
    srcComponent2 = *srcColor;
    clampValueSelect = srcComponent2;
    if (!(srcComponent2 < FLOAT_97c3acd8)) {
      srcComponent2 = 1.0;
      clampValueSelect = clampValueCarry;
    }
    clampValueCarry = clampValueSelect;
    srcComponent3 = srcColor[1];
    *srcColor = srcComponent2;
    clampLimit2 = FLOAT_97c3acd8;
    clampValue = srcComponent3;
    if (!(srcComponent3 < clampLimit1)) {
      srcComponent3 = 1.0;
      clampValue = clampValueCarry;
    }
    clampValueCarry = clampValue;
    srcComponent = srcColor[2];
    srcColor[1] = srcComponent3;
    clampUpperLimitA = FLOAT_97c3acd8;
    clampValue = srcComponent;
    if (!(srcComponent < clampLimit2)) {
      srcComponent = 1.0;
      clampValue = clampValueCarry;
    }
    clampValueCarry = clampValue;
    srcComponent2 = srcColor[3];
    srcColor[2] = srcComponent;
    clampLimit1 = TAllocation__guardBlockSize;
    clampValue = srcComponent2;
    if (!(srcComponent2 < clampUpperLimitA)) {
      srcComponent2 = 1.0;
      clampValue = clampValueCarry;
    }
    clampValueCarry = clampValue;
    srcComponent3 = *srcColor;
    srcColor[3] = srcComponent2;
    clampLimit2 = TAllocation__guardBlockSize;
    clampValue = srcComponent3;
    if (!(clampLimit1 < srcComponent3)) {
      srcComponent3 = 0.0;
      clampValue = clampValueCarry;
    }
    clampValueCarry = clampValue;
    srcComponent = srcColor[1];
    *srcColor = srcComponent3;
    clampLowerLimitB = TAllocation__guardBlockSize;
    clampValue = srcComponent;
    if (!(clampLimit2 < srcComponent)) {
      srcComponent = 0.0;
      clampValue = clampValueCarry;
    }
    clampValueCarry = clampValue;
    srcComponent2 = srcColor[2];
    srcColor[1] = srcComponent;
    clampLimit1 = TAllocation__guardBlockSize;
    clampValue = srcComponent2;
    if (!(clampLowerLimitB < srcComponent2)) {
      srcComponent2 = 0.0;
      clampValue = clampValueCarry;
    }
    clampValueCarry = clampValue;
    srcComponent3 = srcColor[3];
    srcColor[2] = srcComponent2;
    clampLimit2 = srcComponent3;
    if (!(clampLimit1 < srcComponent3)) {
      srcComponent3 = 0.0;
      clampLimit2 = clampValueCarry;
    }
    clampValueCarry = clampLimit2;
    srcColor[3] = srcComponent3;
  }
  if ((1 < (blendState >> 0x10 & 7) - 3) || (1 < (blendState >> 0x13 & 7) - 3)) {
    ((int (*)())_InterpreterRasterOpMachineCalculateBlendingFactors)(blendState & 0xf,srcColor,dstColor,blendConstant,&srcFactorR)
    ;
    ((int (*)())_InterpreterRasterOpMachineCalculateBlendingFactors)(blendState >> 8 & 0xf,srcColor,dstColor,blendConstant,&dstFactorR);
    if ((blendState & 0xf) != (blendState >> 4 & 0xf)) {
      ((int (*)())_InterpreterRasterOpMachineCalculateBlendingFactors)(blendState >> 4 & 0xf,srcColor,dstColor,blendConstant,factorScratchRGB);
      srcFactorA = factorAlphaScratch;
    }
    if ((blendState >> 8 & 0xf) != (blendState >> 0xc & 0xf)) {
      ((int (*)())_InterpreterRasterOpMachineCalculateBlendingFactors)(blendState >> 0xc & 0xf,srcColor,dstColor,blendConstant,factorScratchRGB);
      dstFactorA = factorAlphaScratch;
    }
  }
  switch(blendState >> 0x10 & 7) {
  case 0:
    *result = *srcColor * srcFactorR + *dstColor * dstFactorR;
    result[1] = srcColor[1] * srcFactorG + dstColor[1] * dstFactorG;
    srcComponent = srcColor[2] * srcFactorB + dstColor[2] * dstFactorB;
    goto storeResult2;
  case 1:
    *result = *srcColor * srcFactorR - *dstColor * dstFactorR;
    result[1] = srcColor[1] * srcFactorG - dstColor[1] * dstFactorG;
    srcComponent = dstColor[2];
    srcComponent2 = srcColor[2];
    selectedFactorB = dstFactorB;
    dstFactorB = srcFactorB;
    break;
  case 2:
    *result = *dstColor * dstFactorR - *srcColor * srcFactorR;
    result[1] = dstColor[1] * dstFactorG - srcColor[1] * srcFactorG;
    srcComponent = srcColor[2];
    srcComponent2 = dstColor[2];
    selectedFactorB = srcFactorB;
    break;
  case 3:
    srcComponent = *dstColor;
    if (*srcColor < *dstColor) {
      srcComponent = *srcColor;
    }
    *result = srcComponent;
    srcComponent = dstColor[1];
    if (srcColor[1] < dstColor[1]) {
      srcComponent = srcColor[1];
    }
    result[1] = srcComponent;
    srcComponent2 = srcColor[2];
    clampLimit1 = dstColor[2];
    if (srcComponent2 < clampLimit1) {
loopSetClampLimit1:
      clampLimit1 = srcComponent2;
    }
    goto storeResult;
  case 4:
    srcComponent = *dstColor;
    if (*dstColor < *srcColor) {
      srcComponent = *srcColor;
    }
    *result = srcComponent;
    srcComponent = dstColor[1];
    if (dstColor[1] < srcColor[1]) {
      srcComponent = srcColor[1];
    }
    result[1] = srcComponent;
    srcComponent2 = srcColor[2];
    clampLimit1 = dstColor[2];
    if (dstColor[2] < srcComponent2) goto loopSetClampLimit1;
storeResult:
    result[2] = clampLimit1;
  default:
    goto blendStateDefault;
  }
  srcComponent = srcComponent2 * dstFactorB - srcComponent * selectedFactorB;
storeResult2:
  result[2] = srcComponent;
blendStateDefault:
  switch(blendState >> 0x13 & 7) {
  case 0:
    clampLimit2 = srcColor[3] * srcFactorA + dstColor[3] * dstFactorA;
    goto storeResult4;
  case 1:
    srcComponent = srcColor[3];
    clampLimit2 = dstColor[3] * dstFactorA;
    dstFactorA = srcFactorA;
    break;
  case 2:
    srcComponent = dstColor[3];
    clampLimit2 = srcColor[3] * srcFactorA;
    break;
  case 3:
    srcComponent2 = srcColor[3];
    clampLimit1 = dstColor[3];
    if (srcComponent2 < clampLimit1) {
loopSetClampLimit12:
      clampLimit1 = srcComponent2;
    }
    goto storeResult3;
  case 4:
    srcComponent2 = srcColor[3];
    clampLimit1 = dstColor[3];
    if (dstColor[3] < srcComponent2) goto loopSetClampLimit12;
storeResult3:
    result[3] = clampLimit1;
  default:
    goto blendStateDefault2;
  }
  clampLimit2 = srcComponent * dstFactorA - clampLimit2;
storeResult4:
  result[3] = clampLimit2;
blendStateDefault2:
  return;
}

/* _InterpreterRasterOpMachine_LogicOp @ 0x97bd7394 (1208 bytes) */
int _InterpreterRasterOpMachine_LogicOp(machine, srcColor, dstColor, outColor)
  int *machine;
  float *srcColor;
  float *dstColor;
  float *outColor;
{
  float unpackedA;
  float unpackedB;
  float unpackedG;
  float colorR;
  float copiedAlpha;
  uint resultPacked;
  uint resultShiftedLane;
  uint resultWord;
  uint resultAlphaLane;
  float colorG;
  float colorB;
  float colorA;
  float fillValue;
  uint dstRedByte;
  uint logicOp;
  uint packedSrcRG;
  uint packedSrcRGB;
  uint packedSrc;
  uint srcRedByte;
  uint packedDstRG;
  uint packedDstRGB;
  uint packedDst;
  
  logicOp = *(uint *)(*(int *)(*machine + 0xd80) + 0x68) & 0xf;
  if ((logicOp < 3) || (logicOp == 4)) {
    if (logicOp == 1) {
      fillValue = 1.0;
    }
    else {
      if (1 < logicOp) {
        if (logicOp == 2) {
          *outColor = *srcColor;
          outColor[1] = srcColor[1];
          outColor[2] = srcColor[2];
          copiedAlpha = srcColor[3];
        }
        else {
          if (logicOp != 4) {
            return;
          }
          *outColor = *dstColor;
          outColor[1] = dstColor[1];
          outColor[2] = dstColor[2];
          copiedAlpha = dstColor[3];
        }
        outColor[3] = copiedAlpha;
        return;
      }
      fillValue = 0.0;
      if (logicOp != 0) {
        return;
      }
    }
    outColor[3] = fillValue;
    *outColor = fillValue;
    outColor[1] = fillValue;
    outColor[2] = fillValue;
    return;
  }
  if (logicOp == 5) {
    colorR = *dstColor;
    colorG = dstColor[1];
    colorB = dstColor[2];
    colorA = dstColor[3];
loopSetResultPacked:
    resultPacked = ~(int)((double)colorA * DOUBLE_97c30a98) & 0xffU |
            (~(int)((double)colorB * DOUBLE_97c30a98) & 0xffU) << 8 |
            (~(int)((double)colorG * DOUBLE_97c30a98) & 0xffU) << 0x10 |
            ~(int)((double)colorR * DOUBLE_97c30a98) << 0x18;
    goto setUnpackedA;
  }
  if (logicOp == 3) {
    colorR = *srcColor;
    colorG = srcColor[1];
    colorB = srcColor[2];
    colorA = srcColor[3];
    goto loopSetResultPacked;
  }
  srcRedByte = (uint)(int)((double)*srcColor * DOUBLE_97c30a98);
  dstRedByte = (uint)(int)((double)*dstColor * DOUBLE_97c30a98);
  packedSrcRG = ((int)((double)srcColor[1] * DOUBLE_97c30a98) & 0xffU) << 0x10 | srcRedByte << 0x18;
  packedSrcRGB = ((int)((double)srcColor[2] * DOUBLE_97c30a98) & 0xffU) << 8 | packedSrcRG;
  packedDstRG = ((int)((double)dstColor[1] * DOUBLE_97c30a98) & 0xffU) << 0x10 | dstRedByte << 0x18;
  packedSrc = (int)((double)srcColor[3] * DOUBLE_97c30a98) & 0xffU | packedSrcRGB;
  packedDstRGB = ((int)((double)dstColor[2] * DOUBLE_97c30a98) & 0xffU) << 8 | packedDstRG;
  packedDst = (int)((double)dstColor[3] * DOUBLE_97c30a98) & 0xffU | packedDstRGB;
  switch(logicOp) {
  case 6:
    resultWord = packedDst & packedSrc;
    resultAlphaLane = packedSrc & packedDst;
    resultPacked = resultWord >> 8;
    resultShiftedLane = resultWord >> 0x10;
    goto setResultPacked;
  case 7:
    resultPacked = packedDst & packedSrc;
    resultAlphaLane = ~(packedSrc & packedDst);
    resultWord = resultPacked ^ 0xff000000;
    resultShiftedLane = ~(resultPacked >> 0x10);
    resultPacked = ~(resultPacked >> 8);
setResultPacked:
    resultPacked = (resultPacked & 0xff) << 8 | (resultShiftedLane & 0xff) << 0x10 | resultWord & 0xff000000;
    goto setResultPacked4;
  case 8:
    resultShiftedLane = packedDst | packedSrc;
    resultAlphaLane = packedSrc | packedDst;
    resultWord = packedDst | packedSrc;
    goto setResultPacked2;
  case 9:
    resultAlphaLane = ~(packedSrc | packedDst);
    resultWord = (packedDst | packedSrc) ^ 0xff000000;
    resultPacked = ~((packedDst | packedSrc) >> 0x10);
    resultShiftedLane = ~((packedDst | packedSrc) >> 8);
    goto setResultPacked3;
  case 10:
    resultShiftedLane = packedDst ^ packedSrc;
    resultAlphaLane = packedSrc ^ packedDst;
    resultWord = packedDst ^ packedSrc;
setResultPacked2:
    resultPacked = resultShiftedLane >> 0x10;
    resultShiftedLane = resultShiftedLane >> 8;
    goto setResultPacked3;
  case 0xb:
    resultWord = packedDst ^ packedSrc ^ 0xff000000;
    resultPacked = ~((packedDst ^ packedSrc) >> 0x10);
    resultShiftedLane = ~((packedDst ^ packedSrc) >> 8);
    resultAlphaLane = ~(packedSrc ^ packedDst);
setResultPacked3:
    resultPacked = (resultShiftedLane & 0xff) << 8 | (resultPacked & 0xff) << 0x10 | resultWord & 0xff000000;
setResultPacked4:
    resultPacked = resultAlphaLane & 0xff | resultPacked;
    goto setUnpackedA;
  case 0xc:
    packedSrcRG = packedSrcRG >> 0x10 & ~(packedDstRG >> 0x10);
    srcRedByte = srcRedByte & 0xff & ~(dstRedByte & 0xff);
    resultPacked = packedSrcRGB >> 8 & ~(packedDstRGB >> 8);
    packedDst = packedSrc & ~packedDst;
    break;
  case 0xd:
    packedSrcRG = packedDstRG >> 0x10 & ~(packedSrcRG >> 0x10);
    srcRedByte = dstRedByte & 0xff & ~(srcRedByte & 0xff);
    resultPacked = packedDstRGB >> 8 & ~(packedSrcRGB >> 8);
    packedDst = packedDst & ~packedSrc;
    break;
  case 0xe:
    packedSrcRG = packedSrcRG >> 0x10 | ~(packedDstRG >> 0x10);
    srcRedByte = srcRedByte & 0xff | ~(dstRedByte & 0xff);
    resultPacked = packedSrcRGB >> 8 | ~(packedDstRGB >> 8);
    packedDst = packedSrc | ~packedDst;
    break;
  case 0xf:
    packedSrcRG = packedDstRG >> 0x10 | ~(packedSrcRG >> 0x10);
    srcRedByte = dstRedByte & 0xff | ~(srcRedByte & 0xff);
    resultPacked = packedDstRGB >> 8 | ~(packedSrcRGB >> 8);
    packedDst = packedDst | ~packedSrc;
    break;
  default:
    resultPacked = 0;
    goto setUnpackedA;
  }
  resultPacked = packedDst & 0xff | (resultPacked & 0xff) << 8 | (packedSrcRG & 0xff) << 0x10 | srcRedByte << 0x18;
setUnpackedA:
  unpackedA = (GH_U2F((unsigned int)((resultPacked & 0xff | 0x4b000000))) - 8388608.0) * FLOAT_97c3acc8;
  unpackedG = (GH_U2F((unsigned int)((resultPacked >> 0x10 & 0xff | 0x4b000000))) - 8388608.0) * FLOAT_97c3acc8;
  unpackedB = (GH_U2F((unsigned int)((resultPacked >> 8 & 0xff | 0x4b000000))) - 8388608.0) * FLOAT_97c3acc8;
  *outColor = (GH_U2F((unsigned int)((resultPacked >> 0x18 | 0x4b000000))) - 8388608.0) * FLOAT_97c3acc8;
  outColor[3] = unpackedA;
  outColor[1] = unpackedG;
  outColor[2] = unpackedB;
  return;
}

/* _InterpreterRasterOpMachine_BufferMask @ 0x97bd7874 (128 bytes) */
int _InterpreterRasterOpMachine_BufferMask(machine, newColor, oldColor, outColor)
  int *machine;
  undefined4 *newColor;
  undefined4 *oldColor;
  undefined4 *outColor;
{
  undefined4 selectedChannel;
  uint writeMaskWord;
  
  writeMaskWord = *(uint *)(*(int *)(*machine + 0xd80) + 0x70);
  if ((writeMaskWord & 0x20000) == 0) {
    selectedChannel = *oldColor;
  }
  else {
    selectedChannel = *newColor;
  }
  *outColor = selectedChannel;
  if ((writeMaskWord & 0x40000) == 0) {
    selectedChannel = oldColor[1];
  }
  else {
    selectedChannel = newColor[1];
  }
  outColor[1] = selectedChannel;
  if ((writeMaskWord & 0x80000) == 0) {
    selectedChannel = oldColor[2];
  }
  else {
    selectedChannel = newColor[2];
  }
  outColor[2] = selectedChannel;
  if ((writeMaskWord & 0x100000) == 0) {
    selectedChannel = oldColor[3];
  }
  else {
    selectedChannel = newColor[3];
  }
  outColor[3] = selectedChannel;
  return (int)machine;
}

/* _InterpreterRasterOpMachineCalculateBlendingFactors @ 0x97bd78f4 (664 bytes) */
int _InterpreterRasterOpMachineCalculateBlendingFactors(factorMode, srcColor, dstColor, constantColor, factorOut)
  undefined4 factorMode;
  float *srcColor;
  float *dstColor;
  float *constantColor;
  float *factorOut;
{
  double oneConst;
  float factorValue;
  double alphaForComplement;
  
  oneConst = DOUBLE_97c30a60;
  switch(factorMode) {
  case 0:
    factorValue = 0.0;
    goto storeFactorOut;
  case 1:
    factorValue = 1.0;
storeFactorOut:
    factorOut[3] = factorValue;
    *factorOut = factorValue;
    factorOut[1] = factorValue;
    factorOut[2] = factorValue;
    return;
  case 2:
    *factorOut = *srcColor;
    factorOut[1] = srcColor[1];
    factorValue = srcColor[2];
    break;
  case 3:
    *factorOut = (float)(DOUBLE_97c30a60 - (double)*srcColor);
    factorOut[1] = (float)(oneConst - (double)srcColor[1]);
    factorValue = srcColor[2];
    goto storeFactorOut2;
  case 4:
    *factorOut = srcColor[3];
    factorOut[1] = srcColor[3];
    factorValue = srcColor[3];
    break;
  case 5:
    *factorOut = (float)(DOUBLE_97c30a60 - (double)srcColor[3]);
    factorOut[1] = (float)(oneConst - (double)srcColor[3]);
    factorValue = srcColor[3];
storeFactorOut2:
    factorOut[2] = (float)(oneConst - (double)factorValue);
    alphaForComplement = (double)srcColor[3];
loopStoreFactorOut:
    factorOut[3] = (float)(oneConst - alphaForComplement);
    return;
  case 6:
    *factorOut = dstColor[3];
    factorOut[1] = dstColor[3];
    factorValue = dstColor[3];
    goto storeFactorOut5;
  case 7:
    *factorOut = (float)(DOUBLE_97c30a60 - (double)dstColor[3]);
    factorOut[1] = (float)(oneConst - (double)dstColor[3]);
    factorValue = dstColor[3];
    goto storeFactorOut6;
  case 8:
    *factorOut = *constantColor;
    factorOut[1] = constantColor[1];
    factorValue = constantColor[2];
    goto storeFactorOut3;
  case 9:
    *factorOut = (float)(DOUBLE_97c30a60 - (double)*constantColor);
    factorOut[1] = (float)(oneConst - (double)constantColor[1]);
    factorValue = constantColor[2];
    goto storeFactorOut4;
  case 10:
    *factorOut = constantColor[3];
    factorOut[1] = constantColor[3];
    factorValue = constantColor[3];
storeFactorOut3:
    factorOut[2] = factorValue;
    factorValue = constantColor[3];
    goto storeFactorOut7;
  case 0xb:
    *factorOut = (float)(DOUBLE_97c30a60 - (double)constantColor[3]);
    factorOut[1] = (float)(oneConst - (double)constantColor[3]);
    factorValue = constantColor[3];
storeFactorOut4:
    factorOut[2] = (float)(oneConst - (double)factorValue);
    alphaForComplement = (double)constantColor[3];
    goto loopStoreFactorOut;
  case 0xc:
    *factorOut = *dstColor;
    factorOut[1] = dstColor[1];
    factorValue = dstColor[2];
storeFactorOut5:
    factorOut[2] = factorValue;
    factorValue = dstColor[3];
    goto storeFactorOut7;
  case 0xd:
    *factorOut = (float)(DOUBLE_97c30a60 - (double)*dstColor);
    factorOut[1] = (float)(oneConst - (double)dstColor[1]);
    factorValue = dstColor[2];
storeFactorOut6:
    factorOut[2] = (float)(oneConst - (double)factorValue);
    alphaForComplement = (double)dstColor[3];
    goto loopStoreFactorOut;
  case 0xe:
    factorValue = (float)(DOUBLE_97c30a60 - (double)dstColor[3]);
    if (srcColor[3] < (float)(DOUBLE_97c30a60 - (double)dstColor[3])) {
      factorValue = srcColor[3];
    }
    factorOut[2] = factorValue;
    factorOut[3] = 1.0;
    *factorOut = factorValue;
    factorOut[1] = factorValue;
    return;
  default:
    return;
  }
  factorOut[2] = factorValue;
  factorValue = srcColor[3];
storeFactorOut7:
  factorOut[3] = factorValue;
  return;
}

/* _InterpreterRasterOpMachineUpdateStencilBuffer @ 0x97bd7bc8 (212 bytes) */
int _InterpreterRasterOpMachineUpdateStencilBuffer(stencilOp, referenceValue, stencilPtr, writeMask)
  undefined4 stencilOp;
  undefined4 referenceValue;
  byte *stencilPtr;
  undefined4 writeMask;
{
  byte wrappedValue;
  byte newValue;
  
  switch(stencilOp) {
  case 0:
    newValue = *stencilPtr & ~(byte)writeMask;
    goto storeStencilPtr2;
  case 1:
    return;
  case 2:
    newValue = *stencilPtr & ~(byte)writeMask;
    goto setNewValue;
  case 3:
    newValue = *stencilPtr;
    (*(unsigned char *)((unsigned char *)&(referenceValue) + 3)) = 0xff;
    if (newValue != 0xff) {
      (*(unsigned char *)((unsigned char *)&(referenceValue) + 3)) = newValue + 1;
    }
    break;
  case 4:
    newValue = *stencilPtr;
    (*(unsigned char *)((unsigned char *)&(referenceValue) + 3)) = 0;
    if (newValue != 0) {
      (*(unsigned char *)((unsigned char *)&(referenceValue) + 3)) = newValue - 1;
    }
    break;
  case 5:
    *stencilPtr = *stencilPtr & ~(byte)writeMask | (byte)writeMask & ~*stencilPtr;
    return;
  case 6:
    newValue = *stencilPtr;
    wrappedValue = newValue + 1;
    goto storeStencilPtr;
  case 7:
    newValue = *stencilPtr;
    wrappedValue = newValue - 1;
storeStencilPtr:
    *stencilPtr = newValue & ~(byte)writeMask | wrappedValue & (byte)writeMask;
    return;
  default:
    return;
  }
  newValue = newValue & ~(byte)writeMask;
setNewValue:
  newValue = newValue | (byte)referenceValue & (byte)writeMask;
storeStencilPtr2:
  *stencilPtr = newValue;
  return;
}

/* _glpRTCAddAChunk_97bd7cbc @ 0x97bd7cbc (48 bytes) */
int _glpRTCAddAChunk_97bd7cbc(chunk, dest)
  int *chunk;
  int *dest;
{
  int word;
  int wordCount;
  
  wordCount = 0;
  word = *chunk;
  while (word != 0) {
    *dest = word;
    wordCount = wordCount + 1;
    chunk = chunk + 1;
    dest = dest + 1;
    word = *chunk;
  }
  return wordCount;
}

/* _PPCRuntimeCompilerCreate @ 0x97bd7cec (88 bytes) */
int _PPCRuntimeCompilerCreate()
{
  int allocation;
  undefined4 ppcTextureSamplerCreateResult;
  
  allocation = _calloc(0xe54,1);
  ppcTextureSamplerCreateResult = _PPCTextureSamplerCreate();
  *(undefined4 *)(allocation + 0xe1c) = ppcTextureSamplerCreateResult;
  _PPCRasterOpMachineInitialise(allocation + 0xe14);
  _PPCRasterOpMachineAttachRuntimeCompiler(allocation + 0xe14,allocation);
  return allocation;
}

/* _PPCRuntimeCompilerInitialise @ 0x97bd7d44 (76 bytes) */
int _PPCRuntimeCompilerInitialise(compiler, optionFlags)
  int compiler;
  undefined4 optionFlags;
{
  *(undefined4 *)(compiler + 0xe0c) = 0xffffffff;
  *(undefined4 *)(compiler + 0xe08) = 0xffffffff;
  *(undefined4 *)(compiler + 0xe4c) = optionFlags;
  _PPCTextureSamplerInitialise(*(undefined4 *)(compiler + 0xe1c));
  ((int (*)())_PPCRuntimeCompilerInitialiseRegisterAllocator)(compiler);
  return ((int (*)())_PPCRuntimeCompilerInitialiseVariableInfo)(compiler);
}

/* _PPCRuntimeCompilerInitialiseRegisterAllocator @ 0x97bd7d90 (156 bytes) */
int _PPCRuntimeCompilerInitialiseRegisterAllocator(compiler)
  int compiler;
{
  uint loopIndex;
  uint optionFlags;
  undefined4 *inUseFlag;
  uint nextIndex;
  int recordsLeft;
  
  *(undefined4 *)(compiler + 0xe44) = 0;
  loopIndex = 0;
  do {
    nextIndex = loopIndex + 1;
    ((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,loopIndex);
    loopIndex = nextIndex;
  } while (nextIndex < 0x20);
  optionFlags = *(uint *)(compiler + 0xe50);
  if ((optionFlags & 1) != 0) {
    recordsLeft = 0xc;
    inUseFlag = (undefined4 *)(compiler + 0x48c);
    do {
      *inUseFlag = 1;
      inUseFlag = inUseFlag + 0xe;
      recordsLeft = recordsLeft + -1;
    } while (recordsLeft != 0);
    optionFlags = *(uint *)(compiler + 0xe50);
  }
  if ((optionFlags & 2) != 0) {
    inUseFlag = (undefined4 *)(compiler + 0xbc4);
    recordsLeft = 0xb;
    do {
      *inUseFlag = 1;
      inUseFlag = inUseFlag + 0xe;
      recordsLeft = recordsLeft + -1;
    } while (recordsLeft != 0);
  }
  return;
}

/* _PPCRuntimeCompilerInitialiseVariableInfo @ 0x97bd7e2c (224 bytes) */
int _PPCRuntimeCompilerInitialiseVariableInfo(compiler)
  int compiler;
{
  int remaining;
  int allocation2;
  undefined4 allocation;
  uint loopIndex2;
  int *bankCountCursor;
  uint loopIndex;
  int programInfo;
  int loopIndex3;
  int elementOffset;
  
  if (*(int *)(compiler + 0xe00) != 0) {
    _free(*(int *)(compiler + 0xe00));
    *(undefined4 *)(compiler + 0xe04) = 0;
    *(undefined4 *)(compiler + 0xe00) = 0;
  }
  programInfo = *(int *)(compiler + 0xe24);
  if (programInfo != 0) {
    loopIndex3 = 0;
    remaining = 4;
    *(undefined4 *)(compiler + 0xe04) = 0;
    bankCountCursor = (int *)(programInfo + 0x84);
    do {
      allocation2 = *bankCountCursor;
      bankCountCursor = bankCountCursor + 3;
      allocation2 = *(int *)(compiler + 0xe04) + allocation2;
      *(int *)(compiler + 0xe04) = allocation2;
      remaining = remaining + -1;
    } while (remaining != 0);
    allocation = _calloc(allocation2,8);
    *(undefined4 *)(compiler + 0xe00) = allocation;
    loopIndex2 = 0;
    do {
      loopIndex = 0;
      if (*(int *)(programInfo + 0x84) != 0) {
        do {
          elementOffset = loopIndex * 0x10;
          loopIndex = loopIndex + 1;
          *(int *)(loopIndex3 * 8 + *(int *)(compiler + 0xe00)) = *(int *)(programInfo + 0x80) + elementOffset;
          loopIndex3 = loopIndex3 + 1;
        } while (loopIndex < *(uint *)(programInfo + 0x84));
      }
      loopIndex2 = loopIndex2 + 1;
      programInfo = programInfo + 0xc;
    } while (loopIndex2 < 4);
  }
  return;
}

/* _PPCRuntimeCompilerFree @ 0x97bd7f0c (80 bytes) */
int _PPCRuntimeCompilerFree(compiler)
  int compiler;
{
  if (*(int *)(compiler + 0xe00) != 0) {
    _free(*(int *)(compiler + 0xe00));
    *(undefined4 *)(compiler + 0xe04) = 0;
    *(undefined4 *)(compiler + 0xe00) = 0;
  }
  _PPCTextureSamplerFree(*(undefined4 *)(compiler + 0xe1c));
  return _free(compiler);
}

/* _PPCRuntimeCompilerOutputAllRegisters @ 0x97bd7f5c (4 bytes) */
int _PPCRuntimeCompilerOutputAllRegisters(arg0)
  int arg0;
{
  return arg0;
}

/* _PPCRuntimeCompilerAttachEmulatorContext @ 0x97bd7f60 (12 bytes) */
int _PPCRuntimeCompilerAttachEmulatorContext(compiler, emulator)
  int compiler;
  undefined4 emulator;
{
  *(undefined4 *)(compiler + 0xe20) = emulator;
  return _PPCRasterOpMachineAttachEmulatorContext(compiler + 0xe14,emulator);
}

/* _PPCRuntimeCompilerAttachEmulatorProgram @ 0x97bd7f6c (8 bytes) */
int _PPCRuntimeCompilerAttachEmulatorProgram(compiler, program)
  int compiler;
  undefined4 program;
{
  *(undefined4 *)(compiler + 0xe24) = program;
  return (int)compiler;
}

/* _PPCRuntimeCompilerSetOptionFlags @ 0x97bd7f74 (16 bytes) */
int _PPCRuntimeCompilerSetOptionFlags(compiler, optionFlags)
  int compiler;
  uint optionFlags;
{
  *(uint *)(compiler + 0xe50) = *(uint *)(compiler + 0xe50) | optionFlags;
  return (int)compiler;
}

/* _PPCRuntimeCompilerCalculateIndirectAddress @ 0x97bd7f84 (224 bytes) */
int _PPCRuntimeCompilerCalculateIndirectAddress(compiler, elementAddress, bankIndex, unusedArg4, relativeInfo, unusedArg6, unusedArg7, unusedArg8)
  int compiler;
  int elementAddress;
  int bankIndex;
  undefined4 unusedArg4;
  undefined4 relativeInfo;
  undefined4 unusedArg6;
  undefined4 unusedArg7;
  undefined4 unusedArg8;
{
  ushort bankMaskLo;
  uint *codeCursor;
  short relativeOffset;
  
  relativeOffset = (short)((uint)relativeInfo >> 0x10);
  codeCursor = *(uint **)(compiler + 0xe30);
  *codeCursor = ((uint)(elementAddress - *(int *)(bankIndex * 0xc + *(int *)(compiler + 0xe24) + 0x80)) >> 4) +
            (int)relativeOffset & 0xffff | 0x39f00000;
  *(uint **)(compiler + 0xe30) = codeCursor + 1;
  bankMaskLo = *(ushort *)(bankIndex * 0xc + *(int *)(compiler + 0xe24) + 0x8a);
  codeCursor[2] = 0x1def0010;
  codeCursor[1] = bankMaskLo | 0x71ef0000;
  *(uint **)(compiler + 0xe30) = codeCursor + 3;
  codeCursor[3] = *(ushort *)(bankIndex * 0xc + *(int *)(compiler + 0xe24) + 0x80) | 0x3ee00000;
  *(uint **)(compiler + 0xe30) = codeCursor + 4;
  codeCursor[4] = *(ushort *)(bankIndex * 0xc + *(int *)(compiler + 0xe24) + 0x82) | 0x62f70000;
  codeCursor[5] = 0x7defba14;
  *(uint **)(compiler + 0xe30) = codeCursor + 6;
  return (int)compiler;
}

/* _PPCRuntimeCompilerLoadRegister @ 0x97bd8064 (2736 bytes) */
int _PPCRuntimeCompilerLoadRegister(compiler, regIndex, opOffsets, opBank, opSwizzle, opIndexInfo, opStorage, opFlags5, opType, opWord7, opWord8, element)
  int *compiler;
  uint regIndex;
  uint *opOffsets;
  undefined4 opBank;
  undefined4 opSwizzle;
  undefined4 opIndexInfo;
  uint opStorage;
  undefined4 opFlags5;
  int opType;
  undefined4 opWord7;
  undefined4 opWord8;
  int element;
{
  int *vectorRegRecord;
  int swizzleDiffers;
  int variableInfo;
  int vectorRegIndex;
  int recordDirtyFlag;
  uint firstWord;
  uint loadWordTemplate;
  uint rtField;
  uint firstOffset;
  uint offsetFromTable;
  uint scanRegister;
  uint scanIndex;
  uint cacheLookupIndex;
  uint *opOffsetList;
  unsigned int ghidra_home[12] = { compiler, regIndex, opOffsets, opBank, opSwizzle, opIndexInfo, opStorage, opFlags5, opType, opWord7, opWord8, element };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots), FOLLOWED BY the stack arguments (entry-sp + 0x38..): the stock indexes bytes of this block (`home + 16 + element`), so it must hold the stack words the stock frame holds behind the home slots (#258) */
  byte swizzleComponent;
  uint *codeCursor;
  int containsResult;
  int elementCopy;
  uint optionFlags;
  undefined4 *emitCursorB;
  uint *emitCursor;
  undefined4 zero;
  uint foundRegister;
  uint matchRegister;
  int bestPartialState;
  int *regRecord;
  undefined1 transferSwizzle [28];
  
  elementCopy = element;
  zero = 0;
  foundRegister = 0;
  (*(unsigned int *)((unsigned char *)ghidra_home + 16)) = opSwizzle;
  bestPartialState = 0;
  (*(unsigned int *)((unsigned char *)ghidra_home + 20)) = opIndexInfo;
  (*(unsigned int *)((unsigned char *)ghidra_home + 24)) = opStorage;
  (*(unsigned int *)((unsigned char *)ghidra_home + 28)) = opFlags5;
  if (compiler[0x393] != 0) {
    regIndex = regIndex + 0x20;
  }
  compiler[regIndex * 0xe + 0xc] = compiler[0x391];
  optionFlags = compiler[0x394];
  compiler[0x391] = compiler[0x391] + 1;
  (*(uint * *)((unsigned char *)ghidra_home + 8)) = opOffsets;
  (*(unsigned int *)((unsigned char *)ghidra_home + 12)) = opBank;
  if ((optionFlags & 4) != 0) {
    cacheLookupIndex = regIndex;
    if (compiler[0x393] != 0) {
      cacheLookupIndex = regIndex - 0x20;
    }
    containsResult = ((int (*)())_PPCRuntimeCompilerRegisterContainsData)(compiler,cacheLookupIndex,opOffsets,opBank,opSwizzle,opIndexInfo,opStorage,opFlags5,opType,
                       opWord7,opWord8,element);
    if (containsResult == 1) {
      return;
    }
    optionFlags = compiler[0x394];
  }
  if (compiler[0x393] == 0) {
    if ((optionFlags & 4) != 0) {
      scanRegister = 0;
      regRecord = compiler;
      do {
        if ((*regRecord == 0) &&
           (bestPartialState = ((int (*)())_PPCRuntimeCompilerRegisterContainsData)(compiler,scanRegister,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),
                                (*(unsigned int *)((unsigned char *)ghidra_home + 20)),(*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType,opWord7,
                                opWord8,elementCopy), bestPartialState == 1)) {
          if (scanRegister != regIndex) {
            codeCursor = (uint *)compiler[0x38c];
            *codeCursor = regIndex << 0x15 | scanRegister << 0xb | 0xfc000090;
            compiler[0x38c] = (int)(codeCursor + 1);
            ((int (*)())_PPCRuntimeCompilerSetRegister)(compiler,regIndex,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),(*(unsigned int *)((unsigned char *)ghidra_home + 20)),
                       (*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType,opWord7,opWord8,0,elementCopy);
            regRecord[0xc] = compiler[0x391];
            goto storeCompiler;
          }
          if (*(char *)((int)regRecord + 0x1a) == (*(char *)((unsigned char *)ghidra_home + 26))) {
            return;
          }
        }
        scanRegister = scanRegister + 1;
        regRecord = regRecord + 0xe;
      } while (scanRegister < 0x20);
    }
    if ((*(char *)((unsigned char *)ghidra_home + 27)) == '\0') {
      if (((*(int *)(compiler[0x389] + 0x38) == 0x8804) ||
          (*(int *)(compiler[0x389] + 0x38) == 0x8b30)) && ((*(ushort *)((unsigned char *)ghidra_home + 24)) == 2)) {
        emitCursor = (uint *)compiler[0x38c];
        *emitCursor = (*(uint * *)((unsigned char *)ghidra_home + 8))[*(byte *)((int)&(*(unsigned int *)((unsigned char *)ghidra_home + 16)) + elementCopy)] & 0xffff | 0xc10d0000;
        swizzleComponent = *(byte *)((int)&(*(unsigned int *)((unsigned char *)ghidra_home + 16)) + elementCopy);
        compiler[0x38c] = (int)(emitCursor + 1);
        offsetFromTable = (*(uint * *)((unsigned char *)ghidra_home + 8))[swizzleComponent];
        codeCursor = emitCursor + 3;
        emitCursor[2] = regIndex << 0x15 | 0xec09433a;
        emitCursor[1] = offsetFromTable & 0xffff | 0xc12c0000;
      }
      else {
        codeCursor = (uint *)compiler[0x38c];
        *codeCursor = regIndex << 0x15 | ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 |
                  (*(uint * *)((unsigned char *)ghidra_home + 8))[*(byte *)((int)&(*(unsigned int *)((unsigned char *)ghidra_home + 16)) + elementCopy)] & 0xffff | 0xc0000000;
        codeCursor = codeCursor + 1;
      }
      compiler[0x38c] = (int)codeCursor;
    }
    else {
      ((int (*)())_PPCRuntimeCompilerCalculateIndirectAddress)(compiler,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),(*(unsigned int *)((unsigned char *)ghidra_home + 20)),
                 (*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType);
      codeCursor = (uint *)compiler[0x38c];
      *codeCursor = (uint)*(byte *)((int)&(*(unsigned int *)((unsigned char *)ghidra_home + 16)) + elementCopy) << 2 | 0x82ef0000;
      codeCursor[1] = regIndex << 0x15 | (((*(unsigned int *)((unsigned char *)ghidra_home + 24)) >> 0x10) + 5) * 0x10000 | 0x7c00bc2e;
      compiler[0x38c] = (int)(codeCursor + 2);
    }
    ((int (*)())_PPCRuntimeCompilerSetRegister)(compiler,regIndex,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),(*(unsigned int *)((unsigned char *)ghidra_home + 20)),
               (*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType,opWord7,opWord8,0,elementCopy);
    return;
  }
  if ((optionFlags & 4) != 0) {
    vectorRegRecord = compiler + 0x1c0;
    scanIndex = 0;
    do {
      matchRegister = scanIndex;
      recordDirtyFlag = *vectorRegRecord;
      vectorRegRecord = vectorRegRecord + 0xe;
      if (recordDirtyFlag == 0) {
        containsResult = ((int (*)())_PPCRuntimeCompilerRegisterContainsData)(compiler,matchRegister,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),
                           (*(unsigned int *)((unsigned char *)ghidra_home + 20)),(*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType,opWord7,opWord8,
                           elementCopy);
        if ((containsResult == 3) && ((*(ushort *)((unsigned char *)ghidra_home + 24)) == 0)) {
          bestPartialState = 3;
          foundRegister = matchRegister;
        }
        else if (containsResult - 1U < 2) break;
      }
      scanIndex = matchRegister + 1;
      matchRegister = foundRegister;
      containsResult = bestPartialState;
    } while (scanIndex < 0x20);
    if (containsResult != 0) {
      vectorRegIndex = regIndex - 0x20;
      codeCursor = (uint *)compiler[0x38c];
      *codeCursor = vectorRegIndex * 0x200000 | matchRegister << 0x10 | matchRegister << 0xb | 0x10000484;
      compiler[0x38c] = (int)(codeCursor + 1);
      swizzleDiffers = _memcmp(compiler + matchRegister * 0xe + 0x1c4,&(*(unsigned int *)((unsigned char *)ghidra_home + 16)),4);
      if (swizzleDiffers != 0) {
        _PPCRuntimeCompilerBuildTransferSwizzle
                  (transferSwizzle,compiler + matchRegister * 0xe + 0x1c4,&(*(unsigned int *)((unsigned char *)ghidra_home + 16)));
        _PPCRuntimeCompilerSwizzleRegisterAV(compiler,vectorRegIndex,transferSwizzle);
      }
      ((int (*)())_PPCRuntimeCompilerSetRegister)(compiler,vectorRegIndex,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),(*(unsigned int *)((unsigned char *)ghidra_home + 20)),
                 (*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType,opWord7,opWord8,0,elementCopy);
      compiler[matchRegister * 0xe + 0x1cc] = compiler[0x391];
storeCompiler:
      compiler[0x391] = compiler[0x391] + 1;
      return;
    }
  }
  opOffsetList = (*(uint * *)((unsigned char *)ghidra_home + 8));
  if (((*(int *)(compiler[0x389] + 0x38) == 0x8804) || (*(int *)(compiler[0x389] + 0x38) == 0x8b30))
     && ((*(ushort *)((unsigned char *)ghidra_home + 24)) == 2)) {
    if ((compiler[0x394] & 8U) == 0) {
      firstOffset = *(*(uint * *)((unsigned char *)ghidra_home + 8));
    }
    else {
      firstOffset = 0;
      if (*(*(uint * *)((unsigned char *)ghidra_home + 8)) != 0) {
        codeCursor = (uint *)compiler[0x38c];
        *codeCursor = *(*(uint * *)((unsigned char *)ghidra_home + 8)) & 0xffff | 0x39e00000;
        codeCursor[1] = 0x10c0728c;
        rtField = (regIndex - 0x20) * 0x200000;
        codeCursor[2] = 0x7c6d78ce;
        codeCursor[3] = 0x10a3728c;
        codeCursor[4] = 0x7c8c78ce;
        codeCursor[5] = rtField | 0x100419ae;
        codeCursor[6] = rtField | (regIndex - 0x20) * 0x10000 | 0x1000396e;
        compiler[0x38c] = (int)(codeCursor + 7);
        goto callPPCRuntimeCompilerSwizzleRegisterAV;
      }
    }
    codeCursor = (uint *)compiler[0x38c];
    *codeCursor = firstOffset & 0xffff | 0x39e00000;
    codeCursor[1] = 0x7c6d78ce;
    codeCursor[2] = 0x7c8c78ce;
    codeCursor[3] = 0x10c0728c;
    codeCursor[4] = (regIndex - 0x20) * 0x200000 | 0x100419ae;
    compiler[0x38c] = (int)(codeCursor + 5);
    goto callPPCRuntimeCompilerSwizzleRegisterAV;
  }
  if ((*(char *)((unsigned char *)ghidra_home + 27)) == '\0') {
    firstOffset = *(*(uint * *)((unsigned char *)ghidra_home + 8));
    if (((((firstOffset & 0xf) != 0) || ((*(uint * *)((unsigned char *)ghidra_home + 8))[1] != firstOffset + 4)) ||
        ((*(uint * *)((unsigned char *)ghidra_home + 8))[2] != firstOffset + 8)) || ((*(uint * *)((unsigned char *)ghidra_home + 8))[3] != firstOffset + 0xc)) {
      codeCursor = (uint *)compiler[0x38c];
      *codeCursor = ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | firstOffset & 0xffff | 0xc0000000;
      compiler[0x38c] = (int)(codeCursor + 1);
      codeCursor[1] = ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | (uint)*(ushort *)((int)(*(uint * *)((unsigned char *)ghidra_home + 8)) + 6) |
                  0xc0200000;
      compiler[0x38c] = (int)(codeCursor + 2);
      codeCursor[2] = ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | (uint)*(ushort *)((int)(*(uint * *)((unsigned char *)ghidra_home + 8)) + 10) |
                  0xc0400000;
      compiler[0x38c] = (int)(codeCursor + 3);
      codeCursor[3] = ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | (uint)*(ushort *)((int)(*(uint * *)((unsigned char *)ghidra_home + 8)) + 0xe) |
                  0xc0600000;
      codeCursor[4] = 0xd0030200;
      codeCursor[5] = 0xd0230204;
      codeCursor[6] = 0xd0430208;
      codeCursor[7] = 0xd063020c;
      codeCursor[8] = 0x39e00200;
      codeCursor[9] = (regIndex - 0x20) * 0x200000 | 0x7c0378ce;
      compiler[0x38c] = (int)(codeCursor + 10);
      goto setZero;
    }
    if (firstOffset != 0) {
      codeCursor = (uint *)compiler[0x38c];
      *codeCursor = firstOffset & 0xffff | 0x39e00000;
      loadWordTemplate = (regIndex - 0x20) * 0x200000 | ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | 0x7c0078ce;
      goto storeCodeCursor;
    }
    codeCursor = (uint *)compiler[0x38c];
    *codeCursor = (regIndex - 0x20) * 0x200000 | ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x800 | 0x7c0000ce;
    compiler[0x38c] = (int)(codeCursor + 1);
  }
  else {
    if ((*(ushort *)((unsigned char *)ghidra_home + 24)) == 0) {
      ((int (*)())_PPCRuntimeCompilerSaveAllTemporariesToMemory)(compiler);
    }
    ((int (*)())_PPCRuntimeCompilerCalculateIndirectAddress)(compiler,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),(*(unsigned int *)((unsigned char *)ghidra_home + 20)),(*(unsigned int *)((unsigned char *)ghidra_home + 24)),
               (*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType);
    firstWord = *opOffsetList;
    if ((((firstWord & 0xf) == 0) && (opOffsetList[1] == firstWord + 4)) &&
       ((opOffsetList[2] == firstWord + 8 && (opOffsetList[3] == firstWord + 0xc)))) {
      codeCursor = (uint *)compiler[0x38c];
      *codeCursor = 0x82ef0000;
      loadWordTemplate = (regIndex - 0x20) * 0x200000 | ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | 0x7c00b8ce;
storeCodeCursor:
      codeCursor[1] = loadWordTemplate;
      compiler[0x38c] = (int)(codeCursor + 2);
    }
    else {
      emitCursorB = (undefined4 *)compiler[0x38c];
      *emitCursorB = 0x82ef0000;
      emitCursorB[1] = ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | 0x7c00bc2e;
      emitCursorB[2] = 0x82ef0004;
      emitCursorB[3] = ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | 0x7c20bc2e;
      emitCursorB[4] = 0x82ef0008;
      emitCursorB[5] = ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | 0x7c40bc2e;
      emitCursorB[6] = 0x82ef000c;
      emitCursorB[7] = ((*(ushort *)((unsigned char *)ghidra_home + 24)) + 5) * 0x10000 | 0x7c60bc2e;
      emitCursorB[8] = 0xd0030200;
      emitCursorB[9] = 0xd0230204;
      emitCursorB[10] = 0xd0430208;
      emitCursorB[0xb] = 0xd063020c;
      emitCursorB[0xc] = 0x39e00200;
      emitCursorB[0xd] = (regIndex - 0x20) * 0x200000 | 0x7c0378ce;
      compiler[0x38c] = (int)(emitCursorB + 0xe);
setZero:
      zero = 1;
    }
  }
  if (opType - 3U < 2) {
    codeCursor = (uint *)compiler[0x38c];
    *codeCursor = (regIndex - 0x20) * 0x200000 | (regIndex - 0x20) * 0x800 | 0x1000034a;
    compiler[0x38c] = (int)(codeCursor + 1);
  }
callPPCRuntimeCompilerSwizzleRegisterAV:
  _PPCRuntimeCompilerSwizzleRegisterAV(compiler,regIndex - 0x20,&(*(unsigned int *)((unsigned char *)ghidra_home + 16)));
  ((int (*)())_PPCRuntimeCompilerSetRegister)(compiler,regIndex - 0x20,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),(*(unsigned int *)((unsigned char *)ghidra_home + 20)),
             (*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType,opWord7,opWord8,zero,elementCopy);
  variableInfo = _PPCRuntimeCompilerFindVariableInfo
                    (compiler,(*(uint * *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),(*(unsigned int *)((unsigned char *)ghidra_home + 20)),
                     (*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opType);
  *(undefined4 *)(variableInfo + 4) = 0;
  return;
}

#define transferSel0_IDX 0
#define transferSel1_IDX 1
#define transferSel2_IDX 2
#define transferSel3_IDX 3
/* _PPCRuntimeCompilerBackupRegister @ 0x97bd8b14 (2144 bytes) */
int _PPCRuntimeCompilerBackupRegister(compiler, regIndex)
  int *compiler;
  uint regIndex;
{
  uint loopIndex3;
  uint *codeCursor2;
  undefined4 *codeCursor;
  uint registerLimit;
  int recordWord7;
  int variableInfo2;
  int componentSlot;
  int componentsRemaining;
  uint targetReg;
  uint bankFirstReg;
  int variableInfo;
  int componentUsed;
  int vectorRecordOffset;
  int containsResult;
  int vectorMode;
  uint loopIndex2;
  uint loopIndex;
  char selectByte;
  byte componentSelect;
  bool foundCandidate;
  undefined4 instWord;
  byte *selectCursor;
  undefined4 *codeCursor3;
  uint scanIndex;
  uint *codeCursor4;
  int *flagCursor;
  int vectorModeLoaded;
  int *regRecord;
  uint nextComponent;
  int *usedFlags;
  uint rotateWords;
  int regsLeft;
  int bestAge;
  uint candidateReg;
  int recordOffset;
  uint vectorRegIndex;
  uint bankIndex;
  int componentUsedFlags [4];
  byte transferSel [4];
  undefined4 identitySwizzle;
  undefined4 newSwizzleWord;
  
  vectorMode = compiler[0x393];
  candidateReg = 0;
  bestAge = 0;
  foundCandidate = false;
  if (vectorMode != 0) {
    regIndex = regIndex + 0x20;
  }
  recordOffset = regIndex * 0x38;
  if (compiler[regIndex * 0xe] == 0) {
    loopIndex = 0;
    regRecord = compiler;
    do {
      if (vectorMode == 0) {
        if (((loopIndex != regIndex) && (*regRecord == 0)) && (regRecord[0xb] != 0)) {
          containsResult = ((int (*)())_PPCRuntimeCompilerRegisterContainsData)(compiler,loopIndex,compiler[regIndex * 0xe + 2],compiler[regIndex * 0xe + 3],
                              compiler[regIndex * 0xe + 4],compiler[regIndex * 0xe + 5],
                              compiler[regIndex * 0xe + 6],compiler[regIndex * 0xe + 7],
                              compiler[regIndex * 0xe + 8],compiler[regIndex * 0xe + 9],
                              compiler[regIndex * 0xe + 10],compiler[regIndex * 0xe + 1]);
          if (containsResult == 1) {
            return;
          }
          goto setVectorMode;
        }
      }
      else if (((loopIndex != regIndex - 0x20) && (regRecord[0x1c0] == 0)) && (regRecord[0x1cb] != 0)) {
        containsResult = ((int (*)())_PPCRuntimeCompilerRegisterContainsData)(compiler,loopIndex,compiler[regIndex * 0xe + 2],compiler[regIndex * 0xe + 3],
                            compiler[regIndex * 0xe + 4],compiler[regIndex * 0xe + 5],
                            compiler[regIndex * 0xe + 6],compiler[regIndex * 0xe + 7],
                            compiler[regIndex * 0xe + 8],compiler[regIndex * 0xe + 9],
                            compiler[regIndex * 0xe + 10],compiler[regIndex * 0xe + 1]);
        if (containsResult - 1U < 2) {
          return;
        }
setVectorMode:
        vectorMode = compiler[0x393];
      }
      loopIndex = loopIndex + 1;
      regRecord = regRecord + 0xe;
    } while (loopIndex < 0x20);
    vectorModeLoaded = 0;
    if (vectorMode != 0) {
      vectorRegIndex = regIndex - 0x20;
      loopIndex2 = 0;
      vectorRecordOffset = vectorRegIndex * 0x38 + 0x708;
      regRecord = compiler;
      do {
        if (((loopIndex2 != vectorRegIndex) && (regRecord[0x1c0] == 0)) &&
           ((regRecord[0x1cb] != 0 &&
            ((vectorModeLoaded = _memcmp(regRecord[0x1c2],compiler[regIndex * 0xe + 2],0x10), vectorModeLoaded == 0 &&
             (*(short *)(regRecord + 0x1c6) == *(short *)(compiler + regIndex * 0xe + 6))))))) {
          identitySwizzle = 0x10203;
          if (((uint)compiler[vectorRegIndex * 0xe + 0x1c4] >> 8 !=
               (compiler[vectorRegIndex * 0xe + 0x1c4] & 0xffffffU)) &&
             (((*(char *)(compiler + vectorRegIndex * 0xe + 0x1c4) != '\0' &&
               (*(char *)(compiler + vectorRegIndex * 0xe + 0x1c4) != -1)) ||
              ((((selectByte = *(char *)((int)compiler + vectorRegIndex * 0x38 + 0x711), selectByte != '\x01' &&
                 (selectByte != -1)) ||
                ((selectByte = *(char *)((int)compiler + vectorRegIndex * 0x38 + 0x712), selectByte != '\x02' &&
                 (selectByte != -1)))) ||
               ((selectByte = *(char *)((int)compiler + vectorRegIndex * 0x38 + 0x713), selectByte != '\x03' &&
                (selectByte != -1)))))))) {
            _PPCRuntimeCompilerBuildTransferSwizzle
                      (&transferSel[transferSel0_IDX],compiler + vectorRegIndex * 0xe + 0x1c4,&identitySwizzle);
            _PPCRuntimeCompilerSwizzleRegisterAV(compiler,vectorRegIndex,&transferSel[transferSel0_IDX]);
            newSwizzleWord = CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)
                                                   ((int)compiler + (uint)transferSel[transferSel0_IDX] + vectorRecordOffset + 8),
                                                  *(undefined1 *)
                                                   ((int)compiler + (uint)transferSel[transferSel1_IDX] + vectorRecordOffset + 8)),
                                         *(undefined1 *)((int)compiler + (uint)transferSel[transferSel2_IDX] + vectorRecordOffset + 8)
                                        ),
                                *(undefined1 *)((int)compiler + (uint)transferSel[transferSel3_IDX] + vectorRecordOffset + 8));
            compiler[vectorRegIndex * 0xe + 0x1c4] = newSwizzleWord;
          }
          if (((uint)regRecord[0x1c4] >> 8 != (regRecord[0x1c4] & 0xffffffU)) &&
             (((((*(char *)(regRecord + 0x1c4) != '\0' && (*(char *)(regRecord + 0x1c4) != -1)) ||
                ((*(char *)((int)regRecord + 0x711) != '\x01' &&
                 (*(char *)((int)regRecord + 0x711) != -1)))) ||
               ((*(char *)((int)regRecord + 0x712) != '\x02' &&
                (*(char *)((int)regRecord + 0x712) != -1)))) ||
              ((*(char *)((int)regRecord + 0x713) != '\x03' && (*(char *)((int)regRecord + 0x713) != -1)
               ))))) {
            _PPCRuntimeCompilerBuildTransferSwizzle(&transferSel[transferSel0_IDX],regRecord + 0x1c4,&identitySwizzle);
            _PPCRuntimeCompilerSwizzleRegisterAV(compiler,loopIndex2,&transferSel[transferSel0_IDX]);
            newSwizzleWord = CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)((int)regRecord + transferSel[transferSel0_IDX] + 0x710),
                                                  *(undefined1 *)((int)regRecord + transferSel[transferSel1_IDX] + 0x710)),
                                         *(undefined1 *)((int)regRecord + transferSel[transferSel2_IDX] + 0x710)),
                                *(undefined1 *)((int)regRecord + transferSel[transferSel3_IDX] + 0x710));
            regRecord[0x1c4] = newSwizzleWord;
          }
          componentUsedFlags[3] = 0;
          componentsRemaining = 4;
          componentUsedFlags[0] = 0;
          componentUsedFlags[1] = 0;
          usedFlags = componentUsedFlags;
          componentUsedFlags[2] = 0;
          selectCursor = (byte *)(compiler + vectorRegIndex * 0xe + 0x1c4);
          do {
            componentSelect = *selectCursor;
            selectCursor = selectCursor + 1;
            if (componentSelect < 4) {
              usedFlags[componentSelect] = 1;
            }
            componentsRemaining = componentsRemaining + -1;
          } while (componentsRemaining != 0);
          if (componentUsedFlags[0] + componentUsedFlags[1] + componentUsedFlags[2] + componentUsedFlags[3] == 1) {
            if (componentUsedFlags[0] == 0) {
              if (componentUsedFlags[1] == 0) {
                if (componentUsedFlags[2] == 0) {
                  if (componentUsedFlags[3] == 0) goto setCodeCursor2;
                  codeCursor3 = (undefined4 *)compiler[0x38c];
                  instWord = 0x106d6c84;
                }
                else {
                  codeCursor3 = (undefined4 *)compiler[0x38c];
                  instWord = 0x106d492c;
                }
              }
              else {
                codeCursor3 = (undefined4 *)compiler[0x38c];
                instWord = 0x106d4a2c;
              }
            }
            else {
              codeCursor3 = (undefined4 *)compiler[0x38c];
              instWord = 0x106d4b2c;
            }
            *codeCursor3 = instWord;
            compiler[0x38c] = (int)(codeCursor3 + 1);
          }
          else {
            codeCursor = (undefined4 *)compiler[0x38c];
            *codeCursor = 0x10836a8c;
            codeCursor[1] = 0x10694c84;
            compiler[0x38c] = (int)(codeCursor + 2);
            loopIndex3 = 0;
            do {
              nextComponent = loopIndex3 + 1;
              if (usedFlags[loopIndex3] != 0) {
                rotateWords = 3 - loopIndex3;
                if (nextComponent < 4) {
                  flagCursor = usedFlags + nextComponent;
                  scanIndex = nextComponent;
                  do {
                    componentSlot = *flagCursor;
                    flagCursor = flagCursor + 1;
                    if (componentSlot != 0) {
                      rotateWords = (scanIndex - loopIndex3) - 1;
                      break;
                    }
                    scanIndex = scanIndex + 1;
                  } while (scanIndex < 4);
                }
                codeCursor = (undefined4 *)compiler[0x38c];
                *codeCursor = 0x1063212c;
                compiler[0x38c] = (int)(codeCursor + 1);
                if (rotateWords != 0) {
                  codeCursor[1] = (rotateWords & 3) << 8 | 0x1063482c;
                  compiler[0x38c] = (int)(codeCursor + 2);
                }
              }
              loopIndex3 = nextComponent;
            } while (nextComponent < 4);
          }
setCodeCursor2:
          codeCursor2 = (uint *)compiler[0x38c];
          regRecord = regRecord + 0x1c4;
          *codeCursor2 = loopIndex2 << 0x15 | loopIndex2 << 0x10 | vectorRegIndex * 0x800 | 0x100000ea;
          componentsRemaining = 4;
          compiler[0x38c] = (int)(codeCursor2 + 1);
          flagCursor = compiler + vectorRegIndex * 0xe + 0x1c4;
          do {
            componentUsed = *usedFlags;
            usedFlags = usedFlags + 1;
            if (componentUsed != 0) {
              *(undefined1 *)regRecord = *(undefined1 *)flagCursor;
            }
            flagCursor = (int *)((int)flagCursor + 1);
            regRecord = (int *)((int)regRecord + 1);
            componentsRemaining = componentsRemaining + -1;
          } while (componentsRemaining != 0);
          return;
        }
        loopIndex2 = loopIndex2 + 1;
        regRecord = regRecord + 0xe;
      } while (loopIndex2 < 0x20);
      vectorModeLoaded = compiler[0x393];
    }
    if (((vectorModeLoaded != 0) && (*(short *)(compiler + regIndex * 0xe + 6) == 0)) &&
       ((*(char *)(compiler + regIndex * 0xe + 4) == -1 ||
        (((*(char *)((int)compiler + recordOffset + 0x11) == -1 ||
          (*(char *)((int)compiler + recordOffset + 0x12) == -1)) ||
         (*(char *)((int)compiler + recordOffset + 0x13) == -1)))))) {
      variableInfo = _PPCRuntimeCompilerFindVariableInfo
                         (compiler,compiler[regIndex * 0xe + 2],compiler[regIndex * 0xe + 3],
                          compiler[regIndex * 0xe + 4],compiler[regIndex * 0xe + 5],
                          compiler[regIndex * 0xe + 6],compiler[regIndex * 0xe + 7],
                          compiler[regIndex * 0xe + 8]);
      if (*(int *)(variableInfo + 4) != 0) {
        ((int (*)())_PPCRuntimeCompilerSaveRegisterToMemory)(compiler,regIndex - 0x20);
        ((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,regIndex - 0x20);
        return;
      }
      vectorModeLoaded = compiler[0x393];
    }
    bankIndex = (uint)(vectorModeLoaded != 0);
    bankFirstReg = bankIndex * 0x20;
    if (vectorModeLoaded == 0) {
      registerLimit = 0x20;
    }
    else {
      registerLimit = 0x40;
    }
    if (bankFirstReg < registerLimit) {
      regsLeft = registerLimit + bankIndex * -0x20;
      regRecord = compiler + bankIndex * 0x1c0;
      do {
        if (((bankFirstReg != regIndex) && (regRecord[0xb] != 0)) &&
           ((bestAge <= compiler[0x391] - regRecord[0xc] && (regRecord[0xd] == 0)))) {
          foundCandidate = true;
          bestAge = compiler[0x391] - regRecord[0xc];
          candidateReg = bankFirstReg;
        }
        bankFirstReg = bankFirstReg + 1;
        regRecord = regRecord + 0xe;
        regsLeft = regsLeft + -1;
      } while (regsLeft != 0);
      if (foundCandidate) {
        if ((*(short *)(compiler + candidateReg * 0xe + 6) == 0) && (compiler[candidateReg * 0xe] == 0)) {
          if (vectorModeLoaded == 0) {
            ((int (*)())_PPCRuntimeCompilerSaveRegisterToMemory)(compiler,candidateReg);
          }
          else {
            ((int (*)())_PPCRuntimeCompilerSaveRegisterToMemory)(compiler,candidateReg - 0x20);
            variableInfo2 = _PPCRuntimeCompilerFindVariableInfo
                               (compiler,compiler[candidateReg * 0xe + 2],compiler[candidateReg * 0xe + 3],
                                compiler[candidateReg * 0xe + 4],compiler[candidateReg * 0xe + 5],
                                compiler[candidateReg * 0xe + 6],compiler[candidateReg * 0xe + 7],
                                compiler[candidateReg * 0xe + 8]);
            *(undefined4 *)(variableInfo2 + 4) = 1;
          }
          vectorModeLoaded = compiler[0x393];
        }
        if (vectorModeLoaded == 0) {
          recordWord7 = compiler[regIndex * 0xe + 7];
          targetReg = candidateReg;
        }
        else {
          recordWord7 = compiler[regIndex * 0xe + 7];
          targetReg = candidateReg - 0x20;
        }
        ((int (*)())_PPCRuntimeCompilerSetRegister)(compiler,targetReg,compiler[regIndex * 0xe + 2],compiler[regIndex * 0xe + 3],
                   compiler[regIndex * 0xe + 4],compiler[regIndex * 0xe + 5],compiler[regIndex * 0xe + 6],
                   recordWord7,compiler[regIndex * 0xe + 8],compiler[regIndex * 0xe + 9],
                   compiler[regIndex * 0xe + 10],compiler[regIndex * 0xe + 0xd],
                   compiler[regIndex * 0xe + 1]);
        if (compiler[0x393] == 0) {
          codeCursor4 = (uint *)compiler[0x38c];
          candidateReg = candidateReg << 0x15 | regIndex << 0xb | 0xfc000090;
        }
        else {
          codeCursor4 = (uint *)compiler[0x38c];
          candidateReg = (candidateReg - 0x20) * 0x200000 | (regIndex - 0x20) * 0x10000 |
                   (regIndex - 0x20) * 0x800 | 0x10000484;
        }
        *codeCursor4 = candidateReg;
        compiler[0x38c] = (int)(codeCursor4 + 1);
        return;
      }
    }
    if (*(short *)(compiler + regIndex * 0xe + 6) == 0) {
      if (vectorModeLoaded != 0) {
        regIndex = regIndex - 0x20;
      }
      ((int (*)())_PPCRuntimeCompilerSaveRegisterToMemory)(compiler,regIndex);
    }
  }
  return;
}

#undef transferSel0_IDX
#undef transferSel1_IDX
#undef transferSel2_IDX
#undef transferSel3_IDX
/* _PPCRuntimeCompilerSaveAllTemporariesToMemory @ 0x97bd9374 (120 bytes) */
int _PPCRuntimeCompilerSaveAllTemporariesToMemory(compiler)
  int compiler;
{
  int rr_;
  uint recordIndex;
  uint loopIndex;
  
  rr_ = (int)compiler;
  loopIndex = 0;
  do {
    recordIndex = loopIndex;
    if (*(int *)(compiler + 0xe4c) != 0) {
      recordIndex = loopIndex + 0x20;
    }
    if (*(short *)(recordIndex * 0x38 + compiler + 0x18) == 0) {
      rr_ = (int)((int (*)())_PPCRuntimeCompilerSaveRegisterToMemory)(compiler,loopIndex);
      rr_ = (int)((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,loopIndex);
    }
    loopIndex = loopIndex + 1;
  } while (loopIndex < 0x20);
  return rr_;
}

/* _PPCRuntimeCompilerSaveRegisterToMemory @ 0x97bd93ec (1400 bytes) */
int _PPCRuntimeCompilerSaveRegisterToMemory(compiler, regIndex)
  int compiler;
  int regIndex;
{
  uint fieldInstWord2;
  int fieldInstWord;
  uint *codeCursor2;
  uint *offsetTable;
  uint vectorInstWord;
  undefined4 vectorInstWord2;
  int programTarget;
  undefined4 *codeCursor;
  uint *codeWritePtr;
  uint ppcInstWord;
  int scalarRecord;
  /* the stock frame slots of this function as ONE object (#323), members at their stock offsets (struct offset = stock distance below the caller r1 + 80; base -80); size, alignment and place as the link step's ghidra_frame array. The names below are views of the object (rewrites.mirror_frame writes the same expressions): */
  struct {
    uint *descOffsetsSlot;   /* -0x50 */
    undefined4 descBankSlot;   /* -0x4c */
    undefined4 descSwizzleSlot;   /* -0x48 */
    undefined4 descIndexInfoSlot;   /* -0x44 */
    undefined4 descStorageSlot;   /* -0x40 */
    undefined4 descFlags5Slot;   /* -0x3c */
    undefined4 descTypeSlot;   /* -0x38 */
    uint descWriteMaskSlot;   /* -0x34 */
    undefined1 tail_pad [64];
  } fr __attribute__((aligned(8)));
  #define descOffsets (*((uint * *)((char *)&fr + 0)))
  #define descBank (*((unsigned int *)((char *)&fr + 4)))
  #define descSwizzle (*((unsigned int *)((char *)&fr + 8)))
  #define descIndexInfo (*((unsigned int *)((char *)&fr + 12)))
  #define descStorage (*((unsigned int *)((char *)&fr + 16)))
  #define descFlags5 (*((unsigned int *)((char *)&fr + 20)))
  #define descType (*((unsigned int *)((char *)&fr + 24)))
  #define descWriteMask (*((unsigned int *)((char *)&fr + 28)))
  
  if (*(int *)(compiler + 0xe4c) == 0) {
    scalarRecord = regIndex * 0x38 + compiler;
    if (*(int *)(compiler + regIndex * 0x38) != 0) {
      return;
    }
    codeWritePtr = *(uint **)(compiler + 0xe30);
    vectorInstWord = regIndex << 0x15 | (*(ushort *)(scalarRecord + 0x18) + 5) * 0x10000 |
            *(uint *)((uint)*(byte *)(scalarRecord + *(int *)(scalarRecord + 4) + 0x10) * 4 + *(int *)(scalarRecord + 8))
            & 0xffff | 0xd0000000;
loopStoreCodeWritePtr:
    *codeWritePtr = vectorInstWord;
  }
  else {
    fieldInstWord = regIndex * 0x38 + compiler;
    if (*(int *)(fieldInstWord + 0x700) != 0) {
      return;
    }
    _memcpy(&descOffsets,fieldInstWord + 0x708,0x24);
    offsetTable = descOffsets;
    fieldInstWord = *(ushort *)(fieldInstWord + 0x718) + 5;
    _PPEmulatorVariableMaskFromSwizzle(&descOffsets);
    if ((*(unsigned char *)((unsigned char *)&(descWriteMask) + 0)) == '\x0f') {
      programTarget = *(int *)(*(int *)(compiler + 0xe24) + 0x38);
      if ((((programTarget == 0x8804) || (programTarget == 0x8b30)) && ((*(unsigned short *)((unsigned char *)&(descStorage) + 0)) == 1)) && (*offsetTable == 0)) {
        codeCursor2 = *(uint **)(compiler + 0xe30);
        *codeCursor2 = regIndex << 0x10 | regIndex << 0xb | 0x12600484;
        *(uint **)(compiler + 0xe30) = codeCursor2 + 1;
        return;
      }
      if ((char)descStorage == '\0') {
        if (*offsetTable == 0) {
          codeWritePtr = *(uint **)(compiler + 0xe30);
          vectorInstWord = regIndex << 0x15 | fieldInstWord * 0x800 | 0x7c0001ce;
          goto loopStoreCodeWritePtr;
        }
        codeCursor2 = *(uint **)(compiler + 0xe30);
        ppcInstWord = *offsetTable & 0xffff | 0x39e00000;
        fieldInstWord2 = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c0079ce;
      }
      else {
        ((int (*)())_PPCRuntimeCompilerCalculateIndirectAddress)(compiler,descOffsets,descBank,descSwizzle,descIndexInfo,descStorage,descFlags5,descType);
        ppcInstWord = 0x82ef0000;
        codeCursor2 = *(uint **)(compiler + 0xe30);
        fieldInstWord2 = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00b9ce;
      }
    }
    else {
      programTarget = *(int *)(*(int *)(compiler + 0xe24) + 0x38);
      if (((programTarget == 0x8804) || (programTarget == 0x8b30)) && ((*(unsigned short *)((unsigned char *)&(descStorage) + 0)) == 1)) {
        codeCursor = *(undefined4 **)(compiler + 0xe30);
        codeCursor[1] = 0x10836a8c;
        *codeCursor = 0x10694c84;
        *(undefined4 **)(compiler + 0xe30) = codeCursor + 3;
        vectorInstWord2 = 0x1063212c;
        if ((descWriteMask & 0x1000000) == 0) {
          vectorInstWord2 = 0x1063492c;
        }
        codeCursor[2] = vectorInstWord2;
        codeCursor = *(undefined4 **)(compiler + 0xe30);
        vectorInstWord2 = 0x1063212c;
        *(undefined4 **)(compiler + 0xe30) = codeCursor + 1;
        if ((descWriteMask & 0x2000000) == 0) {
          vectorInstWord2 = 0x1063492c;
        }
        *codeCursor = vectorInstWord2;
        codeCursor = *(undefined4 **)(compiler + 0xe30);
        vectorInstWord2 = 0x1063212c;
        *(undefined4 **)(compiler + 0xe30) = codeCursor + 1;
        if ((descWriteMask & 0x4000000) == 0) {
          vectorInstWord2 = 0x1063492c;
        }
        *codeCursor = vectorInstWord2;
        codeCursor = *(undefined4 **)(compiler + 0xe30);
        vectorInstWord2 = 0x1063212c;
        *(undefined4 **)(compiler + 0xe30) = codeCursor + 1;
        if ((descWriteMask & 0x8000000) == 0) {
          vectorInstWord2 = 0x1063492c;
        }
        *codeCursor = vectorInstWord2;
        codeWritePtr = *(uint **)(compiler + 0xe30);
        vectorInstWord = regIndex << 0xb | 0x127300ea;
        goto loopStoreCodeWritePtr;
      }
      programTarget = *(int *)(*(int *)(compiler + 0xe24) + 0x38);
      if (((programTarget == 0x8804) || (programTarget == 0x8b30)) && ((*(unsigned short *)((unsigned char *)&(descStorage) + 0)) == 9)) {
        codeCursor = *(undefined4 **)(compiler + 0xe30);
        *codeCursor = 0x39e00210;
        codeCursor[1] = regIndex << 0x15 | 0x7c0379ce;
        codeWritePtr = codeCursor + 3;
        codeCursor[2] = 0xc1a30218;
        goto storeCompiler;
      }
      if ((char)descStorage == '\0') {
        if ((descWriteMask & 0x1000000) != 0) {
          codeCursor2 = *(uint **)(compiler + 0xe30);
          *codeCursor2 = (ushort)*offsetTable | 0x39e00000;
          codeCursor2[1] = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00798e;
          *(uint **)(compiler + 0xe30) = codeCursor2 + 2;
        }
        if ((descWriteMask & 0x2000000) != 0) {
          codeCursor2 = *(uint **)(compiler + 0xe30);
          *codeCursor2 = *(ushort *)((int)offsetTable + 6) | 0x39e00000;
          codeCursor2[1] = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00798e;
          *(uint **)(compiler + 0xe30) = codeCursor2 + 2;
        }
        if ((descWriteMask & 0x4000000) != 0) {
          codeCursor2 = *(uint **)(compiler + 0xe30);
          *codeCursor2 = *(ushort *)((int)offsetTable + 10) | 0x39e00000;
          codeCursor2[1] = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00798e;
          *(uint **)(compiler + 0xe30) = codeCursor2 + 2;
        }
        if ((descWriteMask & 0x8000000) == 0) {
          return;
        }
        codeCursor2 = *(uint **)(compiler + 0xe30);
        ppcInstWord = *(ushort *)((int)offsetTable + 0xe) | 0x39e00000;
        fieldInstWord2 = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00798e;
      }
      else {
        ((int (*)())_PPCRuntimeCompilerCalculateIndirectAddress)(compiler,descOffsets,descBank,descSwizzle,descIndexInfo,descStorage,descFlags5,descType);
        if ((descWriteMask & 0x1000000) != 0) {
          codeCursor = *(undefined4 **)(compiler + 0xe30);
          *codeCursor = 0x82ef0000;
          codeCursor[1] = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00b98e;
          *(undefined4 **)(compiler + 0xe30) = codeCursor + 2;
        }
        if ((descWriteMask & 0x2000000) != 0) {
          codeCursor = *(undefined4 **)(compiler + 0xe30);
          *codeCursor = 0x82ef0004;
          codeCursor[1] = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00b98e;
          *(undefined4 **)(compiler + 0xe30) = codeCursor + 2;
        }
        if ((descWriteMask & 0x4000000) != 0) {
          codeCursor = *(undefined4 **)(compiler + 0xe30);
          *codeCursor = 0x82ef0008;
          codeCursor[1] = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00b98e;
          *(undefined4 **)(compiler + 0xe30) = codeCursor + 2;
        }
        if ((descWriteMask & 0x8000000) == 0) {
          return;
        }
        codeCursor2 = *(uint **)(compiler + 0xe30);
        ppcInstWord = 0x82ef000c;
        fieldInstWord2 = regIndex << 0x15 | fieldInstWord * 0x10000 | 0x7c00b98e;
      }
    }
    *codeCursor2 = ppcInstWord;
    codeWritePtr = codeCursor2 + 1;
    *codeWritePtr = fieldInstWord2;
  }
  codeWritePtr = codeWritePtr + 1;
storeCompiler:
  *(uint **)(compiler + 0xe30) = codeWritePtr;
  return;
}
#undef descOffsets
#undef descBank
#undef descSwizzle
#undef descIndexInfo
#undef descStorage
#undef descFlags5
#undef descType
#undef descWriteMask

/* _PPCRuntimeCompilerDirtyRegister @ 0x97bd9964 (112 bytes) */
int _PPCRuntimeCompilerDirtyRegister(compiler, regIndex)
  int compiler;
  int regIndex;
{
  int record;
  
  if (*(int *)(compiler + 0xe4c) != 0) {
    regIndex = regIndex + 0x20;
  }
  record = regIndex * 0x38 + compiler;
  *(undefined4 *)(regIndex * 0x38 + compiler) = 1;
  *(undefined4 *)(record + 4) = 0;
  *(undefined4 *)(record + 8) = 0;
  *(undefined4 *)(record + 0x28) = 0;
  *(undefined4 *)(record + 0xc) = 0;
  *(undefined4 *)(record + 0x10) = 0;
  *(undefined4 *)(record + 0x14) = 0;
  *(undefined4 *)(record + 0x18) = 0;
  *(undefined4 *)(record + 0x1c) = 0;
  *(undefined4 *)(record + 0x20) = 0;
  *(undefined4 *)(record + 0x24) = 0;
  *(undefined4 *)(record + 0x34) = 0;
  *(undefined1 *)(record + 0x13) = 0xff;
  *(undefined1 *)(record + 0x10) = 0xff;
  *(undefined1 *)(record + 0x11) = 0xff;
  *(undefined1 *)(record + 0x12) = 0xff;
  *(undefined4 *)(record + 0x30) = 0;
  return (int)compiler;
}

/* _PPCRuntimeCompilerDirtyRegistersWithData @ 0x97bd99d4 (436 bytes) */
int _PPCRuntimeCompilerDirtyRegistersWithData(compiler, opOffsets, opBank, opSwizzle, opIndexInfo, opStorage, opFlags5, opType, opWord7, opWord8, element)
  int compiler;
  undefined4 opOffsets;
  undefined4 opBank;
  undefined4 opSwizzle;
  undefined4 opIndexInfo;
  undefined4 opStorage;
  undefined4 opFlags5;
  undefined4 opType;
  undefined4 opWord7;
  undefined4 opWord8;
  undefined4 element;
{
  int recordOffset;
  int vectorRecordBytes;
  unsigned int ghidra_home[11] = { compiler, opOffsets, opBank, opSwizzle, opIndexInfo, opStorage, opFlags5, opType, opWord7, opWord8, element };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots), FOLLOWED BY the stack arguments (entry-sp + 0x38..): the stock indexes bytes of this block (`home + 16 + element`), so it must hold the stack words the stock frame holds behind the home slots (#258) */
  char swizzleByte;
  undefined4 elementCopy;
  int containsResult;
  uint componentIndex;
  char *operandSwizzlePtr;
  int containsResultScalar;
  uint regIndex;
  int swizzleCountdown;
  
  elementCopy = element;
  regIndex = 0;
  (*(unsigned int *)((unsigned char *)ghidra_home + 4)) = opOffsets;
  (*(unsigned int *)((unsigned char *)ghidra_home + 8)) = opBank;
  (*(unsigned int *)((unsigned char *)ghidra_home + 12)) = opSwizzle;
  (*(unsigned int *)((unsigned char *)ghidra_home + 16)) = opIndexInfo;
  (*(unsigned int *)((unsigned char *)ghidra_home + 20)) = opStorage;
  (*(unsigned int *)((unsigned char *)ghidra_home + 24)) = opFlags5;
  (*(unsigned int *)((unsigned char *)ghidra_home + 28)) = opType;
  if (*(int *)(compiler + 0xe4c) == 0) {
    do {
      containsResultScalar = ((int (*)())_PPCRuntimeCompilerRegisterContainsData)(compiler,regIndex,(*(unsigned int *)((unsigned char *)ghidra_home + 4)),(*(unsigned int *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),
                         (*(unsigned int *)((unsigned char *)ghidra_home + 20)),(*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opWord7,opWord8,elementCopy);
      if (containsResultScalar == 1) {
        ((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,regIndex);
      }
      regIndex = regIndex + 1;
    } while (regIndex < 0x20);
  }
  else {
    recordOffset = 0;
    do {
      containsResult = ((int (*)())_PPCRuntimeCompilerRegisterContainsData)(compiler,regIndex,(*(unsigned int *)((unsigned char *)ghidra_home + 4)),(*(unsigned int *)((unsigned char *)ghidra_home + 8)),(*(unsigned int *)((unsigned char *)ghidra_home + 12)),(*(unsigned int *)((unsigned char *)ghidra_home + 16)),
                         (*(unsigned int *)((unsigned char *)ghidra_home + 20)),(*(unsigned int *)((unsigned char *)ghidra_home + 24)),(*(unsigned int *)((unsigned char *)ghidra_home + 28)),opWord7,opWord8,elementCopy);
      if (containsResult - 1U < 3) {
        componentIndex = 0;
        vectorRecordBytes = recordOffset + compiler + 0x700;
        do {
          swizzleCountdown = 4;
          operandSwizzlePtr = (char *)&(*(unsigned int *)((unsigned char *)ghidra_home + 12));
          do {
            swizzleByte = *operandSwizzlePtr;
            operandSwizzlePtr = operandSwizzlePtr + 1;
            if (*(char *)(vectorRecordBytes + 0x10) == swizzleByte) {
              *(undefined1 *)(vectorRecordBytes + 0x10) = 0xff;
            }
            swizzleCountdown = swizzleCountdown + -1;
          } while (swizzleCountdown != 0);
          componentIndex = componentIndex + 1;
          vectorRecordBytes = vectorRecordBytes + 1;
        } while (componentIndex < 4);
        containsResult = recordOffset + compiler;
        if ((((*(char *)(containsResult + 0x710) == -1) && (*(char *)(containsResult + 0x711) == -1)) &&
            (*(char *)(containsResult + 0x712) == -1)) && (*(char *)(containsResult + 0x713) == -1)) {
          ((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,regIndex);
        }
      }
      regIndex = regIndex + 1;
      recordOffset = recordOffset + 0x38;
    } while (regIndex < 0x20);
  }
  return;
}

/* _PPCRuntimeCompilerDirtyRegistersWithIndirectData @ 0x97bd9b88 (136 bytes) */
int _PPCRuntimeCompilerDirtyRegistersWithIndirectData(compiler)
  int compiler;
{
  int rr_;
  int recordOffset;
  uint loopIndex;
  char *indirectFlag;
  
  rr_ = (int)compiler;
  recordOffset = 0;
  if (*(int *)(compiler + 0xe4c) != 0) {
    recordOffset = 0x20;
  }
  recordOffset = recordOffset * 0x38;
  loopIndex = 0;
  indirectFlag = (char *)(recordOffset + compiler + 0x1b);
  do {
    if ((*(int *)(recordOffset + compiler) == 0) && (*indirectFlag != '\0')) {
      rr_ = (int)((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,loopIndex);
    }
    loopIndex = loopIndex + 1;
    recordOffset = recordOffset + 0x38;
    indirectFlag = indirectFlag + 0x38;
  } while (loopIndex < 0x20);
  return rr_;
}

/* _PPCRuntimeCompilerDirtyRegistersContainingAttributes @ 0x97bd9c10 (136 bytes) */
int _PPCRuntimeCompilerDirtyRegistersContainingAttributes(compiler)
  int compiler;
{
  int rr_;
  int recordOffset;
  uint loopIndex;
  short *storageClass;
  
  rr_ = (int)compiler;
  recordOffset = 0;
  if (*(int *)(compiler + 0xe4c) != 0) {
    recordOffset = 0x20;
  }
  recordOffset = recordOffset * 0x38;
  loopIndex = 0;
  storageClass = (short *)(recordOffset + compiler + 0x18);
  do {
    if ((*(int *)(recordOffset + compiler) == 0) && (*storageClass == 2)) {
      rr_ = (int)((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,loopIndex);
    }
    loopIndex = loopIndex + 1;
    recordOffset = recordOffset + 0x38;
    storageClass = storageClass + 0x1c;
  } while (loopIndex < 0x20);
  return rr_;
}

/* _PPCRuntimeCompilerDirtyRegistersContainingTemps @ 0x97bd9c98 (136 bytes) */
int _PPCRuntimeCompilerDirtyRegistersContainingTemps(compiler)
  int compiler;
{
  int rr_;
  int recordOffset;
  uint loopIndex;
  short *storageClass;
  
  rr_ = (int)compiler;
  recordOffset = 0;
  if (*(int *)(compiler + 0xe4c) != 0) {
    recordOffset = 0x20;
  }
  recordOffset = recordOffset * 0x38;
  loopIndex = 0;
  storageClass = (short *)(recordOffset + compiler + 0x18);
  do {
    if ((*(int *)(recordOffset + compiler) == 0) && (*storageClass == 0)) {
      rr_ = (int)((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,loopIndex);
    }
    loopIndex = loopIndex + 1;
    recordOffset = recordOffset + 0x38;
    storageClass = storageClass + 0x1c;
  } while (loopIndex < 0x20);
  return rr_;
}

/* _PPCRuntimeCompilerDirtyRegistersContainingParams @ 0x97bd9d20 (136 bytes) */
int _PPCRuntimeCompilerDirtyRegistersContainingParams(compiler)
  int compiler;
{
  int rr_;
  int firstRegister;
  uint loopIndex;
  int *record;
  
  rr_ = (int)compiler;
  firstRegister = 0;
  if (*(int *)(compiler + 0xe4c) != 0) {
    firstRegister = 0x20;
  }
  loopIndex = 0;
  record = (int *)(firstRegister * 0x38 + compiler);
  do {
    if (((*record == 0) && (record[3] == 3)) && (record[0xd] == 0)) {
      rr_ = (int)((int (*)())_PPCRuntimeCompilerDirtyRegister)(compiler,loopIndex);
    }
    loopIndex = loopIndex + 1;
    record = record + 0xe;
  } while (loopIndex < 0x20);
  return rr_;
}

/* _PPCRuntimeCompilerSetRegister @ 0x97bd9da8 (148 bytes) */
int _PPCRuntimeCompilerSetRegister(compiler, regIndex, opOffsets, opBank, opSwizzle, opIndexInfo, opStorage, opFlags5, opType, opWord7, opWord8, recordFlag, element)
  int compiler;
  int regIndex;
  undefined4 opOffsets;
  undefined4 opBank;
  undefined4 opSwizzle;
  undefined4 opIndexInfo;
  undefined4 opStorage;
  undefined4 opFlags5;
  undefined4 opType;
  undefined4 opWord7;
  undefined4 opWord8;
  undefined4 recordFlag;
  undefined4 element;
{
  int rr_;
  /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots), FOLLOWED BY the three stack arguments opType / opWord7 / opWord8 (entry-sp + 0x38..0x40): the stock copies nine contiguous words from opOffsets with one _memcpy, so the block must be nine words long (#258: an eight-word array made the copy read three words of whatever the rebuilt frame holds behind it) */
  unsigned int ghidra_home[11] = { compiler, regIndex, opOffsets, opBank, opSwizzle, opIndexInfo, opStorage, opFlags5, opType, opWord7, opWord8 };
  int record;
  
  rr_ = (int)compiler;
  if (*(int *)(compiler + 0xe4c) != 0) {
    regIndex = regIndex + 0x20;
  }
  *(undefined4 *)(regIndex * 0x38 + compiler) = 0;
  record = regIndex * 0x38 + compiler;
  *(undefined4 *)(record + 4) = element;
  (*(unsigned int *)((unsigned char *)ghidra_home + 8)) = opOffsets;
  (*(unsigned int *)((unsigned char *)ghidra_home + 12)) = opBank;
  (*(unsigned int *)((unsigned char *)ghidra_home + 16)) = opSwizzle;
  (*(unsigned int *)((unsigned char *)ghidra_home + 20)) = opIndexInfo;
  (*(unsigned int *)((unsigned char *)ghidra_home + 24)) = opStorage;
  (*(unsigned int *)((unsigned char *)ghidra_home + 28)) = opFlags5;
  rr_ = (int)_memcpy(record + 8,&(*(unsigned int *)((unsigned char *)ghidra_home + 8)),0x24);
  *(undefined4 *)(record + 0x34) = recordFlag;
  *(undefined4 *)(record + 0x30) = *(undefined4 *)(compiler + 0xe44);
  *(int *)(compiler + 0xe44) = *(int *)(compiler + 0xe44) + 1;
  return rr_;
}

/* _PPCRuntimeCompilerRegisterContainsData @ 0x97bd9e3c (560 bytes) */
int _PPCRuntimeCompilerRegisterContainsData(compiler, regIndex, opOffsets, opBank, opSwizzle, opIndexInfo, opStorage, opFlags5, opType, opWord7, opWord8, element)
  int compiler;
  int regIndex;
  undefined4 opOffsets;
  undefined4 opBank;
  undefined4 opSwizzle;
  undefined4 opIndexInfo;
  undefined4 opStorage;
  uint opFlags5;
  undefined4 opType;
  undefined4 opWord7;
  undefined4 opWord8;
  int element;
{
  int swizzleCompare;
  int vectorRecordOffset;
  unsigned int ghidra_home[8] = { compiler, regIndex, opOffsets, opBank, opSwizzle, opIndexInfo, opStorage, opFlags5 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  byte recordSwizzleByte;
  int scalarRecord;
  byte *recordSwizzlePtr;
  int *componentPresentPtr;
  uint recordComponentIndex;
  uint componentIndex;
  int offsetsCompare;
  int vectorRecord;
  int componentPresent [6];
  
  componentPresent[3] = 0;
  componentPresent[0] = 0;
  componentPresent[1] = 0;
  componentPresent[2] = 0;
  (*(unsigned int *)((unsigned char *)ghidra_home + 8)) = opOffsets;
  (*(unsigned int *)((unsigned char *)ghidra_home + 12)) = opBank;
  (*(unsigned int *)((unsigned char *)ghidra_home + 16)) = opSwizzle;
  (*(unsigned int *)((unsigned char *)ghidra_home + 20)) = opIndexInfo;
  (*(unsigned int *)((unsigned char *)ghidra_home + 24)) = opStorage;
  (*(uint *)((unsigned char *)ghidra_home + 28)) = opFlags5;
  if (*(int *)(compiler + 0xe4c) == 0) {
    scalarRecord = regIndex * 0x38 + compiler;
    if ((((*(int *)(compiler + regIndex * 0x38) == 0) &&
         (offsetsCompare = _memcmp(*(undefined4 *)(scalarRecord + 8),opOffsets,0x10), offsetsCompare == 0)) &&
        (*(short *)(scalarRecord + 0x18) == (*(short *)((unsigned char *)ghidra_home + 24)))) &&
       (((*(char *)(scalarRecord + *(int *)(scalarRecord + 4) + 0x10) ==
          *(char *)((int)&(*(unsigned int *)((unsigned char *)ghidra_home + 16)) + element) && ((*(char *)((unsigned char *)ghidra_home + 27)) == '\0')) &&
        (*(char *)(scalarRecord + 0x1b) == '\0')))) {
      return 1;
    }
  }
  else {
    vectorRecordOffset = (regIndex + 0x20) * 0x38;
    vectorRecord = vectorRecordOffset + compiler;
    if ((*(int *)(compiler + vectorRecordOffset) == 0) &&
       (vectorRecordOffset = _memcmp(*(undefined4 *)(vectorRecord + 8),opOffsets,0x10), vectorRecordOffset == 0)) {
      if ((*(short *)(vectorRecord + 0x18) == (*(short *)((unsigned char *)ghidra_home + 24))) &&
         (((*(char *)((unsigned char *)ghidra_home + 27)) == '\0' && (*(char *)(vectorRecord + 0x1b) == '\0')))) {
        swizzleCompare = _memcmp(vectorRecord + 0x10,&(*(unsigned int *)((unsigned char *)ghidra_home + 16)),(*(uint *)((unsigned char *)ghidra_home + 28)) >> 0x10 & 0xff);
        if (swizzleCompare == 0) {
          return 1;
        }
        componentIndex = 0;
        componentPresentPtr = componentPresent;
        do {
          if ((componentIndex < ((*(uint *)((unsigned char *)ghidra_home + 28)) >> 0x10 & 0xff)) &&
             (*(byte *)((int)&(*(unsigned int *)((unsigned char *)ghidra_home + 16)) + componentIndex) < 4)) {
            recordComponentIndex = 0;
            recordSwizzlePtr = (byte *)(vectorRecord + 0x10);
            do {
              recordSwizzleByte = *recordSwizzlePtr;
              recordSwizzlePtr = recordSwizzlePtr + 1;
              if (recordSwizzleByte == *(byte *)((int)&(*(unsigned int *)((unsigned char *)ghidra_home + 16)) + componentIndex)) goto storeComponentPresentPtr;
              recordComponentIndex = recordComponentIndex + 1;
            } while (recordComponentIndex < 4);
          }
          else {
storeComponentPresentPtr:
            *componentPresentPtr = 1;
          }
          componentIndex = componentIndex + 1;
          componentPresentPtr = componentPresentPtr + 1;
          if (3 < componentIndex) {
            if ((((componentPresent[0] != 0) && (componentPresent[1] != 0)) && (componentPresent[2] != 0)) &&
               (componentPresent[3] != 0)) {
              return 2;
            }
            if (((componentPresent[0] == 0) && (componentPresent[1] == 0)) &&
               ((componentPresent[2] == 0 && (componentPresent[3] == 0)))) {
              return 0;
            }
            return 3;
          }
        } while( true );
      }
    }
  }
  return 0;
}

