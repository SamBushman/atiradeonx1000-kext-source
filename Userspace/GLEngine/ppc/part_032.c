#include "decls.h"

/* _glGetTexLevelParameterfv_Exec_body @ 0x9dbfc (1068 bytes) */
void _glGetTexLevelParameterfv_Exec_body(glContext, target, level, pname, params)
  int glContext;
  int target;
  uint level;
  undefined *pname;
  float *params;
{
  bool rendererByte79IsZero;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  uint faceIndex;
  int levelRecord;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  int *srcCursor;
  int textureObject;
  int dirtyWord;
  int framebufferObject;
  undefined *forwardedPname;
  float *forwardedParams;
  undefined4 incomingR8;
  uint forwardedLevel;
  uint dispatchFlags;
  uint dirtyWord3ThenMasked;
  int *dirtyFlagWords;
  double f1AfterCall;
  double f1AfterCall1;
  double lastCalleeF1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  uint queryResult [5];
  
  forwardedLevel = level;
  forwardedPname = pname;
  forwardedParams = params;
  textureObject = _gleLookUpTexture(glContext,target);
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (textureObject == 0) goto errorInvalidEnumPname;
  if (0xe < level) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
    goto storeGlErrorAndReturn;
  }
  faceIndex = target - 0x8515;
  if (5 < faceIndex) {
    faceIndex = 0;
  }
  levelRecord = textureObject + faceIndex * 0x168 + level * 0x18;
  if ((undefined *)0x8061 < pname) {
    if (pname < (undefined *)0x86a2) {
      if ((undefined *)0x869f < pname) {
markResultUnknownQueryHardware:
        queryResult[0] = 0xffffffff;
        goto checkNeedsMatrixUpdate;
      }
      if (pname == (undefined *)0x8071) {
        queryResult[0] = (uint)*(ushort *)(levelRecord + 0xcc);
        goto checkNeedsMatrixUpdate;
      }
    }
    else if (pname == (undefined *)0x884a) goto markResultUnknownQueryHardware;
errorInvalidEnumPname:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  if ((undefined *)0x805b < pname) goto markResultUnknownQueryHardware;
  if (pname != ((unsigned char *)0x00001001)) {
    if (((unsigned char *)0x00001001) < pname) {
      if (pname == ((unsigned char *)0x00001003)) goto markResultUnknownQueryHardware;
      if (pname == ((unsigned char *)0x00001005)) {
        queryResult[0] = (uint)*(byte *)(levelRecord + 0xce);
        goto checkNeedsMatrixUpdate;
      }
    }
    else if (pname == (undefined *)0x1000) {
      queryResult[0] = (uint)*(ushort *)(levelRecord + 200);
      goto checkNeedsMatrixUpdate;
    }
    goto errorInvalidEnumPname;
  }
  queryResult[0] = (uint)*(ushort *)(levelRecord + 0xca);
checkNeedsMatrixUpdate:
  if ((*(ushort *)(textureObject + 0x24) & 0x100) == 0) goto queryRendererForResult;
  matrixFuncDirty = *(int *)(glContext + 0x50ac);
  lastCalleeF1 = f1AfterCall;
  if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    lastCalleeF1 = f1AfterCall1;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto queryRendererForResult;
  framebufferObject = *(int *)(glContext + 0x744c);
  dirtyFlagWords = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedLevel,forwardedPname,forwardedParams,incomingR8,matrixFuncDirty,lastCalleeF1,incomingFpr2,incomingFpr3,incomingFpr4,
               incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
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
  rendererByte79IsZero = rendererInfoByte79 == '\0';
  if (rendererByte79IsZero) {
    dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17000000;
  }
  else {
    dirtyWord3ThenMasked = dirtyWord3ThenMasked & 0x17ffffff;
  }
  if (rendererByte79IsZero) {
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
queryRendererForResult:
  if ((queryResult[0] == 0xffffffff) || ((*(ushort *)(textureObject + 0x24) & 0x100) != 0)) {
    (**(code **)(glContext + 0x479c))
              (*(undefined4 *)(glContext + 0x4688),
               *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),faceIndex,level,pname,
               queryResult);
  }
  if ((pname == ((unsigned char *)0x00001003)) && (queryResult[0] == 0)) {
    queryResult[0] = 1;
  }
  *params = (float)((double)CONCAT44(0x43300000,queryResult[0] ^ 0x80000000) - DOUBLE_00108d58);
  return;
}

/* _glTexParameterf_ListExec @ 0x9e028 (52 bytes) */
int _glTexParameterf_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glTexParameterF_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return 0x18;
}

/* _glTexParameterF_Comp @ 0x9e05c (388 bytes) */
int _glTexParameterF_Comp(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined *pname;
  undefined4 *params;
{
  undefined *pnameCandidateOrRangeOffset;
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glTexParameterf_ListExec_001103f0,0x18);
  if (listRecord == (undefined4 *)0x0) {
    return listRecord;
  }
  *listRecord = target;
  listRecord[1] = pname;
  if (pname == (undefined *)0x8191) goto recordSingleParam;
  if (pname < (undefined *)0x8192) {
    if (pname == (undefined *)0x8066) goto recordSingleParam;
    if (pname < (undefined *)0x8067) {
      if (pname == ((unsigned char *)0x00001004)) {
recordFourParams:
        listRecord[2] = *params;
        listRecord[3] = params[1];
        listRecord[4] = params[2];
        listRecord[5] = params[3];
        return listRecord;
      }
      if (pname < ((unsigned char *)0x00001004)) {
        return listRecord;
      }
      pnameCandidateOrRangeOffset = pname + -0x2800;
    }
    else {
      if (pname == (undefined *)0x80bf) goto recordSingleParam;
      if (pname < (undefined *)0x80c0) {
        pnameCandidateOrRangeOffset = (undefined *)0x8072;
        goto comparePnameToCandidate;
      }
      pnameCandidateOrRangeOffset = pname + -0x813a;
    }
    if ((undefined *)0x3 < pnameCandidateOrRangeOffset) {
      return listRecord;
    }
  }
  else {
    if (pname == (undefined *)0x85bc) goto recordSingleParam;
    if (pname < (undefined *)0x85bd) {
      if (pname == (undefined *)0x8501) goto recordSingleParam;
      if (pname < (undefined *)0x8502) {
        pnameCandidateOrRangeOffset = (undefined *)0x84fe;
      }
      else {
        pnameCandidateOrRangeOffset = (undefined *)0x85b6;
      }
    }
    else {
      if (pname < (undefined *)0x884e) {
        if (pname < (undefined *)0x884b) {
          if (pname != (undefined *)0x871a) {
            return listRecord;
          }
          goto recordFourParams;
        }
        goto recordSingleParam;
      }
      pnameCandidateOrRangeOffset = (undefined *)0x8a7f;
    }
comparePnameToCandidate:
    if (pname != pnameCandidateOrRangeOffset) {
      return listRecord;
    }
  }
recordSingleParam:
  listRecord[2] = *params;
  return listRecord;
}

/* _glTexParameterf_Comp @ 0x9e1e0 (40 bytes) */
undefined4 _glTexParameterf_Comp(undefined4 glContext,undefined4 target,undefined4 pname,float param)
{
  undefined4 listRecord;
  float fStack00000024;
  
  fStack00000024 = (float)param;
  listRecord = ((int (*)())_glTexParameterF_Comp)(glContext,target,pname,&fStack00000024);
  return listRecord;
}

/* _glTexParameterf_CompExec @ 0x9e208 (80 bytes) */
void _glTexParameterf_CompExec(undefined4 glContext,undefined4 target,undefined4 pname,float param)
{
  ((undefined4 (*)())_glTexParameterf_Comp)(glContext,target,pname,param);
  ((void (*)())_glTexParameterf_Exec)(glContext,target,pname,param);
  return;
}

/* _glTexParameterfv_CompExec @ 0x9e25c (72 bytes) */
void _glTexParameterfv_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  _glTexParameterfv_Comp(glContext,target,pname,params);
  _glTexParameterfv_Exec(glContext,target,pname,params);
  return;
}

/* _glTexParameteri_ListExec @ 0x9e2a4 (52 bytes) */
int _glTexParameteri_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glTexParameterI_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return 0x18;
}

/* _glTexParameterI_Comp @ 0x9e2d8 (388 bytes) */
int _glTexParameterI_Comp(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined *pname;
  undefined4 *params;
{
  undefined *pnameCheckValue;
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glTexParameteri_ListExec_001103ec,0x18);
  if (listRecord == (undefined4 *)0x0) {
    return listRecord;
  }
  *listRecord = target;
  listRecord[1] = pname;
  if (pname == (undefined *)0x8191) goto recordSingleParam;
  if (pname < (undefined *)0x8192) {
    if (pname == (undefined *)0x8066) goto recordSingleParam;
    if (pname < (undefined *)0x8067) {
      if (pname == ((unsigned char *)0x00001004)) {
recordFourParams:
        listRecord[2] = *params;
        listRecord[3] = params[1];
        listRecord[4] = params[2];
        listRecord[5] = params[3];
        return listRecord;
      }
      if (pname < ((unsigned char *)0x00001004)) {
        return listRecord;
      }
      pnameCheckValue = pname + -0x2800;
    }
    else {
      if (pname == (undefined *)0x80bf) goto recordSingleParam;
      if (pname < (undefined *)0x80c0) {
        pnameCheckValue = (undefined *)0x8072;
        goto comparePnameToCheckValue;
      }
      pnameCheckValue = pname + -0x813a;
    }
    if ((undefined *)0x3 < pnameCheckValue) {
      return listRecord;
    }
  }
  else {
    if (pname == (undefined *)0x85bc) goto recordSingleParam;
    if (pname < (undefined *)0x85bd) {
      if (pname == (undefined *)0x8501) goto recordSingleParam;
      if (pname < (undefined *)0x8502) {
        pnameCheckValue = (undefined *)0x84fe;
      }
      else {
        pnameCheckValue = (undefined *)0x85b6;
      }
    }
    else {
      if (pname < (undefined *)0x884e) {
        if (pname < (undefined *)0x884b) {
          if (pname != (undefined *)0x871a) {
            return listRecord;
          }
          goto recordFourParams;
        }
        goto recordSingleParam;
      }
      pnameCheckValue = (undefined *)0x8a7f;
    }
comparePnameToCheckValue:
    if (pname != pnameCheckValue) {
      return listRecord;
    }
  }
recordSingleParam:
  listRecord[2] = *params;
  return listRecord;
}

/* _glTexParameteri_Comp @ 0x9e45c (40 bytes) */
int _glTexParameteri_Comp(glContext, target, pname, param)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 param;
{
  unsigned int ghidra_home[8] = { glContext, target, pname, param, 0, 0, 0, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  undefined4 texParameterResult;
  
  (*(unsigned int *)((unsigned char *)ghidra_home + 12)) = param;
  texParameterResult = ((int (*)())_glTexParameterI_Comp)(glContext,target,pname,&(*(unsigned int *)((unsigned char *)ghidra_home + 12)));
  return texParameterResult;
}

/* _glTexParameteri_CompExec @ 0x9e484 (72 bytes) */
void _glTexParameteri_CompExec(glContext, target, pname, param)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 param;
{
  ((int (*)())_glTexParameteri_Comp)(glContext,target,pname,param);
  _glTexParameteri_Exec(glContext,target,pname,param);
  return;
}

/* _glTexParameteriv_CompExec @ 0x9e4d4 (72 bytes) */
void _glTexParameteriv_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  _glTexParameteriv_Comp(glContext,target,pname,params);
  _glTexParameteriv_Exec(glContext,target,pname,params);
  return;
}

