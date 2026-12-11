#include "decls.h"

/* _gleIsIndex @ 0x2f1ac (20 bytes) */
int _gleIsIndex(format)
  int format;
{
  return format - 0x1900U < 2;
}

/* _gleExtractPixel_RGBA_Ubyte @ 0x2f1c0 (176 bytes) */
void _gleExtractPixel_RGBA_Ubyte(pixel, src)
  int pixel;
  byte *src;
{
  float ubyteToFloatScale;
  
  ubyteToFloatScale = FLOAT_00108e78;
  *(float *)(pixel + 4) = (GH_U2F((unsigned int)((*src | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
  *(float *)(pixel + 8) = (GH_U2F((unsigned int)((src[1] | 0x4b000000))) - 8388608.0) * ubyteToFloatScale;
  *(float *)(pixel + 0xc) = (GH_U2F((unsigned int)((src[2] | 0x4b000000))) - 8388608.0) * ubyteToFloatScale;
  *(float *)(pixel + 0x10) = (GH_U2F((unsigned int)((src[3] | 0x4b000000))) - 8388608.0) * ubyteToFloatScale;
  return;
}

/* _gleUpdateLightRGBASums @ 0x2f270 (1740 bytes) */
double _gleUpdateLightRGBASums(glContext, material, faceIndex)
  int glContext;
  float *material;
  int faceIndex;
{
  float float10;
  uint loopIndex3;
  float *cursor3;
  float *cursor2;
  int glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord;
  int sceneDirtyWord324AddressThenLoopIndex;
  byte dirtyBitIndex;
  byte dirtyMask;
  float linkedMaterial;
  float sceneColorRed;
  float materialSpecularG;
  float materialDiffuseG;
  float materialAmbientG;
  float copiedTableEntry;
  float linkedShininessCache1;
  float powTableStartLoaded;
  float linkedSceneGreen;
  float *srcCursor;
  int linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address;
  undefined4 linkedProductCopyWordA;
  uint loopIndex2;
  float sceneColorGreen;
  float lightSpecularB;
  float lightDiffuseG;
  float lightAmbientG;
  float linkedShininessCache2;
  float linkedAmbientSumBlue;
  float sceneColorBlue;
  float lightSpecularG;
  float lightDiffuseB;
  float lightAmbientB;
  float linkedShininessCache3;
  float linkedAmbientSumGreen;
  float linkedSceneBlue;
  float materialSpecularB;
  float materialDiffuseB;
  float materialAmbientB;
  float linkedShininessCache4;
  float *cursor;
  undefined4 linkedProductCopyWordB;
  float linkedAmbientSumRed;
  float materialSpecularA;
  float materialDiffuseA;
  float materialAmbientA;
  int glContextWord54242ThenDirtyBitWordAddress;
  float linkedSceneAlpha;
  undefined4 linkedProductCopyWordC;
  int dirtyWord324Address;
  uint copyFromLinkedMask;
  uint glContextWord30a0;
  double powTableLowValueThenPowSample;
  double powTableLowValueThenPowSample;
  double powTableStartDouble;
  double powTableX;
  double powConstResult;
  float powTableStart;
  float shininess;
  float powTableEndX;
  
  linkedMaterial = material[0x8f];
  dirtyMask = *(byte *)((int)material + 0x235) | *(byte *)(material + 0x8d);
  if (linkedMaterial == 0.0) {
    copyFromLinkedMask = 0;
    linkedMaterial = 0.0;
  }
  else {
    copyFromLinkedMask = 0;
    if (*(char *)((int)GH_F2U(linkedMaterial) + 0x236) == '\0') {
      copyFromLinkedMask = ~(uint)(*(byte *)((int)material + 0x235) | *(byte *)((int)GH_F2U(linkedMaterial) + 0x234)) & 0xff;
    }
  }
  if ((dirtyMask & 0xe) != 0) {
    if ((copyFromLinkedMask & 0xe) == 0xe) {
      linkedSceneGreen = *(float *)((int)GH_F2U(linkedMaterial) + 0x1d4);
      linkedSceneBlue = *(float *)((int)GH_F2U(linkedMaterial) + 0x1d8);
      linkedSceneAlpha = *(float *)((int)GH_F2U(linkedMaterial) + 0x1dc);
      linkedAmbientSumRed = *(float *)((int)GH_F2U(linkedMaterial) + 0x1e8);
      linkedAmbientSumGreen = *(float *)((int)GH_F2U(linkedMaterial) + 0x1ec);
      linkedAmbientSumBlue = *(float *)((int)GH_F2U(linkedMaterial) + 0x1f0);
      material[0x74] = *(float *)((int)GH_F2U(linkedMaterial) + 0x1d0);
      material[0x75] = linkedSceneGreen;
      material[0x76] = linkedSceneBlue;
      material[0x77] = linkedSceneAlpha;
      material[0x7a] = linkedAmbientSumRed;
      material[0x7b] = linkedAmbientSumGreen;
      material[0x7c] = linkedAmbientSumBlue;
    }
    else {
      sceneColorRed = *(float *)(glContext + 0x2810) * *material + material[0xc];
      sceneColorGreen = *(float *)(glContext + 0x2814) * material[1] + material[0xd];
      sceneColorBlue = *(float *)(glContext + 0x2818) * material[2] + material[0xe];
      material[0x7a] = sceneColorRed;
      material[0x77] = material[7];
      material[0x7b] = sceneColorGreen;
      material[0x7c] = sceneColorBlue;
      material[0x74] = sceneColorRed;
      material[0x75] = sceneColorGreen;
      material[0x76] = sceneColorBlue;
      if (*(int *)(glContext + 0x5434) == 0) {
        dirtyBitIndex = *(byte *)(faceIndex * 6 + *(int *)(glContext + 0x5420) + 0x2c5);
      }
      else {
        dirtyBitIndex = *(byte *)(faceIndex * 6 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x2f9);
      }
      sceneDirtyWord324AddressThenLoopIndex = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord = *(int *)(glContext + 0x5424);
      *(uint *)(sceneDirtyWord324AddressThenLoopIndex + 0x324) = *(uint *)(sceneDirtyWord324AddressThenLoopIndex + 0x324) | 1 << (dirtyBitIndex & 0x1f);
      dirtyBitIndex = *(byte *)(faceIndex * 6 + glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2c5);
      glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      *(uint *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x348) = *(uint *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x348) | 1 << (dirtyBitIndex & 0x1f);
    }
  }
  shininess = (double)material[0x10];
  if (((dirtyMask & 1) != 0) && ((double)shininess != (double)material[0x7d])) {
    if ((copyFromLinkedMask & 1) == 0) {
      material[0x7d] = material[0x10];
      if ((double)FLOAT_00108e80 < (double)shininess) {
        powTableEndX = (double)FLOAT_00108e54;
        loopIndex2 = 0;
        powTableStartDouble = _log(DOUBLE_00108dd8);
        float10 = FLOAT_00108f44;
        cursor2 = material + 0x82;
        powTableStartDouble = _exp(powTableStartDouble / (double)shininess);
        powTableStart = (double)(float)powTableStartDouble;
        powTableLowValueThenPowSample = (double)FLOAT_00108f40;
        material[0x7e] = (float)powTableStartDouble;
        powConstResult = DOUBLE_00108de0;
        material[0x80] = (float)(powTableLowValueThenPowSample / (double)powTableStart);
        material[0x7f] = float10 / (powTableEndX - powTableStart);
        powConstResult = _pow(powConstResult,(double)shininess);
        powTableStartLoaded = material[0x7e];
        material[0x81] = (float)(powConstResult - DOUBLE_00108d68);
        powTableX = (double)powTableStartLoaded;
        do {
          loopIndex2 = loopIndex2 + 1;
          powTableLowValueThenPowSample = _pow(powTableX,(double)shininess);
          *cursor2 = (float)powTableLowValueThenPowSample;
          cursor2 = cursor2 + 1;
          powTableX = (double)(float)(powTableX + (double)((powTableEndX - powTableStartLoaded) / float10));
        } while (loopIndex2 < 10);
        material[0x8c] = 1.0;
      }
      else {
        glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord = 0xb;
        material[0x81] = 1.0;
        material[0x7e] = 1.0;
        cursor3 = material + 0x82;
        material[0x7f] = 1.0;
        material[0x80] = 1.0;
        do {
          *cursor3 = 1.0;
          cursor3 = cursor3 + 1;
          glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord = glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + -1;
        } while (glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord != 0);
      }
    }
    else {
      linkedShininessCache1 = *(float *)((int)GH_F2U(linkedMaterial) + 0x1f8);
      glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord = 0xb;
      linkedShininessCache2 = *(float *)((int)GH_F2U(linkedMaterial) + 0x1fc);
      cursor = material + 0x82;
      linkedShininessCache3 = *(float *)((int)GH_F2U(linkedMaterial) + 0x200);
      srcCursor = (float *)((int)GH_F2U(linkedMaterial) + 0x208);
      linkedShininessCache4 = *(float *)((int)GH_F2U(linkedMaterial) + 0x204);
      material[0x7d] = *(float *)((int)GH_F2U(linkedMaterial) + 500);
      material[0x7e] = linkedShininessCache1;
      material[0x7f] = linkedShininessCache2;
      material[0x80] = linkedShininessCache3;
      material[0x81] = linkedShininessCache4;
      do {
        copiedTableEntry = *srcCursor;
        srcCursor = srcCursor + 1;
        *cursor = copiedTableEntry;
        cursor = cursor + 1;
        glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord = glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + -1;
      } while (glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord != 0);
    }
  }
  glContextWord30a0 = *(uint *)(glContext + 0x30a0);
  loopIndex3 = 0;
  sceneDirtyWord324AddressThenLoopIndex = 0;
  glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord = glContext;
  do {
    if ((glContextWord30a0 & 1 << (loopIndex3 & 0x3f)) == 0) {
      if (glContextWord30a0 >> (loopIndex3 & 0x3f) == 0) {
        *(undefined1 *)(material + 0x8d) = 0;
        return;
      }
    }
    else {
      linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address = (int)GH_F2U(linkedMaterial) + sceneDirtyWord324AddressThenLoopIndex;
      if ((dirtyMask >> 2 & 1) != 0) {
        if ((copyFromLinkedMask & 4) == 0) {
          materialAmbientG = material[1];
          lightAmbientG = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2824);
          lightAmbientB = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2828);
          materialAmbientB = material[2];
          materialAmbientA = material[3];
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x50) = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2820) * *material;
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x54) = lightAmbientG * materialAmbientG;
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x5c) = materialAmbientA;
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x58) = lightAmbientB * materialAmbientB;
        }
        else {
          linkedProductCopyWordB = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x58);
          linkedProductCopyWordA = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x54);
          linkedProductCopyWordC = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x5c);
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x50) = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x50);
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x54) = linkedProductCopyWordA;
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x58) = linkedProductCopyWordB;
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x5c) = linkedProductCopyWordC;
        }
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + *(int *)(glContext + 0x5420) + 0x290);
        }
        else {
          dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) +
                           0x2c4);
        }
        dirtyWord324Address = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        glContextWord54242ThenDirtyBitWordAddress = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWord324Address + 0x324) = *(uint *)(dirtyWord324Address + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + glContextWord54242ThenDirtyBitWordAddress + 0x290);
        glContextWord54242ThenDirtyBitWordAddress = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        *(uint *)(glContextWord54242ThenDirtyBitWordAddress + 0x348) = *(uint *)(glContextWord54242ThenDirtyBitWordAddress + 0x348) | 1 << (dirtyBitIndex & 0x1f);
      }
      if (((dirtyMask & 0xe) != 0) && ((copyFromLinkedMask & 0xe) != 0xe)) {
        material[0x7a] = material[0x7a] + *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x50);
        material[0x7b] = material[0x7b] + *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x54);
        material[0x7c] = material[0x7c] + *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x58);
      }
      if ((dirtyMask >> 3 & 1) != 0) {
        if ((copyFromLinkedMask & 8) == 0) {
          materialDiffuseG = material[5];
          lightDiffuseG = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2834);
          lightDiffuseB = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2838);
          materialDiffuseB = material[6];
          materialDiffuseA = material[7];
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x60) = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2830) * material[4];
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 100) = lightDiffuseG * materialDiffuseG;
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x6c) = materialDiffuseA;
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x68) = lightDiffuseB * materialDiffuseB;
        }
        else {
          linkedProductCopyWordA = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 100);
          linkedProductCopyWordB = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x68);
          linkedProductCopyWordC = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x6c);
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x60) = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x60);
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 100) = linkedProductCopyWordA;
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x68) = linkedProductCopyWordB;
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x6c) = linkedProductCopyWordC;
        }
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + *(int *)(glContext + 0x5420) + 0x291);
        }
        else {
          dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) +
                           0x2c5);
        }
        dirtyWord324Address = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        glContextWord54242ThenDirtyBitWordAddress = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWord324Address + 0x324) = *(uint *)(dirtyWord324Address + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + glContextWord54242ThenDirtyBitWordAddress + 0x291);
        glContextWord54242ThenDirtyBitWordAddress = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        *(uint *)(glContextWord54242ThenDirtyBitWordAddress + 0x348) = *(uint *)(glContextWord54242ThenDirtyBitWordAddress + 0x348) | 1 << (dirtyBitIndex & 0x1f);
      }
      if ((dirtyMask & 0x10) != 0) {
        if ((copyFromLinkedMask >> 4 & 1) == 0) {
          materialSpecularG = material[9];
          lightSpecularB = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2848);
          lightSpecularG = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2844);
          materialSpecularB = material[10];
          materialSpecularA = material[0xb];
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x70) = *(float *)(glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x2840) * material[8];
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x7c) = materialSpecularA;
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x74) = lightSpecularG * materialSpecularG;
          *(float *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x78) = lightSpecularB * materialSpecularB;
        }
        else {
          linkedProductCopyWordA = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x70);
          linkedProductCopyWordB = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x74);
          linkedProductCopyWordC = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x78);
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x7c) = *(undefined4 *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x7c);
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x70) = linkedProductCopyWordA;
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x74) = linkedProductCopyWordB;
          *(undefined4 *)((int)material + sceneDirtyWord324AddressThenLoopIndex + 0x78) = linkedProductCopyWordC;
        }
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + *(int *)(glContext + 0x5420) + 0x292);
        }
        else {
          dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) +
                           0x2c6);
        }
        glContextWord54242ThenDirtyBitWordAddress = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address = *(int *)(glContext + 0x5424);
        *(uint *)(glContextWord54242ThenDirtyBitWordAddress + 0x324) = *(uint *)(glContextWord54242ThenDirtyBitWordAddress + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex = *(byte *)(loopIndex3 * 6 + faceIndex * 3 + linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x292);
        linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        *(uint *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x348) = *(uint *)(linkedLightProductsThenGlContextWord5424ThenSpecularDirtyWord348Address + 0x348) | 1 << (dirtyBitIndex & 0x1f);
      }
    }
    loopIndex3 = loopIndex3 + 1;
    glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord = glContextWord54243ThenSceneDirtyWord348AddressThenRemainingThenRemaining2ThenUserLightRecord + 0x80;
    sceneDirtyWord324AddressThenLoopIndex = sceneDirtyWord324AddressThenLoopIndex + 0x30;
  } while( true );
}

