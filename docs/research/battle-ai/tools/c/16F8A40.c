
longlong f_16F8A40(longlong param_1)

{
  ushort uVar1;
  uint7 uVar2;
  
  uVar1 = *(short *)(param_1 + 8) - 1;
  uVar2 = (uint7)(byte)(uVar1 >> 8);
  if (((uVar1 < 0x1450) && (*(short *)(param_1 + 0x34) != 0)) &&
     (*(longlong *)(param_1 + 0x10) != 0)) {
    return CONCAT71(uVar2,1);
  }
  return (ulonglong)uVar2 << 8;
}

