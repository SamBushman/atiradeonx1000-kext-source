#include "decls.h"

/* _glUniform2fARB_ListExec @ 0x8cb60 (52 bytes) */
int _glUniform2fARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glUniform2fARB_Exec)(glContext,*listRecord,(double)GH_U2F((unsigned int)(listRecord[1])),(double)GH_U2F((unsigned int)(listRecord[2])));
  return 0xc;
}

/* _glUniform1fARB_ListExec @ 0x8cb94 (44 bytes) */
int _glUniform1fARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glUniform1fARB_Exec)(glContext,*listRecord,(double)GH_U2F((unsigned int)(listRecord[1])));
  return 8;
}

/* _glUniform4fvARB_ListExec @ 0x8cbc0 (68 bytes) */
int _glUniform4fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform4fvARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 0x10 + 8;
}

/* _glUniform3fvARB_ListExec @ 0x8cc04 (68 bytes) */
int _glUniform3fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform3fvARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 0xc + 8;
}

/* _glUniform2fvARB_ListExec @ 0x8cc48 (68 bytes) */
int _glUniform2fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform2fvARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 8 + 8;
}

/* _glUniform1fvARB_ListExec @ 0x8cc8c (68 bytes) */
int _glUniform1fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform1fvARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 4 + 8;
}

/* _glUniform4iARB_ListExec @ 0x8ccd0 (60 bytes) */
int _glUniform4iARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform4iARB_Exec(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3],listRecord[4]);
  return 0x14;
}

/* _glUniform3iARB_ListExec @ 0x8cd0c (56 bytes) */
int _glUniform3iARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform3iARB_Exec(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3]);
  return 0x10;
}

/* _glUniform2iARB_ListExec @ 0x8cd44 (52 bytes) */
int _glUniform2iARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform2iARB_Exec(glContext,*listRecord,listRecord[1],listRecord[2]);
  return 0xc;
}

/* _glUniform1iARB_ListExec @ 0x8cd78 (44 bytes) */
int _glUniform1iARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform1iARB_Exec(glContext,*listRecord,listRecord[1]);
  return 8;
}

/* _glUniform4ivARB_ListExec @ 0x8cda4 (68 bytes) */
int _glUniform4ivARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform4ivARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 0x10 + 8;
}

/* _glUniform3ivARB_ListExec @ 0x8cde8 (68 bytes) */
int _glUniform3ivARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform3ivARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 0xc + 8;
}

/* _glUniform2ivARB_ListExec @ 0x8ce2c (68 bytes) */
int _glUniform2ivARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform2ivARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 8 + 8;
}

/* _glUniform1ivARB_ListExec @ 0x8ce70 (68 bytes) */
int _glUniform1ivARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glUniform1ivARB_Exec(glContext,*listRecord,listRecord[1],listRecord + 2);
  return listRecord[1] * 4 + 8;
}

/* _glUniformMatrix2fvARB_Exec @ 0x8ceb4 (816 bytes) */
void _glUniformMatrix2fvARB_Exec(glContext, location, count, transpose, value)
  int glContext;
  int location;
  int count;
  int transpose;
  undefined4 *value;
{
  undefined4 *srcLastElement;
  int *rendererCallbacks;
  bool stage0Updated;
  bool stage1Updated;
  undefined4 uniformWord1;
  int currentProgram;
  undefined4 *dstCursor;
  undefined4 *rendererHandlePtr;
  int typeInfoFound;
  int rendererRecordCursor;
  int loopIndex2;
  int elementMapOffset;
  int rendererSlotOffset;
  int elementValueOffset;
  int loopIndex3;
  undefined4 uniformWord3;
  int constantRegisterFile;
  int stage0Record;
  int constantRegister;
  int uniformValueSlot;
  undefined4 uniformWord2;
  int registerIndexThenOffset;
  int loopIndex;
  int uniformSize;
  int uniformType;
  undefined2 uniformStageUse [10];
  
  uniformType = 0;
  uniformStageUse[0] = 0;
  uniformSize = 0;
  stage0Updated = false;
  stage1Updated = false;
  if (location != -1) {
    currentProgram = *(int *)(glContext + 0x5430);
    if ((((currentProgram == 0) || (*(int *)(currentProgram + 0x30) <= location)) || (count < 0)) ||
       ((typeInfoFound = _ShGetUniformTypeInfo
                           (*(undefined4 *)(currentProgram + 0x40),location,&uniformSize,&uniformType,uniformStageUse),
        typeInfoFound == 0 || (uniformType != 0x8b5a)))) {
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x502;
      }
    }
    else if (count != 0) {
      dstCursor = (undefined4 *)(*(int *)(currentProgram + 0x4c) + location * 0x10);
      if (count < uniformSize) {
        uniformSize = count;
      }
      if (transpose == 0) {
        loopIndex2 = 0;
        if (0 < uniformSize) {
          do {
            loopIndex2 = loopIndex2 + 1;
            *dstCursor = *value;
            dstCursor[1] = value[1];
            dstCursor[4] = value[2];
            srcLastElement = value + 3;
            value = value + 4;
            dstCursor[5] = *srcLastElement;
            dstCursor = dstCursor + 8;
          } while (loopIndex2 < uniformSize);
        }
      }
      else {
        loopIndex2 = 0;
        if (0 < uniformSize) {
          do {
            loopIndex2 = loopIndex2 + 1;
            *dstCursor = *value;
            dstCursor[4] = value[1];
            dstCursor[1] = value[2];
            srcLastElement = value + 3;
            value = value + 4;
            dstCursor[5] = *srcLastElement;
            dstCursor = dstCursor + 8;
          } while (loopIndex2 < uniformSize);
        }
      }
      loopIndex2 = 0;
      if (0 < uniformSize) {
        do {
          loopIndex = 0;
          elementValueOffset = location << 4;
          elementMapOffset = location << 2;
          do {
            stage0Record = *(int *)(currentProgram + 0x20);
            registerIndexThenOffset = *(int *)(elementMapOffset + *(int *)(stage0Record + 0x4e0));
            if (registerIndexThenOffset != -1) {
              registerIndexThenOffset = registerIndexThenOffset * 0x10;
              constantRegisterFile = *(int *)(stage0Record + 0x51c);
              stage0Updated = true;
              uniformValueSlot = elementValueOffset + *(int *)(currentProgram + 0x4c);
              uniformWord3 = *(undefined4 *)(uniformValueSlot + 0xc);
              constantRegister = registerIndexThenOffset + constantRegisterFile;
              uniformWord1 = *(undefined4 *)(uniformValueSlot + 4);
              uniformWord2 = *(undefined4 *)(uniformValueSlot + 8);
              *(undefined4 *)(registerIndexThenOffset + constantRegisterFile) = *(undefined4 *)(elementValueOffset + *(int *)(currentProgram + 0x4c));
              *(undefined4 *)(constantRegister + 0xc) = uniformWord3;
              *(undefined4 *)(constantRegister + 4) = uniformWord1;
              *(undefined4 *)(constantRegister + 8) = uniformWord2;
            }
            registerIndexThenOffset = *(int *)(elementMapOffset + *(int *)(*(int *)(currentProgram + 0x24) + 0x4e0));
            if (registerIndexThenOffset != -1) {
              registerIndexThenOffset = registerIndexThenOffset * 0x10;
              constantRegisterFile = *(int *)(*(int *)(currentProgram + 0x24) + 0x51c);
              stage1Updated = true;
              uniformValueSlot = elementValueOffset + *(int *)(currentProgram + 0x4c);
              uniformWord3 = *(undefined4 *)(uniformValueSlot + 0xc);
              constantRegister = registerIndexThenOffset + constantRegisterFile;
              uniformWord1 = *(undefined4 *)(uniformValueSlot + 4);
              uniformWord2 = *(undefined4 *)(uniformValueSlot + 8);
              *(undefined4 *)(registerIndexThenOffset + constantRegisterFile) = *(undefined4 *)(elementValueOffset + *(int *)(currentProgram + 0x4c));
              *(undefined4 *)(constantRegister + 0xc) = uniformWord3;
              *(undefined4 *)(constantRegister + 4) = uniformWord1;
              *(undefined4 *)(constantRegister + 8) = uniformWord2;
            }
            loopIndex = loopIndex + 1;
            elementMapOffset = elementMapOffset + 4;
            elementValueOffset = elementValueOffset + 0x10;
          } while (loopIndex < 2);
          loopIndex2 = loopIndex2 + 1;
          location = location + 2;
        } while (loopIndex2 < uniformSize);
      }
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x4000000;
      if (stage0Updated) {
        rendererRecordCursor = glContext + 0x10000;
        loopIndex3 = 0;
        if (*(char *)(glContext + 0x85a4) != '\0') {
          do {
            rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
            rendererSlotOffset = loopIndex3 * 4;
            loopIndex3 = loopIndex3 + 1;
            rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
            rendererRecordCursor = rendererRecordCursor + 0x2e0;
            (**(code **)(*rendererCallbacks + 0x194))
                      (*rendererHandlePtr,*(undefined4 *)(rendererSlotOffset + *(int *)(currentProgram + 0x20) + 0x4e4),2);
          } while (loopIndex3 < (int)(uint)*(byte *)(glContext + 0x85a4));
        }
      }
      if (stage1Updated) {
        rendererRecordCursor = glContext + 0x10000;
        loopIndex3 = 0;
        if (*(char *)(glContext + 0x85a4) != '\0') {
          do {
            rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
            rendererSlotOffset = loopIndex3 * 4;
            loopIndex3 = loopIndex3 + 1;
            rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
            rendererRecordCursor = rendererRecordCursor + 0x2e0;
            (**(code **)(*rendererCallbacks + 0x194))
                      (*rendererHandlePtr,*(undefined4 *)(rendererSlotOffset + *(int *)(currentProgram + 0x24) + 0x4e4),2);
          } while (loopIndex3 < (int)(uint)*(byte *)(glContext + 0x85a4));
        }
      }
    }
  }
  return;
}

