
void FUN_141713fa0(short *param_1)

{
  short sVar1;
  short *psVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  FUN_140014c70();
  uVar5 = 0;
  if (param_1 != (short *)0x0) {
    sVar1 = *param_1;
    psVar2 = param_1;
    while (sVar1 != 0) {
      psVar2 = psVar2 + 1;
      uVar5 = uVar5 + 1;
      sVar1 = *psVar2;
    }
  }
  FUN_140014c70();
  uVar3 = 0;
  psVar2 = (short *)&UNK_1420828d0;
  do {
    psVar2 = psVar2 + 1;
    uVar3 = uVar3 + 1;
  } while (*psVar2 != 0);
  uVar4 = 0x1000;
  if ((int)uVar3 < 0x1001) {
    uVar4 = uVar3;
  }
  FUN_14124e060(param_1 + uVar5,&UNK_1420828d0,(ulonglong)uVar4 * 2);
  param_1[uVar4 + uVar5] = 0;
  return;
}

