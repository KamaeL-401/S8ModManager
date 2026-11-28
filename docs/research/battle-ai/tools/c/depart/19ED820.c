
void FUN_1419ed820(longlong param_1,undefined8 *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lStackX_8;
  
  lVar1 = param_1 + 0x140;
  param_2[1] = *param_2;
  *(undefined1 *)(param_2 + 3) = 1;
  lStackX_8 = FUN_141d15440(lVar1,0xa2);
  if (lStackX_8 == 0) {
    lStackX_8 = func_0x000141d15980(lVar1);
  }
  plVar2 = (longlong *)param_2[1];
  if ((longlong *)param_2[2] == plVar2) {
    FUN_140033f50(param_2,plVar2,&lStackX_8);
  }
  else {
    *plVar2 = lStackX_8;
    param_2[1] = param_2[1] + 8;
  }
  plVar2 = (longlong *)param_2[1];
  lVar3 = FUN_141d15440(lVar1,0x95);
  if (lVar3 == 0) {
    lVar3 = func_0x000141d15980(lVar1);
  }
  if ((longlong *)param_2[2] == plVar2) {
    lStackX_8 = lVar3;
    FUN_140033f50(param_2,plVar2,&lStackX_8);
  }
  else {
    *plVar2 = lVar3;
    param_2[1] = param_2[1] + 8;
  }
  plVar2 = (longlong *)param_2[1];
  lStackX_8 = *(longlong *)(*(longlong *)(param_1 + 0x590) + 0x1e0);
  if ((longlong *)param_2[2] == plVar2) {
    FUN_140033f50(param_2,plVar2,&lStackX_8);
  }
  else {
    *plVar2 = lStackX_8;
    param_2[1] = param_2[1] + 8;
  }
  plVar2 = (longlong *)param_2[1];
  lVar3 = FUN_141d15440(lVar1,0x77);
  if (lVar3 == 0) {
    lVar3 = func_0x000141d15980(lVar1);
  }
  lStackX_8 = lVar3;
  if ((longlong *)param_2[2] == plVar2) {
    FUN_140033f50(param_2,plVar2,&lStackX_8);
  }
  else {
    *plVar2 = lVar3;
    param_2[1] = param_2[1] + 8;
  }
  plVar2 = (longlong *)param_2[1];
  lVar3 = FUN_141d15440(lVar1,0x73);
  if (lVar3 == 0) {
    lVar3 = func_0x000141d15980(lVar1);
  }
  lStackX_8 = lVar3;
  if ((longlong *)param_2[2] == plVar2) {
    FUN_140033f50(param_2,plVar2,&lStackX_8);
  }
  else {
    *plVar2 = lVar3;
    param_2[1] = param_2[1] + 8;
  }
  plVar2 = (longlong *)param_2[1];
  lVar3 = FUN_141d15440(lVar1,0x6f);
  if (lVar3 == 0) {
    lVar3 = func_0x000141d15980(lVar1);
  }
  if ((longlong *)param_2[2] == plVar2) {
    lStackX_8 = lVar3;
    FUN_140033f50(param_2,plVar2,&lStackX_8);
  }
  else {
    *plVar2 = lVar3;
    param_2[1] = param_2[1] + 8;
  }
  return;
}