/* _glUniformMatrix3fvARB_Exec @ 0x8d1e4 (900 bytes) */
void _glUniformMatrix3fvARB_Exec(glContext, location, count, transpose, value)
  int glContext;
  int location;
  int count;
  int transpose;
  undefined4 *value;
{
  undefined4 *srcLastElement;
  int *rendererCallbacks;
  bool stage0Updated;
  bool stage1Updated;
  undefined4 uniformWord1;
  int currentProgram;
  undefined4 *dstCursor;
  undefined4 *rendererHandlePtr;
  int typeInfoFound;
  int rendererRecordCursor;
  int loopIndex;
  int elementMapOffset;
  int rendererSlotOffset;
  int matrixOffset;
  int loopIndex2;
  int rowOffset;
  undefined4 uniformWord3;
  int constantRegisterFile;
  int stage0Record;
  int constantRegister;
  int uniformValueSlot;
  undefined4 uniformWord2;
  int registerIndexThenOffset;
  int remaining;
  int uniformSize;
  int uniformType;
  undefined2 uniformStageUse [10];
  
  uniformType = 0;
  uniformStageUse[0] = 0;
  uniformSize = 0;
  stage0Updated = false;
  stage1Updated = false;
  if (location != -1) {
    currentProgram = *(int *)(glContext + 0x5430);
    if ((((currentProgram == 0) || (*(int *)(currentProgram + 0x30) <= location)) || (count < 0)) ||
       ((typeInfoFound = _ShGetUniformTypeInfo
                           (*(undefined4 *)(currentProgram + 0x40),location,&uniformSize,&uniformType,uniformStageUse),
        typeInfoFound == 0 || (uniformType != 0x8b5b)))) {
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x502;
      }
    }
    else if (count != 0) {
      dstCursor = (undefined4 *)(*(int *)(currentProgram + 0x4c) + location * 0x10);
      if (count < uniformSize) {
        uniformSize = count;
      }
      if (transpose == 0) {
        loopIndex = 0;
        if (0 < uniformSize) {
          do {
            loopIndex = loopIndex + 1;
            *dstCursor = *value;
            dstCursor[1] = value[1];
            dstCursor[2] = value[2];
            dstCursor[4] = value[3];
            dstCursor[5] = value[4];
            dstCursor[6] = value[5];
            dstCursor[8] = value[6];
            dstCursor[9] = value[7];
            srcLastElement = value + 8;
            value = value + 9;
            dstCursor[10] = *srcLastElement;
            dstCursor = dstCursor + 0xc;
          } while (loopIndex < uniformSize);
        }
      }
      else {
        loopIndex = 0;
        if (0 < uniformSize) {
          do {
            loopIndex = loopIndex + 1;
            *dstCursor = *value;
            dstCursor[4] = value[1];
            dstCursor[8] = value[2];
            dstCursor[1] = value[3];
            dstCursor[5] = value[4];
            dstCursor[9] = value[5];
            dstCursor[2] = value[6];
            dstCursor[6] = value[7];
            srcLastElement = value + 8;
            value = value + 9;
            dstCursor[10] = *srcLastElement;
            dstCursor = dstCursor + 0xc;
          } while (loopIndex < uniformSize);
        }
      }
      loopIndex = 0;
      if (0 < uniformSize) {
        matrixOffset = location << 4;
        do {
          remaining = 3;
          elementMapOffset = location << 2;
          rowOffset = matrixOffset;
          do {
            stage0Record = *(int *)(currentProgram + 0x20);
            registerIndexThenOffset = *(int *)(elementMapOffset + *(int *)(stage0Record + 0x4e0));
            if (registerIndexThenOffset != -1) {
              registerIndexThenOffset = registerIndexThenOffset * 0x10;
              constantRegisterFile = *(int *)(stage0Record + 0x51c);
              stage0Updated = true;
              uniformValueSlot = rowOffset + *(int *)(currentProgram + 0x4c);
              uniformWord3 = *(undefined4 *)(uniformValueSlot + 0xc);
              constantRegister = registerIndexThenOffset + constantRegisterFile;
              uniformWord1 = *(undefined4 *)(uniformValueSlot + 4);
              uniformWord2 = *(undefined4 *)(uniformValueSlot + 8);
              *(undefined4 *)(registerIndexThenOffset + constantRegisterFile) = *(undefined4 *)(rowOffset + *(int *)(currentProgram + 0x4c));
              *(undefined4 *)(constantRegister + 0xc) = uniformWord3;
              *(undefined4 *)(constantRegister + 4) = uniformWord1;
              *(undefined4 *)(constantRegister + 8) = uniformWord2;
            }
            registerIndexThenOffset = *(int *)(elementMapOffset + *(int *)(*(int *)(currentProgram + 0x24) + 0x4e0));
            if (registerIndexThenOffset != -1) {
              registerIndexThenOffset = registerIndexThenOffset * 0x10;
              constantRegisterFile = *(int *)(*(int *)(currentProgram + 0x24) + 0x51c);
              stage1Updated = true;
              uniformValueSlot = rowOffset + *(int *)(currentProgram + 0x4c);
              uniformWord3 = *(undefined4 *)(uniformValueSlot + 0xc);
              constantRegister = registerIndexThenOffset + constantRegisterFile;
              uniformWord1 = *(undefined4 *)(uniformValueSlot + 4);
              uniformWord2 = *(undefined4 *)(uniformValueSlot + 8);
              *(undefined4 *)(registerIndexThenOffset + constantRegisterFile) = *(undefined4 *)(rowOffset + *(int *)(currentProgram + 0x4c));
              *(undefined4 *)(constantRegister + 0xc) = uniformWord3;
              *(undefined4 *)(constantRegister + 4) = uniformWord1;
              *(undefined4 *)(constantRegister + 8) = uniformWord2;
            }
            elementMapOffset = elementMapOffset + 4;
            rowOffset = rowOffset + 0x10;
            remaining = remaining + -1;
          } while (remaining != 0);
          loopIndex = loopIndex + 1;
          location = location + 3;
          matrixOffset = matrixOffset + 0x30;
        } while (loopIndex < uniformSize);
      }
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x4000000;
      if (stage0Updated) {
        rendererRecordCursor = glContext + 0x10000;
        loopIndex2 = 0;
        if (*(char *)(glContext + 0x85a4) != '\0') {
          do {
            rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
            rendererSlotOffset = loopIndex2 * 4;
            loopIndex2 = loopIndex2 + 1;
            rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
            rendererRecordCursor = rendererRecordCursor + 0x2e0;
            (**(code **)(*rendererCallbacks + 0x194))
                      (*rendererHandlePtr,*(undefined4 *)(rendererSlotOffset + *(int *)(currentProgram + 0x20) + 0x4e4),2);
          } while (loopIndex2 < (int)(uint)*(byte *)(glContext + 0x85a4));
        }
      }
      if (stage1Updated) {
        rendererRecordCursor = glContext + 0x10000;
        loopIndex2 = 0;
        if (*(char *)(glContext + 0x85a4) != '\0') {
          do {
            rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
            rendererSlotOffset = loopIndex2 * 4;
            loopIndex2 = loopIndex2 + 1;
            rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
            rendererRecordCursor = rendererRecordCursor + 0x2e0;
            (**(code **)(*rendererCallbacks + 0x194))
                      (*rendererHandlePtr,*(undefined4 *)(rendererSlotOffset + *(int *)(currentProgram + 0x24) + 0x4e4),2);
          } while (loopIndex2 < (int)(uint)*(byte *)(glContext + 0x85a4));
        }
      }
    }
  }
  return;
}

