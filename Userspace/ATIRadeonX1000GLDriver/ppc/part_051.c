#include "decls.h"

/* lanesToRgbMask @ 0x195424 (56 bytes) */
int lanesToRgbMask(laneWord)
  uint laneWord;
{
  return ((laneWord >> 8 & 0xff) == 0) << 2 |
         ((laneWord >> 0x10 & 0xff) == 0) << 1 | laneWord >> 0x18 == 0;
}

/* packSourceModifier @ 0x19545c (20 bytes) */
int packSourceModifier(modifierBit0, modifierBit1)
  uint modifierBit0;
  int modifierBit1;
{
  return modifierBit0 | (uint)(modifierBit1 != 0) * 2;
}

/* R300MachineAssembler__vslot12_assembleNodeAndMarkChildren @ 0x195474 (256 bytes) */
int R300MachineAssembler__vslot12_assembleNodeAndMarkChildren(this, node)
  int *this;
  int *node;
{
  int childList;
  int recordIndexBefore;
  int child;
  int predicateResult;
  uint loopIndex;
  int childByteOffset;
  
  predicateResult = (**(code **)(*node + 0x14))(node,node);
  if (predicateResult != 0) {
    this[6] = 1;
  }
  recordIndexBefore = this[0x18];
  (**(code **)(*node + 0x44))(node,this[4]);
  this[6] = 0;
  if (node[0x37] != 0) {
    if (recordIndexBefore == this[0x18]) {
      childList = node[0x34];
      childByteOffset = 0;
      for (loopIndex = 1; loopIndex <= *(uint *)(childList + 4); loopIndex = loopIndex + 1) {
        child = *(int *)(*(int *)(childList + 8) + childByteOffset);
        if (child != 0) {
          *(undefined4 *)(child + 0xdc) = 1;
        }
        childByteOffset = childByteOffset + 4;
      }
    }
    if (this[0x23] == 1) {
      (**(code **)(*this + 0x148))(this);
    }
  }
  return;
}

/* R300MachineAssembler__vslot6_noOp @ 0x195574 (4 bytes) */
int R300MachineAssembler__vslot6_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot8_returnsTrue @ 0x195578 (8 bytes) */
int R300MachineAssembler__vslot8_returnsTrue()
{
  return 1;
}

/* R300MachineAssembler__vslot3_noOp @ 0x195580 (4 bytes) */
int R300MachineAssembler__vslot3_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot9_getRecordBufferWords @ 0x195584 (12 bytes) */
int R300MachineAssembler__vslot9_getRecordBufferWords(this, resultOut)
  undefined4 this;
  undefined4 *resultOut;
{
  *resultOut = 0x258f;
  return;
}

/* psnLiteralAddressFromRegisterWord @ 0x195590 (48 bytes) */
int psnLiteralAddressFromRegisterWord(this, registerWord)
  undefined4 this;
  int registerWord;
{
  uint descriptor;
  uint biasedExponent;
  
  descriptor = *(uint *)(registerWord + 4);
  biasedExponent = descriptor >> 0x17 & 0xff;
  if (biasedExponent == 0) {
    return 0;
  }
  return descriptor >> 7 & 0xffff | descriptor >> 8 & 0x800000 | (biasedExponent - 0x40) * 0x10000;
}

/* R300MachineAssembler__callSlot65 @ 0x1955c0 (16 bytes) */
int R300MachineAssembler__callSlot65(this, node, compiler)
  int *this;
  uint node;
  uint compiler;
{
                    
                    
  return (int)(**(code **)(*this + 0x104))(this,node,compiler);
}

/* R300MachineAssembler__declareNodeRegistersThunk @ 0x1955d0 (12 bytes) */
int R300MachineAssembler__declareNodeRegistersThunk(node, unused1, unused2, compiler, this)
  undefined4 node;
  undefined4 unused1;
  undefined4 unused2;
  undefined4 compiler;
  undefined4 this;
{
  return ConstRecord__emitStores(node,this,compiler);
}

/* R300MachineAssembler__vslot65_declareNodeRegisters @ 0x1955dc (28 bytes) */
int R300MachineAssembler__vslot65_declareNodeRegisters(this, node, compiler)
  undefined4 this;
  undefined4 node;
  undefined4 compiler;
{
  return ConstRecord__emitStores(node,this,compiler);
}

/* R300MachineAssembler__vslot2_exceedsInstructionLimit @ 0x1955f8 (36 bytes) */
int R300MachineAssembler__vslot2_exceedsInstructionLimit(this)
  int this;
{
  return *(int *)(*(int *)(*(int *)(this + 0xc) + 0x30c) + 0x40) + 1 < *(int *)(this + 0x60);
}

/* R300MachineAssembler__vslot38_returnsFalse @ 0x19561c (8 bytes) */
int R300MachineAssembler__vslot38_returnsFalse()
{
  return 0;
}

/* R300MachineAssembler__vslot36_noOp @ 0x195624 (4 bytes) */
int R300MachineAssembler__vslot36_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot39_noOp @ 0x195628 (4 bytes) */
int R300MachineAssembler__vslot39_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot40_noOp @ 0x19562c (4 bytes) */
int R300MachineAssembler__vslot40_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot41_noOp @ 0x195630 (4 bytes) */
int R300MachineAssembler__vslot41_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot42_noOp @ 0x195634 (4 bytes) */
int R300MachineAssembler__vslot42_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot29_noOp @ 0x195638 (4 bytes) */
int R300MachineAssembler__vslot29_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot43_noOp @ 0x19563c (4 bytes) */
int R300MachineAssembler__vslot43_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot44_noOp @ 0x195640 (4 bytes) */
int R300MachineAssembler__vslot44_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* opcodeInfoRgbHwOpcode @ 0x195650 (76 bytes) */
int opcodeInfoRgbHwOpcode(unusedThis, irOpcode)
  undefined4 unusedThis;
  int irOpcode;
{
  int entryByteOffset;
  
  entryByteOffset = irOpcode * 0x38;
  if ((*(uint *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset) & 2) != 0) {
    return *(undefined4 *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset + 0xc);
  }
  if (*(int *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset + 4) == 0) {
    return *(undefined4 *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset + 0xc);
  }
  return *(undefined4 *)(ptrTo_KhanPsOpcodeTraits_001e913c + *(int *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset + 4) * 0x38 + 0xc);
}

/* opcodeInfoAlphaHwOpcode @ 0x19569c (76 bytes) */
int opcodeInfoAlphaHwOpcode(unusedThis, irOpcode)
  undefined4 unusedThis;
  int irOpcode;
{
  int entryByteOffset;
  
  entryByteOffset = irOpcode * 0x38;
  if ((*(uint *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset) & 2) == 0) {
    return *(undefined4 *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset + 0xc);
  }
  if (*(int *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset + 4) == 0) {
    return *(undefined4 *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset + 0xc);
  }
  return *(undefined4 *)(ptrTo_KhanPsOpcodeTraits_001e913c + *(int *)(ptrTo_KhanPsOpcodeTraits_001e913c + entryByteOffset + 4) * 0x38 + 0xc);
}

/* R300MachineAssembler__callSlot14 @ 0x1956e8 (16 bytes) */
int R300MachineAssembler__callSlot14(this)
  int *this;
{
                    
                    
  return (**(code **)(*this + 0x38))(this);
}

/* R300MachineAssembler__vslot16_noOp @ 0x1956f8 (4 bytes) */
int R300MachineAssembler__vslot16_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot19_noOp @ 0x1956fc (4 bytes) */
int R300MachineAssembler__vslot19_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot20_noOp @ 0x195700 (4 bytes) */
int R300MachineAssembler__vslot20_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot21_noOp @ 0x195704 (4 bytes) */
int R300MachineAssembler__vslot21_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__vslot22_noOp @ 0x195708 (4 bytes) */
int R300MachineAssembler__vslot22_noOp(arg0)
  int arg0;
{
  return arg0;
}

/* R300MachineAssembler__initNopAluRecord @ 0x19570c (136 bytes) */
int R300MachineAssembler__initNopAluRecord(this)
  int this;
{
  int record;
  
  *(undefined4 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58)) = 3;
  record = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
  *(undefined2 *)(record + 0x12) = 0x8000;
  *(undefined2 *)(record + 0xe) = 0x8000;
  *(undefined2 *)(record + 0x10) = 0x8000;
  *(undefined1 *)(record + 0x2c) = 0x14;
  *(undefined1 *)(record + 0x31) = 0;
  *(undefined1 *)(record + 0x2a) = 0x14;
  *(undefined1 *)(record + 0x2b) = 0x14;
  *(undefined2 *)(record + 0x1e) = 0x8000;
  *(undefined2 *)(record + 0x1a) = 0x8000;
  *(undefined2 *)(record + 0x1c) = 0x8000;
  *(undefined1 *)(record + 0x40) = 0;
  *(undefined1 *)(record + 0x3b) = 0x10;
  *(undefined1 *)(record + 0x39) = 0x10;
  *(undefined1 *)(record + 0x3a) = 0x10;
  return;
}