/* _glGetTexParameterPointervAPPLE_Exec @ 0x9e51c (140 bytes) */
void _glGetTexParameterPointervAPPLE_Exec(glContext, target, pname, params)
  int glContext;
  undefined4 target;
  int pname;
  undefined4 *params;
{
  undefined4 glErrorCode;
  int textureObject;
  
  textureObject = _gleLookUpNonProxyTexture(glContext,target);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((textureObject != 0) && (pname == 0x85b8)) {
      *params = *(undefined4 *)(textureObject + 0x74);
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

/* _glTexImage1D_ListExec @ 0x9e5a8 (604 bytes) */
int _glTexImage1D_ListExec(glContext, listRecord)
  int glContext;
  undefined4 *listRecord;
{
  byte levelFlags;
  ushort objectFlags;
  int levelRecord;
  int textureObject;
  int recordSize;
  int level;
  int widthThenCreateResult;
  int textureLevel;
  
  widthThenCreateResult = listRecord[3];
  level = listRecord[1];
  recordSize = listRecord[7] + 0x20;
  textureObject = _gleCheckTexImage1DArgs
                    (glContext,*listRecord,level,listRecord[2],widthThenCreateResult,listRecord[4],listRecord[5],listRecord[6]);
  if (textureObject != 0) {
    objectFlags = *(ushort *)(textureObject + 0x24);
    if ((objectFlags & 0x3c00) != 0x1000) {
      if ((objectFlags & 0x3c00) == 0) {
        *(ushort *)(textureObject + 0x24) = objectFlags | 0x1000;
      }
      else if ((objectFlags & 0xc00) != 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return recordSize;
        }
        *(undefined4 *)(glContext + 0x7574) = 0x502;
        return recordSize;
      }
    }
    if (((*(uint *)(glContext + 0x3410) & 1) != 0) && (*(short *)(glContext + 13000) == -0x7fea)) {
      widthThenCreateResult = (widthThenCreateResult - *(int *)(glContext + 0x32d0)) + 1;
    }
    levelRecord = textureObject + level * 0x18;
    textureLevel = levelRecord + 0xc4;
    if ((*(byte *)(levelRecord + 0xcf) & 0x20) != 0) {
      _gleDeletePluginTextureLevel(glContext,textureObject,textureLevel,0,level);
      if (*(int *)(levelRecord + 0xd8) != 0) {
        levelFlags = *(byte *)(levelRecord + 0xcf);
        if ((levelFlags & 1) == 0) {
          _gleFreeTextureLevel(glContext,textureObject,textureLevel);
          levelFlags = *(byte *)(levelRecord + 0xcf);
        }
        else {
          *(undefined4 *)(levelRecord + 0xd8) = 0;
        }
        *(byte *)(levelRecord + 0xcf) = levelFlags & 0xef;
      }
      *(byte *)(levelRecord + 0xcf) = *(byte *)(levelRecord + 0xcf) & 0xdf;
    }
    widthThenCreateResult = _gleCreateTextureLevel
                      (glContext,textureObject,textureLevel,listRecord[2],widthThenCreateResult,1,1,listRecord[4],listRecord[5],listRecord[6],0,
                       listRecord + 8);
    if (widthThenCreateResult != 0) {
      _gleTextureImagePut(glContext,textureLevel,0,0,0,listRecord[3],1,1,listRecord[5],listRecord[6],1,0,listRecord + 8);
    }
    _gleCreatePluginTextureLevel(glContext,textureObject,textureLevel,0,level,listRecord[2]);
    if ((((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) || (*(short *)(textureObject + 0x60) != level)) ||
       (textureObject = _gleGenMipmapsToLevel(glContext,textureObject,0,level,0xf,1), textureObject == 0)) {
      *(uint *)(glContext + 0x314) =
           *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
    }
  }
  return recordSize;
}

/* _glTexImage1D_Comp @ 0x9e804 (664 bytes) */
int _glTexImage1D_Comp(glContext, target, level, internalformat, width, border, format, type, pixels)
  int glContext;
  int target;
  int level;
  int internalformat;
  int width;
  int border;
  uint format;
  uint type;
  int pixels;
{
  bool formatAllowedForType;
  uint alignedDataBytes;
  undefined4 glErrorCodeThenCallResult;
  int imageEndOffset;
  int glContextCopyThenBytesPerElementThenRowBytes;
  int *listRecord;
  int bufferSize;
  int pixelUnpackBuffer;
  double bytesPerElement;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  glContextCopyThenBytesPerElementThenRowBytes = glContext;
  if (pixelUnpackBuffer != 0) {
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,1,format,type,pixels);
    bufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    glContextCopyThenBytesPerElementThenRowBytes = (int)bytesPerElement;
    if (imageEndOffset <= bufferSize) {
      if (glContextCopyThenBytesPerElementThenRowBytes == 0) {
        glContextCopyThenBytesPerElementThenRowBytes = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / glContextCopyThenBytesPerElementThenRowBytes) * glContextCopyThenBytesPerElementThenRowBytes) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        pixels = pixels + *(int *)(pixelUnpackBuffer + 0x30);
        goto checkProxyTarget1D;
      }
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextCopyThenBytesPerElementThenRowBytes;
    }
    glErrorCodeThenCallResult = 0x502;
    goto storeGlErrorAndReturn;
  }
checkProxyTarget1D:
  if (target == 0x8063) {
    glErrorCodeThenCallResult = ((int (*)())_glTexImage1D_Exec)(glContext,0x8063,level,internalformat,width,border,format,type,
                               pixels);
    return glErrorCodeThenCallResult;
  }
  if (type < 0x8037) {
    if (type < 0x8033) {
      if (type != 0x1a00) {
        if (type < 0x1a01) {
          if (type - 0x1400 < 7) {
            if (format < 0x190b) {
              if (0x1902 < format) goto recordTexImage1DToList;
              goto checkColorIndexFormat;
            }
            if ((format == 0x8000) || ((0x7fff < format && (format - 0x80e0 < 2))))
            goto recordTexImage1DToList;
          }
        }
        else if (type == 0x8032) goto checkRgbFormatForPackedType;
        goto errorInvalidEnumType;
      }
checkColorIndexFormat:
      formatAllowedForType = format == 0x1900;
    }
    else {
checkRgbaFormatForPackedType:
      if (format == 0x1908) goto recordTexImage1DToList;
      formatAllowedForType = format == 0x80e1;
    }
testFormatAllowedForType:
    if (formatAllowedForType) {
recordTexImage1DToList:
      glContextCopyThenBytesPerElementThenRowBytes = _gleRowBytes(format,type,width);
      if (glContextCopyThenBytesPerElementThenRowBytes < 1) {
        return glContextCopyThenBytesPerElementThenRowBytes;
      }
      alignedDataBytes = glContextCopyThenBytesPerElementThenRowBytes + 3U & 0xfffffffc;
      listRecord = (int *)_gleAddListItem(glContext,PTR__glTexImage1D_ListExec_001103fc,alignedDataBytes + 0x20);
      if (listRecord == (int *)0x0) {
        return 0;
      }
      *listRecord = target;
      listRecord[1] = level;
      listRecord[2] = internalformat;
      listRecord[4] = border;
      listRecord[7] = alignedDataBytes;
      listRecord[3] = width;
      listRecord[5] = format;
      listRecord[6] = type;
      if (pixels == 0) {
        return (int)listRecord;
      }
      glErrorCodeThenCallResult = _gleFillImage(glContext,width,1,1,format,type,pixels,listRecord + 8);
      return glErrorCodeThenCallResult;
    }
  }
  else if (0x8361 < type) {
    if (type < 0x8365) {
checkRgbFormatForPackedType:
      formatAllowedForType = format == 0x1907;
      goto testFormatAllowedForType;
    }
    if (type < 0x8369) goto checkRgbaFormatForPackedType;
  }
errorInvalidEnumType:
  if (*(int *)(glContext + 0x7574) != 0) {
    return glContextCopyThenBytesPerElementThenRowBytes;
  }
  glErrorCodeThenCallResult = 0x500;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCodeThenCallResult;
  return glContextCopyThenBytesPerElementThenRowBytes;
}

/* _glTexImage1D_Exec @ 0x9ea9c (812 bytes) */
int _glTexImage1D_Exec(glContext, target, level, internalformat, width, border, format, type, pixels)
  int glContext;
  undefined4 target;
  int level;
  undefined4 internalformat;
  int width;
  undefined4 border;
  undefined4 format;
  undefined4 type;
  int pixels;
{
  byte levelFlags;
  ushort textureTargetBits;
  undefined4 glErrorCode;
  int levelRecordBase;
  int imageEndOffset;
  int createLevelResult;
  int effectiveWidth;
  int bytesPerElementInt;
  int pixelUnpackBuffer;
  int textureObjectThenMipmapResult;
  int levelRecord;
  int bufferSize;
  double bytesPerElement;
  
  if (-1 < *(short *)(glContext + 0x4a10)) goto errorInvalidOperation;
  if ((pixels == 0) && (*(char *)(glContext + 0x31e6) != '\0')) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
    goto storeGlErrorAndReturn;
  }
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  if (pixelUnpackBuffer == 0) {
checkTexImage1DArgs:
    textureObjectThenMipmapResult = _gleCheckTexImage1DArgs(glContext,target,level,internalformat,width,border,format,type)
    ;
    if (textureObjectThenMipmapResult == 0) {
      return;
    }
    textureTargetBits = *(ushort *)(textureObjectThenMipmapResult + 0x24);
    if ((textureTargetBits & 0x3c00) == 0x1000) {
prepareTextureLevelUpload:
      effectiveWidth = width;
      if (((*(uint *)(glContext + 0x3410) & 1) != 0) && (*(short *)(glContext + 13000) == -0x7fea)) {
        effectiveWidth = (width - *(int *)(glContext + 0x32d0)) + 1;
      }
      levelRecordBase = textureObjectThenMipmapResult + level * 0x18;
      levelRecord = levelRecordBase + 0xc4;
      if ((*(byte *)(levelRecordBase + 0xcf) & 0x20) != 0) {
        _gleDeletePluginTextureLevel(glContext,textureObjectThenMipmapResult,levelRecord,0,level);
        if (*(int *)(levelRecordBase + 0xd8) != 0) {
          levelFlags = *(byte *)(levelRecordBase + 0xcf);
          if ((levelFlags & 1) == 0) {
            _gleFreeTextureLevel(glContext,textureObjectThenMipmapResult,levelRecord);
            levelFlags = *(byte *)(levelRecordBase + 0xcf);
          }
          else {
            *(undefined4 *)(levelRecordBase + 0xd8) = 0;
          }
          *(byte *)(levelRecordBase + 0xcf) = levelFlags & 0xef;
        }
        *(byte *)(levelRecordBase + 0xcf) = *(byte *)(levelRecordBase + 0xcf) & 0xdf;
      }
      createLevelResult = _gleCreateTextureLevel
                        (glContext,textureObjectThenMipmapResult,levelRecord,internalformat,effectiveWidth,1,1,border,format,type,1,pixels);
      if ((createLevelResult != 0) && (pixels != 0)) {
        _gleTextureImagePut(glContext,levelRecord,0,0,0,width,1,1,format,type,1,glContext + 0x31cc,
                            pixels);
      }
      if ((((effectiveWidth != 0) &&
           (_gleCreatePluginTextureLevel(glContext,textureObjectThenMipmapResult,levelRecord,0,level,internalformat),
           (*(uint *)(textureObjectThenMipmapResult + 0x6c) & 0x8000) != 0)) && (*(short *)(textureObjectThenMipmapResult + 0x60) == level)) &&
         (textureObjectThenMipmapResult = _gleGenMipmapsToLevel(glContext,textureObjectThenMipmapResult,0,level,0xf,1), textureObjectThenMipmapResult != 0)) {
        return;
      }
      *(uint *)(glContext + 0x314) =
           *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
      return;
    }
    if ((textureTargetBits & 0x3c00) == 0) {
      *(ushort *)(textureObjectThenMipmapResult + 0x24) = textureTargetBits | 0x1000;
      goto prepareTextureLevelUpload;
    }
    if ((textureTargetBits & 0xc00) == 0) goto prepareTextureLevelUpload;
  }
  else {
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,1,format,type,pixels);
    bufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    bytesPerElementInt = (int)bytesPerElement;
    if (imageEndOffset <= bufferSize) {
      if (bytesPerElementInt == 0) {
        bytesPerElementInt = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / bytesPerElementInt) * bytesPerElementInt) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        pixels = pixels + *(int *)(pixelUnpackBuffer + 0x30);
        goto checkTexImage1DArgs;
      }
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

