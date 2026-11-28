
void FUN_1419f1320(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  longlong lStackX_8;
  
  lStackX_8 = FUN_141d15440(param_1 + 0x140,2);
  if (lStackX_8 == 0) {
    lStackX_8 = func_0x000141d15980(param_1 + 0x140);
  }
  plVar1 = *(longlong **)(param_2 + 8);
  if (*(longlong **)(param_2 + 0x10) != plVar1) {
    *plVar1 = lStackX_8;
    *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    return;
  }
  FUN_140033f50(param_2,plVar1,&lStackX_8);
  return;
}

