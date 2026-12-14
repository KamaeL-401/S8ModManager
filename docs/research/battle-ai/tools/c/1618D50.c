
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141618d50(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  longlong *plVar2;
  undefined4 uVar3;
  int iVar4;
  longlong lVar5;
  bool bVar6;
  
  lVar5 = _DAT_142e99738;
  FUN_141544c80(_DAT_142e99738 + 0xa00,param_2,_DAT_1427aade4);
  if (*(longlong *)(lVar5 + 0xa00) != 0) {
    puVar1 = *(undefined8 **)(*(longlong *)(lVar5 + 0xa00) + 0x38);
    bVar6 = false;
    if (puVar1 != (undefined8 *)0x0) {
      iVar4 = (**(code **)*puVar1)();
      bVar6 = iVar4 == 0;
    }
    if ((bVar6) &&
       (plVar2 = *(longlong **)(*(longlong *)(lVar5 + 0xa00) + 0x38), plVar2 != (longlong *)0x0)) {
      (**(code **)(*plVar2 + 0x6d0))(plVar2,*(undefined4 *)(lVar5 + 0xa28),0,_DAT_142756574);
    }
  }
  FUN_141565cc0(_DAT_142e99738 + 0x140,0);
  uVar3 = _DAT_1427aade4;
  if (*(int *)(_DAT_142e99738 + 0x5c) != -1) {
    lVar5 = _DAT_142e99738 + 0x50;
    *(undefined4 *)(param_1 + 0x238) = 1;
    FUN_141567600(lVar5,uVar3);
  }
  FUN_140172990();
  *(undefined4 *)(_DAT_142e99c98 + 0x198) = 1;
  plVar2 = *(longlong **)(param_1 + 0x1e8);
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x80))(plVar2,*(undefined4 *)(param_1 + 0x14));
    (**(code **)(**(longlong **)(param_1 + 0x1e8) + 0x48))();
  }
  FUN_141edf240(param_1);
  (**(code **)(**(longlong **)(param_1 + 0x220) + 0x48))();
  if (*(longlong **)(param_1 + 0x248) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x248) + 0x48))();
  }
  return;
}

