
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd2c30(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  uint uVar3;
  longlong lVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  uint *puVar7;
  undefined *puStack_70;
  uint *puStack_68;
  undefined8 uStack_60;
  undefined4 uStack_58;
  undefined *puStack_50;
  longlong lStack_48;
  undefined **ppuStack_18;
  
  puVar6 = (undefined8 *)0x0;
  *(undefined4 *)(param_1 + 0x4a0) = 0;
  if (*(int *)(param_1 + 0x4ec) != 0) {
    *(undefined4 *)(param_1 + 0x4ec) = 0;
    FUN_141bd2070();
    return;
  }
  puStack_70 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_68 = (uint *)0x0;
  }
  else {
    puStack_68 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar7 = puStack_68;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  lVar4 = FUN_141bd31d0(param_1,&puStack_70);
  if (lVar4 == 0) {
    if (*(longlong *)(param_1 + 0x480) != 0) {
      FUN_1414657f0();
      *(undefined8 *)(param_1 + 0x480) = 0;
    }
    *(undefined4 *)(param_1 + 0x478) = 5;
    goto LAB_141bd2e86;
  }
  if (puVar7 == (uint *)0x0) {
    uVar3 = 0x14000;
  }
  else {
    uVar3 = *puVar7;
  }
  if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar3 * 8) != 0) {
    *(longlong *)(param_1 + 0x490) = lVar4;
    if ((((*(longlong **)(param_1 + 0x488) != (longlong *)0x0) &&
         (cVar2 = (**(code **)(**(longlong **)(param_1 + 0x488) + 0x48))(), cVar2 != '\0')) &&
        (cVar2 = FUN_1417a55c0(*(undefined8 *)(param_1 + 0x488)), cVar2 == '\0')) &&
       ((*(int *)(param_1 + 0x4a4) == 0 && ((*(byte *)(_DAT_142e98bc8 + 0x1ed318) & 1) == 0)))) {
      FUN_141bd2f00(*(undefined8 *)(param_1 + 0x488),&puStack_70);
      puVar7 = puStack_68;
    }
    if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar7 < _DAT_1434c8660)) {
        puVar6 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar7 * 8);
      }
    }
    uVar5 = *puVar6;
    cVar2 = FUN_1417b0580(uVar5);
    if (cVar2 == '\0') goto LAB_141bd2e86;
    cVar2 = FUN_14009f020(uVar5);
    if (cVar2 == '\0') {
      uStack_58 = *(undefined4 *)(param_1 + 0x4a4);
      *(undefined4 *)(param_1 + 0x4a4) = 0;
      puStack_50 = &UNK_1426ceed8;
      ppuStack_18 = &puStack_50;
      uStack_60 = uVar5;
      lStack_48 = param_1;
      uVar5 = FUN_14000f0b0();
      FUN_140683a20(uVar5);
      goto LAB_141bd2e86;
    }
    FUN_141bd2120(param_1);
  }
  if (_DAT_142ea65c4 != 0) {
    _DAT_142ea65c4 = 0;
    plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    if ((((plVar1 != (longlong *)0x0) &&
         (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) &&
        ((longlong *)plVar1[3] != (longlong *)0x0)) &&
       (cVar2 = (**(code **)(*(longlong *)plVar1[3] + 0x48))(), cVar2 != '\0')) {
      FUN_1414657f0();
    }
  }
  FUN_141bd2070(param_1);
LAB_141bd2e86:
  if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar7);
    FUN_140015180(0x1434c8668,puVar7);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

