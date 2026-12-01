#include "decls.h"

/* _glPixelTransferi_CompExec @ 0x7dfa8 (64 bytes) */
void _glPixelTransferi_CompExec(glContext, pname, param)
  undefined4 glContext;
  undefined4 pname;
  undefined4 param;
{
  _glPixelTransferi_Comp(glContext,pname,param);
  _glPixelTransferi_Exec(glContext,pname,param);
  return;
}

/* _glPixelZoom_ListExec @ 0x7dfe8 (44 bytes) */
int _glPixelZoom_ListExec(glContext, listRecord)
  undefined4 glContext;
  float *listRecord;
{
  ((void (*)())_glPixelZoom_Exec)(glContext,(double)*listRecord,(double)listRecord[1]);
  return 8;
}

/* _glPixelZoom_Comp @ 0x7e014 (100 bytes) */
float * _glPixelZoom_Comp(undefined4 glContext,float xfactor,float yfactor)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glPixelZoom_ListExec_00110258,8);
  if (listRecord != (float *)0x0) {
    listRecord[1] = (float)yfactor;
    *listRecord = (float)xfactor;
  }
  return listRecord;
}

/* _glPixelZoom_Exec @ 0x7e078 (156 bytes) */
void _glPixelZoom_Exec(int glContext,float xfactor,float yfactor)
{
  uint transferFlags;
  float doubleOne;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    *(float *)(glContext + 0x31a8) = (float)xfactor;
    doubleOne = (double)FLOAT_00108e54;
    *(float *)(glContext + 0x31ac) = (float)yfactor;
    if (xfactor == (double)doubleOne) {
      transferFlags = *(uint *)(glContext + 0x3414) & 0xffffbfff;
    }
    else {
      transferFlags = *(uint *)(glContext + 0x3414) | 0x4000;
    }
    *(uint *)(glContext + 0x3414) = transferFlags;
    if (yfactor == (double)FLOAT_00108e54) {
      transferFlags = *(uint *)(glContext + 0x3414) & 0xffff7fff;
    }
    else {
      transferFlags = *(uint *)(glContext + 0x3414) | 0x8000;
    }
    *(uint *)(glContext + 0x3414) = transferFlags;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x200000;
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _glPixelZoom_CompExec @ 0x7e114 (80 bytes) */
void _glPixelZoom_CompExec(undefined4 glContext,float xfactor,float yfactor)
{
  ((float * (*)())_glPixelZoom_Comp)(glContext,xfactor,yfactor);
  ((void (*)())_glPixelZoom_Exec)(glContext,xfactor,yfactor);
  return;
}

/* _glPNTrianglesiATIX_ListExec @ 0x7e164 (44 bytes) */
int _glPNTrianglesiATIX_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glPNTrianglesiATIX_Exec)(glContext,*listRecord,listRecord[1]);
  return 8;
}

/* _glPNTrianglesiATIX_Comp @ 0x7e190 (84 bytes) */
int _glPNTrianglesiATIX_Comp(glContext, pname, param)
  undefined4 glContext;
  undefined4 pname;
  undefined4 param;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glPNTrianglesiATIX_ListExec_0011025c,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = param;
    *listRecord = pname;
  }
  return listRecord;
}

/* _glPNTrianglesiATIX_Exec @ 0x7e1e4 (200 bytes) */
void _glPNTrianglesiATIX_Exec(glContext, pname, param)
  int glContext;
  uint pname;
  int param;
{
  undefined4 glErrorCode;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (pname == 0x6093) {
      if (param - 0x6097U < 2) {
        *(short *)(glContext + 0x280a) = (short)param;
        goto markPNTrianglesDirty;
      }
    }
    else if (pname < 0x6094) {
      if ((pname == 0x6092) && (param - 0x6095U < 2)) {
        *(short *)(glContext + 0x2808) = (short)param;
markPNTrianglesDirty:
        *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x80000;
        return;
      }
    }
    else if (pname == 0x6094) {
      if ((param < 0) || (*(int *)(*(int *)(glContext + 0x468c) + 0x9c) < param)) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        glErrorCode = 0x501;
        goto storeGlErrorAndReturn;
      }
      *(int *)(glContext + 0x2800) = param;
      goto markPNTrianglesDirty;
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
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glPNTrianglesiATIX_CompExec @ 0x7e2ac (64 bytes) */
void _glPNTrianglesiATIX_CompExec(glContext, pname, param)
  undefined4 glContext;
  undefined4 pname;
  undefined4 param;
{
  ((int (*)())_glPNTrianglesiATIX_Comp)(glContext,pname,param);
  ((void (*)())_glPNTrianglesiATIX_Exec)(glContext,pname,param);
  return;
}

/* _glPNTrianglesfATIX_Comp @ 0x7e2ec (104 bytes) */
undefined4 * _glPNTrianglesfATIX_Comp(undefined4 glContext,undefined4 pname,double param)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glPNTrianglesiATIX_ListExec_0011025c,8);
  if (listRecord != (undefined4 *)0x0) {
    *listRecord = pname;
    listRecord[1] = (int)param;
  }
  return listRecord;
}

