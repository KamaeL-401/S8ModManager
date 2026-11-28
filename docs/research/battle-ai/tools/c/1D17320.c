
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141d17320(longlong *param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  int *piVar2;
  longlong lVar3;
  undefined8 uStack_20;
  undefined3 uStack_18;
  
  if (param_1 != (longlong *)0x0) {
    piVar2 = (int *)FUN_141ef4a70(_DAT_142ea6838,param_1[0x12],param_3,param_2,1);
    if ((piVar2 != (int *)0x0) &&
       (lVar3 = (**(code **)(*param_1 + 400))(param_1), *(longlong *)(lVar3 + 0x10) != 0)) {
      iVar1 = *piVar2;
      if (iVar1 == 0) {
        lVar3 = (**(code **)(*param_1 + 400))(param_1);
        uStack_20 = *(undefined8 *)(piVar2 + 2);
        uStack_18 = 0x10000;
        FUN_140aadba0(*(undefined8 *)(lVar3 + 0x10),param_2,&uStack_20,0,1);
      }
      else {
        if (iVar1 == 1) {
          lVar3 = (**(code **)(*param_1 + 400))(param_1);
          uStack_20 = *(undefined8 *)(piVar2 + 2);
          uStack_18 = 1;
          FUN_140aadba0(*(undefined8 *)(lVar3 + 0x10),param_2,&uStack_20,0,1);
          return;
        }
        if (iVar1 == 2) {
          lVar3 = (**(code **)(*param_1 + 400))(param_1);
          uStack_20 = *(undefined8 *)(piVar2 + 2);
          uStack_18 = 0x100;
          FUN_140aadba0(*(undefined8 *)(lVar3 + 0x10),param_2,&uStack_20,0,1);
          return;
        }
      }
    }
  }
  return;
}

