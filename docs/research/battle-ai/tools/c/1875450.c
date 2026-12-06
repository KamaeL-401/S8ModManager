
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141875450(longlong param_1,int param_2)

{
  longlong lVar1;
  longlong *plVar2;
  int iVar3;
  
  lVar1 = *(longlong *)(param_1 + 8);
  if (lVar1 != 0) {
    if (*(int *)(param_1 + 0x10) == 0) {
      FUN_1413feb70(*(undefined8 *)(lVar1 + 0x1a0),0x33,param_2);
      *(undefined4 *)(lVar1 + 0x1b0) = 0x33;
      *(int *)(lVar1 + 0x1b4) = param_2;
      lVar1 = *(longlong *)(param_1 + 8);
      plVar2 = *(longlong **)(lVar1 + 0x1a0);
      (**(code **)(*plVar2 + 0x108))(plVar2,1);
      lVar1 = *(longlong *)(lVar1 + 0x1a0);
      iVar3 = FUN_141ed1040(lVar1 + 0xa8,_DAT_1421151b0);
      if (iVar3 == 0) {
        FUN_141ede800(lVar1);
        FUN_141ed4880(lVar1 + 0xa8,_DAT_1421151b0,0,_DAT_142756574);
        *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
        return;
      }
    }
    else if (*(int *)(lVar1 + 0x1b4) != param_2) {
      FUN_1413feb70(*(undefined8 *)(lVar1 + 0x1a8),0x33,param_2);
      (**(code **)(**(longlong **)(lVar1 + 0x1a8) + 0x108))(*(longlong **)(lVar1 + 0x1a8),1);
      FUN_1413fed10(*(undefined8 *)(lVar1 + 0x1a8));
      *(undefined4 *)(lVar1 + 0x1b8) = 0x33;
      *(int *)(lVar1 + 0x1bc) = param_2;
      *(undefined1 *)(lVar1 + 0x1c0) = 1;
    }
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
  }
  return;
}