/* _gliDestroyContext @ 0x2f93c (300 bytes) */
int _gliDestroyContext(glContext)
  int glContext;
{
  int loopIndex;
  int statusCode;
  int sharedStateReleaseResult;
  int nextContextNode;
  int rendererResult;
  int rendererRecordCursor;
  int previousContextNode;
  int contextNode;
  
  if ((glContext == 0) || (*(int *)(glContext + 0x467c) != 0x3463a223)) {
    return 0x2714;
  }
  statusCode = ((int (*)())_gleTerminateContext)(glContext);
  rendererRecordCursor = glContext + 0x10000;
  sharedStateReleaseResult = ((int (*)())_gleReleaseSharedState)(glContext);
  loopIndex = 0;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    do {
      rendererResult = (**(code **)(*(int *)(rendererRecordCursor + -0x777c) + 0x130))(*(undefined4 *)(rendererRecordCursor + -0x7a54));
      if (statusCode == 0) {
        statusCode = rendererResult;
      }
      loopIndex = loopIndex + 1;
      rendererRecordCursor = rendererRecordCursor + 0x2e0;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  if (sharedStateReleaseResult != 0) {
    ((void (*)())_gleDestroySharedState)(glContext);
  }
  nextContextNode = _gl_list;
  previousContextNode = 0;
  if (_gl_list != 0) {
    do {
      contextNode = nextContextNode;
      if (contextNode == glContext) break;
      nextContextNode = *(int *)(contextNode + 0x85a0);
      previousContextNode = contextNode;
    } while (*(int *)(contextNode + 0x85a0) != 0);
    if (previousContextNode != 0) {
      *(undefined4 *)(previousContextNode + 0x85a0) = *(undefined4 *)(glContext + 0x85a0);
      goto destroyHashIfNoContextsLeft;
    }
  }
  _gl_list = *(int *)(glContext + 0x85a0);
destroyHashIfNoContextsLeft:
  if (_gl_list == 0) {
    ((void (*)())_gleDestroyEnableHashTable)();
  }
  ((void (*)())_gleDCBFree)(glContext);
  return statusCode;
}

/* _gleTerminateContext @ 0x2fa68 (192 bytes) */
int _gleTerminateContext(glContext)
  int glContext;
{
  ((int (*)())_gleFreeOrphans)(glContext);
  ((void (*)())_gleFreeVertexMachine)(glContext);
  ((void (*)())_gleFreePixelMap)(glContext);
  ((void (*)())_gleFreeMaterials)(glContext);
  ((void (*)())_gleFreeAllAttrib)(glContext);
  ((void (*)())_gleFreeVertexArrays)(glContext);
  ((void (*)())_gleFreeFunctions)(glContext);
  ((void (*)())_gleFreeQueryMachine)(glContext);
  ((void (*)())_gleFreeFenceMachine)(glContext);
  ((void (*)())_gleFreeVertexArrayState)(glContext);
  ((void (*)())_glePPEmulatorTerminate)(glContext);
  ((void (*)())_gleFreeBufferState)(glContext);
  ((void (*)())_gleFreeShaderState)(glContext);
  ((void (*)())_gleFreePipelineProgramState)(glContext);
  ((void (*)())_gleReclaimDrawPixelResources)(glContext);
  _gleFreeFramebufferState(glContext);
  ((void (*)())_gleFreeMapData)(glContext);
  ((void (*)())_gleFreeTextureState)(glContext);
  _gleVecFree(*(undefined4 *)(glContext + 0x4678));
  return 0;
}

/* _gleFreeOrphans @ 0x2fb28 (264 bytes) */
int _gleFreeOrphans(glContext)
  int glContext;
{
  int *cursor;
  int loopIndex;
  int *rendererFuncs;
  undefined4 *rendererContext;
  int glContextThenSecondaryNextThenNextThenRendererRecordCursor;
  int r3AfterCall;
  int rendererHandle;
  int *glContextPtr7470;
  int *orphanNode;
  int secondaryPrevNode;
  
  glContextThenSecondaryNextThenNextThenRendererRecordCursor = glContext;
  if (*(int *)(glContext + 0x7484) != 0) {
    while( true ) {
      glContextPtr7470 = *(int **)(glContext + 0x7470);
      orphanNode = (int *)0x0;
      if (glContextPtr7470 != (int *)(glContext + 0x7468)) {
        secondaryPrevNode = glContextPtr7470[3];
        orphanNode = (int *)glContextPtr7470[1];
        glContextThenSecondaryNextThenNextThenRendererRecordCursor = glContextPtr7470[2];
        *orphanNode = *glContextPtr7470;
        *(int *)(secondaryPrevNode + 8) = glContextThenSecondaryNextThenNextThenRendererRecordCursor;
        glContextThenSecondaryNextThenNextThenRendererRecordCursor = *glContextPtr7470;
        *(int *)(glContextPtr7470[2] + 0xc) = secondaryPrevNode;
        *(int **)(glContextThenSecondaryNextThenNextThenRendererRecordCursor + 4) = orphanNode;
        glContextPtr7470[2] = (int)glContextPtr7470;
        glContextPtr7470[3] = (int)glContextPtr7470;
        *glContextPtr7470 = (int)glContextPtr7470;
        glContextPtr7470[1] = (int)glContextPtr7470;
        orphanNode = glContextPtr7470;
      }
      if (orphanNode == (int *)0x0) break;
      glContextThenSecondaryNextThenNextThenRendererRecordCursor = glContext + 0x10000;
      loopIndex = 0;
      if (*(char *)(glContext + 0x85a4) != '\0') {
        cursor = orphanNode + 7;
        do {
          rendererFuncs = (int *)(glContextThenSecondaryNextThenNextThenRendererRecordCursor + -0x777c);
          loopIndex = loopIndex + 1;
          rendererHandle = *cursor;
          cursor = cursor + 1;
          rendererContext = (undefined4 *)(glContextThenSecondaryNextThenNextThenRendererRecordCursor + -0x7a54);
          glContextThenSecondaryNextThenNextThenRendererRecordCursor = glContextThenSecondaryNextThenNextThenRendererRecordCursor + 0x2e0;
          (**(code **)(*rendererFuncs + 0x1f8))(*rendererContext,rendererHandle);
        } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
      }
      _gleVecFree(orphanNode);
    }
    _gleVecFree(*(undefined4 *)(glContext + 0x7484));
    *(undefined4 *)(glContext + 0x7484) = 0;
    glContextThenSecondaryNextThenNextThenRendererRecordCursor = 0;
    if (*(int *)(glContext + 0x7464) != 0) {
      _gleVecFree(*(int *)(glContext + 0x7464));
      *(undefined4 *)(glContext + 0x7464) = 0;
      glContextThenSecondaryNextThenNextThenRendererRecordCursor = r3AfterCall;
    }
  }
  return glContextThenSecondaryNextThenNextThenRendererRecordCursor;
}

/* _gleFreeVertexMachine @ 0x2fc30 (136 bytes) */
void _gleFreeVertexMachine(glContext)
  int glContext;
{
  if (*(int *)(glContext + 0x4854) != 0) {
    ((void (*)())_gleDCBFree)(*(int *)(glContext + 0x4854) + -0x200);
    *(undefined4 *)(glContext + 0x485c) = 0;
    *(undefined4 *)(glContext + 0x4854) = 0;
    *(undefined4 *)(glContext + 0x4860) = 0;
    *(undefined4 *)(glContext + 0x4864) = 0;
    *(undefined4 *)(glContext + 0x4870) = 0;
    *(undefined4 *)(glContext + 0x4874) = 0;
    *(undefined4 *)(glContext + 0x30b0) = 0;
    *(undefined4 *)(glContext + 0x4858) = 0;
  }
  if (*(int *)(glContext + 0x7588) != 0) {
    if (*(int *)(glContext + 0x758c) != 0) {
      _free(*(int *)(glContext + 0x758c));
    }
    *(undefined4 *)(glContext + 0x7588) = 0;
    *(undefined4 *)(glContext + 0x758c) = 0;
  }
  return;
}

/* _gleDCBFree @ 0x2fcb8 (12 bytes) */
void _gleDCBFree(glContext)
  int glContext;
{
  _free(glContext - (uint)*(byte *)(glContext + -1));
  return;
}

/* _gleFreePixelMap @ 0x2fcc4 (268 bytes) */
void _gleFreePixelMap(glContext)
  int glContext;
{
  undefined *defaultIntPixMap;
  undefined *defaultFloatPixMap;
  
  defaultIntPixMap = PTR__gle_default_pix_map_i_00112044;
  if (*(undefined **)(glContext + 0x3248) != PTR__gle_default_pix_map_i_00112044) {
    _free(*(undefined **)(glContext + 0x3248));
    *(undefined **)(glContext + 0x3248) = defaultIntPixMap;
  }
  if (*(undefined **)(glContext + 0x326c) != defaultIntPixMap) {
    _free(*(undefined **)(glContext + 0x326c));
    *(undefined **)(glContext + 0x326c) = defaultIntPixMap;
  }
  defaultFloatPixMap = PTR__gle_default_pix_map_f_00112040;
  if (*(undefined **)(glContext + 0x324c) != PTR__gle_default_pix_map_f_00112040) {
    _free(*(undefined **)(glContext + 0x324c));
    *(undefined **)(glContext + 0x324c) = defaultFloatPixMap;
  }
  if (*(undefined **)(glContext + 0x3250) != defaultFloatPixMap) {
    _free(*(undefined **)(glContext + 0x3250));
    *(undefined **)(glContext + 0x3250) = defaultFloatPixMap;
  }
  if (*(undefined **)(glContext + 0x3254) != defaultFloatPixMap) {
    _free(*(undefined **)(glContext + 0x3254));
    *(undefined **)(glContext + 0x3254) = defaultFloatPixMap;
  }
  if (*(undefined **)(glContext + 0x3258) != defaultFloatPixMap) {
    _free(*(undefined **)(glContext + 0x3258));
    *(undefined **)(glContext + 0x3258) = defaultFloatPixMap;
  }
  if (*(undefined **)(glContext + 0x325c) != defaultFloatPixMap) {
    _free(*(undefined **)(glContext + 0x325c));
    *(undefined **)(glContext + 0x325c) = defaultFloatPixMap;
  }
  if (*(undefined **)(glContext + 0x3260) != defaultFloatPixMap) {
    _free(*(undefined **)(glContext + 0x3260));
    *(undefined **)(glContext + 0x3260) = defaultFloatPixMap;
  }
  if (*(undefined **)(glContext + 0x3264) != defaultFloatPixMap) {
    _free(*(undefined **)(glContext + 0x3264));
    *(undefined **)(glContext + 0x3264) = defaultFloatPixMap;
  }
  if (*(undefined **)(glContext + 0x3268) != defaultFloatPixMap) {
    _free(*(undefined **)(glContext + 0x3268));
    *(undefined **)(glContext + 0x3268) = defaultFloatPixMap;
  }
  return;
}

/* _gleFreeMaterials @ 0x2fdd0 (140 bytes) */
void _gleFreeMaterials(glContext)
  int glContext;
{
  int remaining;
  int nextMaterial;
  int freeMaterial;
  int *materialSlot;
  int material;
  int freeMaterialNext;
  
  materialSlot = (int *)(glContext + 0x4dd0);
  remaining = 1;
  do {
    material = *materialSlot;
    for (nextMaterial = *(int *)(*materialSlot + 0x23c); nextMaterial != 0; nextMaterial = *(int *)(nextMaterial + 0x23c)) {
      _gleVecFree(material);
      material = nextMaterial;
    }
    remaining = remaining + -1;
    *materialSlot = material;
    materialSlot = materialSlot + 1;
  } while (-1 < remaining);
  freeMaterial = *(int *)(glContext + 0x4dd8);
  while (freeMaterial != 0) {
    freeMaterialNext = *(int *)(freeMaterial + 0x23c);
    _gleVecFree(freeMaterial);
    freeMaterial = freeMaterialNext;
  }
  *(undefined4 *)(glContext + 0x4dd8) = 0;
  return;
}

/* _gleFreeAllAttrib @ 0x2fe5c (228 bytes) */
void _gleFreeAllAttrib(glContext)
  int glContext;
{
  int loopIndex2;
  int nextBlock;
  int glContextWord5144;
  int glContextWord50fc;
  int blockCursor;
  int loopIndex;
  int *listHeadCursor;
  
  loopIndex = 0;
  glContextWord50fc = *(int *)(glContext + 0x50fc);
  if (0 < glContextWord50fc) {
    listHeadCursor = (int *)(glContext + 0x50b8);
    do {
      blockCursor = *listHeadCursor;
      if (*listHeadCursor != 0) {
        do {
          nextBlock = *(int *)(blockCursor + 0x2c44);
          _free(blockCursor);
          blockCursor = nextBlock;
        } while (nextBlock != 0);
        glContextWord50fc = *(int *)(glContext + 0x50fc);
      }
      loopIndex = loopIndex + 1;
      *listHeadCursor = 0;
      listHeadCursor = listHeadCursor + 1;
    } while (loopIndex < glContextWord50fc);
  }
  glContextWord5144 = *(int *)(glContext + 0x5144);
  loopIndex2 = 0;
  if (0 < glContextWord5144) {
    listHeadCursor = (int *)(glContext + 0x5100);
    do {
      blockCursor = *listHeadCursor;
      if (*listHeadCursor != 0) {
        do {
          nextBlock = *(int *)(blockCursor + 700);
          _free(blockCursor);
          blockCursor = nextBlock;
        } while (nextBlock != 0);
        glContextWord5144 = *(int *)(glContext + 0x5144);
      }
      loopIndex2 = loopIndex2 + 1;
      *listHeadCursor = 0;
      listHeadCursor = listHeadCursor + 1;
    } while (loopIndex2 < glContextWord5144);
  }
  *(int *)(glContext + 0x5140) = glContext + 0x5100;
  *(int *)(glContext + 0x50f8) = glContext + 0x50b8;
  *(undefined4 *)(glContext + 0x5144) = 0;
  *(undefined4 *)(glContext + 0x50fc) = 0;
  return;
}

/* _gleFreeVertexArrays @ 0x2ff40 (68 bytes) */
void _gleFreeVertexArrays(glContext)
  int glContext;
{
  if (*(int *)(glContext + 0x49ac) != 0) {
    _free(*(int *)(glContext + 0x49ac));
  }
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x49b4));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x49b8));
  return;
}

