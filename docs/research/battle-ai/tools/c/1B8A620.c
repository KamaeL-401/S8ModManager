
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b8a620(longlong param_1)

{
  longlong *plVar1;
  undefined8 *puVar2;
  int iVar3;
  longlong lVar4;
  bool bVar5;
  
  if ((((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) &&
      ((*(uint *)(_DAT_142ea65b8 + 300) >> 2 & 1) != 0)) &&
     ((lVar4 = FUN_14000f740(), *(int *)(lVar4 + 8) != 4 &&
      (lVar4 = FUN_14000f740(), 1 < *(uint *)(lVar4 + 8))))) {
    FUN_140127430(0,0);
  }
  if (*(int *)(param_1 + 0x5150) == 0) {
    *(undefined1 *)(param_1 + 0x5154) = 0;
    *(undefined4 *)(param_1 + 0x5170) = 0xffffffff;
    lVar4 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
    (**(code **)(**(longlong **)(lVar4 + 0x1e0) + 0x108))(*(longlong **)(lVar4 + 0x1e0),0);
    plVar1 = *(longlong **)(*(longlong *)(lVar4 + 0x1e0) + 0x1a0);
    (**(code **)(*plVar1 + 0x108))(plVar1,0);
    FUN_1417c5810(lVar4);
    FUN_1417d9bf0();
  }
  FUN_141b83b10(param_1);
  FUN_141b84b10(param_1);
  lVar4 = _DAT_142e99738;
  FUN_141544c80(_DAT_142e99738 + 0xa00);
  if (*(longlong *)(lVar4 + 0xa00) != 0) {
    puVar2 = *(undefined8 **)(*(longlong *)(lVar4 + 0xa00) + 0x38);
    bVar5 = false;
    if (puVar2 != (undefined8 *)0x0) {
      iVar3 = (**(code **)*puVar2)();
      bVar5 = iVar3 == 0;
    }
    if ((bVar5 != false) &&
       (plVar1 = *(longlong **)(*(longlong *)(lVar4 + 0xa00) + 0x38), plVar1 != (longlong *)0x0)) {
      (**(code **)(*plVar1 + 0x6d0))(plVar1,*(undefined4 *)(lVar4 + 0xa28),0,_DAT_142756574);
    }
  }
  if (*(char *)(param_1 + 0x54c4) != '\0') {
    DAT_142e99c87 = false;
  }
  return;
}