/* R300MachineAssembler__setRsColorFields @ 0x195794 (68 bytes) */
int R300MachineAssembler__setRsColorFields(this, recordIndex, colorIndex, colorSource, destRegisterWord, biased)
  int this;
  int recordIndex;
  undefined4 colorIndex;
  undefined4 colorSource;
  undefined4 destRegisterWord;
  undefined4 biased;
{
  int recordOffset;
  
  recordOffset = recordIndex * 0x48;
  *(undefined4 *)(*(int *)(this + 0x58) + recordOffset) = 1;
  *(undefined1 *)(recordOffset + *(int *)(this + 0x58) + 10) = (undefined1)colorIndex;
  *(undefined1 *)(recordOffset + *(int *)(this + 0x58) + 0xb) = (undefined1)colorSource;
  *(undefined2 *)(recordOffset + *(int *)(this + 0x58) + 6) = (*(unsigned short *)((unsigned char *)&(destRegisterWord) + 2));
  *(undefined1 *)(recordOffset + *(int *)(this + 0x58) + 0xd) = (undefined1)biased;
  return;
}

/* R300MachineAssembler__setRsTexCoordFields @ 0x1957d8 (68 bytes) */
int R300MachineAssembler__setRsTexCoordFields(this, recordIndex, texCoordIndex, texCoordPresent, destRegisterWord, adjusted)
  int this;
  int recordIndex;
  undefined4 texCoordIndex;
  undefined4 texCoordPresent;
  undefined4 destRegisterWord;
  undefined4 adjusted;
{
  int recordOffset;
  
  recordOffset = recordIndex * 0x48;
  *(undefined4 *)(*(int *)(this + 0x58) + recordOffset) = 1;
  *(undefined1 *)(recordOffset + *(int *)(this + 0x58) + 8) = (undefined1)texCoordIndex;
  *(undefined1 *)(recordOffset + *(int *)(this + 0x58) + 9) = (undefined1)texCoordPresent;
  *(undefined2 *)(recordOffset + *(int *)(this + 0x58) + 4) = (*(unsigned short *)((unsigned char *)&(destRegisterWord) + 2));
  *(undefined1 *)(recordOffset + *(int *)(this + 0x58) + 0xc) = (undefined1)adjusted;
  return;
}

/* R300MachineAssembler__rgbSelectForSrcpSwizzle @ 0x19581c (260 bytes) */
int R300MachineAssembler__rgbSelectForSrcpSwizzle(this, sourceIndex, selectOut, unused, swizzle)
  undefined4 this;
  int sourceIndex;
  int selectOut;
  undefined4 unused;
  uint swizzle;
{
  int callResult;
  uint swizzleLanes;
  
  swizzleLanes = swizzle & 0xffffff00 | 4;
  callResult = SelectWord__areCompatible(swizzleLanes,swizzleXYZW_001b2ac0);
  if (callResult == 0) {
    callResult = SelectWord__areCompatible(swizzleLanes,swizzleXXXX_001b2abc);
    if (callResult == 0) {
      callResult = SelectWord__areCompatible(swizzleLanes,swizzleYYYY_001b2ab8);
      if (callResult == 0) {
        callResult = SelectWord__areCompatible(swizzleLanes,swizzleZZZZ_001b2ab4);
        if (callResult == 0) {
          callResult = SelectWord__areCompatible(swizzleLanes,swizzleWWWW_001b2ac4);
          if (callResult != 0) {
            *(undefined4 *)(sourceIndex * 4 + selectOut) = 0x13;
          }
        }
        else {
          *(undefined4 *)(sourceIndex * 4 + selectOut) = 0x12;
        }
      }
      else {
        *(undefined4 *)(sourceIndex * 4 + selectOut) = 0x11;
      }
    }
    else {
      *(undefined4 *)(sourceIndex * 4 + selectOut) = 0x10;
    }
  }
  else {
    *(undefined4 *)(sourceIndex * 4 + selectOut) = 0xf;
  }
  return;
}

/* R300MachineAssembler__alphaSelectForSrcpComponent @ 0x195920 (108 bytes) */
int R300MachineAssembler__alphaSelectForSrcpComponent(this, sourceIndex, selectOut, unused, componentIndex)
  undefined4 this;
  int sourceIndex;
  int selectOut;
  undefined4 unused;
  undefined4 componentIndex;
{
  if ((char)componentIndex == '\0') {
    *(undefined4 *)(sourceIndex * 4 + selectOut) = 0xc;
    return;
  }
  if ((char)componentIndex == '\x01') {
    *(undefined4 *)(sourceIndex * 4 + selectOut) = 0xd;
    return;
  }
  if ((char)componentIndex == '\x02') {
    *(undefined4 *)(sourceIndex * 4 + selectOut) = 0xe;
    return;
  }
  if (((char)componentIndex != '\x03') && ((char)componentIndex != '\x04')) {
    return;
  }
  *(undefined4 *)(sourceIndex * 4 + selectOut) = 0xf;
  return;
}

/* R300MachineAssembler__rgbSelectForAlphaSource @ 0x19598c (112 bytes) */
int R300MachineAssembler__rgbSelectForAlphaSource(this, sourceIndex, selectOut, unused, sourceNumber, swizzle)
  undefined4 this;
  int sourceIndex;
  int selectOut;
  undefined4 unused;
  int sourceNumber;
  uint swizzle;
{
  int callResult;
  
  callResult = SelectWord__areCompatible(swizzle & 0xffffff00 | 4,swizzleWWWW_001b2ac4);
  if (callResult == 0) {
    *(int *)(sourceIndex * 4 + selectOut) = sourceNumber + 0x1d;
  }
  else {
    *(int *)(sourceIndex * 4 + selectOut) = sourceNumber + 0xc;
  }
  return;
}

/* R300MachineAssembler__rgbSelectForSourceSwizzle @ 0x1959fc (336 bytes) */
int R300MachineAssembler__rgbSelectForSourceSwizzle(this, sourceIndex, selectOut, unused, sourceNumber, swizzle)
  undefined4 this;
  int sourceIndex;
  int selectOut;
  undefined4 unused;
  int sourceNumber;
  uint swizzle;
{
  int callResult;
  uint comparableSwizzle;
  uint swizzleKind;
  
  comparableSwizzle = swizzle & 0xffffff00 | 4;
  callResult = SelectWord__areCompatible(comparableSwizzle,swizzleXYZW_001b2ac0);
  if (callResult != 0) {
    *(int *)(sourceIndex * 4 + selectOut) = sourceNumber << 2;
    return;
  }
  callResult = SelectWord__areCompatible(comparableSwizzle,swizzleXXXX_001b2abc);
  if (callResult != 0) {
    *(int *)(selectOut + sourceIndex * 4) = sourceNumber * 4 + 1;
    return;
  }
  callResult = SelectWord__areCompatible(comparableSwizzle,swizzleYYYY_001b2ab8);
  if (callResult != 0) {
    *(int *)(selectOut + sourceIndex * 4) = sourceNumber * 4 + 2;
    return;
  }
  callResult = SelectWord__areCompatible(comparableSwizzle,swizzleZZZZ_001b2ab4);
  if (callResult != 0) {
    *(int *)(selectOut + sourceIndex * 4) = sourceNumber * 4 + 3;
    return;
  }
  swizzleKind = swizzle >> 0x18;
  if (swizzleKind == 1) {
loopStoreSourceIndex:
    *(int *)(sourceIndex * 4 + selectOut) = sourceNumber + 0x17;
  }
  else {
    if (swizzleKind != 3) {
      if ((swizzleKind == 2) || ((swizzle >> 0x10 & 0xff) == 0)) {
        *(int *)(sourceIndex * 4 + selectOut) = sourceNumber + 0x1a;
        return;
      }
      if ((swizzle >> 8 & 0xff) == 0) goto loopStoreSourceIndex;
    }
    *(int *)(sourceIndex * 4 + selectOut) = sourceNumber + 0x1d;
  }
  return;
}

/* R300MachineAssembler__alphaSelectForAlphaSource @ 0x195b4c (16 bytes) */
int R300MachineAssembler__alphaSelectForAlphaSource(this, sourceIndex, selectOut, unused, sourceNumber)
  undefined4 this;
  int sourceIndex;
  int selectOut;
  undefined4 unused;
  int sourceNumber;
{
  *(int *)(sourceIndex * 4 + selectOut) = sourceNumber + 9;
  return;
}

/* R300MachineAssembler__alphaSelectForColorComponent @ 0x195b5c (84 bytes) */
int R300MachineAssembler__alphaSelectForColorComponent(this, sourceIndex, selectOut, unused, sourceNumber, componentIndex)
  undefined4 this;
  int sourceIndex;
  int selectOut;
  undefined4 unused;
  int sourceNumber;
  undefined4 componentIndex;
{
  if ((char)componentIndex == '\0') {
    *(int *)(selectOut + sourceIndex * 4) = sourceNumber * 3;
    return;
  }
  if ((char)componentIndex == '\x01') {
    *(int *)(selectOut + sourceIndex * 4) = sourceNumber * 3 + 1;
    return;
  }
  if ((char)componentIndex != '\x02') {
    return;
  }
  *(int *)(selectOut + sourceIndex * 4) = sourceNumber * 3 + 2;
  return;
}

