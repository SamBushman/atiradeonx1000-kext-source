#include "decls.h"

/* _glResetHistogram_Comp @ 0x690f0 (76 bytes) */
int _glResetHistogram_Comp(glContext, target)
  undefined4 glContext;
  undefined4 target;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glResetHistogram_ListExec_00110110,0x10);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
  }
  return listRecord;
}

/* _glResetMinmax_Comp @ 0x6913c (76 bytes) */
int _glResetMinmax_Comp(glContext, target)
  undefined4 glContext;
  undefined4 target;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glResetMinmax_ListExec_0011010c,0xc);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
  }
  return listRecord;
}

/* _glConvolutionFilter1D_Exec @ 0x69188 (376 bytes) */
void _glConvolutionFilter1D_Exec(glContext, target, internalformat, width, format, type, image)
  int glContext;
  int target;
  undefined4 internalformat;
  uint width;
  undefined4 format;
  undefined4 type;
  int image;
{
  undefined4 glErrorCode;
  int internalFormat;
  int hasValidTypeFormat;
  int pixelUnpackBuffer;
  int imageEndOffset;
  int elementSize;
  int unpackBufferSize;
  double bytesPerElement;
  
  internalFormat = _gleImagingTexFormatToInternal(internalformat);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((target != 0x8010) || (internalFormat == 0)) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    hasValidTypeFormat = _CheckTypeFormat(type,format);
    if (hasValidTypeFormat != 0) {
      if (0xb < width) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
      if (pixelUnpackBuffer == 0) {
callConvolutionFilter1D:
        _gleConvolutionFilter1D(glContext,0x8010,internalFormat,width,format,type,image);
        return;
      }
      imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,1,format,type,image);
      unpackBufferSize = *(int *)(pixelUnpackBuffer + 0x38);
      bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
      elementSize = (int)bytesPerElement;
      if (imageEndOffset <= unpackBufferSize) {
        if (elementSize == 0) {
          elementSize = _glePixelBytes(format,type);
        }
        if (image == (image / elementSize) * elementSize) {
          if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
            _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
          }
          image = image + *(int *)(pixelUnpackBuffer + 0x30);
          goto callConvolutionFilter1D;
        }
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glConvolutionFilter2D_Exec @ 0x69300 (408 bytes) */
void _glConvolutionFilter2D_Exec(glContext, target, internalformat, width, height, format, type, image)
  int glContext;
  int target;
  undefined4 internalformat;
  int width;
  int height;
  undefined4 format;
  undefined4 type;
  int image;
{
  undefined4 glErrorCode;
  int internalFormat;
  int typeFormatValid;
  int pixelUnpackBuffer;
  int imageEndOffset;
  int elementBytes;
  int unpackBufferSize;
  double bytesPerElement;
  
  internalFormat = _gleImagingTexFormatToInternal(internalformat);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((target != 0x8011) || (internalFormat == 0)) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    typeFormatValid = _CheckTypeFormat(type,format);
    if (typeFormatValid != 0) {
      if ((((0xb < width) || (0xb < height)) || (width < 0)) || (height < 0)) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
      if (pixelUnpackBuffer == 0) {
callConvolutionFilter2D:
        _gleConvolutionFilter2D(glContext,0x8011,internalFormat,width,height,format,type,image);
        return;
      }
      imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,height,format,type,image);
      unpackBufferSize = *(int *)(pixelUnpackBuffer + 0x38);
      bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
      elementBytes = (int)bytesPerElement;
      if (imageEndOffset <= unpackBufferSize) {
        if (elementBytes == 0) {
          elementBytes = _glePixelBytes(format,type);
        }
        if (image == (image / elementBytes) * elementBytes) {
          if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
            _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
          }
          image = image + *(int *)(pixelUnpackBuffer + 0x30);
          goto callConvolutionFilter2D;
        }
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glConvolutionParameteri_Exec @ 0x69498 (176 bytes) */
void _glConvolutionParameteri_Exec(glContext, target, pname, params)
  int glContext;
  uint target;
  int pname;
  undefined4 params;
{
  undefined4 glErrorCode;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((target - 0x8010 < 3) && (pname == 0x8013)) {
      if (target == 0x8011) {
        *(undefined2 *)(glContext + 0x3308) = (*(unsigned short *)((unsigned char *)&(params) + 2));
        return;
      }
      if (target < 0x8012) {
        if (target == 0x8010) {
          *(undefined2 *)(glContext + 13000) = (*(unsigned short *)((unsigned char *)&(params) + 2));
          return;
        }
      }
      else if (target == 0x8012) {
        *(undefined2 *)(glContext + 0x3348) = (*(unsigned short *)((unsigned char *)&(params) + 2));
        return;
      }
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

/* _glConvolutionParameteriv_Exec @ 0x69548 (692 bytes) */
void _glConvolutionParameteriv_Exec(glContext, target, pname, params)
  int glContext;
  uint target;
  uint pname;
  uint *params;
{
  double intToDoubleMagic;
  undefined4 glErrorCode;
  float *convolutionState;
  
  intToDoubleMagic = DOUBLE_00108d58;
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8011) {
      convolutionState = (float *)(glContext + 0x32d8);
applyConvolutionParameteriv:
      if (pname == 0x8015) {
        convolutionState[5] = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
        convolutionState[7] = (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic);
        convolutionState[9] = (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic);
        convolutionState[0xb] = (float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic);
        return;
      }
      if (pname < 0x8016) {
        if (pname == 0x8014) {
          convolutionState[4] = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
          convolutionState[6] = (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic);
          convolutionState[8] = (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic);
          convolutionState[10] = (float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic);
          return;
        }
      }
      else if (pname == 0x8154) {
        *convolutionState = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
        convolutionState[1] = (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic);
        convolutionState[2] = (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic);
        convolutionState[3] = (float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic);
        return;
      }
      ((void (*)())_glConvolutionParameteri_Exec)(glContext,target,pname,*params);
      return;
    }
    if (target < 0x8012) {
      if (target == 0x8010) {
        convolutionState = (float *)(glContext + 0x3298);
        goto applyConvolutionParameteriv;
      }
    }
    else if (target == 0x8012) {
      convolutionState = (float *)(glContext + 0x3318);
      goto applyConvolutionParameteriv;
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

/* _glConvolutionParameterf_Exec @ 0x697fc (44 bytes) */
void _glConvolutionParameterf_Exec(undefined4 glContext,undefined4 target,undefined4 pname,double params)
{
  ((void (*)())_glConvolutionParameteri_Exec)(glContext,target,pname,(int)params);
  return;
}

/* _glConvolutionParameterfv_Exec @ 0x69828 (324 bytes) */
void _glConvolutionParameterfv_Exec(glContext, target, pname, params)
  int glContext;
  uint target;
  uint pname;
  float *params;
{
  undefined4 glErrorCode;
  float *convolutionState;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8011) {
      convolutionState = (float *)(glContext + 0x32d8);
applyConvolutionParameterfv:
      if (pname == 0x8015) {
        convolutionState[5] = *params;
        convolutionState[7] = params[1];
        convolutionState[9] = params[2];
        convolutionState[0xb] = params[3];
        return;
      }
      if (pname < 0x8016) {
        if (pname == 0x8014) {
          convolutionState[4] = *params;
          convolutionState[6] = params[1];
          convolutionState[8] = params[2];
          convolutionState[10] = params[3];
          return;
        }
      }
      else if (pname == 0x8154) {
        *convolutionState = *params;
        convolutionState[1] = params[1];
        convolutionState[2] = params[2];
        convolutionState[3] = params[3];
        return;
      }
      ((void (*)())_glConvolutionParameterf_Exec)(glContext,target,pname,(double)*params);
      return;
    }
    if (target < 0x8012) {
      if (target == 0x8010) {
        convolutionState = (float *)(glContext + 0x3298);
        goto applyConvolutionParameterfv;
      }
    }
    else if (target == 0x8012) {
      convolutionState = (float *)(glContext + 0x3318);
      goto applyConvolutionParameterfv;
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

/* _glCopyConvolutionFilter1D_Exec @ 0x6996c (824 bytes) */
void _glCopyConvolutionFilter1D_Exec(glContext, target, internalformat, x, y, width)
  int glContext;
  int target;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  uint width;
{
  int remaining;
  int loopIndex;
  undefined4 glErrorCode;
  bool rendererInfoByte79Clear;
  bool noStateChangePending;
  char rendererInfoByte79;
  undefined4 xCopy;
  int *dirtyBitArrayCursor;
  int internalFormat;
  int dirtyBitArrayWord;
  int framebufferObject;
  undefined4 yCopy;
  int matrixChangeBits;
  uint widthCopy;
  uint dispatchFlags;
  uint changeWord3;
  int *changeWordCursor;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterLatestCall;
  double f1AfterCall3;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  undefined1 floatPixelRowBuffer [188];
  
  xCopy = x;
  yCopy = y;
  widthCopy = width;
  internalFormat = _gleImagingTexFormatToInternal(internalformat);
  f1AfterLatestCall = f1AfterCall;
  if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
    matrixChangeBits = *(int *)(glContext + 0x50ac);
    if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
      _gleUpdateMatrixFunc(glContext);
      f1AfterLatestCall = f1AfterCall1;
    }
    if (*(char *)(glContext + 0x4691) != '\0') {
      framebufferObject = *(int *)(glContext + 0x744c);
      changeWordCursor = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,internalformat,xCopy,yCopy,widthCopy,matrixChangeBits,f1AfterLatestCall,incomingFpr2,incomingFpr3,incomingFpr4,
                   incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
        f1AfterLatestCall = f1AfterLatestCall;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        changeWord3 = *(uint *)(glContext + 0x31c);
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
        changeWord3 = *(uint *)(glContext + 0x31c);
        if ((changeWord3 & 0x15555) != 0) {
          if (*(char *)(glContext + 0x2e54) != '\0') {
            f1AfterLatestCall = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
          }
          if (*(char *)(glContext + 0x3094) != '\0') {
            f1AfterLatestCall = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
          }
          goto loadChangeWord3NoPending;
        }
      }
      rendererInfoByte79Clear = rendererInfoByte79 == '\0';
      if (rendererInfoByte79Clear) {
        changeWord3 = changeWord3 & 0x17000000;
      }
      else {
        changeWord3 = changeWord3 & 0x17ffffff;
      }
      if (rendererInfoByte79Clear) {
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
             (f1AfterLatestCall = f1AfterCall3, (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0')))
          {
            if ((dispatchFlags & 4) == 0) {
              dispatchFlags = dispatchFlags & 0xfffffffe;
              *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
            }
            f1AfterLatestCall = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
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
          f1AfterLatestCall = (double)_gleSwitchToNonRevertRenderer(glContext);
        }
        remaining = 0x13;
        do {
          *changeWordCursor = 0;
          changeWordCursor = changeWordCursor + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
      }
    }
  }
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((target == 0x8010) && (internalFormat != 0)) {
      if (width < 0xc) {
        ((void (*)())_glReadPixels_Exec)(glContext,x,y,width,1,internalFormat,0x1406,floatPixelRowBuffer,f1AfterLatestCall,incomingFpr2,
                           incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
        ((void (*)())_glConvolutionFilter1D_Exec)(glContext,0x8010,internalFormat,width,internalFormat,0x1406,floatPixelRowBuffer);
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
      glErrorCode = 0x500;
    }
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glCopyConvolutionFilter2D_Exec @ 0x69ca4 (856 bytes) */
void _glCopyConvolutionFilter2D_Exec(glContext, target, internalformat, x, y, width, height)
  int glContext;
  int target;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  int width;
  int height;
{
  int remaining;
  int loopIndex;
  undefined4 glErrorCode;
  bool rendererInfoByte79Clear;
  bool noStateChangePending;
  char rendererInfoByte79;
  undefined4 xCopy;
  int *dirtyBitArrayCursor;
  int internalFormat;
  int framebufferObject;
  undefined4 yCopy;
  int dirtyBitArrayWord;
  int matrixChangeBits;
  int widthCopy;
  uint dispatchFlags;
  uint changeWord3;
  int *changeWordCursor;
  double f1AfterCall;
  double f1AfterCall1;
  double f1AfterCall2;
  double f1AfterLatestCall;
  double f1AfterCall3;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  undefined1 floatPixelBlockBuffer [1944];
  
  xCopy = x;
  yCopy = y;
  widthCopy = width;
  internalFormat = _gleImagingTexFormatToInternal(internalformat);
  f1AfterLatestCall = f1AfterCall;
  if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
    matrixChangeBits = *(int *)(glContext + 0x50ac);
    if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
      _gleUpdateMatrixFunc(glContext);
      f1AfterLatestCall = f1AfterCall1;
    }
    if (*(char *)(glContext + 0x4691) != '\0') {
      framebufferObject = *(int *)(glContext + 0x744c);
      changeWordCursor = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,internalformat,xCopy,yCopy,widthCopy,matrixChangeBits,f1AfterLatestCall,incomingFpr2,incomingFpr3,incomingFpr4,
                   incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
        f1AfterLatestCall = f1AfterLatestCall;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        changeWord3 = *(uint *)(glContext + 0x31c);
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
        changeWord3 = *(uint *)(glContext + 0x31c);
        if ((changeWord3 & 0x15555) != 0) {
          if (*(char *)(glContext + 0x2e54) != '\0') {
            f1AfterLatestCall = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2c20,0);
          }
          if (*(char *)(glContext + 0x3094) != '\0') {
            f1AfterLatestCall = (double)_gleUpdateLightRGBASums(glContext,glContext + 0x2e60,1);
          }
          goto loadChangeWord3NoPending;
        }
      }
      rendererInfoByte79Clear = rendererInfoByte79 == '\0';
      if (rendererInfoByte79Clear) {
        changeWord3 = changeWord3 & 0x17000000;
      }
      else {
        changeWord3 = changeWord3 & 0x17ffffff;
      }
      if (rendererInfoByte79Clear) {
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
             (f1AfterLatestCall = f1AfterCall3, (dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0')))
          {
            if ((dispatchFlags & 4) == 0) {
              dispatchFlags = dispatchFlags & 0xfffffffe;
              *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
            }
            f1AfterLatestCall = (double)_gleUpdateDispatchCodeChange(glContext,dispatchFlags);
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
          f1AfterLatestCall = (double)_gleSwitchToNonRevertRenderer(glContext);
        }
        remaining = 0x13;
        do {
          *changeWordCursor = 0;
          changeWordCursor = changeWordCursor + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
      }
    }
  }
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((target == 0x8011) && (internalFormat != 0)) {
      if (((width < 0xc) && (height < 0xc)) && ((-1 < width && (-1 < height)))) {
        ((void (*)())_glReadPixels_Exec)(glContext,x,y,width,height,internalFormat,0x1406,floatPixelBlockBuffer,f1AfterLatestCall,
                           incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
        ((void (*)())_glConvolutionFilter2D_Exec)(glContext,0x8011,internalFormat,width,height,internalFormat,0x1406,floatPixelBlockBuffer);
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
      glErrorCode = 0x500;
    }
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetConvolutionFilter_Exec @ 0x69ffc (340 bytes) */
void _glGetConvolutionFilter_Exec(glContext, target, format, type, image)
  int glContext;
  int target;
  undefined4 format;
  undefined4 type;
  int image;
{
  undefined4 glErrorCode;
  int filterRecordThenImageEndOffset;
  int typeFormatOkThenPixelPackBuffer;
  int elementSize;
  double bytesPerElement;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (1 < target - 0x8010U) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    typeFormatOkThenPixelPackBuffer = _CheckTypeFormat(format,type);
    if (typeFormatOkThenPixelPackBuffer != 0) {
      typeFormatOkThenPixelPackBuffer = *(int *)(glContext + 0x4a68);
      if (typeFormatOkThenPixelPackBuffer == 0) {
callGetConvolutionFilter:
        _gleGetConvolutionFilter(glContext,target,format,type,image);
        return;
      }
      bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
      filterRecordThenImageEndOffset = glContext + 0x3298;
      elementSize = (int)bytesPerElement;
      if (target != 0x8010) {
        filterRecordThenImageEndOffset = glContext + 0x32d8;
      }
      filterRecordThenImageEndOffset = _gleOffsetLimitImage
                        (glContext + 0x31b0,*(undefined4 *)(filterRecordThenImageEndOffset + 0x38),
                         *(undefined4 *)(filterRecordThenImageEndOffset + 0x3c),format,type,image);
      if (filterRecordThenImageEndOffset <= *(int *)(typeFormatOkThenPixelPackBuffer + 0x38)) {
        if (elementSize == 0) {
          elementSize = _glePixelBytes(format,type);
        }
        if (image == (image / elementSize) * elementSize) {
          if (*(int *)(typeFormatOkThenPixelPackBuffer + 0x40) != 0) {
            _gleSynchronizePluginBuffer(glContext,typeFormatOkThenPixelPackBuffer + 0x10);
          }
          image = image + *(int *)(typeFormatOkThenPixelPackBuffer + 0x30);
          goto callGetConvolutionFilter;
        }
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetConvolutionParameteriv_Exec @ 0x6a150 (568 bytes) */
void _glGetConvolutionParameteriv_Exec(glContext, target, pname, params)
  int glContext;
  uint target;
  uint pname;
  float *params;
{
  undefined4 glErrorCode;
  float resultWord;
  float fourthComponentWord;
  float *filterState;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (target == 0x8011) {
    filterState = (float *)(glContext + 0x32d8);
queryConvolutionParameter:
    if (pname == 0x8018) {
      resultWord = filterState[0xe];
      goto storeResultWord;
    }
    if (0x8018 < pname) {
      if (pname != 0x801a) {
        if (pname < 0x801a) {
          resultWord = filterState[0xf];
          goto storeResultWord;
        }
        if (pname != 0x801b) {
          if (pname == 0x8154) {
            *params = GH_U2F((unsigned int)((int)*filterState));
            params[1] = GH_U2F((unsigned int)((int)filterState[1]));
            params[2] = GH_U2F((unsigned int)((int)filterState[2]));
            fourthComponentWord = filterState[3];
            goto storeFourthComponent;
          }
          goto errorInvalidEnum;
        }
      }
      resultWord = 1.54143e-44;
storeResultWord:
      *params = resultWord;
      return;
    }
    if (pname == 0x8014) {
      *params = GH_U2F((unsigned int)((int)filterState[4]));
      params[1] = GH_U2F((unsigned int)((int)filterState[6]));
      params[2] = GH_U2F((unsigned int)((int)filterState[8]));
      fourthComponentWord = filterState[10];
storeFourthComponent:
      params[3] = GH_U2F((unsigned int)((int)fourthComponentWord));
      return;
    }
    if (pname < 0x8015) {
      if (pname == 0x8013) {
        resultWord = GH_U2F((unsigned int)((uint)*(ushort *)(filterState + 0xc)));
        goto storeResultWord;
      }
    }
    else {
      if (pname == 0x8015) {
        *params = GH_U2F((unsigned int)((int)filterState[5]));
        params[1] = GH_U2F((unsigned int)((int)filterState[7]));
        params[2] = GH_U2F((unsigned int)((int)filterState[9]));
        fourthComponentWord = filterState[0xb];
        goto storeFourthComponent;
      }
      if (pname == 0x8017) {
        resultWord = GH_U2F((unsigned int)((uint)*(ushort *)((int)filterState + 0x32)));
        goto storeResultWord;
      }
    }
  }
  else if (target < 0x8012) {
    if (target == 0x8010) {
      filterState = (float *)(glContext + 0x3298);
      goto queryConvolutionParameter;
    }
  }
  else if (target == 0x8012) {
    filterState = (float *)(glContext + 0x3318);
    goto queryConvolutionParameter;
  }
errorInvalidEnum:
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x500;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetConvolutionParameterfv_Exec @ 0x6a388 (404 bytes) */
void _glGetConvolutionParameterfv_Exec(glContext, target, pname, params)
  int glContext;
  uint target;
  uint pname;
  float *params;
{
  float alphaComponent;
  undefined4 glErrorCode;
  float *convolutionState;
  uint intParams [4];
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (target != 0x8011) {
    if (target < 0x8012) {
      if (target == 0x8010) {
        convolutionState = (float *)(glContext + 0x3298);
        goto queryConvolutionParameter;
      }
    }
    else if (target == 0x8012) {
      convolutionState = (float *)(glContext + 0x3318);
      goto queryConvolutionParameter;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  convolutionState = (float *)(glContext + 0x32d8);
queryConvolutionParameter:
  if (pname != 0x8015) {
    if (pname < 0x8016) {
      if (pname == 0x8014) {
        *params = convolutionState[4];
        params[1] = convolutionState[6];
        params[2] = convolutionState[8];
        alphaComponent = convolutionState[10];
        goto storeAlphaComponent;
      }
    }
    else if (pname == 0x8154) {
      *params = *convolutionState;
      params[1] = convolutionState[1];
      params[2] = convolutionState[2];
      alphaComponent = convolutionState[3];
      goto storeAlphaComponent;
    }
    ((void (*)())_glGetConvolutionParameteriv_Exec)(glContext,target,pname,intParams);
    *params = (float)((double)CONCAT44(0x43300000,intParams[0] ^ 0x80000000) - DOUBLE_00108d58);
    return;
  }
  *params = convolutionState[5];
  params[1] = convolutionState[7];
  params[2] = convolutionState[9];
  alphaComponent = convolutionState[0xb];
storeAlphaComponent:
  params[3] = alphaComponent;
  return;
}

/* _glGetSeparableFilter_Exec @ 0x6a51c (400 bytes) */
void _glGetSeparableFilter_Exec(glContext, target, format, type, row, column, span)
  int glContext;
  int target;
  undefined4 format;
  undefined4 type;
  int row;
  int column;
  undefined4 span;
{
  undefined4 glErrorCode;
  int typeFormatValid;
  int pixelPackBuffer;
  int rowEndOffset;
  int columnEndOffset;
  int elementBytes;
  int packBufferSize;
  double bytesPerElement;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target != 0x8012) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    typeFormatValid = _CheckTypeFormat(type,format);
    if (typeFormatValid != 0) {
      pixelPackBuffer = *(int *)(glContext + 0x4a68);
      if (pixelPackBuffer == 0) {
callGetSeparableFilter:
        _gleGetSeparableFilter(glContext,0x8012,format,type,row,column);
        return;
      }
      rowEndOffset = _gleOffsetLimitImage
                        (glContext + 0x31b0,*(undefined4 *)(glContext + 0x3350),1,format,type,
                         row);
      columnEndOffset = _gleOffsetLimitImage
                        (glContext + 0x31b0,*(undefined4 *)(glContext + 0x3354),1,format,type,
                         column);
      packBufferSize = *(int *)(pixelPackBuffer + 0x38);
      bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
      elementBytes = (int)bytesPerElement;
      if ((rowEndOffset <= packBufferSize) && (columnEndOffset <= packBufferSize)) {
        if (elementBytes == 0) {
          elementBytes = _glePixelBytes(format,type);
        }
        if ((row == (row / elementBytes) * elementBytes) && (column == (column / elementBytes) * elementBytes)) {
          if (*(int *)(pixelPackBuffer + 0x40) != 0) {
            _gleSynchronizePluginBuffer(glContext,pixelPackBuffer + 0x10);
          }
          column = column + *(int *)(pixelPackBuffer + 0x30);
          row = row + *(int *)(pixelPackBuffer + 0x30);
          goto callGetSeparableFilter;
        }
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glSeparableFilter2D_Exec @ 0x6a6ac (480 bytes) */
void _glSeparableFilter2D_Exec(glContext, target, internalformat, width, height, format, type, row, column)
  int glContext;
  int target;
  undefined4 internalformat;
  int width;
  int height;
  undefined4 format;
  undefined4 type;
  int row;
  int column;
{
  undefined4 glErrorCode;
  int internalFormat;
  int checkTypeFormatResultThenPixelUnpackBuffer;
  int imageEndOffset;
  int imageEndOffset2;
  int elementSize;
  int unpackBufferSize;
  double bytesPerElement;
  
  internalFormat = _gleImagingTexFormatToInternal(internalformat);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((target != 0x8012) || (internalFormat == 0)) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    checkTypeFormatResultThenPixelUnpackBuffer = _CheckTypeFormat(type,format);
    if (checkTypeFormatResultThenPixelUnpackBuffer != 0) {
      if ((((0xb < width) || (0xb < height)) || (width < 0)) || (height < 0)) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      checkTypeFormatResultThenPixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
      if (checkTypeFormatResultThenPixelUnpackBuffer == 0) {
callSeparableFilter2D:
        _gleSeparableFilter2D(glContext,0x8012,internalFormat,width,height,format,type,row,column);
        return;
      }
      imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,1,format,type,row);
      imageEndOffset2 = _gleOffsetLimitImage(glContext + 0x31cc,height,1,format,type,column);
      unpackBufferSize = *(int *)(checkTypeFormatResultThenPixelUnpackBuffer + 0x38);
      bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
      elementSize = (int)bytesPerElement;
      if ((imageEndOffset <= unpackBufferSize) && (imageEndOffset2 <= unpackBufferSize)) {
        if (elementSize == 0) {
          elementSize = _glePixelBytes(format,type);
        }
        if ((row == (row / elementSize) * elementSize) && (column == (column / elementSize) * elementSize)) {
          if (*(int *)(checkTypeFormatResultThenPixelUnpackBuffer + 0x40) != 0) {
            _gleSynchronizePluginBuffer(glContext,checkTypeFormatResultThenPixelUnpackBuffer + 0x10);
          }
          column = column + *(int *)(checkTypeFormatResultThenPixelUnpackBuffer + 0x30);
          row = row + *(int *)(checkTypeFormatResultThenPixelUnpackBuffer + 0x30);
          goto callSeparableFilter2D;
        }
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetHistogram_Exec @ 0x6a88c (332 bytes) */
void _glGetHistogram_Exec(glContext, target, reset, format, type, values)
  int glContext;
  int target;
  undefined4 reset;
  undefined4 format;
  undefined4 type;
  int values;
{
  undefined4 glErrorCode;
  int typeFormatCheck;
  int pixelPackBuffer;
  int imageEndOffset;
  int elementSize;
  int packBufferSize;
  double bytesPerElement;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target != 0x8024) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    typeFormatCheck = _CheckTypeFormat(type,format);
    if (typeFormatCheck != 0) {
      if (*(int *)(glContext + 0x3388) < 1) {
        return;
      }
      pixelPackBuffer = *(int *)(glContext + 0x4a68);
      if (pixelPackBuffer == 0) {
callGetHistogram:
        _gleGetHistogram(glContext,0x8024,reset,format,type,values);
        return;
      }
      imageEndOffset = _gleOffsetLimitImage
                        (glContext + 0x31b0,*(int *)(glContext + 0x3388),1,format,type,values);
      packBufferSize = *(int *)(pixelPackBuffer + 0x38);
      bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
      elementSize = (int)bytesPerElement;
      if (imageEndOffset <= packBufferSize) {
        if (elementSize == 0) {
          elementSize = _glePixelBytes(format,type);
        }
        if (values == (values / elementSize) * elementSize) {
          if (*(int *)(pixelPackBuffer + 0x40) != 0) {
            _gleSynchronizePluginBuffer(glContext,pixelPackBuffer + 0x10);
          }
          values = values + *(int *)(pixelPackBuffer + 0x30);
          goto callGetHistogram;
        }
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetHistogramParameterfv_Exec @ 0x6a9d8 (100 bytes) */
void _glGetHistogramParameterfv_Exec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  float *params;
{
  uint intParams [3];
  
  ((void (*)())_glGetHistogramParameteriv_Exec)(glContext,target,pname,intParams);
  *params = (float)((double)CONCAT44(0x43300000,intParams[0] ^ 0x80000000) - DOUBLE_00108d58);
  return;
}

/* _glGetHistogramParameteriv_Exec @ 0x6aa3c (168 bytes) */
void _glGetHistogramParameteriv_Exec(glContext, target, pname, params)
  int glContext;
  int target;
  undefined4 pname;
  uint *params;
{
  undefined4 glErrorCode;
  uint parameterValue;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (1 < target - 0x8024U) {
switchD_0006aabc_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  switch(pname) {
  case 0x8026:
    parameterValue = *(uint *)(glContext + 0x3388);
    break;
  case 0x8027:
    parameterValue = (uint)*(ushort *)(glContext + 0x338c);
    break;
  case 0x8028:
  case 0x8029:
  case 0x802a:
  case 0x802b:
  case 0x802c:
    parameterValue = 0x20;
    break;
  case 0x802d:
    parameterValue = (uint)*(byte *)(glContext + 0x338e);
    break;
  default:
    goto switchD_0006aabc_default;
  }
  *params = parameterValue;
  return;
}

/* _glGetMinmax_Exec @ 0x6ab04 (292 bytes) */
void _glGetMinmax_Exec(glContext, target, reset, format, type, values)
  int glContext;
  int target;
  undefined4 reset;
  undefined4 format;
  undefined4 type;
  int values;
{
  undefined4 glErrorCode;
  int imageEndOffset;
  int elementBytes;
  int pixelPackBuffer;
  int packBufferSize;
  double bytesPerElement;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target != 0x802e) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
      goto storeGlErrorAndReturn;
    }
    pixelPackBuffer = *(int *)(glContext + 0x4a68);
    if (pixelPackBuffer == 0) {
callGetMinmax:
      _gleGetMinmax(glContext,0x802e,reset,format,type,values);
      return;
    }
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31b0,2,1,format,type,values);
    packBufferSize = *(int *)(pixelPackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    elementBytes = (int)bytesPerElement;
    if (imageEndOffset <= packBufferSize) {
      if (elementBytes == 0) {
        elementBytes = _glePixelBytes(format,type);
      }
      if (values == (values / elementBytes) * elementBytes) {
        if (*(int *)(pixelPackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelPackBuffer + 0x10);
        }
        values = values + *(int *)(pixelPackBuffer + 0x30);
        goto callGetMinmax;
      }
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetMinmaxParameteriv_Exec @ 0x6ac28 (128 bytes) */
void _glGetMinmaxParameteriv_Exec(glContext, target, pname, params)
  int glContext;
  int target;
  int pname;
  uint *params;
{
  undefined4 glErrorCode;
  uint minmaxFormatOrSink;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x802e) {
      if (pname == 0x802f) {
        minmaxFormatOrSink = (uint)*(ushort *)(glContext + 0x3380);
storeMinmaxParameter:
        *params = minmaxFormatOrSink;
        return;
      }
      if (pname == 0x8030) {
        minmaxFormatOrSink = (uint)*(byte *)(glContext + 0x3382);
        goto storeMinmaxParameter;
      }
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

/* _glGetMinmaxParameterfv_Exec @ 0x6aca8 (100 bytes) */
void _glGetMinmaxParameterfv_Exec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  float *params;
{
  uint intParams [3];
  
  ((void (*)())_glGetMinmaxParameteriv_Exec)(glContext,target,pname,intParams);
  *params = (float)((double)CONCAT44(0x43300000,intParams[0] ^ 0x80000000) - DOUBLE_00108d58);
  return;
}

/* _glHistogram_Exec @ 0x6ad0c (280 bytes) */
void _glHistogram_Exec(glContext, target, width, internalformat, sink)
  int glContext;
  undefined4 target;
  uint width;
  undefined4 internalformat;
  int sink;
{
  undefined4 allocatedBlock;
  undefined4 glErrorCode;
  int internalFormatCheck;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (((width & width - 1) == 0) && (-1 < (int)width)) {
      if ((int)width < 0x20001) {
        internalFormatCheck = _CheckInternalFormat(internalformat);
        if (internalFormatCheck != 0) {
          *(short *)(glContext + 0x338c) = (short)internalformat;
          *(byte *)(glContext + 0x338e) = (byte)((uint)-sink >> 0x1f);
          *(uint *)(glContext + 0x3388) = width;
          if (*(int *)(glContext + 0x3384) != 0) {
            _free(*(int *)(glContext + 0x3384));
          }
          if ((int)width < 1) {
            width = 1;
          }
          allocatedBlock = _calloc(width,0x10);
          *(undefined4 *)(glContext + 0x3384) = allocatedBlock;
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
        glErrorCode = 0x8031;
      }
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

/* _glMinmax_Exec @ 0x6ae24 (120 bytes) */
void _glMinmax_Exec(glContext, target, internalformat, sink)
  int glContext;
  int target;
  undefined4 internalformat;
  int sink;
{
  int formatValid;
  
  if ((target == 0x802e) && (formatValid = _CheckInternalFormat(internalformat), formatValid != 0)) {
    *(short *)(glContext + 0x3380) = (short)internalformat;
    *(byte *)(glContext + 0x3382) = (byte)((uint)-sink >> 0x1f);
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x500;
  }
  return;
}

/* _glResetHistogram_Exec @ 0x6ae9c (172 bytes) */
void _glResetHistogram_Exec(glContext, target)
  int glContext;
  int target;
{
  int glContextFloat20;
  int binByteOffset;
  undefined4 glErrorCode;
  int loopIndex;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x8024) {
      loopIndex = 0;
      if (0 < *(int *)(glContext + 0x3388)) {
        glContextFloat20 = (int)*(float *)(glContext + 0x20);
        do {
          binByteOffset = loopIndex * 0x10;
          loopIndex = loopIndex + 1;
          *(int *)(binByteOffset + *(int *)(glContext + 0x3384)) = glContextFloat20;
          *(int *)(binByteOffset + *(int *)(glContext + 0x3384) + 4) = glContextFloat20;
          *(int *)(binByteOffset + *(int *)(glContext + 0x3384) + 8) = glContextFloat20;
          *(int *)(binByteOffset + *(int *)(glContext + 0x3384) + 0xc) = glContextFloat20;
        } while (loopIndex < *(int *)(glContext + 0x3388));
        return;
      }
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

/* _glResetMinmax_Exec @ 0x6af48 (172 bytes) */
void _glResetMinmax_Exec(glContext, target)
  int glContext;
  int target;
{
  undefined4 glErrorCode;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (target == 0x802e) {
      **(undefined4 **)(glContext + 0x337c) = *(undefined4 *)(glContext + 0x24);
      *(undefined4 *)(*(int *)(glContext + 0x337c) + 4) = *(undefined4 *)(glContext + 0x24);
      *(undefined4 *)(*(int *)(glContext + 0x337c) + 8) = *(undefined4 *)(glContext + 0x24);
      *(undefined4 *)(*(int *)(glContext + 0x337c) + 0xc) = *(undefined4 *)(glContext + 0x24);
      *(undefined4 *)(*(int *)(glContext + 0x337c) + 0x10) = *(undefined4 *)(glContext + 0x20);
      *(undefined4 *)(*(int *)(glContext + 0x337c) + 0x14) = *(undefined4 *)(glContext + 0x20);
      *(undefined4 *)(*(int *)(glContext + 0x337c) + 0x18) = *(undefined4 *)(glContext + 0x20);
      *(undefined4 *)(*(int *)(glContext + 0x337c) + 0x1c) = *(undefined4 *)(glContext + 0x20);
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

/* _glConvolutionFilter1D_CompExec @ 0x6aff4 (96 bytes) */
void _glConvolutionFilter1D_CompExec(glContext, target, internalformat, width, format, type, image)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
  undefined4 width;
  undefined4 format;
  undefined4 type;
  undefined4 image;
{
  _glConvolutionFilter1D_Comp(glContext,target,internalformat,width,format,type,image);
  ((void (*)())_glConvolutionFilter1D_Exec)(glContext,target,internalformat,width,format,type,image);
  return;
}

/* _glConvolutionFilter2D_CompExec @ 0x6b054 (104 bytes) */
void _glConvolutionFilter2D_CompExec(glContext, target, internalformat, width, height, format, type, image)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
  undefined4 width;
  undefined4 height;
  undefined4 format;
  undefined4 type;
  undefined4 image;
{
  _glConvolutionFilter2D_Comp(glContext,target,internalformat,width,height,format,type,image);
  ((void (*)())_glConvolutionFilter2D_Exec)(glContext,target,internalformat,width,height,format,type,image);
  return;
}

/* _glConvolutionParameterf_CompExec @ 0x6b0bc (80 bytes) */
void _glConvolutionParameterf_CompExec(undefined4 glContext,undefined4 target,undefined4 pname,float params)
{
  ((undefined4 (*)())_glConvolutionParameterf_Comp)(glContext,target,pname,params);
  ((void (*)())_glConvolutionParameterf_Exec)(glContext,target,pname,params);
  return;
}

/* _glConvolutionParameterfv_CompExec @ 0x6b10c (72 bytes) */
void _glConvolutionParameterfv_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  _glConvolutionParameterfv_Comp(glContext,target,pname,params);
  ((void (*)())_glConvolutionParameterfv_Exec)(glContext,target,pname,params);
  return;
}

/* _glConvolutionParameteri_CompExec @ 0x6b154 (72 bytes) */
void _glConvolutionParameteri_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  _glConvolutionParameteri_Comp(glContext,target,pname,params);
  ((void (*)())_glConvolutionParameteri_Exec)(glContext,target,pname,params);
  return;
}

/* _glConvolutionParameteriv_CompExec @ 0x6b19c (72 bytes) */
void _glConvolutionParameteriv_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  _glConvolutionParameteriv_Comp(glContext,target,pname,params);
  ((void (*)())_glConvolutionParameteriv_Exec)(glContext,target,pname,params);
  return;
}

/* _glCopyConvolutionFilter1D_CompExec @ 0x6b1e4 (88 bytes) */
void _glCopyConvolutionFilter1D_CompExec(glContext, target, internalformat, x, y, width)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  undefined4 width;
{
  _glCopyConvolutionFilter1D_Comp(glContext,target,internalformat,x,y,width);
  ((void (*)())_glCopyConvolutionFilter1D_Exec)(glContext,target,internalformat,x,y,width);
  return;
}

/* _glCopyConvolutionFilter2D_CompExec @ 0x6b23c (96 bytes) */
void _glCopyConvolutionFilter2D_CompExec(glContext, target, internalformat, x, y, width, height)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
{
  _glCopyConvolutionFilter2D_Comp(glContext,target,internalformat,x,y,width,height);
  ((void (*)())_glCopyConvolutionFilter2D_Exec)(glContext,target,internalformat,x,y,width,height);
  return;
}

/* _glSeparableFilter2D_CompExec @ 0x6b29c (116 bytes) */
void _glSeparableFilter2D_CompExec(glContext, target, internalformat, width, height, format, type, row, column)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
  undefined4 width;
  undefined4 height;
  undefined4 format;
  undefined4 type;
  undefined4 row;
  undefined4 column;
{
  _glSeparableFilter2D_Comp(glContext,target,internalformat,width,height,format,type,row,column)
  ;
  ((void (*)())_glSeparableFilter2D_Exec)(glContext,target,internalformat,width,height,format,type,row,column)
  ;
  return;
}

/* _glHistogram_CompExec @ 0x6b310 (80 bytes) */
void _glHistogram_CompExec(glContext, target, width, internalformat, sink)
  undefined4 glContext;
  undefined4 target;
  undefined4 width;
  undefined4 internalformat;
  undefined4 sink;
{
  _glHistogram_Comp(glContext,target,width,internalformat,sink);
  ((void (*)())_glHistogram_Exec)(glContext,target,width,internalformat,sink);
  return;
}

/* _glMinmax_CompExec @ 0x6b360 (72 bytes) */
void _glMinmax_CompExec(glContext, target, internalformat, sink)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
  undefined4 sink;
{
  _glMinmax_Comp(glContext,target,internalformat,sink);
  ((void (*)())_glMinmax_Exec)(glContext,target,internalformat,sink);
  return;
}

/* _glResetHistogram_CompExec @ 0x6b3a8 (56 bytes) */
void _glResetHistogram_CompExec(glContext, target)
  undefined4 glContext;
  undefined4 target;
{
  ((int (*)())_glResetHistogram_Comp)(glContext,target);
  ((void (*)())_glResetHistogram_Exec)(glContext,target);
  return;
}

/* _glResetMinmax_CompExec @ 0x6b3e0 (56 bytes) */
void _glResetMinmax_CompExec(glContext, target)
  undefined4 glContext;
  undefined4 target;
{
  ((int (*)())_glResetMinmax_Comp)(glContext,target);
  ((void (*)())_glResetMinmax_Exec)(glContext,target);
  return;
}

/* _glLightf_ListExec @ 0x6b418 (52 bytes) */
int _glLightf_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  ((void (*)())_glLightf_Exec)(glContext,*recordedArgs,recordedArgs[1],(double)GH_U2F((unsigned int)(recordedArgs[2])));
  return 0xc;
}

/* _glLightf_Comp @ 0x6b44c (100 bytes) */
undefined4 * _glLightf_Comp(undefined4 glContext,undefined4 light,undefined4 pname,float param)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glLightf_ListExec_00110144,0xc);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[2] = (float)param;
    *listRecord = light;
    listRecord[1] = pname;
  }
  return listRecord;
}

/* _glLightf_Exec @ 0x6b4b0 (724 bytes) */
void _glLightf_Exec(int glContext,int light,undefined4 pname,double param)
{
  byte dirtyBitIndex;
  byte dirtyBitIndex2;
  undefined4 glErrorCode;
  int lightRecord;
  int dirtyWord348Ptr;
  int glContextWord5424;
  int dirtyWordPtr;
  uint lightIndex;
  double cosValue;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  lightIndex = light - 0x4000;
  if (lightIndex < 8) {
    lightRecord = glContext + lightIndex * 0x80;
    switch(pname) {
    case 0x1205:
      if ((!(param < (double)FLOAT_00108e50)) &&
         (!((double)(float)((double)CONCAT44(0x43300000,
                                             *(uint *)(*(int *)(glContext + 0x468c) + 0xa4) ^
                                             0x80000000) - DOUBLE_00108d58) < param))) {
        *(float *)(lightRecord + 0x287c) = (float)param;
        _gleUpdateLightExponents(glContext,lightIndex);
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25d);
        }
        else {
          dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x291);
        }
        dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        glContextWord5424 = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex2 = *(byte *)(lightIndex * 7 + glContextWord5424 + 0x25d);
        goto markLightDirtyBit;
      }
      break;
    case 0x1206:
      if (((double)FLOAT_00108e50 <= param) && (param <= (double)FLOAT_00108e88)) {
        *(float *)(lightRecord + 0x2890) = (float)param;
        cosValue = _cos((double)(float)(param * (double)FLOAT_00108e84));
        *(float *)(lightRecord + 0x286c) = (float)cosValue;
      }
      else {
        if (param != (double)FLOAT_00108e8c) break;
        *(undefined4 *)(lightRecord + 0x286c) = 0xbf800000;
        *(undefined4 *)(lightRecord + 0x2890) = 0;
      }
      _gleUpdateLightExponents(glContext,lightIndex);
      if (*(int *)(glContext + 0x5434) == 0) {
        dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25c);
      }
      else {
        dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x290);
      }
      dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      glContextWord5424 = *(int *)(glContext + 0x5424);
      *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
      dirtyBitIndex2 = *(byte *)(lightIndex * 7 + glContextWord5424 + 0x25c);
markLightDirtyBit:
      dirtyWord348Ptr = (dirtyBitIndex2 >> 3 & 0x1c) + glContext;
      *(uint *)(dirtyWord348Ptr + 0x348) = *(uint *)(dirtyWord348Ptr + 0x348) | 1 << (dirtyBitIndex2 & 0x1f);
markLightChanged:
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 4 << (lightIndex * 2 & 0x3e);
      return;
    case 0x1207:
      if (!(param < (double)FLOAT_00108e50)) {
        *(float *)(lightRecord + 0x2870) = (float)param;
updateLightAttenuation:
        _gleUpdateLightAttenuation(glContext,lightIndex);
        goto markLightChanged;
      }
      break;
    case 0x1208:
      if (!(param < (double)FLOAT_00108e50)) {
        *(float *)(lightRecord + 0x2874) = (float)param;
        goto updateLightAttenuation;
      }
      break;
    case 0x1209:
      if (!(param < (double)FLOAT_00108e50)) {
        *(float *)(lightRecord + 0x2878) = (float)param;
        goto updateLightAttenuation;
      }
      break;
    default:
      goto switchD_0006b52c_default;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
  }
  else {
switchD_0006b52c_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glLightf_CompExec @ 0x6b798 (80 bytes) */
void _glLightf_CompExec(undefined4 glContext,undefined4 light,undefined4 pname,float param)
{
  ((undefined4 * (*)())_glLightf_Comp)(glContext,light,pname,param);
  ((void (*)())_glLightf_Exec)(glContext,light,pname,param);
  return;
}

/* _glLightfv_ListExec @ 0x6b7e8 (52 bytes) */
undefined4 _glLightfv_ListExec(undefined4 glContext,undefined4 *recordedArgs)
{
  double forwardedFloatArg1; double forwardedFloatArg2; double forwardedFloatArg3; double forwardedFloatArg4; double forwardedFloatArg5; double forwardedFloatArg6; double forwardedFloatArg7; double forwardedFloatArg8; double unusedFloatArg9; double unusedFloatArg10;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  
  ((void (*)())_glLightfv_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs + 2,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,
                  forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0);
  return 0x18;
}

/* _glLightfv_Comp @ 0x6b81c (200 bytes) */
int _glLightfv_Comp(glContext, light, pname, params)
  undefined4 glContext;
  undefined4 light;
  undefined4 pname;
  undefined4 *params;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glLightfv_ListExec_00110140,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = light;
    listRecord[1] = pname;
    switch(pname) {
    case 0x1200:
    case 0x1201:
    case 0x1202:
    case 0x1203:
      listRecord[2] = *params;
      listRecord[3] = params[1];
      listRecord[4] = params[2];
      listRecord[5] = params[3];
      break;
    case 0x1204:
      listRecord[2] = *params;
      listRecord[3] = params[1];
      listRecord[4] = params[2];
      break;
    case 0x1205:
    case 0x1206:
    case 0x1207:
    case 0x1208:
    case 0x1209:
      listRecord[2] = *params;
    }
  }
  return listRecord;
}

/* _glLightfv_CompExec @ 0x6b90c (72 bytes) */
void _glLightfv_CompExec(glContext, light, pname, params)
  undefined4 glContext;
  undefined4 light;
  undefined4 pname;
  undefined4 params;
{
  undefined4 in_LR;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glLightfv_Comp)(glContext,light,pname,params);
  ((void (*)())_glLightfv_Exec)(glContext,light,pname,params,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8
                  ,(double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)));
  return;
}

/* _glLighti_ListExec @ 0x6b954 (52 bytes) */
undefined4 _glLighti_ListExec(undefined4 glContext,undefined4 *recordedArgs)
{
  double forwardedFloatArg1; double forwardedFloatArg2; double forwardedFloatArg3; double forwardedFloatArg4; double forwardedFloatArg5; double forwardedFloatArg6; double forwardedFloatArg7; double forwardedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  double incomingStackWord_ffffffc8;
  double incomingStackWord_ffffffd0;
  
  ((double (*)())_glLighti_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs[2],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5
                 ,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0,incomingStackWord_ffffffc8,
                 incomingStackWord_ffffffd0);
  return 0xc;
}

/* _glLighti_Comp @ 0x6b988 (92 bytes) */
int _glLighti_Comp(glContext, light, pname, param)
  undefined4 glContext;
  undefined4 light;
  undefined4 pname;
  undefined4 param;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glLighti_ListExec_0011013c,0xc);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[2] = param;
    *listRecord = light;
    listRecord[1] = pname;
  }
  return listRecord;
}

/* _glLighti_Exec @ 0x6b9e4 (756 bytes) */
double _glLighti_Exec(int glContext,int light,undefined4 pname,uint param)
{
  double incomingF1Returned; double unusedFloatArg2; double unusedFloatArg3; double unusedFloatArg4; double unusedFloatArg5; double unusedFloatArg6; double unusedFloatArg7; double unusedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  float paramAsFloat;
  byte dirtyBitIndex;
  undefined4 glErrorCode;
  int lightRecord;
  int dirtyWord348Address;
  int glContextWord5424;
  int dirtyWordAddress;
  uint lightIndex;
  double updateResult;
  double cosValue;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return incomingF1Returned;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  lightIndex = light - 0x4000;
  if (lightIndex < 8) {
    lightRecord = glContext + lightIndex * 0x80;
    paramAsFloat = (float)((double)CONCAT44(0x43300000,param ^ 0x80000000) - DOUBLE_00108d58);
    switch(pname) {
    case 0x1205:
      if ((!(paramAsFloat < FLOAT_00108e50)) &&
         (!((float)((double)CONCAT44(0x43300000,
                                     *(uint *)(*(int *)(glContext + 0x468c) + 0xa4) ^ 0x80000000) -
                   DOUBLE_00108d58) < paramAsFloat))) {
        *(float *)(lightRecord + 0x287c) = paramAsFloat;
        updateResult = (double)_gleUpdateLightExponents(glContext,lightIndex);
        if (*(int *)(glContext + 0x5434) == 0) {
          dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25d);
        }
        else {
          dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x291);
        }
        dirtyWordAddress = (dirtyBitIndex >> 3 & 0x1c) + glContext;
        glContextWord5424 = *(int *)(glContext + 0x5424);
        *(uint *)(dirtyWordAddress + 0x324) = *(uint *)(dirtyWordAddress + 0x324) | 1 << (dirtyBitIndex & 0x1f);
        dirtyBitIndex = *(byte *)(lightIndex * 7 + glContextWord5424 + 0x25d);
        goto markLightDirtyBit;
      }
      break;
    case 0x1206:
      if ((FLOAT_00108e50 <= paramAsFloat) && (paramAsFloat <= FLOAT_00108e88)) {
        *(float *)(lightRecord + 0x2890) = paramAsFloat;
        cosValue = _cos((double)(paramAsFloat * FLOAT_00108e84));
        *(float *)(lightRecord + 0x286c) = (float)cosValue;
      }
      else {
        if (paramAsFloat != FLOAT_00108e8c) break;
        *(undefined4 *)(lightRecord + 0x286c) = 0xbf800000;
        *(undefined4 *)(lightRecord + 0x2890) = 0;
      }
      updateResult = (double)_gleUpdateLightExponents(glContext,lightIndex);
      if (*(int *)(glContext + 0x5434) == 0) {
        dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25c);
      }
      else {
        dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x290);
      }
      dirtyWordAddress = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      glContextWord5424 = *(int *)(glContext + 0x5424);
      *(uint *)(dirtyWordAddress + 0x324) = *(uint *)(dirtyWordAddress + 0x324) | 1 << (dirtyBitIndex & 0x1f);
      dirtyBitIndex = *(byte *)(lightIndex * 7 + glContextWord5424 + 0x25c);
markLightDirtyBit:
      dirtyWord348Address = (dirtyBitIndex >> 3 & 0x1c) + glContext;
      *(uint *)(dirtyWord348Address + 0x348) = *(uint *)(dirtyWord348Address + 0x348) | 1 << (dirtyBitIndex & 0x1f);
markLightChanged:
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 4 << (lightIndex * 2 & 0x3e);
      return updateResult;
    case 0x1207:
      if (!(paramAsFloat < FLOAT_00108e50)) {
        *(float *)(lightRecord + 0x2870) = paramAsFloat;
updateLightAttenuation:
        updateResult = (double)_gleUpdateLightAttenuation(glContext,lightIndex);
        goto markLightChanged;
      }
      break;
    case 0x1208:
      if (!(paramAsFloat < FLOAT_00108e50)) {
        *(float *)(lightRecord + 0x2874) = paramAsFloat;
        goto updateLightAttenuation;
      }
      break;
    case 0x1209:
      if (!(paramAsFloat < FLOAT_00108e50)) {
        *(float *)(lightRecord + 0x2878) = paramAsFloat;
        goto updateLightAttenuation;
      }
      break;
    default:
      goto switchD_0006ba80_default;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return incomingF1Returned;
    }
    glErrorCode = 0x501;
  }
  else {
switchD_0006ba80_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return incomingF1Returned;
    }
    glErrorCode = 0x500;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return incomingF1Returned;
}

/* _glLighti_CompExec @ 0x6bcec (72 bytes) */
void _glLighti_CompExec(glContext, light, pname, param)
  undefined4 glContext;
  undefined4 light;
  undefined4 pname;
  undefined4 param;
{
  unsigned int ghidra_home[8] = { glContext, light, pname, param, 0, 0, 0, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  undefined4 in_LR;
  double incomingFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glLighti_Comp)(glContext,light,pname,param);
  ((double (*)())_glLighti_Exec)(glContext,light,pname,param,incomingFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8,
                 (double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)((unsigned char *)ghidra_home + 0)),
                 (*(double *)((unsigned char *)ghidra_home + 8)));
  return;
}

/* _glLightiv_ListExec @ 0x6bd34 (52 bytes) */
undefined4 _glLightiv_ListExec(undefined4 glContext,undefined4 *recordedArgs)
{
  double forwardedFloatArg1; double forwardedFloatArg2; double forwardedFloatArg3; double forwardedFloatArg4; double forwardedFloatArg5; double forwardedFloatArg6; double forwardedFloatArg7; double forwardedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  double incomingStackWord_ffffffb8;
  double incomingStackWord_ffffffc0;
  double incomingStackWord_ffffffc8;
  double incomingStackWord_ffffffd0;
  
  ((void (*)())_glLightiv_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs + 2,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,
                  forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8,incomingStackWord_ffffffb8,incomingStackWord_ffffffc0,
                  incomingStackWord_ffffffc8,incomingStackWord_ffffffd0);
  return 0x18;
}

/* _glLightiv_Comp @ 0x6bd68 (200 bytes) */
int _glLightiv_Comp(glContext, light, pname, params)
  undefined4 glContext;
  undefined4 light;
  undefined4 pname;
  undefined4 *params;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glLightiv_ListExec_00110138,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = light;
    listRecord[1] = pname;
    switch(pname) {
    case 0x1200:
    case 0x1201:
    case 0x1202:
    case 0x1203:
      listRecord[2] = *params;
      listRecord[3] = params[1];
      listRecord[4] = params[2];
      listRecord[5] = params[3];
      break;
    case 0x1204:
      listRecord[2] = *params;
      listRecord[3] = params[1];
      listRecord[4] = params[2];
      break;
    case 0x1205:
    case 0x1206:
    case 0x1207:
    case 0x1208:
    case 0x1209:
      listRecord[2] = *params;
    }
  }
  return listRecord;
}

/* _glLightiv_Exec @ 0x6be58 (2268 bytes) */
void _glLightiv_Exec(int glContext,int light,undefined4 pname,uint *params)
{
  double forwardedFloatArg1; double forwardedFloatArg2; double forwardedFloatArg3; double forwardedFloatArg4; double forwardedFloatArg5; double forwardedFloatArg6; double forwardedFloatArg7; double forwardedFloatArg8; double unusedFloatArg9; double unusedFloatArg10; double unusedFloatArg11; double unusedFloatArg12;   /* #352: dead FPR params of the stock entry (never read before written); were prototype params */
  double intToDoubleMagic;
  float paramValue;
  byte dirtyBitIndex;
  float positionY;
  float positionX;
  float positionZ;
  double colorScale;
  undefined4 glErrorCode;
  int lightState;
  int dirtyWordBase2;
  int glContextWord5424;
  uint dirtyBitIndex2;
  int dirtyWordBase;
  uint lightIndex;
  double cosValue;
  double incomingStackWord_ffffffa8;
  double incomingStackWord_ffffffb0;
  
  colorScale = DOUBLE_00108d88;
  intToDoubleMagic = DOUBLE_00108d58;
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  lightIndex = light - 0x4000;
  if (7 < lightIndex) {
switchD_0006bed0_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
    goto storeGlErrorAndReturn;
  }
  lightState = glContext + lightIndex * 0x80;
  switch(pname) {
  case 0x1200:
    *(float *)(lightState + 0x2820) =
         (float)((double)(float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) -
                                DOUBLE_00108d58) * DOUBLE_00108d88);
    *(float *)(lightState + 0x2824) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
    *(float *)(lightState + 0x2828) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
    *(float *)(lightState + 0x282c) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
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
    dirtyWordBase = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordBase + 0x324) = *(uint *)(dirtyWordBase + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 600);
    break;
  case 0x1201:
    *(float *)(lightState + 0x2830) =
         (float)((double)(float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) -
                                DOUBLE_00108d58) * DOUBLE_00108d88);
    *(float *)(lightState + 0x2834) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
    *(float *)(lightState + 0x2838) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
    *(float *)(lightState + 0x283c) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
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
    dirtyWordBase = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordBase + 0x324) = *(uint *)(dirtyWordBase + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 0x259);
    break;
  case 0x1202:
    *(float *)(lightState + 0x2840) =
         (float)((double)(float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) -
                                DOUBLE_00108d58) * DOUBLE_00108d88);
    *(float *)(lightState + 0x2844) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
    *(float *)(lightState + 0x2848) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
    *(float *)(lightState + 0x284c) =
         (float)((double)(float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic) *
                colorScale);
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
    dirtyWordBase = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordBase + 0x324) = *(uint *)(dirtyWordBase + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 0x25a);
    break;
  case 0x1203:
    *(float *)(lightState + 0x2850) =
         (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    *(float *)(lightState + 0x2854) =
         (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic);
    *(float *)(lightState + 0x2858) =
         (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic);
    positionY = *(float *)(lightState + 0x2854);
    positionX = *(float *)(lightState + 0x2850);
    positionZ = *(float *)(lightState + 0x2858);
    paramValue = (float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic);
    *(float *)(lightState + 0x285c) = paramValue;
    *(float *)(lightState + 0x2850) =
         paramValue * *(float *)(glContext + 0x1cf0) +
         (positionZ * *(float *)(glContext + 0x1ce0) +
         (positionX * *(float *)(glContext + 0x1cc0) + positionY * *(float *)(glContext + 0x1cd0)));
    *(float *)(lightState + 0x2854) =
         paramValue * *(float *)(glContext + 0x1cf4) +
         (positionZ * *(float *)(glContext + 0x1ce4) +
         (positionX * *(float *)(glContext + 0x1cc4) + positionY * *(float *)(glContext + 0x1cd4)));
    *(float *)(lightState + 0x2858) =
         paramValue * *(float *)(glContext + 0x1cf8) +
         (positionZ * *(float *)(glContext + 0x1ce8) +
         (positionX * *(float *)(0x1cc8 + glContext) + positionY * *(float *)(glContext + 0x1cd8)));
    *(float *)(lightState + 0x285c) =
         paramValue * *(float *)(glContext + 0x1cfc) +
         (positionZ * *(float *)(glContext + 0x1cec) +
         (positionX * *(float *)(glContext + 0x1ccc) + positionY * *(float *)(glContext + 0x1cdc)));
    ((double (*)())_gleUpdateLightPosition)(glContext,lightIndex,forwardedFloatArg1);
    goto markLightChanged;
  case 0x1204:
    *(float *)(lightState + 0x2860) =
         (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    *(float *)(lightState + 0x2864) =
         (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic);
    *(float *)(lightState + 0x2868) =
         (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic);
    ((void (*)())_gleTransformLightDirection)(glContext,lightIndex,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,
               forwardedFloatArg8,incomingStackWord_ffffffa8,incomingStackWord_ffffffb0);
    goto markLightChanged;
  case 0x1205:
    paramValue = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    if ((paramValue < FLOAT_00108e50) ||
       ((float)((double)CONCAT44(0x43300000,
                                 *(uint *)(*(int *)(glContext + 0x468c) + 0xa4) ^ 0x80000000) -
               DOUBLE_00108d58) < paramValue)) goto errorInvalidValue;
    *(float *)(lightState + 0x287c) = paramValue;
    _gleUpdateLightExponents(glContext,lightIndex);
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25d);
    }
    else {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x291);
    }
    dirtyWordBase = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordBase + 0x324) = *(uint *)(dirtyWordBase + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 0x25d);
    break;
  case 0x1206:
    paramValue = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    if ((FLOAT_00108e50 <= paramValue) && (paramValue <= FLOAT_00108e88)) {
      *(float *)(lightState + 0x2890) = paramValue;
      cosValue = _cos((double)(paramValue * FLOAT_00108e84));
      *(float *)(lightState + 0x286c) = (float)cosValue;
    }
    else {
      if (paramValue != FLOAT_00108e8c) goto errorInvalidValue;
      *(undefined4 *)(lightState + 0x286c) = 0xbf800000;
      *(undefined4 *)(lightState + 0x2890) = 0;
    }
    _gleUpdateLightExponents(glContext,lightIndex);
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(glContext + 0x5420) + 0x25c);
    }
    else {
      dirtyBitIndex = *(byte *)(lightIndex * 7 + *(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x290);
    }
    dirtyWordBase = (dirtyBitIndex >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordBase + 0x324) = *(uint *)(dirtyWordBase + 0x324) | 1 << (dirtyBitIndex & 0x1f);
    dirtyBitIndex2 = (uint)*(byte *)(lightIndex * 7 + glContextWord5424 + 0x25c);
    break;
  case 0x1207:
    paramValue = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    if (!(paramValue < FLOAT_00108e50)) {
      *(float *)(lightState + 0x2870) = paramValue;
updateLightAttenuation:
      _gleUpdateLightAttenuation(glContext,lightIndex);
      goto markLightChanged;
    }
    goto errorInvalidValue;
  case 0x1208:
    paramValue = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    if (!(paramValue < FLOAT_00108e50)) {
      *(float *)(lightState + 0x2874) = paramValue;
      goto updateLightAttenuation;
    }
    goto errorInvalidValue;
  case 0x1209:
    paramValue = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    if (!(paramValue < FLOAT_00108e50)) {
      *(float *)(lightState + 0x2878) = paramValue;
      goto updateLightAttenuation;
    }
errorInvalidValue:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  default:
    goto switchD_0006bed0_default;
  }
  dirtyWordBase2 = (dirtyBitIndex2 >> 3 & 0x1c) + glContext;
  *(uint *)(dirtyWordBase2 + 0x348) = *(uint *)(dirtyWordBase2 + 0x348) | 1 << (dirtyBitIndex2 & 0x1f);
