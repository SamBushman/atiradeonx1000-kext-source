#include "decls.h"

/* _glCopyTexSubImage1D_Exec @ 0x97d38 (1428 bytes) */
void _glCopyTexSubImage1D_Exec(int glContext,undefined4 target,uint level,undefined4 xoffset,undefined4 x,undefined4 y,int width,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Zero;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 forwardedXoffset;
  undefined4 glErrorCode;
  int *srcCursor;
  int pluginHandled;
  int dirtyWordThenLevelRecordCursor;
  int framebufferObject;
  undefined4 forwardedX;
  undefined4 forwardedY;
  int textureObject;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint levelCopyThenNextLevel;
  uint dispatchFlags;
  uint dirtyWord3ThenMasked;
  byte levelFlags;
  int textureLevel;
  int *dirtyFlagWords;
  double updateMatrixCalleeF1;
  
  if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
    matrixFuncDirty = *(int *)(glContext + 0x50ac);
    levelCopyThenNextLevel = level;
    forwardedXoffset = xoffset;
    forwardedX = x;
    forwardedY = y;
    if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
      _gleUpdateMatrixFunc(glContext);
      forwardedFloatArg1ThenCalleeResult = updateMatrixCalleeF1;
    }
    if (*(char *)(glContext + 0x4691) != '\0') {
      framebufferObject = *(int *)(glContext + 0x744c);
      dirtyFlagWords = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,levelCopyThenNextLevel,forwardedXoffset,forwardedX,forwardedY,matrixFuncDirty,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
                   forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
      }
      else {
        loopIndex = 0;
        srcCursor = (int *)(glContext + 0x324);
        do {
          dirtyWordThenLevelRecordCursor = *srcCursor;
          srcCursor = srcCursor + 1;
          if (dirtyWordThenLevelRecordCursor != 0) {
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
          goto loadChangeWord3NoPending;
        }
      }
      rendererInfoByte79Zero = rendererInfoByte79 == '\0';
      if (rendererInfoByte79Zero) {
        dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
      }
      else {
        dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
      }
      if (rendererInfoByte79Zero) {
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
            if (*(char *)(glContext + 0x759d) == '\0') {
              if (*(int *)(glContext + 0x7574) != 0) {
                return;
              }
              glErrorCode = 0x506;
              goto storeGlErrorAndReturn;
            }
          }
        }
        else {
          _gleSwitchToNonRevertRenderer(glContext);
        }
        remaining = 0x13;
        do {
          *dirtyFlagWords = 0;
          dirtyFlagWords = dirtyFlagWords + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
      }
    }
  }
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (width == 0) {
      return;
    }
    textureObject = _gleCheckCopyTexSubImage1DArgs(glContext,target,level,xoffset,width);
    if (textureObject == 0) {
      return;
    }
    dirtyWordThenLevelRecordCursor = textureObject + level * 0x18;
    textureLevel = dirtyWordThenLevelRecordCursor + 0xc4;
    if ((((int)level < (int)(uint)*(byte *)(textureObject + 0x8d)) ||
        ((int)(uint)*(byte *)(textureObject + 0x8f) < (int)level)) ||
       (((*(ushort *)(textureObject + 0x94) >> (level & 0x3f) & 1) == 0 ||
        (pluginHandled = (**(code **)(glContext + 0x470c))
                           (*(undefined4 *)(glContext + 0x4688),
                            *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),0,level
                            ,xoffset,0,0,x,y,width,1), pluginHandled == 0)))) {
      levelFlags = *(byte *)(dirtyWordThenLevelRecordCursor + 0xcf);
      if ((levelFlags & 0x10) == 0) {
        if ((levelFlags & 0x40) == 0) {
          if (*(int *)(dirtyWordThenLevelRecordCursor + 0xd8) == 0) {
            _gleAllocateTextureLevel(glContext,textureObject,textureLevel);
            levelFlags = *(byte *)(dirtyWordThenLevelRecordCursor + 0xcf);
          }
          *(byte *)(dirtyWordThenLevelRecordCursor + 0xcf) = levelFlags | 0x10;
        }
        else {
          _gleUploadPluginTextureLevel
                    (glContext,textureObject,textureLevel,0,level,(uint)*(byte *)(glContext + 0x85a8));
        }
      }
      _gleModifyPluginTextureLevel(glContext,textureObject,textureLevel,0,level,xoffset,0,0,width,1,1);
      _gleTextureSubImageCopy(glContext,textureLevel,xoffset,0,0,x,y,width,1);
      if ((((*(uint *)(textureObject + 0x6c) & 0x8000) != 0) && ((int)*(short *)(textureObject + 0x60) == level))
         && (textureObject = _gleGenMipmapsToLevel(glContext,textureObject,0,level,0xf,1), textureObject != 0)) {
        return;
      }
      *(uint *)(glContext + 0x314) =
           *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
      return;
    }
    *(undefined4 *)(textureObject + 0x20) =
         *(undefined4 *)
          ((uint)*(byte *)(glContext + 0x85a8) * 4 + *(int *)(glContext + 0x5148) + 0x8054);
    if (*(int *)(dirtyWordThenLevelRecordCursor + 0xd8) != 0) {
      levelFlags = *(byte *)(dirtyWordThenLevelRecordCursor + 0xcf);
      if (((levelFlags & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
        _gleFreeTextureLevel(glContext,textureObject,textureLevel);
        levelFlags = *(byte *)(dirtyWordThenLevelRecordCursor + 0xcf);
      }
      *(byte *)(dirtyWordThenLevelRecordCursor + 0xcf) = levelFlags & 0xef;
      *(ushort *)(textureObject + 0xa0) =
           *(ushort *)(textureObject + 0xa0) &
           ((ushort)(-2 << (level & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (level & 0x1f)));
    }
    *(byte *)(dirtyWordThenLevelRecordCursor + 0xcf) = *(byte *)(dirtyWordThenLevelRecordCursor + 0xcf) | 0x40;
    if ((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) {
      return;
    }
    if ((int)*(short *)(textureObject + 0x60) != level) {
      return;
    }
    levelCopyThenNextLevel = level + 1;
    if ((int)(uint)*(byte *)(textureObject + 0x83) < (int)levelCopyThenNextLevel) {
      return;
    }
    dirtyWordThenLevelRecordCursor = levelCopyThenNextLevel * 0x18 + textureObject + 0xc4;
    do {
      if (*(int *)(dirtyWordThenLevelRecordCursor + 0x14) != 0) {
        if (((*(byte *)(dirtyWordThenLevelRecordCursor + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
          _gleFreeTextureLevel(glContext,textureObject,dirtyWordThenLevelRecordCursor);
        }
        *(byte *)(dirtyWordThenLevelRecordCursor + 0xb) = *(byte *)(dirtyWordThenLevelRecordCursor + 0xb) & 0xef;
        *(ushort *)(textureObject + 0xa0) = *(ushort *)(textureObject + 0xa0) & ~(ushort)(1 << (levelCopyThenNextLevel & 0x3f));
      }
      levelCopyThenNextLevel = levelCopyThenNextLevel + 1;
      *(byte *)(dirtyWordThenLevelRecordCursor + 0xb) = *(byte *)(dirtyWordThenLevelRecordCursor + 0xb) | 0x40;
      dirtyWordThenLevelRecordCursor = dirtyWordThenLevelRecordCursor + 0x18;
    } while ((int)levelCopyThenNextLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glCopyTexSubImage1D_CompExec @ 0x982cc (96 bytes) */
void _glCopyTexSubImage1D_CompExec(glContext, target, level, xoffset, x, y, width)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 x;
  undefined4 y;
  undefined4 width;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  _glCopyTexSubImage1D_Comp(glContext,target,level,xoffset,x,y,width);
  ((void (*)())_glCopyTexSubImage1D_Exec)(glContext,target,level,xoffset,x,y,width,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,
             incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glCopyTexSubImage1D_NoopExec @ 0x9832c (680 bytes) */
void _glCopyTexSubImage1D_NoopExec(int glContext,undefined4 forwardedArg2,undefined4 level,undefined4 xoffset,undefined4 x,undefined4 y,undefined4 width,double forwardedFloatArg1ThenF1AfterCall,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  char rendererInfoByte79;
  int dirtyBitArrayWord;
  int *dirtyBitArrayCursor;
  int framebufferObject;
  int remaining;
  int loopIndex;
  undefined4 levelCopy;
  undefined4 xoffsetCopy;
  undefined4 xCopy;
  undefined4 yCopy;
  undefined4 widthCopy;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  
  levelCopy = level;
  xoffsetCopy = xoffset;
  xCopy = x;
  yCopy = y;
  widthCopy = width;
  if (*(int *)(glContext + 0x50ac) != 0 ||
      (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenF1AfterCall = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    dirtyFlagWords = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,levelCopy,xoffsetCopy,xCopy,yCopy,widthCopy,forwardedFloatArg1ThenF1AfterCall,forwardedFloatArg2,forwardedFloatArg3,
                 forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      forwardedFloatArg1ThenF1AfterCall = forwardedFloatArg1ThenF1AfterCall;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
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
          forwardedFloatArg1ThenF1AfterCall = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          forwardedFloatArg1ThenF1AfterCall = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto loadChangeWord3NoPending;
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
           (forwardedFloatArg1ThenF1AfterCall = f1AfterCall2, (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0')))
        {
          if ((dispatchFlags & 4) == 0) {
            dispatchFlags = dispatchFlags & 0xfffffffe;
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
          }
          forwardedFloatArg1ThenF1AfterCall = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
          if (*(char *)(glContext + 0x759d) == '\0') goto errorInvalidOperationIfNone;
        }
      }
      else {
        forwardedFloatArg1ThenF1AfterCall = (double)_gleSwitchToNonRevertRenderer(glContext);
      }
      remaining = 0x13;
      do {
        *dirtyFlagWords = 0;
        dirtyFlagWords = dirtyFlagWords + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
    }
  }
  if (*(char *)(glContext + 0x759d) != '\0') {
    ((void (*)())_glCopyTexSubImage1D_Exec)(glContext,forwardedArg2,level,xoffset,x,y,width,forwardedFloatArg1ThenF1AfterCall,forwardedFloatArg2,forwardedFloatArg3,
               forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
    return;
  }
errorInvalidOperationIfNone:
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x506;
  }
  return;
}

/* _glCopyTexSubImage2D_ListExec @ 0x985d4 (76 bytes) */
undefined4 _glCopyTexSubImage2D_ListExec(undefined4 glContext,undefined4 *listRecord,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glCopyTexSubImage2D_Exec)(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6],
             listRecord[7],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0x20;
}

/* _glCopyTexSubImage2D_Comp @ 0x98620 (132 bytes) */
int _glCopyTexSubImage2D_Comp(glContext, target, level, xoffset, yoffset, x, y, width, height)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 yoffset;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glCopyTexSubImage2D_ListExec_001103c8,0x20);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[7] = height;
    listRecord[1] = level;
    listRecord[2] = xoffset;
    listRecord[3] = yoffset;
    listRecord[4] = x;
    listRecord[5] = y;
    listRecord[6] = width;
  }
  return listRecord;
}

/* _glCopyTexSubImage2D_Exec @ 0x986a4 (1508 bytes) */
void _glCopyTexSubImage2D_Exec(int glContext,int target,uint level,undefined4 xoffset,undefined4 yoffset,undefined4 x,undefined4 y,int width,int height,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79IsZero;
  bool stateClean;
  char rendererInfoByte79;
  int faceMaskOffset;
  undefined4 forwardedArg4;
  undefined4 glErrorCode;
  int *srcCursor;
  int pluginResult;
  int dirtyBitArrayWord;
  int levelImageCursor;
  int levelRecord;
  int framebufferObject;
  undefined4 forwardedArg5;
  undefined4 forwardedArg6;
  int textureObject;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint forwardedArg3;
  uint faceIndex;
  uint dispatchFlags;
  uint dirtyWord3ThenMasked;
  byte levelFlags;
  uint nextLevel;
  int *dirtyFlagWords;
  int textureLevel;
  double f1AfterCall;
  
  if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
    matrixFuncDirty = *(int *)(glContext + 0x50ac);
    forwardedArg3 = level;
    forwardedArg4 = xoffset;
    forwardedArg5 = yoffset;
    forwardedArg6 = x;
    if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
      _gleUpdateMatrixFunc(glContext);
      forwardedFloatArg1 = f1AfterCall;
    }
    if (*(char *)(glContext + 0x4691) != '\0') {
      framebufferObject = *(int *)(glContext + 0x744c);
      dirtyFlagWords = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedArg3,forwardedArg4,forwardedArg5,forwardedArg6,matrixFuncDirty,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,
                   forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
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
        dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
        if ((dirtyWord3ThenMasked & 0x15555) != 0) {
          if (*(char *)(glContext + 0x2e54) != '\0') {
            _gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
          }
          if (*(char *)(glContext + 0x3094) != '\0') {
            _gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
          }
          goto loadChangeWord3NoPending;
        }
      }
      rendererInfoByte79IsZero = rendererInfoByte79 == '\0';
      if (rendererInfoByte79IsZero) {
        dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
      }
      else {
        dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
      }
      if (rendererInfoByte79IsZero) {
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
            if (*(char *)(glContext + 0x759d) == '\0') {
              if (*(int *)(glContext + 0x7574) != 0) {
                return;
              }
              glErrorCode = 0x506;
              goto storeGlErrorAndReturn;
            }
          }
        }
        else {
          _gleSwitchToNonRevertRenderer(glContext);
        }
        remaining = 0x13;
        do {
          *dirtyFlagWords = 0;
          dirtyFlagWords = dirtyFlagWords + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
      }
    }
  }
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (width == 0) {
      return;
    }
    if (height == 0) {
      return;
    }
    textureObject = _gleCheckCopyTexSubImage2DArgs(glContext,target,level,xoffset,yoffset,width,height)
    ;
    if (textureObject == 0) {
      return;
    }
    faceIndex = target - 0x8515;
    if (5 < faceIndex) {
      faceIndex = 0;
    }
    levelRecord = textureObject + faceIndex * 0x168 + level * 0x18;
    textureLevel = levelRecord + 0xc4;
    if ((((int)(uint)*(byte *)(textureObject + 0x8d) <= (int)level) &&
        ((int)level <= (int)(uint)*(byte *)(textureObject + 0x8f))) &&
       ((faceMaskOffset = faceIndex * 2, (*(ushort *)(faceMaskOffset + textureObject + 0x94) >> (level & 0x3f) & 1) != 0 &&
        (pluginResult = (**(code **)(glContext + 0x470c))
                           (*(undefined4 *)(glContext + 0x4688),
                            *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),faceIndex,
                            level,xoffset,yoffset,0,x,y,width,height), pluginResult != 0)))) {
      *(undefined4 *)(textureObject + 0x20) =
           *(undefined4 *)
            ((uint)*(byte *)(glContext + 0x85a8) * 4 + *(int *)(glContext + 0x5148) + 0x8054);
      if (*(int *)(levelRecord + 0xd8) != 0) {
        levelFlags = *(byte *)(levelRecord + 0xcf);
        if (((levelFlags & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
          _gleFreeTextureLevel(glContext,textureObject,textureLevel);
          levelFlags = *(byte *)(levelRecord + 0xcf);
        }
        *(byte *)(levelRecord + 0xcf) = levelFlags & 0xef;
        *(ushort *)(faceMaskOffset + textureObject + 0xa0) =
             *(ushort *)(faceMaskOffset + textureObject + 0xa0) &
             ((ushort)(-2 << (level & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (level & 0x1f)));
      }
      *(byte *)(levelRecord + 0xcf) = *(byte *)(levelRecord + 0xcf) | 0x40;
      if ((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) {
        return;
      }
      if ((int)*(short *)(textureObject + 0x60) != level) {
        return;
      }
      nextLevel = level + 1;
      if ((int)(uint)*(byte *)(textureObject + 0x83) < (int)nextLevel) {
        return;
      }
      levelImageCursor = nextLevel * 0x18 + faceIndex * 0x168 + textureObject + 0xc4;
      do {
        if (*(int *)(levelImageCursor + 0x14) != 0) {
          if (((*(byte *)(levelImageCursor + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
            _gleFreeTextureLevel(glContext,textureObject,levelImageCursor);
          }
          *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) & 0xef;
          *(ushort *)(faceMaskOffset + textureObject + 0xa0) =
               *(ushort *)(faceMaskOffset + textureObject + 0xa0) & ~(ushort)(1 << (nextLevel & 0x3f));
        }
        nextLevel = nextLevel + 1;
        *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) | 0x40;
        levelImageCursor = levelImageCursor + 0x18;
      } while ((int)nextLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
      return;
    }
    levelFlags = *(byte *)(levelRecord + 0xcf);
    if ((levelFlags & 0x10) == 0) {
      if ((levelFlags & 0x40) == 0) {
        if (*(int *)(levelRecord + 0xd8) == 0) {
          _gleAllocateTextureLevel(glContext,textureObject,textureLevel);
          levelFlags = *(byte *)(levelRecord + 0xcf);
        }
        *(byte *)(levelRecord + 0xcf) = levelFlags | 0x10;
      }
      else {
        _gleUploadPluginTextureLevel
                  (glContext,textureObject,textureLevel,faceIndex,level,(uint)*(byte *)(glContext + 0x85a8));
      }
    }
    _gleModifyPluginTextureLevel
              (glContext,textureObject,textureLevel,faceIndex,level,xoffset,yoffset,0,width,height,1);
    _gleTextureSubImageCopy(glContext,textureLevel,xoffset,yoffset,0,x,y,width,height);
    if ((((*(uint *)(textureObject + 0x6c) & 0x8000) != 0) && ((int)*(short *)(textureObject + 0x60) == level))
       && (textureObject = _gleGenMipmapsToLevel(glContext,textureObject,faceIndex,level,0xf,1), textureObject != 0)) {
      return;
    }
    *(uint *)(glContext + 0x314) =
         *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glCopyTexSubImage2D_CompExec @ 0x98c88 (116 bytes) */
void _glCopyTexSubImage2D_CompExec(glContext, target, level, xoffset, yoffset, x, y, width, height)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 yoffset;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glCopyTexSubImage2D_Comp)(glContext,target,level,xoffset,yoffset,x,y,width,height)
  ;
  ((void (*)())_glCopyTexSubImage2D_Exec)(glContext,target,level,xoffset,yoffset,x,y,width,height,forwardedFloatArg1,incomingFpr2,
             incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glCopyTexSubImage2D_NoopExec @ 0x98cfc (696 bytes) */
void _glCopyTexSubImage2D_NoopExec(int glContext,undefined4 forwardedArg2,undefined4 level,undefined4 xoffset,undefined4 yoffset,undefined4 x,undefined4 y,undefined4 forwardedArg8,undefined4 forwardedArg9,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  char rendererInfoByte79;
  int dirtyBitArrayWord;
  int *srcCursor;
  int framebufferObject;
  int remaining;
  int loopIndex;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  undefined4 incomingR9;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double updateMatrixCalleeF1;
  double f1AfterCallUnreferenced;
  double dispatchCallbackF1;
  
  incomingR5 = level;
  incomingR6 = xoffset;
  incomingR7 = yoffset;
  incomingR8 = x;
  incomingR9 = y;
  if (*(int *)(glContext + 0x50ac) != 0 ||
      (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenCalleeResult = updateMatrixCalleeF1;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    dirtyFlagWords = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,incomingR9,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
                 forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      forwardedFloatArg1ThenCalleeResult = forwardedFloatArg1ThenCalleeResult;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
      dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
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
      dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
      if ((dirtyWord3ThenMasked & 0x15555) != 0) {
        if (*(char *)(glContext + 0x2e54) != '\0') {
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto loadChangeWord3NoPending;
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
           (forwardedFloatArg1ThenCalleeResult = dispatchCallbackF1, (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0')))
        {
          if ((dispatchFlags & 4) == 0) {
            dispatchFlags = dispatchFlags & 0xfffffffe;
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
          }
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
          if (*(char *)(glContext + 0x759d) == '\0') goto errorInvalidOperationIfNone;
        }
      }
      else {
        forwardedFloatArg1ThenCalleeResult = (double)_gleSwitchToNonRevertRenderer(glContext);
      }
      remaining = 0x13;
      do {
        *dirtyFlagWords = 0;
        dirtyFlagWords = dirtyFlagWords + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
    }
  }
  if (*(char *)(glContext + 0x759d) != '\0') {
    ((void (*)())_glCopyTexSubImage2D_Exec)(glContext,forwardedArg2,level,xoffset,yoffset,x,y,forwardedArg8,forwardedArg9,forwardedFloatArg1ThenCalleeResult,
               forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
    return;
  }
errorInvalidOperationIfNone:
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x506;
  }
  return;
}

/* _glCopyTexSubImage3D_ListExec @ 0x98fb4 (84 bytes) */
undefined4 _glCopyTexSubImage3D_ListExec(undefined4 glContext,undefined4 *listRecord,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glCopyTexSubImage3D_Exec)(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6],
             listRecord[7],listRecord[8],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
             forwardedFloatArg8);
  return 0x24;
}

/* _glCopyTexSubImage3D_Comp @ 0x99008 (132 bytes) */
int _glCopyTexSubImage3D_Comp(glContext, target, level, xoffset, yoffset, zoffset, x, y, width, height)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 yoffset;
  undefined4 zoffset;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glCopyTexSubImage3D_ListExec_001103c4,0x24);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[8] = height;
    listRecord[1] = level;
    listRecord[2] = xoffset;
    listRecord[3] = zoffset;
    listRecord[5] = x;
    listRecord[6] = y;
    listRecord[7] = width;
  }
  return listRecord;
}

/* _glCopyTexSubImage3D_Exec @ 0x9908c (1464 bytes) */
void _glCopyTexSubImage3D_Exec(int glContext,undefined4 target,uint level,undefined4 xoffset,undefined4 yoffset,undefined4 zoffset,undefined4 x,undefined4 y,int width,int height,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79IsZero;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 forwardedArg4;
  undefined4 glErrorCode;
  int *srcCursor;
  int pluginResult;
  int dirtyWord;
  int levelImageCursor;
  int levelRecord;
  int framebufferObject;
  undefined4 forwardedArg5;
  undefined4 forwardedArg6;
  int textureObject;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint forwardedArg3;
  uint nextLevel;
  uint dispatchFlags;
  uint dirtyWord3ThenMasked;
  byte levelFlags;
  int *dirtyFlagWords;
  int textureLevel;
  double updateMatrixCalleeF1;
  
  if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
    matrixFuncDirty = *(int *)(glContext + 0x50ac);
    forwardedArg3 = level;
    forwardedArg4 = xoffset;
    forwardedArg5 = yoffset;
    forwardedArg6 = zoffset;
    if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
      _gleUpdateMatrixFunc(glContext);
      forwardedFloatArg1ThenCalleeResult = updateMatrixCalleeF1;
    }
    if (*(char *)(glContext + 0x4691) != '\0') {
      framebufferObject = *(int *)(glContext + 0x744c);
      dirtyFlagWords = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedArg3,forwardedArg4,forwardedArg5,forwardedArg6,matrixFuncDirty,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
                   forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
      }
      else {
        loopIndex = 0;
        srcCursor = (int *)(glContext + 0x324);
        do {
          dirtyWord = *srcCursor;
          srcCursor = srcCursor + 1;
          if (dirtyWord != 0) {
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
          goto loadChangeWord3NoPending;
        }
      }
      rendererInfoByte79IsZero = rendererInfoByte79 == '\0';
      if (rendererInfoByte79IsZero) {
        dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
      }
      else {
        dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
      }
      if (rendererInfoByte79IsZero) {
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
            if (*(char *)(glContext + 0x759d) == '\0') {
              if (*(int *)(glContext + 0x7574) != 0) {
                return;
              }
              glErrorCode = 0x506;
              goto storeGlErrorAndReturn;
            }
          }
        }
        else {
          _gleSwitchToNonRevertRenderer(glContext);
        }
        remaining = 0x13;
        do {
          *dirtyFlagWords = 0;
          dirtyFlagWords = dirtyFlagWords + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
      }
    }
  }
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (width == 0) {
      return;
    }
    if (height == 0) {
      return;
    }
    textureObject = _gleCheckCopyTexSubImage3DArgs
                      (glContext,target,level,xoffset,yoffset,zoffset,width,height,1);
    if (textureObject == 0) {
      return;
    }
    levelRecord = textureObject + level * 0x18;
    textureLevel = levelRecord + 0xc4;
    if ((((int)(uint)*(byte *)(textureObject + 0x8d) <= (int)level) &&
        ((int)level <= (int)(uint)*(byte *)(textureObject + 0x8f))) &&
       (((*(ushort *)(textureObject + 0x94) >> (level & 0x3f) & 1) != 0 &&
        (pluginResult = (**(code **)(glContext + 0x470c))
                           (*(undefined4 *)(glContext + 0x4688),
                            *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),0,level
                            ,xoffset,yoffset,zoffset,x,y,width,height), pluginResult != 0)))) {
      *(undefined4 *)(textureObject + 0x20) =
           *(undefined4 *)
            ((uint)*(byte *)(glContext + 0x85a8) * 4 + *(int *)(glContext + 0x5148) + 0x8054);
      if (*(int *)(levelRecord + 0xd8) != 0) {
        levelFlags = *(byte *)(levelRecord + 0xcf);
        if (((levelFlags & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
          _gleFreeTextureLevel(glContext,textureObject,textureLevel);
          levelFlags = *(byte *)(levelRecord + 0xcf);
        }
        *(byte *)(levelRecord + 0xcf) = levelFlags & 0xef;
        *(ushort *)(textureObject + 0xa0) =
             *(ushort *)(textureObject + 0xa0) &
             ((ushort)(-2 << (level & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (level & 0x1f)));
      }
      *(byte *)(levelRecord + 0xcf) = *(byte *)(levelRecord + 0xcf) | 0x40;
      if ((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) {
        return;
      }
      if ((int)*(short *)(textureObject + 0x60) != level) {
        return;
      }
      nextLevel = level + 1;
      if ((int)(uint)*(byte *)(textureObject + 0x83) < (int)nextLevel) {
        return;
      }
      levelImageCursor = nextLevel * 0x18 + textureObject + 0xc4;
      do {
        if (*(int *)(levelImageCursor + 0x14) != 0) {
          if (((*(byte *)(levelImageCursor + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
            _gleFreeTextureLevel(glContext,textureObject,levelImageCursor);
          }
          *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) & 0xef;
          *(ushort *)(textureObject + 0xa0) = *(ushort *)(textureObject + 0xa0) & ~(ushort)(1 << (nextLevel & 0x3f));
        }
        nextLevel = nextLevel + 1;
        *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) | 0x40;
        levelImageCursor = levelImageCursor + 0x18;
      } while ((int)nextLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
      return;
    }
    levelFlags = *(byte *)(levelRecord + 0xcf);
    if ((levelFlags & 0x10) == 0) {
      if ((levelFlags & 0x40) == 0) {
        if (*(int *)(levelRecord + 0xd8) == 0) {
          _gleAllocateTextureLevel(glContext,textureObject,textureLevel);
          levelFlags = *(byte *)(levelRecord + 0xcf);
        }
        *(byte *)(levelRecord + 0xcf) = levelFlags | 0x10;
      }
      else {
        _gleUploadPluginTextureLevel
                  (glContext,textureObject,textureLevel,0,level,(uint)*(byte *)(glContext + 0x85a8));
      }
    }
    _gleModifyPluginTextureLevel
              (glContext,textureObject,textureLevel,0,level,xoffset,yoffset,zoffset,width,height,1);
    _gleTextureSubImageCopy(glContext,textureLevel,xoffset,yoffset,zoffset,x,y,width,height)
    ;
    if ((((*(uint *)(textureObject + 0x6c) & 0x8000) != 0) && ((int)*(short *)(textureObject + 0x60) == level)) &&
       (textureObject = _gleGenMipmapsToLevel(glContext,textureObject,0,level,0xf,1), textureObject != 0)) {
      return;
    }
    *(uint *)(glContext + 0x314) =
         *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glCopyTexSubImage3D_CompExec @ 0x99644 (128 bytes) */
void _glCopyTexSubImage3D_CompExec(glContext, target, level, xoffset, yoffset, zoffset, x, y, width, height)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 yoffset;
  undefined4 zoffset;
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
  
  ((int (*)())_glCopyTexSubImage3D_Comp)(glContext,target,level,xoffset,yoffset,zoffset,x,y,width,height);
  ((void (*)())_glCopyTexSubImage3D_Exec)(glContext,target,level,xoffset,yoffset,zoffset,x,y,width,height,
             incomingFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glCopyTexSubImage3D_NoopExec @ 0x996c4 (704 bytes) */
void _glCopyTexSubImage3D_NoopExec(int glContext,undefined4 forwardedArg2,undefined4 level,undefined4 xoffset,undefined4 yoffset,undefined4 zoffset,undefined4 x,undefined4 forwardedArg8,undefined4 forwardedArg9,undefined4 forwardedArg10,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79IsZero;
  bool stateClean;
  char rendererInfoByte79;
  int dirtyWord;
  int *srcCursor;
  int framebufferObject;
  int remaining;
  int loopIndex;
  undefined4 forwardedLevel;
  undefined4 forwardedXoffset;
  undefined4 forwardedYoffset;
  undefined4 forwardedZoffset;
  undefined4 forwardedX;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double updateMatrixCalleeF1;
  double f1AfterCallUnreferenced;
  double dispatchCallbackF1;
  
  forwardedLevel = level;
  forwardedXoffset = xoffset;
  forwardedYoffset = yoffset;
  forwardedZoffset = zoffset;
  forwardedX = x;
  if (*(int *)(glContext + 0x50ac) != 0 ||
      (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenCalleeResult = updateMatrixCalleeF1;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    dirtyFlagWords = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedLevel,forwardedXoffset,forwardedYoffset,forwardedZoffset,forwardedX,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
                 forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      forwardedFloatArg1ThenCalleeResult = forwardedFloatArg1ThenCalleeResult;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
      dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
    }
    else {
      loopIndex = 0;
      srcCursor = (int *)(glContext + 0x324);
      do {
        dirtyWord = *srcCursor;
        srcCursor = srcCursor + 1;
        if (dirtyWord != 0) {
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
          break;
        }
        loopIndex = loopIndex + 1;
      } while (loopIndex < 9);
      dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
      if ((dirtyWord3ThenMasked & 0x15555) != 0) {
        if (*(char *)(glContext + 0x2e54) != '\0') {
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto loadChangeWord3NoPending;
      }
    }
    rendererInfoByte79IsZero = rendererInfoByte79 == '\0';
    if (rendererInfoByte79IsZero) {
      dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
    }
    else {
      dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
    }
    if (rendererInfoByte79IsZero) {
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
           (forwardedFloatArg1ThenCalleeResult = dispatchCallbackF1, (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0')))
        {
          if ((dispatchFlags & 4) == 0) {
            dispatchFlags = dispatchFlags & 0xfffffffe;
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
          }
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
          if (*(char *)(glContext + 0x759d) == '\0') goto errorInvalidOperationIfNone;
        }
      }
      else {
        forwardedFloatArg1ThenCalleeResult = (double)_gleSwitchToNonRevertRenderer(glContext);
      }
      remaining = 0x13;
      do {
        *dirtyFlagWords = 0;
        dirtyFlagWords = dirtyFlagWords + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
    }
  }
  if (*(char *)(glContext + 0x759d) != '\0') {
    ((void (*)())_glCopyTexSubImage3D_Exec)(glContext,forwardedArg2,level,xoffset,yoffset,zoffset,x,forwardedArg8,forwardedArg9,forwardedArg10,
               forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
    return;
  }
errorInvalidOperationIfNone:
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x506;
  }
  return;
}

/* _glTexEnvf_ListExec @ 0x99984 (52 bytes) */
int _glTexEnvf_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glTexEnvf_Exec)(glContext,*listRecord,listRecord[1],(double)GH_U2F((unsigned int)(listRecord[2])));
  return 0xc;
}

/* _glTexEnvf_Comp @ 0x999b8 (100 bytes) */
undefined4 * _glTexEnvf_Comp(undefined4 glContext,undefined4 target,undefined4 pname,float param)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glTexEnvf_ListExec_001103dc,0xc);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[2] = (float)param;
    *listRecord = target;
    listRecord[1] = pname;
  }
  return listRecord;
}

/* _CheckNVShaderOperation @ 0x99a1c (388 bytes) */
int _CheckNVShaderOperation(glContext, shaderOperation)
  int glContext;
  uint shaderOperation;
{
  bool shaderOperationTestResult;
  uint activeTextureUnit;
  
  if (0x86e7 < shaderOperation) {
    if (shaderOperation < 0x86f1) {
      if (0x86ee < shaderOperation) {
requireThreeTextureShaderStages:
        if (*(uint *)(glContext + 0x53d4) < 3) {
          return 0x502;
        }
        return 0;
      }
      if (shaderOperation == 0x86ec) {
        activeTextureUnit = *(uint *)(glContext + 0x53d4);
        if (activeTextureUnit == 0) {
          return 0x502;
        }
checkTextureUnitIndexLimit:
        if (*(ushort *)(*(int *)(glContext + 0x468c) + 0xb4) - 1 <= activeTextureUnit) {
          return 0x502;
        }
        return 0;
      }
      if (0x86ec < shaderOperation) goto requireTwoTextureShaderStages;
      shaderOperationTestResult = 0x86ea < shaderOperation;
    }
    else {
      if (shaderOperation < 0x86f4) {
        if (shaderOperation < 0x86f2) {
          activeTextureUnit = *(uint *)(glContext + 0x53d4);
          if (activeTextureUnit < 2) {
            return 0x502;
          }
          goto checkTextureUnitIndexLimit;
        }
        goto requireThreeTextureShaderStages;
      }
      shaderOperationTestResult = 0xd < shaderOperation - 0x8850;
    }
    if (shaderOperationTestResult) {
      return 0x500;
    }
    goto requireOneTextureShaderStage;
  }
  if (0x86e5 < shaderOperation) {
    return 0;
  }
  if (shaderOperation == 0x8513) {
    return 0;
  }
  if (shaderOperation < 0x8514) {
    if (shaderOperation < 0xde2) {
      if (0xddf < shaderOperation) {
        return 0;
      }
      shaderOperationTestResult = shaderOperation == 0;
      goto checkOperationMatchesUnit;
    }
    if (shaderOperation == 0x806f) {
      return 0;
    }
    activeTextureUnit = 0x84f5;
  }
  else {
    if (0x864d < shaderOperation) {
      if (shaderOperation == 0x864e) {
requireTwoTextureShaderStages:
        if (*(uint *)(glContext + 0x53d4) < 2) {
          return 0x502;
        }
        return 0;
      }
      if (shaderOperation != 0x86e2) {
        return 0x500;
      }
requireOneTextureShaderStage:
      if (*(int *)(glContext + 0x53d4) == 0) {
        return 0x502;
      }
      return 0;
    }
    if (0x864b < shaderOperation) goto requireOneTextureShaderStage;
    activeTextureUnit = 0x85b3;
  }
  shaderOperationTestResult = shaderOperation == activeTextureUnit;
checkOperationMatchesUnit:
  if (!shaderOperationTestResult) {
    return 0x500;
  }
  return 0;
}

/* _glTexEnvf_CompExec @ 0x99ba0 (80 bytes) */
void _glTexEnvf_CompExec(undefined4 glContext,undefined4 target,undefined4 pname,float param)
{
  ((undefined4 * (*)())_glTexEnvf_Comp)(glContext,target,pname,param);
  ((void (*)())_glTexEnvf_Exec)(glContext,target,pname,param);
  return;
}

/* _glTexEnvfv_ListExec @ 0x99bf0 (52 bytes) */
int _glTexEnvfv_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glTexEnvfv_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return 0x18;
}

/* _glTexEnvfv_Comp @ 0x99c24 (292 bytes) */
int _glTexEnvfv_Comp(glContext, target, pname, params)
  undefined4 glContext;
  int target;
  int pname;
  int *params;
{
  int *listRecord;
  
  if (((target != 0x2300) || (pname != 0x2201)) &&
     ((target != 0x86de || (1 < pname - 0x86e0U)))) {
    if ((target != 0x2300) || (pname != 0x86e5)) {
      listRecord = (int *)_gleAddListItem(glContext,PTR__glTexEnvfv_ListExec_001103d8,0x18);
      if (listRecord != (int *)0x0) {
        *listRecord = target;
        listRecord[1] = pname;
        listRecord[2] = *params;
      }
    }
    else {
      listRecord = (int *)_gleAddListItem(glContext,PTR__glTexEnviv_ListExec_001103d4,0x18);
      if (listRecord != (int *)0x0) {
        *listRecord = 0x2300;
        listRecord[1] = 0x86e5;
        listRecord[2] = *params;
        listRecord[3] = params[1];
        listRecord[4] = params[2];
      }
    }
  }
  else {
    listRecord = (int *)_gleAddListItem(glContext,PTR__glTexEnvfv_ListExec_001103d8,0x18);
    if (listRecord != (int *)0x0) {
      *listRecord = target;
      listRecord[1] = pname;
      listRecord[2] = *params;
      listRecord[3] = params[1];
      listRecord[4] = params[2];
      listRecord[5] = params[3];
    }
  }
  return listRecord;
}

/* _glTexEnvfv_CompExec @ 0x99d48 (72 bytes) */
void _glTexEnvfv_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  ((int (*)())_glTexEnvfv_Comp)(glContext,target,pname,params);
  _glTexEnvfv_Exec(glContext,target,pname,params);
  return;
}

/* _glTexEnvi_ListExec @ 0x99d90 (52 bytes) */
int _glTexEnvi_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glTexEnvi_Exec(glContext,*listRecord,listRecord[1],listRecord[2]);
  return 0xc;
}

/* _glTexEnvi_Comp @ 0x99dc4 (92 bytes) */
int _glTexEnvi_Comp(glContext, target, pname, param)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 param;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glTexEnvi_ListExec_001103d0,0xc);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[2] = param;
    *listRecord = target;
    listRecord[1] = pname;
  }
  return listRecord;
}

/* _glTexEnvi_CompExec @ 0x99e20 (72 bytes) */
void _glTexEnvi_CompExec(glContext, target, pname, param)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 param;
{
  ((int (*)())_glTexEnvi_Comp)(glContext,target,pname,param);
  _glTexEnvi_Exec(glContext,target,pname,param);
  return;
}

/* _glTexEnviv_ListExec @ 0x99e68 (52 bytes) */
int _glTexEnviv_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glTexEnviv_Exec)(glContext,*listRecord,listRecord[1],listRecord + 2);
  return 0x18;
}

/* _glTexEnviv_Comp @ 0x99e9c (292 bytes) */
int _glTexEnviv_Comp(glContext, target, pname, params)
  undefined4 glContext;
  int target;
  int pname;
  int *params;
{
  int *listRecord;
  
  if (((target != 0x2300) || (pname != 0x2201)) &&
     ((target != 0x86de || (1 < pname - 0x86e0U)))) {
    if ((target != 0x2300) || (pname != 0x86e5)) {
      listRecord = (int *)_gleAddListItem(glContext,PTR__glTexEnviv_ListExec_001103d4,0x18);
      if (listRecord != (int *)0x0) {
        *listRecord = target;
        listRecord[1] = pname;
        listRecord[2] = *params;
      }
    }
    else {
      listRecord = (int *)_gleAddListItem(glContext,PTR__glTexEnviv_ListExec_001103d4,0x18);
      if (listRecord != (int *)0x0) {
        *listRecord = 0x2300;
        listRecord[1] = 0x86e5;
        listRecord[2] = *params;
        listRecord[3] = params[1];
        listRecord[4] = params[2];
      }
    }
  }
  else {
    listRecord = (int *)_gleAddListItem(glContext,PTR__glTexEnviv_ListExec_001103d4,0x18);
    if (listRecord != (int *)0x0) {
      *listRecord = target;
      listRecord[1] = pname;
      listRecord[2] = *params;
      listRecord[3] = params[1];
      listRecord[4] = params[2];
      listRecord[5] = params[3];
    }
  }
  return listRecord;
}

/* _glTexEnviv_Exec @ 0x99fc0 (3296 bytes) */
void _glTexEnviv_Exec(glContext, target, pname, params)
  int glContext;
  int target;
  uint pname;
  uint *params;
{
  bool valueAllowed;
  byte dirtyBitIndex;
  float envColorComponent;
  double intToDoubleBias;
  float floatZero;
  undefined4 glErrorCode;
  int texEnvUnit;
  int dirtyWordPtr2;
  int unitIndexTable2;
  int unitDirtyBitMask;
  uint paramValue;
  uint dirtyWord4;
  code *paramValue2;
  int loopIndex;
  int dirtyWordPtr;
  int shaderOperationError;
  int remaining;
  uint activeTextureUnitThenEnableMask;
  
  floatZero = FLOAT_00108e50;
  intToDoubleBias = DOUBLE_00108d58;
  activeTextureUnitThenEnableMask = *(uint *)(glContext + 0x53d4);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x86de) {
      texEnvUnit = glContext + activeTextureUnitThenEnableMask * 0x7c;
      switch(pname) {
      case 0x86d9:
        if ((*params != 0x8536) && (*params != 0x8538)) goto switchD_0009a048_caseD_86da;
        *(short *)(texEnvUnit + 0x356c) = (short)*params;
        break;
      default:
switchD_0009a048_caseD_86da:
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlError;
      case 0x86df:
        shaderOperationError = ((int (*)())_CheckNVShaderOperation)(glContext,*params);
        if (shaderOperationError != 0) {
          if (*(int *)(glContext + 0x7574) != 0) {
            return;
          }
          *(int *)(glContext + 0x7574) = shaderOperationError;
          return;
        }
        *(short *)(texEnvUnit + 0x3564) = (short)*params;
        _gleUpdateTextureParams(glContext,activeTextureUnitThenEnableMask);
        break;
      case 0x86e0:
        paramValue = *params;
        remaining = 4;
        do {
          if (((paramValue != 0x201) && (paramValue != 0x206)) && (*(int *)(glContext + 0x7574) == 0)) {
            *(undefined4 *)(glContext + 0x7574) = 0x500;
            paramValue = *params;
          }
          loopIndex = 0;
          remaining = remaining + -1;
        } while (remaining != 0);
        while( true ) {
          if ((paramValue == 0x201) || (paramValue == 0x206)) {
            *(short *)(loopIndex * 2 + texEnvUnit + 0x3570) = (short)*params;
          }
          loopIndex = loopIndex + 1;
          if (3 < loopIndex) break;
          paramValue = *params;
        }
        break;
      case 0x86e1:
        *(float *)(texEnvUnit + 0x3588) =
             (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
        *(float *)(texEnvUnit + 0x358c) =
             (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleBias);
        *(float *)(texEnvUnit + 0x3590) =
             (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleBias);
        *(float *)(texEnvUnit + 0x3594) =
             (float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleBias);
        break;
      case 0x86e2:
        *(float *)(texEnvUnit + 0x3598) =
             (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
        break;
      case 0x86e3:
        *(float *)(texEnvUnit + 0x359c) =
             (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
        break;
      case 0x86e4:
        if (((int)*params < 0x84c0) ||
           ((int)(*(ushort *)(*(int *)(glContext + 0x468c) + 0xb4) + 0x84c0) <= (int)*params))
        goto switchD_0009a048_caseD_86da;
        *(short *)(texEnvUnit + 0x356a) = (short)*params;
        break;
      case 0x86e5:
        *(float *)(texEnvUnit + 0x357c) =
             (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
        *(float *)(texEnvUnit + 0x3580) =
             (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleBias);
        *(float *)(texEnvUnit + 0x3584) =
             (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleBias);
      }
      dirtyWord4 = *(uint *)(glContext + 800);
      unitDirtyBitMask = 1;
    }
    else {
      if (target == 0x8861) {
        if (pname == 0x8862) {
          if (*params == 0) {
            activeTextureUnitThenEnableMask = *(uint *)(glContext + 0x3444) &
                     (-2 << (activeTextureUnitThenEnableMask & 0x1f) | 0xfffffffeU >> 0x20 - (activeTextureUnitThenEnableMask & 0x1f));
          }
          else {
            activeTextureUnitThenEnableMask = *(uint *)(glContext + 0x3444) | 1 << (activeTextureUnitThenEnableMask & 0x3f);
          }
          *(uint *)(glContext + 0x3444) = activeTextureUnitThenEnableMask;
          *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x400000;
          return;
        }
        goto switchD_0009a048_caseD_86da;
      }
      if (target != 0x2300) {
        if ((target == 0x8500) && (pname == 0x8501)) {
          *(float *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3560) =
               (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
          *(uint *)(glContext + 800) = *(uint *)(glContext + 800) | 0x10000 << (activeTextureUnitThenEnableMask & 0x3f);
          return;
        }
        goto switchD_0009a048_caseD_86da;
      }
      if (pname == 0x2200) {
        paramValue = *params;
        if (paramValue == 0x1e01) goto storeTexEnvMode;
        if ((int)paramValue < 0x1e02) {
          if (paramValue == 0x104) goto storeTexEnvMode;
          if ((int)paramValue < 0x105) {
            valueAllowed = paramValue == 0;
          }
          else {
            valueAllowed = paramValue == 0xbe2;
          }
        }
        else {
          if ((int)paramValue < 0x2100) goto switchD_0009a048_caseD_86da;
          if ((int)paramValue < 0x2102) goto storeTexEnvMode;
          valueAllowed = paramValue == 0x8570;
        }
        if (valueAllowed) {
storeTexEnvMode:
          *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3538) = (short)*params;
          *(uint *)(glContext + 800) = *(uint *)(glContext + 800) | 1 << (activeTextureUnitThenEnableMask & 0x3f);
          return;
        }
        goto switchD_0009a048_caseD_86da;
      }
      if (pname == 0x2201) {
        texEnvUnit = glContext + activeTextureUnitThenEnableMask * 0x7c;
        envColorComponent = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58) *
                FLOAT_00108e68 + FLOAT_00108e6c;
        if (envColorComponent < FLOAT_00108e50) {
          *(float *)(texEnvUnit + 0x3524) = FLOAT_00108e50;
        }
        else {
          *(float *)(texEnvUnit + 0x3524) = envColorComponent;
        }
        envColorComponent = (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - DOUBLE_00108d58) *
                FLOAT_00108e68 + FLOAT_00108e6c;
        if (envColorComponent < floatZero) {
          *(float *)(texEnvUnit + 0x3528) = floatZero;
        }
        else {
          *(float *)(texEnvUnit + 0x3528) = envColorComponent;
        }
        envColorComponent = (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - DOUBLE_00108d58) *
                FLOAT_00108e68 + FLOAT_00108e6c;
        if (envColorComponent < floatZero) {
          *(float *)(texEnvUnit + 0x352c) = floatZero;
        }
        else {
          *(float *)(texEnvUnit + 0x352c) = envColorComponent;
        }
        envColorComponent = (float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - DOUBLE_00108d58) *
                FLOAT_00108e68 + FLOAT_00108e6c;
        if (envColorComponent < floatZero) {
          *(float *)(texEnvUnit + 0x3530) = floatZero;
        }
        else {
          *(float *)(texEnvUnit + 0x3530) = envColorComponent;
        }
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(activeTextureUnitThenEnableMask + *(int *)(glContext + 0x5420) + 0x30c);
        }
        else {
          dirtyBitIndex = *(byte *)(activeTextureUnitThenEnableMask + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x340);
        }
        dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        unitIndexTable2 = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex = *(byte *)(activeTextureUnitThenEnableMask + unitIndexTable2 + 0x30c);
        dirtyWordPtr2 = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        *(uint *)(dirtyWordPtr2 + 0x348) = *(uint *)(dirtyWordPtr2 + 0x348) | 1 << (dirtyBitIndex & 0x1f);
        unitDirtyBitMask = 0x100;
        dirtyWord4 = *(uint *)(glContext + 800);
      }
      else {
        if (pname == 0x8588) {
          paramValue = *params;
          if ((((paramValue == 0x1702) || (paramValue - 0x84c0 < 0x10)) || (paramValue == 0x8576)) ||
             (((paramValue == 0x8577 || (paramValue == 0x8578)) || ((paramValue == 0 || (paramValue == 1)))))) {
            *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3546) = (short)*params;
            goto markTexEnvUnitDirty;
          }
          goto switchD_0009a048_caseD_86da;
        }
        if (pname < 0x8589) {
          if (pname == 0x8573) {
            paramValue = *params;
            if ((paramValue - 1 < 2) || (paramValue == 4)) {
              *(float *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3558) =
                   (float)((double)CONCAT44(0x43300000,paramValue ^ 0x80000000) - DOUBLE_00108d58);
            }
            else {
errorInvalidEnum:
              if (*(int *)(glContext + 0x7574) == 0) {
                *(undefined4 *)(glContext + 0x7574) = 0x500;
              }
            }
          }
          else {
            if (0x8573 < pname) {
              if (pname == 0x8581) {
                paramValue = *params;
                if ((((paramValue == 0x1702) || (paramValue - 0x84c0 < 0x10)) || (paramValue == 0x8576)) ||
                   (((paramValue == 0x8577 || (paramValue == 0x8578)) || ((paramValue == 0 || (paramValue == 1)))))) {
                  *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3542) = (short)*params;
                  goto markTexEnvUnitDirty;
                }
              }
              else if (pname < 0x8582) {
                if ((pname == 0x8580) &&
                   ((((paramValue = *params, paramValue == 0x1702 || (paramValue - 0x84c0 < 0x10)) ||
                     ((paramValue == 0x8576 || ((paramValue == 0x8577 || (paramValue == 0x8578)))))) ||
                    ((paramValue == 0 || (paramValue == 1)))))) {
                  *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3540) = (short)*params;
                  goto markTexEnvUnitDirty;
                }
              }
              else if ((pname == 0x8582) &&
                      (((paramValue = *params, paramValue == 0x1702 || (paramValue - 0x84c0 < 0x10)) ||
                       ((paramValue == 0x8576 ||
                        ((((paramValue == 0x8577 || (paramValue == 0x8578)) || (paramValue == 0)) || (paramValue == 1)))
                        ))))) {
                *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3544) = (short)*params;
                goto markTexEnvUnitDirty;
              }
              goto switchD_0009a048_caseD_86da;
            }
            if (pname == 0x8571) {
              paramValue2 = (code *)*params;
              if ((int)paramValue2 < 0x8576) {
                if (((int)paramValue2 < 0x8574) && (paramValue2 != (code *)0x1e01)) {
                  if ((int)paramValue2 < 0x1e02) {
                    valueAllowed = paramValue2 == (code *)0x104;
                  }
                  else {
                    if (paramValue2 == (code *)0x2100) goto storeCombineRgb;
                    valueAllowed = paramValue2 == (code *)0x84e7;
                  }
                  if (!valueAllowed) goto switchD_0009a048_caseD_86da;
                }
              }
              else if (((int)paramValue2 < 0x86ae) ||
                      ((0x86af < (int)paramValue2 && ((code *)0x2 < paramValue2 + -0x8744))))
              goto switchD_0009a048_caseD_86da;
storeCombineRgb:
              *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x353c) = (short)*params;
            }
            else {
              if (pname < 0x8572) {
                if (pname == 0xd1c) {
                  paramValue = *params;
                  if ((1 < paramValue - 1) && (paramValue != 4)) goto errorInvalidEnum;
                  *(float *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x355c) =
                       (float)((double)CONCAT44(0x43300000,paramValue ^ 0x80000000) - DOUBLE_00108d58);
                  goto markTexEnvUnitDirty;
                }
                goto switchD_0009a048_caseD_86da;
              }
              paramValue2 = (code *)*params;
              if (paramValue2 != (code *)0x84e7) {
                if ((int)paramValue2 < 0x84e8) {
                  if (paramValue2 != (code *)0x1e01) {
                    if ((int)paramValue2 < 0x1e02) {
                      valueAllowed = paramValue2 == (code *)0x104;
                    }
                    else {
                      valueAllowed = paramValue2 == (code *)0x2100;
                    }
                    if (!valueAllowed) goto switchD_0009a048_caseD_86da;
                  }
                }
                else if (((int)paramValue2 < 0x8574) ||
                        ((0x8575 < (int)paramValue2 && ((code *)0x2 < paramValue2 + -0x8744))))
                goto switchD_0009a048_caseD_86da;
              }
              *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x353e) = (short)*params;
            }
          }
        }
        else {
          if (pname != 0x8591) {
            if (pname < 0x8592) {
              if (pname == 0x858a) {
                paramValue = *params;
                if ((((((paramValue == 0x1702) || (paramValue - 0x84c0 < 0x10)) || (paramValue == 0x8576)) ||
                     ((paramValue == 0x8577 || (paramValue == 0x8578)))) || (paramValue == 0)) || (paramValue == 1)) {
                  *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x354a) = (short)*params;
                  goto markTexEnvUnitDirty;
                }
              }
              else if (pname < 0x858a) {
                paramValue = *params;
                if ((((paramValue == 0x1702) || (paramValue - 0x84c0 < 0x10)) ||
                    ((paramValue == 0x8576 || (((paramValue == 0x8577 || (paramValue == 0x8578)) || (paramValue == 0))))
                    )) || (paramValue == 1)) {
                  *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3548) = (short)*params;
                  goto markTexEnvUnitDirty;
                }
              }
              else if ((pname == 0x8590) && (*params - 0x300 < 4)) {
                *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x354c) = (short)*params;
                goto markTexEnvUnitDirty;
              }
            }
            else if (pname == 0x8598) {
              if (*params - 0x302 < 2) {
                *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3552) = (short)*params;
                goto markTexEnvUnitDirty;
              }
            }
            else if (pname < 0x8599) {
              if ((pname == 0x8592) && (*params - 0x300 < 4)) {
                *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3550) = (short)*params;
                goto markTexEnvUnitDirty;
              }
            }
            else if (pname == 0x8599) {
              if (*params - 0x302 < 2) {
                *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3554) = (short)*params;
                goto markTexEnvUnitDirty;
              }
            }
            else if ((pname == 0x859a) && (*params - 0x302 < 2)) {
              *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x3556) = (short)*params;
              goto markTexEnvUnitDirty;
            }
            goto switchD_0009a048_caseD_86da;
          }
          if (3 < *params - 0x300) goto switchD_0009a048_caseD_86da;
          *(short *)(activeTextureUnitThenEnableMask * 0x7c + glContext + 0x354e) = (short)*params;
        }
