
void FUN_1419f07f0(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  code *pcVar2;
  undefined1 auStackX_10 [8];
  undefined4 auStackX_18 [4];
  
  if ((param_2 != 0) && (*(int *)(param_2 + 0x88) == 2)) {
    plVar1 = *(longlong **)(param_1 + 0x1e8);
    auStackX_18[0] = 0;
    auStackX_10[0] = 2;
    if (plVar1 == (longlong *)0x0) {
      FUN_141227b58();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    (**(code **)(*plVar1 + 0x10))(plVar1,auStackX_10,auStackX_18);
  }
  return;
}

