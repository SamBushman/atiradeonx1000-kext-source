#include "decls.h"

/* _glSecondaryColor3f_Exec @ 0x5e9bc (16 bytes) */
void _glSecondaryColor3f_Exec(int glContext,float red,float green,float blue)
{
  *(float *)(glContext + 0x2c8) = (float)blue;
  *(float *)(glContext + 0x2c0) = (float)red;
  *(float *)(glContext + 0x2c4) = (float)green;
  return;
}

/* _glSecondaryColor3f_Comp @ 0x5e9cc (116 bytes) */
float * _glSecondaryColor3f_Comp(undefined4 glContext,float red,float green,float blue)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  if (listRecord != (float *)0x0) {
    listRecord[2] = (float)blue;
    *listRecord = (float)red;
    listRecord[1] = (float)green;
  }
  return listRecord;
}

/* _glSecondaryColor3f_CompExec @ 0x5ea40 (96 bytes) */
void _glSecondaryColor3f_CompExec(undefined4 glContext,float red,float green,float blue)
{
  ((float * (*)())_glSecondaryColor3f_Comp)(glContext,red,green,blue);
  ((void (*)())_glSecondaryColor3f_Exec)(glContext,red,green,blue);
  return;
}

/* _glSecondaryColor3fv_Exec @ 0x5eaa0 (28 bytes) */
double _glSecondaryColor3fv_Exec(glContext, v)
  int glContext;
  undefined4 *v;
{
  undefined4 redValue;
  undefined4 greenValue;
  
  redValue = *v;
  greenValue = v[1];
  *(undefined4 *)(glContext + 0x2c8) = v[2];
  *(undefined4 *)(glContext + 0x2c0) = redValue;
  *(undefined4 *)(glContext + 0x2c4) = greenValue;
  return;
}

/* _glSecondaryColor3fv_Comp @ 0x5eabc (96 bytes) */
int _glSecondaryColor3fv_Comp(glContext, v)
  undefined4 glContext;
  undefined4 *v;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = *v;
    listRecord[1] = v[1];
    listRecord[2] = v[2];
  }
  return listRecord;
}

/* _glSecondaryColor3fv_CompExec @ 0x5eb1c (56 bytes) */
void _glSecondaryColor3fv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glSecondaryColor3fv_Comp)(glContext,v);
  ((double (*)())_glSecondaryColor3fv_Exec)(glContext,v);
  return;
}

/* _glSecondaryColor3d_Exec @ 0x5eb54 (28 bytes) */
void _glSecondaryColor3d_Exec(int glContext,double red,double green,double blue)
{
  *(float *)(glContext + 0x2c0) = (float)red;
  *(float *)(glContext + 0x2c4) = (float)green;
  *(float *)(glContext + 0x2c8) = (float)blue;
  return;
}

/* _glSecondaryColor3d_Comp @ 0x5eb70 (128 bytes) */
float * _glSecondaryColor3d_Comp(undefined4 glContext,double red,double green,double blue)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)red;
    listRecord[1] = (float)green;
    listRecord[2] = (float)blue;
  }
  return listRecord;
}

/* _glSecondaryColor3d_CompExec @ 0x5ebf0 (96 bytes) */
void _glSecondaryColor3d_CompExec(undefined4 glContext,double red,double green,double blue)
{
  ((float * (*)())_glSecondaryColor3d_Comp)(glContext,red,green,blue);
  ((void (*)())_glSecondaryColor3d_Exec)(glContext,red,green,blue);
  return;
}

/* _glSecondaryColor3dv_Exec @ 0x5ec50 (40 bytes) */
double _glSecondaryColor3dv_Exec(glContext, v)
  int glContext;
  double *v;
{
  double redDouble;
  double greenDouble;
  
  redDouble = *v;
  greenDouble = v[1];
  *(float *)(glContext + 0x2c8) = (float)v[2];
  *(float *)(glContext + 0x2c0) = (float)redDouble;
  *(float *)(glContext + 0x2c4) = (float)greenDouble;
  return;
}

/* _glSecondaryColor3dv_Comp @ 0x5ec78 (108 bytes) */
int _glSecondaryColor3dv_Comp(glContext, v)
  undefined4 glContext;
  double *v;
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)*v;
    listRecord[1] = (float)v[1];
    listRecord[2] = (float)v[2];
  }
  return listRecord;
}

/* _glSecondaryColor3dv_CompExec @ 0x5ece4 (56 bytes) */
void _glSecondaryColor3dv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glSecondaryColor3dv_Comp)(glContext,v);
  ((double (*)())_glSecondaryColor3dv_Exec)(glContext,v);
  return;
}