/* _glUniformMatrix4fvARB_Exec @ 0x8d568 (1004 bytes) */
void _glUniformMatrix4fvARB_Exec(glContext, location, count, transpose, value)
  int glContext;
  int location;
  int count;
  int transpose;
  undefined4 *value;
{
  undefined4 *srcLastElement;
  int *rendererCallbacks;
  bool stage0Updated;
  bool stage1Updated;
  undefined4 uniformWord1;
  int currentProgram;
  undefined4 *dstCursor;
  undefined4 *rendererHandlePtr;
  int typeInfoFound;
  int rendererRecordCursor;
  int loopIndex;
  int elementMapOffset;
  int rendererSlotOffset;
  int elementValueOffset;
  int loopIndex2;
  undefined4 uniformWord3;
  int constantRegisterFile;
  int stage0Record;
  int constantRegister;
  int uniformValueSlot;
  undefined4 uniformWord2;
  int registerIndexThenOffset;
  int remaining;
  int uniformSize;
  int uniformType;
  undefined2 uniformStageUse [10];
  
  uniformType = 0;
  uniformStageUse[0] = 0;
  uniformSize = 0;
  stage0Updated = false;
  stage1Updated = false;
  if (location != -1) {
    currentProgram = *(int *)(glContext + 0x5430);
    if ((((currentProgram == 0) || (*(int *)(currentProgram + 0x30) <= location)) || (count < 0)) ||
       ((typeInfoFound = _ShGetUniformTypeInfo
                           (*(undefined4 *)(currentProgram + 0x40),location,&uniformSize,&uniformType,uniformStageUse),
        typeInfoFound == 0 || (uniformType != 0x8b5c)))) {
      if (*(int *)(glContext + 0x7574) == 0) {
        *(undefined4 *)(glContext + 0x7574) = 0x502;
      }
    }
    else if (count != 0) {
      dstCursor = (undefined4 *)(*(int *)(currentProgram + 0x4c) + location * 0x10);
      if (count < uniformSize) {
        uniformSize = count;
      }
      if (transpose == 0) {
        loopIndex = 0;
        if (0 < uniformSize) {
          do {
            loopIndex = loopIndex + 1;
            *dstCursor = *value;
            dstCursor[1] = value[1];
            dstCursor[2] = value[2];
            dstCursor[3] = value[3];
            dstCursor[4] = value[4];
            dstCursor[5] = value[5];
            dstCursor[6] = value[6];
            dstCursor[7] = value[7];
            dstCursor[8] = value[8];
            dstCursor[9] = value[9];
            dstCursor[10] = value[10];
            dstCursor[0xb] = value[0xb];
            dstCursor[0xc] = value[0xc];
            dstCursor[0xd] = value[0xd];
            dstCursor[0xe] = value[0xe];
            srcLastElement = value + 0xf;
            value = value + 0x10;
            dstCursor[0xf] = *srcLastElement;
            dstCursor = dstCursor + 0x10;
          } while (loopIndex < uniformSize);
        }
      }
      else {
        loopIndex = 0;
        if (0 < uniformSize) {
          do {
            loopIndex = loopIndex + 1;
            *dstCursor = *value;
            dstCursor[4] = value[1];
            dstCursor[8] = value[2];
            dstCursor[0xc] = value[3];
            dstCursor[1] = value[4];
            dstCursor[5] = value[5];
            dstCursor[9] = value[6];
            dstCursor[0xd] = value[7];
            dstCursor[2] = value[8];
            dstCursor[6] = value[9];
            dstCursor[10] = value[10];
            dstCursor[0xe] = value[0xb];
            dstCursor[3] = value[0xc];
            dstCursor[7] = value[0xd];
            dstCursor[0xb] = value[0xe];
            srcLastElement = value + 0xf;
            value = value + 0x10;
            dstCursor[0xf] = *srcLastElement;
            dstCursor = dstCursor + 0x10;
          } while (loopIndex < uniformSize);
        }
      }
      loopIndex = 0;
      if (0 < uniformSize) {
        do {
          elementValueOffset = location << 4;
          remaining = 4;
          elementMapOffset = location << 2;
          do {
            stage0Record = *(int *)(currentProgram + 0x20);
            registerIndexThenOffset = *(int *)(elementMapOffset + *(int *)(stage0Record + 0x4e0));
            if (registerIndexThenOffset != -1) {
              registerIndexThenOffset = registerIndexThenOffset * 0x10;
              constantRegisterFile = *(int *)(stage0Record + 0x51c);
              stage0Updated = true;
              uniformValueSlot = elementValueOffset + *(int *)(currentProgram + 0x4c);
              uniformWord3 = *(undefined4 *)(uniformValueSlot + 0xc);
              constantRegister = registerIndexThenOffset + constantRegisterFile;
              uniformWord1 = *(undefined4 *)(uniformValueSlot + 4);
              uniformWord2 = *(undefined4 *)(uniformValueSlot + 8);
              *(undefined4 *)(registerIndexThenOffset + constantRegisterFile) = *(undefined4 *)(elementValueOffset + *(int *)(currentProgram + 0x4c));
              *(undefined4 *)(constantRegister + 0xc) = uniformWord3;
              *(undefined4 *)(constantRegister + 4) = uniformWord1;
              *(undefined4 *)(constantRegister + 8) = uniformWord2;
            }
            registerIndexThenOffset = *(int *)(elementMapOffset + *(int *)(*(int *)(currentProgram + 0x24) + 0x4e0));
            if (registerIndexThenOffset != -1) {
              registerIndexThenOffset = registerIndexThenOffset * 0x10;
              constantRegisterFile = *(int *)(*(int *)(currentProgram + 0x24) + 0x51c);
              stage1Updated = true;
              uniformValueSlot = elementValueOffset + *(int *)(currentProgram + 0x4c);
              uniformWord3 = *(undefined4 *)(uniformValueSlot + 0xc);
              constantRegister = registerIndexThenOffset + constantRegisterFile;
              uniformWord1 = *(undefined4 *)(uniformValueSlot + 4);
              uniformWord2 = *(undefined4 *)(uniformValueSlot + 8);
              *(undefined4 *)(registerIndexThenOffset + constantRegisterFile) = *(undefined4 *)(elementValueOffset + *(int *)(currentProgram + 0x4c));
              *(undefined4 *)(constantRegister + 0xc) = uniformWord3;
              *(undefined4 *)(constantRegister + 4) = uniformWord1;
              *(undefined4 *)(constantRegister + 8) = uniformWord2;
            }
            elementMapOffset = elementMapOffset + 4;
            elementValueOffset = elementValueOffset + 0x10;
            remaining = remaining + -1;
          } while (remaining != 0);
          loopIndex = loopIndex + 1;
          location = location + 4;
        } while (loopIndex < uniformSize);
      }
      *(uint *)(glContext + 0x31c) = *(uint *)(glContext + 0x31c) | 0x4000000;
      if (stage0Updated) {
        rendererRecordCursor = glContext + 0x10000;
        loopIndex2 = 0;
        if (*(char *)(glContext + 0x85a4) != '\0') {
          do {
            rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
            rendererSlotOffset = loopIndex2 * 4;
            loopIndex2 = loopIndex2 + 1;
            rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
            rendererRecordCursor = rendererRecordCursor + 0x2e0;
            (**(code **)(*rendererCallbacks + 0x194))
                      (*rendererHandlePtr,*(undefined4 *)(rendererSlotOffset + *(int *)(currentProgram + 0x20) + 0x4e4),2);
          } while (loopIndex2 < (int)(uint)*(byte *)(glContext + 0x85a4));
        }
      }
      if (stage1Updated) {
        rendererRecordCursor = glContext + 0x10000;
        loopIndex2 = 0;
        if (*(char *)(glContext + 0x85a4) != '\0') {
          do {
            rendererCallbacks = (int *)(rendererRecordCursor + -0x777c);
            rendererSlotOffset = loopIndex2 * 4;
            loopIndex2 = loopIndex2 + 1;
            rendererHandlePtr = (undefined4 *)(rendererRecordCursor + -0x7a54);
            rendererRecordCursor = rendererRecordCursor + 0x2e0;
            (**(code **)(*rendererCallbacks + 0x194))
                      (*rendererHandlePtr,*(undefined4 *)(rendererSlotOffset + *(int *)(currentProgram + 0x24) + 0x4e4),2);
          } while (loopIndex2 < (int)(uint)*(byte *)(glContext + 0x85a4));
        }
      }
    }
  }
  return;
}

/* _glUniformMatrix2fvARB_Comp @ 0x8d954 (228 bytes) */
int _glUniformMatrix2fvARB_Comp(glContext, location, count, transpose, value)
  undefined4 glContext;
  undefined4 location;
  int count;
  int transpose;
  undefined4 *value;
{
  int loopIndex;
  undefined4 *listRecordThenDestination;
  
  listRecordThenDestination = (undefined4 *)
           _gleAddListItem(glContext,PTR__glUniformMatrix2fvARB_ListExec_001102c0,count * 0x10 + 8);
  if (listRecordThenDestination != (undefined4 *)0x0) {
    listRecordThenDestination[1] = count;
    *listRecordThenDestination = location;
    listRecordThenDestination = listRecordThenDestination + 2;
    loopIndex = 0;
    if (transpose == 0) {
      while( true ) {
        *listRecordThenDestination = *value;
        listRecordThenDestination[1] = value[1];
        listRecordThenDestination[2] = value[2];
        listRecordThenDestination[3] = value[3];
        if (loopIndex == count + -1) break;
        listRecordThenDestination = listRecordThenDestination + 4;
        value = value + 4;
        loopIndex = loopIndex + 1;
      }
    }
    else {
      while( true ) {
        *listRecordThenDestination = *value;
        listRecordThenDestination[2] = value[1];
        listRecordThenDestination[1] = value[2];
        listRecordThenDestination[3] = value[3];
        if (loopIndex == count + -1) break;
        listRecordThenDestination = listRecordThenDestination + 4;
        value = value + 4;
        loopIndex = loopIndex + 1;
      }
    }
  }
  return listRecordThenDestination;
}

/* _glUniformMatrix3fvARB_Comp @ 0x8da38 (308 bytes) */
int _glUniformMatrix3fvARB_Comp(glContext, location, count, transpose, value)
  undefined4 glContext;
  undefined4 location;
  int count;
  int transpose;
  undefined4 *value;
{
  int loopIndex;
  undefined4 *listRecordThenWriteCursor;
  
  listRecordThenWriteCursor = (undefined4 *)
           _gleAddListItem(glContext,PTR__glUniformMatrix3fvARB_ListExec_001102bc,count * 0x24 + 8);
  if (listRecordThenWriteCursor != (undefined4 *)0x0) {
    listRecordThenWriteCursor[1] = count;
    *listRecordThenWriteCursor = location;
    listRecordThenWriteCursor = listRecordThenWriteCursor + 2;
    loopIndex = 0;
    if (transpose == 0) {
      while( true ) {
        *listRecordThenWriteCursor = *value;
        listRecordThenWriteCursor[1] = value[1];
        listRecordThenWriteCursor[2] = value[2];
        listRecordThenWriteCursor[3] = value[3];
        listRecordThenWriteCursor[4] = value[4];
        listRecordThenWriteCursor[5] = value[5];
        listRecordThenWriteCursor[6] = value[6];
        listRecordThenWriteCursor[7] = value[7];
        listRecordThenWriteCursor[8] = value[8];
        if (loopIndex == count + -1) break;
        listRecordThenWriteCursor = listRecordThenWriteCursor + 9;
        value = value + 9;
        loopIndex = loopIndex + 1;
      }
    }
    else {
      while( true ) {
        *listRecordThenWriteCursor = *value;
        listRecordThenWriteCursor[3] = value[1];
        listRecordThenWriteCursor[6] = value[2];
        listRecordThenWriteCursor[1] = value[3];
        listRecordThenWriteCursor[4] = value[4];
        listRecordThenWriteCursor[7] = value[5];
        listRecordThenWriteCursor[2] = value[6];
        listRecordThenWriteCursor[5] = value[7];
        listRecordThenWriteCursor[8] = value[8];
        if (loopIndex == count + -1) break;
        listRecordThenWriteCursor = listRecordThenWriteCursor + 9;
        value = value + 9;
        loopIndex = loopIndex + 1;
      }
    }
  }
  return listRecordThenWriteCursor;
}

/* _glUniformMatrix4fvARB_Comp @ 0x8db6c (420 bytes) */
int _glUniformMatrix4fvARB_Comp(glContext, location, count, transpose, value)
  undefined4 glContext;
  undefined4 location;
  int count;
  int transpose;
  undefined4 *value;
{
  int loopIndex;
  undefined4 *listRecordThenWriteCursor;
  
  /* issue #349 (rebuilt defect in the #310 stride fix, D21): the record is count * 0x40 + 8 bytes. The stock sized it count * 0x30 + 8 (and wrote the matrices
     0x30 apart, the #310 overlap bug); that product reaches 2^32 only at count 0x5555556, so for count 0x4000000 / 0x8000000 the stock asks _gleAddListItem for
     ~3 GB, the realloc fails and it returns without writing. count * 0x40 + 8 reaches 2^32 already at count 0x4000000 (0x40 * 0x4000000 = 2^32): it wrapped to 8, the allocation succeeded
     with a tiny record and the copy loop wrote count * 64 bytes (heap overrun, SIGBUS). A size that does not fit in 32 bits can never be allocated: take the stock's
     failed-allocation path: ask _gleAddListItem for the stock's 0xc0000008 bytes (the realloc fails, which sets GL_OUT_OF_MEMORY and returns 0 exactly as in the
     stock; a 32-bit process can never get 3 GB), then return without writing. If it ever did succeed the record is left as an empty one (count 0). Sizes that fit
     are unchanged (the allocation itself may still fail, as in the stock). */
  if ((uint)count > 0x3ffffff) {
    listRecordThenWriteCursor = (undefined4 *)
             _gleAddListItem(glContext,PTR__glUniformMatrix4fvARB_ListExec_001102b8,0xc0000008);
    if (listRecordThenWriteCursor != (undefined4 *)0x0) {
      listRecordThenWriteCursor[1] = 0;
      *listRecordThenWriteCursor = location;
    }
    return 0;
  }
  listRecordThenWriteCursor = (undefined4 *)
           _gleAddListItem(glContext,PTR__glUniformMatrix4fvARB_ListExec_001102b8,count * 0x40 + 8);
  if (listRecordThenWriteCursor != (undefined4 *)0x0) {
    listRecordThenWriteCursor[1] = count;
    *listRecordThenWriteCursor = location;
    listRecordThenWriteCursor = listRecordThenWriteCursor + 2;
    loopIndex = 0;
    if (transpose == 0) {
      while( true ) {
        *listRecordThenWriteCursor = *value;
        listRecordThenWriteCursor[1] = value[1];
        listRecordThenWriteCursor[2] = value[2];
        listRecordThenWriteCursor[3] = value[3];
        listRecordThenWriteCursor[4] = value[4];
        listRecordThenWriteCursor[5] = value[5];
        listRecordThenWriteCursor[6] = value[6];
        listRecordThenWriteCursor[7] = value[7];
        listRecordThenWriteCursor[8] = value[8];
        listRecordThenWriteCursor[9] = value[9];
        listRecordThenWriteCursor[10] = value[10];
        listRecordThenWriteCursor[0xb] = value[0xb];
        listRecordThenWriteCursor[0xc] = value[0xc];
        listRecordThenWriteCursor[0xd] = value[0xd];
        listRecordThenWriteCursor[0xe] = value[0xe];
        listRecordThenWriteCursor[0xf] = value[0xf];
        if (loopIndex == count + -1) break;
        listRecordThenWriteCursor = listRecordThenWriteCursor + 0x10;
        value = value + 0x10;
        loopIndex = loopIndex + 1;
      }
    }
    else {
      while( true ) {
        *listRecordThenWriteCursor = *value;
        listRecordThenWriteCursor[4] = value[1];
        listRecordThenWriteCursor[8] = value[2];
        listRecordThenWriteCursor[0xc] = value[3];
        listRecordThenWriteCursor[1] = value[4];
        listRecordThenWriteCursor[5] = value[5];
        listRecordThenWriteCursor[9] = value[6];
        listRecordThenWriteCursor[0xd] = value[7];
        listRecordThenWriteCursor[2] = value[8];
        listRecordThenWriteCursor[6] = value[9];
        listRecordThenWriteCursor[10] = value[10];
        listRecordThenWriteCursor[0xe] = value[0xb];
        listRecordThenWriteCursor[3] = value[0xc];
        listRecordThenWriteCursor[7] = value[0xd];
        listRecordThenWriteCursor[0xb] = value[0xe];
        listRecordThenWriteCursor[0xf] = value[0xf];
        if (loopIndex == count + -1) break;
        listRecordThenWriteCursor = listRecordThenWriteCursor + 0x10;
        value = value + 0x10;
        loopIndex = loopIndex + 1;
      }
    }
  }
  return listRecordThenWriteCursor;
}

