
void FUN_141684fd0(longlong *param_1,uint param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  uint *puVar3;
  uint auStackX_10 [6];
  
  if (*param_1 == 0) {
    return;
  }
  if (param_1[1] == 0) {
    return;
  }
  if (param_2 == 0) {
    return;
  }
  auStackX_10[0] = param_2;
  iVar2 = FUN_141ede760();
  if (((iVar2 != 0) && (*(int *)(*param_1 + 0x1b8) == 0)) ||
     (bVar1 = false, param_1[3] - param_1[2] >> 2 != 0)) {
    bVar1 = true;
  }
  if (((param_3 == 0) && (bVar1)) && (*(int *)(*param_1 + 0x1b0) != 0)) {
    puVar3 = (uint *)param_1[3];
    if (((longlong)puVar3 - param_1[2] >> 2 != 0) && (*(uint *)(param_1[3] + -4) == param_2))
    goto LAB_1416850e9;
    (**(code **)(*(longlong *)param_1[1] + 0x108))((longlong *)param_1[1],1);
    FUN_141683cb0(param_1[1],*(undefined4 *)(*param_1 + 0x1b0));
    FUN_141683b90(param_1[1]);
    (**(code **)(*(longlong *)*param_1 + 0x108))((longlong *)*param_1,1);
    FUN_141683320(*param_1,param_2);
    FUN_141683550(*param_1,1);
  }
  else {
    (**(code **)(*(longlong *)*param_1 + 0x108))((longlong *)*param_1,1);
    FUN_141683320(*param_1,param_2);
    FUN_141683630(*param_1);
  }
  puVar3 = (uint *)param_1[3];
LAB_1416850e9:
  if ((uint *)param_1[4] == puVar3) {
    FUN_1400342b0(param_1 + 2,puVar3,auStackX_10);
    return;
  }
  *puVar3 = param_2;
  param_1[3] = param_1[3] + 4;
  return;
}