/* _gleFreeFuncCache @ 0x2ff84 (68 bytes) */
void _gleFreeFuncCache(firstElem)
  int *firstElem;
{
  int *elem;
  int *nextElem;
  
  elem = firstElem;
  if (firstElem != (int *)0x0) {
    do {
      nextElem = (int *)*elem;
      ((void (*)())_gleDCBFree)(elem);
      elem = nextElem;
    } while (nextElem != firstElem);
  }
  return;
}

/* _gleFreeFunctions @ 0x2ffc8 (116 bytes) */
void _gleFreeFunctions(glContext)
  int glContext;
{
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x5088));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x5094));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x50a0));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x49d0));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x49d8));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x48a0));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x48a8));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x48c0));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x48b0));
  ((void (*)())_gleFreeFuncCache)(*(undefined4 *)(glContext + 0x48b8));
  return;
}

/* _gleFreeQueryMachine @ 0x3003c (136 bytes) */
void _gleFreeQueryMachine(glContext)
  int glContext;
{
  int remaining;
  int nextFreeListNode;
  int *freeListNode;
  int *srcCursor;
  int *hashNode;
  int nextHashNode;
  
  srcCursor = (int *)(glContext + 0x6440);
  remaining = 0x3ff;
  do {
    hashNode = (int *)*srcCursor;
    srcCursor = srcCursor + 1;
    while (hashNode != (int *)0x0) {
      nextHashNode = *hashNode;
      (*(code *)hashNode[3])(glContext,hashNode);
      hashNode = (int *)nextHashNode;
    }
    remaining = remaining + -1;
  } while (-1 < remaining);
  freeListNode = (int *)*(int *)(glContext + 0x7440);
  while (freeListNode != (int *)0x0) {
    nextFreeListNode = *freeListNode;
    _free(freeListNode);
    freeListNode = (int *)nextFreeListNode;
  }
  return;
}

/* _gleFreeFenceMachine @ 0x300c4 (136 bytes) */
void _gleFreeFenceMachine(glContext)
  int glContext;
{
  int remaining;
  int nextFreeListNode;
  int *freeListNode;
  int *srcCursor;
  int *fenceEntry;
  int nextFenceEntry;
  
  srcCursor = (int *)(glContext + 0x543c);
  remaining = 0x3ff;
  do {
    fenceEntry = (int *)*srcCursor;
    srcCursor = srcCursor + 1;
    while (fenceEntry != (int *)0x0) {
      nextFenceEntry = *fenceEntry;
      (*(code *)fenceEntry[3])(glContext,fenceEntry);
      fenceEntry = (int *)nextFenceEntry;
    }
    remaining = remaining + -1;
  } while (-1 < remaining);
  freeListNode = (int *)*(int *)(glContext + 0x643c);
  while (freeListNode != (int *)0x0) {
    nextFreeListNode = *freeListNode;
    _free(freeListNode);
    freeListNode = (int *)nextFreeListNode;
  }
  return;
}

/* _gleFreeVertexArrayState @ 0x3014c (180 bytes) */
void _gleFreeVertexArrayState(glContext)
  int glContext;
{
  int refCount;
  int clientState;
  
  clientState = *(int *)(glContext + 0x4a60);
  if (clientState != 0) {
    if (*(int *)(clientState + 4) != 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      refCount = *(int *)(clientState + 8) + -1;
      *(int *)(clientState + 8) = refCount;
      if (refCount == 0) {
        ((int (*)())_gleFreeVertexArrayObject)(glContext,clientState);
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
    }
    ((int (*)())_gleFreeVertexArrayObject)(glContext,*(undefined4 *)(glContext + 0x4a64));
    return;
  }
  return;
}

/* _gleFreeVertexArrayObject @ 0x30200 (196 bytes) */
int _gleFreeVertexArrayObject(glContext, vertexArrayObject)
  undefined4 glContext;
  int vertexArrayObject;
{
  int remaining;
  int newRefCount;
  int attribBuffer;
  int attribNewRefCount;
  int arrayBuffer;
  int elementArrayBuffer;
  int *srcCursor;
  
  ((void (*)())_gleDestroyPluginVertexArray)(glContext,vertexArrayObject + 0x10);
  arrayBuffer = *(int *)(vertexArrayObject + 0x358);
  if ((arrayBuffer != 0) && (newRefCount = *(int *)(arrayBuffer + 8) + -1, *(int *)(arrayBuffer + 8) = newRefCount, newRefCount == 0)) {
    _gleFreeBufferObject(glContext,arrayBuffer);
  }
  elementArrayBuffer = *(int *)(vertexArrayObject + 0x35c);
  if ((elementArrayBuffer != 0) && (newRefCount = *(int *)(elementArrayBuffer + 8) + -1, *(int *)(elementArrayBuffer + 8) = newRefCount, newRefCount == 0)) {
    _gleFreeBufferObject(glContext,elementArrayBuffer);
  }
  srcCursor = (int *)(vertexArrayObject + 0x360);
  remaining = 0x1f;
  do {
    attribBuffer = *srcCursor;
    srcCursor = srcCursor + 1;
    if ((attribBuffer != 0) && (attribNewRefCount = *(int *)(attribBuffer + 8) + -1, *(int *)(attribBuffer + 8) = attribNewRefCount, attribNewRefCount == 0))
    {
      _gleFreeBufferObject(glContext,attribBuffer);
    }
    remaining = remaining + -1;
  } while (-1 < remaining);
  _gleVecFree(vertexArrayObject);
  return;
}

/* _gleDestroyPluginVertexArray @ 0x302c4 (120 bytes) */
void _gleDestroyPluginVertexArray(glContext, pluginHandleArray)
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
      (**(code **)(*rendererDispatch + 0x1b0))(*rendererContextPtr,*(undefined4 *)(handleOffset + pluginHandleArray));
      *(undefined4 *)(handleOffset + pluginHandleArray) = 0;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  return;
}

/* _glePPEmulatorTerminate @ 0x30340 (8 bytes) */
void _glePPEmulatorTerminate(glContext)
  int glContext;
{
  _PPEmulatorFree(*(undefined4 *)(glContext + 0x4a5c));
  return;
}

/* _gleFreeBufferState @ 0x30348 (180 bytes) */
void _gleFreeBufferState(glContext)
  int glContext;
{
  int newRefCount;
  int glContextPtr48f4;
  int pixelUnpackBuffer;
  int pixelPackBuffer;
  
  glContextPtr48f4 = *(int *)(glContext + 0x48f4);
  if (glContextPtr48f4 != 0) {
    newRefCount = *(int *)(glContextPtr48f4 + 8) + -1;
    *(int *)(glContextPtr48f4 + 8) = newRefCount;
    if (newRefCount == 0) {
      _gleFreeBufferObject(glContext,glContextPtr48f4);
    }
    *(undefined4 *)(glContext + 0x48f4) = 0;
  }
  pixelPackBuffer = *(int *)(glContext + 0x4a68);
  if ((pixelPackBuffer != 0) && (newRefCount = *(int *)(pixelPackBuffer + 8) + -1, *(int *)(pixelPackBuffer + 8) = newRefCount, newRefCount == 0)) {
    _gleFreeBufferObject(glContext,pixelPackBuffer);
  }
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  *(undefined4 *)(glContext + 0x4a68) = 0;
  if ((pixelUnpackBuffer != 0) && (newRefCount = *(int *)(pixelUnpackBuffer + 8) + -1, *(int *)(pixelUnpackBuffer + 8) = newRefCount, newRefCount == 0)) {
    _gleFreeBufferObject(glContext,pixelUnpackBuffer);
  }
  *(undefined4 *)(glContext + 0x4a6c) = 0;
  return;
}

/* _gleFreeShaderState @ 0x303fc (156 bytes) */
void _gleFreeShaderState(glContext)
  int glContext;
{
  int newRefCount;
  int currentProgram;
  
  currentProgram = *(int *)(glContext + 0x5430);
  if (currentProgram != 0) {
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    newRefCount = *(int *)(currentProgram + 8) + -1;
    *(int *)(currentProgram + 8) = newRefCount;
    if (newRefCount == 1) {
      ((int (*)())_gleDeleteHashNameAndObject)(glContext,*(int *)(glContext + 0x5148) + 0x6018,*(undefined4 *)(currentProgram + 4));
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    *(undefined4 *)(glContext + 0x5430) = 0;
  }
  return;
}

/* _gleFreePipelineProgramState @ 0x30498 (208 bytes) */
void _gleFreePipelineProgramState(glContext)
  int glContext;
{
  int newRefCount;
  int remaining;
  undefined4 *srcCursor;
  int programObject;
  
  if (*(int *)(glContext + 0x5418) != 0) {
    _free(*(int *)(glContext + 0x5418));
    *(undefined4 *)(glContext + 0x5418) = 0;
  }
  srcCursor = (undefined4 *)(glContext + 0x5428);
  remaining = 1;
  do {
    programObject = srcCursor[-2];
    if (programObject != 0) {
      if (*(int *)(programObject + 4) != 0) {
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
          _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
        }
        newRefCount = *(int *)(programObject + 8) + -1;
        *(int *)(programObject + 8) = newRefCount;
        if (newRefCount == 0) {
          ((void (*)())_gleFreePipelineProgramObject)(glContext,programObject);
        }
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
          _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        }
      }
      ((void (*)())_gleFreePipelineProgramObject)(glContext,*srcCursor);
    }
    remaining = remaining + -1;
    srcCursor = srcCursor + 1;
  } while (-1 < remaining);
  return;
}

/* _gleFreePipelineProgramObject @ 0x30568 (72 bytes) */
void _gleFreePipelineProgramObject(glContext, programObject)
  undefined4 glContext;
  int programObject;
{
  ((void (*)())_gleClearPipelineProgram)(glContext,programObject + 0x10);
  ((void (*)())_gleDestroyPluginPipelineProgram)(glContext,programObject + 0x10);
  _gleVecFree(programObject);
  return;
}

/* _gleClearPipelineProgram @ 0x305b0 (364 bytes) */
void _gleClearPipelineProgram(glContext, pipelineProgram)
  undefined4 glContext;
  int *pipelineProgram;
{
  int entryByteOffset;
  int entryPtr;
  int loopIndex;
  int loggedParamVectorThenDefaultTable;
  int remaining;
  
  loggedParamVectorThenDefaultTable = pipelineProgram[0x12f];
  if (pipelineProgram[1] != 0) {
    _free(pipelineProgram[1]);
    pipelineProgram[1] = 0;
  }
  pipelineProgram[2] = 0;
  pipelineProgram[3] = 0;
  *(undefined2 *)(pipelineProgram + 0x10) = 0;
  *(undefined2 *)((int)pipelineProgram + 0x42) = 0;
  *(undefined2 *)(pipelineProgram + 0x11) = 0;
  *(undefined2 *)((int)pipelineProgram + 0x46) = 0;
  *(undefined2 *)((int)pipelineProgram + 0x3e) = 0;
  if (*pipelineProgram != 0) {
    _PPStreamFree(*pipelineProgram);
    *pipelineProgram = 0;
  }
  if (*(short *)((int)pipelineProgram + 0x4ba) == 0) {
    if (pipelineProgram[0x135] != 0) {
      _PPEmulatorProgramFree(pipelineProgram[0x135]);
      pipelineProgram[0x135] = 0;
    }
    remaining = 0x100;
  }
  else if (*(short *)((int)pipelineProgram + 0x4ba) == 1) {
    if (pipelineProgram[0x135] != 0) {
      _LFSStreamFree(pipelineProgram[0x135]);
      pipelineProgram[0x135] = 0;
    }
    *(undefined2 *)(pipelineProgram + 0x138) = 0;
    *(undefined2 *)(pipelineProgram + 0x137) = 0;
    *(undefined2 *)((int)pipelineProgram + 0x4de) = 0;
    remaining = 0x80;
  }
  else {
    remaining = 0;
  }
  if (loggedParamVectorThenDefaultTable != 0) {
    if (*(short *)(pipelineProgram + 0x12e) != -0x7e00) {
      ((void (*)())_glePPUnlogParameters)(glContext,pipelineProgram,*(undefined4 *)(loggedParamVectorThenDefaultTable + 0x28),loggedParamVectorThenDefaultTable + *(int *)(loggedParamVectorThenDefaultTable + 0x2c) * 8);
    }
    _gleVecFree(loggedParamVectorThenDefaultTable);
    pipelineProgram[0x12f] = 0;
  }
  loggedParamVectorThenDefaultTable = pipelineProgram[0x134];
  if (loggedParamVectorThenDefaultTable != 0) {
    loopIndex = 0;
    for (; remaining != 0; remaining = remaining + -1) {
      entryByteOffset = loopIndex * 0x10;
      loopIndex = loopIndex + 1;
      entryPtr = entryByteOffset + loggedParamVectorThenDefaultTable;
      *(undefined4 *)(loggedParamVectorThenDefaultTable + entryByteOffset) = 0;
      *(undefined4 *)(entryPtr + 0xc) = 0x3f800000;
      *(undefined4 *)(entryPtr + 4) = 0;
      *(undefined4 *)(entryPtr + 8) = 0;
    }
  }
  return;
}

