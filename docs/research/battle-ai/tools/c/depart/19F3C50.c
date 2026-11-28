
void FUN_1419f3c50(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lStackX_8;
  
  param_1 = param_1 + 0x140;
  lStackX_8 = FUN_141d15440(param_1,1);
  if (lStackX_8 == 0) {
    lStackX_8 = func_0x000141d15980(param_1);
  }
  plVar1 = *(longlong **)(param_2 + 8);
  if (*(longlong **)(param_2 + 0x10) == plVar1) {
    FUN_140033f50(param_2,plVar1,&lStackX_8);
  }
  else {
    *plVar1 = lStackX_8;
    *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
  }
  plVar1 = *(longlong **)(param_2 + 8);
  lVar2 = FUN_141d15440(param_1,2);
  if (lVar2 == 0) {
    lVar2 = func_0x000141d15980(param_1);
  }
  lStackX_8 = lVar2;
  if (*(longlong **)(param_2 + 0x10) == plVar1) {
    FUN_140033f50(param_2,plVar1,&lStackX_8);
  }
  else {
    *plVar1 = lVar2;
    *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
  }
  plVar1 = *(longlong **)(param_2 + 8);
  lVar2 = FUN_141d15440(param_1,4);
  if (lVar2 == 0) {
    lVar2 = func_0x000141d15980(param_1);
  }
  if (*(longlong **)(param_2 + 0x10) != plVar1) {
    *plVar1 = lVar2;
    *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    return;
  }
  lStackX_8 = lVar2;
  FUN_140033f50(param_2,plVar1,&lStackX_8);
  return;
}