/* _glUniformMatrix2fvARB_CompExec @ 0x8dd10 (80 bytes) */
void _glUniformMatrix2fvARB_CompExec(glContext, location, count, transpose, value)
  undefined4 glContext;
  undefined4 location;
  undefined4 count;
  undefined4 transpose;
  undefined4 value;
{
  ((int (*)())_glUniformMatrix2fvARB_Comp)(glContext,location,count,transpose,value);
  ((void (*)())_glUniformMatrix2fvARB_Exec)(glContext,location,count,transpose,value);
  return;
}

/* _glUniformMatrix3fvARB_CompExec @ 0x8dd60 (80 bytes) */
void _glUniformMatrix3fvARB_CompExec(glContext, location, count, transpose, value)
  undefined4 glContext;
  undefined4 location;
  undefined4 count;
  undefined4 transpose;
  undefined4 value;
{
  ((int (*)())_glUniformMatrix3fvARB_Comp)(glContext,location,count,transpose,value);
  ((void (*)())_glUniformMatrix3fvARB_Exec)(glContext,location,count,transpose,value);
  return;
}

/* _glUniformMatrix4fvARB_CompExec @ 0x8ddb0 (80 bytes) */
void _glUniformMatrix4fvARB_CompExec(glContext, location, count, transpose, value)
  undefined4 glContext;
  undefined4 location;
  undefined4 count;
  undefined4 transpose;
  undefined4 value;
{
  ((int (*)())_glUniformMatrix4fvARB_Comp)(glContext,location,count,transpose,value);
  ((void (*)())_glUniformMatrix4fvARB_Exec)(glContext,location,count,transpose,value);
  return;
}

/* _glUniformMatrix2fvARB_ListExec @ 0x8de00 (72 bytes) */
int _glUniformMatrix2fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glUniformMatrix2fvARB_Exec)(glContext,*listRecord,listRecord[1],0,listRecord + 2);
  return listRecord[1] * 0x10 + 8;
}

/* _glUniformMatrix3fvARB_ListExec @ 0x8de48 (72 bytes) */
int _glUniformMatrix3fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glUniformMatrix3fvARB_Exec)(glContext,*listRecord,listRecord[1],0,listRecord + 2);
  return listRecord[1] * 0x24 + 8;
}

/* _glUniformMatrix4fvARB_ListExec @ 0x8de90 (72 bytes) */
int _glUniformMatrix4fvARB_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glUniformMatrix4fvARB_Exec)(glContext,*listRecord,listRecord[1],0,listRecord + 2);
  return listRecord[1] * 0x40 + 8;
}

/* _gleGetObjectParameter @ 0x8ded8 (508 bytes) */
int _gleGetObjectParameter(unusedArg1, shaderObject, pname, result)
  undefined4 unusedArg1;
  int shaderObject;
  undefined4 pname;
  uint *result;
{
  uint value;
  uint objectTypeThenZero;
  int logLength;
  
  switch(pname) {
  case 0x8b4e:
    objectTypeThenZero = *(uint *)(shaderObject + 0x10);
    if ((objectTypeThenZero != 0x8b40) && (objectTypeThenZero != 0x8b48)) {
      return 0x502;
    }
    goto storeResultAndReturnSuccess;
  case 0x8b4f:
    if (*(int *)(shaderObject + 0x10) != 0x8b48) {
      return 0x502;
    }
    value = *(uint *)(shaderObject + 0x20);
    break;
  default:
    return 0x500;
  case 0x8b80:
    if ((*(int *)(shaderObject + 0x10) != 0x8b40) && (*(int *)(shaderObject + 0x10) != 0x8b48)) {
      return 0x502;
    }
    value = (uint)*(byte *)(shaderObject + 0x14);
    break;
  case 0x8b81:
    if (*(int *)(shaderObject + 0x10) != 0x8b48) {
      return 0x502;
    }
    value = (uint)*(byte *)(shaderObject + 0x25);
    break;
  case 0x8b82:
    if (*(int *)(shaderObject + 0x10) != 0x8b40) {
      return 0x502;
    }
    value = (uint)*(byte *)(shaderObject + 0x3c);
    break;
  case 0x8b83:
    if (*(int *)(shaderObject + 0x10) != 0x8b40) {
      return 0x502;
    }
    value = (uint)*(byte *)(shaderObject + 0x3d);
    break;
  case 0x8b84:
    if ((*(int *)(shaderObject + 0x10) != 0x8b40) && (*(int *)(shaderObject + 0x10) != 0x8b48)) {
      return 0x502;
    }
    logLength = *(int *)(shaderObject + 0x1c);
    goto computeInfoLogSize;
  case 0x8b85:
    if (*(int *)(shaderObject + 0x10) != 0x8b40) {
      return 0x502;
    }
    value = *(uint *)(shaderObject + 0x48);
    break;
  case 0x8b86:
    if (*(int *)(shaderObject + 0x10) != 0x8b40) {
      return 0x502;
    }
    value = *(uint *)(shaderObject + 0x28);
    break;
  case 0x8b87:
    if (*(int *)(shaderObject + 0x10) != 0x8b40) {
      return 0x502;
    }
    value = *(uint *)(shaderObject + 0x2c);
    break;
  case 0x8b88:
    if (*(int *)(shaderObject + 0x10) != 0x8b48) {
      return 0x502;
    }
    logLength = *(int *)(shaderObject + 0x28);
computeInfoLogSize:
    value = logLength + 1;
    objectTypeThenZero = 0;
    if (logLength == 0) {
storeResultAndReturnSuccess:
      *result = objectTypeThenZero;
      return 0;
    }
    break;
  case 0x8b89:
    if (*(int *)(shaderObject + 0x10) != 0x8b40) {
      return 0x502;
    }
    value = *(uint *)(shaderObject + 0x34);
    break;
  case 0x8b8a:
    if (*(int *)(shaderObject + 0x10) != 0x8b40) {
      return 0x502;
    }
    value = *(uint *)(shaderObject + 0x38);
  }
  *result = value;
  return 0;
}

/* _glGetObjectParameterfvARB_Exec @ 0x8e1c8 (300 bytes) */
void _glGetObjectParameterfvARB_Exec(glContext, obj, pname, params)
  int glContext;
  undefined4 obj;
  undefined4 pname;
  float *params;
{
  int sharedStateThenObjectThenParamError;
  uint paramValues [5];
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenObjectThenParamError = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenObjectThenParamError + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenObjectThenParamError + 0x8028);
      sharedStateThenObjectThenParamError = *(int *)(glContext + 0x5148);
    }
    sharedStateThenObjectThenParamError = _gleLookupHashObject(sharedStateThenObjectThenParamError + 0x6018,obj);
    if (sharedStateThenObjectThenParamError != 0) {
      sharedStateThenObjectThenParamError = ((int (*)())_gleGetObjectParameter)(glContext,sharedStateThenObjectThenParamError,pname,paramValues);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (sharedStateThenObjectThenParamError != 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        *(int *)(glContext + 0x7574) = sharedStateThenObjectThenParamError;
        return;
      }
      *params = (float)((double)CONCAT44(0x43300000,paramValues[0] ^ 0x80000000) - DOUBLE_00108d58);
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
  }
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return;
}

/* _glGetObjectParameterivARB_Exec @ 0x8e2f4 (256 bytes) */
void _glGetObjectParameterivARB_Exec(glContext, obj, pname, params)
  int glContext;
  undefined4 obj;
  undefined4 pname;
  undefined4 *params;
{
  int sharedStateThenObjectThenError;
  undefined4 paramValues [7];
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenObjectThenError = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenObjectThenError + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenObjectThenError + 0x8028);
      sharedStateThenObjectThenError = *(int *)(glContext + 0x5148);
    }
    sharedStateThenObjectThenError = _gleLookupHashObject(sharedStateThenObjectThenError + 0x6018,obj);
    if (sharedStateThenObjectThenError != 0) {
      sharedStateThenObjectThenError = ((int (*)())_gleGetObjectParameter)(glContext,sharedStateThenObjectThenError,pname,paramValues);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (sharedStateThenObjectThenError != 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        *(int *)(glContext + 0x7574) = sharedStateThenObjectThenError;
        return;
      }
      *params = paramValues[0];
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
  }
  if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return;
}