/* _gleDestroyPluginPipelineProgram @ 0x3071c (120 bytes) */
void _gleDestroyPluginPipelineProgram(glContext, pipelineProgramThenSlotCursor)
  int glContext;
  int pipelineProgramThenSlotCursor;
{
  int *rendererCallbacks;
  undefined4 *rendererHandlePtr;
  int rendererRecordCursor;
  int loopIndex;
  
  rendererRecordCursor = glContext + 0x10000;
  loopIndex = 0;
  if (*(char *)(glContext + 0x85a4) != '\0') {
    do {
      rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
      loopIndex = loopIndex + 1;
      rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
      rendererRecordCursor = rendererRecordCursor + 0x2e0;
      (**(code **)(*rendererCallbacks + 0x1a0))(*rendererHandlePtr,*(undefined4 *)(pipelineProgramThenSlotCursor + 0x498));
      *(undefined4 *)(pipelineProgramThenSlotCursor + 0x498) = 0;
      pipelineProgramThenSlotCursor = pipelineProgramThenSlotCursor + 4;
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  return;
}

/* _gleReclaimDrawPixelResources @ 0x30794 (184 bytes) */
void _gleReclaimDrawPixelResources(glContext)
  int glContext;
{
  undefined4 *glContextPtr74a0;
  uint loopIndex;
  
  glContextPtr74a0 = *(undefined4 **)(glContext + 0x74a0);
  if (glContextPtr74a0 != (undefined4 *)0x0) {
    loopIndex = 0;
    if (*(int *)(glContext + 0x7490) != 0) {
      while( true ) {
        _gleDeletePluginTexture(glContext,glContextPtr74a0[loopIndex]);
        if (*(uint *)(glContext + 0x7490) <= loopIndex + 1) break;
        glContextPtr74a0 = *(undefined4 **)(glContext + 0x74a0);
        loopIndex = loopIndex + 1;
      }
      glContextPtr74a0 = *(undefined4 **)(glContext + 0x74a0);
    }
    _gleVecFree(*glContextPtr74a0);
    _gleVecFree(*(undefined4 *)(glContext + 0x74a0));
  }
  if (*(int *)(0x74a4 + glContext) != 0) {
    _gleVecFree(*(int *)(0x74a4 + glContext));
  }
  *(undefined4 *)(0x74a4 + glContext) = 0;
  *(undefined4 *)(glContext + 0x7488) = 0;
  *(undefined4 *)(glContext + 0x7494) = 0;
  *(undefined4 *)(glContext + 0x748c) = 0;
  *(undefined4 *)(glContext + 0x7490) = 0;
  *(undefined4 *)(glContext + 0x7498) = 0;
  *(undefined4 *)(glContext + 0x749c) = 0;
  *(undefined4 *)(glContext + 0x74a0) = 0;
  return;
}

/* _gleFreeMapData @ 0x3084c (16 bytes) */
void _gleFreeMapData(glContext)
  int glContext;
{
  if (*(int *)(glContext + 0x7450) == 0) {
    return;
  }
  _free(*(int *)(glContext + 0x7450));
  return;
}

/* _gleFreeTextureState @ 0x3085c (376 bytes) */
void _gleFreeTextureState(glContext)
  int glContext;
{
  int remaining2;
  int remaining;
  int loopIndex;
  int refCount;
  int textureObjectThenSlotBase;
  int unitSlotBaseThenSlotCursor;
  int remaining3;
  int *srcCursor;
  int textureObject;
  
  loopIndex = 0;
  unitSlotBaseThenSlotCursor = glContext;
  do {
    srcCursor = (int *)(unitSlotBaseThenSlotCursor + 0x5154);
    remaining3 = 4;
    do {
      textureObject = *srcCursor;
      srcCursor = srcCursor + 1;
      if ((textureObject != 0) && (*(int *)(textureObject + 4) != 0)) {
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
          _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
        }
        refCount = *(int *)(textureObject + 8) + -1;
        *(int *)(textureObject + 8) = refCount;
        if (refCount == 0) {
          _gleFreeTextureObject(glContext,textureObject);
        }
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
          _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        }
      }
      remaining3 = remaining3 + -1;
    } while (-1 < remaining3);
    loopIndex = loopIndex + 1;
    unitSlotBaseThenSlotCursor = unitSlotBaseThenSlotCursor + 0x14;
  } while (loopIndex < 0x10);
  srcCursor = (int *)(glContext + 0x52d4);
  remaining = 0xf;
  do {
    textureObjectThenSlotBase = *srcCursor;
    srcCursor = srcCursor + 1;
    if (textureObjectThenSlotBase != 0) {
      _gleFreeTextureObject(glContext,textureObjectThenSlotBase);
    }
    remaining = remaining + -1;
  } while (-1 < remaining);
  textureObjectThenSlotBase = glContext + 0x52b0;
  remaining2 = 2;
  do {
    if (*(int *)(textureObjectThenSlotBase + 0xc) != 0) {
      _gleFreeTextureObject(glContext,*(int *)(textureObjectThenSlotBase + 0xc));
    }
    if (*(int *)(textureObjectThenSlotBase + 0x18) != 0) {
      _gleFreeTextureObject(glContext,*(int *)(textureObjectThenSlotBase + 0x18));
    }
    remaining2 = remaining2 + -1;
    textureObjectThenSlotBase = textureObjectThenSlotBase + 4;
  } while (-1 < remaining2);
  unitSlotBaseThenSlotCursor = glContext;
  do {
    if (*(int *)(unitSlotBaseThenSlotCursor + 0x5294) != 0) {
      _gleFreeTextureObject(glContext,*(int *)(unitSlotBaseThenSlotCursor + 0x5294));
    }
    if (*(int *)(unitSlotBaseThenSlotCursor + 0x52a8) != 0) {
      _gleFreeTextureObject(glContext,*(int *)(unitSlotBaseThenSlotCursor + 0x52a8));
    }
    unitSlotBaseThenSlotCursor = unitSlotBaseThenSlotCursor + 4;
  } while (unitSlotBaseThenSlotCursor <= glContext + 0x10);
  return;
}

/* _gleReleaseSharedState @ 0x309d4 (288 bytes) */
int _gleReleaseSharedState(glContext)
  int glContext;
{
  int remaining;
  int loopIndex;
  undefined4 releasedLastReference;
  undefined *tableCursor;
  int referenceCountBefore;
  undefined *sharedStateThenRecordCursor;
  int bucketOffset;
  int *objectOrRangeNode;
  int *nextObjectOrRangeNode;
  int remaining2;
  
  sharedStateThenRecordCursor = *(undefined **)(glContext + 0x5148);
  _pthread_mutex_lock(sharedStateThenRecordCursor + 0x8028);
  referenceCountBefore = *(int *)(sharedStateThenRecordCursor + 0x8020);
  *(int *)(sharedStateThenRecordCursor + 0x8020) = referenceCountBefore + -1;
  _pthread_mutex_unlock(sharedStateThenRecordCursor + 0x8028);
  releasedLastReference = 0;
  if (referenceCountBefore < 2) {
    loopIndex = 0;
    ((void (*)())_gleDetachShaderObjects)(glContext);
    tableCursor = sharedStateThenRecordCursor;
    do {
      remaining2 = 0x3ff;
      bucketOffset = loopIndex * 0x1004;
      do {
        objectOrRangeNode = *(int **)(sharedStateThenRecordCursor + bucketOffset);
        if (objectOrRangeNode != (int *)0x0) {
          *(undefined4 *)(sharedStateThenRecordCursor + bucketOffset) = 0;
          do {
            nextObjectOrRangeNode = (int *)*objectOrRangeNode;
            (*(code *)objectOrRangeNode[3])(glContext,objectOrRangeNode);
            objectOrRangeNode = nextObjectOrRangeNode;
          } while (nextObjectOrRangeNode != (int *)0x0);
        }
        remaining2 = remaining2 + -1;
        bucketOffset = bucketOffset + 4;
      } while (-1 < remaining2);
      objectOrRangeNode = *(int **)(tableCursor + 0x1000);
      if (objectOrRangeNode != (int *)0x0) {
        *(undefined4 *)(tableCursor + 0x1000) = 0;
        do {
          nextObjectOrRangeNode = (int *)*objectOrRangeNode;
          _free(objectOrRangeNode);
          objectOrRangeNode = nextObjectOrRangeNode;
        } while (nextObjectOrRangeNode != (int *)0x0);
      }
      loopIndex = loopIndex + 1;
      tableCursor = ((unsigned char *)0x00001004) + (int)tableCursor;
    } while (loopIndex < 8);
    sharedStateThenRecordCursor = sharedStateThenRecordCursor + 0x10000;
    remaining = 1;
    do {
      if (*(int *)(sharedStateThenRecordCursor + -0x7560) != 0) {
        _free(*(int *)(sharedStateThenRecordCursor + -0x7560));
      }
      remaining = remaining + -1;
      *(undefined4 *)(sharedStateThenRecordCursor + -0x7560) = 0;
      sharedStateThenRecordCursor = sharedStateThenRecordCursor + 0xa30;
    } while (-1 < remaining);
    releasedLastReference = 1;
  }
  return releasedLastReference;
}

/* _gleDetachShaderObjects @ 0x30af4 (144 bytes) */
void _gleDetachShaderObjects(glContext)
  int glContext;
{
  undefined *detachIterFunc;
  int sharedState;
  int *nextBucket;
  int *bucketSlotThenObject;
  
  detachIterFunc = PTR__gleDetachShaderObjectIterFunc_001113e8;
  sharedState = *(int *)(glContext + 0x5148);
  bucketSlotThenObject = (int *)(sharedState + 0x6018);
  do {
    nextBucket = bucketSlotThenObject + 1;
    for (bucketSlotThenObject = (int *)*bucketSlotThenObject; bucketSlotThenObject != (int *)0x0; bucketSlotThenObject = (int *)*bucketSlotThenObject) {
      (*(code *)detachIterFunc)(glContext,bucketSlotThenObject);
    }
    bucketSlotThenObject = nextBucket;
  } while ((int)nextBucket <= sharedState + 0x7014);
  return;
}

/* _gleDestroySharedState @ 0x30b84 (132 bytes) */
void _gleDestroySharedState(glContext)
  int glContext;
{
  int rendererDispatchTable;
  undefined4 rendererSharedHandle;
  int sharedState;
  int loopIndex;
  undefined4 *srcCursor2;
  int *srcCursor;
  
  loopIndex = 0;
  sharedState = *(int *)(glContext + 0x5148);
  if (*(char *)(glContext + 0x85a4) != '\0') {
    srcCursor = (int *)(glContext + 0x8884);
    srcCursor2 = (undefined4 *)(sharedState + 0x8054);
    do {
      rendererDispatchTable = *srcCursor;
      srcCursor = srcCursor + 0xb8;
      rendererSharedHandle = *srcCursor2;
      loopIndex = loopIndex + 1;
      srcCursor2 = srcCursor2 + 1;
      (**(code **)(rendererDispatchTable + 0x128))(rendererSharedHandle);
    } while (loopIndex < (int)(uint)*(byte *)(glContext + 0x85a4));
  }
  _pthread_mutex_destroy(sharedState + 0x8028);
  _free(sharedState);
  return;
}

/* _glTexCoord2fv_Exec @ 0x30c08 (36 bytes) */
void _glTexCoord2fv_Exec(glContext, v)
  int glContext;
  undefined4 *v;
{
  undefined4 tCoordWord;
  
  tCoordWord = v[1];
  *(undefined4 *)(glContext + 0x120) = *v;
  *(undefined4 *)(glContext + 300) = *(undefined4 *)(glContext + 0x24);
  *(undefined4 *)(glContext + 0x124) = tCoordWord;
  *(undefined4 *)(glContext + 0x128) = *(undefined4 *)(glContext + 0x20);
  return;
}

/* _glVertex2i_Exec @ 0x30c2c (144 bytes) */
void _glVertex2i_Exec(glContext, x, y)
  int glContext;
  uint x;
  uint y;
{
  code *vertexFunc;
  
  vertexFunc = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    vertexFunc = *(code **)(glContext + 0x28);
  }
  ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)(float)((double)CONCAT44(0x43300000,x ^ 0x80000000) -
                                   DOUBLE_00108d58),(double)(float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - DOUBLE_00108d58),(double)*(float *)(glContext + 0x20),(double)*(float *)(glContext + 0x24));
  return;
}

