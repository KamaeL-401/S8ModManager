
ulonglong FUN_14179cd10(longlong *param_1,byte param_2)

{
  uint uVar1;
  ulonglong in_RAX;
  longlong lVar2;
  byte bVar3;
  
  if (param_1 != (longlong *)0x0) {
    in_RAX = (**(code **)(*param_1 + 0x48))();
    if ((char)in_RAX != '\0') {
      if ((byte)(param_2 - 1) < 5) {
        bVar3 = *(byte *)((ulonglong)param_2 + 0xa9 + (longlong)param_1);
      }
      else {
        bVar3 = 0;
      }
      lVar2 = FUN_140685840();
      uVar1 = *(uint *)(lVar2 + 0x2c9c);
      lVar2 = FUN_140685840();
      in_RAX = 0;
      if (((int)uVar1 <= (int)(uint)bVar3) &&
         ((bVar3 == uVar1 || (*(int *)(lVar2 + 0x2c98) <= (int)(uint)bVar3)))) {
        return 1;
      }
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

