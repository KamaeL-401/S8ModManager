
int FUN_14175c120(byte param_1,longlong *param_2)

{
  byte bVar1;
  char cVar2;
  longlong lVar3;
  int iVar4;
  int iVar5;
  
  if (((byte)(param_1 - 1) < 5) && (param_2 != (longlong *)0x0)) {
    cVar2 = (**(code **)(*param_2 + 0x48))(param_2);
    if (cVar2 != '\0') {
      bVar1 = *(byte *)((ulonglong)param_1 + 0xa9 + (longlong)param_2);
      lVar3 = FUN_140685840();
      iVar5 = *(int *)(lVar3 + 0x2c9c);
      lVar3 = FUN_140685840();
      if (iVar5 < (int)(uint)bVar1) {
        iVar5 = *(int *)(lVar3 + 0x2c98);
      }
      else {
        iVar5 = *(int *)(lVar3 + 0x2c9c);
      }
      lVar3 = FUN_140685840();
      iVar4 = *(int *)(lVar3 + 0x2ca0) + (uint)bVar1;
      if (iVar4 <= iVar5) {
        iVar5 = iVar4;
      }
      return iVar5;
    }
  }
  return 0;
}

