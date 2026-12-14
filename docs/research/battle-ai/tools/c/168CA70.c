
void FUN_14168ca70(longlong param_1,uint param_2,uint param_3,undefined4 param_4,undefined1 param_5)

{
  longlong lVar1;
  longlong *plVar2;
  int iVar3;
  undefined8 uVar4;
  longlong lVar5;
  uint uVar6;
  
  if (param_2 < 2) {
    lVar5 = (longlong)(int)param_2;
    lVar1 = *(longlong *)(param_1 + lVar5 * 8);
    if ((lVar1 != 0) &&
       ((*(int *)(param_1 + 0x10 + lVar5 * 4) != 2 ||
        ((param_3 < 0x12 && ((&UNK_1420073c0)[(int)param_3] == '\0')))))) {
      uVar4 = FUN_14000f410();
      iVar3 = FUN_141ec1f90(uVar4,lVar1);
      if (iVar3 == 0) {
        (**(code **)(**(longlong **)(param_1 + lVar5 * 8) + 0x48))();
      }
      plVar2 = *(longlong **)(param_1 + lVar5 * 8);
      uVar6 = 1;
      (**(code **)(*plVar2 + 0x108))(plVar2,1);
      *(undefined4 *)(*(longlong *)(param_1 + lVar5 * 8) + 0x1b8) = param_4;
      FUN_14168b610(*(undefined8 *)(param_1 + lVar5 * 8),param_3,param_5);
      if (param_3 < 0x12) {
        uVar6 = (uint)((&UNK_1420073c0)[(int)param_3] != '\0');
      }
      *(uint *)(param_1 + 0x10 + lVar5 * 4) = uVar6 * 2 + 1;
      *(uint *)(param_1 + 0x18 + lVar5 * 4) = param_3;
    }
  }
  return;
}

