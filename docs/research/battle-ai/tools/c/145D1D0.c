
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14145d1d0(undefined8 param_1,longlong param_2,int param_3)

{
  longlong *plVar1;
  char cVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint uVar7;
  undefined8 uStackX_8;
  undefined *puStack_30;
  uint *puStack_28;
  
  uStackX_8 = param_1;
  iVar3 = func_0x00014145d620();
  if (iVar3 == 0) {
    return;
  }
  _DAT_142e99700 = (uint)*(byte *)(param_2 + 8) * 0x533739;
  if (*(longlong **)(param_2 + 0x90) == (longlong *)0x0) {
    return;
  }
  cVar2 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))();
  if (cVar2 == '\0') {
    return;
  }
  plVar5 = *(longlong **)(*(longlong *)(param_2 + 0x90) + 0x10);
  if (plVar5 == (longlong *)0x0) {
    return;
  }
  cVar2 = (**(code **)(*plVar5 + 0x48))();
  if (cVar2 == '\0') {
    return;
  }
  if (*(longlong **)(param_2 + 0x98) == (longlong *)0x0) {
    return;
  }
  cVar2 = (**(code **)(**(longlong **)(param_2 + 0x98) + 0x48))();
  if (cVar2 == '\0') {
    return;
  }
  cVar2 = FUN_1417a55c0(param_2);
  if ((cVar2 != '\0') && ((*(byte *)(_DAT_142e98bc8 + 0x71e4) & 1) == 0)) {
    return;
  }
  if (param_3 == 0) {
    FUN_14145bdc0();
  }
  uVar4 = FUN_14000f0b0();
  iVar3 = func_0x000141be4c50(uVar4,&UNK_1425c0040);
  if (iVar3 != 0) {
    return;
  }
  if (*(longlong **)(param_2 + 0x98) == (longlong *)0x0) {
    return;
  }
  cVar2 = (**(code **)(**(longlong **)(param_2 + 0x98) + 0x48))();
  if (cVar2 == '\0') {
    return;
  }
  FUN_1414595d0();
  puStack_30 = &UNK_142578a30;
  uVar4 = 0;
  puStack_28 = (uint *)0x0;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_28 = (uint *)0x0;
  }
  else {
    puStack_28 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_141460de0(&puStack_30,&uStackX_8,*(undefined8 *)(param_2 + 0x98),0);
  FUN_1414593c0();
  FUN_141458380();
  FUN_141456890();
  FUN_1414564c0();
  cVar2 = FUN_1417a55c0(param_2);
  if (cVar2 != '\0') {
    FUN_141457fe0();
  }
  if ((*(longlong **)(param_2 + 0x90) != (longlong *)0x0) &&
     (cVar2 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(), cVar2 != '\0')) {
    uVar4 = *(undefined8 *)(*(longlong *)(param_2 + 0x90) + 0x10);
  }
  iVar3 = FUN_141464ac0(uVar4);
  uVar7 = 0x14000;
  if (((iVar3 != 0) && (*(char *)(*(longlong *)(param_2 + 0x90) + 0x28) != '\x03')) &&
     ((*(ushort *)(param_2 + 0x120) & 0x2000) == 0)) {
    if (puStack_28 == (uint *)0x0) {
      uVar6 = 0x14000;
    }
    else {
      uVar6 = (ulonglong)*puStack_28;
    }
    if (((*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) &&
        (plVar5 = (longlong *)FUN_14145c770(param_2), plVar5 != (longlong *)0x0)) &&
       (cVar2 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar2 != '\0')) {
      cVar2 = FUN_1417a55c0(param_2);
      if (((cVar2 != '\0') &&
          (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar1 != (longlong *)0x0)) &&
         ((cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0' &&
          (((plVar1 = (longlong *)plVar1[2], plVar1 != (longlong *)0x0 &&
            (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) &&
           ((byte)((char)plVar1[1] - 4U) < 3)))))) {
        if ((0x33 < *(byte *)(plVar5 + 1)) ||
           ((*(char *)(_DAT_142e98bc8 + 0x7274) == '\0' &&
            (*(char *)((ulonglong)*(byte *)(plVar5 + 1) + _DAT_142e98bc8 + 0xfa) == '\0'))))
        goto LAB_14145d56c;
      }
      uVar4 = FUN_1417121d0(param_2);
      iVar3 = FUN_141461cd0(uVar4,plVar5);
      if (iVar3 != 0) {
        FUN_1414618c0(&puStack_30,3);
        FUN_141456160();
        FUN_141455a30();
        FUN_141455360();
        FUN_141457b80();
      }
    }
  }
LAB_14145d56c:
  FUN_141456ed0();
  FUN_1414541f0();
  puStack_30 = &UNK_142578a30;
  if ((puStack_28 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (puStack_28 != (uint *)0x0) {
      uVar7 = *puStack_28;
    }
    FUN_140015010(0x1434c8620,uVar7);
    FUN_140015180(0x1434c8668,puStack_28);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