markLightChanged:
  *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 4 << (lightIndex * 2 & 0x3e);
  return;
}

/* _glLightiv_CompExec @ 0x6c75c (72 bytes) */
void _glLightiv_CompExec(glContext, light, pname, params)
  undefined4 glContext;
  undefined4 light;
  undefined4 pname;
  undefined4 params;
{
  unsigned int ghidra_home[8] = { glContext, light, pname, params, 0, 0, 0, 0 };   /* r3..r10 as spilled at entry-sp + 0x18..0x34 (fix_home_slots) */
  undefined4 in_LR;
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glLightiv_Comp)(glContext,light,pname,params);
  ((void (*)())_glLightiv_Exec)(glContext,light,pname,params,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8
                  ,(double)CONCAT44(in_LR,(*(undefined4 *)(*(unsigned int *)__builtin_frame_address(0) + 0xc))),(*(double *)(*(unsigned int *)__builtin_frame_address(0) + 0x10)),(*(double *)((unsigned char *)ghidra_home + 0)),
                  (*(double *)((unsigned char *)ghidra_home + 8)));
  return;
}

/* _glGetLightfv_Exec @ 0x6c7a4 (340 bytes) */
void _glGetLightfv_Exec(glContext, light, pname, params)
  int glContext;
  int light;
  undefined4 pname;
  undefined4 *params;
{
  undefined4 glErrorCode;
  undefined4 lightValue;
  int lightRecordBase;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (7 < light - 0x4000U) {
switchD_0006c828_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  lightRecordBase = glContext + (light - 0x4000U) * 0x80;
  switch(pname) {
  case 0x1200:
    *params = *(undefined4 *)(lightRecordBase + 0x2820);
    params[1] = *(undefined4 *)(lightRecordBase + 0x2824);
    params[2] = *(undefined4 *)(lightRecordBase + 0x2828);
    lightValue = *(undefined4 *)(lightRecordBase + 0x282c);
    goto storeFourthComponent;
  case 0x1201:
    *params = *(undefined4 *)(lightRecordBase + 0x2830);
    params[1] = *(undefined4 *)(lightRecordBase + 0x2834);
    params[2] = *(undefined4 *)(lightRecordBase + 0x2838);
    lightValue = *(undefined4 *)(lightRecordBase + 0x283c);
    goto storeFourthComponent;
  case 0x1202:
    *params = *(undefined4 *)(lightRecordBase + 0x2840);
    params[1] = *(undefined4 *)(lightRecordBase + 0x2844);
    params[2] = *(undefined4 *)(lightRecordBase + 0x2848);
    lightValue = *(undefined4 *)(lightRecordBase + 0x284c);
    goto storeFourthComponent;
  case 0x1203:
    *params = *(undefined4 *)(lightRecordBase + 0x2850);
    params[1] = *(undefined4 *)(lightRecordBase + 0x2854);
    params[2] = *(undefined4 *)(lightRecordBase + 0x2858);
    lightValue = *(undefined4 *)(lightRecordBase + 0x285c);
storeFourthComponent:
    params[3] = lightValue;
    return;
  case 0x1204:
    *params = *(undefined4 *)(lightRecordBase + 0x2860);
    params[1] = *(undefined4 *)(lightRecordBase + 0x2864);
    params[2] = *(undefined4 *)(lightRecordBase + 0x2868);
    return;
  case 0x1205:
    lightValue = *(undefined4 *)(lightRecordBase + 0x287c);
    break;
  case 0x1206:
    lightValue = *(undefined4 *)(lightRecordBase + 0x2890);
    break;
  case 0x1207:
    lightValue = *(undefined4 *)(lightRecordBase + 0x2870);
    break;
  case 0x1208:
    lightValue = *(undefined4 *)(lightRecordBase + 0x2874);
    break;
  case 0x1209:
    lightValue = *(undefined4 *)(lightRecordBase + 0x2878);
    break;
  default:
    goto switchD_0006c828_default;
  }
  *params = lightValue;
  return;
}

/* _glGetLightiv_Exec @ 0x6c920 (676 bytes) */
void _glGetLightiv_Exec(glContext, light, pname, params)
  int glContext;
  int light;
  undefined4 pname;
  int *params;
{
  float roundBias;
  float lightParamValue;
  double colorToIntScale;
  undefined4 glErrorCode;
  int lightRecord;
  int spotCutoffInt;
  double fourthComponent;
  
  roundBias = FLOAT_00108e90;
  colorToIntScale = DOUBLE_00108d90;
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (7 < light - 0x4000U) {
switchD_0006c9a4_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  lightRecord = glContext + (light - 0x4000U) * 0x80;
  switch(pname) {
  case 0x1200:
    *params = (int)((double)*(float *)(lightRecord + 0x2820) * DOUBLE_00108d90);
    params[1] = (int)((double)*(float *)(lightRecord + 0x2824) * colorToIntScale);
    params[2] = (int)((double)*(float *)(lightRecord + 0x2828) * colorToIntScale);
    fourthComponent = (double)*(float *)(lightRecord + 0x282c);
    goto scaleFourthComponent;
  case 0x1201:
    *params = (int)((double)*(float *)(lightRecord + 0x2830) * DOUBLE_00108d90);
    params[1] = (int)((double)*(float *)(lightRecord + 0x2834) * colorToIntScale);
    params[2] = (int)((double)*(float *)(lightRecord + 0x2838) * colorToIntScale);
    fourthComponent = (double)*(float *)(lightRecord + 0x283c);
    goto scaleFourthComponent;
  case 0x1202:
    *params = (int)((double)*(float *)(lightRecord + 0x2840) * DOUBLE_00108d90);
    params[1] = (int)((double)*(float *)(lightRecord + 0x2844) * colorToIntScale);
    params[2] = (int)((double)*(float *)(lightRecord + 0x2848) * colorToIntScale);
    fourthComponent = (double)*(float *)(lightRecord + 0x284c);
scaleFourthComponent:
    fourthComponent = fourthComponent * colorToIntScale;
storeFourthComponent:
    params[3] = (int)fourthComponent;
    return;
  case 0x1203:
    *params = (int)*(float *)(lightRecord + 0x2850);
    params[1] = (int)*(float *)(lightRecord + 0x2854);
    params[2] = (int)*(float *)(lightRecord + 0x2858);
    fourthComponent = (double)*(float *)(lightRecord + 0x285c);
    goto storeFourthComponent;
  case 0x1204:
    *params = (int)(*(float *)(lightRecord + 0x2860) + FLOAT_00108e90);
    params[1] = (int)(*(float *)(lightRecord + 0x2864) + roundBias);
    params[2] = (int)(*(float *)(lightRecord + 0x2868) + roundBias);
    return;
  case 0x1205:
    lightParamValue = *(float *)(lightRecord + 0x287c);
    break;
  case 0x1206:
    lightParamValue = *(float *)(lightRecord + 0x2890);
    if (lightParamValue < FLOAT_00108e50) {
      spotCutoffInt = 0xb4;
      goto storeSpotCutoff;
    }
    break;
  case 0x1207:
    lightParamValue = *(float *)(lightRecord + 0x2870);
    break;
  case 0x1208:
    lightParamValue = *(float *)(lightRecord + 0x2874);
    break;
  case 0x1209:
    lightParamValue = *(float *)(lightRecord + 0x2878);
    break;
  default:
    goto switchD_0006c9a4_default;
  }
  spotCutoffInt = (int)(lightParamValue + FLOAT_00108e90);
storeSpotCutoff:
  *params = spotCutoffInt;
  return;
}

/* _glLightModelf_ListExec @ 0x6cbec (44 bytes) */
int _glLightModelf_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  ((void (*)())_glLightModelf_Exec)(glContext,*recordedArgs,(double)GH_U2F((unsigned int)(recordedArgs[1])));
  return 8;
}

/* _glLightModelf_Comp @ 0x6cc18 (92 bytes) */
undefined4 * _glLightModelf_Comp(undefined4 glContext,undefined4 pname,float param)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glLightModelf_ListExec_00110154,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = (float)param;
    *listRecord = pname;
  }
  return listRecord;
}