/* _glTexImage1D_CompExec @ 0x9edc8 (116 bytes) */
void _glTexImage1D_CompExec(glContext, target, level, internalformat, width, border, format, type, pixels)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 internalformat;
  undefined4 width;
  undefined4 border;
  undefined4 format;
  undefined4 type;
  undefined4 pixels;
{
  ((int (*)())_glTexImage1D_Comp)(glContext,target,level,internalformat,width,border,format,type,pixels);
  ((int (*)())_glTexImage1D_Exec)(glContext,target,level,internalformat,width,border,format,type,pixels);
  return;
}

/* _glTexImage2D_ListExec @ 0x9ee3c (704 bytes) */
int _glTexImage2D_ListExec(glContext, listRecord)
  int glContext;
  int *listRecord;
{
  byte levelFlags;
  ushort objectFlags;
  int regionOffsetX;
  int levelRecord;
  uint faceIndex;
  int textureObject;
  int regionOffsetY;
  int textureLevel;
  int recordSize;
  int level;
  int widthThenCreateResult;
  int height;
  
  widthThenCreateResult = listRecord[3];
  height = listRecord[4];
  level = listRecord[1];
  recordSize = listRecord[8] + 0x24;
  textureObject = _gleCheckTexImage2DArgs
                    (glContext,*listRecord,level,listRecord[2],widthThenCreateResult,height,listRecord[5],listRecord[6],listRecord[7]
                    );
  if (textureObject == 0) {
    return recordSize;
  }
  objectFlags = *(ushort *)(textureObject + 0x24);
  if ((objectFlags & 0x3c00) != 0x1000) {
    if ((objectFlags & 0x3c00) == 0) {
      *(ushort *)(textureObject + 0x24) = objectFlags | 0x1000;
    }
    else if ((objectFlags & 0xc00) != 0) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return recordSize;
      }
      *(undefined4 *)(glContext + 0x7574) = 0x502;
      return recordSize;
    }
  }
  if ((*(uint *)(glContext + 0x3410) & 2) == 0) {
    if (((*(uint *)(glContext + 0x3410) & 4) == 0) || (*(short *)(glContext + 0x3348) != -0x7fea))
    goto computeLevelRecordAfterRegionAdjust;
    regionOffsetY = *(int *)(glContext + 0x3354);
    regionOffsetX = *(int *)(glContext + 0x3350);
  }
  else {
    if (*(short *)(glContext + 0x3308) != -0x7fea) goto computeLevelRecordAfterRegionAdjust;
    regionOffsetY = *(int *)(glContext + 0x3314);
    regionOffsetX = *(int *)(glContext + 0x3310);
  }
  widthThenCreateResult = (widthThenCreateResult - regionOffsetX) + 1;
  height = (height - regionOffsetY) + 1;
computeLevelRecordAfterRegionAdjust:
  faceIndex = *listRecord - 0x8515;
  if (5 < faceIndex) {
    faceIndex = 0;
  }
  levelRecord = textureObject + faceIndex * 0x168 + level * 0x18;
  textureLevel = levelRecord + 0xc4;
  if ((*(byte *)(levelRecord + 0xcf) & 0x20) != 0) {
    _gleDeletePluginTextureLevel(glContext,textureObject,textureLevel,faceIndex,level);
    if (*(int *)(levelRecord + 0xd8) != 0) {
      levelFlags = *(byte *)(levelRecord + 0xcf);
      if ((levelFlags & 1) == 0) {
        _gleFreeTextureLevel(glContext,textureObject,textureLevel);
        levelFlags = *(byte *)(levelRecord + 0xcf);
      }
      else {
        *(undefined4 *)(levelRecord + 0xd8) = 0;
      }
      *(byte *)(levelRecord + 0xcf) = levelFlags & 0xef;
    }
    *(byte *)(levelRecord + 0xcf) = *(byte *)(levelRecord + 0xcf) & 0xdf;
  }
  widthThenCreateResult = _gleCreateTextureLevel
                    (glContext,textureObject,textureLevel,listRecord[2],widthThenCreateResult,height,1,listRecord[5],listRecord[6],listRecord[7],
                     0,listRecord + 9);
  if (widthThenCreateResult != 0) {
    _gleTextureImagePut(glContext,textureLevel,0,0,0,listRecord[3],listRecord[4],1,listRecord[6],listRecord[7],1,0,
                        listRecord + 9);
  }
  _gleCreatePluginTextureLevel(glContext,textureObject,textureLevel,faceIndex,level,listRecord[2]);
  if ((((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) || (*(short *)(textureObject + 0x60) != level)) ||
     (textureObject = _gleGenMipmapsToLevel(glContext,textureObject,faceIndex,level,0xf,1), textureObject == 0)) {
    *(uint *)(glContext + 0x314) =
         *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
  }
  return recordSize;
}

/* _glTexImage2D_Comp @ 0x9f0fc (744 bytes) */
int _glTexImage2D_Comp(glContext, target, level, internalformat, width, height, border, format, type, pixels)
  int glContext;
  int target;
  int level;
  int internalformat;
  int width;
  int height;
  int border;
  uint format;
  uint type;
  int pixels;
{
  bool formatMatchesType;
  undefined4 glErrorCodeThenExecResultThenFillImageResult;
  uint expectedFormatThenAlignedImageSize;
  int requiredBufferExtent;
  int glContextThenBytesPerElementThenImageSize;
  int *listRecord;
  int unpackBufferSize;
  int unpackBuffer;
  double bytesPerElementResult;
  
  unpackBuffer = *(int *)(glContext + 0x4a6c);
  glContextThenBytesPerElementThenImageSize = glContext;
  if (unpackBuffer != 0) {
    requiredBufferExtent = _gleOffsetLimitImage(glContext + 0x31cc,width,height,format,type,pixels);
    unpackBufferSize = *(int *)(unpackBuffer + 0x38);
    bytesPerElementResult = (double)((double (*)())_gleBytesPerElement)(type);
    glContextThenBytesPerElementThenImageSize = (int)bytesPerElementResult;
    if (requiredBufferExtent <= unpackBufferSize) {
      if (glContextThenBytesPerElementThenImageSize == 0) {
        glContextThenBytesPerElementThenImageSize = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / glContextThenBytesPerElementThenImageSize) * glContextThenBytesPerElementThenImageSize) {
        if (*(int *)(unpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,unpackBuffer + 0x10);
        }
        pixels = pixels + *(int *)(unpackBuffer + 0x30);
        goto checkProxyTarget2D;
      }
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextThenBytesPerElementThenImageSize;
    }
    glErrorCodeThenExecResultThenFillImageResult = 0x502;
    goto storeGlErrorAndReturn;
  }
checkProxyTarget2D:
  if (((target == 0x8064) || (target == 0x851b)) || (target == 0x84f7)) {
    glErrorCodeThenExecResultThenFillImageResult = _glTexImage2D_Exec(glContext,target,level,internalformat,width,height,border,format,
                               type,pixels);
    return glErrorCodeThenExecResultThenFillImageResult;
  }
  if (type < 0x8037) {
    if (type < 0x8033) {
      if (type != 0x1a00) {
        if (type < 0x1a01) {
          if (type - 0x1400 < 7) {
            if (format < 0x190b) {
              if (0x1902 < format) goto recordTexImage2DToList;
              goto checkColorIndexFormat;
            }
            if ((format == 0x8000) || ((0x7fff < format && (format - 0x80e0 < 2))))
            goto recordTexImage2DToList;
          }
        }
        else if (type == 0x8032) goto checkRgbFormatForPackedType;
        goto errorInvalidEnumType;
      }
checkColorIndexFormat:
      formatMatchesType = format == 0x1900;
    }
    else {
checkRgbaFormatForPackedType:
      if (format == 0x1908) goto recordTexImage2DToList;
      expectedFormatThenAlignedImageSize = 0x80e1;
compareFormatToExpected:
      formatMatchesType = format == expectedFormatThenAlignedImageSize;
    }
testFormatMatchesType:
    if (formatMatchesType) {
recordTexImage2DToList:
      glContextThenBytesPerElementThenImageSize = _gleImageSize(format,type,width,height);
      if (glContextThenBytesPerElementThenImageSize < 1) {
        return glContextThenBytesPerElementThenImageSize;
      }
      expectedFormatThenAlignedImageSize = glContextThenBytesPerElementThenImageSize + 3U & 0xfffffffc;
      listRecord = (int *)_gleAddListItem(glContext,PTR__glTexImage2D_ListExec_001103f8,expectedFormatThenAlignedImageSize + 0x24);
      if (listRecord == (int *)0x0) {
        return 0;
      }
      *listRecord = target;
      listRecord[1] = level;
      listRecord[2] = internalformat;
      listRecord[5] = border;
      listRecord[8] = expectedFormatThenAlignedImageSize;
      listRecord[3] = width;
      listRecord[4] = height;
      listRecord[6] = format;
      listRecord[7] = type;
      if (pixels == 0) {
        return (int)listRecord;
      }
      glErrorCodeThenExecResultThenFillImageResult = _gleFillImage(glContext,width,height,1,format,type,pixels,listRecord + 9);
      return glErrorCodeThenExecResultThenFillImageResult;
    }
  }
  else if (type < 0x8369) {
    if (0x8364 < type) goto checkRgbaFormatForPackedType;
    if (0x8361 < type) {
checkRgbFormatForPackedType:
      formatMatchesType = format == 0x1907;
      goto testFormatMatchesType;
    }
  }
  else if (type - 0x85ba < 2) {
    expectedFormatThenAlignedImageSize = 0x85b9;
    goto compareFormatToExpected;
  }
errorInvalidEnumType:
  if (*(int *)(glContext + 0x7574) != 0) {
    return glContextThenBytesPerElementThenImageSize;
  }
  glErrorCodeThenExecResultThenFillImageResult = 0x500;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCodeThenExecResultThenFillImageResult;
  return glContextThenBytesPerElementThenImageSize;
}

