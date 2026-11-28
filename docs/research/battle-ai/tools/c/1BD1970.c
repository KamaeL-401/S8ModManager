
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd1970(longlong param_1)

{
  longlong *plVar1;
  longlong alStackX_8 [4];
  
  _DAT_142efd540 = 0;
  plVar1 = *(longlong **)(param_1 + 0x48);
  if (plVar1 != (longlong *)0x0) {
    alStackX_8[0] = param_1;
    (**(code **)(*plVar1 + 0x10))(plVar1,alStackX_8);
  }
  return;
}