/* _glGetShaderiv_Exec @ 0x8e3f4 (348 bytes) */
void _glGetShaderiv_Exec(glContext, shader, pname, params)
  int glContext;
  undefined4 shader;
  int pname;
  undefined4 *params;
{
  undefined4 glErrorCode;
  int sharedStateThenShaderObjectThenError;
  undefined4 paramValues [7];
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenShaderObjectThenError = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenShaderObjectThenError + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenShaderObjectThenError + 0x8028);
      sharedStateThenShaderObjectThenError = *(int *)(glContext + 0x5148);
    }
    sharedStateThenShaderObjectThenError = _gleLookupHashObject(sharedStateThenShaderObjectThenError + 0x6018,shader);
    if (sharedStateThenShaderObjectThenError == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(sharedStateThenShaderObjectThenError + 0x10) == 0x8b48) {
      if (pname == 0x8b4e) {
        pname = 0x8b4f;
      }
      sharedStateThenShaderObjectThenError = ((int (*)())_gleGetObjectParameter)(glContext,sharedStateThenShaderObjectThenError,pname,paramValues);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (sharedStateThenShaderObjectThenError != 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        *(int *)(glContext + 0x7574) = sharedStateThenShaderObjectThenError;
        return;
      }
      *params = paramValues[0];
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glGetProgramiv_Exec @ 0x8e550 (324 bytes) */
void _glGetProgramiv_Exec(glContext, program, pname, params)
  int glContext;
  undefined4 program;
  undefined4 pname;
  undefined4 *params;
{
  undefined4 glErrorCode;
  int sharedStateThenProgramObjThenParamError;
  undefined4 paramValues [7];
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObjThenParamError = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObjThenParamError + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObjThenParamError + 0x8028);
      sharedStateThenProgramObjThenParamError = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObjThenParamError = _gleLookupHashObject(sharedStateThenProgramObjThenParamError + 0x6018,program);
    if (sharedStateThenProgramObjThenParamError == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(sharedStateThenProgramObjThenParamError + 0x10) == 0x8b40) {
      sharedStateThenProgramObjThenParamError = ((int (*)())_gleGetObjectParameter)(glContext,sharedStateThenProgramObjThenParamError,pname,paramValues);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (sharedStateThenProgramObjThenParamError != 0) {
        if (*(int *)(glContext + 0x7574) != 0) {
          return;
        }
        *(int *)(glContext + 0x7574) = sharedStateThenProgramObjThenParamError;
        return;
      }
      *params = paramValues[0];
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glGetInfoLogARB_Exec @ 0x8e694 (356 bytes) */
void _glGetInfoLogARB_Exec(glContext, obj, maxLength, length, infoLog)
  int glContext;
  undefined4 obj;
  int maxLength;
  size_t *length;
  char *infoLog;
{
  undefined4 glErrorCode;
  int sharedStateThenHandleObject;
  uint copyLength;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenHandleObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenHandleObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenHandleObject + 0x8028);
      sharedStateThenHandleObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenHandleObject = _gleLookupHashObject(sharedStateThenHandleObject + 0x6018,obj);
    if (sharedStateThenHandleObject == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if ((*(int *)(sharedStateThenHandleObject + 0x10) == 0x8b40) || (*(int *)(sharedStateThenHandleObject + 0x10) == 0x8b48)) {
      copyLength = *(uint *)(sharedStateThenHandleObject + 0x1c);
      if (maxLength - 1U < *(uint *)(sharedStateThenHandleObject + 0x1c)) {
        copyLength = maxLength - 1U;
      }
      _strncpy(infoLog,*(char **)(sharedStateThenHandleObject + 0x18),copyLength);
      infoLog[copyLength] = '\0';
      if (length != (size_t *)0x0) {
        *length = copyLength;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glGetShaderInfoLog_Exec @ 0x8e7f8 (340 bytes) */
void _glGetShaderInfoLog_Exec(glContext, shader, bufSize, length, infoLog)
  int glContext;
  undefined4 shader;
  int bufSize;
  size_t *length;
  char *infoLog;
{
  undefined4 glErrorCode;
  int sharedStateThenShaderObject;
  uint copyLength;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenShaderObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenShaderObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenShaderObject + 0x8028);
      sharedStateThenShaderObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenShaderObject = _gleLookupHashObject(sharedStateThenShaderObject + 0x6018,shader);
    if (sharedStateThenShaderObject == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(sharedStateThenShaderObject + 0x10) == 0x8b48) {
      copyLength = *(uint *)(sharedStateThenShaderObject + 0x1c);
      if (bufSize - 1U < *(uint *)(sharedStateThenShaderObject + 0x1c)) {
        copyLength = bufSize - 1U;
      }
      _strncpy(infoLog,*(char **)(sharedStateThenShaderObject + 0x18),copyLength);
      infoLog[copyLength] = '\0';
      if (length != (size_t *)0x0) {
        *length = copyLength;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glGetProgramInfoLog_Exec @ 0x8e94c (340 bytes) */
void _glGetProgramInfoLog_Exec(glContext, program, bufSize, length, infoLog)
  int glContext;
  undefined4 program;
  int bufSize;
  size_t *length;
  char *infoLog;
{
  undefined4 glErrorCode;
  int sharedStateThenProgramObject;
  uint copyLength;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObject + 0x8028);
      sharedStateThenProgramObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObject = _gleLookupHashObject(sharedStateThenProgramObject + 0x6018,program);
    if (sharedStateThenProgramObject == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(sharedStateThenProgramObject + 0x10) == 0x8b40) {
      copyLength = *(uint *)(sharedStateThenProgramObject + 0x1c);
      if (bufSize - 1U < *(uint *)(sharedStateThenProgramObject + 0x1c)) {
        copyLength = bufSize - 1U;
      }
      _strncpy(infoLog,*(char **)(sharedStateThenProgramObject + 0x18),copyLength);
      infoLog[copyLength] = '\0';
      if (length != (size_t *)0x0) {
        *length = copyLength;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glIsShader_Exec @ 0x8eaa0 (216 bytes) */
int _glIsShader_Exec(glContext, shader)
  int glContext;
  undefined4 shader;
{
  bool isShaderObject;
  int sharedStateThenShaderObject;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenShaderObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenShaderObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenShaderObject + 0x8028);
      sharedStateThenShaderObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenShaderObject = _gleLookupHashObject(sharedStateThenShaderObject + 0x6018,shader);
    if (sharedStateThenShaderObject != 0) {
      isShaderObject = *(int *)(sharedStateThenShaderObject + 0x10) == 0x8b48;
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return isShaderObject;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return isShaderObject;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return false;
}

/* _glIsProgram_Exec @ 0x8eb78 (216 bytes) */
int _glIsProgram_Exec(glContext, program)
  int glContext;
  undefined4 program;
{
  bool isProgram;
  int sharedStateThenProgramObject;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObject + 0x8028);
      sharedStateThenProgramObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObject = _gleLookupHashObject(sharedStateThenProgramObject + 0x6018,program);
    if (sharedStateThenProgramObject != 0) {
      isProgram = *(int *)(sharedStateThenProgramObject + 0x10) == 0x8b40;
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return isProgram;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return isProgram;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
  }
  else if (*(int *)(glContext + 0x7574) == 0) {
    *(undefined4 *)(glContext + 0x7574) = 0x502;
  }
  return false;
}

/* _glGetAttachedObjectsARB_Exec @ 0x8ec50 (364 bytes) */
void _glGetAttachedObjectsARB_Exec(glContext, containerObj, maxCount, count, obj)
  int glContext;
  undefined4 containerObj;
  int maxCount;
  int *count;
  int obj;
{
  int byteOffset;
  undefined4 glErrorCode;
  int sharedStateThenContainerObject;
  int loopIndex;
  
  loopIndex = 0;
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenContainerObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenContainerObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenContainerObject + 0x8028);
      sharedStateThenContainerObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenContainerObject = _gleLookupHashObject(sharedStateThenContainerObject + 0x6018,containerObj);
    if (sharedStateThenContainerObject == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(sharedStateThenContainerObject + 0x10) == 0x8b40) {
      if ((0 < *(int *)(sharedStateThenContainerObject + 0x48)) && (0 < maxCount)) {
        do {
          byteOffset = loopIndex * 4;
          loopIndex = loopIndex + 1;
          *(undefined4 *)(byteOffset + obj) =
               *(undefined4 *)(*(int *)(byteOffset + *(int *)(sharedStateThenContainerObject + 0x44)) + 4);
          if (*(int *)(sharedStateThenContainerObject + 0x48) <= loopIndex) break;
        } while (loopIndex < maxCount);
      }
      if (count != (int *)0x0) {
        *count = loopIndex;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glGetUniformLocationARB_Exec @ 0x8edbc (296 bytes) */
int _glGetUniformLocationARB_Exec(glContext, programObj, name)
  int glContext;
  undefined4 programObj;
  undefined4 name;
{
  undefined4 location;
  undefined4 glErrorCode;
  int sharedStateThenProgramObj;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObj = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObj + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObj + 0x8028);
      sharedStateThenProgramObj = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObj = _gleLookupHashObject(sharedStateThenProgramObj + 0x6018,programObj);
    if (sharedStateThenProgramObj == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return 0xffffffff;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturnMinusOne;
    }
    if ((*(int *)(sharedStateThenProgramObj + 0x10) == 0x8b40) && (*(char *)(sharedStateThenProgramObj + 0x3c) == '\x01')) {
      location = _ShGetUniformLocation(*(undefined4 *)(sharedStateThenProgramObj + 0x40),name);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        return location;
      }
      return location;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return 0xffffffff;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturnMinusOne:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return 0xffffffff;
}

/* _glGetActiveUniformARB_Exec @ 0x8eee4 (348 bytes) */
void _glGetActiveUniformARB_Exec(glContext, programObj, index, maxLength, length, size, type, name)
  int glContext;
  undefined4 programObj;
  uint index;
  undefined4 maxLength;
  undefined4 length;
  undefined4 size;
  undefined4 type;
  undefined4 name;
{
  undefined4 glErrorCode;
  int sharedStateThenProgramObjectThenQueryResult;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObjectThenQueryResult = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObjectThenQueryResult + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObjectThenQueryResult + 0x8028);
      sharedStateThenProgramObjectThenQueryResult = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObjectThenQueryResult = _gleLookupHashObject(sharedStateThenProgramObjectThenQueryResult + 0x6018,programObj);
    if (sharedStateThenProgramObjectThenQueryResult == 0) {
unlockAndFinishInvalidProgram:
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(sharedStateThenProgramObjectThenQueryResult + 0x10) == 0x8b40) {
      if (*(uint *)(sharedStateThenProgramObjectThenQueryResult + 0x28) <= index) goto unlockAndFinishInvalidProgram;
      sharedStateThenProgramObjectThenQueryResult = _ShGetActiveUniform(*(undefined4 *)(sharedStateThenProgramObjectThenQueryResult + 0x40),index,maxLength,length,size,
                                  type,name);
      if (sharedStateThenProgramObjectThenQueryResult != 0) {
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
          return;
        }
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        return;
      }
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glGetUniformfvARB_Exec @ 0x8f040 (1316 bytes) */
void _glGetUniformfvARB_Exec(glContext, programObj, location, params)
  int glContext;
  undefined4 programObj;
  int location;
  float *params;
{
  float lastComponent;
  double intToDoubleBias;
  undefined4 glErrorCode;
  int sharedStateThenProgramObject;
  int locationValueOffset;
  int uniformValues;
  int typeInfoFound;
  uint *uniformValue;
  undefined1 uniformSize [4];
  uint uniformType;
  undefined2 uniformStageUse [14];
  
  uniformStageUse[0] = 0;
  if (-1 < *(short *)(glContext + 0x4a10)) {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  sharedStateThenProgramObject = *(int *)(glContext + 0x5148);
  if (*(char *)(sharedStateThenProgramObject + 0x8024) != '\0') {
    _pthread_mutex_lock(sharedStateThenProgramObject + 0x8028);
    sharedStateThenProgramObject = *(int *)(glContext + 0x5148);
  }
  sharedStateThenProgramObject = _gleLookupHashObject(sharedStateThenProgramObject + 0x6018,programObj);
  if (sharedStateThenProgramObject == 0) {
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
    goto storeGlErrorAndReturn;
  }
  if ((((*(int *)(sharedStateThenProgramObject + 0x10) != 0x8b40) || (*(char *)(sharedStateThenProgramObject + 0x3c) != '\x01')) ||
      (*(int *)(sharedStateThenProgramObject + 0x30) <= location)) ||
     ((location == -1 ||
      (typeInfoFound = _ShGetUniformTypeInfo
                         (*(undefined4 *)(sharedStateThenProgramObject + 0x40),location,uniformSize,&uniformType,uniformStageUse),
      intToDoubleBias = DOUBLE_00108d58, typeInfoFound == 0)))) {
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    goto errorInvalidOperation;
  }
  uniformValues = *(int *)(sharedStateThenProgramObject + 0x4c);
  locationValueOffset = location * 0x10;
  uniformValue = (uint *)(uniformValues + locationValueOffset);
  if (uniformType == 0x8b56) {
convertIntScalarToFloat:
    lastComponent = (float)((double)CONCAT44(0x43300000,*uniformValue ^ 0x80000000) - DOUBLE_00108d58);
  }
  else {
    if (0x8b56 < uniformType) {
      if (uniformType == 0x8b5a) {
        *params = *(float *)(uniformValues + locationValueOffset);
        params[1] = GH_U2F((unsigned int)(uniformValue[1]));
        params[2] = GH_U2F((unsigned int)(uniformValue[4]));
        lastComponent = GH_U2F((unsigned int)(uniformValue[5]));
storeFourthComponent:
        params[3] = lastComponent;
        goto unlockAfterGetUniform;
      }
      if (uniformType < 0x8b5b) {
        if (uniformType != 0x8b58) {
          if (0x8b58 < uniformType) {
convertIntVec4ToFloat:
            *params = (float)((double)CONCAT44(0x43300000,*uniformValue ^ 0x80000000) - DOUBLE_00108d58);
            params[1] = (float)((double)CONCAT44(0x43300000,uniformValue[1] ^ 0x80000000) - intToDoubleBias);
            params[2] = (float)((double)CONCAT44(0x43300000,uniformValue[2] ^ 0x80000000) - intToDoubleBias);
            params[3] = (float)((double)CONCAT44(0x43300000,uniformValue[3] ^ 0x80000000) - intToDoubleBias);
            goto unlockAfterGetUniform;
          }
          goto convertIntVec2ToFloat;
        }
convertIntVec3ToFloat:
        *params = (float)((double)CONCAT44(0x43300000,*uniformValue ^ 0x80000000) - DOUBLE_00108d58);
        params[1] = (float)((double)CONCAT44(0x43300000,uniformValue[1] ^ 0x80000000) - intToDoubleBias);
        lastComponent = (float)((double)CONCAT44(0x43300000,uniformValue[2] ^ 0x80000000) - intToDoubleBias);
        goto storeThirdComponent;
      }
      if (uniformType == 0x8b5c) {
        *params = *(float *)(uniformValues + locationValueOffset);
        params[1] = GH_U2F((unsigned int)(uniformValue[1]));
        params[2] = GH_U2F((unsigned int)(uniformValue[2]));
        params[3] = GH_U2F((unsigned int)(uniformValue[3]));
        params[4] = GH_U2F((unsigned int)(uniformValue[4]));
        params[5] = GH_U2F((unsigned int)(uniformValue[5]));
        params[6] = GH_U2F((unsigned int)(uniformValue[6]));
        params[7] = GH_U2F((unsigned int)(uniformValue[7]));
        params[8] = GH_U2F((unsigned int)(uniformValue[8]));
        params[9] = GH_U2F((unsigned int)(uniformValue[9]));
        params[10] = GH_U2F((unsigned int)(uniformValue[10]));
        params[0xb] = GH_U2F((unsigned int)(uniformValue[0xb]));
        params[0xc] = GH_U2F((unsigned int)(uniformValue[0xc]));
        params[0xd] = GH_U2F((unsigned int)(uniformValue[0xd]));
        params[0xe] = GH_U2F((unsigned int)(uniformValue[0xe]));
        params[0xf] = GH_U2F((unsigned int)(uniformValue[0xf]));
        goto unlockAfterGetUniform;
      }
      if (uniformType < 0x8b5c) {
        *params = *(float *)(uniformValues + locationValueOffset);
        params[1] = GH_U2F((unsigned int)(uniformValue[1]));
        params[2] = GH_U2F((unsigned int)(uniformValue[2]));
        params[3] = GH_U2F((unsigned int)(uniformValue[4]));
        params[4] = GH_U2F((unsigned int)(uniformValue[5]));
        params[5] = GH_U2F((unsigned int)(uniformValue[6]));
        params[6] = GH_U2F((unsigned int)(uniformValue[8]));
        params[7] = GH_U2F((unsigned int)(uniformValue[9]));
        params[8] = GH_U2F((unsigned int)(uniformValue[10]));
        goto unlockAfterGetUniform;
      }
      if (0x8b64 < uniformType) goto unlockAfterGetUniform;
      goto convertIntScalarToFloat;
    }
    if (uniformType == 0x8b51) {
      *params = *(float *)(uniformValues + locationValueOffset);
      params[1] = GH_U2F((unsigned int)(uniformValue[1]));
      lastComponent = GH_U2F((unsigned int)(uniformValue[2]));
storeThirdComponent:
      params[2] = lastComponent;
      goto unlockAfterGetUniform;
    }
    if (0x8b51 < uniformType) {
      if (uniformType == 0x8b53) {
convertIntVec2ToFloat:
        *params = (float)((double)CONCAT44(0x43300000,*uniformValue ^ 0x80000000) - DOUBLE_00108d58);
        params[1] = (float)((double)CONCAT44(0x43300000,uniformValue[1] ^ 0x80000000) - intToDoubleBias);
        goto unlockAfterGetUniform;
      }
      if (0x8b52 < uniformType) {
        if (uniformType != 0x8b54) {
          if (uniformType != 0x8b55) goto unlockAfterGetUniform;
          goto convertIntVec4ToFloat;
        }
        goto convertIntVec3ToFloat;
      }
      *params = *(float *)(uniformValues + locationValueOffset);
      params[1] = GH_U2F((unsigned int)(uniformValue[1]));
      params[2] = GH_U2F((unsigned int)(uniformValue[2]));
      lastComponent = GH_U2F((unsigned int)(uniformValue[3]));
      goto storeFourthComponent;
    }
    if (uniformType != 0x1406) {
      if (0x1406 < uniformType) {
        if (uniformType == 0x8b50) {
          *params = *(float *)(uniformValues + locationValueOffset);
          params[1] = GH_U2F((unsigned int)(uniformValue[1]));
        }
        goto unlockAfterGetUniform;
      }
      if (uniformType != 0x1404) goto unlockAfterGetUniform;
      goto convertIntScalarToFloat;
    }
    lastComponent = *(float *)(uniformValues + locationValueOffset);
  }
  *params = lastComponent;
unlockAfterGetUniform:
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
    return;
  }
  _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
  return;
}

/* _glGetUniformivARB_Exec @ 0x8f564 (1628 bytes) */
void _glGetUniformivARB_Exec(glContext, programObj, location, params)
  int glContext;
  undefined4 programObj;
  int location;
  int *params;
{
  undefined4 glErrorCode;
  int intValue;
  int programObject;
  int sharedState;
  int locationValueOffset;
  int uniformValues;
  int typeInfoFound;
  int *uniformValue;
  float roundedComponent;
  undefined1 uniformSize [4];
  uint uniformType;
  undefined2 uniformStageUse [14];
  
  uniformStageUse[0] = 0;
  if (-1 < *(short *)(glContext + 0x4a10)) {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
storeGlErrorAndReturn:
    *(undefined4 *)(glContext + 0x7574) = glErrorCode;
    return;
  }
  sharedState = *(int *)(glContext + 0x5148);
  if (*(char *)(sharedState + 0x8024) != '\0') {
    _pthread_mutex_lock(sharedState + 0x8028);
    sharedState = *(int *)(glContext + 0x5148);
  }
  programObject = _gleLookupHashObject(sharedState + 0x6018,programObj);
  if (programObject == 0) {
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
    goto storeGlErrorAndReturn;
  }
  if ((((*(int *)(programObject + 0x10) != 0x8b40) || (*(char *)(programObject + 0x3c) != '\x01')) ||
      (*(int *)(programObject + 0x30) <= location)) ||
     ((location == -1 ||
      (typeInfoFound = _ShGetUniformTypeInfo
                         (*(undefined4 *)(programObject + 0x40),location,uniformSize,&uniformType,uniformStageUse),
      typeInfoFound == 0)))) {
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    goto errorInvalidOperation;
  }
  uniformValues = *(int *)(programObject + 0x4c);
  locationValueOffset = location * 0x10;
  uniformValue = (int *)(uniformValues + locationValueOffset);
  if (uniformType == 0x8b56) {
loadIntScalar:
    intValue = *uniformValue;
  }
  else {
    if (0x8b56 < uniformType) {
      if (uniformType == 0x8b5a) {
        roundedComponent = _roundf(*(float *)(uniformValues + locationValueOffset));
        *params = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[1])));
        params[1] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[4])));
        params[2] = (int)roundedComponent;
        roundedComponent = GH_U2F((unsigned int)(uniformValue[5]));
roundFourthComponent:
        roundedComponent = _roundf(roundedComponent);
        params[3] = (int)roundedComponent;
        goto unlockAfterGetUniform;
      }
      if (uniformType < 0x8b5b) {
        if (uniformType != 0x8b58) {
          if (0x8b58 < uniformType) {
copyIntVec4:
            *params = *uniformValue;
            params[1] = uniformValue[1];
            params[2] = uniformValue[2];
            params[3] = uniformValue[3];
            goto unlockAfterGetUniform;
          }
          goto copyIntVec2;
        }
copyIntVec3:
        *params = *uniformValue;
        params[1] = uniformValue[1];
        intValue = uniformValue[2];
        goto storeThirdComponent;
      }
      if (uniformType == 0x8b5c) {
        roundedComponent = _roundf(*(float *)(uniformValues + locationValueOffset));
        *params = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[1])));
        params[1] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[2])));
        params[2] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[3])));
        params[3] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[4])));
        params[4] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[5])));
        params[5] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[6])));
        params[6] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[7])));
        params[7] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[8])));
        params[8] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[9])));
        params[9] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[10])));
        params[10] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[0xb])));
        params[0xb] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[0xc])));
        params[0xc] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[0xd])));
        params[0xd] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[0xe])));
        params[0xe] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[0xf])));
        params[0xf] = (int)roundedComponent;
        goto unlockAfterGetUniform;
      }
      if (uniformType < 0x8b5c) {
        roundedComponent = _roundf(*(float *)(uniformValues + locationValueOffset));
        *params = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[1])));
        params[1] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[2])));
        params[2] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[4])));
        params[3] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[5])));
        params[4] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[6])));
        params[5] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[8])));
        params[6] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[9])));
        params[7] = (int)roundedComponent;
        roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[10])));
        params[8] = (int)roundedComponent;
        goto unlockAfterGetUniform;
      }
      if (0x8b64 < uniformType) goto unlockAfterGetUniform;
      goto loadIntScalar;
    }
    if (uniformType == 0x8b51) {
      roundedComponent = _roundf(*(float *)(uniformValues + locationValueOffset));
      *params = (int)roundedComponent;
      roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[1])));
      params[1] = (int)roundedComponent;
      roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[2])));
      intValue = (int)roundedComponent;