/* _glTexImage2D_FlushExec @ 0x9f3e4 (64 bytes) */
void _glTexImage2D_FlushExec(forwardedArg1, forwardedArg2, forwardedArg3, forwardedArg4, forwardedArg5, forwardedArg6, forwardedArg7, forwardedArg8, forwardedArg9, forwardedArg10)
  undefined4 forwardedArg1;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
  undefined4 forwardedArg4;
  undefined4 forwardedArg5;
  undefined4 forwardedArg6;
  undefined4 forwardedArg7;
  undefined4 forwardedArg8;
  undefined4 forwardedArg9;
  undefined4 forwardedArg10;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  _glTexImage2D_Exec(forwardedArg1,forwardedArg2,forwardedArg3,forwardedArg4,forwardedArg5,forwardedArg6,forwardedArg7,forwardedArg8,forwardedArg9,
                     forwardedArg10);
  ((void (*)())_glFlush_Exec)(forwardedArg1,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glTexImage2D_CompExec @ 0x9f424 (128 bytes) */
void _glTexImage2D_CompExec(glContext, target, level, internalformat, width, height, border, format, type, pixels)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 internalformat;
  undefined4 width;
  undefined4 height;
  undefined4 border;
  undefined4 format;
  undefined4 type;
  undefined4 pixels;
{
  ((int (*)())_glTexImage2D_Comp)(glContext,target,level,internalformat,width,height,border,format,type,
                     pixels);
  _glTexImage2D_Exec(glContext,target,level,internalformat,width,height,border,format,type,
                     pixels);
  return;
}

/* _glTexImage3D_ListExec @ 0x9f4a4 (564 bytes) */
int _glTexImage3D_ListExec(glContext, listRecord)
  int glContext;
  undefined4 *listRecord;
{
  byte levelFlags;
  ushort textureTargetBits;
  int levelRecordBase;
  int createLevelResult;
  int textureObjectThenMipmapResult;
  int recordSize;
  int level;
  int textureLevel;
  
  level = listRecord[1];
  recordSize = listRecord[9] + 0x28;
  textureObjectThenMipmapResult = _gleCheckTexImage3DArgs
                    (glContext,*listRecord,level,listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6],
                     listRecord[7],listRecord[8]);
  if (textureObjectThenMipmapResult != 0) {
    textureTargetBits = *(ushort *)(textureObjectThenMipmapResult + 0x24);
    if ((textureTargetBits & 0x3c00) != 0x1000) {
      if ((textureTargetBits & 0x3c00) == 0) {
        *(ushort *)(textureObjectThenMipmapResult + 0x24) = textureTargetBits | 0x1000;
      }
      else if ((textureTargetBits & 0xc00) != 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return recordSize;
        }
        *(undefined4 *)(glContext + 0x7574) = 0x502;
        return recordSize;
      }
    }
    levelRecordBase = textureObjectThenMipmapResult + level * 0x18;
    textureLevel = levelRecordBase + 0xc4;
    if ((*(byte *)(levelRecordBase + 0xcf) & 0x20) != 0) {
      _gleDeletePluginTextureLevel(glContext,textureObjectThenMipmapResult,textureLevel,0,level);
      if (*(int *)(levelRecordBase + 0xd8) != 0) {
        levelFlags = *(byte *)(levelRecordBase + 0xcf);
        if ((levelFlags & 1) == 0) {
          _gleFreeTextureLevel(glContext,textureObjectThenMipmapResult,textureLevel);
          levelFlags = *(byte *)(levelRecordBase + 0xcf);
        }
        else {
          *(undefined4 *)(levelRecordBase + 0xd8) = 0;
        }
        *(byte *)(levelRecordBase + 0xcf) = levelFlags & 0xef;
      }
      *(byte *)(levelRecordBase + 0xcf) = *(byte *)(levelRecordBase + 0xcf) & 0xdf;
    }
    createLevelResult = _gleCreateTextureLevel
                      (glContext,textureObjectThenMipmapResult,textureLevel,listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6],
                       listRecord[7],listRecord[8],0,listRecord + 10);
    if (createLevelResult != 0) {
      _gleTextureImagePut(glContext,textureLevel,0,0,0,listRecord[3],listRecord[4],listRecord[5],listRecord[7],listRecord[8]
                          ,0,0,listRecord + 10);
    }
    _gleCreatePluginTextureLevel(glContext,textureObjectThenMipmapResult,textureLevel,0,level,listRecord[2]);
    if ((((*(uint *)(textureObjectThenMipmapResult + 0x6c) & 0x8000) == 0) || (*(short *)(textureObjectThenMipmapResult + 0x60) != level)) ||
       (textureObjectThenMipmapResult = _gleGenMipmapsToLevel(glContext,textureObjectThenMipmapResult,0,level,0xf,1), textureObjectThenMipmapResult == 0)) {
      *(uint *)(glContext + 0x314) =
           *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
    }
  }
  return recordSize;
}

/* _glTexImage3D_Comp @ 0x9f6d8 (708 bytes) */
int _glTexImage3D_Comp(glContext, target, level, internalformat, width, height, depth, border, format, type, pixels)
  int glContext;
  int target;
  int level;
  int internalformat;
  int width;
  int height;
  int depth;
  int border;
  uint format;
  uint type;
  int pixels;
{
  bool formatTestResult;
  uint listPayloadBytes;
  int imageEndOffset;
  int glContextThenImageSizeThenElementSize;
  undefined4 texImage3DExecResult;
  undefined4 fillImageResult;
  undefined4 glErrorCode;
  int *listRecord;
  int unpackBufferSize;
  int pixelUnpackBuffer;
  double bytesPerElement;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  glContextThenImageSizeThenElementSize = glContext;
  if (pixelUnpackBuffer == 0) {
checkProxyTarget3D:
    if (target == 0x8070) {
      texImage3DExecResult = _glTexImage3D_Exec(glContext,0x8070,level,internalformat,width,height,depth,border,
                                 format,type,pixels);
      return texImage3DExecResult;
    }
    if (type < 0x8037) {
      if (0x8032 < type) {
checkRgbaFormatForPackedType:
        if (format == 0x1908) goto recordTexImage3DToList;
        formatTestResult = format == 0x80e1;
testFormatTestResult:
        if (formatTestResult) {
recordTexImage3DToList:
          glContextThenImageSizeThenElementSize = _gleImageSize(format,type,width,height);
          if (glContextThenImageSizeThenElementSize * depth < 1) {
            return glContextThenImageSizeThenElementSize;
          }
          listPayloadBytes = glContextThenImageSizeThenElementSize * depth + 3U & 0xfffffffc;
          listRecord = (int *)_gleAddListItem(glContext,PTR__glTexImage3D_ListExec_001103f4,listPayloadBytes + 0x28);
          if (listRecord == (int *)0x0) {
            return 0;
          }
          *listRecord = target;
          listRecord[1] = level;
          listRecord[2] = internalformat;
          listRecord[6] = border;
          listRecord[3] = width;
          listRecord[4] = height;
          listRecord[5] = depth;
          listRecord[7] = format;
          listRecord[8] = type;
          listRecord[9] = listPayloadBytes;
          if ((int)listPayloadBytes < 1) {
            return (int)listRecord;
          }
          if (pixels == 0) {
            return (int)listRecord;
          }
          fillImageResult = _gleFillImage(glContext,width,height,depth,format,type,pixels,
                                listRecord + 10);
          return fillImageResult;
        }
        goto errorInvalidOperationBadFormat;
      }
      if (type == 0x1a00) {
        if (format == 0x1900) goto recordTexImage3DToList;
      }
      else if (type < 0x1a01) {
        if (type - 0x1400 < 7) {
          if (0x190a < format) {
            if ((format == 0x8000) || ((0x7fff < format && (format - 0x80e0 < 2))))
            goto recordTexImage3DToList;
            goto errorInvalidOperationBadFormat;
          }
          if (0x1902 < format) goto recordTexImage3DToList;
          formatTestResult = format == 0x1900;
          goto testFormatTestResult;
        }
      }
      else if (type == 0x8032) goto checkRgbFormatForPackedType;
    }
    else if (0x8361 < type) {
      if (type < 0x8365) {
checkRgbFormatForPackedType:
        formatTestResult = format == 0x1907;
        goto testFormatTestResult;
      }
      if (type < 0x8369) goto checkRgbaFormatForPackedType;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextThenImageSizeThenElementSize;
    }
    glErrorCode = 0x500;
  }
  else {
    imageEndOffset = _gleOffsetLimitImage3D
                      (glContext + 0x31cc,width,height,depth,format,type,pixels);
    unpackBufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    glContextThenImageSizeThenElementSize = (int)bytesPerElement;
    if (imageEndOffset <= unpackBufferSize) {
      if (glContextThenImageSizeThenElementSize == 0) {
        glContextThenImageSizeThenElementSize = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / glContextThenImageSizeThenElementSize) * glContextThenImageSizeThenElementSize) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        pixels = pixels + *(int *)(pixelUnpackBuffer + 0x30);
        goto checkProxyTarget3D;
      }
    }
errorInvalidOperationBadFormat:
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextThenImageSizeThenElementSize;
    }
    glErrorCode = 0x502;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return glContextThenImageSizeThenElementSize;
}

/* _glTexImage3D_CompExec @ 0x9f99c (140 bytes) */
void _glTexImage3D_CompExec(glContext, target, level, internalformat, width, height, depth, border, format, type, pixels)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 internalformat;
  undefined4 width;
  undefined4 height;
  undefined4 depth;
  undefined4 border;
  undefined4 format;
  undefined4 type;
  undefined4 pixels;
{
  ((int (*)())_glTexImage3D_Comp)(glContext,target,level,internalformat,width,height,depth,border,format,
                     type,pixels);
  _glTexImage3D_Exec(glContext,target,level,internalformat,width,height,depth,border,format,
                     type,pixels);
  return;
}

