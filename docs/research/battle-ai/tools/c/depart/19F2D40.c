
void FUN_1419f2d40(longlong param_1,longlong param_2)

{
  int iVar1;
  code *pcVar2;
  longlong *plVar3;
  undefined1 auStackX_10 [8];
  undefined4 auStackX_18 [4];
  
  if (param_2 != 0) {
    iVar1 = *(int *)(param_2 + 0x88);
    if (iVar1 == 1) {
      plVar3 = *(longlong **)(param_1 + 0x228);
      auStackX_10[0] = 0;
      if (plVar3 == (longlong *)0x0) {
        FUN_141227b58();
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
    }
    else {
      if (iVar1 != 2) {
        if (iVar1 != 4) {
          return;
        }
        plVar3 = *(longlong **)(param_1 + 0x1e8);
        auStackX_18[0] = 0;
        auStackX_10[0] = 2;
        if (plVar3 != (longlong *)0x0) {
          (**(code **)(*plVar3 + 0x10))(plVar3,auStackX_10,auStackX_18);
          return;
        }
        FUN_141227b58();
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
      plVar3 = *(longlong **)(param_1 + 0x228);
      auStackX_10[0] = 1;
      if (plVar3 == (longlong *)0x0) {
        FUN_141227b58();
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
    }
    (**(code **)(*plVar3 + 0x10))(plVar3,auStackX_10);
    func_0x00014061b4d0(*(undefined8 *)(param_1 + 0x230),*(undefined8 *)(param_1 + 0x238));
  }
  return;
}