/* R300MachineAssembler__setAluSourceAddresses @ 0x195bb0 (316 bytes) */
int R300MachineAssembler__setAluSourceAddresses(this, rgbSourceMask, rgbSourceAddress, alphaSourceMask, alphaSourceAddress)
  int this;
  int rgbSourceMask;
  int rgbSourceAddress;
  int alphaSourceMask;
  int alphaSourceAddress;
{
  bool notLastSource;
  int addressCursor;
  uint loopIndex;
  
  loopIndex = 1;
  addressCursor = rgbSourceAddress;
  do {
    if (((rgbSourceMask >> (loopIndex & 0x3f) & 1U) != 0) && (-1 < *(int *)(addressCursor + 4))) {
      if (loopIndex == 1) {
        *(short *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0xe) =
             (short)*(undefined4 *)(rgbSourceAddress + 4);
      }
      else if (loopIndex == 2) {
        *(short *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x10) =
             (short)*(undefined4 *)(rgbSourceAddress + 8);
      }
      else if (loopIndex == 3) {
        *(short *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x12) =
             (short)*(undefined4 *)(rgbSourceAddress + 0xc);
      }
    }
    notLastSource = loopIndex != 3;
    addressCursor = addressCursor + 4;
    loopIndex = loopIndex + 1;
  } while (notLastSource);
  loopIndex = 1;
  addressCursor = alphaSourceAddress;
  do {
    if (((alphaSourceMask >> (loopIndex & 0x3f) & 1U) != 0) && (-1 < *(int *)(addressCursor + 4))) {
      if (loopIndex == 1) {
        *(short *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x1a) =
             (short)*(undefined4 *)(alphaSourceAddress + 4);
      }
      else if (loopIndex == 2) {
        *(short *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x1c) =
             (short)*(undefined4 *)(alphaSourceAddress + 8);
      }
      else if (loopIndex == 3) {
        *(short *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x1e) =
             (short)*(undefined4 *)(alphaSourceAddress + 0xc);
      }
    }
    notLastSource = loopIndex != 3;
    addressCursor = addressCursor + 4;
    loopIndex = loopIndex + 1;
  } while (notLastSource);
  return;
}

/* R300MachineAssembler__setAlphaOpcode @ 0x195cec (644 bytes) */
int R300MachineAssembler__setAlphaOpcode(this, hardwareOpcode, irOpcode, irInst)
  int this;
  int hardwareOpcode;
  int irOpcode;
  int irInst;
{
  int recordIndex;
  int recordTable;
  undefined1 savedModifier;
  int recordPtr;
  undefined1 alphaOpcode;
  int recordPtr2;
  
  alphaOpcode = (undefined1)hardwareOpcode;
  *(undefined4 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58)) = 3;
  if (hardwareOpcode != -1) goto storeThis;
  if (irOpcode == 0x31) {
loopSetAlphaOpcode:
    alphaOpcode = 0;
    *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3a) = 0x11;
    *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3b) = 0x10;
    goto storeThis;
  }
  if (irOpcode < 0x32) {
    if (irOpcode != 0x13) {
      if (irOpcode == 0x25) {
loopSetRecordPtr:
        recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
        alphaOpcode = *(undefined1 *)(recordPtr + 0x39);
        *(undefined1 *)(recordPtr + 0x39) = *(undefined1 *)(recordPtr + 0x3a);
        recordPtr2 = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
        savedModifier = *(undefined1 *)(recordPtr + 0x3c);
        *(undefined1 *)(recordPtr2 + 0x3c) = *(undefined1 *)(recordPtr2 + 0x3d);
        recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
        *(undefined1 *)(recordPtr + 0x3a) = *(undefined1 *)(recordPtr + 0x3b);
        recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
        *(undefined1 *)(recordPtr + 0x3d) = *(undefined1 *)(recordPtr + 0x3e);
        *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3b) = alphaOpcode;
        *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3e) = savedModifier;
        if (irOpcode == 0x9d) {
          alphaOpcode = 5;
        }
        else {
          alphaOpcode = 6;
        }
        goto storeThis;
      }
      if (irOpcode != 0x12) goto setAlphaOpcode;
loopSetAlphaOpcode2:
      alphaOpcode = 0;
      recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
      *(undefined1 *)(recordPtr + 0x3b) = *(undefined1 *)(recordPtr + 0x3a);
      recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
      *(undefined1 *)(recordPtr + 0x3e) = *(undefined1 *)(recordPtr + 0x3d);
      *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3a) = 0x11;
      *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3d) = 0;
      goto storeThis;
    }
  }
  else if (irOpcode != 0x36) {
    if (irOpcode < 0x37) {
      if (irOpcode == 0x34) goto loopSetAlphaOpcode2;
    }
    else {
      if (irOpcode == 0x66) goto loopSetAlphaOpcode;
      if (irOpcode == 0x9d) goto loopSetRecordPtr;
    }
setAlphaOpcode:
    alphaOpcode = 0xff;
    goto storeThis;
  }
  alphaOpcode = 0;
  *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3b) = 0x10;
storeThis:
  *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x40) = alphaOpcode;
  if (*(int *)(irInst + 0x120) != 0) {
    *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x42) = 1;
  }
  recordIndex = *(int *)(this + 0x60);
  recordTable = *(int *)(this + 0x58);
  alphaOpcode = psnOutputScaleCode(*(undefined4 *)(irInst + 0x124));
  *(undefined1 *)(recordIndex * 0x48 + recordTable + 0x41) = alphaOpcode;
  return;
}

/* R300MachineAssembler__setAlphaTempWriteEnable @ 0x195f70 (28 bytes) */
int R300MachineAssembler__setAlphaTempWriteEnable(this)
  int this;
{
  *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x20) = 1;
  return;
}

/* R300MachineAssembler__closeTextureIndirectionLevel @ 0x195f8c (76 bytes) */
int R300MachineAssembler__closeTextureIndirectionLevel(this)
  int this;
{
  int texCountNow;
  
  *(int *)(this + 0x88) = *(int *)(this + 0x88) + 1;
  if (*(int *)(this + 100) == *(int *)(this + 0x6c)) {
    texCountNow = *(int *)(this + 0x68);
    if (texCountNow != *(int *)(this + 0x70)) {
      *(int *)(this + 0x7c) = *(int *)(this + 0x7c) + 1;
    }
  }
  else {
    texCountNow = *(int *)(this + 0x68);
  }
  *(int *)(this + 0x70) = texCountNow;
  *(int *)(this + 0x6c) = *(int *)(this + 100);
  return;
}

/* R300MachineAssembler__writeHeaderRecord @ 0x195fd8 (152 bytes) */
int R300MachineAssembler__writeHeaderRecord(this, highestConstant, pixelSize)
  int this;
  undefined4 highestConstant;
  undefined4 pixelSize;
{
  undefined4 rsCount;
  int aluSlotExtra;
  int header;
  
  *(undefined2 *)(*(int *)(this + 0x58) + 0x24) = (*(unsigned short *)((unsigned char *)&(highestConstant) + 2));
  header = *(int *)(this + 0x58);
  *(int *)(header + 8) = *(int *)(this + 0x60) + -1;
  *(undefined2 *)(header + 0x14) = 1;
  if ((*(int *)(this + 100) == *(int *)(this + 0x6c)) &&
     (*(int *)(this + 0x68) != *(int *)(this + 0x70))) {
    aluSlotExtra = *(int *)(this + 0x7c) + 1;
    *(int *)(this + 0x7c) = aluSlotExtra;
  }
  else {
    aluSlotExtra = *(int *)(this + 0x7c);
  }
  *(short *)(header + 0x1e) = (short)*(int *)(this + 100) + (short)aluSlotExtra;
  *(undefined1 *)(header + 0xd) = 6;
  *(undefined1 *)(header + 0xc) = 0;
  *(short *)(header + 0x1c) = (short)*(undefined4 *)(this + 100);
  *(short *)(header + 0x1a) = (short)*(undefined4 *)(this + 0x68);
  *(short *)(header + 0x16) = (short)*(undefined4 *)(this + 0x88) + 1;
  rsCount = *(undefined4 *)(this + 0x74);
  *(undefined2 *)(header + 0x22) = (*(unsigned short *)((unsigned char *)&(pixelSize) + 2));
  *(short *)(header + 0x18) = (short)rsCount;
  return;
}

/* R300MachineAssembler__beginNextRecord @ 0x196070 (320 bytes) */
int R300MachineAssembler__beginNextRecord(this)
  int *this;
{
  int recordPtr;
  
  if (this[0x1d] == 0) {
    recordPtr = this[0x16] + this[0x18] * 0x48;
    _memcpy(recordPtr + 0x48,recordPtr,0x48);
    _memset(this[0x18] * 0x48 + this[0x16],0,0x48);
    this[0x18] = 2;
    this[0x1d] = 1;
    (**(code **)(*this + 0xc4))(this,1,0,0,0,0);
    (**(code **)(*this + 200))(this,1,0,0,0,0);
    (**(code **)(*this + 0xcc))(this,1,0xf);
    (**(code **)(*this + 0xd0))(this,1,0xf);
  }
  this[0x21] = 1;
  this[0x20] = 1;
  this[0x18] = this[0x18] + 1;
  return;
}

/* R300MachineAssembler__vslot4_finishProgram @ 0x1961c8 (296 bytes) */
int R300MachineAssembler__vslot4_finishProgram(this)
  int *this;
{
  int count;
  uint temporaryCount;
  int programRegisterLimit;
  uint registerCount;
  int lastIndex;
  
  *(int *)(this[0x17] + 0x93b8) = this[0x24];
  *(int *)(this[0x17] + 0x9364) = *(int *)(*(int *)(this[3] + 0x6c4) + 0x7c) + 1;
  programRegisterLimit = *(int *)(*(int *)(this[3] + 0x6c4) + 0x80);
  *(undefined4 *)(this[0x17] + 0x9368) = *(undefined4 *)(*(int *)(this[3] + 0x6c4) + 0x84);
  registerCount = programRegisterLimit + 1;
  temporaryCount = *(uint *)(this[0x17] + 0x9364);
  if (registerCount < temporaryCount) {
    registerCount = temporaryCount;
  }
  *(uint *)(this[0x17] + 0x9364) = registerCount;
  lastIndex = 0;
  count = RegAlloc__countUnassignedInClass(*(undefined4 *)(this[3] + 0x6c4),0);
  if (count != 0) {
    lastIndex = count + -1;
  }
  if (this[0x18] == this[0x1d] + 1) {
    (**(code **)(*this + 0xbc))(this);
    (**(code **)(*this + 0xc0))(this);
    (**(code **)(*this + 0x15c))(this);
  }
                    
                    
  return (int)(**(code **)(*this + 0x144))(this,this[0x1e],lastIndex);
}

