
void f_12CAC00(longlong *param_1,undefined4 param_2)

{
  int iVar1;
  undefined8 uVar2;
  
  *(undefined4 *)(param_1 + 0x41) = param_2;
  FUN_141d174b0(param_1 + 0x28,1);
  FUN_141d174b0(param_1 + 0x28,2);
  iVar1 = (int)param_1[0x41];
  if (iVar1 == 0) {
    (**(code **)(*param_1 + 0x280))(param_1,1);
    (**(code **)(*param_1 + 0x288))(param_1,0);
    (**(code **)(*param_1 + 0x290))(param_1,0);
    uVar2 = 0;
  }
  else if (iVar1 == 1) {
    (**(code **)(*param_1 + 0x280))(param_1,0);
    (**(code **)(*param_1 + 0x288))(param_1,1);
    (**(code **)(*param_1 + 0x290))(param_1,0);
    uVar2 = 1;
  }
  else if (iVar1 == 2) {
    (**(code **)(*param_1 + 0x280))(param_1,0);
    (**(code **)(*param_1 + 0x288))(param_1,0);
    (**(code **)(*param_1 + 0x290))(param_1,1);
    uVar2 = 2;
  }
  else {
    if (iVar1 != 3) {
      return;
    }
    (**(code **)(*param_1 + 0x280))(param_1,0);
    (**(code **)(*param_1 + 0x288))(param_1,0);
    (**(code **)(*param_1 + 0x290))(param_1,0);
    uVar2 = 3;
  }
  (**(code **)(*param_1 + 0x298))(param_1,uVar2);
  return;
}