markTexEnvUnitDirty:
        dirtyWord4 = *(uint *)(glContext + 800);
        unitDirtyBitMask = 0x1000000;
      }
    }
    *(uint *)(glContext + 800) = dirtyWord4 | unitDirtyBitMask << (activeTextureUnitThenEnableMask & 0x3f);
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
storeGlError:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  }
  return;
}

/* _glTexEnviv_CompExec @ 0x9acd4 (72 bytes) */
void _glTexEnviv_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  ((int (*)())_glTexEnviv_Comp)(glContext,target,pname,params);
  ((void (*)())_glTexEnviv_Exec)(glContext,target,pname,params);
  return;
}

/* _glGetTexEnvfv_Exec @ 0x9ad1c (1248 bytes) */
void _glGetTexEnvfv_Exec(int glContext,int target,uint pname,float *params,undefined4 unusedArg5,undefined4 unusedArg6,undefined4 unusedArg7)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  ushort ushortParamValue;
  undefined4 glErrorCode;
  float constantParamValue;
  float alphaComponent;
  float paramsInput;
  float floatParamValue;
  int texUnitState;
  uint activeTexUnitThenIntParamValue;
  
  activeTexUnitThenIntParamValue = *(uint *)(glContext + 0x53d4);
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (target != 0x86de) {
    if (target == 0x8861) {
      if (pname == 0x8862) {
        if ((*(uint *)(glContext + 0x3444) & 1 << (activeTexUnitThenIntParamValue & 0x3f)) == 0) {
          constantParamValue = 0.0;
          goto storeConstantParam;
        }
        goto switchD_0009ad94_caseD_86dd;
      }
    }
    else if (target == 0x2300) {
      if (pname == 0x8582) {
        activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3544);
        goto storeShortParamAsFloat;
      }
      if (pname < 0x8583) {
        if (pname == 0x8571) {
          activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x353c);
          goto storeShortParamAsFloat;
        }
        if (pname < 0x8572) {
          if (pname == 0x2200) {
            activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3538);
            goto storeShortParamAsFloat;
          }
          if (pname < 0x2201) {
            if (pname == 0xd1c) {
              floatParamValue = *(float *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x355c);
              goto storeFloatParam;
            }
          }
          else if (pname == 0x2201) {
            texUnitState = glContext + activeTexUnitThenIntParamValue * 0x7c;
            *params = *(float *)(texUnitState + 0x3524);
            params[1] = *(float *)(texUnitState + 0x3528);
            params[2] = *(float *)(texUnitState + 0x352c);
            params[3] = *(float *)(texUnitState + 0x3530);
            return;
          }
        }
        else {
          if (pname == 0x8573) {
            floatParamValue = *(float *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3558);
            goto storeFloatParam;
          }
          if (pname < 0x8573) {
            activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x353e);
            goto storeShortParamAsFloat;
          }
          if (pname == 0x8580) {
            activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3540);
            goto storeShortParamAsFloat;
          }
          if (pname == 0x8581) {
            activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3542);
            goto storeShortParamAsFloat;
          }
        }
      }
      else {
        if (pname == 0x8591) {
          activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x354e);
          goto storeShortParamAsFloat;
        }
        if (pname < 0x8592) {
          if (pname == 0x8589) {
            activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3548);
            goto storeShortParamAsFloat;
          }
          if (pname < 0x858a) {
            if (pname == 0x8588) {
              activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3546);
              goto storeShortParamAsFloat;
            }
          }
          else {
            if (pname == 0x858a) {
              activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x354a);
              goto storeShortParamAsFloat;
            }
            if (pname == 0x8590) {
              activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x354c);
              goto storeShortParamAsFloat;
            }
          }
        }
        else {
          if (pname == 0x8598) {
            activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3552);
            goto storeShortParamAsFloat;
          }
          if (pname < 0x8599) {
            if (pname == 0x8592) {
              activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3550);
              goto storeShortParamAsFloat;
            }
          }
          else {
            if (pname == 0x8599) {
              activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3554);
              goto storeShortParamAsFloat;
            }
            if (pname == 0x859a) {
              activeTexUnitThenIntParamValue = (uint)*(ushort *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3556);
              goto storeShortParamAsFloat;
            }
          }
        }
      }
    }
    else if ((target == 0x8500) && (pname == 0x8501)) {
      floatParamValue = *(float *)(activeTexUnitThenIntParamValue * 0x7c + glContext + 0x3560);
      goto storeFloatParam;
    }