storeThirdComponent:
      params[2] = intValue;
      goto unlockAfterGetUniform;
    }
    if (0x8b51 < uniformType) {
      if (uniformType == 0x8b53) {
copyIntVec2:
        *params = *uniformValue;
        params[1] = uniformValue[1];
        goto unlockAfterGetUniform;
      }
      if (0x8b52 < uniformType) {
        if (uniformType != 0x8b54) {
          if (uniformType != 0x8b55) goto unlockAfterGetUniform;
          goto copyIntVec4;
        }
        goto copyIntVec3;
      }
      roundedComponent = _roundf(*(float *)(uniformValues + locationValueOffset));
      *params = (int)roundedComponent;
      roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[1])));
      params[1] = (int)roundedComponent;
      roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[2])));
      params[2] = (int)roundedComponent;
      roundedComponent = GH_U2F((unsigned int)(uniformValue[3]));
      goto roundFourthComponent;
    }
    if (uniformType != 0x1406) {
      if (0x1406 < uniformType) {
        if (uniformType == 0x8b50) {
          roundedComponent = _roundf(*(float *)(uniformValues + locationValueOffset));
          *params = (int)roundedComponent;
          roundedComponent = _roundf(GH_U2F((unsigned int)(uniformValue[1])));
          params[1] = (int)roundedComponent;
        }
        goto unlockAfterGetUniform;
      }
      if (uniformType != 0x1404) goto unlockAfterGetUniform;
      goto loadIntScalar;
    }
    roundedComponent = _roundf(*(float *)(uniformValues + locationValueOffset));
    intValue = (int)roundedComponent;
  }
  *params = intValue;
