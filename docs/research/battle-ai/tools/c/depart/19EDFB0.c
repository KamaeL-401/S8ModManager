
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419edfb0(longlong param_1,longlong param_2)

{
  char cVar1;
  short *psVar2;
  undefined8 uVar3;
  longlong lVar4;
  
  psVar2 = _DAT_142c0a268;
  if (param_2 == 0) {
    return;
  }
  if (*(int *)(param_2 + 0x88) != 1) {
    lVar4 = *(longlong *)(*(longlong *)(param_1 + 0x8e8) + 0x1a8);
    if (lVar4 != 0) {
      (**(code **)(**(longlong **)(lVar4 + 0x1d0) + 0x240))();
      if ((psVar2 == (short *)0x0) || (*psVar2 == 0)) {
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
      (**(code **)(**(longlong **)(lVar4 + 0x1d0) + 0x108))(*(longlong **)(lVar4 + 0x1d0),uVar3);
    }
    return;
  }
  lVar4 = param_1 + 600;
  if (*(uint *)(param_1 + 0x250) < 10) {
    lVar4 = lVar4 + (ulonglong)*(uint *)(param_1 + 0x250) * 0x48;
  }
  if ((*(longlong **)(lVar4 + 0x30) == (longlong *)0x0) ||
     (cVar1 = (**(code **)(**(longlong **)(lVar4 + 0x30) + 0x48))(), cVar1 == '\0')) {
    FUN_141720240(&DAT_142c64650);
    uVar3 = 0xeb08;
  }
  else {
    if ((*(longlong **)(lVar4 + 0x60) != (longlong *)0x0) &&
       (cVar1 = (**(code **)(**(longlong **)(lVar4 + 0x60) + 0x48))(), psVar2 = _DAT_142c0a268,
       cVar1 != '\0')) goto LAB_1419ee068;
    FUN_141720240(&DAT_142c64650);
    uVar3 = 0xeb0e;
  }
  psVar2 = (short *)FUN_14171cec0(&DAT_142c64650,uVar3);
LAB_1419ee068:
  FUN_141693ef0(*(undefined8 *)(param_1 + 0x8e8),psVar2);
  return;
}