/* _glTexSubImage1D_ListExec @ 0x9fa28 (920 bytes) */
int _glTexSubImage1D_ListExec(glContext, listRecord)
  int glContext;
  undefined4 *listRecord;
{
  int recordSize;
  int levelSlot;
  int followingLevelRecord;
  int textureObjectThenMipmapResult;
  int pluginHookResult;
  byte levelFlags;
  uint levelIndex;
  int levelRecord;
  
  recordSize = listRecord[6];
  if (*(short *)(glContext + 0x4a10) < 0) {
    levelIndex = listRecord[1];
    textureObjectThenMipmapResult = _gleCheckTexSubImage1DArgs
                      (glContext,*listRecord,levelIndex,listRecord[2],listRecord[3],listRecord[4],listRecord[5]);
    if (textureObjectThenMipmapResult != 0) {
      levelSlot = textureObjectThenMipmapResult + levelIndex * 0x18;
      levelRecord = levelSlot + 0xc4;
      if (((((int)levelIndex < (int)(uint)*(byte *)(textureObjectThenMipmapResult + 0x8d)) ||
           ((int)(uint)*(byte *)(textureObjectThenMipmapResult + 0x8f) < (int)levelIndex)) ||
          ((*(ushort *)(textureObjectThenMipmapResult + 0x94) >> (levelIndex & 0x3f) & 1) == 0)) ||
         (pluginHookResult = (**(code **)(glContext + 0x4710))
                            (*(undefined4 *)(glContext + 0x4688),
                             *(undefined4 *)(textureObjectThenMipmapResult + (uint)*(byte *)(glContext + 0x85a8) * 4),0,levelIndex,
                             listRecord[2],0,0,listRecord[3],1,1,listRecord[4],listRecord[5],listRecord + 7,1,0), pluginHookResult == 0)) {
        levelFlags = *(byte *)(levelSlot + 0xcf);
        if ((levelFlags & 0x10) == 0) {
          if ((levelFlags & 0x40) == 0) {
            if (*(int *)(levelSlot + 0xd8) == 0) {
              _gleAllocateTextureLevel(glContext,textureObjectThenMipmapResult,levelRecord);
              levelFlags = *(byte *)(levelSlot + 0xcf);
            }
            *(byte *)(levelSlot + 0xcf) = levelFlags | 0x10;
          }
          else {
            _gleUploadPluginTextureLevel
                      (glContext,textureObjectThenMipmapResult,levelRecord,0,levelIndex,(uint)*(byte *)(glContext + 0x85a8));
          }
        }
        _gleModifyPluginTextureLevel(glContext,textureObjectThenMipmapResult,levelRecord,0,levelIndex,listRecord[2],0,0,listRecord[3],1,1);
        _gleTextureImagePut(glContext,levelRecord,listRecord[2] + (uint)*(byte *)(levelSlot + 0xce),0,0,listRecord[3],
                            1,1,listRecord[4],listRecord[5],1,0,listRecord + 7);
        if ((((*(uint *)(textureObjectThenMipmapResult + 0x6c) & 0x8000) == 0) || ((int)*(short *)(textureObjectThenMipmapResult + 0x60) != levelIndex))
           || (textureObjectThenMipmapResult = _gleGenMipmapsToLevel(glContext,textureObjectThenMipmapResult,0,levelIndex,0xf,1), textureObjectThenMipmapResult == 0)) {
          *(uint *)(glContext + 0x314) =
               *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
        }
      }
      else {
        *(undefined4 *)(textureObjectThenMipmapResult + 0x20) =
             *(undefined4 *)
              ((uint)*(byte *)(glContext + 0x85a8) * 4 + *(int *)(glContext + 0x5148) + 0x8054);
        if (*(int *)(levelSlot + 0xd8) != 0) {
          levelFlags = *(byte *)(levelSlot + 0xcf);
          if (((levelFlags & 1) == 0) && (*(short *)(textureObjectThenMipmapResult + 0x3e) == -0x7a43)) {
            _gleFreeTextureLevel(glContext,textureObjectThenMipmapResult,levelRecord);
            levelFlags = *(byte *)(levelSlot + 0xcf);
          }
          *(byte *)(levelSlot + 0xcf) = levelFlags & 0xef;
          *(ushort *)(textureObjectThenMipmapResult + 0xa0) =
               *(ushort *)(textureObjectThenMipmapResult + 0xa0) &
               ((ushort)(-2 << (levelIndex & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (levelIndex & 0x1f)));
        }
        *(byte *)(levelSlot + 0xcf) = *(byte *)(levelSlot + 0xcf) | 0x40;
        if ((((*(uint *)(textureObjectThenMipmapResult + 0x6c) & 0x8000) != 0) && ((int)*(short *)(textureObjectThenMipmapResult + 0x60) == levelIndex))
           && (levelIndex = levelIndex + 1, (int)levelIndex <= (int)(uint)*(byte *)(textureObjectThenMipmapResult + 0x83))) {
          followingLevelRecord = levelIndex * 0x18 + textureObjectThenMipmapResult + 0xc4;
          do {
            if (*(int *)(followingLevelRecord + 0x14) != 0) {
              if (((*(byte *)(followingLevelRecord + 0xb) & 1) == 0) && (*(short *)(textureObjectThenMipmapResult + 0x3e) == -0x7a43)) {
                _gleFreeTextureLevel(glContext,textureObjectThenMipmapResult,followingLevelRecord);
              }
              *(byte *)(followingLevelRecord + 0xb) = *(byte *)(followingLevelRecord + 0xb) & 0xef;
              *(ushort *)(textureObjectThenMipmapResult + 0xa0) = *(ushort *)(textureObjectThenMipmapResult + 0xa0) & ~(ushort)(1 << (levelIndex & 0x3f))
              ;
            }
            levelIndex = levelIndex + 1;
            *(byte *)(followingLevelRecord + 0xb) = *(byte *)(followingLevelRecord + 0xb) | 0x40;
            followingLevelRecord = followingLevelRecord + 0x18;
          } while ((int)levelIndex <= (int)(uint)*(byte *)(textureObjectThenMipmapResult + 0x83));
        }
      }
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return recordSize + 0x1c;
}

/* _glTexSubImage1D_Comp @ 0x9fdc0 (636 bytes) */
int _glTexSubImage1D_Comp(glContext, target, level, xoffset, width, format, type, pixels)
  int glContext;
  int target;
  undefined4 level;
  undefined4 xoffset;
  int width;
  uint format;
  uint type;
  int pixels;
{
  bool formatAllowedForType;
  uint alignedDataBytes;
  undefined4 glErrorCodeThenCallResult;
  int imageEndOffset;
  int glContextCopyThenBytesPerElementThenRowBytes;
  undefined4 *listRecord;
  int unpackBufferSize;
  int pixelUnpackBuffer;
  double bytesPerElement;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  glContextCopyThenBytesPerElementThenRowBytes = glContext;
  if (pixelUnpackBuffer == 0) {
checkPixelsNonNull:
    if (pixels == 0) {
      return glContextCopyThenBytesPerElementThenRowBytes;
    }
    if (target == 0xde0) {
      if (width < 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return glContextCopyThenBytesPerElementThenRowBytes;
        }
        glErrorCodeThenCallResult = 0x501;
        goto storeGlErrorAndReturn;
      }
      if (type < 0x8037) {
        if (0x8032 < type) {
checkRgbaFormatForPackedType:
          if (format == 0x1908) goto recordTexSubImage1DToList;
          formatAllowedForType = format == 0x80e1;
testFormatAllowedForType:
          if (formatAllowedForType) {
recordTexSubImage1DToList:
            glContextCopyThenBytesPerElementThenRowBytes = _gleRowBytes(format,type,width);
            if (glContextCopyThenBytesPerElementThenRowBytes < 1) {
              return glContextCopyThenBytesPerElementThenRowBytes;
            }
            alignedDataBytes = glContextCopyThenBytesPerElementThenRowBytes + 3U & 0xfffffffc;
            listRecord = (undefined4 *)
                     _gleAddListItem(glContext,PTR__glTexSubImage1D_ListExec_00110408,alignedDataBytes + 0x1c);
            if (listRecord == (undefined4 *)0x0) {
              return 0;
            }
            *listRecord = 0xde0;
            listRecord[1] = level;
            listRecord[2] = xoffset;
            listRecord[6] = alignedDataBytes;
            listRecord[3] = width;
            listRecord[4] = format;
            listRecord[5] = type;
            glErrorCodeThenCallResult = _gleFillImage(glContext,width,1,1,format,type,pixels,listRecord + 7);
            return glErrorCodeThenCallResult;
          }
          goto errorInvalidOperationBadFormat;
        }
        if (type == 0x1a00) {
          if (format == 0x1900) goto recordTexSubImage1DToList;
        }
        else if (type < 0x1a01) {
          if (type - 0x1400 < 7) {
            if (0x190a < format) {
              if ((format == 0x8000) || ((0x7fff < format && (format - 0x80e0 < 2))))
              goto recordTexSubImage1DToList;
              goto errorInvalidOperationBadFormat;
            }
            if (0x1901 < format) goto recordTexSubImage1DToList;
            formatAllowedForType = format == 0x1900;
            goto testFormatAllowedForType;
          }
        }
        else if (type == 0x8032) goto checkRgbFormatForPackedType;
      }
      else if (0x8361 < type) {
        if (type < 0x8365) {
checkRgbFormatForPackedType:
          formatAllowedForType = format == 0x1907;
          goto testFormatAllowedForType;
        }
        if (type < 0x8369) goto checkRgbaFormatForPackedType;
      }
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextCopyThenBytesPerElementThenRowBytes;
    }
    glErrorCodeThenCallResult = 0x500;
  }
  else {
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,1,format,type,pixels);
    unpackBufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    glContextCopyThenBytesPerElementThenRowBytes = (int)bytesPerElement;
    if (imageEndOffset <= unpackBufferSize) {
      if (glContextCopyThenBytesPerElementThenRowBytes == 0) {
        glContextCopyThenBytesPerElementThenRowBytes = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / glContextCopyThenBytesPerElementThenRowBytes) * glContextCopyThenBytesPerElementThenRowBytes) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        pixels = pixels + *(int *)(pixelUnpackBuffer + 0x30);
        goto checkPixelsNonNull;
      }
    }
errorInvalidOperationBadFormat:
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextCopyThenBytesPerElementThenRowBytes;
    }
    glErrorCodeThenCallResult = 0x502;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCodeThenCallResult;
  return glContextCopyThenBytesPerElementThenRowBytes;
}