/* _glSecondaryColor3ub_Exec @ 0x5ed1c (120 bytes) */
void _glSecondaryColor3ub_Exec(glContext, red, green, blue)
  int glContext;
  uint red;
  uint green;
  uint blue;
{
  float blueFloat;
  float greenFloat;
  
  blueFloat = (GH_U2F((unsigned int)((blue | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
  greenFloat = (GH_U2F((unsigned int)((green | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
  *(float *)(glContext + 0x2c0) = (GH_U2F((unsigned int)((red | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
  *(float *)(glContext + 0x2c8) = blueFloat;
  *(float *)(glContext + 0x2c4) = greenFloat;
  return;
}

/* _glSecondaryColor3ub_Comp @ 0x5ed94 (192 bytes) */
int _glSecondaryColor3ub_Comp(glContext, red, green, blue)
  undefined4 glContext;
  uint red;
  uint green;
  uint blue;
{
  float channelScale;
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  channelScale = FLOAT_00108e78;
  if (listRecord != (float *)0x0) {
    *listRecord = (GH_U2F((unsigned int)((red | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
    listRecord[1] = (GH_U2F((unsigned int)((green | 0x4b000000))) - 8388608.0) * channelScale;
    listRecord[2] = (GH_U2F((unsigned int)((blue | 0x4b000000))) - 8388608.0) * channelScale;
  }
  return listRecord;
}

/* _glSecondaryColor3ub_CompExec @ 0x5ee54 (72 bytes) */
void _glSecondaryColor3ub_CompExec(glContext, red, green, blue)
  undefined4 glContext;
  undefined4 red;
  undefined4 green;
  undefined4 blue;
{
  ((int (*)())_glSecondaryColor3ub_Comp)(glContext,red,green,blue);
  ((void (*)())_glSecondaryColor3ub_Exec)(glContext,red,green,blue);
  return;
}

/* _glSecondaryColor3ubv_Exec @ 0x5ee9c (132 bytes) */
double _glSecondaryColor3ubv_Exec(glContext, v)
  int glContext;
  byte *v;
{
  float blueComponent;
  float greenComponent;
  
  blueComponent = (GH_U2F((unsigned int)((v[2] | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
  greenComponent = (GH_U2F((unsigned int)((v[1] | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
  *(float *)(glContext + 0x2c0) = (GH_U2F((unsigned int)((*v | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
  *(float *)(glContext + 0x2c8) = blueComponent;
  *(float *)(glContext + 0x2c4) = greenComponent;
  return;
}

/* _glSecondaryColor3ubv_Comp @ 0x5ef20 (196 bytes) */
int _glSecondaryColor3ubv_Comp(glContext, v)
  undefined4 glContext;
  byte *v;
{
  float channelScale;
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  channelScale = FLOAT_00108e78;
  if (listRecord != (float *)0x0) {
    *listRecord = (GH_U2F((unsigned int)((*v | 0x4b000000))) - 8388608.0) * FLOAT_00108e78;
    listRecord[1] = (GH_U2F((unsigned int)((v[1] | 0x4b000000))) - 8388608.0) * channelScale;
    listRecord[2] = (GH_U2F((unsigned int)((v[2] | 0x4b000000))) - 8388608.0) * channelScale;
  }
  return listRecord;
}

/* _glSecondaryColor3ubv_CompExec @ 0x5efe4 (56 bytes) */
void _glSecondaryColor3ubv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glSecondaryColor3ubv_Comp)(glContext,v);
  ((double (*)())_glSecondaryColor3ubv_Exec)(glContext,v);
  return;
}

/* _glSecondaryColor3us_Exec @ 0x5f01c (120 bytes) */
void _glSecondaryColor3us_Exec(glContext, red, green, blue)
  int glContext;
  uint red;
  uint green;
  uint blue;
{
  float blueComponent;
  float greenComponent;
  
  blueComponent = (GH_U2F((unsigned int)((blue | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
  greenComponent = (GH_U2F((unsigned int)((green | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
  *(float *)(glContext + 0x2c0) = (GH_U2F((unsigned int)((red | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
  *(float *)(glContext + 0x2c8) = blueComponent;
  *(float *)(glContext + 0x2c4) = greenComponent;
  return;
}

/* _glSecondaryColor3us_Comp @ 0x5f094 (192 bytes) */
int _glSecondaryColor3us_Comp(glContext, red, green, blue)
  undefined4 glContext;
  uint red;
  uint green;
  uint blue;
{
  float channelScale;
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  channelScale = FLOAT_00108e74;
  if (listRecord != (float *)0x0) {
    *listRecord = (GH_U2F((unsigned int)((red | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
    listRecord[1] = (GH_U2F((unsigned int)((green | 0x4b000000))) - 8388608.0) * channelScale;
    listRecord[2] = (GH_U2F((unsigned int)((blue | 0x4b000000))) - 8388608.0) * channelScale;
  }
  return listRecord;
}

/* _glSecondaryColor3us_CompExec @ 0x5f154 (72 bytes) */
void _glSecondaryColor3us_CompExec(glContext, red, green, blue)
  undefined4 glContext;
  undefined4 red;
  undefined4 green;
  undefined4 blue;
{
  ((int (*)())_glSecondaryColor3us_Comp)(glContext,red,green,blue);
  ((void (*)())_glSecondaryColor3us_Exec)(glContext,red,green,blue);
  return;
}

/* _glSecondaryColor3usv_Exec @ 0x5f19c (132 bytes) */
double _glSecondaryColor3usv_Exec(glContext, v)
  int glContext;
  ushort *v;
{
  float blueConverted;
  float greenConverted;
  
  blueConverted = (GH_U2F((unsigned int)((v[2] | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
  greenConverted = (GH_U2F((unsigned int)((v[1] | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
  *(float *)(glContext + 0x2c0) = (GH_U2F((unsigned int)((*v | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
  *(float *)(glContext + 0x2c8) = blueConverted;
  *(float *)(glContext + 0x2c4) = greenConverted;
  return;
}

/* _glSecondaryColor3usv_Comp @ 0x5f220 (196 bytes) */
int _glSecondaryColor3usv_Comp(glContext, v)
  undefined4 glContext;
  ushort *v;
{
  float channelScale;
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  channelScale = FLOAT_00108e74;
  if (listRecord != (float *)0x0) {
    *listRecord = (GH_U2F((unsigned int)((*v | 0x4b000000))) - 8388608.0) * FLOAT_00108e74;
    listRecord[1] = (GH_U2F((unsigned int)((v[1] | 0x4b000000))) - 8388608.0) * channelScale;
    listRecord[2] = (GH_U2F((unsigned int)((v[2] | 0x4b000000))) - 8388608.0) * channelScale;
  }
  return listRecord;
}

/* _glSecondaryColor3usv_CompExec @ 0x5f2e4 (56 bytes) */
void _glSecondaryColor3usv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glSecondaryColor3usv_Comp)(glContext,v);
  ((double (*)())_glSecondaryColor3usv_Exec)(glContext,v);
  return;
}

/* _glSecondaryColor3ui_Exec @ 0x5f31c (116 bytes) */
void _glSecondaryColor3ui_Exec(glContext, red, green, blue)
  int glContext;
  undefined4 red;
  undefined4 green;
  undefined4 blue;
{
  float blueConverted;
  float greenConverted;
  
  blueConverted = (float)((double)CONCAT44(0x43300000,blue) - DOUBLE_00108d70) * FLOAT_00108e6c;
  greenConverted = (float)((double)CONCAT44(0x43300000,green) - DOUBLE_00108d70) * FLOAT_00108e6c;
  *(float *)(glContext + 0x2c0) =
       (float)((double)CONCAT44(0x43300000,red) - DOUBLE_00108d70) * FLOAT_00108e6c;
  *(float *)(glContext + 0x2c8) = blueConverted;
  *(float *)(glContext + 0x2c4) = greenConverted;
  return;
}

/* _glSecondaryColor3ui_Comp @ 0x5f390 (184 bytes) */
int _glSecondaryColor3ui_Comp(glContext, red, green, blue)
  undefined4 glContext;
  undefined4 red;
  undefined4 green;
  undefined4 blue;
{
  double intToDoubleBias;
  float channelScale;
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  channelScale = FLOAT_00108e6c;
  intToDoubleBias = DOUBLE_00108d70;
  if (listRecord != (float *)0x0) {
    *listRecord = (float)((double)CONCAT44(0x43300000,red) - DOUBLE_00108d70) * FLOAT_00108e6c;
    listRecord[1] = (float)((double)CONCAT44(0x43300000,green) - intToDoubleBias) * channelScale;
    listRecord[2] = (float)((double)CONCAT44(0x43300000,blue) - intToDoubleBias) * channelScale;
  }
  return listRecord;
}

/* _glSecondaryColor3ui_CompExec @ 0x5f448 (72 bytes) */
void _glSecondaryColor3ui_CompExec(glContext, red, green, blue)
  undefined4 glContext;
  undefined4 red;
  undefined4 green;
  undefined4 blue;
{
  ((int (*)())_glSecondaryColor3ui_Comp)(glContext,red,green,blue);
  ((void (*)())_glSecondaryColor3ui_Exec)(glContext,red,green,blue);
  return;
}

/* _glSecondaryColor3uiv_Exec @ 0x5f490 (128 bytes) */
double _glSecondaryColor3uiv_Exec(glContext, v)
  int glContext;
  undefined4 *v;
{
  float blueFloat;
  float greenFloat;
  
  blueFloat = (float)((double)CONCAT44(0x43300000,v[2]) - DOUBLE_00108d70) * FLOAT_00108e6c;
  greenFloat = (float)((double)CONCAT44(0x43300000,v[1]) - DOUBLE_00108d70) * FLOAT_00108e6c;
  *(float *)(glContext + 0x2c0) =
       (float)((double)CONCAT44(0x43300000,*v) - DOUBLE_00108d70) * FLOAT_00108e6c;
  *(float *)(glContext + 0x2c8) = blueFloat;
  *(float *)(glContext + 0x2c4) = greenFloat;
  return;
}

/* _glSecondaryColor3uiv_Comp @ 0x5f510 (188 bytes) */
int _glSecondaryColor3uiv_Comp(glContext, v)
  undefined4 glContext;
  undefined4 *v;
{
  double intToDoubleBias;
  float channelScale;
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSecondaryColor3_ListExec_00110064,0xc);
  channelScale = FLOAT_00108e6c;
  intToDoubleBias = DOUBLE_00108d70;
  if (listRecord != (float *)0x0) {
    *listRecord = (float)((double)CONCAT44(0x43300000,*v) - DOUBLE_00108d70) * FLOAT_00108e6c;
    listRecord[1] = (float)((double)CONCAT44(0x43300000,v[1]) - intToDoubleBias) * channelScale;
    listRecord[2] = (float)((double)CONCAT44(0x43300000,v[2]) - intToDoubleBias) * channelScale;
  }
  return listRecord;
}

/* _glSecondaryColor3uiv_CompExec @ 0x5f5cc (56 bytes) */
void _glSecondaryColor3uiv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  ((int (*)())_glSecondaryColor3uiv_Comp)(glContext,v);
  ((double (*)())_glSecondaryColor3uiv_Exec)(glContext,v);
  return;
}

/* _glColorTable_ListExec @ 0x5f604 (644 bytes) */
int _glColorTable_ListExec(glContext, recordedArgs)
  int glContext;
  uint *recordedArgs;
{
  byte tableFlags;
  ushort objectFlags;
  uint nonProxyTarget;
  uint target;
  int colorTable;
  int createdColorTableLevel;
  int recordSize;
  uint *pixels;
  int tableSlot;
  int createdLevel;
  int textureLevel;
  
  recordSize = recordedArgs[5] + 0x18;
  colorTable = _gleCheckColorTableArgs(glContext,*recordedArgs,recordedArgs[1],recordedArgs[2],recordedArgs[3],recordedArgs[4]);
  if (colorTable != 0) {
    objectFlags = *(ushort *)(colorTable + 0x24);
    if ((objectFlags & 0x3c00) != 0x1000) {
      if ((objectFlags & 0x3c00) == 0) {
        *(ushort *)(colorTable + 0x24) = objectFlags | 0x1000;
      }
      else if ((objectFlags & 0xc00) != 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return recordSize;
        }
        *(undefined4 *)(glContext + 0x7574) = 0x502;
        return recordSize;
      }
    }
    textureLevel = colorTable + 0xac;
    if ((*(byte *)(colorTable + 0xb7) & 0x20) != 0) {
      _gleDeletePluginTextureLevel(glContext,colorTable,textureLevel,0,0xffffffff);
      if (*(int *)(colorTable + 0xc0) != 0) {
        tableFlags = *(byte *)(colorTable + 0xb7);
        if ((tableFlags & 1) == 0) {
          _gleFreeTextureLevel(glContext,colorTable,textureLevel);
          tableFlags = *(byte *)(colorTable + 0xb7);
        }
        else {
          *(undefined4 *)(colorTable + 0xc0) = 0;
        }
        *(byte *)(colorTable + 0xb7) = tableFlags & 0xef;
      }
      *(byte *)(colorTable + 0xb7) = *(byte *)(colorTable + 0xb7) & 0xdf;
    }
    target = *recordedArgs;
    tableSlot = glContext + 0x33d0;
    if (target != 0x80d1) {
      if (target < 0x80d2) {
        tableSlot = glContext + 0x33b0;
        nonProxyTarget = 0x80d0;
      }
      else {
        tableSlot = glContext + 0x33f0;
        nonProxyTarget = 0x80d2;
      }
      if (target != nonProxyTarget) {
        tableSlot = 0;
      }
    }
    pixels = recordedArgs + 6;
    if (tableSlot == 0) {
      createdLevel = _gleCreateTextureLevel
                        (glContext,colorTable,textureLevel,recordedArgs[1],recordedArgs[2],1,1,0,recordedArgs[3],recordedArgs[4],0,
                         pixels);
      if (createdLevel != 0) {
        _gleTextureImagePut(glContext,textureLevel,0,0,0,recordedArgs[2],1,1,recordedArgs[3],recordedArgs[4],0,0,pixels);
      }
      *(uint *)(glContext + 0x314) =
           *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
    }
    else {
      createdColorTableLevel = _gleCreateColorTableLevel
                        (glContext,colorTable,textureLevel,recordedArgs[1],recordedArgs[2],recordedArgs[3],recordedArgs[4],pixels);
      if ((createdColorTableLevel != 0) && (pixels != (uint *)0x0)) {
        _gleColorTable(glContext,tableSlot,textureLevel,recordedArgs[2],recordedArgs[3],recordedArgs[4],pixels);
      }
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x40000000;
    }
    _gleCreatePluginTextureLevel(glContext,colorTable,textureLevel,0,0xffffffff,recordedArgs[1]);
  }
  return recordSize;
}

/* _glColorTable_Comp @ 0x5f888 (840 bytes) */
int _glColorTable_Comp(glContext, target, internalformat, width, format, type, table)
  int glContext;
  uint target;
  uint internalformat;
  uint width;
  uint format;
  uint type;
  int table;
{
  undefined4 glErrorCode;
  bool formatMatchesPackedType;
  bool formatNotInBasicFormatRange;
  uint expectedTargetOrPaddedDataBytes;
  undefined4 calleeResult;
  int imageEndOffset;
  int glContextCopyThenBytesPerElement;
  int pixelBytes;
  uint *listRecord;
  int unpackBufferSize;
  int pixelUnpackBuffer;
  double bytesPerElement;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  glContextCopyThenBytesPerElement = glContext;
  if (pixelUnpackBuffer == 0) {
validateTargetAfterBufferOffset:
    if (target < 0x80d3) {
      if (target < 0x80d0) {
        if (target < 0x8065) {
          if (0x8062 < target) goto dispatchToColorTableExec;
          if (1 < target - 0xde0) goto errorInvalidEnumTarget;
        }
        else if (target != 0x806f) {
          expectedTargetOrPaddedDataBytes = 0x8070;
compareTargetToExpected:
          if (target == expectedTargetOrPaddedDataBytes) {
dispatchToColorTableExec:
            calleeResult = ((int (*)())_glColorTable_Exec)(glContext,target,internalformat,width,format,type,table);
            return calleeResult;
          }
          goto errorInvalidEnumTarget;
        }
      }
checkNegativeWidth:
      if ((int)width < 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return glContextCopyThenBytesPerElement;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      if (type < 0x8037) {
        if (0x8032 < type) {
checkRgbaFormatForPackedType:
          if (format == 0x1908) goto recordColorTableToList;
          formatMatchesPackedType = format == 0x80e1;
testFormatMatchesPackedType:
          if (formatMatchesPackedType) {
recordColorTableToList:
            pixelBytes = _glePixelBytes(format,type);
            if ((int)(pixelBytes * width) < 1) {
              return pixelBytes;
            }
            expectedTargetOrPaddedDataBytes = pixelBytes * width + 3 & 0xfffffffc;
            listRecord = (uint *)_gleAddListItem(glContext,PTR__glColorTable_ListExec_00110074,
                                             expectedTargetOrPaddedDataBytes + 0x18);
            if (listRecord == (uint *)0x0) {
              return 0;
            }
            *listRecord = target;
            listRecord[1] = internalformat;
            listRecord[5] = expectedTargetOrPaddedDataBytes;
            listRecord[2] = width;
            listRecord[3] = format;
            listRecord[4] = type;
            if ((int)expectedTargetOrPaddedDataBytes < 1) {
              return (int)listRecord;
            }
            if (table == 0) {
              return (int)listRecord;
            }
            calleeResult = _gleFillImage(glContext,width,1,1,format,type,table,listRecord + 6);
            return calleeResult;
          }
          goto errorInvalidOperationBadFormatType;
        }
        if (0x13ff < type) {
          if (type < 0x1407) {
            if (format == 0x8000) goto recordColorTableToList;
            if (format < 0x8001) {
              formatNotInBasicFormatRange = 7 < format - 0x1903;
            }
            else {
              formatNotInBasicFormatRange = 1 < format - 0x80e0;
            }
            if (!formatNotInBasicFormatRange) goto recordColorTableToList;
            goto errorInvalidOperationBadFormatType;
          }
          if (type == 0x8032) goto checkRgbFormatForPackedType;
        }
      }
      else if (0x8361 < type) {
        if (type < 0x8365) {
checkRgbFormatForPackedType:
          formatMatchesPackedType = format == 0x1907;
          goto testFormatMatchesPackedType;
        }
        if (type < 0x8369) goto checkRgbaFormatForPackedType;
      }
    }
    else {
      if (target == 0x84f5) goto checkNegativeWidth;
      if (0x84f5 < target) {
        if (target != 0x8513) {
          if (target < 0x8514) {
            expectedTargetOrPaddedDataBytes = 0x84f7;
            goto compareTargetToExpected;
          }
          if (target == 0x851b) goto dispatchToColorTableExec;
          if (target != 0x85b3) goto errorInvalidEnumTarget;
          target = 0x84f5;
        }
        goto checkNegativeWidth;
      }
      if (target < 0x80d6) goto dispatchToColorTableExec;
      if (target == 0x81fb) goto checkNegativeWidth;
    }
errorInvalidEnumTarget:
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextCopyThenBytesPerElement;
    }
    glErrorCode = 0x500;
  }
  else {
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,1,format,type,table);
    unpackBufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    glContextCopyThenBytesPerElement = (int)bytesPerElement;
    if (imageEndOffset <= unpackBufferSize) {
      if (glContextCopyThenBytesPerElement == 0) {
        glContextCopyThenBytesPerElement = _glePixelBytes(format,type);
      }
      if (table == (table / glContextCopyThenBytesPerElement) * glContextCopyThenBytesPerElement) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        table = table + *(int *)(pixelUnpackBuffer + 0x30);
        goto validateTargetAfterBufferOffset;
      }
    }
errorInvalidOperationBadFormatType:
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextCopyThenBytesPerElement;
    }
    glErrorCode = 0x502;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return glContextCopyThenBytesPerElement;
}

/* _glColorTable_Exec @ 0x5fbd0 (860 bytes) */
int _glColorTable_Exec(glContext, target, internalformat, width, format, type, table)
  int glContext;
  uint target;
  undefined4 internalformat;
  int width;
  undefined4 format;
  undefined4 type;
  int table;
{
  bool tablePresent;
  byte levelFlags;
  ushort textureTargetBits;
  undefined4 glErrorCode;
  uint colorTableTargetEnum;
  int colorTableState;
  int createTextureLevelResult;
  int imageEndOffset;
  int textureLevel;
  int createColorTableLevelResult;
  int bufferSize;
  int colorTable;
  int pixelUnpackBuffer;
  double bytesPerElement;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  if (pixelUnpackBuffer == 0) {
validateTableArgsAfterBufferOffset:
    if (*(short *)(glContext + 0x4a10) < 0) {
      tablePresent = table != 0;
      if ((!tablePresent) && (*(char *)(glContext + 0x31e6) != '\0')) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      colorTable = _gleCheckColorTableArgs(glContext,target,internalformat,width,format,type);
      if (colorTable == 0) {
        return;
      }
      textureTargetBits = *(ushort *)(colorTable + 0x24);
      if ((textureTargetBits & 0x3c00) == 0x1000) {
releaseColorTablePluginLevel:
        textureLevel = colorTable + 0xac;
        if ((*(byte *)(colorTable + 0xb7) & 0x20) != 0) {
          _gleDeletePluginTextureLevel(glContext,colorTable,textureLevel,0,0xffffffff);
          if (*(int *)(colorTable + 0xc0) != 0) {
            levelFlags = *(byte *)(colorTable + 0xb7);
            if ((levelFlags & 1) == 0) {
              _gleFreeTextureLevel(glContext,colorTable,textureLevel);
              levelFlags = *(byte *)(colorTable + 0xb7);
            }
            else {
              *(undefined4 *)(colorTable + 0xc0) = 0;
            }
            *(byte *)(colorTable + 0xb7) = levelFlags & 0xef;
          }
          *(byte *)(colorTable + 0xb7) = *(byte *)(colorTable + 0xb7) & 0xdf;
        }
        colorTableState = glContext + 0x33d0;
        if (target != 0x80d1) {
          if (target < 0x80d2) {
            colorTableState = glContext + 0x33b0;
            colorTableTargetEnum = 0x80d0;
          }
          else {
            colorTableState = glContext + 0x33f0;
            colorTableTargetEnum = 0x80d2;
          }
          if (target != colorTableTargetEnum) {
            colorTableState = 0;
          }
        }
        if (colorTableState == 0) {
          createTextureLevelResult = _gleCreateTextureLevel
                            (glContext,colorTable,textureLevel,internalformat,width,1,1,0,format,type,1,table);
          if ((createTextureLevelResult != 0) && (tablePresent)) {
            _gleTextureImagePut(glContext,textureLevel,0,0,0,width,1,1,format,type,0,glContext + 0x31cc,
                                table);
          }
          *(uint *)(glContext + 0x314) =
               *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
        }
        else {
          createColorTableLevelResult = _gleCreateColorTableLevel
                            (glContext,colorTable,textureLevel,internalformat,width,format,type,table);
          if ((createColorTableLevelResult != 0) && (tablePresent)) {
            _gleColorTable(glContext,colorTableState,textureLevel,width,format,type,table);
          }
          *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x40000000;
        }
        if (width == 0) {
          return;
        }
        _gleCreatePluginTextureLevel(glContext,colorTable,textureLevel,0,0xffffffff,internalformat);
        return;
      }
      if ((textureTargetBits & 0x3c00) == 0) {
        *(ushort *)(colorTable + 0x24) = textureTargetBits | 0x1000;
        goto releaseColorTablePluginLevel;
      }
      if ((textureTargetBits & 0xc00) == 0) goto releaseColorTablePluginLevel;
    }
  }
  else {
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,width,1,format,type,table);
    bufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    textureLevel = (int)bytesPerElement;
    if (imageEndOffset <= bufferSize) {
      if (textureLevel == 0) {
        textureLevel = _glePixelBytes(format,type);
      }
      if (table == (table / textureLevel) * textureLevel) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        table = table + *(int *)(pixelUnpackBuffer + 0x30);
        goto validateTableArgsAfterBufferOffset;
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

/* _glColorTable_CompExec @ 0x5ff2c (96 bytes) */
void _glColorTable_CompExec(glContext, target, internalformat, width, format, type, table)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
  undefined4 width;
  undefined4 format;
  undefined4 type;
  undefined4 table;
{
  ((int (*)())_glColorTable_Comp)(glContext,target,internalformat,width,format,type,table);
  ((int (*)())_glColorTable_Exec)(glContext,target,internalformat,width,format,type,table);
  return;
}

/* _glColorSubTable_ListExec @ 0x5ff8c (504 bytes) */
int _glColorSubTable_ListExec(glContext, recordedArgs)
  int glContext;
  uint *recordedArgs;
{
  uint expectedTarget;
  uint dataSize;
  byte levelFlags;
  uint target;
  int targetColorTable;
  int colorTable;
  int textureLevel;
  
  dataSize = recordedArgs[5];
  if (*(short *)(glContext + 0x4a10) < 0) {
    colorTable = _gleCheckColorSubTableArgs(glContext,*recordedArgs,recordedArgs[1],recordedArgs[2],recordedArgs[3],recordedArgs[4])
    ;
    if (colorTable != 0) {
      textureLevel = colorTable + 0xac;
      levelFlags = *(byte *)(colorTable + 0xb7);
      if ((levelFlags & 0x10) == 0) {
        if ((levelFlags & 0x40) == 0) {
          if (*(int *)(colorTable + 0xc0) == 0) {
            _gleAllocateTextureLevel(glContext,colorTable,textureLevel);
            levelFlags = *(byte *)(colorTable + 0xb7);
          }
          *(byte *)(colorTable + 0xb7) = levelFlags | 0x10;
        }
        else {
          _gleUploadPluginTextureLevel
                    (glContext,colorTable,textureLevel,0,0xffffffff,(uint)*(byte *)(glContext + 0x85a8));
        }
      }
      _gleModifyPluginTextureLevel(glContext,colorTable,textureLevel,0,0xffffffff,recordedArgs[1],0,0,recordedArgs[2],1,1);
      target = *recordedArgs;
      targetColorTable = glContext + 0x33d0;
      if (target != 0x80d1) {
        if (target < 0x80d2) {
          targetColorTable = glContext + 0x33b0;
          expectedTarget = 0x80d0;
        }
        else {
          targetColorTable = glContext + 0x33f0;
          expectedTarget = 0x80d2;
        }
        if (target != expectedTarget) {
          targetColorTable = 0;
        }
      }
      if (targetColorTable == 0) {
        _gleTextureImagePut(glContext,textureLevel,recordedArgs[1],0,0,recordedArgs[2],1,1,recordedArgs[3],recordedArgs[4],0,0,
                            recordedArgs + 6);
        *(uint *)(glContext + 0x314) =
             *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
      }
      else {
        _gleColorSubTable(glContext,targetColorTable,textureLevel,recordedArgs[1],recordedArgs[2],recordedArgs[3],recordedArgs[4],
                          recordedArgs + 6);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x40000000;
      }
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return dataSize + 0x18;
}

/* _glColorSubTable_Comp @ 0x60184 (656 bytes) */
int _glColorSubTable_Comp(glContext, target, start, count, format, type, data)
  int glContext;
  uint target;
  uint start;
  uint count;
  uint format;
  uint type;
  int data;
{
  undefined4 glErrorCode;
  bool formatAccepted;
  bool formatRejected;
  uint candidateTarget;
  uint alignedDataSize;
  undefined4 fillResult;
  int imageEndOffset;
  int glContextCopyThenElementBytes;
  int pixelBytes;
  uint *listRecord;
  int bufferSize;
  int pixelUnpackBuffer;
  double bytesPerElement;
  
  pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
  glContextCopyThenElementBytes = glContext;
  if (pixelUnpackBuffer == 0) {
checkDataPointerAfterBufferOffset:
    if (data == 0) {
      return glContextCopyThenElementBytes;
    }
    if (target < 0x80d3) {
      if (target < 0x80d0) {
        if (target < 0xde0) goto errorInvalidEnumTarget;
        if (0xde1 < target) {
          candidateTarget = 0x806f;
          goto compareTargetToCandidate;
        }
      }
checkNegativeCount:
      if ((int)count < 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return glContextCopyThenElementBytes;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      if (type < 0x8037) {
        if (0x8032 < type) {
checkRgbaFormatForPackedType:
          if (format == 0x1908) goto recordColorSubTableToList;
          formatAccepted = format == 0x80e1;
testFormatAccepted:
          if (formatAccepted) {
recordColorSubTableToList:
            pixelBytes = _glePixelBytes(format,type);
            if ((int)(pixelBytes * count) < 1) {
              return pixelBytes;
            }
            alignedDataSize = pixelBytes * count + 3 & 0xfffffffc;
            listRecord = (uint *)_gleAddListItem(glContext,PTR__glColorSubTable_ListExec_00110070,
                                             alignedDataSize + 0x18);
            if (listRecord == (uint *)0x0) {
              return 0;
            }
            *listRecord = target;
            listRecord[1] = start;
            listRecord[5] = alignedDataSize;
            listRecord[2] = count;
            listRecord[3] = format;
            listRecord[4] = type;
            fillResult = _gleFillImage(glContext,count,1,1,format,type,data,listRecord + 6);
            return fillResult;
          }
          goto errorInvalidOperationBadFormatType;
        }
        if (0x13ff < type) {
          if (type < 0x1407) {
            if (format == 0x8000) goto recordColorSubTableToList;
            if (format < 0x8001) {
              formatRejected = 7 < format - 0x1903;
            }
            else {
              formatRejected = 1 < format - 0x80e0;
            }
            if (!formatRejected) goto recordColorSubTableToList;
            goto errorInvalidOperationBadFormatType;
          }
          if (type == 0x8032) goto checkRgbFormatForPackedType;
        }
      }
      else if (0x8361 < type) {
        if (type < 0x8365) {
checkRgbFormatForPackedType:
          formatAccepted = format == 0x1907;
          goto testFormatAccepted;
        }
        if (type < 0x8369) goto checkRgbaFormatForPackedType;
      }
    }
    else {
      if (target == 0x81fb) goto checkNegativeCount;
      candidateTarget = 0x8513;
compareTargetToCandidate:
      if (target == candidateTarget) goto checkNegativeCount;
    }
errorInvalidEnumTarget:
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextCopyThenElementBytes;
    }
    glErrorCode = 0x500;
  }
  else {
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,count,1,format,type,data);
    bufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    glContextCopyThenElementBytes = (int)bytesPerElement;
    if (imageEndOffset <= bufferSize) {
      if (glContextCopyThenElementBytes == 0) {
        glContextCopyThenElementBytes = _glePixelBytes(format,type);
      }
      if (data == (data / glContextCopyThenElementBytes) * glContextCopyThenElementBytes) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        data = data + *(int *)(pixelUnpackBuffer + 0x30);
        goto checkDataPointerAfterBufferOffset;
      }
    }
errorInvalidOperationBadFormatType:
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContextCopyThenElementBytes;
    }
    glErrorCode = 0x502;
  }
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return glContextCopyThenElementBytes;
}

/* _glColorSubTable_Exec @ 0x60414 (652 bytes) */
void _glColorSubTable_Exec(glContext, target, start, count, format, type, data)
  int glContext;
  uint target;
  undefined4 start;
  int count;
  undefined4 format;
  undefined4 type;
  int data;
{
  uint expectedTarget;
  byte levelFlags;
  int imageEndOffset;
  int elementSizeThenTextureLevel;
  int targetColorTable;
  int colorTable;
  int pixelUnpackBuffer;
  int unpackBufferSize;
  double bytesPerElement;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    pixelUnpackBuffer = *(int *)(glContext + 0x4a6c);
    if (pixelUnpackBuffer == 0) {
checkCountAfterBufferOffset:
      if (count == 0) {
        return;
      }
      colorTable = _gleCheckColorSubTableArgs(glContext,target,start,count,format,type);
      if (colorTable == 0) {
        return;
      }
      elementSizeThenTextureLevel = colorTable + 0xac;
      levelFlags = *(byte *)(colorTable + 0xb7);
      if ((levelFlags & 0x10) == 0) {
        if ((levelFlags & 0x40) == 0) {
          if (*(int *)(colorTable + 0xc0) == 0) {
            _gleAllocateTextureLevel(glContext,colorTable,elementSizeThenTextureLevel);
            levelFlags = *(byte *)(colorTable + 0xb7);
          }
          *(byte *)(colorTable + 0xb7) = levelFlags | 0x10;
        }
        else {
          _gleUploadPluginTextureLevel
                    (glContext,colorTable,elementSizeThenTextureLevel,0,0xffffffff,(uint)*(byte *)(glContext + 0x85a8));
        }
      }
      _gleModifyPluginTextureLevel(glContext,colorTable,elementSizeThenTextureLevel,0,0xffffffff,start,0,0,count,1,1);
      targetColorTable = glContext + 0x33d0;
      if (target != 0x80d1) {
        if (target < 0x80d2) {
          targetColorTable = glContext + 0x33b0;
          expectedTarget = 0x80d0;
        }
        else {
          targetColorTable = glContext + 0x33f0;
          expectedTarget = 0x80d2;
        }
        if (target != expectedTarget) {
          targetColorTable = 0;
        }
      }
      if (targetColorTable != 0) {
        _gleColorSubTable(glContext,targetColorTable,elementSizeThenTextureLevel,start,count,format,type,data);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x40000000;
        return;
      }
      _gleTextureImagePut(glContext,elementSizeThenTextureLevel,start,0,0,count,1,1,format,type,0,glContext + 0x31cc,
                          data);
      *(uint *)(glContext + 0x314) =
           *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
      return;
    }
    imageEndOffset = _gleOffsetLimitImage(glContext + 0x31cc,count,1,format,type,data);
    unpackBufferSize = *(int *)(pixelUnpackBuffer + 0x38);
    bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
    elementSizeThenTextureLevel = (int)bytesPerElement;
    if (imageEndOffset <= unpackBufferSize) {
      if (elementSizeThenTextureLevel == 0) {
        elementSizeThenTextureLevel = _glePixelBytes(format,type);
      }
      if (data == (data / elementSizeThenTextureLevel) * elementSizeThenTextureLevel) {
        if (*(int *)(pixelUnpackBuffer + 0x40) != 0) {
          _gleSynchronizePluginBuffer(glContext,pixelUnpackBuffer + 0x10);
        }
        data = data + *(int *)(pixelUnpackBuffer + 0x30);
        goto checkCountAfterBufferOffset;
      }
    }
  }
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return;
}

/* _glColorSubTable_CompExec @ 0x606a0 (96 bytes) */
void _glColorSubTable_CompExec(glContext, target, start, count, format, type, data)
  undefined4 glContext;
  undefined4 target;
  undefined4 start;
  undefined4 count;
  undefined4 format;
  undefined4 type;
  undefined4 data;
{
  ((int (*)())_glColorSubTable_Comp)(glContext,target,start,count,format,type,data);
  ((void (*)())_glColorSubTable_Exec)(glContext,target,start,count,format,type,data);
  return;
}

/* _glCopyColorTable_ListExec @ 0x60700 (60 bytes) */
undefined4 _glCopyColorTable_ListExec(undefined4 glContext,undefined4 *recordedArgs,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glCopyColorTable_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs[2],recordedArgs[3],recordedArgs[4],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3
             ,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0x14;
}

/* _glCopyColorTable_Comp @ 0x6073c (108 bytes) */
int _glCopyColorTable_Comp(glContext, target, internalformat, x, y, width)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
  undefined4 x;
  undefined4 y;
  undefined4 width;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glCopyColorTable_ListExec_0011006c,0x14);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[4] = width;
    *listRecord = target;
    listRecord[1] = internalformat;
    listRecord[2] = x;
    listRecord[3] = y;
  }
  return listRecord;
}

/* _glCopyColorTable_Exec @ 0x607a8 (1232 bytes) */
void _glCopyColorTable_Exec(int glContext,uint target,undefined4 internalformat,undefined4 x,undefined4 y,undefined4 width,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  int remaining;
  int loopIndex;
  undefined4 glErrorCode;
  bool rendererInfoByte79Zero;
  bool noStateChangePending;
  char rendererInfoByte79;
  byte levelFlags;
  ushort textureTargetBits;
  undefined4 forwardedInternalformat;
  int *srcCursor;
  int createdColorTableLevel;
  int dirtyWord;
  int textureLevel;
  int framebufferObject;
  undefined4 forwardedX;
  undefined4 forwardedY;
  undefined4 forwardedWidth;
  int textureObject;
  int matrixChangeBits;
  uint nonProxyTarget;
  uint dispatchFlags;
  uint changeWord3;
  int createdLevel;
  int tableScaleBias;
  int *changeWordCursor;
  double f1AfterCall;
  
  if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
    matrixChangeBits = *(int *)(glContext + 0x50ac);
    forwardedInternalformat = internalformat;
    forwardedX = x;
    forwardedY = y;
    forwardedWidth = width;
    if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
      _gleUpdateMatrixFunc(glContext);
      forwardedFloatArg1 = f1AfterCall;
    }
    if (*(char *)(glContext + 0x4691) != '\0') {
      framebufferObject = *(int *)(glContext + 0x744c);
      changeWordCursor = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedInternalformat,forwardedX,forwardedY,forwardedWidth,matrixChangeBits,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,
                   forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        changeWord3 = *(uint *)(glContext + 0x31c);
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
        changeWord3 = *(uint *)(glContext + 0x31c);
        if ((changeWord3 & 0x15555) != 0) {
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
        changeWord3 = changeWord3 & 0x17000000;
      }
      else {
        changeWord3 = changeWord3 & 0x17ffffff;
      }
      if (rendererInfoByte79Zero) {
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
              goto storeGlErrorAndReturn;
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
    }
  }
  if (*(short *)(glContext + 0x4a10) < 0) {
    textureObject = _gleCheckCopyColorTableArgs(glContext,target,internalformat,width);
    if (textureObject == 0) {
      return;
    }
    textureTargetBits = *(ushort *)(textureObject + 0x24);
    if ((textureTargetBits & 0x3c00) == 0x1000) {
releaseColorTablePluginLevel:
      textureLevel = textureObject + 0xac;
      if ((*(byte *)(textureObject + 0xb7) & 0x20) != 0) {
        _gleDeletePluginTextureLevel(glContext,textureObject,textureLevel,0,0xffffffff);
        if (*(int *)(textureObject + 0xc0) != 0) {
          levelFlags = *(byte *)(textureObject + 0xb7);
          if ((levelFlags & 1) == 0) {
            _gleFreeTextureLevel(glContext,textureObject,textureLevel);
            levelFlags = *(byte *)(textureObject + 0xb7);
          }
          else {
            *(undefined4 *)(textureObject + 0xc0) = 0;
          }
          *(byte *)(textureObject + 0xb7) = levelFlags & 0xef;
        }
        *(byte *)(textureObject + 0xb7) = *(byte *)(textureObject + 0xb7) & 0xdf;
      }
      tableScaleBias = glContext + 0x33d0;
      if (target != 0x80d1) {
        if (target < 0x80d2) {
          tableScaleBias = glContext + 0x33b0;
          nonProxyTarget = 0x80d0;
        }
        else {
          tableScaleBias = glContext + 0x33f0;
          nonProxyTarget = 0x80d2;
        }
        if (target != nonProxyTarget) {
          tableScaleBias = 0;
        }
      }
      if (tableScaleBias == 0) {
        createdLevel = _gleCreateTextureLevel
                           (glContext,textureObject,textureLevel,internalformat,width,1,1,0,0x1908,0x1401,0,0x1000);
        if (createdLevel != 0) {
          _gleTextureImageCopy(glContext,textureLevel,internalformat,x,y,width,1);
        }
        *(uint *)(glContext + 0x314) =
             *(uint *)(glContext + 0x314) | 1 << (*(uint *)(glContext + 0x53d4) & 0x3f);
      }
      else {
        createdColorTableLevel = _gleCreateColorTableLevel(glContext,textureObject,textureLevel,internalformat,width,0x1908,0x1401,0x1000)
        ;
        if (createdColorTableLevel != 0) {
          _gleTextureImageCopy(glContext,textureLevel,internalformat,x,y,width,1);
        }
        _gleImagingScaleAndBias
                  (glContext,tableScaleBias,*(undefined4 *)(textureObject + 0xc0),(uint)*(ushort *)(textureObject + 0xbc),0,
                   width,1);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x40000000;
      }
      _gleCreatePluginTextureLevel(glContext,textureObject,textureLevel,0,0xffffffff,internalformat);
      return;
    }
    if ((textureTargetBits & 0x3c00) == 0) {
      *(ushort *)(textureObject + 0x24) = textureTargetBits | 0x1000;
      goto releaseColorTablePluginLevel;
    }
    if ((textureTargetBits & 0xc00) == 0) goto releaseColorTablePluginLevel;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glCopyColorTable_CompExec @ 0x60c78 (88 bytes) */
void _glCopyColorTable_CompExec(glContext, target, internalformat, x, y, width)
  undefined4 glContext;
  undefined4 target;
  undefined4 internalformat;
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
  
  ((int (*)())_glCopyColorTable_Comp)(glContext,target,internalformat,x,y,width);
  ((void (*)())_glCopyColorTable_Exec)(glContext,target,internalformat,x,y,width,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,
             incomingFpr7,incomingFpr8);
  return;
}

/* _glCopyColorSubTable_ListExec @ 0x60cd0 (60 bytes) */
undefined4 _glCopyColorSubTable_ListExec(undefined4 glContext,undefined4 *recordedArgs,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  ((void (*)())_glCopyColorSubTable_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs[2],recordedArgs[3],recordedArgs[4],forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3
             ,forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
  return 0x14;
}

/* _glCopyColorSubTable_Comp @ 0x60d0c (108 bytes) */
int _glCopyColorSubTable_Comp(glContext, target, start, x, y, width)
  undefined4 glContext;
  undefined4 target;
  undefined4 start;
  undefined4 x;
  undefined4 y;
  undefined4 width;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glCopyColorSubTable_ListExec_00110068,0x14);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[4] = width;
    *listRecord = target;
    listRecord[1] = start;
    listRecord[2] = x;
    listRecord[3] = y;
  }
  return listRecord;
}

/* _glCopyColorSubTable_Exec @ 0x60d78 (1044 bytes) */
void _glCopyColorSubTable_Exec(int glContext,uint target,undefined4 start,undefined4 x,undefined4 y,int width,double forwardedFloatArg1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  int remaining;
  int loopIndex;
  undefined4 glErrorCode;
  bool rendererByte79IsZero;
  bool noStateChangePending;
  char rendererInfoByte79;
  undefined4 forwardedStart;
  int *srcCursor;
  byte tableFlags;
  int scaleBiasSettings;
  int framebufferObject;
  undefined4 forwardedX;
  undefined4 forwardedY;
  int changeWordThenTableLevel;
  int matrixChangeBits;
  int forwardedWidthThenColorTable;
  uint scaleBiasTarget;
  uint dispatchFlags;
  uint changeWord3;
  int *changeWordCursor;
  double f1AfterCall;
  
  if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
    matrixChangeBits = *(int *)(glContext + 0x50ac);
    forwardedStart = start;
    forwardedX = x;
    forwardedY = y;
    forwardedWidthThenColorTable = width;
    if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
      _gleUpdateMatrixFunc(glContext);
      forwardedFloatArg1 = f1AfterCall;
    }
    if (*(char *)(glContext + 0x4691) != '\0') {
      framebufferObject = *(int *)(glContext + 0x744c);
      changeWordCursor = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,forwardedStart,forwardedX,forwardedY,forwardedWidthThenColorTable,matrixChangeBits,forwardedFloatArg1,forwardedFloatArg2,forwardedFloatArg3,
                   forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        changeWord3 = *(uint *)(glContext + 0x31c);
      }
      else {
        loopIndex = 0;
        srcCursor = (int *)(glContext + 0x324);
        do {
          changeWordThenTableLevel = *srcCursor;
          srcCursor = srcCursor + 1;
          if (changeWordThenTableLevel != 0) {
            *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x800000;
            break;
          }
          loopIndex = loopIndex + 1;
        } while (loopIndex < 9);
        changeWord3 = *(uint *)(glContext + 0x31c);
        if ((changeWord3 & 0x15555) != 0) {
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
        changeWord3 = changeWord3 & 0x17000000;
      }
      else {
        changeWord3 = changeWord3 & 0x17ffffff;
      }
      if (rendererByte79IsZero) {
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
              goto storeGlErrorAndReturn;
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
    }
  }
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (width == 0) {
      return;
    }
    forwardedWidthThenColorTable = _gleCheckCopyColorSubTableArgs(glContext,target,start,width);
    if (forwardedWidthThenColorTable == 0) {
      return;
    }
    changeWordThenTableLevel = forwardedWidthThenColorTable + 0xac;
    tableFlags = *(byte *)(forwardedWidthThenColorTable + 0xb7);
    if ((tableFlags & 0x10) == 0) {
      if ((tableFlags & 0x40) == 0) {
        if (*(int *)(forwardedWidthThenColorTable + 0xc0) == 0) {
          _gleAllocateTextureLevel(glContext,forwardedWidthThenColorTable,changeWordThenTableLevel);
          tableFlags = *(byte *)(forwardedWidthThenColorTable + 0xb7);
        }
        *(byte *)(forwardedWidthThenColorTable + 0xb7) = tableFlags | 0x10;
      }
      else {
        _gleUploadPluginTextureLevel
                  (glContext,forwardedWidthThenColorTable,changeWordThenTableLevel,0,0xffffffff,(uint)*(byte *)(glContext + 0x85a8));
      }
    }
    scaleBiasSettings = glContext + 0x33d0;
    _gleModifyPluginTextureLevel(glContext,forwardedWidthThenColorTable,changeWordThenTableLevel,0,0xffffffff,start,0,0,width,1,1);
    if (target != 0x80d1) {
      if (target < 0x80d2) {
        scaleBiasSettings = glContext + 0x33b0;
        scaleBiasTarget = 0x80d0;
      }
      else {
        scaleBiasSettings = glContext + 0x33f0;
        scaleBiasTarget = 0x80d2;
      }
      if (target != scaleBiasTarget) {
        scaleBiasSettings = 0;
      }
    }
    _gleTextureSubImageCopy(glContext,changeWordThenTableLevel,start,0,0,x,y,width,1);
    if (scaleBiasSettings != 0) {
      _gleImagingScaleAndBias
                (glContext,scaleBiasSettings,*(undefined4 *)(forwardedWidthThenColorTable + 0xc0),(uint)*(ushort *)(forwardedWidthThenColorTable + 0xbc),
                 start,width,1);
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x40000000;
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

/* _glCopyColorSubTable_CompExec @ 0x6118c (88 bytes) */
void _glCopyColorSubTable_CompExec(glContext, target, start, x, y, width)
  undefined4 glContext;
  undefined4 target;
  undefined4 start;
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
  
  ((int (*)())_glCopyColorSubTable_Comp)(glContext,target,start,x,y,width);
  ((void (*)())_glCopyColorSubTable_Exec)(glContext,target,start,x,y,width,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,
             incomingFpr7,incomingFpr8);
  return;
}

/* _glGetColorTable_Exec @ 0x611e4 (852 bytes) */
void _glGetColorTable_Exec(glContext, target, format, type, table)
  int glContext;
  undefined4 target;
  uint format;
  uint type;
  int table;
{
  undefined4 glErrorCode;
  bool formatCheck;
  byte tableFlags;
  undefined4 rowBytes;
  int colorTable;
  int imageEndOffset;
  int elementBytes;
  undefined4 *userConvertAPtr;
  undefined4 *userConvertBPtr;
  uint tableHeight;
  uint glContextByte31c8;
  undefined1 *pixelBytesPtr;
  int *packOffsetPtr;
  int pixelPackBuffer;
  int bufferSize;
  double bytesPerElement;
  undefined4 procSrcAddress;
  undefined4 procSrcRowBytes;
  undefined4 procSrcConvertA;
  undefined4 procSrcConvertB;
  int procDstAddress;
  undefined4 procDstRowBytes;
  undefined4 procDstConvertA;
  undefined4 procDstConvertB;
  undefined4 procMode;
  uint procFlags;
  undefined4 procMask;
  uint procWidth;
  uint procHeight;
  undefined1 procEnd;
  undefined4 packRowBytes;
  undefined1 rowPadding [4];
  undefined1 imageBytes [4];
  undefined1 imagePadding [4];
  undefined1 pixelBytes [4];
  int packOffset;
  undefined4 tableConvertA;
  undefined4 tableConvertB;
  undefined4 userConvertA;
  undefined4 userConvertB [5];
  
  colorTable = _gleLookUpNonProxyColorTable(glContext,target);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (colorTable != 0) {
      if (type < 0x8037) {
        if (0x8032 < type) {
checkRgbaFormatForPackedType:
          if (format != 0x1908) {
            formatCheck = format == 0x80e1;
testFormatCheck:
            if (!formatCheck) goto errorInvalidOperationBadFormatType;
          }
checkPixelPackBuffer:
          pixelPackBuffer = *(int *)(glContext + 0x4a68);
          if (pixelPackBuffer == 0) {
readTableFromColorTable:
            tableFlags = *(byte *)(colorTable + 0xb7);
            if ((tableFlags & 0x20) == 0) {
              return;
            }
            if ((tableFlags & 0x40) == 0) {
              if ((tableFlags & 0x10) == 0) {
                return;
              }
            }
            else {
              _gleUploadPluginTextureLevel
                        (glContext,colorTable,colorTable + 0xac,0,0xffffffff,(uint)*(byte *)(glContext + 0x85a8));
            }
            tableHeight = (uint)*(ushort *)(colorTable + 0xb2);
            pixelBytesPtr = pixelBytes;
            packOffsetPtr = &packOffset;
            _glePixelPackSettings
                      (glContext,format,type,(uint)*(ushort *)(colorTable + 0xb0),tableHeight,
                       glContext + 0x31b0,pixelBytesPtr,packOffsetPtr,&packRowBytes,rowPadding,imageBytes,imagePadding);
            if (((((*(byte *)(colorTable + 0xb7) & 1) == 0) ||
                 (table + packOffset != *(int *)(colorTable + 0xc0))) ||
                (format != *(ushort *)(colorTable + 0xbc))) || (type != *(ushort *)(colorTable + 0xbe))) {
              glContextByte31c8 = (uint)*(byte *)(glContext + 0x31c8);
            }
            else {
              glContextByte31c8 = (uint)*(byte *)(glContext + 0x31c8);
              if (glContextByte31c8 == 0) {
                return;
              }
            }
            procFlags = (uint)(glContextByte31c8 != 0);
            rowBytes = _gleRowBytes((uint)*(ushort *)(colorTable + 0xbc),(uint)*(ushort *)(colorTable + 0xbe),
                                 (uint)*(ushort *)(colorTable + 0xb8));
            _glgConvertType((uint)*(ushort *)(colorTable + 0xbc),(uint)*(ushort *)(colorTable + 0xbe),
                            &tableConvertA,&tableConvertB,tableHeight,glContextByte31c8,pixelBytesPtr,packOffsetPtr);
            userConvertAPtr = &userConvertA;
            userConvertBPtr = userConvertB;
            _glgConvertType(format,type,userConvertAPtr,userConvertBPtr,tableHeight,glContextByte31c8,pixelBytesPtr,packOffsetPtr);
            procSrcConvertA = tableConvertA;
            procSrcConvertB = tableConvertB;
            procDstRowBytes = packRowBytes;
            procDstConvertA = userConvertA;
            procDstConvertB = userConvertB[0];
            procMask = 1;
            procMode = 2;
            procWidth = (uint)*(ushort *)(colorTable + 0xb0);
            procHeight = (uint)*(ushort *)(colorTable + 0xb2);
            procDstAddress = table + packOffset;
            procSrcAddress = *(undefined4 *)(colorTable + 0xc0);
            procEnd = 0;
            procSrcRowBytes = rowBytes;
            _glgProcessPixels(glContext + 0x31a8,&procSrcAddress,userConvertAPtr,userConvertBPtr,tableHeight,glContextByte31c8,procHeight,packOffsetPtr
                             );
            return;
          }
          imageEndOffset = _gleOffsetLimitImage
                            (glContext + 0x31b0,(uint)*(ushort *)(colorTable + 0xb0),
                             (uint)*(ushort *)(colorTable + 0xb2),format,type,table);
          bufferSize = *(int *)(pixelPackBuffer + 0x38);
          bytesPerElement = (double)((double (*)())_gleBytesPerElement)(type);
          elementBytes = (int)bytesPerElement;
          if (imageEndOffset <= bufferSize) {
            if (elementBytes == 0) {
              elementBytes = _glePixelBytes(format,type);
            }
            if (table == (table / elementBytes) * elementBytes) {
              if (*(int *)(pixelPackBuffer + 0x40) != 0) {
                _gleSynchronizePluginBuffer(glContext,pixelPackBuffer + 0x10);
              }
              table = table + *(int *)(pixelPackBuffer + 0x30);
              goto readTableFromColorTable;
            }
          }
          goto errorInvalidOperationBadFormatType;
        }
        if (0x13ff < type) {
          if (type < 0x1407) {
            if (format != 0x8000) {
              if (format < 0x8001) {
                formatCheck = 7 < format - 0x1903;
              }
              else {
                formatCheck = 1 < format - 0x80e0;
              }
              if (formatCheck) goto errorInvalidOperationBadFormatType;
            }
            goto checkPixelPackBuffer;
          }
          if (type == 0x8032) goto checkRgbFormatForPackedType;
        }
      }
      else if (0x8361 < type) {
        if (type < 0x8365) {
checkRgbFormatForPackedType:
          formatCheck = format == 0x1907;
          goto testFormatCheck;
        }
        if (type < 0x8369) goto checkRgbaFormatForPackedType;
      }
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
  }
  else {
errorInvalidOperationBadFormatType:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glColorTableParameterfv_ListExec @ 0x61538 (52 bytes) */
int _glColorTableParameterfv_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  ((void (*)())_glColorTableParameterfv_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs + 2);
  return 0x18;
}

/* _glColorTableParameterfv_Comp @ 0x6156c (136 bytes) */
int _glColorTableParameterfv_Comp(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  int pname;
  undefined4 *params;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glColorTableParameterfv_ListExec_0011007c,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = pname;
    if (pname - 0x80d6U < 2) {
      listRecord[2] = *params;
      listRecord[3] = params[1];
      listRecord[4] = params[2];
      listRecord[5] = params[3];
    }
  }
  return listRecord;
}

/* _glColorTableParameterfv_Exec @ 0x615f4 (260 bytes) */
void _glColorTableParameterfv_Exec(glContext, target, pname, params)
  int glContext;
  undefined4 target;
  int pname;
  undefined4 *params;
{
  undefined4 glErrorCode;
  undefined4 *targetColorTable;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  switch(target) {
  case 0x80d0:
  case 0x80d3:
    targetColorTable = (undefined4 *)(glContext + 0x33b0);
    break;
  case 0x80d1:
  case 0x80d4:
    targetColorTable = (undefined4 *)(glContext + 0x33d0);
    break;
  case 0x80d2:
  case 0x80d5:
    targetColorTable = (undefined4 *)(glContext + 0x33f0);
    break;
  default:
    goto switchD_0006164c_default;
  }
  if (pname == 0x80d6) {
    *targetColorTable = *params;
    targetColorTable[2] = params[1];
    targetColorTable[4] = params[2];
    targetColorTable[6] = params[3];
  }
  else {
    if (pname != 0x80d7) {
switchD_0006164c_default:
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
storeGlErrorAndReturn:
      *(undefined4 *)(glContext + 0x7574) = glErrorCode;
      return;
    }
    targetColorTable[1] = *params;
    targetColorTable[3] = params[1];
    targetColorTable[5] = params[2];
    targetColorTable[7] = params[3];
  }
  *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 0x40000000;
  return;
}

/* _glColorTableParameterfv_CompExec @ 0x61710 (72 bytes) */
void _glColorTableParameterfv_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  ((int (*)())_glColorTableParameterfv_Comp)(glContext,target,pname,params);
  ((void (*)())_glColorTableParameterfv_Exec)(glContext,target,pname,params);
  return;
}

/* _glColorTableParameteriv_ListExec @ 0x61758 (52 bytes) */
int _glColorTableParameteriv_ListExec(glContext, recordedArgs)
  undefined4 glContext;
  undefined4 *recordedArgs;
{
  ((void (*)())_glColorTableParameteriv_Exec)(glContext,*recordedArgs,recordedArgs[1],recordedArgs + 2);
  return 0x18;
}

/* _glColorTableParameteriv_Comp @ 0x6178c (136 bytes) */
int _glColorTableParameteriv_Comp(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  int pname;
  undefined4 *params;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glColorTableParameteriv_ListExec_00110078,0x18);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = target;
    listRecord[1] = pname;
    if (pname - 0x80d6U < 2) {
      listRecord[2] = *params;
      listRecord[3] = params[1];
      listRecord[4] = params[2];
      listRecord[5] = params[3];
    }
  }
  return listRecord;
}

/* _glColorTableParameteriv_Exec @ 0x61814 (476 bytes) */
void _glColorTableParameteriv_Exec(glContext, target, pname, params)
  int glContext;
  undefined4 target;
  int pname;
  uint *params;
{
  double intToDoubleMagic;
  undefined4 glErrorCode;
  float *colorTableScaleBias;
  
  intToDoubleMagic = DOUBLE_00108d58;
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  switch(target) {
  case 0x80d0:
  case 0x80d3:
    colorTableScaleBias = (float *)(glContext + 0x33b0);
    break;
  case 0x80d1:
  case 0x80d4:
    colorTableScaleBias = (float *)(glContext + 0x33d0);
    break;
  case 0x80d2:
  case 0x80d5:
    colorTableScaleBias = (float *)(glContext + 0x33f0);
    break;
  default:
    goto switchD_0006186c_default;
  }
  if (pname == 0x80d6) {
    *colorTableScaleBias = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    colorTableScaleBias[2] = (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic);
    colorTableScaleBias[4] = (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic);
    colorTableScaleBias[6] = (float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic);
  }
  else {
    if (pname != 0x80d7) {
switchD_0006186c_default:
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
storeGlErrorAndReturn:
      *(undefined4 *)(glContext + 0x7574) = glErrorCode;
      return;
    }
    colorTableScaleBias[1] = (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    colorTableScaleBias[3] = (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleMagic);
    colorTableScaleBias[5] = (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleMagic);
    colorTableScaleBias[7] = (float)((double)CONCAT44(0x43300000,params[3] ^ 0x80000000) - intToDoubleMagic);
  }
  *(uint *)(glContext + 0x314) = *(uint *)(glContext + 0x314) | 0x40000000;
  return;
}

/* _glColorTableParameteriv_CompExec @ 0x61a08 (72 bytes) */
void _glColorTableParameteriv_CompExec(glContext, target, pname, params)
  undefined4 glContext;
  undefined4 target;
  undefined4 pname;
  undefined4 params;
{
  ((int (*)())_glColorTableParameteriv_Comp)(glContext,target,pname,params);
  ((void (*)())_glColorTableParameteriv_Exec)(glContext,target,pname,params);
  return;
}

/* _glGetColorTableParameterfv_Exec @ 0x61a50 (368 bytes) */
void _glGetColorTableParameterfv_Exec(glContext, target, pname, params)
  int glContext;
  undefined4 target;
  undefined4 pname;
  float *params;
{
  float alphaComponent;
  ushort colorTableParameterValue;
  undefined4 glErrorCode;
  int colorTable;
  float *targetColorTable;
  
  colorTable = _gleLookUpColorTable(glContext,target);
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (colorTable == 0) {
switchD_00061acc_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  switch(target) {
  case 0x80d0:
  case 0x80d3:
    targetColorTable = (float *)(glContext + 0x33b0);
    break;
  case 0x80d1:
  case 0x80d4:
    targetColorTable = (float *)(glContext + 0x33d0);
    break;
  case 0x80d2:
  case 0x80d5:
    targetColorTable = (float *)(glContext + 0x33f0);
    break;
  default:
    goto switchD_00061acc_default;
  }
  switch(pname) {
  case 0x80d6:
    *params = *targetColorTable;
    params[1] = targetColorTable[2];
    params[2] = targetColorTable[4];
    alphaComponent = targetColorTable[6];
    break;
  case 0x80d7:
    *params = targetColorTable[1];
    params[1] = targetColorTable[3];
    params[2] = targetColorTable[5];
    alphaComponent = targetColorTable[7];
    break;
  case 0x80d8:
    colorTableParameterValue = *(ushort *)(colorTable + 0xbc);
    goto storeParameterAsFloat;
  case 0x80d9:
    colorTableParameterValue = *(ushort *)(colorTable + 0xb0);
storeParameterAsFloat:
    *params = GH_U2F((unsigned int)((colorTableParameterValue | 0x4b000000))) - 8388608.0;
    return;
  case 0x80da:
  case 0x80db:
  case 0x80dc:
  case 0x80dd:
  case 0x80de:
  case 0x80df:
    *params = 8.0;
    return;
  default:
    goto switchD_00061acc_default;
  }
  params[3] = alphaComponent;
  return;
}

/* _glGetColorTableParameteriv_Exec @ 0x61c00 (416 bytes) */
void _glGetColorTableParameteriv_Exec(glContext, target, pname, params)
  int glContext;
  undefined4 target;
  undefined4 pname;
  uint *params;
{
  float alphaComponent;
  undefined4 glErrorCode;
  uint colorTableParameterValue;
  int colorTable;
  float *targetColorTable;
  
  colorTable = _gleLookUpColorTable(glContext,target);
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (colorTable == 0) {
switchD_00061c7c_default:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x500;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  switch(target) {
  case 0x80d0:
  case 0x80d3:
    targetColorTable = (float *)(glContext + 0x33b0);
    break;
  case 0x80d1:
  case 0x80d4:
    targetColorTable = (float *)(glContext + 0x33d0);
    break;
  case 0x80d2:
  case 0x80d5:
    targetColorTable = (float *)(glContext + 0x33f0);
    break;
  default:
    goto switchD_00061c7c_default;
  }
  switch(pname) {
  case 0x80d6:
    *params = (int)*targetColorTable;
    params[1] = (int)targetColorTable[2];
    params[2] = (int)targetColorTable[4];
    alphaComponent = targetColorTable[6];
    goto storeAlphaComponent;
  case 0x80d7:
    *params = (int)targetColorTable[1];
    params[1] = (int)targetColorTable[3];
    params[2] = (int)targetColorTable[5];
    alphaComponent = targetColorTable[7];
storeAlphaComponent:
    params[3] = (int)alphaComponent;
    return;
  case 0x80d8:
    colorTableParameterValue = (uint)*(ushort *)(colorTable + 0xbc);
    break;
  case 0x80d9:
    colorTableParameterValue = (uint)*(ushort *)(colorTable + 0xb0);
    break;
  case 0x80da:
  case 0x80db:
  case 0x80dc:
  case 0x80dd:
  case 0x80de:
  case 0x80df:
    colorTableParameterValue = 8;
    break;
  default:
    goto switchD_00061c7c_default;
  }
  *params = colorTableParameterValue;
  return;
}

/* _glCopyPixels_ListExec @ 0x61de0 (876 bytes) */
undefined4 _glCopyPixels_ListExec(int glContext,undefined4 *recordedArgs,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  int remaining;
  int loopIndex;
  bool rendererInfoByte79Clear;
  bool noStateChangePending;
  char rendererInfoByte79;
  uint dispatchFlags;
  uint changeWord3;
  uint glContextWord4e1c;
  undefined4 glErrorCode;
  int glContextPtr4854;
  int *srcCursor;
  int dirtyWord;
  int framebufferObject;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int matrixChangeBits;
  int *changeWordCursor;
  float *rasterPosRecord;
  double f1AfterCall;
  
  glContextPtr4854 = *(int *)(glContext + 0x4854);
  rasterPosRecord = (float *)(glContextPtr4854 + -0x200);
  if (*(char *)(glContext + 0x2ef) == '\0') {
    return 0x14;
  }
  glContextWord4e1c = *(uint *)(glContext + 0x4e1c);
  if (glContextWord4e1c == 0x1c01) {
    *(undefined4 *)(glContextPtr4854 + -0x200) = *(undefined4 *)(glContext + 0x2e0);
    *(undefined4 *)(glContextPtr4854 + -0x1fc) = *(undefined4 *)(glContext + 0x2e4);
    *(undefined4 *)(glContextPtr4854 + -0x1f8) = *(undefined4 *)(glContext + 0x2e8);
    _gleFeedbackCopyPixels(glContext,rasterPosRecord);
    return 0x14;
  }
  if (glContextWord4e1c < 0x1c02) {
    if (glContextWord4e1c == 0x1c00) {
      if (*(float *)(glContext + 0x31a8) == FLOAT_00108e50) {
        return 0x14;
      }
      if (*(float *)(glContext + 0x31ac) == FLOAT_00108e50) {
        return 0x14;
      }
      if (recordedArgs[2] == 0) {
        return 0x14;
      }
      if (recordedArgs[3] == 0) {
        return 0x14;
      }
      matrixChangeBits = *(int *)(glContext + 0x50ac);
      if (matrixChangeBits != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
        _gleUpdateMatrixFunc(glContext);
        forwardedFloatArg1ThenCalleeResult = f1AfterCall;
      }
      if (*(char *)(glContext + 0x4691) == '\0') goto storeRasterPosition;
      framebufferObject = *(int *)(glContext + 0x744c);
      changeWordCursor = (int *)(glContext + 0x310);
      rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
      if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
        ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixChangeBits,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
                   forwardedFloatArg4,forwardedFloatArg5,forwardedFloatArg6,forwardedFloatArg7,forwardedFloatArg8);
        *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x80000000;
      }
      if ((*(char *)(glContext + 0x4664) == '\0') && (*(int *)(glContext + 0x5430) == 0)) {
loadChangeWord3NoPending:
        changeWord3 = *(uint *)(glContext + 0x31c);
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
        changeWord3 = *(uint *)(glContext + 0x31c);
        if ((changeWord3 & 0x15555) != 0) {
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
             ((dispatchFlags & 8) != (uint)(*(char *)(glContext + 0x759d) == '\0'))) {
            if ((dispatchFlags & 4) == 0) {
              dispatchFlags = dispatchFlags & 0xfffffffe;
              *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x10000000;
            }
            _gleUpdateDispatchCodeChange(glContext,dispatchFlags);
            if (*(char *)(glContext + 0x759d) == '\0') {
              if (*(int *)(glContext + 0x7574) != 0) {
                return 0x14;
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
          *changeWordCursor = 0;
          changeWordCursor = changeWordCursor + 1;
          remaining = remaining + -1;
        } while (remaining != 0);
      }
storeRasterPosition:
      *rasterPosRecord = *(float *)(glContext + 0x4a44) * *(float *)(glContext + 0x2e0) +
                 *(float *)(glContext + 0x4a48);
      *(float *)(glContextPtr4854 + -0x1fc) =
           *(float *)(glContext + 0x4a4c) * *(float *)(glContext + 0x2e4) + *(float *)(glContext + 0x4a50)
      ;
      *(float *)(glContextPtr4854 + -0x1f8) = *(float *)(glContext + 0x4a54) * *(float *)(glContext + 0x2e8);
      (**(code **)(glContext + 0x46a8))
                (*(undefined4 *)(glContext + 0x4688),rasterPosRecord,*recordedArgs,recordedArgs[1],recordedArgs[2],recordedArgs[3]
                 ,recordedArgs[4]);
      return 0x14;
    }
  }
  else if (glContextWord4e1c == 0x1c02) {
    return 0x14;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return 0x14;
  }
  glErrorCode = 0x500;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return 0x14;
}

/* _glCopyPixels_Comp @ 0x6214c (216 bytes) */
int _glCopyPixels_Comp(glContext, x, y, width, height, type)
  int glContext;
  undefined4 x;
  undefined4 y;
  int width;
  int height;
  int type;
{
  undefined4 glErrorCode;
  undefined4 *listRecord;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((width < 0) || (height < 0)) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return glContext;
      }
      glErrorCode = 0x501;
    }
    else {
      if (type - 0x1800U < 3) {
        listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glCopyPixels_ListExec_00110080,0x14);
        if (listRecord == (undefined4 *)0x0) {
          return 0;
        }
        listRecord[4] = type;
        *listRecord = x;
        listRecord[1] = y;
        listRecord[2] = width;
        listRecord[3] = height;
        return (int)listRecord;
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return glContext;
      }
      glErrorCode = 0x500;
    }
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return glContext;
    }
    glErrorCode = 0x502;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return glContext;
}

/* _glCopyPixels_CompExec @ 0x62224 (88 bytes) */
void _glCopyPixels_CompExec(glContext, x, y, width, height, type)
  undefined4 glContext;
  undefined4 x;
  undefined4 y;
  undefined4 width;
  undefined4 height;
  undefined4 type;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((int (*)())_glCopyPixels_Comp)(glContext,x,y,width,height,type);
  ((void (*)())_glCopyPixels_Exec)(glContext,x,y,width,height,type,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,
                     incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

