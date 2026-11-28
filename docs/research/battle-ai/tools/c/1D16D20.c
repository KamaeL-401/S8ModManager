
int FUN_141d16d20(longlong *param_1,undefined8 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  
  FUN_141d0f360();
  FUN_141d0f2d0(param_1);
  piVar1 = (int *)(*param_1 + 0x1c0);
  FUN_1416291f0(*param_1,param_3,piVar1);
  iVar2 = *piVar1;
  *(uint *)(param_1 + 1) = 3 - (uint)(iVar2 != 0);
  return -iVar2;
}