/* _glTexSubImage1D_Exec @ 0xa003c (1600 bytes) */
void _glTexSubImage1D_Exec(glContext, target, level, xoffset, width, format, type, pixels)
  int glContext;
  undefined4 target;
  uint level;
  int xoffset;
  int width;
  undefined4 format;
  undefined4 type;
  int pixels;
{
  int levelBase;
  int imageEndOffset;
  int textureObject;
  int elementBytes;
  int callbackResult;
  byte levelFlagByte;
  int pixelUnpackBuffer;
  int mipLevelRecord;
  uint mipLevel;
  int textureLevel;
  int fastPathResult;
  int bufferSize;
  double bytesPerElement;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
    if (pixelUnpackBuffer == 0) {
checkWidthNonZero:
      if (width == 0) {
        return;
      }
      textureObject = _gleCheckTexSubImage1DArgs(glContext,target,level,xoffset,width,format,type);
      if (textureObject == 0) {
        return;
      }
      levelBase = textureObject + level * 0x18;
      textureLevel = levelBase + 0xc4;
      fastPathResult = _checkFastPath(glContext,textureLevel,xoffset,0,0,width,1,format,type,pixels);
      if (pixelUnpackBuffer != 0) {
        if ((((fastPathResult != 0) && ((int)(uint)*(byte *)(textureObject + 0x8d) <= (int)level)) &&
            ((int)level <= (int)(uint)*(byte *)(textureObject + 0x8f))) &&
           (((*(ushort *)(textureObject + 0x94) >> (level & 0x3f) & 1) != 0 &&
            (callbackResult = (**(code **)(glContext + 0x4710))
                               (*(undefined4 *)(glContext + 0x4688),
                                *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),0,
                                level,xoffset,0,0,width,1,1,format,type,pixels,0,*(undefined4 *)(pixelUnpackBuffer + (uint)*(byte *)(glContext + 0x85a8) * 4 + 0x10)), callbackResult != 0)))) {
          *(undefined4 *)(textureObject + 0x20) =
               *(undefined4 *)
                ((uint)*(byte *)(glContext + 0x85a8) * 4 + *(int *)(glContext + 0x5148) + 0x8054);
          if (*(int *)(levelBase + 0xd8) != 0) {
            levelFlagByte = *(byte *)(levelBase + 0xcf);
            if (((levelFlagByte & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
              _gleFreeTextureLevel(glContext,textureObject,textureLevel);
              levelFlagByte = *(byte *)(levelBase + 0xcf);
            }
            *(byte *)(levelBase + 0xcf) = levelFlagByte & 0xef;
            *(ushort *)(textureObject + 0xa0) =
                 *(ushort *)(textureObject + 0xa0) &
                 ((ushort)(-2 << (level & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (level & 0x1f))
                 );
          }
          *(byte *)(levelBase + 0xcf) = *(byte *)(levelBase + 0xcf) | 0x40;
          if ((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) {
            return;
          }
          if ((int)*(short *)(textureObject + 0x60) != level) {
            return;
          }
          mipLevel = level + 1;
          if ((int)(uint)*(byte *)(textureObject + 0x83) < (int)mipLevel) {
            return;
          }
          mipLevelRecord = mipLevel * 0x18 + textureObject + 0xc4;
          do {
            if (*(int *)(mipLevelRecord + 0x14) != 0) {
              if (((*(byte *)(mipLevelRecord + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
                _gleFreeTextureLevel(glContext,textureObject,mipLevelRecord);
              }
              *(byte *)(mipLevelRecord + 0xb) = *(byte *)(mipLevelRecord + 0xb) & 0xef;
              *(ushort *)(textureObject + 0xa0) = *(ushort *)(textureObject + 0xa0) & ~(ushort)(1 << (mipLevel & 0x3f))
              ;
            }
            mipLevel = mipLevel + 1;
            *(byte *)(mipLevelRecord + 0xb) = *(byte *)(mipLevelRecord + 0xb) | 0x40;
            mipLevelRecord = mipLevelRecord + 0x18;
          } while ((int)mipLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
          return;
        }
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
      }
      if ((((fastPathResult == 0) || ((int)level < (int)(uint)*(byte *)(textureObject + 0x8d))) ||
          ((int)(uint)*(byte *)(textureObject + 0x8f) < (int)level)) ||
         (((*(ushort *)(textureObject + 0x94) >> (level & 0x3f) & 1) == 0 ||
          (pixelUnpackBuffer = (**(code **)(glContext + 0x4710))
                             (*(undefined4 *)(glContext + 0x4688),
                              *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),0,
                              level,xoffset,0,0,width,1,1,format,type,pixels,0,0), pixelUnpackBuffer == 0)))) {
        levelFlagByte = *(byte *)(levelBase + 0xcf);
        if ((levelFlagByte & 0x10) == 0) {
          if ((levelFlagByte & 0x40) == 0) {
            if (*(int *)(levelBase + 0xd8) == 0) {
              _gleAllocateTextureLevel(glContext,textureObject,textureLevel);
              levelFlagByte = *(byte *)(levelBase + 0xcf);
            }
            *(byte *)(levelBase + 0xcf) = levelFlagByte | 0x10;
          }
          else {
            _gleUploadPluginTextureLevel
                      (glContext,textureObject,textureLevel,0,level,(uint)*(byte *)(glContext + 0x85a8));
          }
        }
        _gleModifyPluginTextureLevel(glContext,textureObject,textureLevel,0,level,xoffset,0,0,width,1,1);
        _gleTextureImagePut(glContext,textureLevel,xoffset + (uint)*(byte *)(levelBase + 0xce),0,0,width,1,1,
                            format,type,1,glContext + 0x31cc,pixels);
        if ((((*(uint *)(textureObject + 0x6c) & 0x8000) != 0) && ((int)*(short *)(textureObject + 0x60) == level)
            ) && (pixelUnpackBuffer = _gleGenMipmapsToLevel(glContext,textureObject,0,level,0xf,1), pixelUnpackBuffer != 0)) {
          return;
        }
        *(uint *)(glContext + 0x314) =
             *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
        return;
      }
      *(undefined4 *)(textureObject + 0x20) =
           *(undefined4 *)
            ((uint)*(byte *)(glContext + 0x85a8) * 4 + *(int *)(glContext + 0x5148) + 0x8054);
      if (*(int *)(levelBase + 0xd8) != 0) {
        levelFlagByte = *(byte *)(levelBase + 0xcf);
        if (((levelFlagByte & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
          _gleFreeTextureLevel(glContext,textureObject,textureLevel);
          levelFlagByte = *(byte *)(levelBase + 0xcf);
        }
        *(byte *)(levelBase + 0xcf) = levelFlagByte & 0xef;
        *(ushort *)(textureObject + 0xa0) =
             *(ushort *)(textureObject + 0xa0) &
             ((ushort)(-2 << (level & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (level & 0x1f)));
      }
      *(byte *)(levelBase + 0xcf) = *(byte *)(levelBase + 0xcf) | 0x40;
      if ((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) {
        return;
      }
      if ((int)*(short *)(textureObject + 0x60) != level) {
        return;
      }
      mipLevel = level + 1;
      if ((int)(uint)*(byte *)(textureObject + 0x83) < (int)mipLevel) {
        return;
      }
      mipLevelRecord = mipLevel * 0x18 + textureObject + 0xc4;
      do {
        if (*(int *)(mipLevelRecord + 0x14) != 0) {
          if (((*(byte *)(mipLevelRecord + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
            _gleFreeTextureLevel(glContext,textureObject,mipLevelRecord);
          }
          *(byte *)(mipLevelRecord + 0xb) = *(byte *)(mipLevelRecord + 0xb) & 0xef;
          *(ushort *)(textureObject + 0xa0) = *(ushort *)(textureObject + 0xa0) & ~(ushort)(1 << (mipLevel & 0x3f));
        }
        mipLevel = mipLevel + 1;
        *(byte *)(mipLevelRecord + 0xb) = *(byte *)(mipLevelRecord + 0xb) | 0x40;
        mipLevelRecord = mipLevelRecord + 0x18;
      } while ((int)mipLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
      return;
    }
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,1,format,type,pixels);
    bufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    elementBytes = (int)bytesPerElement;
    if (imageEndOffset <= bufferSize) {
      if (elementBytes == 0) {
        elementBytes = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / elementBytes) * elementBytes) {
        pixels = pixels + *(int *)(pixelUnpackBuffer + 0x30);
        goto checkWidthNonZero;
      }
    }
  }
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return;
}

/* _glTexSubImage1D_CompExec @ 0xa067c (104 bytes) */
void _glTexSubImage1D_CompExec(glContext, target, level, xoffset, width, format, type, pixels)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 width;
  undefined4 format;
  undefined4 type;
  undefined4 pixels;
{
  ((int (*)())_glTexSubImage1D_Comp)(glContext,target,level,xoffset,width,format,type,pixels);
  ((void (*)())_glTexSubImage1D_Exec)(glContext,target,level,xoffset,width,format,type,pixels);
  return;
}

/* _glTexSubImage2D_ListExec @ 0xa06e4 (1008 bytes) */
int _glTexSubImage2D_ListExec(glContext, listRecord)
  int glContext;
  int *listRecord;
{
  int faceMaskOffset;
  int pixelDataSize;
  uint faceIndex;
  int levelRecord;
  int levelImageCursor;
  int textureObject;
  int pluginResult;
  byte levelFlags;
  uint mipLevel;
  int textureLevel;
  
  pixelDataSize = listRecord[8];
  if (*(short *)(glContext + 0x4a10) < 0) {
    mipLevel = listRecord[1];
    textureObject = _gleCheckTexSubImage2DArgs
                      (glContext,*listRecord,mipLevel,listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6]
                       ,listRecord[7]);
    if (textureObject != 0) {
      faceIndex = *listRecord - 0x8515;
      if (5 < faceIndex) {
        faceIndex = 0;
      }
      levelRecord = textureObject + faceIndex * 0x168 + mipLevel * 0x18;
      textureLevel = levelRecord + 0xc4;
      if (((((int)mipLevel < (int)(uint)*(byte *)(textureObject + 0x8d)) ||
           ((int)(uint)*(byte *)(textureObject + 0x8f) < (int)mipLevel)) ||
          (faceMaskOffset = faceIndex * 2, (*(ushort *)(faceMaskOffset + textureObject + 0x94) >> (mipLevel & 0x3f) & 1) == 0)) ||
         (pluginResult = (**(code **)(glContext + 0x4710))
                            (*(undefined4 *)(glContext + 0x4688),
                             *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),faceIndex,
                             mipLevel,listRecord[2],listRecord[3],0,listRecord[4],listRecord[5],1,listRecord[6],listRecord[7],listRecord + 9,1,0), pluginResult == 0)) {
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
                      (glContext,textureObject,textureLevel,faceIndex,mipLevel,(uint)*(byte *)(glContext + 0x85a8));
          }
        }
        _gleModifyPluginTextureLevel
                  (glContext,textureObject,textureLevel,faceIndex,mipLevel,listRecord[2],listRecord[3],0,listRecord[4],listRecord[5],1);
        _gleTextureImagePut(glContext,textureLevel,listRecord[2] + (uint)*(byte *)(levelRecord + 0xce),
                            listRecord[3] + (uint)*(byte *)(levelRecord + 0xce),0,listRecord[4],listRecord[5],1,
                            listRecord[6],listRecord[7],1,0,listRecord + 9);
        if ((((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) || ((int)*(short *)(textureObject + 0x60) != mipLevel))
           || (textureObject = _gleGenMipmapsToLevel(glContext,textureObject,faceIndex,mipLevel,0xf,1), textureObject == 0)) {
          *(uint *)(glContext + 0x314) =
               *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
        }
      }
      else {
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
               ((ushort)(-2 << (mipLevel & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (mipLevel & 0x1f)));
        }
        *(byte *)(levelRecord + 0xcf) = *(byte *)(levelRecord + 0xcf) | 0x40;
        if ((((*(uint *)(textureObject + 0x6c) & 0x8000) != 0) && ((int)*(short *)(textureObject + 0x60) == mipLevel))
           && (mipLevel = mipLevel + 1, (int)mipLevel <= (int)(uint)*(byte *)(textureObject + 0x83))) {
          levelImageCursor = mipLevel * 0x18 + faceIndex * 0x168 + textureObject + 0xc4;
          do {
            if (*(int *)(levelImageCursor + 0x14) != 0) {
              if (((*(byte *)(levelImageCursor + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
                _gleFreeTextureLevel(glContext,textureObject,levelImageCursor);
              }
              *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) & 0xef;
              *(ushort *)(faceMaskOffset + textureObject + 0xa0) =
                   *(ushort *)(faceMaskOffset + textureObject + 0xa0) & ~(ushort)(1 << (mipLevel & 0x3f));
            }
            mipLevel = mipLevel + 1;
            *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) | 0x40;
            levelImageCursor = levelImageCursor + 0x18;
          } while ((int)mipLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
        }
      }
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return pixelDataSize + 0x24;
}

/* _glTexSubImage2D_Comp @ 0xa0ad4 (688 bytes) */
int _glTexSubImage2D_Comp(glContext, target, level, xoffset, yoffset, width, height, format, type, pixels)
  int glContext;
  uint target;
  uint level;
  uint xoffset;
  uint yoffset;
  uint width;
  uint height;
  uint format;
  uint type;
  int pixels;
{
  bool formatMatchesType;
  uint alignedImageSize;
  undefined4 glErrorCodeThenFillImageResult;
  int requiredBufferExtent;
  int glContextThenBytesPerElementThenImageSize;
  uint *listRecord;
  int unpackBufferSize;
  int unpackBuffer;
  double bytesPerElementResult;
  
  unpackBuffer = *(int *)(glContext + 0x4a6c);
  glContextThenBytesPerElementThenImageSize = glContext;
  if (unpackBuffer == 0) {
checkPixelsNonNull:
    if (pixels == 0) {
      return glContextThenBytesPerElementThenImageSize;
    }
    if ((target == 0xde1) || ((0xde0 < target && (target - 0x8515 < 6)))) {
      if (((int)width < 0) || ((int)height < 0)) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return glContextThenBytesPerElementThenImageSize;
        }
        glErrorCodeThenFillImageResult = 0x501;
        goto storeGlErrorAndReturn;
      }
      if (type < 0x8037) {
        if (0x8032 < type) {
checkRgbaFormatForPackedType:
          if (format == 0x1908) goto recordTexSubImage2DToList;
          formatMatchesType = format == 0x80e1;
testFormatMatchesType:
          if (formatMatchesType) {
recordTexSubImage2DToList:
            glContextThenBytesPerElementThenImageSize = _gleImageSize(format,type,width,height);
            if (glContextThenBytesPerElementThenImageSize < 1) {
              return glContextThenBytesPerElementThenImageSize;
            }
            alignedImageSize = glContextThenBytesPerElementThenImageSize + 3U & 0xfffffffc;
            listRecord = (uint *)_gleAddListItem(glContext,PTR__glTexSubImage2D_ListExec_00110404,
                                             alignedImageSize + 0x24);
            if (listRecord == (uint *)0x0) {
              return 0;
            }
            *listRecord = target;
            listRecord[1] = level;
            listRecord[2] = xoffset;
            listRecord[3] = yoffset;
            listRecord[8] = alignedImageSize;
            listRecord[4] = width;
            listRecord[5] = height;
            listRecord[6] = format;
            listRecord[7] = type;
            glErrorCodeThenFillImageResult = _gleFillImage(glContext,width,height,1,format,type,pixels,listRecord + 9);
            return glErrorCodeThenFillImageResult;
          }
          goto errorInvalidOperationBadFormat;
        }
        if (type == 0x1a00) {
          if (format == 0x1900) goto recordTexSubImage2DToList;
        }
        else if (type < 0x1a01) {
          if (type - 0x1400 < 7) {
            if (0x190a < format) {
              if ((format == 0x8000) || ((0x7fff < format && (format - 0x80e0 < 2))))
              goto recordTexSubImage2DToList;
              goto errorInvalidOperationBadFormat;
            }
            if (0x1901 < format) goto recordTexSubImage2DToList;
            formatMatchesType = format == 0x1900;
            goto testFormatMatchesType;
          }
        }
        else if (type == 0x8032) goto checkRgbFormatForPackedType;
      }
      else if (0x8361 < type) {
        if (type < 0x8365) {
checkRgbFormatForPackedType:
          formatMatchesType = format == 0x1907;
          goto testFormatMatchesType;
        }
        if (type < 0x8369) goto checkRgbaFormatForPackedType;
      }
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextThenBytesPerElementThenImageSize;
    }
    glErrorCodeThenFillImageResult = 0x500;
  }
  else {
    requiredBufferExtent = _gleOffsetLimitImage(glContext + 0x31cc,width,height,format,type,pixels);
    unpackBufferSize = *(int *)(unpackBuffer + 0x38);
    bytesPerElementResult = (double)((double (*)())_gleBytesPerElement)(type);
    glContextThenBytesPerElementThenImageSize = (int)bytesPerElementResult;
    if (requiredBufferExtent <= unpackBufferSize) {
      if (glContextThenBytesPerElementThenImageSize == 0) {
        glContextThenBytesPerElementThenImageSize = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / glContextThenBytesPerElementThenImageSize) * glContextThenBytesPerElementThenImageSize) {
        if (*(int *)(unpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,unpackBuffer + 0x10);
        }
        pixels = pixels + *(int *)(unpackBuffer + 0x30);
        goto checkPixelsNonNull;
      }
    }
errorInvalidOperationBadFormat:
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextThenBytesPerElementThenImageSize;
    }
    glErrorCodeThenFillImageResult = 0x502;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCodeThenFillImageResult;
  return glContextThenBytesPerElementThenImageSize;
}

/* _glTexSubImage2D_FlushExec @ 0xa0d84 (64 bytes) */
void _glTexSubImage2D_FlushExec(forwardedArg1, forwardedArg2, forwardedArg3, forwardedArg4, forwardedArg5, forwardedArg6, forwardedArg7, forwardedArg8, forwardedArg9, forwardedArg10)
  undefined4 forwardedArg1;
  undefined4 forwardedArg2;
  undefined4 forwardedArg3;
  undefined4 forwardedArg4;
  undefined4 forwardedArg5;
  undefined4 forwardedArg6;
  undefined4 forwardedArg7;
  undefined4 forwardedArg8;
  undefined4 forwardedArg9;
  undefined4 forwardedArg10;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  _glTexSubImage2D_Exec
            (forwardedArg1,forwardedArg2,forwardedArg3,forwardedArg4,forwardedArg5,forwardedArg6,forwardedArg7,forwardedArg8,forwardedArg9,forwardedArg10);
  ((void (*)())_glFlush_Exec)(forwardedArg1,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glTexSubImage2D_CompExec @ 0xa0dc4 (128 bytes) */
void _glTexSubImage2D_CompExec(glContext, target, level, xoffset, yoffset, width, height, format, type, pixels)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 yoffset;
  undefined4 width;
  undefined4 height;
  undefined4 format;
  undefined4 type;
  undefined4 pixels;
{
  ((int (*)())_glTexSubImage2D_Comp)(glContext,target,level,xoffset,yoffset,width,height,format,type,pixels);
  _glTexSubImage2D_Exec
            (glContext,target,level,xoffset,yoffset,width,height,format,type,pixels);
  return;
}

/* _glTexSubImage3D_ListExec @ 0xa0e44 (968 bytes) */
int _glTexSubImage3D_ListExec(glContext, listRecord)
  int glContext;
  undefined4 *listRecord;
{
  uint levelBorder;
  int pixelDataSize;
  int levelRecord;
  int levelImageCursor;
  int textureObject;
  int pluginResult;
  byte levelFlags;
  uint mipLevel;
  int textureLevel;
  
  pixelDataSize = listRecord[10];
  if (*(short *)(glContext + 0x4a10) < 0) {
    mipLevel = listRecord[1];
    textureObject = _gleCheckTexSubImage3DArgs
                      (glContext,*listRecord,mipLevel,listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6]
                       ,listRecord[7],listRecord[8],listRecord[9]);
    if (textureObject != 0) {
      levelRecord = textureObject + mipLevel * 0x18;
      textureLevel = levelRecord + 0xc4;
      if (((((int)mipLevel < (int)(uint)*(byte *)(textureObject + 0x8d)) ||
           ((int)(uint)*(byte *)(textureObject + 0x8f) < (int)mipLevel)) ||
          ((*(ushort *)(textureObject + 0x94) >> (mipLevel & 0x3f) & 1) == 0)) ||
         (pluginResult = (**(code **)(glContext + 0x4710))
                            (*(undefined4 *)(glContext + 0x4688),
                             *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),0,mipLevel,
                             listRecord[2],listRecord[3],listRecord[4],listRecord[5],listRecord[6],listRecord[7],listRecord[8],listRecord[9],listRecord + 0xb,1,0), pluginResult == 0)) {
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
                      (glContext,textureObject,textureLevel,0,mipLevel,(uint)*(byte *)(glContext + 0x85a8));
          }
        }
        _gleModifyPluginTextureLevel
                  (glContext,textureObject,textureLevel,0,mipLevel,listRecord[2],listRecord[3],listRecord[4],listRecord[5],
                   listRecord[6],listRecord[7]);
        levelBorder = (uint)*(byte *)(levelRecord + 0xce);
        _gleTextureImagePut(glContext,textureLevel,listRecord[2] + levelBorder,listRecord[3] + levelBorder,listRecord[4] + levelBorder,
                            listRecord[5],listRecord[6],listRecord[7],listRecord[8],listRecord[9],0,0,listRecord + 0xb
                           );
        if ((((*(uint *)(textureObject + 0x6c) & 0x8000) == 0) || ((int)*(short *)(textureObject + 0x60) != mipLevel))
           || (textureObject = _gleGenMipmapsToLevel(glContext,textureObject,0,mipLevel,0xf,1), textureObject == 0)) {
          *(uint *)(glContext + 0x314) =
               *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
        }
      }
      else {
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
               ((ushort)(-2 << (mipLevel & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (mipLevel & 0x1f)));
        }
        *(byte *)(levelRecord + 0xcf) = *(byte *)(levelRecord + 0xcf) | 0x40;
        if ((((*(uint *)(textureObject + 0x6c) & 0x8000) != 0) && ((int)*(short *)(textureObject + 0x60) == mipLevel))
           && (mipLevel = mipLevel + 1, (int)mipLevel <= (int)(uint)*(byte *)(textureObject + 0x83))) {
          levelImageCursor = mipLevel * 0x18 + textureObject + 0xc4;
          do {
            if (*(int *)(levelImageCursor + 0x14) != 0) {
              if (((*(byte *)(levelImageCursor + 0xb) & 1) == 0) && (*(short *)(textureObject + 0x3e) == -0x7a43)) {
                _gleFreeTextureLevel(glContext,textureObject,levelImageCursor);
              }
              *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) & 0xef;
              *(ushort *)(textureObject + 0xa0) = *(ushort *)(textureObject + 0xa0) & ~(ushort)(1 << (mipLevel & 0x3f))
              ;
            }
            mipLevel = mipLevel + 1;
            *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) | 0x40;
            levelImageCursor = levelImageCursor + 0x18;
          } while ((int)mipLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
        }
      }
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return pixelDataSize + 0x2c;
}

/* _glTexSubImage3D_Comp @ 0xa120c (700 bytes) */
int _glTexSubImage3D_Comp(glContext, target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, pixels)
  int glContext;
  int target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 yoffset;
  undefined4 zoffset;
  int width;
  int height;
  int depth;
  uint format;
  uint type;
  int pixels;
{
  bool formatAllowedForType;
  uint alignedDataBytes;
  undefined4 fillImageResult;
  undefined4 glErrorCode;
  int imageEndOffset;
  int glContextThenBytesPerElement;
  int imageSize;
  undefined4 *listRecord;
  int bufferSize;
  int pixelUnpackBuffer;
  double bytesPerElement;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  glContextThenBytesPerElement = glContext;
  if (pixelUnpackBuffer == 0) {
checkPixelsNonNull:
    if (pixels == 0) {
      return glContextThenBytesPerElement;
    }
    if (target == 0x806f) {
      if (((width < 0) || (height < 0)) || (depth < 0)) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return glContextThenBytesPerElement;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      if (type < 0x8037) {
        if (0x8032 < type) {
checkRgbaFormatForPackedType:
          if (format == 0x1908) goto recordTexSubImage3DToList;
          formatAllowedForType = format == 0x80e1;
testFormatAllowedForType:
          if (formatAllowedForType) {
recordTexSubImage3DToList:
            imageSize = _gleImageSize(format,type,width,height);
            if (imageSize * depth < 1) {
              return imageSize;
            }
            alignedDataBytes = imageSize * depth + 3U & 0xfffffffc;
            listRecord = (undefined4 *)
                     _gleAddListItem(glContext,PTR__glTexSubImage3D_ListExec_00110400,alignedDataBytes + 0x2c);
            if (listRecord == (undefined4 *)0x0) {
              return 0;
            }
            *listRecord = 0x806f;
            listRecord[1] = level;
            listRecord[2] = xoffset;
            listRecord[3] = yoffset;
            listRecord[4] = zoffset;
            listRecord[10] = alignedDataBytes;
            listRecord[5] = width;
            listRecord[6] = height;
            listRecord[7] = depth;
            listRecord[8] = format;
            listRecord[9] = type;
            fillImageResult = _gleFillImage(glContext,width,height,depth,format,type,pixels,
                                  listRecord + 0xb);
            return fillImageResult;
          }
          goto errorInvalidOperationBadFormat;
        }
        if (type == 0x1a00) {
          if (format == 0x1900) goto recordTexSubImage3DToList;
        }
        else if (type < 0x1a01) {
          if (type - 0x1400 < 7) {
            if (0x190a < format) {
              if ((format == 0x8000) || ((0x7fff < format && (format - 0x80e0 < 2))))
              goto recordTexSubImage3DToList;
              goto errorInvalidOperationBadFormat;
            }
            if (0x1901 < format) goto recordTexSubImage3DToList;
            formatAllowedForType = format == 0x1900;
            goto testFormatAllowedForType;
          }
        }
        else if (type == 0x8032) goto checkRgbFormatForPackedType;
      }
      else if (0x8361 < type) {
        if (type < 0x8365) {
checkRgbFormatForPackedType:
          formatAllowedForType = format == 0x1907;
          goto testFormatAllowedForType;
        }
        if (type < 0x8369) goto checkRgbaFormatForPackedType;
      }
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextThenBytesPerElement;
    }
    glErrorCode = 0x500;
  }
  else {
    imageEndOffset = _gleOffsetLimitImage3D
                      (glContext + 0x31cc,width,height,depth,format,type,pixels);
    bufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    glContextThenBytesPerElement = (int)bytesPerElement;
    if (imageEndOffset <= bufferSize) {
      if (glContextThenBytesPerElement == 0) {
        glContextThenBytesPerElement = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / glContextThenBytesPerElement) * glContextThenBytesPerElement) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        pixels = pixels + *(int *)(pixelUnpackBuffer + 0x30);
        goto checkPixelsNonNull;
      }
    }
errorInvalidOperationBadFormat:
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextThenBytesPerElement;
    }
    glErrorCode = 0x502;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return glContextThenBytesPerElement;
}

/* _glTexSubImage3D_Exec @ 0xa14c8 (1644 bytes) */
void _glTexSubImage3D_Exec(glContext, target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, pixels)
  int glContext;
  undefined4 target;
  uint level;
  int xoffset;
  int yoffset;
  int zoffset;
  int width;
  int height;
  int depth;
  undefined4 format;
  undefined4 type;
  int pixels;
{
  int levelRecord;
  int requiredBytes;
  int textureObject;
  int bytesPerElement;
  int pluginResult;
  byte levelFlags;
  int pixelUnpackBufferThenResult;
  int levelImageCursor;
  uint nextLevel;
  uint levelBorder;
  int textureLevel;
  int fastPathResult;
  int bufferSize;
  double bytesPerElementValue;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    pixelUnpackBufferThenResult = *(int *)(glContext + 0x4a6c);
    if (pixelUnpackBufferThenResult == 0) {
checkWidthHeightNonZero:
      if (width == 0) {
        return;
      }
      if (height == 0) {
        return;
      }
      if (depth == 0) {
        return;
      }
      textureObject = _gleCheckTexSubImage3DArgs
                        (glContext,target,level,xoffset,yoffset,zoffset,width,height,depth,
                         format,type);
      if (textureObject == 0) {
        return;
      }
      levelRecord = textureObject + level * 0x18;
      textureLevel = levelRecord + 0xc4;
      fastPathResult = _checkFastPath(glContext,textureLevel,xoffset,yoffset,zoffset,width,height,format,type
                             ,pixels);
      if (pixelUnpackBufferThenResult != 0) {
        if ((((fastPathResult != 0) && ((int)(uint)*(byte *)(textureObject + 0x8d) <= (int)level)) &&
            ((int)level <= (int)(uint)*(byte *)(textureObject + 0x8f))) &&
           (((*(ushort *)(textureObject + 0x94) >> (level & 0x3f) & 1) != 0 &&
            (pluginResult = (**(code **)(glContext + 0x4710))
                               (*(undefined4 *)(glContext + 0x4688),
                                *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),0,
                                level,xoffset,yoffset,zoffset,width,height,depth,format,type,pixels,0,*(undefined4 *)(pixelUnpackBufferThenResult + (uint)*(byte *)(glContext + 0x85a8) * 4 + 0x10)), pluginResult != 0)))) {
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
                 ((ushort)(-2 << (level & 0x1f)) | (ushort)(0xfffffffe >> 0x20 - (level & 0x1f))
                 );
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
              *(ushort *)(textureObject + 0xa0) = *(ushort *)(textureObject + 0xa0) & ~(ushort)(1 << (nextLevel & 0x3f))
              ;
            }
            nextLevel = nextLevel + 1;
            *(byte *)(levelImageCursor + 0xb) = *(byte *)(levelImageCursor + 0xb) | 0x40;
            levelImageCursor = levelImageCursor + 0x18;
          } while ((int)nextLevel <= (int)(uint)*(byte *)(textureObject + 0x83));
          return;
        }
        if (*(int *)(pixelUnpackBufferThenResult + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBufferThenResult + 0x10);
        }
      }
      if ((((fastPathResult == 0) || ((int)level < (int)(uint)*(byte *)(textureObject + 0x8d))) ||
          ((int)(uint)*(byte *)(textureObject + 0x8f) < (int)level)) ||
         (((*(ushort *)(textureObject + 0x94) >> (level & 0x3f) & 1) == 0 ||
          (pixelUnpackBufferThenResult = (**(code **)(glContext + 0x4710))
                             (*(undefined4 *)(glContext + 0x4688),
                              *(undefined4 *)(textureObject + (uint)*(byte *)(glContext + 0x85a8) * 4),0,
                              level,xoffset,yoffset,zoffset,width,height,depth,format,type,pixels,0,0), pixelUnpackBufferThenResult == 0)))) {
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
                  (glContext,textureObject,textureLevel,0,level,xoffset,yoffset,zoffset,width,height,depth);
        levelBorder = (uint)*(byte *)(levelRecord + 0xce);
        _gleTextureImagePut(glContext,textureLevel,xoffset + levelBorder,yoffset + levelBorder,zoffset + levelBorder,width,
                            height,depth,format,type,0,glContext + 0x31cc,pixels);
        if ((((*(uint *)(textureObject + 0x6c) & 0x8000) != 0) && ((int)*(short *)(textureObject + 0x60) == level)
            ) && (pixelUnpackBufferThenResult = _gleGenMipmapsToLevel(glContext,textureObject,0,level,0xf,1), pixelUnpackBufferThenResult != 0)) {
          return;
        }
        *(uint *)(glContext + 0x314) =
             *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
        return;
      }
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
    requiredBytes = _gleOffsetLimitImage3D
                      (glContext + 0x31cc,width,height,depth,format,type,pixels);
    bufferSize = *(int *)(pixelUnpackBufferThenResult + 0x38);
    bytesPerElementValue = (double)((double (*)())_gleBytesPerElement)(type);
    bytesPerElement = (int)bytesPerElementValue;
    if (requiredBytes <= bufferSize) {
      if (bytesPerElement == 0) {
        bytesPerElement = _glePixelBytes(format,type);
      }
      if (pixels == (pixels / bytesPerElement) * bytesPerElement) {
        pixels = pixels + *(int *)(pixelUnpackBufferThenResult + 0x30);
        goto checkWidthHeightNonZero;
      }
    }
  }
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return;
}

/* _glTexSubImage3D_CompExec @ 0xa1b34 (152 bytes) */
void _glTexSubImage3D_CompExec(glContext, target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, pixels)
  undefined4 glContext;
  undefined4 target;
  undefined4 level;
  undefined4 xoffset;
  undefined4 yoffset;
  undefined4 zoffset;
  undefined4 width;
  undefined4 height;
  undefined4 depth;
  undefined4 format;
  undefined4 type;
  undefined4 pixels;
{
  ((int (*)())_glTexSubImage3D_Comp)(glContext,target,level,xoffset,yoffset,zoffset,width,height,depth,format,
             type,pixels);
  ((void (*)())_glTexSubImage3D_Exec)(glContext,target,level,xoffset,yoffset,zoffset,width,height,depth,format,
             type,pixels);
  return;
}

/* _glVertex2_ListExec @ 0xa1bcc (84 bytes) */
int _glVertex2_ListExec(glContext, listRecord)
  int glContext;
  float *listRecord;
{
  code *vertexFunc;
  
  vertexFunc = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    vertexFunc = *(code **)(glContext + 0x28);
  }
  ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)*listRecord,(double)listRecord[1],(double)*(float *)(glContext + 0x20),(double)*(float *)(glContext + 0x24));
  return 8;
}