unlockAfterGetUniform:
  if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
    return;
  }
  _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
  return;
}

/* _glGetShaderSourceARB_Exec @ 0x8fbc0 (340 bytes) */
void _glGetShaderSourceARB_Exec(glContext, obj, maxLength, length, source)
  int glContext;
  undefined4 obj;
  int maxLength;
  size_t *length;
  char *source;
{
  undefined4 glErrorCode;
  int sharedStateThenShaderObject;
  uint copyLength;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenShaderObject = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenShaderObject + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenShaderObject + 0x8028);
      sharedStateThenShaderObject = *(int *)(glContext + 0x5148);
    }
    sharedStateThenShaderObject = _gleLookupHashObject(sharedStateThenShaderObject + 0x6018,obj);
    if (sharedStateThenShaderObject == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(sharedStateThenShaderObject + 0x10) == 0x8b48) {
      copyLength = *(uint *)(sharedStateThenShaderObject + 0x28);
      if (maxLength - 1U < *(uint *)(sharedStateThenShaderObject + 0x28)) {
        copyLength = maxLength - 1U;
      }
      _strncpy(source,*(char **)(sharedStateThenShaderObject + 0x2c),copyLength);
      source[copyLength] = '\0';
      if (length != (size_t *)0x0) {
        *length = copyLength;
      }
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
        return;
      }
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      return;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glBindAttribLocationARB_Exec @ 0x8fd14 (360 bytes) */
void _glBindAttribLocationARB_Exec(glContext, programObj, index, name)
  int glContext;
  undefined4 programObj;
  uint index;
  char *name;
{
  undefined4 glErrorCode;
  int sharedStateThenProgramObj;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObj = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObj + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObj + 0x8028);
      sharedStateThenProgramObj = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObj = _gleLookupHashObject(sharedStateThenProgramObj + 0x6018,programObj);
    if (sharedStateThenProgramObj != 0) {
      if ((*(int *)(sharedStateThenProgramObj + 0x10) != 0x8b40) ||
         ((((name != (char *)0x0 && (*name == 'g')) && (name[1] == 'l')) &&
          (name[2] == '_')))) {
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
          _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        }
        goto errorInvalidOperation;
      }
      if (index < 0x10) {
        _ShAttributeBindingRequest(*(undefined4 *)(sharedStateThenProgramObj + 0x40),index,name);
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
          return;
        }
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        return;
      }
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x501;
  }
  else {
errorInvalidOperation:
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glGetAttribLocationARB_Exec @ 0x8fe7c (296 bytes) */
int _glGetAttribLocationARB_Exec(glContext, programObj, name)
  int glContext;
  undefined4 programObj;
  undefined4 name;
{
  undefined4 location;
  undefined4 glErrorCode;
  int sharedStateThenProgramObj;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObj = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObj + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObj + 0x8028);
      sharedStateThenProgramObj = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObj = _gleLookupHashObject(sharedStateThenProgramObj + 0x6018,programObj);
    if (sharedStateThenProgramObj == 0) {
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return 0xffffffff;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturnMinusOne;
    }
    if ((*(int *)(sharedStateThenProgramObj + 0x10) == 0x8b40) && (*(char *)(sharedStateThenProgramObj + 0x3c) == '\x01')) {
      location = _ShGetAttribLocation(*(undefined4 *)(sharedStateThenProgramObj + 0x40),name);
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        return location;
      }
      return location;
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
    }
  }
  if (*(int *)(glContext + 0x7574) != 0) {
    return 0xffffffff;
  }
  glErrorCode = 0x502;
storeGlErrorAndReturnMinusOne:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return 0xffffffff;
}

/* _glGetActiveAttribARB_Exec @ 0x8ffa4 (348 bytes) */
void _glGetActiveAttribARB_Exec(glContext, programObj, index, maxLength, length, size, type, name)
  int glContext;
  undefined4 programObj;
  uint index;
  undefined4 maxLength;
  undefined4 length;
  undefined4 size;
  undefined4 type;
  undefined4 name;
{
  undefined4 glErrorCode;
  int sharedStateThenProgramObjThenQueryResult;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    sharedStateThenProgramObjThenQueryResult = *(int *)(glContext + 0x5148);
    if (*(char *)(sharedStateThenProgramObjThenQueryResult + 0x8024) != '\0') {
      _pthread_mutex_lock(sharedStateThenProgramObjThenQueryResult + 0x8028);
      sharedStateThenProgramObjThenQueryResult = *(int *)(glContext + 0x5148);
    }
    sharedStateThenProgramObjThenQueryResult = _gleLookupHashObject(sharedStateThenProgramObjThenQueryResult + 0x6018,programObj);
    if (sharedStateThenProgramObjThenQueryResult == 0) {
unlockAndFinishInvalidProgram:
      if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
      }
      if (*(int *)(glContext + 0x7574) != 0) {
        return;
      }
      glErrorCode = 0x501;
      goto storeGlErrorAndReturn;
    }
    if (*(int *)(sharedStateThenProgramObjThenQueryResult + 0x10) == 0x8b40) {
      if (*(uint *)(sharedStateThenProgramObjThenQueryResult + 0x34) <= index) goto unlockAndFinishInvalidProgram;
      sharedStateThenProgramObjThenQueryResult = _ShGetActiveAttrib(*(undefined4 *)(sharedStateThenProgramObjThenQueryResult + 0x40),index,maxLength,length,size,
                                 type,name);
      if (sharedStateThenProgramObjThenQueryResult != 0) {
        if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) == '\0') {
          return;
        }
        _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
        return;
      }
    }
    if (*(char *)(*(int *)(glContext + 0x5148) + 0x8024) != '\0') {
      _pthread_mutex_unlock(*(int *)(glContext + 0x5148) + 0x8028);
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

/* _glGetPointerv_Exec @ 0x90100 (404 bytes) */
void _glGetPointerv_Exec(glContext, pname, params)
  int glContext;
  uint pname;
  undefined4 *params;
{
  undefined4 pointerValue;
  undefined4 glErrorCode;
  int clientState;
  
  clientState = *(int *)(glContext + 0x4a60);
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (pname == 0x8092) {
      pointerValue = *(undefined4 *)(*(int *)(glContext + 0x53d8) * 0x18 + clientState + 0xf0);
      goto storePointerValue;
    }
    if (pname < 0x8093) {
      if (pname == 0x808e) {
        pointerValue = *(undefined4 *)(clientState + 0x30);
storePointerValue:
        *params = pointerValue;
        return;
      }
      if (0x808e < pname) {
        if (pname == 0x8090) {
          pointerValue = *(undefined4 *)(clientState + 0x60);
        }
        else if (pname < 0x8091) {
          pointerValue = *(undefined4 *)(clientState + 0x48);
        }
        else {
          pointerValue = *(undefined4 *)(glContext + 0x48e0);
        }
        goto storePointerValue;
      }
      if (pname == 0xdf0) {
        pointerValue = *(undefined4 *)(glContext + 0x4fcc);
        goto storePointerValue;
      }
      if (pname == 0xdf3) {
        pointerValue = *(undefined4 *)(glContext + 20000);
        goto storePointerValue;
      }
    }
    else {
      if (pname == 0x845d) {
        pointerValue = *(undefined4 *)(clientState + 0x90);
        goto storePointerValue;
      }
      if (pname < 0x845e) {
        if (pname == 0x8093) {
          pointerValue = *(undefined4 *)(clientState + 0xc0);
          goto storePointerValue;
        }
        if (pname == 0x8456) {
          pointerValue = *(undefined4 *)(clientState + 0x78);
          goto storePointerValue;
        }
      }
      else {
        if (pname == 0x86ac) {
          pointerValue = *(undefined4 *)(clientState + 0xa8);
          goto storePointerValue;
        }
        if (pname < 0x86ad) {
          if (pname == 0x8521) {
            pointerValue = *(undefined4 *)(clientState + 0x344);
            goto storePointerValue;
          }
        }
        else if (pname == 0x8a0e) {
          pointerValue = *(undefined4 *)(clientState + 0xd8);
          goto storePointerValue;
        }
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

/* _glStencilFunc_ListExec @ 0x90294 (52 bytes) */
int _glStencilFunc_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glStencilFunc_Exec(glContext,*listRecord,listRecord[1],listRecord[2]);
  return 0xc;
}

/* _glStencilOp_ListExec @ 0x902c8 (52 bytes) */
int _glStencilOp_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  _glStencilOp_Exec(glContext,*listRecord,listRecord[1],listRecord[2]);
  return 0xc;
}

/* _glActiveStencilFace_ListExec @ 0x902fc (80 bytes) */
int _glActiveStencilFace_ListExec(glContext, listRecord)
  int glContext;
  uint *listRecord;
{
  undefined4 glErrorCode;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (*listRecord < 2) {
      *(char *)(glContext + 0x7583) = (char)*listRecord;
      return 4;
    }
    if (*(int *)(glContext + 0x7574) != 0) {
      return 4;
    }
    glErrorCode = 0x500;
  }
  else {
    if (*(int *)(glContext + 0x7574) != 0) {
      return 4;
    }
    glErrorCode = 0x502;
  }
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return 4;
}

/* _glActiveStencilFace_Comp @ 0x9034c (80 bytes) */
int _glActiveStencilFace_Comp(glContext, face)
  undefined4 glContext;
  int face;
{
  int *listRecord;
  
  listRecord = (int *)_gleAddListItem(glContext,PTR__glActiveStencilFace_ListExec_00110314,4);
  if (listRecord != (int *)0x0) {
    *listRecord = face + -0x404;
  }
  return listRecord;
}

/* _glActiveStencilFace_Exec @ 0x9039c (76 bytes) */
void _glActiveStencilFace_Exec(glContext, face)
  int glContext;
  int face;
{
  undefined4 glErrorCode;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if (face - 0x404U < 2) {
      *(char *)(glContext + 0x7583) = (char)(face - 0x404U);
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

/* _glActiveStencilFace_CompExec @ 0x903e8 (56 bytes) */
void _glActiveStencilFace_CompExec(glContext, face)
  undefined4 glContext;
  undefined4 face;
{
  ((int (*)())_glActiveStencilFace_Comp)(glContext,face);
  ((void (*)())_glActiveStencilFace_Exec)(glContext,face);
  return;
}

/* _glStencilFuncSeparateATI_ListExec @ 0x90420 (56 bytes) */
int _glStencilFuncSeparateATI_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glStencilFuncSeparateATI_Exec)(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3]);
  return 0x10;
}