switchD_0009ad94_caseD_86da:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  texUnitState = glContext + activeTexUnitThenIntParamValue * 0x7c;
  switch(pname) {
  case 0x86d9:
    paramsInput = *params;
    *(short *)(texUnitState + 0x356c) = (short)(int)paramsInput;
    activeTexUnitThenIntParamValue = (int)paramsInput & 0xffff;
    goto storeShortParamAsFloat;
  default:
    goto switchD_0009ad94_caseD_86da;
  case 0x86dd:
switchD_0009ad94_caseD_86dd:
    constantParamValue = 1.0;
storeConstantParam:
    *params = constantParamValue;
    return;
  case 0x86df:
    ushortParamValue = *(ushort *)(texUnitState + 0x3564);
    break;
  case 0x86e0:
    *params = GH_U2F((unsigned int)((*(ushort *)(texUnitState + 0x3570) | 0x4b000000))) - 8388608.0;
    params[1] = GH_U2F((unsigned int)((*(ushort *)(texUnitState + 0x3572) | 0x4b000000))) - 8388608.0;
    params[2] = GH_U2F((unsigned int)((*(ushort *)(texUnitState + 0x3574) | 0x4b000000))) - 8388608.0;
    alphaComponent = GH_U2F((unsigned int)((*(ushort *)(texUnitState + 0x3576) | 0x4b000000))) - 8388608.0;
    goto storeAlphaComponent;
  case 0x86e1:
    *params = *(float *)(texUnitState + 0x3588);
    params[1] = *(float *)(texUnitState + 0x358c);
    params[2] = *(float *)(texUnitState + 0x3590);
    alphaComponent = *(float *)(texUnitState + 0x3594);
storeAlphaComponent:
    params[3] = alphaComponent;
    return;
  case 0x86e2:
    floatParamValue = *(float *)(texUnitState + 0x3598);
    goto storeFloatParam;
  case 0x86e3:
    floatParamValue = *(float *)(texUnitState + 0x359c);
storeFloatParam:
    *params = floatParamValue;
    return;
  case 0x86e4:
    ushortParamValue = *(ushort *)(texUnitState + 0x356a);
    break;
  case 0x86e5:
    *params = *(float *)(texUnitState + 0x357c);
    params[1] = *(float *)(texUnitState + 0x3580);
    params[2] = *(float *)(texUnitState + 0x3584);
    return;
  }
  activeTexUnitThenIntParamValue = (uint)ushortParamValue;
