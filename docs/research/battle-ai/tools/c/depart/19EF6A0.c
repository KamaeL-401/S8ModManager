
void FUN_1419ef6a0(longlong param_1)

{
  longlong *plVar1;
  undefined1 auStackX_8 [8];
  undefined4 auStackX_10 [6];
  
  plVar1 = *(longlong **)(param_1 + 0x1e8);
  if (plVar1 != (longlong *)0x0) {
    auStackX_10[0] = 0;
    auStackX_8[0] = 2;
    (**(code **)(*plVar1 + 0x10))(plVar1,auStackX_8,auStackX_10);
  }
  return;
}