/* _glStencilFuncSeparateATI_Comp @ 0x90458 (100 bytes) */
int _glStencilFuncSeparateATI_Comp(glContext, frontfunc, backfunc, ref, mask)
  undefined4 glContext;
  undefined4 frontfunc;
  undefined4 backfunc;
  undefined4 ref;
  undefined4 mask;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)
           _gleAddListItem(glContext,PTR__glStencilFuncSeparateATI_ListExec_00110310,0x10);
  if (listRecord != (undefined4 *)0x0) {
    listRecord[3] = mask;
    *listRecord = frontfunc;
    listRecord[1] = backfunc;
    listRecord[2] = ref;
  }
  return listRecord;
}

/* _glStencilFuncSeparateATI_Exec @ 0x904bc (176 bytes) */
void _glStencilFuncSeparateATI_Exec(glContext, frontfunc, backfunc, ref, mask)
  int glContext;
  int frontfunc;
  int backfunc;
  uint ref;
  undefined4 mask;
{
  undefined4 glErrorCode;
  uint maxReference;
  int stencilFaceRecord;
  
  if (*(short *)(glContext + 0x4a10) < 0) {
    if ((frontfunc - 0x200U < 8) && (backfunc - 0x200U < 8)) {
      if ((int)ref < 0) {
        ref = 0;
      }
      else {
        maxReference = 0xffffffff >> (0x20U - *(int *)(*(int *)(glContext + 0x468c) + 0x40) & 0x3f);
        if (maxReference < ref) {
          ref = maxReference;
        }
      }
      stencilFaceRecord = (uint)*(byte *)(glContext + 0x7583) * 0x10 + glContext;
      *(undefined4 *)(stencilFaceRecord + 0x34f8) = mask;
      *(short *)(stencilFaceRecord + 0x3500) = (short)frontfunc;
      *(uint *)(stencilFaceRecord + 0x34fc) = ref;
      *(short *)(glContext + 0x3518) = (short)backfunc;
      *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x10000000;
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

/* _glStencilFuncSeparateATI_CompExec @ 0x9056c (80 bytes) */
void _glStencilFuncSeparateATI_CompExec(glContext, frontfunc, backfunc, ref, mask)
  undefined4 glContext;
  undefined4 frontfunc;
  undefined4 backfunc;
  undefined4 ref;
  undefined4 mask;
{
  ((int (*)())_glStencilFuncSeparateATI_Comp)(glContext,frontfunc,backfunc,ref,mask);
  ((void (*)())_glStencilFuncSeparateATI_Exec)(glContext,frontfunc,backfunc,ref,mask);
  return;
}

/* _glStencilOpSeparateATI_ListExec @ 0x905bc (56 bytes) */
int _glStencilOpSeparateATI_ListExec(glContext, listRecord)
  undefined4 glContext;
  undefined4 *listRecord;
{
  ((void (*)())_glStencilOpSeparateATI_Exec)(glContext,*listRecord,listRecord[1],listRecord[2],listRecord[3]);
  return 0x10;
}

/* _glStencilOpSeparateATI_Comp @ 0x905f4 (100 bytes) */
int _glStencilOpSeparateATI_Comp(glContext, face, sfail, dpfail, dppass)
  undefined4 glContext;
  undefined4 face;
  undefined4 sfail;
  undefined4 dpfail;
  undefined4 dppass;
{
  undefined4 *listRecord;
  
  listRecord = (undefined4 *)_gleAddListItem(glContext,PTR__glStencilOpSeparateATI_ListExec_0011030c,0x10)
  ;
  if (listRecord != (undefined4 *)0x0) {
    listRecord[3] = dppass;
    *listRecord = face;
    listRecord[1] = sfail;
    listRecord[2] = dpfail;
  }
  return listRecord;
}

/* _glStencilOpSeparateATI_Exec @ 0x90658 (336 bytes) */
void _glStencilOpSeparateATI_Exec(glContext, face, sfail, dpfail, dppass)
  int glContext;
  uint face;
  uint sfail;
  uint dpfail;
  uint dppass;
{
  undefined4 glErrorCode;
  int stencilOpRecord;
  undefined2 sfailShort;
  undefined2 dpfailShort;
  undefined2 dppassShort;
  
  if (-1 < *(short *)(glContext + 0x4a10)) {
    if (*(int *)(glContext + 0x7574) != 0) {
      return;
    }
    glErrorCode = 0x502;
    goto storeGlErrorAndReturn;
  }
  if (sfail < 0x1e04) {
    if (((0x1dff < sfail) || (sfail == 0)) || (sfail == 0x150a)) {
validateDepthFailOp:
      if (dpfail < 0x1e04) {
        if (((0x1dff < dpfail) || (dpfail == 0)) || (dpfail == 0x150a)) {
validateDepthPassOp:
          if (dppass < 0x1e04) {
            if (((0x1dff < dppass) || (dppass == 0)) || (dppass == 0x150a)) {
selectStencilFace:
              sfailShort = (undefined2)sfail;
              dpfailShort = (undefined2)dpfail;
              dppassShort = (undefined2)dppass;
              if (face == 0x405) {
storeBackStencilOps:
                *(undefined2 *)(glContext + 0x351a) = sfailShort;
                *(undefined2 *)(glContext + 0x351c) = dpfailShort;
                *(undefined2 *)(glContext + 0x351e) = dppassShort;
markStencilOpsDirty:
                *(uint *)(glContext + 0x310) = *(uint *)(glContext + 0x310) | 0x10000000;
                return;
              }
              if (face < 0x406) {
                if (face == 0x404) {
                  stencilOpRecord = (uint)*(byte *)(glContext + 0x7583) * 0x10 + glContext;
                  *(undefined2 *)(stencilOpRecord + 0x3506) = dppassShort;
                  *(undefined2 *)(stencilOpRecord + 0x3502) = sfailShort;
                  *(undefined2 *)(stencilOpRecord + 0x3504) = dpfailShort;
                  goto markStencilOpsDirty;
                }
              }
              else if (face == 0x408) {
                stencilOpRecord = (uint)*(byte *)(glContext + 0x7583) * 0x10 + glContext;
                *(undefined2 *)(stencilOpRecord + 0x3506) = dppassShort;
                *(undefined2 *)(stencilOpRecord + 0x3502) = sfailShort;
                *(undefined2 *)(stencilOpRecord + 0x3504) = dpfailShort;
                goto storeBackStencilOps;
              }
            }
          }
          else if (dppass - 0x8507 < 2) goto selectStencilFace;
        }
      }
      else if (dpfail - 0x8507 < 2) goto validateDepthPassOp;
    }
  }
  else if (sfail - 0x8507 < 2) goto validateDepthFailOp;
  if (*(int *)(glContext + 0x7574) != 0) {
    return;
  }
  glErrorCode = 0x500;
storeGlErrorAndReturn:
  *(undefined4 *)(glContext + 0x7574) = glErrorCode;
  return;
}

/* _glStencilOpSeparateATI_CompExec @ 0x907a8 (80 bytes) */
void _glStencilOpSeparateATI_CompExec(glContext, face, sfail, dpfail, dppass)
  undefined4 glContext;
  undefined4 face;
  undefined4 sfail;
  undefined4 dpfail;
  undefined4 dppass;
{
  ((int (*)())_glStencilOpSeparateATI_Comp)(glContext,face,sfail,dpfail,dppass);
  ((void (*)())_glStencilOpSeparateATI_Exec)(glContext,face,sfail,dpfail,dppass);
  return;
}