/* _glVertex4_ListExec @ 0xa1c20 (80 bytes) */
int _glVertex4_ListExec(glContext, listRecord)
  int glContext;
  float *listRecord;
{
  code *vertexFunc;
  
  vertexFunc = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    vertexFunc = *(code **)(glContext + 0x28);
  }
  ((void (*)(int,int,int,int,int,int,double,double,double,double))vertexFunc)(glContext,0,0,0,0,*(int *)(glContext + 0x4858),(double)*listRecord,(double)listRecord[1],(double)listRecord[2],(double)listRecord[3]);
  return 0x10;
}

/* _glVertex2d_Comp @ 0xa1c70 (108 bytes) */
float * _glVertex2d_Comp(undefined4 glContext,double x,double y)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glVertex2_ListExec_00110418,8);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)x;
    listRecord[1] = (float)y;
  }
  return listRecord;
}

/* _glVertex2d_CompExec @ 0xa1cdc (80 bytes) */
void _glVertex2d_CompExec(undefined4 glContext,double x,double y)
{
  ((float * (*)())_glVertex2d_Comp)(glContext,x,y);
  ((void (*)())_glVertex2d_Exec)(glContext,x,y);
  return;
}

/* _glVertex2dv_Exec @ 0xa1d2c (60 bytes) */
void _glVertex2dv_Exec(int glContext,double *v,int a5,int a6,int a7,int a8)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x28);
  }
                    
                    
  ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,v,a5,a6,a7,*(int *)(glContext + 0x4858),(double)(float)*v,(double)(float)v[1],(double)*(float *)(glContext + 0x20),(double)*(float *)(glContext + 0x24));
  return;
}