storeShortParamAsFloat:
  *params = GH_U2F((unsigned int)((activeTexUnitThenIntParamValue | 0x4b000000))) - 8388608.0;
  return;
}

/* _glGetTexEnviv_Exec @ 0x9b230 (1232 bytes) */
void _glGetTexEnviv_Exec(glContext, target, pname, params)
  int glContext;
  int target;
  uint pname;
  uint *params;
{
  float colorBiasThenAlpha;
  float floatParamValue;
  float float2147483520;
  undefined4 glErrorCode;
  uint intParamValue;
  int texUnitState;
  uint activeTexUnit;
  
  float2147483520 = FLOAT_00108e94;
  colorBiasThenAlpha = FLOAT_00108e90;
  activeTexUnit = *(uint *)(glContext + 0x53d4);
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (target != 0x86de) {
    if (target == 0x8861) {
      if (pname == 0x8862) {
        intParamValue = 0;
        if ((*(uint *)(glContext + 0x3444) & 1 << (activeTexUnit & 0x3f)) != 0) {
          *params = 1;
          return;
        }
        goto storeIntParam;
      }
    }
    else if (target == 0x2300) {
      if (pname == 0x8582) {
        intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3544);
        goto storeIntParam;
      }
      if (pname < 0x8583) {
        if (pname == 0x8571) {
          intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x353c);
          goto storeIntParam;
        }
        if (pname < 0x8572) {
          if (pname == 0x2200) {
            intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3538);
            goto storeIntParam;
          }
          if (pname < 0x2201) {
            if (pname == 0xd1c) {
              floatParamValue = *(float *)(activeTexUnit * 0x7c + glContext + 0x355c);
              goto convertFloatParamToInt;
            }
          }
          else if (pname == 0x2201) {
            texUnitState = glContext + activeTexUnit * 0x7c;
            *params = (int)(*(float *)(texUnitState + 0x3524) * FLOAT_00108e94 - FLOAT_00108e90);
            params[1] = (int)(*(float *)(texUnitState + 0x3528) * float2147483520 - colorBiasThenAlpha);
            params[2] = (int)(*(float *)(texUnitState + 0x352c) * float2147483520 - colorBiasThenAlpha);
            colorBiasThenAlpha = *(float *)(texUnitState + 0x3530) * float2147483520 - colorBiasThenAlpha;
            goto storeAlphaComponent;
          }
        }
        else {
          if (pname == 0x8573) {
            floatParamValue = *(float *)(activeTexUnit * 0x7c + glContext + 0x3558);
            goto convertFloatParamToInt;
          }
          if (pname < 0x8573) {
            intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x353e);
            goto storeIntParam;
          }
          if (pname == 0x8580) {
            intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3540);
            goto storeIntParam;
          }
          if (pname == 0x8581) {
            intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3542);
            goto storeIntParam;
          }
        }
      }
      else {
        if (pname == 0x8591) {
          intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x354e);
          goto storeIntParam;
        }
        if (pname < 0x8592) {
          if (pname == 0x8589) {
            intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3548);
            goto storeIntParam;
          }
          if (pname < 0x858a) {
            if (pname == 0x8588) {
              intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3546);
              goto storeIntParam;
            }
          }
          else {
            if (pname == 0x858a) {
              intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x354a);
              goto storeIntParam;
            }
            if (pname == 0x8590) {
              intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x354c);
              goto storeIntParam;
            }
          }
        }
        else {
          if (pname == 0x8598) {
            intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3552);
            goto storeIntParam;
          }
          if (pname < 0x8599) {
            if (pname == 0x8592) {
              intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3550);
              goto storeIntParam;
            }
          }
          else {
            if (pname == 0x8599) {
              intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3554);
              goto storeIntParam;
            }
            if (pname == 0x859a) {
              intParamValue = (uint)*(ushort *)(activeTexUnit * 0x7c + glContext + 0x3556);
              goto storeIntParam;
            }
          }
        }
      }
    }
    else if ((target == 0x8500) && (pname == 0x8501)) {
      floatParamValue = *(float *)(activeTexUnit * 0x7c + glContext + 0x3560);
      goto convertFloatParamToInt;
    }
