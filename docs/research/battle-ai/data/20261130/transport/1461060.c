
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_141461060(longlong param_1,longlong *param_2,int *param_3)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  undefined8 uVar4;
  char cVar5;
  uint uVar6;
  longlong lVar7;
  undefined8 *puVar8;
  ulonglong uVar9;
  longlong *plVar10;
  ulonglong uVar11;
  uint uVar12;
  int iVar13;
  uint *puVar14;
  undefined8 uStackX_10;
  longlong lStackX_18;
  undefined *puStack_30;
  uint *puStack_28;
  
  if (((param_3 != (int *)0x0) && (*(longlong **)(_DAT_142e98bc8 + 0xe0) == param_2)) &&
     (lVar7 = FUN_140685840(), *(int *)(lVar7 + 0x3198) <= *param_3)) {
    return 0;
  }
  puStack_30 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection();
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_28 = (uint *)0x0;
  }
  else {
    puStack_28 = (uint *)FUN_140011170();
  }
  puVar14 = puStack_28;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection();
  }
  if ((puVar14 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection();
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_28 = (uint *)0x0;
    }
    else {
      puStack_28 = (uint *)FUN_140011170();
    }
    puVar14 = puStack_28;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection();
    }
  }
  uStackX_10 = 0;
  if ((*(uint **)(param_1 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar12 = **(uint **)(param_1 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar12 < _DAT_1434c8660)) {
      lStackX_18 = *(longlong *)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
      goto LAB_1414611ba;
    }
  }
  lStackX_18 = 0;
LAB_1414611ba:
  FUN_140030340(&puStack_30,&lStackX_18,&uStackX_10);
  if ((((param_2 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*param_2 + 0x48))(param_2), cVar5 != '\0')) &&
      (*(longlong **)(_DAT_142e98bc8 + 0xe0) != param_2)) && ((*(byte *)(param_2 + 100) & 1) == 0))
  {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (puVar14 == (uint *)0x0) {
      uVar12 = 0x14000;
    }
    else {
      uVar12 = *puVar14;
    }
    puVar8 = (undefined8 *)FUN_140011050(0x1434c8620,uVar12,1);
    if (puVar8 != (undefined8 *)0x0) {
      *puVar8 = param_2;
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  while( true ) {
    if (puVar14 == (uint *)0x0) {
      uVar9 = 0x14000;
    }
    else {
      uVar9 = (ulonglong)*puVar14;
    }
    if (*(longlong *)(_DAT_1434c8630 + uVar9 * 8) == 0) break;
    if (puVar14 == (uint *)0x0) {
      uVar9 = 0x14000;
    }
    else {
      uVar9 = (ulonglong)*puVar14;
    }
    uVar4 = *(undefined8 *)(_DAT_1434c8648 + uVar9 * 8);
    if (puVar14 == (uint *)0x0) {
      uVar9 = 0x14000;
    }
    else {
      uVar9 = (ulonglong)*puVar14;
    }
    uVar11 = 0;
    iVar13 = (int)*(undefined8 *)(_DAT_1434c8648 + uVar9 * 8);
    if (1 < iVar13) {
      bVar1 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
      sVar2 = *(short *)(_DAT_142e98bc8 + 0x72d0);
      uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
      plVar10 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      if ((plVar10 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 == '\0')) {
        uVar12 = 0;
      }
      else {
        uVar12 = (uint)*(ushort *)(plVar10 + 1);
      }
      uVar12 = (uint)uVar3 + (uint)(ushort)((bVar1 - 1) + sVar2 * 0xc) + (int)uVar4 + uVar12;
      uVar6 = (uVar12 & 0xf) + 1;
      uVar9 = (ulonglong)uVar6;
      if (uVar6 != 0) {
        do {
          uVar12 = uVar12 * 0x693d4b5 + 0xd6faaf49;
          uVar12 = uVar12 * 0x10000 | uVar12 >> 0x10;
          uVar9 = uVar9 - 1;
        } while (uVar9 != 0);
      }
      uVar12 = uVar12 * 0x41c64e6d + 0x3039;
      uVar11 = (longlong)(int)(uVar12 * 0x10000 & 0x7fffffff | uVar12 >> 0x10) % (longlong)iVar13 &
               0xffffffff;
    }
    lStackX_18 = 0;
    if ((puVar14 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141461364:
      plVar10 = (longlong *)0x0;
    }
    else {
      if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puVar14)) goto LAB_141461364;
      plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar14 * 8);
    }
    for (; lVar7 = lStackX_18, plVar10 != (longlong *)0x0; plVar10 = (longlong *)plVar10[1]) {
      lVar7 = *plVar10;
      if ((int)uVar11 == 0) break;
      uVar11 = (ulonglong)((int)uVar11 - 1);
    }
    lStackX_18 = lVar7;
    lVar7 = lStackX_18;
    if ((*(byte *)(lStackX_18 + 800) & 1) == 0) {
      cVar5 = FUN_141933340(lStackX_18,&uStackX_10,0xffff,0);
      if (cVar5 != '\0') goto LAB_1414613f3;
      FUN_14001c5a0(param_1,&lStackX_18);
      FUN_14001c5a0(&puStack_30);
    }
    else {
      FUN_14001c5a0(param_1,&lStackX_18);
      FUN_14001c5a0(&puStack_30);
    }
  }
  lVar7 = 0;
LAB_1414613f3:
  if ((puVar14 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar14);
    FUN_140015180(0x1434c8668,puVar14);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return lVar7;
}