/* _glPNTrianglesfATIX_CompExec @ 0x7e3e4 (216 bytes) */
void _glPNTrianglesfATIX_CompExec(int glContext,undefined4 pname,double param)
{
  int paramAsInt;
  undefined4 glErrorCode;
  
  ((undefined4 * (*)())_glPNTrianglesfATIX_Comp)(glContext,pname,param);
  if (*(short *)(glContext + 0x4a10) < 0) {
    paramAsInt = (int)param;
    if (((paramAsInt == 0x6093) || (paramAsInt < 0x6094)) || (paramAsInt != 0x6094)) {
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x500;
    }
    else {
      if (0x6093 < *(int *)(*(int *)(glContext + 0x468c) + 0x9c)) {
        *(undefined4 *)(glContext + 0x2800) = 0x6094;
        *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x80000;
        return;
      }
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

/* _glPointParameterf_Exec @ 0x7e42c (484 bytes) */
void _glPointParameterf_Exec(int glContext,uint pname,double param)
{
  bool valueAccepted;
  byte dirtyBitIndex;
  byte dirtyBitIndex2;
  int glContextWord5434;
  int dirtyWord348Ptr;
  int glContextWord5424;
  uint paramAsEnum;
  int dirtyWordPtr;
  
  if (pname == 0x8127) {
    glContextWord5434 = *(int *)(glContext + 0x5434);
    *(float *)(glContext + 0x3424) = (float)param;
  }
  else if (pname < 0x8128) {
    if (pname == 0x60b3) {
      if (DOUBLE_00108d80 <= param) {
        paramAsEnum = (int)(param - DOUBLE_00108d80) ^ 0x80000000;
      }
      else {
        paramAsEnum = (uint)(int)param;
      }
      if (paramAsEnum - 0x60b4 < 2) {
        *(short *)(glContext + 0x3442) = (short)paramAsEnum;
        goto markPointParameterDirty;
      }
errorInvalidEnumValue:
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x500;
      }
      goto markPointParameterDirty;
    }
    if (pname != 0x8126) {
errorInvalidEnumPname:
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x500;
        return;
      }
      return;
    }
    glContextWord5434 = *(int *)(glContext + 0x5434);
    *(float *)(glContext + 0x3420) = (float)param;
  }
  else {
    if (pname != 0x8128) {
      if (pname != 0x8863) goto errorInvalidEnumPname;
      if (DOUBLE_00108d80 <= param) {
        paramAsEnum = (int)(param - DOUBLE_00108d80) ^ 0x80000000;
      }
      else {
        paramAsEnum = (uint)(int)param;
      }
      if (paramAsEnum != 0x2000) {
        if (paramAsEnum < 0x2001) {
          valueAccepted = paramAsEnum == 0;
        }
        else {
          valueAccepted = paramAsEnum == 0x2002;
        }
        if (!valueAccepted) goto errorInvalidEnumValue;
      }
      *(short *)(glContext + 0x3440) = (short)paramAsEnum;
      goto markPointParameterDirty;
    }
    glContextWord5434 = *(int *)(glContext + 0x5434);
    *(float *)(glContext + 0x3428) = (float)param;
  }
  if (glContextWord5434 == 0) {
    dirtyBitIndex = *(byte *)(*(int *)(glContext + 0x5420) + 0x325);
  }
  else {
    dirtyBitIndex = *(byte *)(*(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x359);
  }
  dirtyWordPtr = (dirtyBitIndex >> 3 & 0x1c) + glContext;
  glContextWord5424 = *(int *)(glContext + 0x5424);
  *(uint *)(dirtyWordPtr + 0x324) = *(uint *)(dirtyWordPtr + 0x324) | 1 << (dirtyBitIndex & 0x1f);
  dirtyBitIndex2 = *(byte *)(glContextWord5424 + 0x325);
  dirtyWord348Ptr = (dirtyBitIndex2 >> 3 & 0x1c) + glContext;
  *(uint *)(dirtyWord348Ptr + 0x348) = *(uint *)(dirtyWord348Ptr + 0x348) | 1 << (dirtyBitIndex2 & 0x1f);
markPointParameterDirty:
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x400000;
  return;
}

/* _glPointParameterf_Comp @ 0x7e610 (92 bytes) */
undefined4 * _glPointParameterf_Comp(undefined4 glContext,undefined4 pname,float param)
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glPointParameterf_ListExec_0011026c,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = (float)param;
    *listRecord = pname;
  }
  return listRecord;
}

/* _glPointParameterf_CompExec @ 0x7e66c (72 bytes) */
void _glPointParameterf_CompExec(undefined4 glContext,undefined4 pname,float param)
{
  ((undefined4 * (*)())_glPointParameterf_Comp)(glContext,pname,param);
  ((void (*)())_glPointParameterf_Exec)(glContext,pname,param);
  return;
}

/* _glPointParameterf_ListExec @ 0x7e6b4 (44 bytes) */
int _glPointParameterf_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glPointParameterf_Exec)(glContext,*listRecord,(double)GH_U2F((unsigned int)(listRecord[1])));
  return 8;
}