switchD_0009b2a8_caseD_86da:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  texUnitState = glContext + activeTexUnit * 0x7c;
  switch(pname) {
  case 0x86d9:
    intParamValue = (uint)(ushort)*params;
    *(ushort *)(texUnitState + 0x356c) = (ushort)*params;
    break;
  default:
    goto switchD_0009b2a8_caseD_86da;
  case 0x86dd:
    intParamValue = 1;
    break;
  case 0x86df:
    intParamValue = (uint)*(ushort *)(texUnitState + 0x3564);
    break;
  case 0x86e0:
    *params = (uint)*(ushort *)(texUnitState + 0x3570);
    params[1] = (uint)*(ushort *)(texUnitState + 0x3572);
    params[2] = (uint)*(ushort *)(texUnitState + 0x3574);
    params[3] = (uint)*(ushort *)(texUnitState + 0x3576);
    return;
  case 0x86e1:
    *params = (int)*(float *)(texUnitState + 0x3588);
    params[1] = (int)*(float *)(texUnitState + 0x358c);
    params[2] = (int)*(float *)(texUnitState + 0x3590);
    colorBiasThenAlpha = *(float *)(texUnitState + 0x3594);
storeAlphaComponent:
    params[3] = (int)colorBiasThenAlpha;
    return;
  case 0x86e2:
    floatParamValue = *(float *)(texUnitState + 0x3598);
    goto convertFloatParamToInt;
  case 0x86e3:
    floatParamValue = *(float *)(texUnitState + 0x359c);
convertFloatParamToInt:
    intParamValue = (uint)(int)floatParamValue;
    break;
  case 0x86e4:
    intParamValue = (uint)*(ushort *)(texUnitState + 0x356a);
    break;
  case 0x86e5:
    *params = (int)*(float *)(texUnitState + 0x357c);
    params[1] = (int)*(float *)(texUnitState + 0x3580);
    params[2] = (int)*(float *)(texUnitState + 0x3584);
    return;
  }
storeIntParam:
  *params = intParamValue;
  return;
}

/* _glTexGen_ListExec @ 0x9b734 (64 bytes) */
int _glTexGen_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glTexGen_Exec)(glContext,*listRecord,listRecord[1],(double)GH_U2F((unsigned int)(listRecord[2])),(double)GH_U2F((unsigned int)(listRecord[3])),
                 (double)GH_U2F((unsigned int)(listRecord[4])),(double)GH_U2F((unsigned int)(listRecord[5])));
  return 0x18;
}

/* _glTexGen_Comp @ 0x9b774 (144 bytes) */
double _glTexGen_Comp(undefined4 glContext,undefined4 coord,uint pname,float paramElem0,float paramElem1,float paramElem2,float paramElem3)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glTexGen_ListExec_001103e0,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = coord;
    listRecord[1] = pname;
    if (pname == 0x2500) {
      listRecord[2] = (float)paramElem0;
    }
    else if ((0x24ff < pname) && (pname < 0x2503)) {
      listRecord[5] = (float)paramElem3;
      listRecord[2] = (float)paramElem0;
      listRecord[3] = (float)paramElem1;
      listRecord[4] = (float)paramElem2;
    }
  }
  return;
}