/* R300MachineAssembler__assembleAsOpcodeInfo31 @ 0x1962f0 (128 bytes) */
int R300MachineAssembler__assembleAsOpcodeInfo31(this, node, compiler, extraArg)
  int *this;
  int node;
  undefined4 compiler;
  undefined4 extraArg;
{
  undefined4 opcodeInfo;
  
  opcodeInfo = Opcode__getInfo(0x31);
  *(undefined4 *)(node + 0x88) = opcodeInfo;
  if (*(int *)(node + 0x98) != 0x2c) {
                    
                    
    (**(code **)(*this + 0x38))(this,node,compiler,extraArg);
    return;
  }
  return;
}

/* R300MachineAssembler__trackMaxLevelAndAssemble @ 0x196370 (64 bytes) */
int R300MachineAssembler__trackMaxLevelAndAssemble(this, registerIndex, node)
  int *this;
  int registerIndex;
  int node;
{
  int newMax;
  
  if ((*(int *)(node + 0x98) == 2) || (*(int *)(node + 0x98) == 0xc)) {
    newMax = this[0x1e];
    if (this[0x1e] < registerIndex) {
      newMax = registerIndex;
    }
    this[0x1e] = newMax;
  }
                    
                    
  return (int)(**(code **)(*this + 0x88))(this,node);
}

/* R300MachineAssembler__vslot5_beginProgram @ 0x1963b0 (236 bytes) */
int R300MachineAssembler__vslot5_beginProgram(this, programOwner, allocTag, compiler)
  int this;
  undefined4 programOwner;
  undefined4 allocTag;
  int compiler;
{
  undefined4 outputBlock;
  
  *(undefined4 *)(this + 0xa4) = *(undefined4 *)(compiler + 0x30c);
  outputBlock = Compiler__setQueriedTableEntry4d4(compiler,0x963c,allocTag);
  *(undefined4 *)(this + 0x5c) = outputBlock;
  _memset(outputBlock,0,0x963c);
  *(undefined4 *)(this + 0x58) = *(undefined4 *)(this + 0x5c);
  *(undefined4 *)(this + 0x54) = 3;
  *(undefined4 *)(this + 0x10) = programOwner;
  *(undefined4 *)(this + 0x60) = 1;
  *(undefined4 *)(this + 100) = 0;
  *(undefined4 *)(this + 0x68) = 0;
  *(undefined4 *)(this + 0x6c) = 0;
  *(undefined4 *)(this + 0x70) = 0;
  *(undefined4 *)(this + 0x9c) = 0;
  *(undefined4 *)(this + 0x88) = 0;
  *(undefined4 *)(this + 0x78) = 0;
  *(undefined4 *)(this + 0x7c) = 0;
  *(undefined4 *)(this + 0x80) = 1;
  *(undefined4 *)(this + 0x84) = 1;
  *(int *)(this + 0xc) = compiler;
  *(undefined4 *)(this + 0xa0) = 0;
  *(undefined4 *)(this + 0x90) = 0;
  *(undefined4 *)(this + 0x8c) = 0;
  *(undefined4 *)(this + 0x14) = allocTag;
  **(undefined4 **)(this + 0x58) = 0;
  *(int *)(*(int *)(this + 0x58) + 4) = *(int *)(*(int *)(compiler + 0x30c) + 0x40) + 1;
  *(undefined4 *)(this + 0x98) = 1;
  *(undefined4 *)(this + 0x94) = 1;
  return;
}

/* R300MachineAssembler__noteFetchTextureUnit @ 0x19649c (128 bytes) */
int R300MachineAssembler__noteFetchTextureUnit(this, sourceIndex, inst)
  int this;
  undefined4 sourceIndex;
  undefined4 inst;
{
  int *a0;
  int registerRecord;
  
  a0 = (int *)IRInst__getOperandSource(inst,sourceIndex);
  registerRecord = (**(code **)(*a0 + 0x80))(a0);
  if (*(int *)(registerRecord + 0xb4) == 0x10303) {
    *(uint *)(*(int *)(this + 0x5c) + 0x936c) =
         1 << (*(uint *)(registerRecord + 0x148) & 0x3f) | *(uint *)(*(int *)(this + 0x5c) + 0x936c);
  }
  return;
}

/* R300MachineAssembler__emitFetchRecord @ 0x19651c (640 bytes) */
int R300MachineAssembler__emitFetchRecord(assembler, inst)
  int *assembler;
  int inst;
{
  undefined4 registerIndex;
  code *emitSlotBFn;
  int slotA;
  int compilerRef;
  int slotB;
  int testResult;
  int operandRecord;
  bool moreLanes;
  int fetchKind;
  undefined4 fetchArg;
  undefined4 a4;
  undefined4 a3;
  uint a2;
  code *emitSlotAFn;
  int a1;
  uint loopIndex;
  
  a2 = 0;
  loopIndex = 0;
  do {
    operandRecord = IRInst__getOperandRecord(inst,0);
    if (*(char *)(loopIndex + operandRecord + 0x10) == '\x01') {
      a2 = a2 | 1 << (loopIndex & 0x3f);
    }
    moreLanes = loopIndex != 3;
    loopIndex = loopIndex + 1;
  } while (moreLanes);
  fetchKind = *(int *)(inst + 0x144);
  if ((fetchKind == 0x16) || (fetchKind == 0x17)) {
    emitSlotAFn = *(code **)(*assembler + 0xc4);
    a1 = assembler[0x25];
    fetchArg = Lane__remapValue(fetchKind,*(undefined4 *)(inst + 0x148));
    a4 = thunk_FUN_00134de8(*(undefined4 *)(assembler[3] + 0x6c4),inst);
    a3 = 1;
  }
  else if (fetchKind == 0x1b) {
    a3 = 1;
    emitSlotAFn = *(code **)(*assembler + 0xc4);
    a1 = assembler[0x25];
    fetchArg = *(undefined4 *)(inst + 0x148);
    testResult = CompileInput__lacksFlag0x200000(*(undefined4 *)(assembler[3] + 0x398),0);
    if (testResult == 0) {
      a3 = 3;
    }
    a4 = thunk_FUN_00134de8(*(undefined4 *)(assembler[3] + 0x6c4),inst);
  }
  else {
    if (fetchKind != 0x23) {
      emitSlotBFn = *(code **)(*assembler + 200);
      loopIndex = *(uint *)(inst + 0x148);
      slotB = assembler[0x26];
      registerIndex = thunk_FUN_00134de8(*(undefined4 *)(assembler[3] + 0x6c4),inst);
      (*emitSlotBFn)(assembler,slotB,loopIndex,1,registerIndex,(*(uint *)(inst + 0x13c) ^ 1) & 1);
      (**(code **)(*assembler + 0xcc))(assembler,assembler[0x26],a2);
      compilerRef = assembler[3];
      assembler[0x26] = assembler[0x26] + 1;
      if (*(int *)(*(int *)(compilerRef + 0x6c4) + 0x80) < (int)loopIndex) {
        *(uint *)(*(int *)(compilerRef + 0x6c4) + 0x80) = loopIndex;
        compilerRef = assembler[3];
      }
      *(uint *)(*(int *)(compilerRef + 0x6c4) + 0x88) =
           1 << (loopIndex & 0x3f) | *(uint *)(*(int *)(compilerRef + 0x6c4) + 0x88);
      slotA = assembler[0x25];
      goto checkSlotA;
    }
    emitSlotAFn = *(code **)(*assembler + 0xc4);
    a1 = assembler[0x25];
    fetchArg = *(undefined4 *)(inst + 0x148);
    a4 = thunk_FUN_00134de8(*(undefined4 *)(assembler[3] + 0x6c4),inst);
    a3 = 2;
  }
  (*emitSlotAFn)(assembler,a1,fetchArg,a3,a4,0);
  (**(code **)(*assembler + 0xd0))(assembler,assembler[0x25],a2);
  slotA = assembler[0x25] + 1;
  assembler[0x25] = slotA;
checkSlotA:
  if (slotA <= assembler[0x26]) {
    slotA = assembler[0x26];
  }
  assembler[0x1d] = slotA + -1;
  assembler[0x18] = slotA;
  return;
}

/* R300MachineAssembler__resolveSourceRegister @ 0x19679c (188 bytes) */
int R300MachineAssembler__resolveSourceRegister(this, inst, sourceIndex, compiler)
  undefined4 this;
  undefined4 inst;
  undefined4 sourceIndex;
  int compiler;
{
  int *operandVReg;
  int callResult;
  
  operandVReg = (int *)IRInst__getOperandSource(inst,sourceIndex);
  if (((((operandVReg[0x20] == 0) || (callResult = RegKind__flagBit0(operandVReg[0x26]), callResult == 0)) ||
       ((operandVReg[5] & 2U) != 0)) || (callResult = (**(code **)(*operandVReg + 0x50))(operandVReg), callResult != 0)) &&
     (callResult = (**(code **)(*operandVReg + 0x50))(operandVReg), callResult == 0)) {
    return;
  }
  thunk_FUN_00134de8(*(undefined4 *)(compiler + COMP_currentProgram),operandVReg);
  return;
}

