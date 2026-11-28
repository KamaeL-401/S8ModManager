
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_141e5f130(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  longlong *plVar3;
  uint *puVar4;
  uint *puVar5;
  char cVar6;
  uint uVar7;
  longlong *plVar8;
  longlong *plVar9;
  ulonglong uVar10;
  longlong *plVar11;
  uint uVar12;
  uint uVar13;
  longlong *plVar14;
  uint *puVar15;
  int iVar16;
  undefined *puStack_50;
  uint *puStack_48;
  undefined *puStack_40;
  uint *puStack_38;
  
  plVar14 = (longlong *)0x0;
  lVar1 = *(longlong *)(_DAT_142e98bc8 + 0x1edfb0);
  plVar11 = *(longlong **)
             ((ulonglong)*(byte *)(_DAT_142e98bc8 + 0x1ee030) * 0xa8 + 0x1edf10 + _DAT_142e98bc8);
  uVar7 = 0;
  plVar8 = plVar14;
  if (*(byte *)(_DAT_142e98bc8 + 0x1ee030) == 0) {
    plVar8 = (longlong *)0xa8;
  }
  lVar2 = *(longlong *)((longlong)plVar8 + _DAT_142e98bc8 + 0x1edf10);
  if ((plVar11 == (longlong *)0x0) || (lVar1 == 0)) {
    plVar11 = (longlong *)0x0;
  }
  else {
    puStack_50 = &UNK_14258bfe8;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_48 = (uint *)0x0;
    }
    else {
      puStack_48 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar4 = puStack_48;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c8628 != 0) {
        FUN_140015010(0x1434c8620,*puVar4);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    FUN_1417b6070(&puStack_50,0,0,lVar1,0);
    puStack_40 = &UNK_14258bfe8;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_38 = (uint *)0x0;
    }
    else {
      puStack_38 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar5 = puStack_38;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    plVar8 = plVar14;
    if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar4 < _DAT_1434c8660)) {
        plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar4 * 8);
      }
    }
    uVar12 = 0x14000;
    for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
      lVar1 = *plVar8;
      plVar9 = plVar14;
      if ((*(longlong **)(lVar1 + 0x90) != (longlong *)0x0) &&
         (cVar6 = (**(code **)(**(longlong **)(lVar1 + 0x90) + 0x48))(), cVar6 != '\0')) {
        plVar9 = *(longlong **)(*(longlong *)(lVar1 + 0x90) + 0x10);
      }
      if (plVar9 != plVar11) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar5 == (uint *)0x0) {
          uVar13 = 0x14000;
        }
        else {
          uVar13 = *puVar5;
        }
        plVar9 = (longlong *)FUN_140011050(0x1434c8620,uVar13,1);
        if (plVar9 != (longlong *)0x0) {
          *plVar9 = lVar1;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    if (puVar5 == (uint *)0x0) {
      uVar10 = 0x14000;
    }
    else {
      uVar10 = (ulonglong)*puVar5;
    }
    if (param_1 != 0) {
      uVar7 = (uint)*(ushort *)(param_1 + 8);
    }
    puVar15 = puVar5;
    if (*(longlong *)(_DAT_1434c8630 + uVar10 * 8) == 0) {
      puVar15 = puVar4;
    }
    if (puVar15 != (uint *)0x0) {
      uVar12 = *puVar15;
    }
    iVar16 = (int)*(undefined8 *)(_DAT_1434c8648 + (ulonglong)uVar12 * 8);
    plVar8 = plVar14;
    if (1 < iVar16) {
      uVar12 = (uint)(ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) +
                             *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc) +
               uVar7 + *(ushort *)(_DAT_142e98bc8 + 0x7358) + *(byte *)(lVar2 + 8) + 0x186a1;
      uVar7 = (uVar12 & 0xf) + 1;
      uVar10 = (ulonglong)uVar7;
      if (uVar7 != 0) {
        do {
          uVar7 = uVar12 * 0x693d4b5 + 0xd6faaf49;
          uVar12 = uVar7 * 0x10000 | uVar7 >> 0x10;
          uVar10 = uVar10 - 1;
        } while (uVar10 != 0);
      }
      uVar7 = uVar12 * 0x41c64e6d + 0x3039;
      plVar8 = (longlong *)
               ((longlong)(int)(uVar7 * 0x10000 & 0x7fffffff | uVar7 >> 0x10) % (longlong)iVar16 &
               0xffffffff);
    }
    plVar9 = plVar14;
    plVar3 = plVar14;
    if ((puVar15 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar15 < _DAT_1434c8660)) {
        plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar15 * 8);
      }
    }
    for (; plVar11 = plVar14, plVar9 != (longlong *)0x0; plVar9 = (longlong *)plVar9[1]) {
      plVar11 = (longlong *)*plVar9;
      if ((int)plVar3 == (int)plVar8) break;
      plVar3 = (longlong *)(ulonglong)((int)plVar3 + 1);
    }
    if ((puVar5 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar5);
      FUN_140015180(0x1434c8668,puVar5);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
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
  }
  return plVar11;
}

