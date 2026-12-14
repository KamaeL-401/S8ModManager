
ulonglong FUN_1417124c0(longlong *param_1)

{
  ushort uVar1;
  ulonglong uVar2;
  
  uVar2 = (**(code **)(*param_1 + 0x48))();
  if ((char)uVar2 != '\0') {
    uVar1 = (short)param_1[1] - 0xdb;
    uVar2 = (ulonglong)uVar1;
    if (uVar1 < 3) {
      return CONCAT71((uint7)(byte)(uVar1 >> 8),1);
    }
  }
  return uVar2 & 0xffffffffffffff00;
}

