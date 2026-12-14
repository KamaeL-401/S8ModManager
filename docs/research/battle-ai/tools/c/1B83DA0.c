
void FUN_141b83da0(longlong param_1,byte param_2,short param_3)

{
  longlong lVar1;
  short sVar2;
  uint uVar3;
  longlong lVar4;
  
  uVar3 = 0;
  if (param_2 != 0) {
    lVar4 = 0;
    do {
      if (2 < uVar3) break;
      lVar1 = (longlong)(int)(*(int *)(param_1 + 0x5150) + uVar3);
      sVar2 = *(short *)(param_1 + 0x1b2 + lVar1 * 0x50);
      if (-1 < sVar2) {
        sVar2 = *(short *)(param_1 + 0x1b2 + lVar1 * 0x50);
      }
      uVar3 = uVar3 + 1;
      lVar1 = param_3 + lVar4;
      lVar4 = lVar4 + 0x14;
      *(int *)(param_1 + 0x53c8 + lVar1 * 4) = (int)sVar2;
    } while ((int)uVar3 < (int)(uint)param_2);
  }
  *(uint *)(param_1 + 0x54bc) = param_2 + 1 + *(int *)(param_1 + 0x5150);
  return;
}

