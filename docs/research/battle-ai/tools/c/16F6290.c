
void FUN_1416f6290(longlong param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  
  bVar2 = *(byte *)(param_1 + 0xee);
  bVar1 = FUN_1416f6330();
  iVar3 = param_2 + (uint)bVar2;
  bVar2 = (byte)iVar3;
  if (0 < param_2) {
    if ((int)(uint)bVar1 <= iVar3) {
      bVar2 = bVar1;
    }
    bVar1 = FUN_1416f6330(param_1);
    if (bVar1 < bVar2) {
      bVar2 = bVar1;
    }
    *(byte *)(param_1 + 0xee) = bVar2;
    return;
  }
  if (iVar3 < 1) {
    bVar2 = 0;
  }
  if (bVar1 < bVar2) {
    bVar2 = bVar1;
  }
  *(byte *)(param_1 + 0xee) = bVar2;
  return;
}

