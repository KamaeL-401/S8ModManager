
ulonglong FUN_1417115c0(longlong *param_1)

{
  char cVar1;
  ushort uVar2;
  ulonglong uVar3;
  
  uVar3 = (**(code **)(*param_1 + 0x48))();
  if ((char)uVar3 != '\0') {
    cVar1 = (**(code **)(*param_1 + 0x48))(param_1);
    if ((cVar1 == '\0') || (uVar2 = (short)param_1[1] - 0xdb, uVar3 = (ulonglong)uVar2, 2 < uVar2))
    {
      uVar2 = (short)param_1[1] - 1;
      uVar3 = (ulonglong)uVar2;
      if (uVar2 < 300) {
        return CONCAT71((uint7)(byte)(uVar2 >> 8),1);
      }
    }
  }
  return uVar3 & 0xffffffffffffff00;
}