/* _glGetBooleanv_Exec @ 0x30cbc (272 bytes) */
void _glGetBooleanv_Exec(glContext, pname, params)
  int glContext;
  undefined4 pname;
  int params;
{
  int loopIndex2;
  double doubleZero;
  undefined4 glErrorCode;
  int intValue;
  int remaining;
  double *cursor;
  int loopIndex;
  double doubleValue;
  undefined1 stateFlagBytes [16];
  double stateValues [16];
  int valueType [4];
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    cursor = stateValues;
    remaining = _gleGetState(glContext,pname,cursor,valueType,stateFlagBytes);
    doubleZero = DOUBLE_00108d60;
    if (remaining == 0) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorReturn;
    }
    if (remaining != -1) {
      if (valueType[0] != 0x1404) {
        loopIndex = 0;
        if (remaining < 1) {
          return;
        }
        do {
          doubleValue = *cursor;
          cursor = cursor + 1;
          *(bool *)(params + loopIndex) = doubleValue != doubleZero;
          loopIndex = loopIndex + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
        return;
      }
      loopIndex2 = 0;
      if (remaining < 1) {
        return;
      }
      do {
        intValue = *(int *)cursor;
        cursor = cursor + 1;
        *(char *)(params + loopIndex2) = '\x01' - (intValue == 0);
        loopIndex2 = loopIndex2 + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
      return;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glDeleteProgramsARB_Exec @ 0x30dcc (300 bytes) */
void _glDeleteProgramsARB_Exec(glContext, n, programs)
  int glContext;
  int n;
  int *programs;
{
  undefined4 glErrorCode;
  int boundProgram;
  uint loopIndex;
  int programName;
  int *srcCursor;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (-1 < n) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_lock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (0 < n) {
        do {
          programName = *programs;
          programs = programs + 1;
          if (programName != 0) {
            loopIndex = 0;
            srcCursor = (int *)(glContext + 0x5420);
            do {
              boundProgram = *srcCursor;
              srcCursor = srcCursor + 1;
              if (programName == *(int *)(boundProgram + 4)) {
                _gleBindPipelineProgram(glContext,loopIndex,0);
              }
              loopIndex = loopIndex + 1;
            } while (loopIndex < 2);
            ((int (*)())_gleDeleteHashNameAndObject)(glContext,*(int *)(glContext + 0x5148) + 0x4010,programName);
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

/* _gleDeleteHashNameAndObject @ 0x30ef8 (136 bytes) */
int _gleDeleteHashNameAndObject(glContext, forwardedArg2, forwardedArg3)
  undefined4 glContext;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
{
  int newRefCount;
  int removeNameResultThenObject;
  undefined4 wasDeleted;
  
  removeNameResultThenObject = ((int (*)())_gleRemoveHashName)(forwardedArg2,forwardedArg3);
  wasDeleted = 0;
  if (removeNameResultThenObject != 0) {
    removeNameResultThenObject = _gleRemoveHashObject(forwardedArg2,forwardedArg3);
    if ((removeNameResultThenObject != 0) && (newRefCount = *(int *)(removeNameResultThenObject + 8) + -1, *(int *)(removeNameResultThenObject + 8) = newRefCount, newRefCount == 0))
    {
      (**(code **)(removeNameResultThenObject + 0xc))(glContext,removeNameResultThenObject);
    }
    wasDeleted = 1;
  }
  return wasDeleted;
}

/* _gleRemoveHashName @ 0x30f80 (228 bytes) */
int _gleRemoveHashName(nameTable, name)
  int nameTable;
  uint name;
{
  undefined4 savedNextLink;
  uint nameAfter;
  undefined4 *previousLink;
  undefined4 *allocatedBlock;
  uint rangeStart;
  uint rangeEnd;
  undefined4 *currentNode;
  undefined4 *nextNode;
  
  if (*(undefined4 **)(nameTable + 0x1000) != (undefined4 *)0x0) {
    nameAfter = name + 1;
    previousLink = (undefined4 *)(nameTable + 0x1000);
    currentNode = *(undefined4 **)(nameTable + 0x1000);
    do {
      rangeStart = currentNode[1];
      rangeEnd = rangeStart + currentNode[2];
      if (name < rangeStart) {
        return 0;
      }
      if (name < rangeEnd) {
        if (rangeStart < name) {
          currentNode[2] = name - rangeStart;
          if (nameAfter < rangeEnd) {
            allocatedBlock = (undefined4 *)_malloc(0xc);
            savedNextLink = *currentNode;
            allocatedBlock[1] = nameAfter;
            *allocatedBlock = savedNextLink;
            allocatedBlock[2] = (rangeEnd - name) + -1;
            *currentNode = allocatedBlock;
          }
        }
        else if (nameAfter < rangeEnd) {
          currentNode[1] = rangeStart + 1;
          currentNode[2] = (rangeEnd - rangeStart) + -1;
        }
        else {
          *previousLink = *currentNode;
          _free(currentNode);
        }
        return 1;
      }
      nextNode = (undefined4 *)*currentNode;
      previousLink = currentNode;
      currentNode = nextNode;
    } while (nextNode != (undefined4 *)0x0);
  }
  return 0;
}

/* _glePPUnlogParameters @ 0x31064 (248 bytes) */
void _glePPUnlogParameters(glContext, program, paramCount, paramEntries)
  int glContext;
  int program;
  int paramCount;
  int paramEntries;
{
  ushort slotPriority;
  uint slotIndex;
  uint bankIndex;
  int bankStateThenSlotPriorityAddress;
  int slotRecord;
  int sharedState;
  int loopIndex;
  uint paramWord2;
  int slotBitmapWord;
  
  loopIndex = 0;
  bankIndex = (uint)*(ushort *)(program + 0x4ba);
  sharedState = *(int *)(glContext + 0x5148);
  bankStateThenSlotPriorityAddress = bankIndex * 0xa30 + sharedState;
  *(int *)(bankStateThenSlotPriorityAddress + 0x8a98) = *(int *)(bankStateThenSlotPriorityAddress + 0x8a98) + 1;
  if (paramCount != 0) {
    do {
      paramWord2 = *(uint *)(loopIndex * 8 + paramEntries + 4);
      if ((*(uint *)(loopIndex * 8 + paramEntries) & 0x1f0000) != 0) {
        slotIndex = paramWord2 & 0xffff;
        bankStateThenSlotPriorityAddress = (bankIndex * 0x518 + slotIndex) * 2 + sharedState;
        slotPriority = *(ushort *)(bankStateThenSlotPriorityAddress + 0x8874);
        if (slotPriority == 1) {
          slotRecord = (bankIndex * 0x146 + slotIndex) * 8 + sharedState;
          slotBitmapWord = (bankIndex * 0x28c + (slotIndex >> 5)) * 4 + sharedState;
          *(undefined2 *)(bankStateThenSlotPriorityAddress + 0x8874) = 0;
          *(undefined4 *)(slotRecord + 0x8074) = 0;
          *(undefined4 *)(slotRecord + 0x8078) = 0;
          *(uint *)(slotBitmapWord + 0x8a74) = *(uint *)(slotBitmapWord + 0x8a74) | 1 << (paramWord2 & 0x1f);
        }
        else if (1 < slotPriority) {
          *(ushort *)(bankStateThenSlotPriorityAddress + 0x8874) = slotPriority - 1;
        }
      }
      loopIndex = loopIndex + 1;
      paramCount = paramCount + -1;
    } while (paramCount != 0);
  }
  return;
}

/* _gleDestroyEnableHashTable @ 0x3115c (104 bytes) */
void _gleDestroyEnableHashTable()
{
  int hashTable;
  int bucketObject;
  int remaining;
  int *srcCursor;
  
  hashTable = _gle_enable_hash_table;
  remaining = 0x3ff;
  srcCursor = (int *)(_gle_enable_hash_table + 8);
  do {
    bucketObject = *srcCursor;
    srcCursor = srcCursor + 4;
    if (bucketObject != 0) {
      ((void (*)())_gleFreeEnableHashObject)(bucketObject);
    }
    remaining = remaining + -1;
  } while (-1 < remaining);
  _free(hashTable);
  _gle_enable_hash_table = 0;
  return;
}

/* _gleFreeEnableHashObject @ 0x311c4 (60 bytes) */
void _gleFreeEnableHashObject(chainNode)
  int chainNode;
{
  if (*(int *)(chainNode + 8) != 0) {
    ((void (*)())_gleFreeEnableHashObject)(*(int *)(chainNode + 8));
  }
  _free(chainNode);
  return;
}

/* _glVertex4f_Exec @ 0x31200 (32 bytes) */
void _glVertex4f_Exec(int glContext,int a4,int a5,int a6,int a7,int a8,double x,double y,double z,double w)
{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x28);
  }
                    
                    
  ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,a4,a5,a6,a7,*(int *)(glContext + 0x4858),x,y,z,w);
  return;
}

/* _glFrustum_Exec @ 0x31220 (660 bytes) */
void _glFrustum_Exec(int glContext,double left,double right,double bottom,double top,float zNear,double zFar,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  float rightMinusLeft;
  float frustumXScale;
  float topMinusBottom;
  float frustumYScale;
  float nearMinusFar;
  float frustumD;
  float frustumB;
  float absExtent;
  float frustumA;
  float frustumC;
  float column2X;
  float column2Y;
  float column2Z;
  float column2W;
  undefined4 glErrorCode;
  float *currentMatrix;
  float twoNear;
  
  currentMatrix = *(float **)(glContext + 0x4fec);
  if ((*(short *)(glContext + 0x4a10) < 0) && (*(int *)(glContext + 0x4ff4) < 0x18)) {
    if ((!(zNear <= DOUBLE_00108d60)) && (!(zFar <= DOUBLE_00108d60))) {
      rightMinusLeft = (float)(right - left);
      topMinusBottom = (float)(top - bottom);
      nearMinusFar = (float)(zNear - zFar);
      absExtent = rightMinusLeft;
      if (!(0.0 <= rightMinusLeft)) {
        absExtent = -rightMinusLeft;
      }
      if (!(absExtent < FLOAT_00108e80)) {
        absExtent = topMinusBottom;
        if (!(FLOAT_00108e50 <= topMinusBottom)) {
          absExtent = -topMinusBottom;
        }
        if (!(absExtent < FLOAT_00108e80)) {
          absExtent = nearMinusFar;
          if (!(FLOAT_00108e50 <= nearMinusFar)) {
            absExtent = -nearMinusFar;
          }
          if (!(absExtent < FLOAT_00108e80)) {
            column2X = currentMatrix[8];
            column2Y = currentMatrix[9];
            column2Z = currentMatrix[10];
            column2W = currentMatrix[0xb];
            frustumB = (float)((top + bottom) * (double)(1.0 / topMinusBottom));
            frustumA = (float)((right + left) * (double)(1.0 / rightMinusLeft));
            frustumC = (float)((zFar + zNear) * (double)(1.0 / nearMinusFar));
            twoNear = (double)(zNear + zNear);
            frustumXScale = (float)((double)twoNear * (double)(1.0 / rightMinusLeft));
            currentMatrix[8] = (column2X * frustumC + (*currentMatrix * frustumA + currentMatrix[4] * frustumB)) - currentMatrix[0xc];
            frustumD = (float)(zFar * (double)twoNear * (double)(1.0 / nearMinusFar));
            frustumYScale = (float)((double)twoNear * (double)(1.0 / topMinusBottom));
            currentMatrix[9] = (column2Y * frustumC + (currentMatrix[1] * frustumA + currentMatrix[5] * frustumB)) - currentMatrix[0xd];
            currentMatrix[10] = (column2Z * frustumC + (currentMatrix[2] * frustumA + currentMatrix[6] * frustumB)) - currentMatrix[0xe];
            currentMatrix[0xb] = (column2W * frustumC + (currentMatrix[3] * frustumA + currentMatrix[7] * frustumB)) - currentMatrix[0xf]
            ;
            currentMatrix[3] = currentMatrix[3] * frustumXScale;
            currentMatrix[4] = currentMatrix[4] * frustumYScale;
            *currentMatrix = *currentMatrix * frustumXScale;
            currentMatrix[5] = currentMatrix[5] * frustumYScale;
            currentMatrix[1] = currentMatrix[1] * frustumXScale;
            currentMatrix[6] = currentMatrix[6] * frustumYScale;
            currentMatrix[2] = currentMatrix[2] * frustumXScale;
            currentMatrix[0xf] = column2W * frustumD;
            currentMatrix[0xc] = column2X * frustumD;
            currentMatrix[0xd] = column2Y * frustumD;
            currentMatrix[0xe] = column2Z * frustumD;
            currentMatrix[7] = currentMatrix[7] * frustumYScale;
            *(uint *)(glContext + 0x50ac) = *(uint *)(glContext + 0x50ac) | *(uint *)(glContext + 0x50a8);
            *(uint *)(glContext + 0x50b0) = *(uint *)(glContext + 0x50b0) | *(uint *)(glContext + 0x50a8);
            return;
          }
        }
      }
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

/* _glShadeModel_Exec @ 0x314b4 (160 bytes) */
void _glShadeModel_Exec(glContext, mode)
  int glContext;
  int mode;
{
  undefined *clipInterpFunc;
  undefined *eyeInterpFunc;
  undefined4 glErrorCode;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (mode - 0x1d00U < 2) {
      *(int *)(glContext + 0x34f4) = mode;
      _gleUpdatePrimitiveData(glContext);
      eyeInterpFunc = PTR__gleSetEyeInterpFunc_0011203c;
      clipInterpFunc = PTR__gleSetClipInterpFunc_00112038;
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x8000000;
      *(undefined **)(glContext + 0x49c8) = eyeInterpFunc;
      *(undefined **)(glContext + 0x49cc) = clipInterpFunc;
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

/* _glClearDepth_Exec @ 0x31554 (140 bytes) */
void _glClearDepth_Exec(int glContext,double depth)
{
  uint clampedDepthHighWord;
  bool depthBelowLowerBound;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) == 0) {
      *(undefined4 *)(glContext + 0x7574) = 0x502;
      return;
    }
    return;
  }
  depthBelowLowerBound = depth < DOUBLE_00108d60;
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x10;
  if (depthBelowLowerBound) {
    clampedDepthHighWord = 0;
  }
  else {
    if (!(DOUBLE_00108d68 < depth)) goto storeClearDepth;
    clampedDepthHighWord = 0x3ff00000;
  }
  depth = GH_U2D((unsigned long long)clampedDepthHighWord << 0x20);
storeClearDepth:
  *(double *)(glContext + 0x30e8) = depth;
  return;
}

/* _glDepthFunc_Exec @ 0x315e0 (88 bytes) */
void _glDepthFunc_Exec(glContext, func)
  int glContext;
  int func;
{
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((7 < func - 0x200U) && (*(int *)(glContext + 0x7574) == 0)) {
      *(undefined4 *)(glContext + 0x7574) = 0x500;
    }
    *(short *)(glContext + 0x3124) = (short)func;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200;
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _gleSetEnable_LINE_SMOOTH @ 0x31638 (32 bytes) */
void _gleSetEnable_LINE_SMOOTH(glContext, unusedArg2, enable)
  int glContext;
  undefined4 unusedArg2;
  uint enable;
{
  if (*(byte *)(glContext + 0x318d) == enable) {
    return;
  }
  *(char *)(glContext + 0x318d) = (char)enable;
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x4000;
  return;
}

/* _glLightfv_Exec @ 0x31658 (1460 bytes) */
void _glLightfv_Exec(int glContext,int light,undefined4 pname,float *params,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8,double unusedFloatArg9,double unusedFloatArg10)
{
  byte dirtyBitIndex;
  float positionY;
  float positionZ;
  float positionW;
  float positionX;
  float spotCutoffValue;
  float spotExponentValue;
  undefined4 glErrorCode;
  int lightRecord;
  int dirtyWord348Ptr;
  int glContextWord5424;
  uint dirtyBitIndex2;
  int dirtyWord324Ptr;
  uint lightIndex;
  double cosValue;
  double incomingStackWord_ffffffa8;
  double incomingStackWord_ffffffb0;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorReturn;
  }
  lightIndex = light - 0x4000;
  if (7 < lightIndex) {
switchD_000316d0_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
    goto storeGlErrorReturn;
  }
  lightRecord = glContext + lightIndex * 0x80;
  switch(pname) {
  case 0x1200:
    *(float *)(lightRecord + 0x2820) = *params;
    *(float *)(lightRecord + 0x2824) = params[1];
    *(float *)(lightRecord + 0x2828) = params[2];
    *(float *)(lightRecord + 0x282c) = params[3];
    *(byte *)(*(int *)(glContext + 0x4dd0) + 0x234) =
         *(byte *)(*(int *)(glContext + 0x4dd0) + 0x234) | 0x1e;
    *(byte *)(*(int *)(glContext + 0x4dd4) + 0x234) =
         *(byte *)(*(int *)(glContext + 0x4dd4) + 0x234) | 0x1e;
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 600);
    }
    else {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x28c);
    }
    dirtyWord324Ptr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWord324Ptr + 0x324) = *(uint *)(dirtyWord324Ptr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 600);
    break;
  case 0x1201:
    *(float *)(lightRecord + 0x2830) = *params;
    *(float *)(lightRecord + 0x2834) = params[1];
    *(float *)(lightRecord + 0x2838) = params[2];
    *(float *)(lightRecord + 0x283c) = params[3];
    *(byte *)(*(int *)(glContext + 0x4dd0) + 0x234) =
         *(byte *)(*(int *)(glContext + 0x4dd0) + 0x234) | 0x1e;
    *(byte *)(*(int *)(glContext + 0x4dd4) + 0x234) =
         *(byte *)(*(int *)(glContext + 0x4dd4) + 0x234) | 0x1e;
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x259);
    }
    else {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x28d);
    }
    dirtyWord324Ptr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWord324Ptr + 0x324) = *(uint *)(dirtyWord324Ptr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 0x259);
    break;
  case 0x1202:
    *(float *)(lightRecord + 0x2840) = *params;
    *(float *)(lightRecord + 0x2844) = params[1];
    *(float *)(lightRecord + 0x2848) = params[2];
    *(float *)(lightRecord + 0x284c) = params[3];
    *(byte *)(*(int *)(glContext + 0x4dd0) + 0x234) =
         *(byte *)(*(int *)(glContext + 0x4dd0) + 0x234) | 0x1e;
    *(byte *)(*(int *)(glContext + 0x4dd4) + 0x234) =
         *(byte *)(*(int *)(glContext + 0x4dd4) + 0x234) | 0x1e;
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25a);
    }
    else {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x28e);
    }
    dirtyWord324Ptr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWord324Ptr + 0x324) = *(uint *)(dirtyWord324Ptr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 0x25a);
    break;
  case 0x1203:
    positionX = *params;
    *(float *)(lightRecord + 0x2850) = positionX;
    positionY = params[1];
    *(float *)(lightRecord + 0x2854) = positionY;
    positionZ = params[2];
    *(float *)(lightRecord + 0x2858) = positionZ;
    positionW = params[3];
    *(float *)(lightRecord + 0x285c) = positionW;
    *(float *)(lightRecord + 0x2850) =
         positionW * *(float *)(glContext + 0x1cf0) +
         (positionZ * *(float *)(glContext + 0x1ce0) +
         (positionX * *(float *)(glContext + 0x1cc0) + positionY * *(float *)(glContext + 0x1cd0)));
    *(float *)(lightRecord + 0x2854) =
         positionW * *(float *)(glContext + 0x1cf4) +
         (positionZ * *(float *)(glContext + 0x1ce4) +
         (positionX * *(float *)(glContext + 0x1cc4) + positionY * *(float *)(glContext + 0x1cd4)));
    *(float *)(lightRecord + 0x2858) =
         positionW * *(float *)(glContext + 0x1cf8) +
         (positionZ * *(float *)(glContext + 0x1ce8) +
         (positionX * *(float *)(0x1cc8 + glContext) + positionY * *(float *)(glContext + 0x1cd8)));
    *(float *)(lightRecord + 0x285c) =
         positionW * *(float *)(glContext + 0x1cfc) +
         (positionZ * *(float *)(glContext + 0x1cec) +
         (positionX * *(float *)(glContext + 0x1ccc) + positionY * *(float *)(glContext + 0x1cdc)));
    ((double (*)())_gleUpdateLightPosition)(glContext,lightIndex,forwardedFloatArg1);
    goto markLightStateChanged;
  case 0x1204:
    *(float *)(lightRecord + 0x2860) = *params;
    *(float *)(lightRecord + 0x2864) = params[1];
    *(float *)(lightRecord + 0x2868) = params[2];
    ((void (*)())_gleTransformLightDirection)(glContext,lightIndex,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
               forwardedFloatArg8,incomingStackWord_ffffffa8,incomingStackWord_ffffffb0);
    goto markLightStateChanged;
  case 0x1205:
    spotExponentValue = *params;
    if ((spotExponentValue < FLOAT_00108e50) ||
       ((float)((double)CONCAT44(0x43300000,
                                 *(uint *)(*(int *)(glContext + 0x468c) + 0xa4) ^ 0x80000000) -
               DOUBLE_00108d58) < spotExponentValue)) goto raiseInvalidValueIfUnset;
    *(float *)(lightRecord + 0x287c) = spotExponentValue;
    _gleUpdateLightExponents(glContext,lightIndex);
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25d);
    }
    else {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x291);
    }
    dirtyWord324Ptr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWord324Ptr + 0x324) = *(uint *)(dirtyWord324Ptr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 0x25d);
    break;
  case 0x1206:
    spotCutoffValue = *params;
    if ((FLOAT_00108e50 <= spotCutoffValue) && (spotCutoffValue <= FLOAT_00108e88)) {
      *(float *)(lightRecord + 0x2890) = spotCutoffValue;
      cosValue = _cos((double)(*params * FLOAT_00108e84));
      *(float *)(lightRecord + 0x286c) = (float)cosValue;
    }
    else {
      if (spotCutoffValue != FLOAT_00108e8c) goto raiseInvalidValueIfUnset;
      *(undefined4 *)(lightRecord + 0x2890) = 0;
      *(undefined4 *)(lightRecord + 0x286c) = 0xbf800000;
    }
    _gleUpdateLightExponents(glContext,lightIndex);
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25c);
    }
    else {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x290);
    }
    dirtyWord324Ptr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWord324Ptr + 0x324) = *(uint *)(dirtyWord324Ptr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 0x25c);
    break;
  case 0x1207:
    if (!(*params < FLOAT_00108e50)) {
      *(float *)(lightRecord + 0x2870) = *params;
updateLightAttenuation:
      _gleUpdateLightAttenuation(glContext,lightIndex);
      goto markLightStateChanged;
    }
    goto raiseInvalidValueIfUnset;
  case 0x1208:
    if (!(*params < FLOAT_00108e50)) {
      *(float *)(lightRecord + 0x2874) = *params;
      goto updateLightAttenuation;
    }
    goto raiseInvalidValueIfUnset;
  case 0x1209:
    if (!(*params < FLOAT_00108e50)) {
      *(float *)(lightRecord + 0x2878) = *params;
      goto updateLightAttenuation;
    }
