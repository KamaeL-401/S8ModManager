
void FUN_141ef55a0(longlong param_1,int param_2)

{
  longlong *plVar1;
  code *pcVar2;
  longlong *plVar3;
  longlong lVar4;
  int aiStackX_10 [2];
  
  plVar1 = *(longlong **)(param_1 + 8);
  plVar3 = (longlong *)*plVar1;
  if (plVar3 != plVar1) {
    do {
      if ((int)plVar3[2] == param_2) break;
      plVar3 = (longlong *)*plVar3;
    } while (plVar3 != plVar1);
    if (plVar3 != plVar1) {
      return;
    }
  }
  plVar3 = (longlong *)plVar1[1];
  aiStackX_10[0] = param_2;
  lVar4 = FUN_14013f840(param_1,plVar1,plVar3,aiStackX_10);
  if (*(longlong *)(param_1 + 0x10) != 0xaaaaaaaaaaaaaa9) {
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + 1;
    plVar1[1] = lVar4;
    *plVar3 = lVar4;
    return;
  }
  FUN_141227b78(&UNK_142575aa0);
  pcVar2 = (code *)swi(3);
  (*pcVar2)();
  return;
}