/* R300MachineAssembler__setAluSourceSelectsAndModifiers @ 0x196858 (640 bytes) */
int R300MachineAssembler__setAluSourceSelectsAndModifiers(this, irInst, writeRgb, rgbSelects, unused1, writeAlpha, alphaSelects, unused2, singleSource)
  int this;
  int *irInst;
  int writeRgb;
  int rgbSelects;
  undefined4 unused1;
  int writeAlpha;
  int alphaSelects;
  undefined4 unused2;
  int singleSource;
{
  bool hasThirdSource;
  bool notFirstSource;
  undefined1 modifierBits;
  int callResult;
  uint *sourceFlags;
  int loopIndex;
  
  loopIndex = 1;
  hasThirdSource = singleSource == 0;
  sourceFlags = (uint *)(irInst + 0x2e);
  do {
    callResult = (**(code **)(*irInst + 0x14))(irInst);
    if (callResult < loopIndex) {
      return;
    }
    notFirstSource = loopIndex != 1;
    if (notFirstSource) {
      if (loopIndex == 2) {
        if (writeRgb != 0) {
          *(char *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2b) =
               (char)*(undefined4 *)(rgbSelects + 8);
        }
        if (writeAlpha != 0) {
          *(char *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3a) =
               (char)*(undefined4 *)(alphaSelects + 8);
        }
      }
      else if ((loopIndex == 3) && (hasThirdSource)) {
        if (writeRgb != 0) {
          *(char *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2c) =
               (char)*(undefined4 *)(rgbSelects + 0xc);
        }
        if (writeAlpha != 0) {
          *(char *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3b) =
               (char)*(undefined4 *)(alphaSelects + 0xc);
        }
      }
    }
    else {
      if (writeRgb != 0) {
        *(char *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2a) =
             (char)*(undefined4 *)(rgbSelects + 4);
      }
      if (writeAlpha != 0) {
        *(char *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x39) =
             (char)*(undefined4 *)(alphaSelects + 4);
      }
    }
    modifierBits = ((int (*)())packSourceModifier)(*sourceFlags & 1,*sourceFlags >> 1 & 1);
    if (writeAlpha != 0) {
      if (hasThirdSource) {
        if (!notFirstSource) goto storeThis;
        if (loopIndex == 2) {
          *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3d) = modifierBits
          ;
        }
        else if (loopIndex == 3) {
          *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3e) = modifierBits
          ;
        }
      }
      else if (loopIndex == 3) {
storeThis:
        *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x3c) = modifierBits;
      }
    }
    if (writeRgb != 0) {
      if (notFirstSource) {
        if (loopIndex == 2) {
          *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2e) = modifierBits
          ;
        }
        else if ((loopIndex == 3) && (hasThirdSource)) {
          *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2f) = modifierBits
          ;
        }
      }
      else {
        *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2d) = modifierBits;
      }
    }
    loopIndex = loopIndex + 1;
    sourceFlags = sourceFlags + 6;
  } while( true );
}

/* R300MachineAssembler__setRgbOpcode @ 0x196ad8 (644 bytes) */
int R300MachineAssembler__setRgbOpcode(this, hardwareOpcode, irOpcode, irInst)
  int this;
  int hardwareOpcode;
  int irOpcode;
  int irInst;
{
  int recordIndex;
  int recordTable;
  undefined1 savedModifier;
  int recordPtr;
  undefined1 rgbOpcode;
  int recordPtr2;
  
  rgbOpcode = (undefined1)hardwareOpcode;
  *(undefined4 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58)) = 3;
  if (hardwareOpcode != -1) goto storeThis;
  if (irOpcode == 0x31) {
loopSetRgbOpcode:
    rgbOpcode = 0;
    *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2b) = 0x15;
    *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2c) = 0x14;
    goto storeThis;
  }
  if (irOpcode < 0x32) {
    if (irOpcode != 0x13) {
      if (irOpcode == 0x25) {
loopSetRecordPtr:
        recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
        rgbOpcode = *(undefined1 *)(recordPtr + 0x2a);
        *(undefined1 *)(recordPtr + 0x2a) = *(undefined1 *)(recordPtr + 0x2b);
        recordPtr2 = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
        savedModifier = *(undefined1 *)(recordPtr + 0x2d);
        *(undefined1 *)(recordPtr2 + 0x2d) = *(undefined1 *)(recordPtr2 + 0x2e);
        recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
        *(undefined1 *)(recordPtr + 0x2b) = *(undefined1 *)(recordPtr + 0x2c);
        recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
        *(undefined1 *)(recordPtr + 0x2e) = *(undefined1 *)(recordPtr + 0x2f);
        *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2c) = rgbOpcode;
        *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2f) = savedModifier;
        if (irOpcode == 0x9d) {
          rgbOpcode = 7;
        }
        else {
          rgbOpcode = 8;
        }
        goto storeThis;
      }
      if (irOpcode != 0x12) goto setRgbOpcode;
loopSetRgbOpcode2:
      rgbOpcode = 0;
      recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
      *(undefined1 *)(recordPtr + 0x2c) = *(undefined1 *)(recordPtr + 0x2b);
      recordPtr = *(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58);
      *(undefined1 *)(recordPtr + 0x2f) = *(undefined1 *)(recordPtr + 0x2e);
      *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2b) = 0x15;
      *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2e) = 0;
      goto storeThis;
    }
  }
  else if (irOpcode != 0x36) {
    if (irOpcode < 0x37) {
      if (irOpcode == 0x34) goto loopSetRgbOpcode2;
    }
    else {
      if (irOpcode == 0x66) goto loopSetRgbOpcode;
      if (irOpcode == 0x9d) goto loopSetRecordPtr;
    }
setRgbOpcode:
    rgbOpcode = 0xff;
    goto storeThis;
  }
  rgbOpcode = 0;
  *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x2c) = 0x14;
storeThis:
  *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x31) = rgbOpcode;
  if (*(int *)(irInst + 0x120) != 0) {
    *(undefined1 *)(*(int *)(this + 0x60) * 0x48 + *(int *)(this + 0x58) + 0x33) = 1;
  }
  recordIndex = *(int *)(this + 0x60);
  recordTable = *(int *)(this + 0x58);
  rgbOpcode = psnOutputScaleCode(*(undefined4 *)(irInst + 0x124));
  *(undefined1 *)(recordIndex * 0x48 + recordTable + 0x32) = rgbOpcode;
  return;
}

/* R300MachineAssembler__create @ 0x196d5c (96 bytes) */
int R300MachineAssembler__create(unusedThis, compiler)
  undefined4 unusedThis;
  int compiler;
{
  undefined4 *allocation;
  undefined4 arena;
  
  arena = *(undefined4 *)(compiler + COMP_arenaB);
  allocation = (undefined4 *)Arena__alloc(arena,0xac);
  *allocation = arena;
  allocation[1] = &ptrTo_R300MachineAssembler__dtor_001eb6a0;
  allocation[7] = 0;
  return allocation + 1;
}

/* R300MachineAssembler__dtor_196dbc @ 0x196dbc (64 bytes) */
int R300MachineAssembler__dtor_196dbc(this)
  undefined4 *this;
{
  undefined *baseVtableBase1;
  
  baseVtableBase1 = ptrTo_R300MachineAssembler__vtable_001e914c;
  this[0x16] = 0;
  *this = &ptrTo_R300MachineAssembler__dtor_001eb6a0;
  this[0x17] = 0;
  *this = baseVtableBase1 + 8;
  return;
}

/* R300MachineAssembler__dtor @ 0x196dfc (64 bytes) */
int R300MachineAssembler__dtor(this)
  undefined4 *this;
{
  undefined *baseVtableBase1;
  
  baseVtableBase1 = ptrTo_R300MachineAssembler__vtable_001e914c;
  this[0x16] = 0;
  *this = &ptrTo_R300MachineAssembler__dtor_001eb6a0;
  this[0x17] = 0;
  *this = baseVtableBase1 + 8;
  return;
}

/* MachineAssembler__dtor_196e3c @ 0x196e3c (84 bytes) */
int MachineAssembler__dtor_196e3c(this)
  undefined4 *this;
{
  this[0x16] = 0;
  this[0x17] = 0;
  *this = &ptrTo_R300MachineAssembler__dtor_001eb6a0;
  *this = ptrTo_R300MachineAssembler__vtable_001e914c + 8;
  if (this == (undefined4 *)0x0) {
    return;
  }
  return Arena__free(this[-1],this + -1);
}