/* _glPointParameterfv_Exec @ 0x7e6e0 (616 bytes) */
void _glPointParameterfv_Exec(glContext, pname, params)
  int glContext;
  uint pname;
  float *params;
{
  bool enumMatchesAllowedValue;
  bool glContextWord5434IsZero;
  byte dirtyBitNumber;
  uint enumValue;
  int glContextWord5424;
  int dirtyWordAddress348;
  int dirtyWordAddress324;
  float paramAsDouble;
  
  if (pname == 0x8127) {
    glContextWord5434IsZero = *(int *)(glContext + 0x5434) == 0;
    *(float *)(glContext + 0x3424) = *params;
markPointParamDirtyBit:
    if (glContextWord5434IsZero) {
      dirtyBitNumber = *(byte *)(*(int *)(glContext + 0x5420) + 0x325);
    }
    else {
      dirtyBitNumber = *(byte *)(*(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x359);
    }
    dirtyWordAddress324 = (dirtyBitNumber >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordAddress324 + 0x324) = *(uint *)(dirtyWordAddress324 + 0x324) | 1 << (dirtyBitNumber & 0x1f);
    dirtyBitNumber = *(byte *)(glContextWord5424 + 0x325);
  }
  else {
    if (pname < 0x8128) {
      if (pname == 0x60b3) {
        paramAsDouble = (double)*params;
        if (DOUBLE_00108d80 <= (double)paramAsDouble) {
          enumValue = (int)((double)paramAsDouble - DOUBLE_00108d80) ^ 0x80000000;
        }
        else {
          enumValue = (uint)(int)*params;
        }
        if (enumValue - 0x60b4 < 2) {
          *(short *)(glContext + 0x3442) = (short)enumValue;
          goto markPointParameterDirty;
        }
errorInvalidEnumValue:
        if (*(int *)(glContext + 0x7574) == 0) {
          *(undefined4 *)(glContext + 0x7574) = 0x500;
        }
        goto markPointParameterDirty;
      }
      if (pname != 0x8126) {
errorInvalidEnumPname:
        if (*(int *)(glContext + 0x7574) == 0) {
          *(undefined4 *)(glContext + 0x7574) = 0x500;
          return;
        }
        return;
      }
      glContextWord5434IsZero = *(int *)(glContext + 0x5434) == 0;
      *(float *)(glContext + 0x3420) = *params;
      goto markPointParamDirtyBit;
    }
    if (pname != 0x8129) {
      if (0x8128 < pname) {
        if (pname != 0x8863) goto errorInvalidEnumPname;
        paramAsDouble = (double)*params;
        if (DOUBLE_00108d80 <= (double)paramAsDouble) {
          enumValue = (int)((double)paramAsDouble - DOUBLE_00108d80) ^ 0x80000000;
        }
        else {
          enumValue = (uint)(int)*params;
        }
        if (enumValue != 0x2000) {
          if (enumValue < 0x2001) {
            enumMatchesAllowedValue = enumValue == 0;
          }
          else {
            enumMatchesAllowedValue = enumValue == 0x2002;
          }
          if (!enumMatchesAllowedValue) goto errorInvalidEnumValue;
        }
        *(short *)(glContext + 0x3440) = (short)enumValue;
        goto markPointParameterDirty;
      }
      glContextWord5434IsZero = *(int *)(glContext + 0x5434) == 0;
      *(float *)(glContext + 0x3428) = *params;
      goto markPointParamDirtyBit;
    }
    *(float *)(glContext + 0x342c) = *params;
    *(float *)(glContext + 0x3430) = params[1];
    *(float *)(glContext + 0x3434) = params[2];
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitNumber = *(byte *)(*(int *)(glContext + 0x5420) + 0x326);
    }
    else {
      dirtyBitNumber = *(byte *)(*(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x35a);
    }
    dirtyWordAddress324 = (dirtyBitNumber >> 3 & 0x1c) + glContext;
    glContextWord5424 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordAddress324 + 0x324) = *(uint *)(dirtyWordAddress324 + 0x324) | 1 << (dirtyBitNumber & 0x1f);
    dirtyBitNumber = *(byte *)(glContextWord5424 + 0x326);
  }
  dirtyWordAddress348 = (dirtyBitNumber >> 3 & 0x1c) + glContext;
  *(uint *)(dirtyWordAddress348 + 0x348) = *(uint *)(dirtyWordAddress348 + 0x348) | 1 << (dirtyBitNumber & 0x1f);
markPointParameterDirty:
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x400000;
  return;
}

/* _glPointParameterfv_Comp @ 0x7e948 (148 bytes) */
int _glPointParameterfv_Comp(glContext, pname, params)
  undefined4 glContext;
  int pname;
  int *params;
{
  int paramWord;
  int *dstCursor;
  int remaining;
  
  remaining = 3;
  if (pname != 0x8129) {
    remaining = 1;
  }
  dstCursor = (int *)_gleAddListItem(glContext,PTR__glPointParameterfv_ListExec_00110268,remaining * 4 + 4);
  if ((dstCursor != (int *)0x0) && (*dstCursor = pname, remaining != 0)) {
    dstCursor = dstCursor + 1;
    do {
      paramWord = *params;
      params = params + 1;
      *dstCursor = paramWord;
      dstCursor = dstCursor + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
  }
  return dstCursor;
}

/* _glPointParameterfv_CompExec @ 0x7e9dc (64 bytes) */
void _glPointParameterfv_CompExec(glContext, pname, params)
  undefined4 glContext;
  undefined4 pname;
  undefined4 params;
{
  ((int (*)())_glPointParameterfv_Comp)(glContext,pname,params);
  ((void (*)())_glPointParameterfv_Exec)(glContext,pname,params);
  return;
}

/* _glPointParameterfv_ListExec @ 0x7ea1c (88 bytes) */
int _glPointParameterfv_ListExec(glContext, listRecord)
  undefined4 glContext;
  int *listRecord;
{
  int valueCount;
  
  valueCount = 3;
  if (*listRecord != 0x8129) {
    valueCount = 1;
  }
  ((void (*)())_glPointParameterfv_Exec)(glContext,*listRecord,listRecord + 1);
  return valueCount * 4 + 4;
}

/* _glPointParameteriARB_Exec @ 0x7ea74 (480 bytes) */
void _glPointParameteriARB_Exec(glContext, pname, param)
  int glContext;
  uint pname;
  uint param;
{
  bool word5434IsZero;
  bool rModeValid;
  byte dirtyBitIndex;
  int glContextWord5424;
  int dirtyWord348;
  int dirtyWord324;
  
  if (pname == 0x8127) {
    word5434IsZero = *(int *)(glContext + 0x5434) == 0;
    *(float *)(glContext + 0x3424) =
         (float)((double)CONCAT44(0x43300000,param ^ 0x80000000) - DOUBLE_00108d58);
  }
  else if (pname < 0x8128) {
    if (pname == 0x60b3) {
      if (param - 0x60b4 < 2) {
        *(short *)(glContext + 0x3442) = (short)param;
        goto markPointParameterDirty;
      }
errorInvalidEnumValue:
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x500;
      }
      goto markPointParameterDirty;
    }
    if (pname != 0x8126) {
errorInvalidEnumPname:
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x500;
        return;
      }
      return;
    }
    word5434IsZero = *(int *)(glContext + 0x5434) == 0;
    *(float *)(glContext + 0x3420) =
         (float)((double)CONCAT44(0x43300000,param ^ 0x80000000) - DOUBLE_00108d58);
  }
  else {
    if (pname != 0x8128) {
      if (pname != 0x8863) goto errorInvalidEnumPname;
      if (param != 0x2000) {
        if (param < 0x2001) {
          rModeValid = param == 0;
        }
        else {
          rModeValid = param == 0x2002;
        }
        if (!rModeValid) goto errorInvalidEnumValue;
      }
      *(short *)(glContext + 0x3440) = (short)param;
      goto markPointParameterDirty;
    }
    word5434IsZero = *(int *)(glContext + 0x5434) == 0;
    *(float *)(glContext + 0x3428) =
         (float)((double)CONCAT44(0x43300000,param ^ 0x80000000) - DOUBLE_00108d58);
  }
  if (word5434IsZero) {
    dirtyBitIndex = *(byte *)(*(int *)(glContext + 0x5420) + 0x325);
  }
  else {
    dirtyBitIndex = *(byte *)(*(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x359);
  }
  dirtyWord324 = (dirtyBitIndex >> 3 & 0x1c) + glContext;
  glContextWord5424 = *(int *)(glContext + 0x5424);
  *(uint *)(dirtyWord324 + 0x324) = *(uint *)(dirtyWord324 + 0x324) | 1 << (dirtyBitIndex & 0x1f);
  dirtyBitIndex = *(byte *)(glContextWord5424 + 0x325);
  dirtyWord348 = (dirtyBitIndex >> 3 & 0x1c) + glContext;
  *(uint *)(dirtyWord348 + 0x348) = *(uint *)(dirtyWord348 + 0x348) | 1 << (dirtyBitIndex & 0x1f);
markPointParameterDirty:
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x400000;
  return;
}