raiseInvalidValueIfUnset:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
storeGlErrorReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  default:
    goto switchD_000316d0_default;
  }
  dirtyWord348Ptr = (dirtyBitIndex2 >> 3 & 0x1c) + glContext;
  *(uint *)(dirtyWord348Ptr + 0x348) = *(uint *)(dirtyWord348Ptr + 0x348) | 1 << (dirtyBitIndex2 & 0x1f);
markLightStateChanged:
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 4 << (lightIndex * 2 & 0x3e);
  return;
}

/* _gleSetEnable_LIGHT @ 0x31c34 (144 bytes) */
void _gleSetEnable_LIGHT(glContext, cap, enable)
  int glContext;
  int cap;
  int enable;
{
  uint newLightEnableBits;
  uint lightIndex;
  
  lightIndex = cap - 0x4000;
  newLightEnableBits = *(uint *)(glContext + 0x30a0) &
          (-2 << (lightIndex & 0x1f) | 0xfffffffeU >> 0x20 - (lightIndex & 0x1f)) | enable << (lightIndex & 0x3f);
  if (*(uint *)(glContext + 0x30a0) != newLightEnableBits) {
    *(uint *)(glContext + 0x30a0) = newLightEnableBits;
    *(undefined1 *)(*(int *)(glContext + 0x4dd0) + 0x234) = 0x1f;
    *(undefined1 *)(*(int *)(glContext + 0x4dd4) + 0x234) = 0x1f;
    _gleUpdateLightFast(glContext,lightIndex);
    _gleUpdateLightModelFunc(glContext);
    *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 8 << (lightIndex * 2 & 0x3e);
  }
  return;
}

/* _gleSetEnable_LIGHTING @ 0x31cc4 (220 bytes) */
void _gleSetEnable_LIGHTING(glContext, unusedArg2, enable)
  int glContext;
  undefined4 unusedArg2;
  uint enable;
{
  undefined *setClipInterpFunc;
  undefined1 newByte316b;
  
  if (*(byte *)(glContext + 0x30aa) != enable) {
    *(char *)(glContext + 0x30aa) = (char)enable;
    if (*(char *)(glContext + 0x4664) == '\0') {
      if (enable == 0) {
        newByte316b = *(undefined1 *)(glContext + 0x4fea);
      }
      else {
        newByte316b = *(short *)(glContext + 0x30a8) == -0x7e06;
      }
      *(undefined1 *)(glContext + 0x316b) = newByte316b;
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800;
    }
    *(uint *)(glContext + 0x50ac) = *(uint *)(glContext + 0x50ac) | 1;
    *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 2;
    _gleUpdateInverseNeeds(glContext);
    _gleSelectVertexSubmitFunc(glContext);
    _gleSelectVertexAddMaterialFunc(glContext);
    setClipInterpFunc = PTR__gleSetClipInterpFunc_00112038;
    *(undefined **)(glContext + 0x49c8) = PTR__gleSetEyeInterpFunc_0011203c;
    *(undefined **)(glContext + 0x49cc) = setClipInterpFunc;
    _gleUpdatePolyMode(glContext);
    return;
  }
  return;
}

/* _gleSetEnable_RESCALE_NORMAL_EXT @ 0x31da0 (44 bytes) */
void _gleSetEnable_RESCALE_NORMAL_EXT(glContext, unusedArg2, enable)
  int glContext;
  undefined4 unusedArg2;
  uint enable;
{
  if (*(byte *)(glContext + 0x280e) == enable) {
    return;
  }
  *(char *)(glContext + 0x280e) = (char)enable;
  *(uint *)(glContext + 0x50b0) = *(uint *)(glContext + 0x50b0) | 0x10;
  *(uint *)(glContext + 0x318) = *(uint *)(glContext + 0x318) | 0x80000000;
  return;
}

/* _glClear_Exec @ 0x31dcc (704 bytes) */
void _glClear_Exec(int glContext,uint mask,double forwardedF1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  int remaining;
  int loopIndex;
  bool rendererInfoByte79IsZero;
  bool noStateChangePending;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  int *srcCursor;
  int dirtyBitArrayWord;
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
  if ((mask & 0xffffb8ff) != 0) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
    goto storeGlErrorReturn;
  }
  if (*(int *)(glContext + 0x4e1c) != 0x1c00) {
    return;
  }
  matrixChangeBits = *(int *)(glContext + 0x50ac);
  if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedF1 = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto callDriverClear;
  framebufferObject = *(int *)(glContext + 0x744c);
  changeWordCursor = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixChangeBits,forwardedF1,forwardedFloatArg2,forwardedFloatArg3,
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
      dirtyBitArrayWord = *srcCursor;
      srcCursor = srcCursor + 1;
      if (dirtyBitArrayWord != 0) {
        *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
        break;
      }
      loopIndex = loopIndex + 1;
    } while (loopIndex < 9);
    changeWord3 = *(uint *)(glContext + 0x31c);
    if ((changeWord3 & 0x15555) != 0) {
      if (*(char *)(glContext + 0x2e54) != '\0') {
        ((double (*)())_gleUpdateLightRGBASums)(glContext,glContext + 0x2c20,0);
      }
      if (*(char *)(glContext + 0x3094) != '\0') {
        ((double (*)())_gleUpdateLightRGBASums)(glContext,glContext + 0x2e60,1);
      }
      goto reloadChangeWord3;
    }
  }
  rendererInfoByte79IsZero = rendererInfoByte79 == '\0';
  if (rendererInfoByte79IsZero) {
    changeWord3 = changeWord3 & 0x17000000;
  }
  else {
    changeWord3 = changeWord3 & 0x17ffffff;
  }
  if (rendererInfoByte79IsZero) {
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
callDriverClear:
                    
                    
  (**(code **)(glContext + 0x469c))(*(undefined4 *)(glContext + 0x4688),mask);
  return;
}