/* _glTexGen_Exec @ 0x9b804 (2380 bytes) */
void _glTexGen_Exec(int glContext,uint coord,uint pname,float paramElem0,float paramElem1,float paramElem2,float paramElem3)
{
  byte dirtyBitIndex;
  float eyePlaneY;
  float eyePlaneX;
  float eyePlaneZ;
  float eyePlaneW;
  undefined4 glErrorCode;
  int glContextPtr5424;
  int dirtyWordPtr2;
  int texGenState;
  int texGenMode;
  uint dirtyBitIndex2;
  int dirtyWordPtr;
  uint texUnit;
  
  texUnit = *(uint *)(glContext + 0x53d4);
  if ((-1 < *(short *)(glContext + 0x4a10)) || (7 < texUnit)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (coord == 0x2001) {
    if (pname != 0x2501) {
      if (pname < 0x2502) {
        if (((pname == 0x2500) && (texGenMode = (int)paramElem0, 0x23ff < texGenMode)) &&
           ((texGenMode < 0x2403 || (texGenMode - 0x8511U < 2)))) {
          *(short *)(texUnit * 0x94 + glContext + 0x3d0c) = (short)texGenMode;
          goto updateTexGenAndFinish;
        }
      }
      else if (pname == 0x2502) {
        texGenState = texUnit * 0x94 + glContext;
        *(float *)(texGenState + 0x3d10) = (float)paramElem0;
        *(float *)(texGenState + 0x3d14) = (float)paramElem1;
        *(float *)(texGenState + 0x3d18) = (float)paramElem2;
        *(float *)(texGenState + 0x3d1c) = (float)paramElem3;
        if ((*(uint *)(glContext + 0x50b0) & 0x10) != 0) {
          ((double (*)())_gleModelMatInvert)(glContext);
        }
        eyePlaneY = *(float *)(texGenState + 0x3d14);
        eyePlaneX = *(float *)(texGenState + 0x3d10);
        eyePlaneZ = *(float *)(texGenState + 0x3d18);
        eyePlaneW = *(float *)(texGenState + 0x3d1c);
        *(float *)(texGenState + 0x3d10) =
             eyePlaneW * *(float *)(glContext + 0x22f0) +
             (eyePlaneZ * *(float *)(glContext + 0x22e0) +
             (eyePlaneX * *(float *)(glContext + 0x22c0) + eyePlaneY * *(float *)(glContext + 0x22d0)));
        *(float *)(texGenState + 0x3d14) =
             eyePlaneW * *(float *)(glContext + 0x22f4) +
             (eyePlaneZ * *(float *)(glContext + 0x22e4) +
             (eyePlaneX * *(float *)(glContext + 0x22c4) + eyePlaneY * *(float *)(glContext + 0x22d4)));
        *(float *)(texGenState + 0x3d18) =
             eyePlaneW * *(float *)(glContext + 0x22f8) +
             (eyePlaneZ * *(float *)(glContext + 0x22e8) +
             (eyePlaneX * *(float *)(glContext + 0x22c8) + eyePlaneY * *(float *)(glContext + 0x22d8)));
        *(float *)(texGenState + 0x3d1c) =
             eyePlaneW * *(float *)(glContext + 0x22fc) +
             (eyePlaneZ * *(float *)(glContext + 0x22ec) +
             (eyePlaneX * *(float *)(glContext + 0x22cc) + eyePlaneY * *(float *)(glContext + 0x22dc)));
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(glContext + 0x5420) + 0x2cd);
        }
        else {
          dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x301);
        }
        dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        glContextPtr5424 = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex2 = (uint)*(byte *)(texUnit * 4 + glContextPtr5424 + 0x2cd);
        goto markTexGenDirtyBit;
      }
errorInvalidEnumIfNone:
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
storeGlErrorAndReturn:
      *(undefined4 *)(glContext + 0x7574) = glErrorCode;
      return;
    }
    texGenState = texUnit * 0x94 + glContext;
    *(float *)(texGenState + 0x3d2c) = (float)paramElem3;
    *(float *)(texGenState + 0x3d20) = (float)paramElem0;
    *(float *)(texGenState + 0x3d24) = (float)paramElem1;
    *(float *)(texGenState + 0x3d28) = (float)paramElem2;
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(glContext + 0x5420) + 0x2ed);
    }
    else {
      dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x321);
    }
    dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextPtr5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(texUnit * 4 + glContextPtr5424 + 0x2ed);
  }
  else if (coord < 0x2002) {
    if (coord != 0x2000) {
errorInvalidEnumCoord:
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x500;
      }
      goto updateTexGenAndFinish;
    }
    if (pname != 0x2501) {
      if (pname < 0x2502) {
        if (((pname == 0x2500) && (texGenMode = (int)paramElem0, 0x23ff < texGenMode)) &&
           ((texGenMode < 0x2403 || (texGenMode - 0x8511U < 2)))) {
          *(short *)(texUnit * 0x94 + glContext + 0x3ce8) = (short)texGenMode;
          goto updateTexGenAndFinish;
        }
      }
      else if (pname == 0x2502) {
        texGenState = texUnit * 0x94 + glContext;
        *(float *)(texGenState + 0x3cec) = (float)paramElem0;
        *(float *)(texGenState + 0x3cf0) = (float)paramElem1;
        *(float *)(texGenState + 0x3cf4) = (float)paramElem2;
        *(float *)(texGenState + 0x3cf8) = (float)paramElem3;
        if ((*(uint *)(glContext + 0x50b0) & 0x10) != 0) {
          ((double (*)())_gleModelMatInvert)(glContext);
        }
        eyePlaneY = *(float *)(texGenState + 0x3cf0);
        eyePlaneX = *(float *)(texGenState + 0x3cec);
        eyePlaneZ = *(float *)(texGenState + 0x3cf4);
        eyePlaneW = *(float *)(texGenState + 0x3cf8);
        *(float *)(texGenState + 0x3cec) =
             eyePlaneW * *(float *)(glContext + 0x22f0) +
             (eyePlaneZ * *(float *)(glContext + 0x22e0) +
             (eyePlaneX * *(float *)(glContext + 0x22c0) + eyePlaneY * *(float *)(glContext + 0x22d0)));
        *(float *)(texGenState + 0x3cf0) =
             eyePlaneW * *(float *)(glContext + 0x22f4) +
             (eyePlaneZ * *(float *)(glContext + 0x22e4) +
             (eyePlaneX * *(float *)(glContext + 0x22c4) + eyePlaneY * *(float *)(glContext + 0x22d4)));
        *(float *)(texGenState + 0x3cf4) =
             eyePlaneW * *(float *)(glContext + 0x22f8) +
             (eyePlaneZ * *(float *)(glContext + 0x22e8) +
             (eyePlaneX * *(float *)(glContext + 0x22c8) + eyePlaneY * *(float *)(glContext + 0x22d8)));
        *(float *)(texGenState + 0x3cf8) =
             eyePlaneW * *(float *)(glContext + 0x22fc) +
             (eyePlaneZ * *(float *)(glContext + 0x22ec) +
             (eyePlaneX * *(float *)(glContext + 0x22cc) + eyePlaneY * *(float *)(glContext + 0x22dc)));
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(glContext + 0x5420) + 0x2cc);
        }
        else {
          dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x300);
        }
        dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        glContextPtr5424 = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex2 = (uint)*(byte *)(texUnit * 4 + glContextPtr5424 + 0x2cc);
        goto markTexGenDirtyBit;
      }
      goto errorInvalidEnumIfNone;
    }
    texGenState = texUnit * 0x94 + glContext;
    *(float *)(texGenState + 0x3d08) = (float)paramElem3;
    *(float *)(texGenState + 0x3cfc) = (float)paramElem0;
    *(float *)(texGenState + 0x3d00) = (float)paramElem1;
    *(float *)(texGenState + 0x3d04) = (float)paramElem2;
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(glContext + 0x5420) + 0x2ec);
    }
    else {
      dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 800);
    }
    dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextPtr5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(texUnit * 4 + glContextPtr5424 + 0x2ec);
  }
  else if (coord == 0x2002) {
    if (pname != 0x2501) {
      if (pname < 0x2502) {
        if (((pname == 0x2500) && (texGenMode = (int)paramElem0, 0x23ff < texGenMode)) &&
           ((texGenMode < 0x2402 || (texGenMode - 0x8511U < 2)))) {
          *(short *)(texUnit * 0x94 + glContext + 0x3d30) = (short)texGenMode;
          goto updateTexGenAndFinish;
        }
      }
      else if (pname == 0x2502) {
        texGenState = texUnit * 0x94 + glContext;
        *(float *)(texGenState + 0x3d34) = (float)paramElem0;
        *(float *)(texGenState + 0x3d38) = (float)paramElem1;
        *(float *)(texGenState + 0x3d3c) = (float)paramElem2;
        *(float *)(texGenState + 0x3d40) = (float)paramElem3;
        if ((*(uint *)(glContext + 0x50b0) & 0x10) != 0) {
          ((double (*)())_gleModelMatInvert)(glContext);
        }
        eyePlaneY = *(float *)(texGenState + 0x3d38);
        eyePlaneX = *(float *)(texGenState + 0x3d34);
        eyePlaneZ = *(float *)(texGenState + 0x3d3c);
        eyePlaneW = *(float *)(texGenState + 0x3d40);
        *(float *)(texGenState + 0x3d34) =
             eyePlaneW * *(float *)(glContext + 0x22f0) +
             (eyePlaneZ * *(float *)(glContext + 0x22e0) +
             (eyePlaneX * *(float *)(glContext + 0x22c0) + eyePlaneY * *(float *)(glContext + 0x22d0)));
        *(float *)(texGenState + 0x3d38) =
             eyePlaneW * *(float *)(glContext + 0x22f4) +
             (eyePlaneZ * *(float *)(glContext + 0x22e4) +
             (eyePlaneX * *(float *)(glContext + 0x22c4) + eyePlaneY * *(float *)(glContext + 0x22d4)));
        *(float *)(texGenState + 0x3d3c) =
             eyePlaneW * *(float *)(glContext + 0x22f8) +
             (eyePlaneZ * *(float *)(glContext + 0x22e8) +
             (eyePlaneX * *(float *)(glContext + 0x22c8) + eyePlaneY * *(float *)(glContext + 0x22d8)));
        *(float *)(texGenState + 0x3d40) =
             eyePlaneW * *(float *)(glContext + 0x22fc) +
             (eyePlaneZ * *(float *)(glContext + 0x22ec) +
             (eyePlaneX * *(float *)(glContext + 0x22cc) + eyePlaneY * *(float *)(glContext + 0x22dc)));
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(glContext + 0x5420) + 0x2ce);
        }
        else {
          dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x302);
        }
        dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        glContextPtr5424 = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex2 = (uint)*(byte *)(texUnit * 4 + glContextPtr5424 + 0x2ce);
        goto markTexGenDirtyBit;
      }
      goto errorInvalidEnumIfNone;
    }
    texGenState = texUnit * 0x94 + glContext;
    *(float *)(texGenState + 0x3d50) = (float)paramElem3;
    *(float *)(texGenState + 0x3d44) = (float)paramElem0;
    *(float *)(texGenState + 0x3d48) = (float)paramElem1;
    *(float *)(texGenState + 0x3d4c) = (float)paramElem2;
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(glContext + 0x5420) + 0x2ee);
    }
    else {
      dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x322);
    }
    dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextPtr5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(texUnit * 4 + glContextPtr5424 + 0x2ee);
  }
  else {
    if (coord != 0x2003) goto errorInvalidEnumCoord;
    if (pname != 0x2501) {
      if (pname < 0x2502) {
        if ((pname == 0x2500) && ((int)paramElem0 - 0x2400U < 2)) {
          *(short *)(texUnit * 0x94 + glContext + 0x3d54) = (short)(int)paramElem0;
          goto updateTexGenAndFinish;
        }
      }
      else if (pname == 0x2502) {
        texGenState = texUnit * 0x94 + glContext;
        *(float *)(texGenState + 0x3d58) = (float)paramElem0;
        *(float *)(texGenState + 0x3d5c) = (float)paramElem1;
        *(float *)(texGenState + 0x3d60) = (float)paramElem2;
        *(float *)(texGenState + 0x3d64) = (float)paramElem3;
        if ((*(uint *)(glContext + 0x50b0) & 0x10) != 0) {
          ((double (*)())_gleModelMatInvert)(glContext);
        }
        eyePlaneY = *(float *)(texGenState + 0x3d5c);
        eyePlaneX = *(float *)(texGenState + 0x3d58);
        eyePlaneZ = *(float *)(texGenState + 0x3d60);
        eyePlaneW = *(float *)(texGenState + 0x3d64);
        *(float *)(texGenState + 0x3d58) =
             eyePlaneW * *(float *)(glContext + 0x22f0) +
             (eyePlaneZ * *(float *)(glContext + 0x22e0) +
             (eyePlaneX * *(float *)(glContext + 0x22c0) + eyePlaneY * *(float *)(glContext + 0x22d0)));
        *(float *)(texGenState + 0x3d5c) =
             eyePlaneW * *(float *)(glContext + 0x22f4) +
             (eyePlaneZ * *(float *)(glContext + 0x22e4) +
             (eyePlaneX * *(float *)(glContext + 0x22c4) + eyePlaneY * *(float *)(glContext + 0x22d4)));
        *(float *)(texGenState + 0x3d60) =
             eyePlaneW * *(float *)(glContext + 0x22f8) +
             (eyePlaneZ * *(float *)(glContext + 0x22e8) +
             (eyePlaneX * *(float *)(glContext + 0x22c8) + eyePlaneY * *(float *)(glContext + 0x22d8)));
        *(float *)(texGenState + 0x3d64) =
             eyePlaneW * *(float *)(glContext + 0x22fc) +
             (eyePlaneZ * *(float *)(glContext + 0x22ec) +
             (eyePlaneX * *(float *)(glContext + 0x22cc) + eyePlaneY * *(float *)(glContext + 0x22dc)));
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(glContext + 0x5420) + 0x2cf);
        }
        else {
          dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x303);
        }
        dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        glContextPtr5424 = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex2 = (uint)*(byte *)(texUnit * 4 + glContextPtr5424 + 0x2cf);
        goto markTexGenDirtyBit;
      }
      goto errorInvalidEnumIfNone;
    }
    texGenState = texUnit * 0x94 + glContext;
    *(float *)(texGenState + 0x3d74) = (float)paramElem3;
    *(float *)(texGenState + 0x3d68) = (float)paramElem0;
    *(float *)(texGenState + 0x3d6c) = (float)paramElem1;
    *(float *)(texGenState + 0x3d70) = (float)paramElem2;
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(glContext + 0x5420) + 0x2ef);
    }
    else {
      dirtyBitIndex = *(byte *)(texUnit * 4 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x323);
    }
    dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextPtr5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(texUnit * 4 + glContextPtr5424 + 0x2ef);
  }
markTexGenDirtyBit:
  dirtyWordPtr2 = (dirtyBitIndex2 >> 3 & 0x1c) + glContext;
  *(uint *)(dirtyWordPtr2 + 0x348) = *(uint *)(dirtyWordPtr2 + 0x348) | 1 << (dirtyBitIndex2 & 0x1f);
updateTexGenAndFinish:
  _gleUpdateTextureCoordGen(glContext);
  if (pname == 0x2500) {
    _gleSelectVertexSubmitFunc(glContext);
  }
  *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 0x10000 << (texUnit & 0x3f);
  return;
}

/* _glTexGend_Comp @ 0x9c150 (40 bytes) */
void _glTexGend_Comp(undefined4 glContext,undefined4 coord,undefined4 pname,double param)
{
  double zeroComponent;
  
  zeroComponent = (double)FLOAT_00108e50;
  ((double (*)())_glTexGen_Comp)(glContext,coord,pname,(double)(float)param,zeroComponent,zeroComponent,zeroComponent);
  return;
}

/* _glTexGend_Exec @ 0x9c178 (40 bytes) */
void _glTexGend_Exec(undefined4 glContext,undefined4 coord,undefined4 pname,double param)
{
  double zero;
  
  zero = (double)FLOAT_00108e50;
  ((void (*)())_glTexGen_Exec)(glContext,coord,pname,(double)(float)param,zero,zero,zero);
  return;
}

/* _glTexGend_CompExec @ 0x9c1a0 (80 bytes) */
void _glTexGend_CompExec(undefined4 glContext,undefined4 coord,undefined4 pname,double param)
{
  ((void (*)())_glTexGend_Comp)(glContext,coord,pname,param);
  ((void (*)())_glTexGend_Exec)(glContext,coord,pname,param);
  return;
}

/* _glTexGendv_Comp @ 0x9c1f0 (36 bytes) */
void _glTexGendv_Comp(glContext, coord, pname, params)
  undefined4 glContext;
  undefined4 coord;
  undefined4 pname;
  double *params;
{
  ((double (*)())_glTexGen_Comp)(glContext,coord,pname,(double)(float)*params,(double)(float)params[1],
                 (double)(float)params[2],(double)(float)params[3]);
  return;
}

/* _glTexGendv_CompExec @ 0x9c238 (108 bytes) */
void _glTexGendv_CompExec(glContext, coord, pname, params)
  undefined4 glContext;
  undefined4 coord;
  undefined4 pname;
  double *params;
{
  ((void (*)())_glTexGendv_Comp)(glContext,coord,pname,params);
  ((void (*)())_glTexGen_Exec)(glContext,coord,pname,(double)(float)*params,(double)(float)params[1],
                 (double)(float)params[2],(double)(float)params[3]);
  return;
}

/* _glTexGenf_Comp @ 0x9c280 (36 bytes) */
void _glTexGenf_Comp(undefined4 glContext,undefined4 coord,undefined4 pname,float param)
{
  double zeroFloat;
  
  zeroFloat = (double)FLOAT_00108e50;
  ((double (*)())_glTexGen_Comp)(glContext,coord,pname,param,zeroFloat,zeroFloat,zeroFloat);
  return;
}