/* _glPointParameteriARB_Comp @ 0x7ec54 (84 bytes) */
int _glPointParameteriARB_Comp(glContext, pname, param)
  undefined4 glContext;
  undefined4 pname;
  undefined4 param;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glPointParameteriARB_ListExec_00110264,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = param;
    *listRecord = pname;
  }
  return listRecord;
}

/* _glPointParameteriARB_CompExec @ 0x7eca8 (64 bytes) */
void _glPointParameteriARB_CompExec(glContext, pname, param)
  undefined4 glContext;
  undefined4 pname;
  undefined4 param;
{
  ((int (*)())_glPointParameteriARB_Comp)(glContext,pname,param);
  ((void (*)())_glPointParameteriARB_Exec)(glContext,pname,param);
  return;
}

/* _glPointParameteriARB_ListExec @ 0x7ece8 (44 bytes) */
int _glPointParameteriARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glPointParameteriARB_Exec)(glContext,*listRecord,listRecord[1]);
  return 8;
}

/* _glPointParameterivARB_Exec @ 0x7ed14 (688 bytes) */
void _glPointParameterivARB_Exec(glContext, pname, params)
  int glContext;
  uint pname;
  uint *params;
{
  bool glContextWord5434IsZero;
  byte dirtyBitNumber;
  double intToDoubleBias;
  uint paramValue;
  int glContextPtr5424ThenDirtyWordBase348;
  int dirtyWordBase324;
  
  intToDoubleBias = DOUBLE_00108d58;
  if (pname == 0x8127) {
    glContextWord5434IsZero = *(int *)(glContext + 0x5434) == 0;
    *(float *)(glContext + 0x3424) =
         (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
markPointParamDirtyBit:
    if (glContextWord5434IsZero) {
      dirtyBitNumber = *(byte *)(*(int *)(glContext + 0x5420) + 0x325);
    }
    else {
      dirtyBitNumber = *(byte *)(*(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x359);
    }
    dirtyWordBase324 = (dirtyBitNumber >> 3 & 0x1c) + glContext;
    glContextPtr5424ThenDirtyWordBase348 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordBase324 + 0x324) = *(uint *)(dirtyWordBase324 + 0x324) | 1 << (dirtyBitNumber & 0x1f);
    dirtyBitNumber = *(byte *)(glContextPtr5424ThenDirtyWordBase348 + 0x325);
  }
  else {
    if (pname < 0x8128) {
      if (pname == 0x60b3) {
        if (*params - 0x60b4 < 2) {
          *(short *)(glContext + 0x3442) = (short)*params;
          goto markPointParameterDirty;
        }
errorInvalidEnumValue:
        if (*(int *)(glContext + 0x7574) == 0) {
          *(undefined4 *)(glContext + 0x7574) = 0x500;
        }
        goto markPointParameterDirty;
      }
      if (pname != 0x8126) {
errorInvalidEnumPname:
        if (*(int *)(glContext + 0x7574) == 0) {
          *(undefined4 *)(glContext + 0x7574) = 0x500;
          return;
        }
        return;
      }
      glContextWord5434IsZero = *(int *)(glContext + 0x5434) == 0;
      *(float *)(glContext + 0x3420) =
           (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
      goto markPointParamDirtyBit;
    }
    if (pname != 0x8129) {
      if (0x8128 < pname) {
        if (pname != 0x8863) goto errorInvalidEnumPname;
        paramValue = *params;
        if (paramValue != 0x2000) {
          if (paramValue < 0x2001) {
            glContextWord5434IsZero = paramValue == 0;
          }
          else {
            glContextWord5434IsZero = paramValue == 0x2002;
          }
          if (!glContextWord5434IsZero) goto errorInvalidEnumValue;
        }
        *(short *)(glContext + 0x3440) = (short)paramValue;
        goto markPointParameterDirty;
      }
      glContextWord5434IsZero = *(int *)(glContext + 0x5434) == 0;
      *(float *)(glContext + 0x3428) =
           (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
      goto markPointParamDirtyBit;
    }
    *(float *)(glContext + 0x342c) =
         (float)((double)CONCAT44(0x43300000,*params ^ 0x80000000) - DOUBLE_00108d58);
    *(float *)(glContext + 0x3430) =
         (float)((double)CONCAT44(0x43300000,params[1] ^ 0x80000000) - intToDoubleBias);
    *(float *)(glContext + 0x3434) =
         (float)((double)CONCAT44(0x43300000,params[2] ^ 0x80000000) - intToDoubleBias);
    if (*(int *)(glContext + 0x5434) == 0) {
      dirtyBitNumber = *(byte *)(*(int *)(glContext + 0x5420) + 0x326);
    }
    else {
      dirtyBitNumber = *(byte *)(*(int *)(*(int *)(glContext + 0x5430) + 0x20) + 0x35a);
    }
    dirtyWordBase324 = (dirtyBitNumber >> 3 & 0x1c) + glContext;
    glContextPtr5424ThenDirtyWordBase348 = *(int *)(glContext + 0x5424);
    *(uint *)(dirtyWordBase324 + 0x324) = *(uint *)(dirtyWordBase324 + 0x324) | 1 << (dirtyBitNumber & 0x1f);
    dirtyBitNumber = *(byte *)(glContextPtr5424ThenDirtyWordBase348 + 0x326);
  }
  glContextPtr5424ThenDirtyWordBase348 = (dirtyBitNumber >> 3 & 0x1c) + glContext;
  *(uint *)(glContextPtr5424ThenDirtyWordBase348 + 0x348) = *(uint *)(glContextPtr5424ThenDirtyWordBase348 + 0x348) | 1 << (dirtyBitNumber & 0x1f);
markPointParameterDirty:
  *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x400000;
  return;
}

/* _glPointParameterivARB_Comp @ 0x7efc4 (148 bytes) */
int _glPointParameterivARB_Comp(glContext, pname, params)
  undefined4 glContext;
  int pname;
  int *params;
{
  int paramValue;
  int *dstCursor;
  int remaining;
  
  remaining = 3;
  if (pname != 0x8129) {
    remaining = 1;
  }
  dstCursor = (int *)_gleAddListItem(glContext,PTR__glPointParameterivARB_ListExec_00110260,remaining * 4 + 4
                                 );
  if ((dstCursor != (int *)0x0) && (*dstCursor = pname, remaining != 0)) {
    dstCursor = dstCursor + 1;
    do {
      paramValue = *params;
      params = params + 1;
      *dstCursor = paramValue;
      dstCursor = dstCursor + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
  }
  return dstCursor;
}

/* _glPointParameterivARB_CompExec @ 0x7f058 (64 bytes) */
void _glPointParameterivARB_CompExec(glContext, pname, params)
  undefined4 glContext;
  undefined4 pname;
  undefined4 params;
{
  ((int (*)())_glPointParameterivARB_Comp)(glContext,pname,params);
  ((void (*)())_glPointParameterivARB_Exec)(glContext,pname,params);
  return;
}

/* _glPointParameterivARB_ListExec @ 0x7f098 (88 bytes) */
int _glPointParameterivARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  int *listRecord;
{
  int paramCount;
  
  paramCount = 3;
  if (*listRecord != 0x8129) {
    paramCount = 1;
  }
  ((void (*)())_glPointParameterivARB_Exec)(glContext,*listRecord,listRecord + 1);
  return paramCount * 4 + 4;
}

/* _glPointSize_ListExec @ 0x7f0f0 (40 bytes) */
int _glPointSize_ListExec(glContext, listRecord)
  undefined4 glContext;
  float *listRecord;
{
  ((void (*)())_glPointSize_Exec)(glContext,(double)*listRecord);
  return 4;
}

/* _glPointSize_Comp @ 0x7f118 (84 bytes) */
float * _glPointSize_Comp(undefined4 glContext,float size)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glPointSize_ListExec_00110270,4);
  if (listRecord != (float *)0x0) {
    *listRecord = (float)size;
  }
  return listRecord;
}

/* _glPointSize_CompExec @ 0x7f16c (64 bytes) */
void _glPointSize_CompExec(undefined4 glContext,float size)
{
  ((float * (*)())_glPointSize_Comp)(glContext,size);
  ((void (*)())_glPointSize_Exec)(glContext,size);
  return;
}

/* _glPolygonMode_ListExec @ 0x7f1ac (44 bytes) */
int _glPolygonMode_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glPolygonMode_Exec(glContext,*listRecord,listRecord[1]);
  return 8;
}

/* _glPolygonMode_Comp @ 0x7f1d8 (84 bytes) */
int _glPolygonMode_Comp(glContext, face, mode)
  undefined4 glContext;
  undefined4 face;
  undefined4 mode;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glPolygonMode_ListExec_00110274,8);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[1] = mode;
    *listRecord = face;
  }
  return listRecord;
}