/* _gliDispatchNoop @ 0x3208c (8 bytes) */
int _gliDispatchNoop()
{
  return 0;
}

/* _glTranslate_Exec @ 0x32098 (448 bytes) */
void _glTranslate_Exec(int glContext,float x,float y,float z)
{
  float *currentMatrix;
  float *currentInverseMatrix;
  uint glContextWord50b0;
  uint matrixDirtyBits;
  float inverseColumn3X;
  float inverseColumn3Y;
  float inverseColumn3Z;
  float inverseColumn3W;
  
  currentMatrix = *(float **)(glContext + 0x4fec);
  matrixDirtyBits = *(uint *)(glContext + 0x50a8);
  if ((*(short *)(glContext + 0x4a10) < 0) && (*(int *)(glContext + 0x4ff4) < 0x18)) {
    currentMatrix[0xc] = currentMatrix[0xc] +
                  (currentMatrix[8] * z + (*currentMatrix * x + (currentMatrix[4] * y)));
    currentMatrix[0xd] = currentMatrix[0xd] +
                  (currentMatrix[9] * z + (currentMatrix[1] * x + (currentMatrix[5] * y)));
    currentMatrix[0xe] = currentMatrix[0xe] +
                  (currentMatrix[10] * z + (currentMatrix[2] * x + (currentMatrix[6] * y)));
    currentMatrix[0xf] = currentMatrix[0xf] +
                  (currentMatrix[0xb] * z + (currentMatrix[3] * x + (currentMatrix[7] * y)));
    glContextWord50b0 = *(uint *)(glContext + 0x50b0);
    *(uint *)(glContext + 0x50ac) = *(uint *)(glContext + 0x50ac) | matrixDirtyBits;
    if ((matrixDirtyBits & ~glContextWord50b0 & *(uint *)(glContext + 0x505c) & 0xfffffc) != 0) {
      currentInverseMatrix = *(float **)(glContext + 0x4ff0);
      matrixDirtyBits = matrixDirtyBits & 0xff000003;
      inverseColumn3X = (double)currentInverseMatrix[0xc];
      inverseColumn3Y = (double)currentInverseMatrix[0xd];
      inverseColumn3Z = (double)currentInverseMatrix[0xe];
      inverseColumn3W = (double)currentInverseMatrix[0xf];
      *currentInverseMatrix = -(x * inverseColumn3X - *currentInverseMatrix);
      currentInverseMatrix[4] = -(y * inverseColumn3X - currentInverseMatrix[4]);
      currentInverseMatrix[8] = -(z * inverseColumn3X - currentInverseMatrix[8]);
      currentInverseMatrix[1] = -(x * inverseColumn3Y - currentInverseMatrix[1]);
      currentInverseMatrix[5] = -(y * inverseColumn3Y - currentInverseMatrix[5]);
      currentInverseMatrix[0xb] = -(z * inverseColumn3W - currentInverseMatrix[0xb]);
      currentInverseMatrix[9] = -(z * inverseColumn3Y - currentInverseMatrix[9]);
      currentInverseMatrix[2] = -(x * inverseColumn3Z - currentInverseMatrix[2]);
      currentInverseMatrix[6] = -(y * inverseColumn3Z - currentInverseMatrix[6]);
      currentInverseMatrix[10] = -(z * inverseColumn3Z - currentInverseMatrix[10]);
      currentInverseMatrix[3] = -(x * inverseColumn3W - currentInverseMatrix[3]);
      currentInverseMatrix[7] = -(y * inverseColumn3W - currentInverseMatrix[7]);
      glContextWord50b0 = *(uint *)(glContext + 0x50b0);
    }
    *(uint *)(glContext + 0x50b0) = glContextWord50b0 | matrixDirtyBits;
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return;
}

/* _glPolygonMode_Exec @ 0x32258 (216 bytes) */
void _glPolygonMode_Exec(glContext, face, mode)
  int glContext;
  uint face;
  int mode;
{
  undefined4 glErrorCode;
  undefined2 modeHalfword;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
storeGlErrorReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  if (2 < mode - 0x1b00U) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
    goto storeGlErrorReturn;
  }
  modeHalfword = (undefined2)mode;
  if (face == 0x405) {
    *(undefined2 *)(glContext + 0x34d2) = modeHalfword;
    goto updatePolyModeAndVertexSubmit;
  }
  if (face < 0x406) {
    if (face == 0x404) {
storeFrontPolyMode:
      *(undefined2 *)(glContext + 0x34d0) = modeHalfword;
      goto updatePolyModeAndVertexSubmit;
    }
  }
  else if (face == 0x408) {
    *(undefined2 *)(glContext + 0x34d2) = modeHalfword;
    goto storeFrontPolyMode;
  }
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x500;
  }
updatePolyModeAndVertexSubmit:
  _gleUpdatePolyMode(glContext);
  _gleSelectVertexSubmitFunc(glContext);
  return;
}

/* _glRotatef_Exec @ 0x32330 (404 bytes) */
void _glRotatef_Exec(int glContext,double angle,double x,double y,double z)
{
  float angleScale;
  undefined4 in_LR;
  double sinValue;
  double cosValue;
  double fparam_3_00;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  fparam_3_00 = (double)*(float *)(glContext + 0x20);
  if ((y == fparam_3_00) && (z == fparam_3_00)) {
    angleScale = FLOAT_00108e84;
    if (x < fparam_3_00) {
      angleScale = FLOAT_00108eb0;
    }
    sinValue = _sin((double)(float)(angle * (double)angleScale));
    cosValue = _cos((double)(float)(angle * (double)angleScale));
    ((void (*)())_glRotateX_Exec)(glContext,(double)(float)sinValue,(double)(float)cosValue,fparam_3_00,z,incomingFpr5,
                    incomingFpr6,incomingFpr7,incomingFpr8,(double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),
                    (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
    return;
  }
  if ((x == fparam_3_00) && (z == fparam_3_00)) {
    angleScale = FLOAT_00108e84;
    if (y < fparam_3_00) {
      angleScale = FLOAT_00108eb0;
    }
    sinValue = _sin((double)(float)(angle * (double)angleScale));
    cosValue = _cos((double)(float)(angle * (double)angleScale));
    ((void (*)())_glRotateY_Exec)(glContext,(double)(float)sinValue,(double)(float)cosValue,fparam_3_00,z,incomingFpr5,
                    incomingFpr6,incomingFpr7,incomingFpr8,(double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),
                    (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
    return;
  }
  if ((x == fparam_3_00) && (y == fparam_3_00)) {
    angleScale = FLOAT_00108e84;
    if (z < fparam_3_00) {
      angleScale = FLOAT_00108eb0;
    }
    sinValue = _sin((double)(float)(angle * (double)angleScale));
    cosValue = _cos((double)(float)(angle * (double)angleScale));
    ((void (*)())_glRotateZ_Exec)(glContext,(double)(float)sinValue,(double)(float)cosValue,fparam_3_00,z,incomingFpr5,
                    incomingFpr6,incomingFpr7,incomingFpr8,(double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),
                    (*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x18)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x20)),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x28)));
    return;
  }
  ((void (*)())_glRotateXYZ_Exec)(glContext,angle,x,y,z);
  return;
}