/* R300MachineAssembler__placeInstructionConstants @ 0x196e90 (872 bytes) */
int R300MachineAssembler__placeInstructionConstants(this, inst, constantAllocator)
  undefined4 this;
  int *inst;
  undefined4 constantAllocator;
{
  int sourceOperandCount2;
  int sourceOperandCount;
  int isConstantSource;
  int operandCount;
  int placed;
  int operandRecord;
  int operandIndex;
  uint sourceLaneWord;
  int opcode;
  int *inst1;
  undefined4 operandVReg;
  int *a0;
  int callResult;
  int *operandVReg2;
  undefined4 operandVReg3;
  int operandIndex2;
  uint readMask [3];
  
  opcode = *(int *)(inst[0x22] + 8);
  if ((((opcode == 0x9e) || (opcode == 0xa0)) || (opcode == 0x9f)) || (operandIndex2 = 1, opcode == 0xa1)) {
    operandRecord = IRInst__getOperandRecord(inst,0);
    if (((*(char *)(operandRecord + 0x10) == '\0') ||
        (operandRecord = IRInst__getOperandRecord(inst,0), *(char *)(operandRecord + 0x11) == '\0')) ||
       (operandRecord = IRInst__getOperandRecord(inst,0), *(char *)(operandRecord + 0x12) == '\0')) {
      operandVReg = IRInst__getOperandSource(inst,1);
      placed = ConstantSlots__tryAssignSingle(constantAllocator,operandVReg,0);
      if (placed == 0) {
        return 0;
      }
    }
    operandRecord = IRInst__getOperandRecord(inst,0);
    if (*(char *)(operandRecord + 0x13) == '\0') {
      operandVReg = IRInst__getOperandSource(inst,1);
      placed = ConstantSlots__tryAssignSingle(constantAllocator,operandVReg,1);
      if (placed == 0) {
        return 0;
      }
    }
  }
  else {
    for (; operandCount = (**(code **)(*inst + 0x14))(inst), operandIndex2 <= operandCount; operandIndex2 = operandIndex2 + 1) {
      a0 = (int *)IRInst__getOperandSource(inst,operandIndex2);
      callResult = (**(code **)(*a0 + 0x60))(a0);
      inst1 = inst;
      operandIndex = operandIndex2;
      if (callResult != 0) {
        operandVReg2 = (int *)IRInst__getOperandSource(a0,1);
        inst1 = a0;
        operandIndex = 1;
        a0 = operandVReg2;
      }
      operandIndex = IRInst__getOperandRecord(inst1,operandIndex);
      SelectWord__readMask(readMask,*(undefined4 *)(operandIndex + 0x10));
      sourceLaneWord = readMask[0];
      isConstantSource = (**(code **)(*a0 + 0x5c))(a0);
      if (isConstantSource == 0) {
        if ((a0[0x26] != 0x33) || (a0[0x4b] == 3)) {
          if ((sourceLaneWord & 0xffffff00) == 0) {
            if ((sourceLaneWord & 0xff) == 0) goto returnOneAfterLoop;
            placed = ConstantSlots__tryAddToRow(constantAllocator,a0,1);
          }
          else if ((sourceLaneWord & 0xff) == 0) {
            placed = ConstantSlots__tryAddToRow(constantAllocator,a0,0);
          }
          else {
            placed = ConstantSlots__tryAssignSourceToBothHalves(constantAllocator,a0,a0);
          }
joined_r0x00197160:
          if (placed == 0) {
            return 0;
          }
        }
      }
      else {
        if ((sourceLaneWord & 0xffffff00) != 0) {
          sourceOperandCount = (**(code **)(*a0 + 0x14))(a0);
          if (sourceOperandCount == 1) {
            operandVReg = IRInst__getOperandSource(a0,1);
            placed = ConstantSlots__tryAssignSingle(constantAllocator,operandVReg,0);
          }
          else {
            operandVReg = IRInst__getOperandSource(a0,1);
            operandVReg3 = IRInst__getOperandSource(a0,2);
            placed = ConstantSlots__tryAssignPair(constantAllocator,operandVReg,operandVReg3,0);
          }
          if (placed == 0) {
            return 0;
          }
        }
        if ((sourceLaneWord & 0xff) != 0) {
          sourceOperandCount2 = (**(code **)(*a0 + 0x14))(a0);
          if (sourceOperandCount2 == 1) {
            operandVReg = IRInst__getOperandSource(a0,1);
            placed = ConstantSlots__tryAssignSingle(constantAllocator,operandVReg,1);
          }
          else {
            operandVReg = IRInst__getOperandSource(a0,1);
            operandVReg3 = IRInst__getOperandSource(a0,2);
            placed = ConstantSlots__tryAssignPair(constantAllocator,operandVReg,operandVReg3,1);
          }
          goto joined_r0x00197160;
        }
      }
returnOneAfterLoop: ;
    }
  }
  return 1;
}

/* R300MachineAssembler__assembleBlock @ 0x1971f8 (1652 bytes) */
int R300MachineAssembler__assembleBlock(this, block, startOfShaderFlag)
  int *this;
  int block;
  int startOfShaderFlag;
{
  int predicate38;
  int predicate4c;
  int isLoadConst;
  int predicate5c;
  int isFetchInst3;
  int isFetchInst2;
  int clauseState;
  int isFetchInst;
  int isSourceConstant;
  int slotIndex;
  int compiler;
  uint *flagsPtr;
  bool aluClauseOpened;
  bool prevEndedAluClause;
  bool startsNewWord;
  bool groupHasFlag0x80;
  bool groupHasAlu;
  bool groupHasFetch;
  bool groupHasPresub;
  uint instFlags;
  int *cursorInst;
  int stateError;
  int *prevInst;
  int *src1Inst;
  int *groupInst;
  code *visitSlot;
  int lookaheadFlag;
  undefined1 packState [60];
  undefined4 firstLiteralValue [2];
  
  groupInst = *(int **)(block + 8);
  prevEndedAluClause = false;
  if (groupInst[2] == 0) {
    return;
  }
  do {
    stateError = (**(code **)(*this + 8))(this);
    if (stateError != 0) {
      Compiler__fail(this[3],5);
    }
    compiler = this[3];
    if (**(int **)(compiler + 0x6c4) == 0) {
      prevInst = (int *)Block__materializePendingMovs(this[4],block,groupInst,&lookaheadFlag);
      if ((prevInst == (int *)0x0) || (lookaheadFlag == 0)) {
        compiler = this[3];
      }
      else {
        compiler = this[3];
        groupInst = prevInst;
      }
    }
    compiler = IRInst__isCoalescableMov(groupInst,*(undefined4 *)(compiler + 0x6c4));
    prevInst = groupInst;
    if ((((compiler == 0) || (instFlags = groupInst[5], (instFlags & 4) != 0)) || ((int)instFlags < 0)) ||
       ((instFlags & 0x1000) != 0)) {
      PackState__reset(packState);
      if (groupInst == (int *)0x0) {
        groupHasFlag0x80 = false;
      }
      else {
        groupHasFlag0x80 = false;
        cursorInst = groupInst;
        do {
          instFlags = cursorInst[5];
          if ((instFlags & 1) != 0) {
            if ((instFlags & 0x80) != 0) {
              groupHasFlag0x80 = true;
            }
            if ((instFlags & 0x10000) == 0) {
              ((int (*)())R300MachineAssembler__placeInstructionConstants)(this,cursorInst,packState);
              instFlags = cursorInst[5];
            }
          }
          cursorInst = (int *)cursorInst[2];
        } while ((cursorInst != (int *)0x0) && ((instFlags & 4) != 0));
      }
      PackState__buildSlotTable(packState,this + 7);
      if (groupInst == (int *)0x0) {
loopSetCursorInst:
        cursorInst = (int *)groupInst[2];
      }
      else {
        aluClauseOpened = false;
        groupHasPresub = false;
        groupHasAlu = false;
        groupHasFetch = false;
        cursorInst = groupInst;
        do {
          instFlags = cursorInst[5];
          if ((instFlags & 1) != 0) {
            slotIndex = cursorInst[0x47];
            visitSlot = *(code **)(*this + 0x13c);
            IRInst__firstLiteralSourceValue(firstLiteralValue,cursorInst);
            (*visitSlot)(this,slotIndex,firstLiteralValue[0]);
            if ((cursorInst[5] & 0x10000U) == 0) {
              if ((cursorInst[5] & 2U) != 0) {
                src1Inst = (int *)IRInst__getOperandSource(cursorInst,1);
                isSourceConstant = (**(code **)(*src1Inst + 0x50))(src1Inst);
                if ((isSourceConstant != 0) &&
                   (isSourceConstant = IRInst__getOperandRecord(cursorInst,0), *(int *)(isSourceConstant + 0x10) == 0x1010100))
                goto setInstFlags;
              }
              isFetchInst = (**(code **)(*cursorInst + 0x28))(cursorInst);
              if (isFetchInst == 0) {
                if (!aluClauseOpened) {
                  aluClauseOpened = true;
                  (**(code **)(*this + 0xc0))(this);
                }
                if (this[0x23] == 0) {
                  *(undefined4 *)(*(int *)(this[3] + 0x6c4) + 0x3cc) = 1;
                  this[0x23] = 2;
                }
                else if (this[0x23] == 1) {
                  this[0x23] = 2;
                  (**(code **)(*this + 0x148))(this);
                }
                startsNewWord = !prevEndedAluClause;
                if (startsNewWord) {
                  groupHasAlu = true;
                  goto checkCursorInst;
                }
                groupHasAlu = true;
              }
              else {
                clauseState = this[0x23];
                if (clauseState == 0) {
                  this[0x23] = 1;
                  (**(code **)(*this + 0x134))(this);
                }
                else {
                  if (clauseState != 2) {
                    if ((clauseState != 1) || ((cursorInst[5] & 0x1000U) == 0)) goto setPrevEndedAluClause;
                    (**(code **)(*this + 0x148))(this);
                  }
                  this[0x23] = 1;
                  (**(code **)(*this + 0x134))(this);
                  (**(code **)(*this + 0x138))(this);
                }
setPrevEndedAluClause:
                prevEndedAluClause = false;
                groupHasFetch = true;
                startsNewWord = true;
checkCursorInst:
                if (*(int *)(cursorInst[0x22] + 8) == 0xb4) {
                  cursorInst[5] = cursorInst[5] | 0x1000;
                }
              }
              (**(code **)(*cursorInst + 0x1c))(cursorInst,this,0,this[3]);
              if (startsNewWord) {
                if ((((cursorInst[5] & 0x1000U) != 0) || (startOfShaderFlag != 0)) || ((cursorInst[5] & 2U) != 0)) {
                  (**(code **)(*this + 0x14c))(this);
                  isFetchInst2 = (**(code **)(*cursorInst + 0x28))(cursorInst);
                  if (isFetchInst2 == 0) {
                    prevEndedAluClause = true;
                    startOfShaderFlag = 0;
                    goto checkGroupHasFlag0x80;
                  }
                }
                prevEndedAluClause = false;
                startOfShaderFlag = 0;
              }
checkGroupHasFlag0x80:
              if (groupHasFlag0x80) {
                (**(code **)(*this + 0x114))(this);
              }
              if (this[6] != 0) {
                (**(code **)(*this + 0x140))(this);
              }
              (**(code **)(*cursorInst + 0x20))(cursorInst,this,0,this[3]);
              isFetchInst3 = (**(code **)(*cursorInst + 0x28))(cursorInst);
              if (isFetchInst3 != 0) {
                this[0x1a] = this[0x1a] + 1;
                (**(code **)(*this + 0x15c))(this);
                instFlags = cursorInst[5];
                goto setCursorInst;
              }
            }
            else {
              predicate5c = (**(code **)(*cursorInst + 0x5c))(cursorInst);
              if (predicate5c != 0) {
                groupHasPresub = true;
              }
              isLoadConst = (**(code **)(*cursorInst + 0x48))(cursorInst);
              if (isLoadConst != 0) {
                ((int (*)())R300MachineAssembler__callSlot65)(this,(uint)cursorInst,this[3]);
              }
              predicate4c = (**(code **)(*cursorInst + 0x4c))(cursorInst);
              if (predicate4c != 0) {
                ((int (*)())R300MachineAssembler__emitFetchRecord)(this,cursorInst);
              }
              predicate38 = (**(code **)(*cursorInst + 0x38))(cursorInst);
              if ((predicate38 != 0) && (this[0x23] == 1)) {
                (**(code **)(*this + 0x148))(this);
                instFlags = cursorInst[5];
                goto setCursorInst;
              }
            }
setInstFlags:
            instFlags = cursorInst[5];
          }
setCursorInst:
          cursorInst = (int *)cursorInst[2];
        } while ((cursorInst != (int *)0x0) && ((instFlags & 4) != 0));
        if (groupHasAlu) {
          (**(code **)(*this + 0x15c))(this);
          this[0x19] = this[0x19] + 1;
          cursorInst = (int *)groupInst[2];
        }
        else {
          if ((groupHasFetch) || (!groupHasPresub)) goto loopSetCursorInst;
          (**(code **)(*this + 0x110))(this);
          cursorInst = (int *)groupInst[2];
        }
      }
    }
    else {
      *(int *)(this[4] + 0xc) = *(int *)(this[4] + 0xc) + 1;
      cursorInst = (int *)groupInst[2];
    }
    do {
      groupInst = cursorInst;
      flagsPtr = (uint *)(prevInst + 5);
      if ((int *)groupInst[2] == (int *)0x0) {
        return;
      }
      cursorInst = (int *)groupInst[2];
      prevInst = groupInst;
    } while ((*flagsPtr & 4) != 0);
  } while( true );
}