/* _glPolygonMode_CompExec @ 0x7f22c (64 bytes) */
void _glPolygonMode_CompExec(glContext, face, mode)
  undefined4 glContext;
  undefined4 face;
  undefined4 mode;
{
  ((int (*)())_glPolygonMode_Comp)(glContext,face,mode);
  _glPolygonMode_Exec(glContext,face,mode);
  return;
}

/* _glPolygonOffset_ListExec @ 0x7f26c (44 bytes) */
int _glPolygonOffset_ListExec(glContext, listRecord)
  undefined4 glContext;
  float *listRecord;
{
  ((void (*)())_glPolygonOffset_Exec)(glContext,(double)*listRecord,(double)listRecord[1]);
  return 8;
}

/* _glPolygonOffset_Comp @ 0x7f298 (100 bytes) */
float * _glPolygonOffset_Comp(undefined4 glContext,float factor,float units)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glPolygonOffset_ListExec_00110278,8);
  if (listRecord != (float *)0x0) {
    listRecord[1] = (float)units;
    *listRecord = (float)factor;
  }
  return listRecord;
}

/* _glPolygonOffset_Exec @ 0x7f2fc (60 bytes) */
void _glPolygonOffset_Exec(int glContext,float factor,float units)
{
  if (*(short *)(glContext + 0x4a10) < 0) {
    *(float *)(glContext + 0x34c8) = (float)factor;
    *(float *)(glContext + 0x34cc) = (float)units;
    *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x800000;
    return;
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  *(undefined4 *)(glContext + 0x7574) = 0x502;
  return;
}

/* _glPolygonOffset_CompExec @ 0x7f338 (80 bytes) */
void _glPolygonOffset_CompExec(undefined4 glContext,float factor,float units)
{
  ((float * (*)())_glPolygonOffset_Comp)(glContext,factor,units);
  ((void (*)())_glPolygonOffset_Exec)(glContext,factor,units);
  return;
}

/* _glSetRasterPos_ListExec @ 0x7f388 (88 bytes) */
int _glSetRasterPos_ListExec(glContext, listRecord)
  int glContext;
  float *listRecord;
{
  if (*(short *)(glContext + 0x4a10) < 0) {
    ((void (*)())_gleSetRasterPos)(glContext,(double)*listRecord,(double)listRecord[1],(double)listRecord[2],
                     (double)listRecord[3]);
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return 0x10;
}

/* _glSetRasterPos_Comp @ 0x7f3e0 (92 bytes) */
void _glSetRasterPos_Comp(undefined4 glContext,float x,float y,float z,float w)
{
  float *listRecord;
  
  listRecord = (float *)_gleAddListItem(glContext,PTR__glSetRasterPos_ListExec_0011027c,0x10);
  if (listRecord != (float *)0x0) {
    listRecord[3] = (float)w;
    *listRecord = (float)x;
    listRecord[1] = (float)y;
    listRecord[2] = (float)z;
  }
  return;
}

/* _glRasterPos2d_Comp @ 0x7f43c (44 bytes) */
void _glRasterPos2d_Comp(undefined4 glContext,double x,double y)
{
  ((void (*)())_glSetRasterPos_Comp)(glContext,(double)(float)x,(double)(float)y,(double)FLOAT_00108e50,
             (double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2d_Exec @ 0x7f468 (732 bytes) */
void _glRasterPos2d_Exec(int glContext,double x,double y,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  int *srcCursor;
  int dirtyBitArrayWord;
  int framebufferObject;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double f1AfterCall;
  double fparam_1_00;
  double fparam_2_00;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if ((*(int *)(glContext + 0x744c) == 0) && (-1 < *(int *)(glContext + 0x310))) goto callSetRasterPos;
  matrixFuncDirty = *(int *)(glContext + 0x50ac);
  fparam_1_00 = x;
  fparam_2_00 = y;
  if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    fparam_1_00 = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto callSetRasterPos;
  framebufferObject = *(int *)(glContext + 0x744c);
  dirtyFlagWords = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixFuncDirty,fparam_1_00,fparam_2_00,forwardedFloatArg3,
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
storeGlErrorAndReturn:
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
      *dirtyFlagWords = 0;
      dirtyFlagWords = dirtyFlagWords + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
  }
callSetRasterPos:
  ((void (*)())_gleSetRasterPos)(glContext,(double)(float)x,(double)(float)y,(double)FLOAT_00108e50,
                   (double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2d_CompExec @ 0x7f744 (80 bytes) */
void _glRasterPos2d_CompExec(undefined4 glContext,double x,double y)
{
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glRasterPos2d_Comp)(glContext,x,y);
  ((void (*)())_glRasterPos2d_Exec)(glContext,x,y,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glRasterPos2dv_Comp @ 0x7f794 (52 bytes) */
void _glRasterPos2dv_Comp(glContext, v)
  undefined4 glContext;
  double *v;
{
  ((void (*)())_glSetRasterPos_Comp)(glContext,(double)(float)*v,(double)(float)v[1],(double)FLOAT_00108e50,
             (double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2dv_Exec @ 0x7f7c8 (712 bytes) */
void _glRasterPos2dv_Exec(int glContext,double *v,double forwardedF1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79IsZero;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  int *srcCursor;
  int dirtyBitArrayWord;
  int framebufferObject;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double f1AfterCall;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if ((*(int *)(glContext + 0x744c) == 0) && (-1 < *(int *)(glContext + 0x310))) goto callSetRasterPos;
  matrixFuncDirty = *(int *)(glContext + 0x50ac);
  if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedF1 = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto callSetRasterPos;
  framebufferObject = *(int *)(glContext + 0x744c);
  dirtyFlagWords = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixFuncDirty,forwardedF1,forwardedFloatArg2,forwardedFloatArg3,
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
storeGlErrorAndReturn:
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
      *dirtyFlagWords = 0;
      dirtyFlagWords = dirtyFlagWords + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
  }
callSetRasterPos:
  ((void (*)())_gleSetRasterPos)(glContext,(double)(float)(*v),(double)(float)(v[1]),(double)FLOAT_00108e50,
                   (double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2dv_CompExec @ 0x7fa90 (56 bytes) */
void _glRasterPos2dv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glRasterPos2dv_Comp)(glContext,v);
  ((void (*)())_glRasterPos2dv_Exec)(glContext,v,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glRasterPos2f_Comp @ 0x7fac8 (36 bytes) */
void _glRasterPos2f_Comp(undefined4 glContext,float x,float y)
{
  ((void (*)())_glSetRasterPos_Comp)(glContext,x,y,(double)FLOAT_00108e50,(double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2f_Exec @ 0x7faec (732 bytes) */
void _glRasterPos2f_Exec(int glContext,float x,float y,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Zero;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  int *srcCursor;
  int dirtyWord;
  int framebufferObject;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double f1AfterCall;
  double fparam_1_00;
  double fparam_2_00;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if ((*(int *)(glContext + 0x744c) == 0) && (-1 < *(int *)(glContext + 0x310))) goto callSetRasterPos;
  matrixFuncDirty = *(int *)(glContext + 0x50ac);
  fparam_1_00 = x;
  fparam_2_00 = y;
  if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    fparam_1_00 = f1AfterCall;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto callSetRasterPos;
  framebufferObject = *(int *)(glContext + 0x744c);
  dirtyFlagWords = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixFuncDirty,fparam_1_00,fparam_2_00,forwardedFloatArg3,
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
storeGlErrorAndReturn:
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
      *dirtyFlagWords = 0;
      dirtyFlagWords = dirtyFlagWords + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
  }
callSetRasterPos:
  ((void (*)())_gleSetRasterPos)(glContext,x,y,(double)FLOAT_00108e50,(double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2f_CompExec @ 0x7fdc8 (80 bytes) */
void _glRasterPos2f_CompExec(undefined4 glContext,float x,float y)
{
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glRasterPos2f_Comp)(glContext,x,y);
  ((void (*)())_glRasterPos2f_Exec)(glContext,x,y,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glRasterPos2fv_Comp @ 0x7fe18 (44 bytes) */
void _glRasterPos2fv_Comp(glContext, v)
  undefined4 glContext;
  float *v;
{
  ((void (*)())_glSetRasterPos_Comp)(glContext,(double)*v,(double)v[1],(double)FLOAT_00108e50,
             (double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2fv_Exec @ 0x7fe44 (704 bytes) */
void _glRasterPos2fv_Exec(int glContext,float *v,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  int *srcCursor;
  int dirtyBitArrayWord;
  int framebufferObject;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double updateMatrixCalleeF1;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if ((*(int *)(glContext + 0x744c) == 0) && (-1 < *(int *)(glContext + 0x310))) goto callSetRasterPos;
  matrixFuncDirty = *(int *)(glContext + 0x50ac);
  if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
    _gleUpdateMatrixFunc(glContext);
    forwardedFloatArg1ThenCalleeResult = updateMatrixCalleeF1;
  }
  if (*(char *)(glContext + 0x4691) == '\0') goto callSetRasterPos;
  framebufferObject = *(int *)(glContext + 0x744c);
  dirtyFlagWords = (int *)(glContext + 0x310);
  rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
  if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
    ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixFuncDirty,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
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
storeGlErrorAndReturn:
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
      *dirtyFlagWords = 0;
      dirtyFlagWords = dirtyFlagWords + 1;
      remaining = remaining + -1;
    } while (remaining != 0);
  }
callSetRasterPos:
  ((void (*)())_gleSetRasterPos)(glContext,(double)*v,(double)v[1],(double)FLOAT_00108e50,
                   (double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2fv_CompExec @ 0x80104 (56 bytes) */
void _glRasterPos2fv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  double incomingFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glRasterPos2fv_Comp)(glContext,v);
  ((void (*)())_glRasterPos2fv_Exec)(glContext,v,incomingFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glRasterPos2i_Comp @ 0x8013c (120 bytes) */
void _glRasterPos2i_Comp(glContext, x, y)
  undefined4 glContext;
  uint x;
  uint y;
{
  ((void (*)())_glSetRasterPos_Comp)(glContext,(double)(float)((double)CONCAT44(0x43300000,x ^ 0x80000000) -
                                    DOUBLE_00108d58),
             (double)(float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - DOUBLE_00108d58),
             (double)FLOAT_00108e50,(double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2i_CompExec @ 0x801b4 (64 bytes) */
void _glRasterPos2i_CompExec(glContext, x, y)
  undefined4 glContext;
  undefined4 x;
  undefined4 y;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glRasterPos2i_Comp)(glContext,x,y);
  ((void (*)())_glRasterPos2i_Exec)(glContext,x,y,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glRasterPos2iv_Comp @ 0x801f4 (128 bytes) */
void _glRasterPos2iv_Comp(glContext, v)
  undefined4 glContext;
  uint *v;
{
  ((void (*)())_glSetRasterPos_Comp)(glContext,(double)(float)((double)CONCAT44(0x43300000,*v ^ 0x80000000) -
                                    DOUBLE_00108d58),
             (double)(float)((double)CONCAT44(0x43300000,v[1] ^ 0x80000000) - DOUBLE_00108d58)
             ,(double)FLOAT_00108e50,(double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2iv_Exec @ 0x80274 (744 bytes) */
void _glRasterPos2iv_Exec(int glContext,uint *v,double forwardedF1,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79IsZero;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  int *srcCursor;
  int dirtyBitArrayWord;
  int framebufferObject;
  undefined4 incomingR5;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint dirtyWord3ThenMasked;
  uint dispatchFlags;
  int *dirtyFlagWords;
  double f1AfterCall;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
      matrixFuncDirty = *(int *)(glContext + 0x50ac);
      if (matrixFuncDirty != 0 || (*(uint *)(glContext + 0x505c) & *(uint *)(glContext + 0x50b0)) != 0) {
        _gleUpdateMatrixFunc(glContext);
        forwardedF1 = f1AfterCall;
      }
      if (*(char *)(glContext + 0x4691) != '\0') {
        framebufferObject = *(int *)(glContext + 0x744c);
        dirtyFlagWords = (int *)(glContext + 0x310);
        rendererInfoByte79 = *(char *)(*(int *)(glContext + 0x468c) + 0x79);
        if ((framebufferObject != 0) && (*(int *)(framebufferObject + 0xec) != 0)) {
          ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,incomingR5,incomingR6,incomingR7,incomingR8,matrixFuncDirty,forwardedF1,forwardedFloatArg2,forwardedFloatArg3,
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
    ((void (*)())_gleSetRasterPos)(glContext,(double)(float)((double)CONCAT44(0x43300000,*v ^ 0x80000000) -
                                            DOUBLE_00108d58),
                     (double)(float)((double)CONCAT44(0x43300000,v[1] ^ 0x80000000) -
                                    DOUBLE_00108d58),(double)FLOAT_00108e50,(double)FLOAT_00108e54);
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

/* _glRasterPos2iv_CompExec @ 0x8055c (56 bytes) */
void _glRasterPos2iv_CompExec(glContext, v)
  undefined4 glContext;
  undefined4 v;
{
  double forwardedFloatArg1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glRasterPos2iv_Comp)(glContext,v);
  ((void (*)())_glRasterPos2iv_Exec)(glContext,v,forwardedFloatArg1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glRasterPos2s_Comp @ 0x80594 (120 bytes) */
void _glRasterPos2s_Comp(glContext, x, y)
  undefined4 glContext;
  uint x;
  uint y;
{
  ((void (*)())_glSetRasterPos_Comp)(glContext,(double)(float)((double)CONCAT44(0x43300000,x ^ 0x80000000) -
                                    DOUBLE_00108d58),
             (double)(float)((double)CONCAT44(0x43300000,y ^ 0x80000000) - DOUBLE_00108d58),
             (double)FLOAT_00108e50,(double)FLOAT_00108e54);
  return;
}

/* _glRasterPos2s_Exec @ 0x8060c (740 bytes) */
void _glRasterPos2s_Exec(int glContext,uint x,uint y,double forwardedFloatArg1ThenCalleeResult,double forwardedFloatArg2,double forwardedFloatArg3,double forwardedFloatArg4,double forwardedFloatArg5,double forwardedFloatArg6,double forwardedFloatArg7,double forwardedFloatArg8)
{
  bool rendererInfoByte79Clear;
  bool stateClean;
  char rendererInfoByte79;
  undefined4 glErrorCode;
  int *srcCursor;
  int dirtyBitArrayWord;
  int framebufferObject;
  undefined4 incomingR6;
  undefined4 incomingR7;
  undefined4 incomingR8;
  int matrixFuncDirty;
  int remaining;
  int loopIndex;
  uint yCopy;
  uint dispatchFlags;
  uint dirtyWord3ThenMasked;
  int *dirtyFlagWords;
  double f1AfterCall;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((*(int *)(glContext + 0x744c) != 0) || (*(int *)(glContext + 0x310) < 0)) {
      matrixFuncDirty = *(int *)(glContext + 0x50ac);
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
          ((void (*)())_gleUpdateFramebufferCompleteness)(glContext,framebufferObject + 0x10,yCopy,incomingR6,incomingR7,incomingR8,matrixFuncDirty,forwardedFloatArg1ThenCalleeResult,forwardedFloatArg2,forwardedFloatArg3,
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
    ((void (*)())_gleSetRasterPos)(glContext,(double)(float)((double)CONCAT44(0x43300000,x ^ 0x80000000) -
                                            DOUBLE_00108d58),
                     (double)(float)((double)CONCAT44(0x43300000,y ^ 0x80000000) -
                                    DOUBLE_00108d58),(double)FLOAT_00108e50,(double)FLOAT_00108e54);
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

/* _glRasterPos2s_CompExec @ 0x808f0 (64 bytes) */
void _glRasterPos2s_CompExec(glContext, x, y)
  undefined4 glContext;
  undefined4 x;
  undefined4 y;
{
  double incomingFpr1;
  double incomingFpr2;
  double incomingFpr3;
  double incomingFpr4;
  double incomingFpr5;
  double incomingFpr6;
  double incomingFpr7;
  double incomingFpr8;
  
  ((void (*)())_glRasterPos2s_Comp)(glContext,x,y);
  ((void (*)())_glRasterPos2s_Exec)(glContext,x,y,incomingFpr1,incomingFpr2,incomingFpr3,incomingFpr4,incomingFpr5,incomingFpr6,incomingFpr7,incomingFpr8);
  return;
}

/* _glRasterPos2sv_Comp @ 0x80930 (128 bytes) */
void _glRasterPos2sv_Comp(glContext, v)
  undefined4 glContext;
  short *v;
{
  ((void (*)())_glSetRasterPos_Comp)(glContext,(double)(float)((double)CONCAT44(0x43300000,(int)*v ^ 0x80000000) -
                                    DOUBLE_00108d58),
             (double)(float)((double)CONCAT44(0x43300000,(int)v[1] ^ 0x80000000) -
                            DOUBLE_00108d58),(double)FLOAT_00108e50,(double)FLOAT_00108e54);
  return;
}

