
ulonglong FUN_141711d40(longlong *param_1,char param_2)

{
  char cVar1;
  ushort uVar2;
  uint uVar3;
  ulonglong uVar4;
  
  uVar4 = (**(code **)(*param_1 + 0x48))();
  if ((char)uVar4 != '\0') {
    cVar1 = (**(code **)(*param_1 + 0x48))(param_1);
    if (((cVar1 == '\0') || (uVar2 = (short)param_1[1] - 0xdb, uVar4 = (ulonglong)uVar2, 2 < uVar2))
       || (param_2 != '\0')) {
      uVar3 = *(byte *)((longlong)param_1 + 0xe) - 1;
      uVar4 = (ulonglong)uVar3;
      if (((byte)uVar3 < 0x17) || (0x1a < *(byte *)((longlong)param_1 + 0xe))) {
        return CONCAT71((uint7)(uint3)(uVar3 >> 8),1);
      }
    }
  }
  return uVar4 & 0xffffffffffffff00;
}

