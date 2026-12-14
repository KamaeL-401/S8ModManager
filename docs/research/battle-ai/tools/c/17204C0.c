
undefined2 * FUN_1417204c0(undefined2 *param_1,short *param_2,ulonglong param_3)

{
  short sVar1;
  short *psVar2;
  uint uVar3;
  longlong lVar4;
  uint uVar5;
  
  FUN_140014c70();
  uVar3 = 0;
  uVar5 = 0;
  if (param_2 != (short *)0x0) {
    sVar1 = *param_2;
    psVar2 = param_2;
    while (sVar1 != 0) {
      psVar2 = psVar2 + 1;
      uVar5 = uVar5 + 1;
      sVar1 = *psVar2;
    }
  }
  if ((ulonglong)uVar5 + 1 <= param_3) {
    param_3 = (ulonglong)uVar5 + 1;
  }
  if (param_3 != 0) {
    lVar4 = (longlong)param_2 - (longlong)param_1;
    do {
      uVar3 = uVar3 + 1;
      *param_1 = *(undefined2 *)(lVar4 + (longlong)param_1);
      param_1 = param_1 + 1;
    } while (uVar3 < param_3);
  }
  return param_1;
}