/* _glVertex2dv_Comp @ 0xa1d68 (96 bytes) */
int _glVertex2dv_Comp(glContext, v)
  undefined4 glContext;
  double *v;
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glVertex2_ListExec_00110418,8);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)*v;
    listRecord[1] = (float)v[1];
  }
  return listRecord;
}

/* _glVertex2dv_CompExec @ 0xa1dc8 (56 bytes) */
void _glVertex2dv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glVertex2dv_Comp)(glContext,v);
  ((void (*)())_glVertex2dv_Exec)(glContext,v);
  return;
}

/* _glVertex3dv_Exec @ 0xa1e00 (64 bytes) */
void _glVertex3dv_Exec(int glContext,double *v,int a5,int a6,int a7,int a8)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x28);
  }
                    
                    
  ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,v,a5,a6,a7,*(int *)(glContext + 0x4858),(double)(float)*v,(double)(float)v[1],(double)(float)v[2],(double)*(float *)(glContext + 0x24));
  return;
}

/* _glVertex3dv_Comp @ 0xa1e40 (108 bytes) */
int _glVertex3dv_Comp(glContext, v)
  undefined4 glContext;
  double *v;
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glVertex3_ListExec_00110414,0xc);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)*v;
    listRecord[1] = (float)v[1];
    listRecord[2] = (float)v[2];
  }
  return listRecord;
}

/* _glVertex3dv_CompExec @ 0xa1eac (56 bytes) */
void _glVertex3dv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glVertex3dv_Comp)(glContext,v);
  ((void (*)())_glVertex3dv_Exec)(glContext,v);
  return;
}

/* _glVertex4d_Exec @ 0xa1ee4 (48 bytes) */
void _glVertex4d_Exec(int glContext,int a4,int a5,int a6,int a7,int a8,double x,double y,double z,double w)
{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x28);
  }
                    
                    
  ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,a4,a5,a6,a7,*(int *)(glContext + 0x4858),(double)(float)x,(double)(float)y,(double)(float)z,(double)(float)w);
  return;
}

/* _glVertex4d_Comp @ 0xa1f14 (108 bytes) */
void _glVertex4d_Comp(undefined4 glContext,double x,double y,double z,double w)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glVertex4_ListExec_00110410,0x10);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)x;
    listRecord[1] = (float)y;
    listRecord[2] = (float)z;
    listRecord[3] = (float)w;
  }
  return;
}

/* _glVertex4d_CompExec @ 0xa1f80 (96 bytes) */
void _glVertex4d_CompExec(undefined4 glContext,double x,double y,double z,double w)
{
  ((void (*)())_glVertex4d_Comp)(glContext,x,y,z,w);
  ((void (*)())_glVertex4d_Exec)(glContext,x,y,z,w);
  return;
}

/* _glVertex4dv_Exec @ 0xa1fe0 (64 bytes) */
void _glVertex4dv_Exec(int glContext,double *v,int a5,int a6,int a7,int a8)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x28);
  }
                    
                    
  ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,v,a5,a6,a7,*(int *)(glContext + 0x4858),(double)(float)*v,(double)(float)v[1],(double)(float)v[2],(double)(float)v[3]);
  return;
}

/* _glVertex4dv_Comp @ 0xa2020 (120 bytes) */
int _glVertex4dv_Comp(glContext, v)
  undefined4 glContext;
  double *v;
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glVertex4_ListExec_00110410,0x10);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)*v;
    listRecord[1] = (float)v[1];
    listRecord[2] = (float)v[2];
    listRecord[3] = (float)v[3];
  }
  return listRecord;
}

/* _glVertex4dv_CompExec @ 0xa2098 (56 bytes) */
void _glVertex4dv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glVertex4dv_Comp)(glContext,v);
  ((void (*)())_glVertex4dv_Exec)(glContext,v);
  return;
}

/* _glVertex2f_Comp @ 0xa20d0 (100 bytes) */
float * _glVertex2f_Comp(undefined4 glContext,float x,float y)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glVertex2_ListExec_00110418,8);
  if (listRecord != (float *)0x0) {
    listRecord[1] = (float)y;
    *listRecord = (float)x;
  }
  return listRecord;
}

/* _glVertex2f_CompExec @ 0xa2134 (80 bytes) */
void _glVertex2f_CompExec(undefined4 glContext,float x,float y)
{
  ((float * (*)())_glVertex2f_Comp)(glContext,x,y);
  ((void (*)())_glVertex2f_Exec)(glContext,x,y);
  return;
}

/* _glVertex2fv_Exec @ 0xa2184 (52 bytes) */
void _glVertex2fv_Exec(int glContext,float *v,int a5,int a6,int a7,int a8)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x28);
  }
                    
                    
  ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,v,a5,a6,a7,*(int *)(glContext + 0x4858),(double)*v,(double)v[1],(double)*(float *)(glContext + 0x20),(double)*(float *)(glContext + 0x24));
  return;
}

/* _glVertex2fv_Comp @ 0xa21b8 (88 bytes) */
int _glVertex2fv_Comp(glContext, v)
  undefined4 glContext;
  undefined4 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertex2_ListExec_00110418,8);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = *v;
    listRecord[1] = v[1];
  }
  return listRecord;
}

/* _glVertex2fv_CompExec @ 0xa2210 (56 bytes) */
void _glVertex2fv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glVertex2fv_Comp)(glContext,v);
  ((void (*)())_glVertex2fv_Exec)(glContext,v);
  return;
}

/* _glVertex3fv_Exec @ 0xa2248 (52 bytes) */
void _glVertex3fv_Exec(int glContext,float *v,int a5,int a6,int a7,int a8)
{
  double unusedFloatArg1; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x4884);
  if (*(int *)(glContext + 0x4858) == *(int *)(glContext + 0x485c)) {
    UNRECOVERED_JUMPTABLE = *(code **)(glContext + 0x28);
  }
                    
                    
  ((void (*)(int,int,int,int,int,int,double,double,double,double))UNRECOVERED_JUMPTABLE)(glContext,v,a5,a6,a7,*(int *)(glContext + 0x4858),(double)*v,(double)v[1],(double)v[2],(double)*(float *)(glContext + 0x24));
  return;
}

/* _glVertex3fv_Comp @ 0xa227c (96 bytes) */
int _glVertex3fv_Comp(glContext, v)
  undefined4 glContext;
  undefined4 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glVertex3_ListExec_00110414,0xc);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = *v;
    listRecord[1] = v[1];
    listRecord[2] = v[2];
  }
  return listRecord;
}

/* _glVertex3fv_CompExec @ 0xa22dc (56 bytes) */
void _glVertex3fv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glVertex3fv_Comp)(glContext,v);
  ((void (*)())_glVertex3fv_Exec)(glContext,v);
  return;
}

/* _glVertex4f_Comp @ 0xa2314 (92 bytes) */
void _glVertex4f_Comp(undefined4 glContext,float x,float y,float z,float w)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glVertex4_ListExec_00110410,0x10);
  if (listRecord != (float *)0x0) {
    listRecord[3] = (float)w;
    *listRecord = (float)x;
    listRecord[1] = (float)y;
    listRecord[2] = (float)z;
  }
  return;
}

