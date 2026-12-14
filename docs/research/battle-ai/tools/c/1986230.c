
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141986230(longlong param_1)

{
  undefined8 uVar1;
  longlong lVar2;
  char cVar3;
  undefined8 *puVar4;
  undefined **ppuVar5;
  longlong *plVar6;
  ulonglong uVar7;
  uint uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined *puStack_40;
  uint *puStack_38;
  undefined *puStack_30;
  undefined4 *puStack_28;
  
  if (*(longlong *)(param_1 + 0x28) != 0) {
    uVar1 = *(undefined8 *)(*(longlong *)(*(longlong *)(param_1 + 0x58) + 0x18) + 0xc0);
    puStack_30 = &UNK_14258c038;
    puStack_28 = (undefined4 *)0x0;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_28 = (undefined4 *)0x0;
    }
    else {
      puStack_28 = (undefined4 *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_1417b6b40(uVar1,&puStack_30,1);
    puStack_40 = &UNK_14258c038;
    puStack_38 = (uint *)0x0;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_38 = (uint *)0x0;
    }
    else {
      puStack_38 = (uint *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    lVar2 = *(longlong *)(*(longlong *)(param_1 + 0x28) + 0x1b8);
    uVar9 = 0x14000;
    if (lVar2 != 0) {
      lVar2 = *(longlong *)(lVar2 + 0x248);
      ppuVar5 = (undefined **)0x0;
      if (lVar2 != 0) {
        ppuVar5 = *(undefined ***)(lVar2 + 0x278);
      }
      if ((ppuVar5 != (undefined **)0x0) &&
         (cVar3 = (**(code **)(*ppuVar5 + 0x48))(ppuVar5), cVar3 != '\0')) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_38 == (uint *)0x0) {
          uVar8 = 0x14000;
        }
        else {
          uVar8 = *puStack_38;
        }
        puVar4 = (undefined8 *)FUN_140011050(0x1434c8620,uVar8,1);
        if (puVar4 != (undefined8 *)0x0) {
          *puVar4 = ppuVar5;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    if (puStack_38 == (uint *)0x0) {
      uVar7 = 0x14000;
    }
    else {
      uVar7 = (ulonglong)*puStack_38;
    }
    ppuVar5 = &puStack_40;
    if (*(longlong *)(_DAT_1434c8630 + uVar7 * 8) == 0) {
      ppuVar5 = (undefined **)0x0;
    }
    uVar10 = 0x508;
    plVar6 = (longlong *)FUN_141902490(&puStack_30);
    if ((((plVar6 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 != '\0')) &&
        (lVar2 = *(longlong *)(*(longlong *)(param_1 + 0x28) + 0x1b8), lVar2 != 0)) &&
       (*(longlong *)(lVar2 + 0x248) != 0)) {
      FUN_141a880c0(*(longlong *)(lVar2 + 0x248),plVar6);
      FUN_141aae3b0(lVar2,*(undefined8 *)(lVar2 + 0x310),*(undefined8 *)(lVar2 + 0x318),
                    *(undefined8 *)(lVar2 + 0x308),uVar10,ppuVar5);
    }
    *(undefined4 *)(param_1 + 0x20) = 2;
    puStack_40 = &UNK_14258c038;
    if ((puStack_38 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_38 == (uint *)0x0) {
        uVar8 = 0x14000;
      }
      else {
        uVar8 = *puStack_38;
      }
      FUN_140015010(0x1434c8620,uVar8);
      FUN_140015180(0x1434c8668,puStack_38);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    puStack_38 = (uint *)0x0;
    puStack_30 = &UNK_14258c038;
    if ((puStack_28 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_28 != (undefined4 *)0x0) {
        uVar9 = *puStack_28;
      }
      FUN_140015010(0x1434c8620,uVar9);
      FUN_140015180(0x1434c8668,puStack_28);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  return;
}