/* _glLightModelf_Exec @ 0x6cc74 (500 bytes) */
void _glLightModelf_Exec(int glContext,uint pname,double param)
{
  undefined4 glErrorCode;
  uint colorControlValue;
  undefined2 colorControlHalfword;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (pname == 0xb52) {
      *(bool *)(glContext + 0x30ac) = param != (double)FLOAT_00108e50;
      _gleUpdatePolyMode(glContext);
      _gleSelectVertexSubmitFunc(glContext);
      _gleSelectVertexAddMaterialFunc(glContext);
    }
    else if (pname < 0xb53) {
      if (pname != 0xb51) goto errorInvalidEnum;
      *(bool *)(glContext + 0x30ad) = param != (double)FLOAT_00108e50;
    }
    else if (pname == 0x81f8) {
      if (DOUBLE_00108d80 <= param) {
        colorControlValue = (int)(param - DOUBLE_00108d80) ^ 0x80000000;
      }
      else {
        colorControlValue = (uint)(int)param;
      }
      if (1 < colorControlValue - 0x81f9) goto errorInvalidEnum;
      if (DOUBLE_00108d80 <= param) {
        colorControlHalfword = (undefined2)(int)(param - DOUBLE_00108d80);
      }
      else {
        colorControlHalfword = (undefined2)(int)param;
      }
      *(undefined2 *)(glContext + 0x30a8) = colorControlHalfword;
      if ((*(char *)(glContext + 0x30aa) != '\0') && (*(char *)(glContext + 0x4664) == '\0')) {
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800;
        *(bool *)(glContext + 0x316b) = *(short *)(glContext + 0x30a8) == -0x7e06;
      }
    }
    else {
      if (pname != 0x85b0) {
errorInvalidEnum:
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x500;
        goto storeGlErrorAndReturn;
      }
      *(bool *)(glContext + 0x30ae) = param != (double)FLOAT_00108e50;
    }
    _gleUpdateLightModel(glContext);
    *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 1;
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  }
  return;
}

/* _glLightModelf_CompExec @ 0x6ce68 (72 bytes) */
void _glLightModelf_CompExec(undefined4 glContext,undefined4 pname,float param)
{
  ((undefined4 * (*)())_glLightModelf_Comp)(glContext,pname,param);
  ((void (*)())_glLightModelf_Exec)(glContext,pname,param);
  return;
}

/* _glLightModelfv_ListExec @ 0x6ceb0 (48 bytes) */
int _glLightModelfv_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  _glLightModelfv_Exec(glContext,*recordedArgs,recordedArgs + 1);
  return 0x14;
}