/* _glTexGenf_Exec @ 0x9c2a4 (36 bytes) */
void _glTexGenf_Exec(undefined4 glContext,undefined4 coord,undefined4 pname,float param)
{
  double zeroComponent;
  
  zeroComponent = (double)FLOAT_00108e50;
  ((void (*)())_glTexGen_Exec)(glContext,coord,pname,param,zeroComponent,zeroComponent,zeroComponent);
  return;
}

/* _glTexGenf_CompExec @ 0x9c2c8 (80 bytes) */
void _glTexGenf_CompExec(undefined4 glContext,undefined4 coord,undefined4 pname,float param)
{
  ((void (*)())_glTexGenf_Comp)(glContext,coord,pname,param);
  ((void (*)())_glTexGenf_Exec)(glContext,coord,pname,param);
  return;
}

/* _glTexGenfv_Comp @ 0x9c318 (20 bytes) */
void _glTexGenfv_Comp(glContext, coord, pname, params)
  undefined4 glContext;
  undefined4 coord;
  undefined4 pname;
  float *params;
{
  ((double (*)())_glTexGen_Comp)(glContext,coord,pname,(double)*params,(double)params[1],(double)params[2],
                 (double)params[3]);
  return;
}

/* _glTexGenfv_CompExec @ 0x9c340 (92 bytes) */
void _glTexGenfv_CompExec(glContext, coord, pname, params)
  undefined4 glContext;
  undefined4 coord;
  undefined4 pname;
  float *params;
{
  ((void (*)())_glTexGenfv_Comp)(glContext,coord,pname,params);
  ((void (*)())_glTexGen_Exec)(glContext,coord,pname,(double)*params,(double)params[1],(double)params[2],
                 (double)params[3]);
  return;
}

/* _glTexGeni_Comp @ 0x9c388 (100 bytes) */
double _glTexGeni_Comp(undefined4 glContext,undefined4 coord,undefined4 pname,uint param)
{
  double zeroFloatThenCalleeResult;
  
  zeroFloatThenCalleeResult = (double)FLOAT_00108e50;
  zeroFloatThenCalleeResult = (double)((double (*)())_glTexGen_Comp)(glContext,coord,pname,
                                 (double)(float)((double)CONCAT44(0x43300000,param ^ 0x80000000) -
                                                DOUBLE_00108d58),zeroFloatThenCalleeResult,zeroFloatThenCalleeResult,zeroFloatThenCalleeResult);
  return zeroFloatThenCalleeResult;
}

/* _glTexGeni_Exec @ 0x9c3ec (100 bytes) */
void _glTexGeni_Exec(glContext, coord, pname, param)
  undefined4 glContext;
  undefined4 coord;
  undefined4 pname;
  uint param;
{
  double zero;
  
  zero = (double)FLOAT_00108e50;
  ((void (*)())_glTexGen_Exec)(glContext,coord,pname,
                 (double)(float)((double)CONCAT44(0x43300000,param ^ 0x80000000) - DOUBLE_00108d58
                                ),zero,zero,zero);
  return;
}

/* _glTexGeni_CompExec @ 0x9c450 (72 bytes) */
void _glTexGeni_CompExec(glContext, coord, pname, param)
  undefined4 glContext;
  undefined4 coord;
  undefined4 pname;
  undefined4 param;
{
  ((double (*)())_glTexGeni_Comp)(glContext,coord,pname,param);
  ((void (*)())_glTexGeni_Exec)(glContext,coord,pname,param);
  return;
}

/* _glTexGeniv_Comp @ 0x9c498 (160 bytes) */
double _glTexGeniv_Comp(undefined4 glContext,undefined4 coord,undefined4 pname,uint *params)
{
  double texGenResult;
  
  texGenResult = (double)((double (*)())_glTexGen_Comp)(glContext,coord,pname,
                                 (double)(float)((double)CONCAT44(0x43300000,*params ^ 0x80000000)
                                                - DOUBLE_00108d58),
                                 (double)(float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000
                                                                 ) - DOUBLE_00108d58),
                                 (double)(float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000
                                                                 ) - DOUBLE_00108d58),
                                 (double)(float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000
                                                                 ) - DOUBLE_00108d58));
  return texGenResult;
}

/* _glTexGeniv_Exec @ 0x9c538 (160 bytes) */
void _glTexGeniv_Exec(glContext, coord, pname, params)
  undefined4 glContext;
  undefined4 coord;
  undefined4 pname;
  uint *params;
{
  ((void (*)())_glTexGen_Exec)(glContext,coord,pname,
                 (double)(float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) -
                                DOUBLE_00108d58),
                 (double)(float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) -
                                DOUBLE_00108d58),
                 (double)(float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) -
                                DOUBLE_00108d58),
                 (double)(float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) -
                                DOUBLE_00108d58));
  return;
}

/* _glTexGeniv_CompExec @ 0x9c5d8 (72 bytes) */
void _glTexGeniv_CompExec(glContext, coord, pname, params)
  undefined4 glContext;
  undefined4 coord;
  undefined4 pname;
  undefined4 params;
{
  ((double (*)())_glTexGeniv_Comp)(glContext,coord,pname,params);
  ((void (*)())_glTexGeniv_Exec)(glContext,coord,pname,params);
  return;
}

/* _glGetTexGendv_Exec @ 0x9c620 (632 bytes) */
void _glGetTexGendv_Exec(glContext, coord, pname, params)
  int glContext;
  uint coord;
  uint pname;
  double *params;
{
  undefined4 glErrorCode;
  uint texUnitThenMode;
  int planeBase;
  float planeW;
  
  texUnitThenMode = *(uint *)(glContext + 0x53d4);
  if ((-1 < *(short *)(glContext + 0x4a10)) || (7 < texUnitThenMode)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (coord == 0x2001) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d10;
copyEyePlaneT:
      *params = (double)*(float *)(planeBase + 0x10);
      params[1] = (double)*(float *)(planeBase + 0x14);
      params[2] = (double)*(float *)(planeBase + 0x18);
      planeW = (double)*(float *)(planeBase + 0x1c);
storePlaneW:
      params[3] = (double)planeW;
      return;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d0c);
        goto storeModeAsDouble;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d00;
      goto copyEyePlaneT;
    }
  }
  else if (coord < 0x2002) {
    if (coord == 0x2000) {
      if (pname == 0x2501) {
        planeBase = texUnitThenMode * 0x94 + glContext + 0x3cf0;
copyPlaneS:
        *params = (double)*(float *)(planeBase + 0xc);
        params[1] = (double)*(float *)(planeBase + 0x10);
        params[2] = (double)*(float *)(planeBase + 0x14);
        planeW = (double)*(float *)(planeBase + 0x18);
        goto storePlaneW;
      }
      if (pname < 0x2502) {
        if (pname == 0x2500) {
          texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3ce8);
          goto storeModeAsDouble;
        }
      }
      else if (pname == 0x2502) {
        planeBase = texUnitThenMode * 0x94 + glContext + 0x3ce0;
        goto copyPlaneS;
      }
    }
  }
  else if (coord == 0x2002) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d30;
copyPlaneR:
      *params = (double)*(float *)(planeBase + 0x14);
      params[1] = (double)*(float *)(planeBase + 0x18);
      params[2] = (double)*(float *)(planeBase + 0x1c);
      planeW = (double)*(float *)(planeBase + 0x20);
      goto storePlaneW;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d30);
storeModeAsDouble:
        *params = (double)CONCAT44(0x43300000,texUnitThenMode) - DOUBLE_00108d70;
        return;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d20;
      goto copyPlaneR;
    }
  }
  else if (coord == 0x2003) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d50;
copyPlaneQ:
      *params = (double)*(float *)(planeBase + 0x18);
      params[1] = (double)*(float *)(planeBase + 0x1c);
      params[2] = (double)*(float *)(planeBase + 0x20);
      planeW = (double)*(float *)(planeBase + 0x24);
      goto storePlaneW;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d54);
        goto storeModeAsDouble;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d40;
      goto copyPlaneQ;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x500;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetTexGenfv_Exec @ 0x9c898 (620 bytes) */
void _glGetTexGenfv_Exec(int glContext,uint coord,uint pname,float *params)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12; double unusedFloatArg13;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float planeW;
  undefined4 glErrorCode;
  uint texUnitThenMode;
  int planeBase;
  
  texUnitThenMode = *(uint *)(glContext + 0x53d4);
  if ((-1 < *(short *)(glContext + 0x4a10)) || (7 < texUnitThenMode)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (coord == 0x2001) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d10;
copyPlaneT:
      *params = *(float *)(planeBase + 0x10);
      params[1] = *(float *)(planeBase + 0x14);
      params[2] = *(float *)(planeBase + 0x18);
      planeW = *(float *)(planeBase + 0x1c);
storePlaneW:
      params[3] = planeW;
      return;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d0c);
        goto storeModeAsFloat;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d00;
      goto copyPlaneT;
    }
  }
  else if (coord < 0x2002) {
    if (coord == 0x2000) {
      if (pname == 0x2501) {
        planeBase = texUnitThenMode * 0x94 + glContext + 0x3cf0;
copyPlaneS:
        *params = *(float *)(planeBase + 0xc);
        params[1] = *(float *)(planeBase + 0x10);
        params[2] = *(float *)(planeBase + 0x14);
        planeW = *(float *)(planeBase + 0x18);
        goto storePlaneW;
      }
      if (pname < 0x2502) {
        if (pname == 0x2500) {
          texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3ce8);
          goto storeModeAsFloat;
        }
      }
      else if (pname == 0x2502) {
        planeBase = texUnitThenMode * 0x94 + glContext + 0x3ce0;
        goto copyPlaneS;
      }
    }
  }
  else if (coord == 0x2002) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d30;
copyPlaneR:
      *params = *(float *)(planeBase + 0x14);
      params[1] = *(float *)(planeBase + 0x18);
      params[2] = *(float *)(planeBase + 0x1c);
      planeW = *(float *)(planeBase + 0x20);
      goto storePlaneW;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d30);
storeModeAsFloat:
        *params = GH_U2F((unsigned int)((texUnitThenMode | 0x4b000000))) - 8388608.0;
        return;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d20;
      goto copyPlaneR;
    }
  }
  else if (coord == 0x2003) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d50;
copyPlaneQ:
      *params = *(float *)(planeBase + 0x18);
      params[1] = *(float *)(planeBase + 0x1c);
      params[2] = *(float *)(planeBase + 0x20);
      planeW = *(float *)(planeBase + 0x24);
      goto storePlaneW;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d54);
        goto storeModeAsFloat;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d40;
      goto copyPlaneQ;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x500;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetTexGeniv_Exec @ 0x9cb04 (744 bytes) */
void _glGetTexGeniv_Exec(glContext, coord, pname, params)
  int glContext;
  uint coord;
  uint pname;
  uint *params;
{
  float planeW;
  undefined4 glErrorCode;
  uint texUnitThenMode;
  int planeBase;
  
  texUnitThenMode = *(uint *)(glContext + 0x53d4);
  if ((-1 < *(short *)(glContext + 0x4a10)) || (7 < texUnitThenMode)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (coord == 0x2001) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d10;
copyPlaneT:
      *params = (int)*(float *)(planeBase + 0x10);
      params[1] = (int)*(float *)(planeBase + 0x14);
      params[2] = (int)*(float *)(planeBase + 0x18);
      planeW = *(float *)(planeBase + 0x1c);
storePlaneW:
      params[3] = (int)planeW;
      return;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d0c);
        goto storeModeAsInt;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d00;
      goto copyPlaneT;
    }
  }
  else if (coord < 0x2002) {
    if (coord == 0x2000) {
      if (pname == 0x2501) {
        planeBase = texUnitThenMode * 0x94 + glContext + 0x3cf0;
copyPlaneS:
        *params = (int)*(float *)(planeBase + 0xc);
        params[1] = (int)*(float *)(planeBase + 0x10);
        params[2] = (int)*(float *)(planeBase + 0x14);
        planeW = *(float *)(planeBase + 0x18);
        goto storePlaneW;
      }
      if (pname < 0x2502) {
        if (pname == 0x2500) {
          texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3ce8);
          goto storeModeAsInt;
        }
      }
      else if (pname == 0x2502) {
        planeBase = texUnitThenMode * 0x94 + glContext + 0x3ce0;
        goto copyPlaneS;
      }
    }
  }
  else if (coord == 0x2002) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d30;
copyPlaneR:
      *params = (int)*(float *)(planeBase + 0x14);
      params[1] = (int)*(float *)(planeBase + 0x18);
      params[2] = (int)*(float *)(planeBase + 0x1c);
      planeW = *(float *)(planeBase + 0x20);
      goto storePlaneW;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d30);
storeModeAsInt:
        *params = texUnitThenMode;
        return;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d20;
      goto copyPlaneR;
    }
  }
  else if (coord == 0x2003) {
    if (pname == 0x2501) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d50;
copyPlaneQ:
      *params = (int)*(float *)(planeBase + 0x18);
      params[1] = (int)*(float *)(planeBase + 0x1c);
      params[2] = (int)*(float *)(planeBase + 0x20);
      planeW = *(float *)(planeBase + 0x24);
      goto storePlaneW;
    }
    if (pname < 0x2502) {
      if (pname == 0x2500) {
        texUnitThenMode = (uint)*(ushort *)(texUnitThenMode * 0x94 + glContext + 0x3d54);
        goto storeModeAsInt;
      }
    }
    else if (pname == 0x2502) {
      planeBase = texUnitThenMode * 0x94 + glContext + 0x3d40;
      goto copyPlaneQ;
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x500;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glCopyTexImage1D_ListExec @ 0x9cdec (68 bytes) */
undefined4 _glCopyTexImage1D_ListExec(undefined4 glContext,undefined4 *listRecord,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glCopyTexImage1D_Exec)(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6],
             forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0x1c;
}

/* _glCopyTexImage1D_Comp @ 0x9ce30 (124 bytes) */
int _glCopyTexImage1D_Comp(glContext, target, level, internalformat, x, y, width, border)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 border;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glCopyTexImage1D_ListExec_001103e8,0x1c);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[6] = border;
    *listRecord = target;
    listRecord[1] = level;
    listRecord[2] = internalformat;
    listRecord[3] = x;
    listRecord[4] = y;
    listRecord[5] = width;
  }
  return listRecord;
}