/* _glRotateZ_Exec @ 0x324c4 (372 bytes) */
void _glRotateZ_Exec(int glContext,float sinAngle,float cosAngle,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  float savedElement4;
  float savedElement6;
  float savedElement1;
  float savedElement3;
  float *currentMatrix;
  float *currentInverseMatrix;
  uint glContextWord50b0;
  uint currentMatrixDirtyBits;
  
  currentMatrixDirtyBits = *(uint *)(glContext + 0x50a8);
  currentMatrix = *(float **)(glContext + 0x4fec);
  if ((*(short *)(glContext + 0x4a10) < 0) && (*(int *)(glContext + 0x4ff4) < 0x18)) {
    savedElement4 = currentMatrix[4];
    savedElement1 = currentMatrix[1];
    currentMatrix[4] = (savedElement4 * cosAngle - (*currentMatrix * sinAngle));
    *currentMatrix = (*currentMatrix * cosAngle + (savedElement4 * sinAngle));
    savedElement6 = currentMatrix[6];
    currentMatrix[1] = (savedElement1 * cosAngle + (currentMatrix[5] * sinAngle));
    currentMatrix[5] = (currentMatrix[5] * cosAngle - (savedElement1 * sinAngle));
    savedElement3 = currentMatrix[3];
    currentMatrix[6] = (savedElement6 * cosAngle - (currentMatrix[2] * sinAngle));
    currentMatrix[2] = (currentMatrix[2] * cosAngle + (savedElement6 * sinAngle));
    currentMatrix[3] = (savedElement3 * cosAngle + (currentMatrix[7] * sinAngle));
    currentMatrix[7] = (currentMatrix[7] * cosAngle - (savedElement3 * sinAngle));
    glContextWord50b0 = *(uint *)(glContext + 0x50b0);
    *(uint *)(glContext + 0x50ac) = *(uint *)(glContext + 0x50ac) | currentMatrixDirtyBits;
    if ((currentMatrixDirtyBits & ~glContextWord50b0 & *(uint *)(glContext + 0x505c) & 0xfffffc) != 0) {
      currentInverseMatrix = *(float **)(glContext + 0x4ff0);
      currentMatrixDirtyBits = currentMatrixDirtyBits & 0xff000003;
      savedElement4 = currentInverseMatrix[4];
      savedElement1 = currentInverseMatrix[1];
      currentInverseMatrix[4] = (savedElement4 * cosAngle - (*currentInverseMatrix * sinAngle));
      *currentInverseMatrix = (*currentInverseMatrix * cosAngle + (savedElement4 * sinAngle));
      savedElement6 = currentInverseMatrix[6];
      currentInverseMatrix[1] = (savedElement1 * cosAngle + (currentInverseMatrix[5] * sinAngle));
      currentInverseMatrix[5] = (currentInverseMatrix[5] * cosAngle - (savedElement1 * sinAngle));
      savedElement3 = currentInverseMatrix[3];
      currentInverseMatrix[6] = (savedElement6 * cosAngle - (currentInverseMatrix[2] * sinAngle));
      currentInverseMatrix[2] = (currentInverseMatrix[2] * cosAngle + (savedElement6 * sinAngle));
      currentInverseMatrix[3] = (savedElement3 * cosAngle + (currentInverseMatrix[7] * sinAngle));
      currentInverseMatrix[7] = (currentInverseMatrix[7] * cosAngle - (savedElement3 * sinAngle));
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

/* _glRotateY_Exec @ 0x32638 (372 bytes) */
void _glRotateY_Exec(int glContext,float sinValue,float cosValue,double unusedFloatArg3,double unusedFloatArg4,double unusedFloatArg5,double unusedFloatArg6,double unusedFloatArg7,double unusedFloatArg8,double unusedFloatArg9,double unusedFloatArg10,double unusedFloatArg11,double unusedFloatArg12,double unusedFloatArg13)
{
  float savedElement8;
  float savedElement10;
  float savedElement1;
  float savedElement3;
  float *currentMatrix;
  float *currentInverseMatrix;
  uint glContextWord50b0;
  uint matrixDirtyBits;
  
  matrixDirtyBits = *(uint *)(glContext + 0x50a8);
  currentMatrix = *(float **)(glContext + 0x4fec);
  if ((*(short *)(glContext + 0x4a10) < 0) && (*(int *)(glContext + 0x4ff4) < 0x18)) {
    savedElement8 = currentMatrix[8];
    savedElement1 = currentMatrix[1];
    currentMatrix[8] = (savedElement8 * cosValue + (*currentMatrix * sinValue));
    *currentMatrix = (*currentMatrix * cosValue - (savedElement8 * sinValue));
    savedElement10 = currentMatrix[10];
    currentMatrix[1] = (savedElement1 * cosValue - (currentMatrix[9] * sinValue));
    currentMatrix[9] = (currentMatrix[9] * cosValue + (savedElement1 * sinValue));
    savedElement3 = currentMatrix[3];
    currentMatrix[10] = (savedElement10 * cosValue + (currentMatrix[2] * sinValue));
    currentMatrix[2] = (currentMatrix[2] * cosValue - (savedElement10 * sinValue));
    currentMatrix[3] = (savedElement3 * cosValue - (currentMatrix[0xb] * sinValue));
    currentMatrix[0xb] = (currentMatrix[0xb] * cosValue + (savedElement3 * sinValue));
    glContextWord50b0 = *(uint *)(glContext + 0x50b0);
    *(uint *)(glContext + 0x50ac) = *(uint *)(glContext + 0x50ac) | matrixDirtyBits;
    if ((matrixDirtyBits & ~glContextWord50b0 & *(uint *)(glContext + 0x505c) & 0xfffffc) != 0) {
      currentInverseMatrix = *(float **)(glContext + 0x4ff0);
      matrixDirtyBits = matrixDirtyBits & 0xff000003;
      savedElement8 = currentInverseMatrix[8];
      savedElement1 = currentInverseMatrix[1];
      currentInverseMatrix[8] = (savedElement8 * cosValue + (*currentInverseMatrix * sinValue));
      *currentInverseMatrix = (*currentInverseMatrix * cosValue - (savedElement8 * sinValue));
      savedElement10 = currentInverseMatrix[10];
      currentInverseMatrix[1] = (savedElement1 * cosValue - (currentInverseMatrix[9] * sinValue));
      currentInverseMatrix[9] = (currentInverseMatrix[9] * cosValue + (savedElement1 * sinValue));
      savedElement3 = currentInverseMatrix[3];
      currentInverseMatrix[10] = (savedElement10 * cosValue + (currentInverseMatrix[2] * sinValue))
      ;
      currentInverseMatrix[2] = (currentInverseMatrix[2] * cosValue - (savedElement10 * sinValue));
      currentInverseMatrix[3] = (savedElement3 * cosValue - (currentInverseMatrix[0xb] * sinValue));
      currentInverseMatrix[0xb] = (currentInverseMatrix[0xb] * cosValue + (savedElement3 * sinValue));
      glContextWord50b0 = *(uint *)(glContext + 0x50b0);
    }
    *(uint *)(glContext + 0x50b0) = glContextWord50b0 | matrixDirtyBits;
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _glScale_Exec @ 0x327b0 (684 bytes) */
void _glScale_Exec(int glContext,float x,float y,float z)
{
  float reciprocalLimit;
  float reciprocalScale;
  float scaleMagnitude;
  float *currentMatrix;
  float *currentInverseMatrix;
  uint glContextWord50b0;
  uint matrixDirtyBits;
  float zeroForCompare;
  float zeroValue;
  float oneValue;
  float minScaleMagnitude;
  
  currentMatrix = *(float **)(glContext + 0x4fec);
  matrixDirtyBits = *(uint *)(glContext + 0x50a8);
  if ((-1 < *(short *)(glContext + 0x4a10)) || (0x17 < *(int *)(glContext + 0x4ff4))) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    *(undefined4 *)(glContext + 0x7574) = 0x502;
    return;
  }
  *currentMatrix = (*currentMatrix * x);
  currentMatrix[4] = (currentMatrix[4] * y);
  currentMatrix[8] = (currentMatrix[8] * z);
  currentMatrix[1] = (currentMatrix[1] * x);
  currentMatrix[0xb] = (currentMatrix[0xb] * z);
  currentMatrix[5] = (currentMatrix[5] * y);
  currentMatrix[9] = (currentMatrix[9] * z);
  currentMatrix[2] = (currentMatrix[2] * x);
  currentMatrix[6] = (currentMatrix[6] * y);
  currentMatrix[10] = (currentMatrix[10] * z);
  currentMatrix[3] = (currentMatrix[3] * x);
  currentMatrix[7] = (currentMatrix[7] * y);
  *(uint *)(glContext + 0x50ac) = *(uint *)(glContext + 0x50ac) | matrixDirtyBits;
  reciprocalLimit = FLOAT_00108eb4;
  if (*(char *)(glContext + 0x280e) == '\0') {
    glContextWord50b0 = *(uint *)(glContext + 0x50b0);
    if ((matrixDirtyBits & ~glContextWord50b0 & *(uint *)(glContext + 0x505c) & 0xfffffc) == 0) goto storeMatrixDirtyBits;
    zeroValue = (double)FLOAT_00108e50;
    minScaleMagnitude = (double)FLOAT_00108e80;
    oneValue = (double)FLOAT_00108e54;
    currentInverseMatrix = *(float **)(glContext + 0x4ff0);
    scaleMagnitude = x;
    if (!((double)zeroValue <= x)) {
      scaleMagnitude = -x;
    }
    if ((double)minScaleMagnitude <= (double)scaleMagnitude) {
      reciprocalScale = (oneValue / x);
    }
    else {
      reciprocalScale = FLOAT_00108eb4;
      if (!((double)zeroValue <= x)) {
        reciprocalScale = -FLOAT_00108eb4;
      }
    }
    zeroForCompare = (double)FLOAT_00108e50;
    *currentInverseMatrix = *currentInverseMatrix * reciprocalScale;
    currentInverseMatrix[2] = currentInverseMatrix[2] * reciprocalScale;
    currentInverseMatrix[3] = currentInverseMatrix[3] * reciprocalScale;
    currentInverseMatrix[1] = currentInverseMatrix[1] * reciprocalScale;
    scaleMagnitude = y;
    if (!((double)zeroForCompare <= y)) {
      scaleMagnitude = -y;
    }
    if ((double)minScaleMagnitude <= (double)scaleMagnitude) {
      reciprocalScale = (oneValue / y);
    }
    else {
      reciprocalScale = reciprocalLimit;
      if (!((double)zeroValue <= y)) {
        reciprocalScale = -reciprocalLimit;
      }
    }
    zeroForCompare = (double)FLOAT_00108e50;
    currentInverseMatrix[4] = currentInverseMatrix[4] * reciprocalScale;
    currentInverseMatrix[6] = currentInverseMatrix[6] * reciprocalScale;
    currentInverseMatrix[7] = currentInverseMatrix[7] * reciprocalScale;
    currentInverseMatrix[5] = currentInverseMatrix[5] * reciprocalScale;
    scaleMagnitude = z;
    if (!((double)zeroForCompare <= z)) {
      scaleMagnitude = -z;
    }
    if ((double)minScaleMagnitude <= (double)scaleMagnitude) {
      reciprocalLimit = (oneValue / z);
    }
    else if (!((double)zeroValue <= z)) {
      reciprocalLimit = -reciprocalLimit;
    }
    matrixDirtyBits = matrixDirtyBits & 0xff000003;
    currentInverseMatrix[8] = currentInverseMatrix[8] * reciprocalLimit;
    currentInverseMatrix[9] = currentInverseMatrix[9] * reciprocalLimit;
    currentInverseMatrix[10] = currentInverseMatrix[10] * reciprocalLimit;
    currentInverseMatrix[0xb] = currentInverseMatrix[0xb] * reciprocalLimit;
  }
  glContextWord50b0 = *(uint *)(glContext + 0x50b0);
storeMatrixDirtyBits:
  *(uint *)(glContext + 0x50b0) = glContextWord50b0 | matrixDirtyBits;
  return;
}

/* _glMaterialfv_Exec @ 0x32a5c (1184 bytes) */
void _glMaterialfv_Exec(int glContext,uint face,undefined *pname,float *params,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  float colorIndexSpecular;
  float colorIndexAmbient;
  float colorIndexDiffuse;
  int remaining;
  undefined4 glErrorCode;
  uint firstFaceSlot;
  int materialSlot;
  uint lastFaceSlot;
  double shininess;
  /* the stock frame of this function as ONE object (#323): layout = the stock frame slots at their stock offsets (struct offset = stock distance below the caller r1 + 64), size and alignment as the link step's ghidra_frame array; slots are accessed as (*(T *)((char *)&fr + K)) exactly as rewrites.mirror_frame writes them */
  struct {
    float colorRedSlot;   /* -0x40 */
    float colorGreenSlot;   /* -0x3c */
    float colorBlueSlot;   /* -0x38 */
    float colorAlphaSlot;   /* -0x34 */
    undefined4 intToDoubleHighSlot;   /* -0x30 */
    uint maxShininessBiasedSlot;   /* -0x2c */
    undefined1 tail_pad [64];
  } fr __attribute__((aligned(8)));
  
  if (((*(char *)(glContext + 0x7580) != '\0') && (-1 < *(short *)(glContext + 0x4a10))) &&
     (*(char *)(glContext + 0x4664) == '\0')) {
    ((undefined4 (*)())_gleForceToSoftwareTCL)(glContext,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  }
  if (pname == (undefined *)0x1600) {
    (*((float *)((char *)&fr + 12))) = params[3];
    (*((float *)((char *)&fr + 0))) = *params;
    (*((float *)((char *)&fr + 4))) = params[1];
    (*((float *)((char *)&fr + 8))) = params[2];
    if (face == 0x405) {
      _gleLightMaterialRGBAChange_B_E(glContext,((float *)((char *)&fr + 0)));
      goto reapplyColorMaterialChange;
    }
    if (face < 0x406) {
      if (face == 0x404) {
        _gleLightMaterialRGBAChange_F_E(glContext,((float *)((char *)&fr + 0)));
        goto reapplyColorMaterialChange;
      }
    }
    else if (face == 0x408) {
      _gleLightMaterialRGBAChange_FB_E(glContext,((float *)((char *)&fr + 0)));
      goto reapplyColorMaterialChange;
    }
  }
  else if (pname < (undefined *)0x1601) {
    if (pname == ((unsigned char *)0x00001201)) {
      (*((float *)((char *)&fr + 12))) = params[3];
      (*((float *)((char *)&fr + 0))) = *params;
      (*((float *)((char *)&fr + 4))) = params[1];
      (*((float *)((char *)&fr + 8))) = params[2];
      if (face == 0x405) {
        _gleLightMaterialRGBAChange_B_D(glContext,((float *)((char *)&fr + 0)));
        goto reapplyColorMaterialChange;
      }
      if (face < 0x406) {
        if (face == 0x404) {
          _gleLightMaterialRGBAChange_F_D(glContext,((float *)((char *)&fr + 0)));
          goto reapplyColorMaterialChange;
        }
      }
      else if (face == 0x408) {
        _gleLightMaterialRGBAChange_FB_D(glContext,((float *)((char *)&fr + 0)));
        goto reapplyColorMaterialChange;
      }
    }
    else if (((unsigned char *)0x00001201) < pname) {
      if (pname == ((unsigned char *)0x00001202)) {
        (*((float *)((char *)&fr + 12))) = params[3];
        (*((float *)((char *)&fr + 0))) = *params;
        (*((float *)((char *)&fr + 4))) = params[1];
        (*((float *)((char *)&fr + 8))) = params[2];
        if (face == 0x405) {
          _gleLightMaterialRGBAChange_B_S(glContext,((float *)((char *)&fr + 0)));
          goto reapplyColorMaterialChange;
        }
        if (face < 0x406) {
          if (face == 0x404) {
            _gleLightMaterialRGBAChange_F_S(glContext,((float *)((char *)&fr + 0)));
            goto reapplyColorMaterialChange;
          }
        }
        else if (face == 0x408) {
          _gleLightMaterialRGBAChange_FB_S(glContext,((float *)((char *)&fr + 0)));
          goto reapplyColorMaterialChange;
        }
      }
    }
    else if (pname == ((unsigned char *)0x00001200)) {
      (*((float *)((char *)&fr + 12))) = params[3];
      (*((float *)((char *)&fr + 0))) = *params;
      (*((float *)((char *)&fr + 4))) = params[1];
      (*((float *)((char *)&fr + 8))) = params[2];
      if (face == 0x405) {
        _gleLightMaterialRGBAChange_B_A(glContext,((float *)((char *)&fr + 0)));
        goto reapplyColorMaterialChange;
      }
      if (face < 0x406) {
        if (face == 0x404) {
          _gleLightMaterialRGBAChange_F_A(glContext,((float *)((char *)&fr + 0)));
          goto reapplyColorMaterialChange;
        }
      }
      else if (face == 0x408) {
        _gleLightMaterialRGBAChange_FB_A(glContext,((float *)((char *)&fr + 0)));
        goto reapplyColorMaterialChange;
      }
    }
  }
  else if (pname == (undefined *)0x1602) {
    (*((float *)((char *)&fr + 12))) = params[3];
    (*((float *)((char *)&fr + 0))) = *params;
    (*((float *)((char *)&fr + 4))) = params[1];
    (*((float *)((char *)&fr + 8))) = params[2];
    if (face == 0x405) {
      _gleLightMaterialRGBAChange_B_AD(glContext,((float *)((char *)&fr + 0)));
      goto reapplyColorMaterialChange;
    }
    if (face < 0x406) {
      if (face == 0x404) {
        _gleLightMaterialRGBAChange_F_AD(glContext,((float *)((char *)&fr + 0)));
        goto reapplyColorMaterialChange;
      }
    }
    else if (face == 0x408) {
      _gleLightMaterialRGBAChange_FB_AD(glContext,((float *)((char *)&fr + 0)));
      goto reapplyColorMaterialChange;
    }
  }
  else {
    if (pname < (undefined *)0x1602) {
      shininess = (double)*params;
      if (!(shininess < (double)FLOAT_00108e50)) {
        (*((unsigned int *)((char *)&fr + 16))) = 0x43300000;
        (*((unsigned int *)((char *)&fr + 20))) = *(uint *)(*(int *)(glContext + 0x468c) + 0xa0) ^ 0x80000000;
        if (!((double)(float)((double)CONCAT44(0x43300000,(*((unsigned int *)((char *)&fr + 20)))) - DOUBLE_00108d58) <
             shininess)) {
          if (face == 0x405) {
            ((void (*)())_gleLightMaterialShineChange_B)(glContext,shininess);
            goto reapplyColorMaterialChange;
          }
          if (face < 0x406) {
            if (face == 0x404) {
              ((void (*)())_gleLightMaterialShineChange_F)(glContext,shininess);
              goto reapplyColorMaterialChange;
            }
          }
          else if (face == 0x408) {
            ((void (*)())_gleLightMaterialShineChange_FB)(glContext,shininess);
            goto reapplyColorMaterialChange;
          }
          goto raiseInvalidEnumIfUnset;
        }
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorReturn;
    }
    if (pname == (undefined *)0x1603) {
      colorIndexSpecular = params[2] * FLOAT_00108e5c;
      colorIndexAmbient = *params * FLOAT_00108e5c;
      colorIndexDiffuse = params[1] * FLOAT_00108e5c;
      if (face == 0x405) {
        lastFaceSlot = 1;
        firstFaceSlot = 1;
storeColorIndexForFaceRange:
        if (firstFaceSlot <= lastFaceSlot) {
          remaining = (lastFaceSlot + 1) - firstFaceSlot;
          materialSlot = firstFaceSlot * 0x10 + glContext;
          do {
            *(float *)(materialSlot + 0x2f0) = colorIndexAmbient;
            *(float *)(materialSlot + 0x2f4) = colorIndexDiffuse;
            *(float *)(materialSlot + 0x2f8) = colorIndexSpecular;
            materialSlot = materialSlot + 0x10;
            remaining = remaining + -1;
          } while (remaining != 0);
        }
reapplyColorMaterialChange:
        if (((*(char *)(glContext + 0x4df8) != '\0') && (pname != (undefined *)0x1601)) &&
           (pname != (undefined *)0x1603)) {
          (**(code **)(glContext + 0x4de0))(glContext,glContext + 0x2a0);
        }
        return;
      }
      if (face < 0x406) {
        if (face == 0x404) {
          lastFaceSlot = 0;
          firstFaceSlot = 0;
          goto storeColorIndexForFaceRange;
        }
      }
      else if (face == 0x408) {
        firstFaceSlot = 0;
        lastFaceSlot = 1;
        goto storeColorIndexForFaceRange;
      }
    }
  }
raiseInvalidEnumIfUnset:
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x500;
storeGlErrorReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

