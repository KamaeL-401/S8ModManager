
void FUN_1419ee090(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  undefined1 auStackX_10 [8];
  undefined4 auStackX_18 [4];
  
  if (param_2 != 0) {
    if (*(int *)(param_2 + 0x88) == 1) {
      plVar1 = *(longlong **)(param_1 + 0x988);
      if (plVar1 == (longlong *)0x0) {
        return;
      }
      auStackX_10[0] = 6;
    }
    else {
      if (*(int *)(param_2 + 0x88) != 2) {
        return;
      }
      plVar1 = *(longlong **)(param_1 + 0x988);
      if (plVar1 == (longlong *)0x0) {
        return;
      }
      auStackX_10[0] = 7;
    }
    auStackX_18[0] = 0;
    (**(code **)(*plVar1 + 0x10))(plVar1,auStackX_10,auStackX_18);
  }
  return;
}