/* R300MachineAssembler__classifyAluOperation @ 0x19786c (672 bytes) */
int R300MachineAssembler__classifyAluOperation(this, rgbLaneBytes, alphaLaneBytes, irInst, rgbHardwareOpcodeOut, alphaHardwareOpcodeOut)
  int *this;
  undefined4 *rgbLaneBytes;
  undefined4 *alphaLaneBytes;
  int irInst;
  undefined4 *rgbHardwareOpcodeOut;
  undefined4 *alphaHardwareOpcodeOut;
{
  undefined4 alphaHardwareOpcode;
  undefined4 opcodeInfo;
  char laneW;
  char laneY;
  undefined4 rgbHardwareOpcode;
  uint classFlags;
  undefined1 laneEnableByte;
  char laneZ;
  undefined4 opcodeClass;
  int irOpcode;
  
  *alphaLaneBytes = 0;
  alphaLaneBytes[1] = 0;
  *rgbLaneBytes = 0;
  rgbLaneBytes[1] = 0;
  irOpcode = *(int *)(*(int *)(irInst + 0x88) + 8);
  if (irOpcode == 0x35) {
    IROperand__setModifierBits(irInst + 0xbc,1,*(uint *)(irInst + 0xd0) & 1 ^ 1);
    opcodeInfo = Opcode__getInfo(0x34);
    irOpcode = 0x34;
    *(undefined4 *)(irInst + 0x88) = opcodeInfo;
  }
  opcodeClass = *(undefined4 *)(ptrTo_KhanPsOpcodeTraits_001e913c + irOpcode * 0x38 + 0x34);
  rgbHardwareOpcode = ((int (*)())opcodeInfoRgbHwOpcode)(this[0x29],irOpcode);
  *rgbHardwareOpcodeOut = rgbHardwareOpcode;
  alphaHardwareOpcode = ((int (*)())opcodeInfoAlphaHwOpcode)(this[0x29],irOpcode);
  *alphaHardwareOpcodeOut = alphaHardwareOpcode;
  irOpcode = IRInst__getOperandRecord(irInst,0);
  this[0x28] = *(int *)(irOpcode + 0x10);
  switch(opcodeClass) {
  case 0:
    if (*(char *)(this + 0x28) == '\0') {
      laneY = *(char *)((int)this + 0xa1);
      laneZ = *(char *)((int)this + 0xa2);
loopSetClassFlags:
      classFlags = 1;
    }
    else {
      laneY = *(char *)((int)this + 0xa1);
      if (laneY == '\0') {
        laneZ = *(char *)((int)this + 0xa2);
        goto loopSetClassFlags;
      }
      laneZ = *(char *)((int)this + 0xa2);
      classFlags = 0;
      if (laneZ == '\0') goto loopSetClassFlags;
    }
    laneW = *(char *)((int)this + 0xa3);
    if (laneW == '\0') {
      classFlags = classFlags | 2;
    }
    if (*(char *)(this + 0x28) == '\0') {
      laneEnableByte = 0xff;
    }
    else {
      laneEnableByte = 0;
    }
    *(undefined1 *)rgbLaneBytes = laneEnableByte;
    laneEnableByte = 0xff;
    if (laneY != '\0') {
      laneEnableByte = 0;
    }
    *(undefined1 *)((int)rgbLaneBytes + 1) = laneEnableByte;
    laneEnableByte = 0xff;
    if (laneZ != '\0') {
      laneEnableByte = 0;
    }
    *(undefined1 *)((int)rgbLaneBytes + 2) = laneEnableByte;
    laneEnableByte = 0xff;
    if (laneW != '\0') {
      laneEnableByte = 0;
    }
    goto storeAlphaLaneBytes;
  case 1:
    classFlags = 5;
    if (*(char *)((int)this + 0xa3) == '\0') {
      classFlags = 7;
      *alphaHardwareOpcodeOut = 1;
    }
    *(undefined1 *)((int)rgbLaneBytes + 6) = 0xff;
    *(undefined1 *)((int)rgbLaneBytes + 1) = 0xff;
    *(undefined1 *)rgbLaneBytes = 0xff;
    break;
  case 2:
    classFlags = 1;
    if (*(char *)((int)this + 0xa3) == '\0') {
      classFlags = 3;
      *alphaHardwareOpcodeOut = 1;
    }
    *(undefined1 *)((int)rgbLaneBytes + 2) = 0xff;
    *(undefined1 *)rgbLaneBytes = 0xff;
    *(undefined1 *)((int)rgbLaneBytes + 1) = 0xff;
    break;
  case 3:
    classFlags = 3;
    goto storeAlphaHardwareOpcodeOut;
  default:
    classFlags = 0;
    break;
  case 5:
    if (((*(char *)(this + 0x28) == '\0') || (*(char *)((int)this + 0xa1) == '\0')) ||
       (classFlags = 2, *(char *)((int)this + 0xa2) == '\0')) {
      *rgbHardwareOpcodeOut = 10;
      (**(code **)(*this + 0x150))(this,10);
      classFlags = 0xb;
    }
    laneEnableByte = 0xff;
storeAlphaLaneBytes:
    *(undefined1 *)((int)alphaLaneBytes + 3) = laneEnableByte;
    break;
  case 8:
    classFlags = 0x13;
storeAlphaHardwareOpcodeOut:
    *alphaHardwareOpcodeOut = 1;
    *(undefined1 *)((int)alphaLaneBytes + 3) = 0xff;
    *(undefined1 *)((int)rgbLaneBytes + 2) = 0xff;
    *(undefined1 *)rgbLaneBytes = 0xff;
    *(undefined1 *)((int)rgbLaneBytes + 1) = 0xff;
  }
  return classFlags;
}