/* _glCopyTexImage1D_Exec @ 0x9ceac (1592 bytes) */
void _glCopyTexImage1D_Exec(int glContext,undefined4 target,uint level,undefined4 internalformat,undefined4 x,undefined4 y,undefined4 width,undefined4 border,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  char rendererInfoByte79;
  ushort textureTargetBits;
  undefined4 internalformatCopy;
  undefined4 glErrorCode;
  int *srcCursor;
  byte levelFlags;
  int createLevelThenCopyCallbackResult;
  int dirtyBitArrayWord;
  int levelRecordCursor;
  int levelRecordBase;
  int framebufferObject;
  undefined4 xCopy;
  undefined4 yCopy;
  int textureObject;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint levelCopy;
  uint nextLevel;
  uint dispatchFlags;
  uint dirtyWord3ThenMasked;
  int *dirtyFlagWords;
  int textureLevel;
  double f1AfterCall;
  
  if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
    matrixFuncDirty = *(int *)(glContext + 0x50ac);
    levelCopy = level;
    internalformatCopy = internalformat;
    xCopy = x;
    yCopy = y;
    if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
      _gleUpdateMatrixFunc(glContext);
      forwardedFloatArg1ThenCalleeResult = f1AfterCall;
    }
    if (*(char *)(glContext + 0x4691) != '\0') {
      framebufferObject = *(int *)(glContext + 0x744c);
      dirtyFlagWords = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,levelCopy,internalformatCopy,xCopy,yCopy,matrixFuncDirty,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
                   forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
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
        dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
        if ((dirtyWord3ThenMasked & 0x15555) != 0) {
          if (*(char *)(glContext + 0x2e54) != '\0') {
            _gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
          }
          if (*(char *)(glContext + 0x3094) != '\0') {
            _gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
          }
          goto loadChangeWord3NoPending;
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
            if (*(char *)(glContext + 0x759d) == '\0') {
              if (*(int *)(glContext + 0x7574) != 0) {
                return;
              }
              glErrorCode = 0x506;
              goto storeGlErrorAndReturn;
            }
          }
        }
        else {
          _gleSwitchToNonRevertRenderer(glContext);
        }
        remaining = 0x13;
        do {
          *dirtyFlagWords = 0;
          dirtyFlagWords = dirtyFlagWords + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
      }
    }
  }
  if (*(short *)(glContext + 0x4a10) < 0) {
    textureObject = _gleCheckCopyTexImage1DArgs(glContext,target,level,internalformat,width,border);
    if (textureObject == 0) {
      return;
    }
    textureTargetBits = *(ushort *)(textureObject + 0x24);
    if ((textureTargetBits & 0x3c00) == 0x1000) {
releaseTexturePluginLevel:
      levelRecordBase = textureObject + level * 0x18;
      textureLevel = levelRecordBase + 0xc4;
      if ((*(byte *)(levelRecordBase + 0xcf) & 0x20) != 0) {
        _gleDeletePluginTextureLevel(glContext,textureObject,textureLevel,0,level);
        if (*(int *)(levelRecordBase + 0xd8) != 0) {
          levelFlags = *(byte *)(levelRecordBase + 0xcf);
          if ((levelFlags & 1) == 0) {
            _gleFreeTextureLevel(glContext,textureObject,textureLevel);
            levelFlags = *(byte *)(levelRecordBase + 0xcf);
          }
          else {
            *(undefined4 *)(levelRecordBase + 0xd8) = 0;
          }
          *(byte *)(levelRecordBase + 0xcf) = levelFlags & 0xef;
        }
        *(byte *)(levelRecordBase + 0xcf) = *(byte *)(levelRecordBase + 0xcf) & 0xdf;
      }
      createLevelThenCopyCallbackResult = _gleCreateTextureLevel
                        (glContext,textureObject,textureLevel,internalformat,width,1,1,border,0x1908,0x1401,0,0);
      if (createLevelThenCopyCallbackResult != 0) {
        _gleCreatePluginTextureLevel(glContext,textureObject,textureLevel,0,level,internalformat);
        if ((((int)(uint)*(byte *)(textureObject + 0x8d) <= (int)level) &&
            ((int)level <= (int)(uint)*(byte *)(textureObject + 0x8f))) &&
           (((*(ushort *)(textureObject + 0x94) >> (level & 0x3f) & 1) != 0 &&
            (createLevelThenCopyCallbackResult = (**(code **)(glContext + 0x470c))
                               (*(undefined4 *)(glContext + 0x4688),
                                *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),0,
                                level,0,0,0,x,y,width,border), createLevelThenCopyCallbackResult != 0)))) {
          *(undefined4 *)(textureObject + 0x20) =
               *(undefined4 *)
                ((uint)*(byte *)(glContext + 0x85a8) * 4 + *(int *)(glContext + 0x5148) + 0x8054);
          *(byte *)(levelRecordBase + 0xcf) = *(byte *)(levelRecordBase + 0xcf) | 0x40;
          if ((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) {
            return;
          }
          if ((int)*(short *)(textureObject + 0x60) != level) {
            return;
          }
          nextLevel = level + 1;
          if ((int)(uint)*(byte *)(textureObject + 0x83) < (int)nextLevel) {
            return;
          }
          levelRecordCursor = nextLevel * 0x18 + textureObject + 0xc4;
          do {
            if (*(int *)(levelRecordCursor + 0x14) != 0) {
              if (((*(byte *)(levelRecordCursor + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
                _gleFreeTextureLevel(glContext,textureObject,levelRecordCursor);
              }
              *(byte *)(levelRecordCursor + 0xb) = *(byte *)(levelRecordCursor + 0xb) & 0xef;
              *(ushort *)(textureObject + 0xa0) =
                   *(ushort *)(textureObject + 0xa0) & ~(ushort)(1 << (nextLevel & 0x3f));
            }
            nextLevel = nextLevel + 1;
            *(byte *)(levelRecordCursor + 0xb) = *(byte *)(levelRecordCursor + 0xb) | 0x40;
            levelRecordCursor = levelRecordCursor + 0x18;
          } while ((int)nextLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
          return;
        }
        levelFlags = *(byte *)(levelRecordBase + 0xcf);
        if ((levelFlags & 0x10) == 0) {
          if ((levelFlags & 0x40) == 0) {
            if (*(int *)(levelRecordBase + 0xd8) == 0) {
              _gleAllocateTextureLevel(glContext,textureObject,textureLevel);
              levelFlags = *(byte *)(levelRecordBase + 0xcf);
            }
            *(byte *)(levelRecordBase + 0xcf) = levelFlags | 0x10;
          }
          else {
            _gleUploadPluginTextureLevel
                      (glContext,textureObject,textureLevel,0,level,(uint)*(byte *)(glContext + 0x85a8));
          }
        }
        _gleModifyPluginTextureLevel(glContext,textureObject,textureLevel,0,level,0,0,0,width,1,1);
        _gleTextureImageCopy(glContext,textureLevel,internalformat,x,y,width,1);
        if ((((*(uint *)(textureObject + 0x6c) & 0x8000) != 0) &&
            ((int)*(short *)(textureObject + 0x60) == level)) &&
           (textureObject = _gleGenMipmapsToLevel(glContext,textureObject,0,level,0xf,1), textureObject != 0)) {
          return;
        }
      }
      *(uint *)(glContext + 0x314) =
           *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
      return;
    }
    if ((textureTargetBits & 0x3c00) == 0) {
      *(ushort *)(textureObject + 0x24) = textureTargetBits | 0x1000;
      goto releaseTexturePluginLevel;
    }
    if ((textureTargetBits & 0xc00) == 0) goto releaseTexturePluginLevel;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glCopyTexImage1D_CompExec @ 0x9d4e4 (104 bytes) */
void _glCopyTexImage1D_CompExec(glContext, target, level, internalformat, x, y, width, border)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 border;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glCopyTexImage1D_Comp)(glContext,target,level,internalformat,x,y,width,border);
  ((void (*)())_glCopyTexImage1D_Exec)(glContext,target,level,internalformat,x,y,width,border,forwardedFloatArg1,incomingFpr2,incomingFpr3,
             incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glCopyTexImage1D_NoopExec @ 0x9d54c (688 bytes) */
void _glCopyTexImage1D_NoopExec(int glContext,undefined4 forwardedArg2,undefined4 level,undefined4 internalformat,undefined4 x,undefined4 y,undefined4 width,undefined4 forwardedArg8,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  char rendererInfoByte79;
  int dirtyBitArrayWord;
  int *srcCursor;
  int framebufferObject;
  int remaining;
  int loopIndex;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  undefined4 incomingR9;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double updateMatrixCalleeF1;
  double f1AfterCall1;
  double dispatchCallbackF1;
  
  incomingR5 = level;
  incomingR6 = internalformat;
  incomingR7 = x;
  incomingR8 = y;
  incomingR9 = width;
  if (*(int *)(glContext + 0x50ac) != 0 ||
      (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenCalleeResult = updateMatrixCalleeF1;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    dirtyFlagWords = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,incomingR9,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
                 forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      forwardedFloatArg1ThenCalleeResult = forwardedFloatArg1ThenCalleeResult;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
      dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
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
      dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
      if ((dirtyWord3ThenMasked & 0x15555) != 0) {
        if (*(char *)(glContext + 0x2e54) != '\0') {
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto loadChangeWord3NoPending;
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
           (forwardedFloatArg1ThenCalleeResult = dispatchCallbackF1, (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0')))
        {
          if ((dispatchFlags & 4) == 0) {
            dispatchFlags = dispatchFlags & 0xfffffffe;
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
          }
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
          if (*(char *)(glContext + 0x759d) == '\0') goto errorInvalidOperationIfNone;
        }
      }
      else {
        forwardedFloatArg1ThenCalleeResult = (double)_gleSwitchToNonRevertRenderer(glContext);
      }
      remaining = 0x13;
      do {
        *dirtyFlagWords = 0;
        dirtyFlagWords = dirtyFlagWords + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
    }
  }
  if (*(char *)(glContext + 0x759d) != '\0') {
    ((void (*)())_glCopyTexImage1D_Exec)(glContext,forwardedArg2,level,internalformat,x,y,width,forwardedArg8,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,
               forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
    return;
  }
errorInvalidOperationIfNone:
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x506;
  }
  return;
}

/* _glCopyTexImage2D_ListExec @ 0x9d7fc (76 bytes) */
undefined4 _glCopyTexImage2D_ListExec(undefined4 glContext,undefined4 *listRecord,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glCopyTexImage2D_Exec)(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6],
             listRecord[7],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0x20;
}

/* _glCopyTexImage2D_Comp @ 0x9d848 (132 bytes) */
int _glCopyTexImage2D_Comp(glContext, target, level, internalformat, x, y, width, height, border)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
  undefined4 border;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glCopyTexImage2D_ListExec_001103e4,0x20);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[7] = border;
    listRecord[1] = level;
    listRecord[2] = internalformat;
    listRecord[3] = x;
    listRecord[4] = y;
    listRecord[5] = width;
    listRecord[6] = height;
  }
  return listRecord;
}

/* _glCopyTexImage2D_CompExec @ 0x9d8cc (116 bytes) */
void _glCopyTexImage2D_CompExec(glContext, target, level, internalformat, x, y, width, height, border)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
  undefined4 border;
{
  double incomingFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glCopyTexImage2D_Comp)(glContext,target,level,internalformat,x,y,width,height,border);
  ((void (*)())_glCopyTexImage2D_Exec)(glContext,target,level,internalformat,x,y,width,height,border,incomingFpr1,incomingFpr2,
             incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glCopyTexImage2D_NoopExec @ 0x9d940 (696 bytes) */
void _glCopyTexImage2D_NoopExec(int glContext,undefined4 forwardedArg2,undefined4 level,undefined4 internalformat,undefined4 x,undefined4 y,undefined4 width,undefined4 forwardedArg8,undefined4 forwardedArg9,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79IsZero;
  bool stateClean;
  char rendererInfoByte79;
  int dirtyWord;
  int *srcCursor;
  int framebufferObject;
  int remaining;
  int loopIndex;
  undefined4 forwardedLevel;
  undefined4 forwardedInternalformat;
  undefined4 forwardedX;
  undefined4 forwardedY;
  undefined4 forwardedWidth;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  
  forwardedLevel = level;
  forwardedInternalformat = internalformat;
  forwardedX = x;
  forwardedY = y;
  forwardedWidth = width;
  if (*(int *)(glContext + 0x50ac) != 0 ||
      (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenCalleeResult = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) != '\0') {
    framebufferObject = *(int *)(glContext + 0x744c);
    dirtyFlagWords = (int *)(glContext + 0x310);
    rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
    if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
      ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedLevel,forwardedInternalformat,forwardedX,forwardedY,forwardedWidth,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
                 forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      forwardedFloatArg1ThenCalleeResult = forwardedFloatArg1ThenCalleeResult;
    }
    if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
      dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
    }
    else {
      loopIndex = 0;
      srcCursor = (int *)(glContext + 0x324);
      do {
        dirtyWord = *srcCursor;
        srcCursor = srcCursor + 1;
        if (dirtyWord != 0) {
          *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
          break;
        }
        loopIndex = loopIndex + 1;
      } while (loopIndex < 9);
      dirtyWord3ThenMasked = *(uint *)(glContext + 0x31c);
      if ((dirtyWord3ThenMasked & 0x15555) != 0) {
        if (*(char *)(glContext + 0x2e54) != '\0') {
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
        }
        if (*(char *)(glContext + 0x3094) != '\0') {
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
        }
        goto loadChangeWord3NoPending;
      }
    }
    rendererInfoByte79IsZero = rendererInfoByte79 == '\0';
    if (rendererInfoByte79IsZero) {
      dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
    }
    else {
      dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
    }
    if (rendererInfoByte79IsZero) {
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
           (forwardedFloatArg1ThenCalleeResult = f1AfterCall2, (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0')))
        {
          if ((dispatchFlags & 4) == 0) {
            dispatchFlags = dispatchFlags & 0xfffffffe;
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
          }
          forwardedFloatArg1ThenCalleeResult = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
          if (*(char *)(glContext + 0x759d) == '\0') goto errorInvalidOperationIfNone;
        }
      }
      else {
        forwardedFloatArg1ThenCalleeResult = (double)_gleSwitchToNonRevertRenderer(glContext);
      }
      remaining = 0x13;
      do {
        *dirtyFlagWords = 0;
        dirtyFlagWords = dirtyFlagWords + 1;
        remaining = remaining + -1;
      } while (remaining != 0);
    }
  }
  if (*(char *)(glContext + 0x759d) != '\0') {
    ((void (*)())_glCopyTexImage2D_Exec)(glContext,forwardedArg2,level,internalformat,x,y,width,forwardedArg8,forwardedArg9,forwardedFloatArg1ThenCalleeResult,
               forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
    return;
  }
errorInvalidOperationIfNone:
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x506;
  }
  return;
}

