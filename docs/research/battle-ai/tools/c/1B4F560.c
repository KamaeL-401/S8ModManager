
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_141b4f560(longlong param_1)

{
  uint *puVar1;
  longlong lVar2;
  uint *puVar3;
  uint *puVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined4 uVar7;
  uint uVar8;
  uint *puVar9;
  uint uVar10;
  longlong lVar11;
  undefined1 uStackX_8;
  
  puVar9 = (uint *)0x0;
  puVar4 = puVar9;
  if (*(uint **)(_DAT_142e9c960 + 0x3a8) != (uint *)0x0) {
    puVar4 = (uint *)(ulonglong)**(uint **)(_DAT_142e9c960 + 0x3a8);
  }
  lVar11 = _DAT_142e9c960 + 0x248 + (longlong)puVar4 * 0x58;
  uVar10 = 0x14000;
  if (*(int *)(param_1 + 8) == 0) {
    if ((*(longlong *)(lVar11 + 8) != 0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_142e9a6ec != 0) && (EnterCriticalSection(0x142e9a720), _DAT_142e9a6ec != 0)) {
        LeaveCriticalSection(0x142e9a720);
      }
      if (*(undefined4 **)(lVar11 + 8) == (undefined4 *)0x0) {
        uVar7 = 0x14000;
      }
      else {
        uVar7 = **(undefined4 **)(lVar11 + 8);
      }
      FUN_140669da0(0x1434c8620,uVar7);
    }
  }
  else {
    FUN_14059f0d0(lVar11,uStackX_8,_DAT_142e9c960,param_1,0xfffffffffffffffe);
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  puVar4 = puVar9;
  if (_DAT_1434c86a0 != _DAT_1434c8698) {
    puVar4 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  puVar3 = puVar9;
  if ((*(uint **)(lVar11 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar8 = **(uint **)(lVar11 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
      puVar3 = *(uint **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
    }
  }
  do {
    if (puVar3 == (uint *)0x0) break;
    lVar6 = *(longlong *)puVar3;
    puVar1 = *(uint **)(puVar3 + 2);
    if (*(char *)(lVar6 + 0x61) != '\0') {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puVar4 == (uint *)0x0) {
        uVar8 = 0x14000;
      }
      else {
        uVar8 = *puVar4;
      }
      plVar5 = (longlong *)FUN_140011050(0x1434c8620,uVar8,1);
      if (plVar5 != (longlong *)0x0) {
        *plVar5 = lVar6;
      }
      if ((_DAT_142e9a6ec != 0) && (LeaveCriticalSection(0x142e9a720), _DAT_142e9a6ec != 0)) {
        EnterCriticalSection(0x142e9a720);
      }
      if (*(undefined4 **)(lVar11 + 8) == (undefined4 *)0x0) {
        uVar7 = 0x14000;
      }
      else {
        uVar7 = **(undefined4 **)(lVar11 + 8);
      }
      FUN_140010dd0(0x1434c8620,puVar3,uVar7);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    lVar6 = func_0x00014001c520(lVar11);
    puVar3 = puVar1;
  } while (lVar6 != 0);
  puVar3 = puVar9;
  lVar6 = _DAT_1434c8630;
  if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar4 < _DAT_1434c8660)) {
      puVar3 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar4 * 8);
    }
  }
joined_r0x000141b4f7b9:
  do {
    if (puVar3 == (uint *)0x0) {
      if (*(uint **)(lVar11 + 8) != (uint *)0x0) {
        uVar10 = **(uint **)(lVar11 + 8);
      }
      lVar11 = *(longlong *)(_DAT_1434c8648 + (ulonglong)uVar10 * 8);
      if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar4);
        FUN_140015180(0x1434c8668,puVar4);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      return lVar11 != 0;
    }
    lVar2 = *(longlong *)puVar3;
    puVar3 = *(uint **)(puVar3 + 2);
    puVar1 = puVar9;
    if ((*(uint **)(lVar11 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar8 = **(uint **)(lVar11 + 8);
      if ((lVar6 != 0) && (uVar8 < _DAT_1434c8660)) {
        puVar1 = *(uint **)(lVar6 + (ulonglong)uVar8 * 8);
      }
    }
    for (; puVar1 != (uint *)0x0; puVar1 = *(uint **)(puVar1 + 2)) {
      if (*(longlong *)puVar1 == lVar2) goto joined_r0x000141b4f7b9;
    }
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (*(undefined4 **)(lVar11 + 8) == (undefined4 *)0x0) {
      uVar7 = 0x14000;
    }
    else {
      uVar7 = **(undefined4 **)(lVar11 + 8);
    }
    plVar5 = (longlong *)FUN_140011050(0x1434c8620,uVar7,1);
    if (plVar5 != (longlong *)0x0) {
      *plVar5 = lVar2;
    }
    lVar6 = _DAT_1434c8630;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
      lVar6 = _DAT_1434c8630;
    }
  } while( true );
}

