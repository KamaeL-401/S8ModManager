
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c98f50(longlong *param_1,undefined8 param_2)

{
  double dVar1;
  uint uVar2;
  int iVar3;
  longlong lVar4;
  undefined8 uVar5;
  int iVar6;
  
  if (param_1[0x3e] == 0) {
    (**(code **)(*param_1 + 0x2e0))();
    (**(code **)(*param_1 + 0x218))(param_1,param_2);
    if ((*(uint *)(param_1 + 8) & 0x2000) != 0) {
      dVar1 = *(double *)(_DAT_142e99c98 + 0x1c0);
      lVar4 = (**(code **)(*param_1 + 400))(param_1);
      FUN_140aae860(*(undefined8 *)(lVar4 + 0x10),(float)dVar1);
    }
    uVar2 = FUN_141ed7d00(param_1 + 0x15,&stack0x00000008);
    *(uint *)((longlong)param_1 + 0x124) = *(uint *)((longlong)param_1 + 0x124) | uVar2;
    iVar6 = 0;
    if (((byte)(int)param_1[8] & 3) == 3) {
      if (param_1[1] == 0) {
        return;
      }
      uVar2 = *(uint *)(param_1 + 2);
      if (uVar2 == 0xffffffff) {
        iVar3 = FUN_141ede760();
        uVar2 = (uint)(iVar3 != 0);
        *(uint *)(param_1 + 2) = uVar2;
      }
      if (uVar2 != 0) {
        return;
      }
    }
    if (iVar6 != 0) {
      *(undefined4 *)((longlong)param_1 + 0x124) = 0;
    }
    return;
  }
  (**(code **)(*param_1 + 0x2e0))();
  FUN_141edf340(param_1,param_2);
  switch(*(undefined4 *)(param_1[0x3e] + 0x1b8)) {
  case 0:
  case 1:
  case 4:
    uVar5 = 0x7ffffffd;
    break;
  case 2:
  case 5:
    uVar5 = 0x7ffffffe;
    break;
  case 3:
    uVar5 = 0x7ffffffc;
    break;
  default:
    goto LAB_141c98fdd;
  }
  (**(code **)(*param_1 + 0x2b0))(param_1,uVar5);
LAB_141c98fdd:
  return;
}