/* issue: auto-generated aliases bridging data.s/code.s references (written
 * without a leading underscore, matching the raw stock-binary symbol name)
 * against the real compiled C symbols (gcc adds one underscore automatically).
 * Needed because ld64 (required for this PPC binary's size - stock ld breaks on
 * large PPC links) does not silently reconcile this the way stock ld did. */
asm(".globl R300MachineAssembler__vslot12_assembleNodeAndMarkChildren");
asm(".set R300MachineAssembler__vslot12_assembleNodeAndMarkChildren, _R300MachineAssembler__vslot12_assembleNodeAndMarkChildren");
asm(".globl R300MachineAssembler__vslot6_noOp");
asm(".set R300MachineAssembler__vslot6_noOp, _R300MachineAssembler__vslot6_noOp");
asm(".globl R300MachineAssembler__vslot8_returnsTrue");
asm(".set R300MachineAssembler__vslot8_returnsTrue, _R300MachineAssembler__vslot8_returnsTrue");
asm(".globl R300MachineAssembler__vslot3_noOp");
asm(".set R300MachineAssembler__vslot3_noOp, _R300MachineAssembler__vslot3_noOp");
asm(".globl R300MachineAssembler__vslot9_getRecordBufferWords");
asm(".set R300MachineAssembler__vslot9_getRecordBufferWords, _R300MachineAssembler__vslot9_getRecordBufferWords");
asm(".globl psnLiteralAddressFromRegisterWord");
asm(".set psnLiteralAddressFromRegisterWord, _psnLiteralAddressFromRegisterWord");
asm(".globl R300MachineAssembler__vslot65_declareNodeRegisters");
asm(".set R300MachineAssembler__vslot65_declareNodeRegisters, _R300MachineAssembler__vslot65_declareNodeRegisters");
asm(".globl R300MachineAssembler__vslot2_exceedsInstructionLimit");
asm(".set R300MachineAssembler__vslot2_exceedsInstructionLimit, _R300MachineAssembler__vslot2_exceedsInstructionLimit");
asm(".globl R300MachineAssembler__vslot38_returnsFalse");
asm(".set R300MachineAssembler__vslot38_returnsFalse, _R300MachineAssembler__vslot38_returnsFalse");
asm(".globl R300MachineAssembler__vslot36_noOp");
asm(".set R300MachineAssembler__vslot36_noOp, _R300MachineAssembler__vslot36_noOp");
asm(".globl R300MachineAssembler__vslot39_noOp");
asm(".set R300MachineAssembler__vslot39_noOp, _R300MachineAssembler__vslot39_noOp");
asm(".globl R300MachineAssembler__vslot40_noOp");
asm(".set R300MachineAssembler__vslot40_noOp, _R300MachineAssembler__vslot40_noOp");
asm(".globl R300MachineAssembler__vslot41_noOp");
asm(".set R300MachineAssembler__vslot41_noOp, _R300MachineAssembler__vslot41_noOp");
asm(".globl R300MachineAssembler__vslot42_noOp");
asm(".set R300MachineAssembler__vslot42_noOp, _R300MachineAssembler__vslot42_noOp");
asm(".globl R300MachineAssembler__vslot29_noOp");
asm(".set R300MachineAssembler__vslot29_noOp, _R300MachineAssembler__vslot29_noOp");
asm(".globl R300MachineAssembler__vslot43_noOp");
asm(".set R300MachineAssembler__vslot43_noOp, _R300MachineAssembler__vslot43_noOp");
asm(".globl R300MachineAssembler__vslot44_noOp");
asm(".set R300MachineAssembler__vslot44_noOp, _R300MachineAssembler__vslot44_noOp");
asm(".globl R300MachineAssembler__callSlot14");
asm(".set R300MachineAssembler__callSlot14, _R300MachineAssembler__callSlot14");
asm(".globl R300MachineAssembler__vslot16_noOp");
asm(".set R300MachineAssembler__vslot16_noOp, _R300MachineAssembler__vslot16_noOp");
asm(".globl R300MachineAssembler__vslot19_noOp");
asm(".set R300MachineAssembler__vslot19_noOp, _R300MachineAssembler__vslot19_noOp");
asm(".globl R300MachineAssembler__vslot20_noOp");
asm(".set R300MachineAssembler__vslot20_noOp, _R300MachineAssembler__vslot20_noOp");
asm(".globl R300MachineAssembler__vslot21_noOp");
asm(".set R300MachineAssembler__vslot21_noOp, _R300MachineAssembler__vslot21_noOp");
asm(".globl R300MachineAssembler__vslot22_noOp");
asm(".set R300MachineAssembler__vslot22_noOp, _R300MachineAssembler__vslot22_noOp");
asm(".globl R300MachineAssembler__initNopAluRecord");
asm(".set R300MachineAssembler__initNopAluRecord, _R300MachineAssembler__initNopAluRecord");
asm(".globl R300MachineAssembler__setRsColorFields");
asm(".set R300MachineAssembler__setRsColorFields, _R300MachineAssembler__setRsColorFields");
asm(".globl R300MachineAssembler__setRsTexCoordFields");
asm(".set R300MachineAssembler__setRsTexCoordFields, _R300MachineAssembler__setRsTexCoordFields");
asm(".globl R300MachineAssembler__rgbSelectForSrcpSwizzle");
asm(".set R300MachineAssembler__rgbSelectForSrcpSwizzle, _R300MachineAssembler__rgbSelectForSrcpSwizzle");
asm(".globl R300MachineAssembler__alphaSelectForSrcpComponent");
asm(".set R300MachineAssembler__alphaSelectForSrcpComponent, _R300MachineAssembler__alphaSelectForSrcpComponent");
asm(".globl R300MachineAssembler__rgbSelectForAlphaSource");
asm(".set R300MachineAssembler__rgbSelectForAlphaSource, _R300MachineAssembler__rgbSelectForAlphaSource");
asm(".globl R300MachineAssembler__rgbSelectForSourceSwizzle");
asm(".set R300MachineAssembler__rgbSelectForSourceSwizzle, _R300MachineAssembler__rgbSelectForSourceSwizzle");
asm(".globl R300MachineAssembler__alphaSelectForAlphaSource");
asm(".set R300MachineAssembler__alphaSelectForAlphaSource, _R300MachineAssembler__alphaSelectForAlphaSource");
asm(".globl R300MachineAssembler__alphaSelectForColorComponent");
asm(".set R300MachineAssembler__alphaSelectForColorComponent, _R300MachineAssembler__alphaSelectForColorComponent");
asm(".globl R300MachineAssembler__setAluSourceAddresses");
asm(".set R300MachineAssembler__setAluSourceAddresses, _R300MachineAssembler__setAluSourceAddresses");
asm(".globl R300MachineAssembler__setAlphaOpcode");
asm(".set R300MachineAssembler__setAlphaOpcode, _R300MachineAssembler__setAlphaOpcode");
asm(".globl R300MachineAssembler__setAlphaTempWriteEnable");
asm(".set R300MachineAssembler__setAlphaTempWriteEnable, _R300MachineAssembler__setAlphaTempWriteEnable");
asm(".globl R300MachineAssembler__closeTextureIndirectionLevel");
asm(".set R300MachineAssembler__closeTextureIndirectionLevel, _R300MachineAssembler__closeTextureIndirectionLevel");
asm(".globl R300MachineAssembler__writeHeaderRecord");
asm(".set R300MachineAssembler__writeHeaderRecord, _R300MachineAssembler__writeHeaderRecord");
asm(".globl R300MachineAssembler__beginNextRecord");
asm(".set R300MachineAssembler__beginNextRecord, _R300MachineAssembler__beginNextRecord");
asm(".globl R300MachineAssembler__vslot4_finishProgram");
asm(".set R300MachineAssembler__vslot4_finishProgram, _R300MachineAssembler__vslot4_finishProgram");
asm(".globl R300MachineAssembler__assembleAsOpcodeInfo31");
asm(".set R300MachineAssembler__assembleAsOpcodeInfo31, _R300MachineAssembler__assembleAsOpcodeInfo31");
asm(".globl R300MachineAssembler__vslot5_beginProgram");
asm(".set R300MachineAssembler__vslot5_beginProgram, _R300MachineAssembler__vslot5_beginProgram");
asm(".globl R300MachineAssembler__noteFetchTextureUnit");
asm(".set R300MachineAssembler__noteFetchTextureUnit, _R300MachineAssembler__noteFetchTextureUnit");
asm(".globl R300MachineAssembler__resolveSourceRegister");
asm(".set R300MachineAssembler__resolveSourceRegister, _R300MachineAssembler__resolveSourceRegister");
asm(".globl R300MachineAssembler__setAluSourceSelectsAndModifiers");
asm(".set R300MachineAssembler__setAluSourceSelectsAndModifiers, _R300MachineAssembler__setAluSourceSelectsAndModifiers");
asm(".globl R300MachineAssembler__setRgbOpcode");
asm(".set R300MachineAssembler__setRgbOpcode, _R300MachineAssembler__setRgbOpcode");
asm(".globl R300MachineAssembler__create");
asm(".set R300MachineAssembler__create, _R300MachineAssembler__create");
asm(".globl R300MachineAssembler__dtor");
asm(".set R300MachineAssembler__dtor, _R300MachineAssembler__dtor");
asm(".globl MachineAssembler__dtor_196e3c");
asm(".set MachineAssembler__dtor_196e3c, _MachineAssembler__dtor_196e3c");
asm(".globl R300MachineAssembler__assembleBlock");
asm(".set R300MachineAssembler__assembleBlock, _R300MachineAssembler__assembleBlock");
