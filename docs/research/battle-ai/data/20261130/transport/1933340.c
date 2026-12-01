
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141933340(longlong *param_1,undefined1 *param_2,ulonglong param_3,int param_4)

{
  longlong lVar1;
  ushort uVar2;
  uint *puVar3;
  char cVar4;
  uint uVar5;
  longlong *plVar6;
  bool bVar7;
  undefined *puStack_30;
  uint *puStack_28;
  
  uVar2 = (ushort)param_3;
  *param_2 = 0xff;
  if (param_1 == (longlong *)0x0) {
    return 0;
  }
  cVar4 = (**(code **)(*param_1 + 0x48))();
  if (cVar4 == '\0') {
    return 0;
  }
  bVar7 = false;
  if ((uVar2 < 0x3b) && ((0x403400000200004U >> (param_3 & 0x3f) & 1) != 0)) {
    bVar7 = true;
  }
  if (((uVar2 < 0x3c) && ((0xbfc000040000000U >> (param_3 & 0x3f) & 1) != 0)) &&
     ((*(byte *)(param_1 + 100) & 1) != 0)) {
LAB_1419333cb:
    *param_2 = 1;
    return 0;
  }
  if (((longlong *)param_1[3] == (longlong *)0x0) ||
     (cVar4 = (**(code **)(*(longlong *)param_1[3] + 0x48))(), cVar4 == '\0')) {
    *param_2 = 0;
    return 0;
  }
  if (param_4 != 1) {
    if (((!bVar7) &&
        ((cVar4 = FUN_14009f060(param_1), cVar4 != '\0' ||
         (cVar4 = FUN_1400b2d30(param_1), cVar4 != '\0')))) && ((*(byte *)(param_1 + 100) & 1) != 0)
       ) goto LAB_1419333cb;
    bVar7 = false;
    if (*(char *)((longlong)param_1 + 0xed) != '\0') goto LAB_141933471;
    if (uVar2 == 1) {
      lVar1 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
      cVar4 = FUN_1400154a0(lVar1);
      if ((cVar4 == '\0') &&
         ((plVar6 = (longlong *)FUN_14177d7c0(*(undefined8 *)(lVar1 + 0x20)),
          plVar6 == (longlong *)0x0 ||
          (cVar4 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar4 == '\0')))) {
LAB_14193351d:
        *param_2 = 2;
        return 0;
      }
    }
    else if ((((0x13 < uVar2) || ((0x887c1U >> ((uint)param_3 & 0x1f) & 1) == 0)) &&
             ((1 < (ushort)(uVar2 - 0xb) ||
              ((((plVar6 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar6 == (longlong *)0x0 ||
                 (cVar4 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar4 == '\0')) ||
                (plVar6 = (longlong *)FUN_14177d7c0(plVar6[4]), plVar6 == (longlong *)0x0)) ||
               (cVar4 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar4 == '\0')))))) &&
            ((uVar2 != 0x2e && (uVar2 != 0x3a)))) goto LAB_14193351d;
  }
  bVar7 = *(char *)((longlong)param_1 + 0xed) == '\0';
LAB_141933471:
  if ((!bVar7) &&
     ((((cVar4 = FUN_1400153e0(param_1), cVar4 != '\0' ||
        (cVar4 = FUN_1400153a0(param_1), cVar4 != '\0')) ||
       (cVar4 = FUN_140015420(param_1), cVar4 != '\0')) ||
      (cVar4 = FUN_140015460(param_1), cVar4 != '\0')))) {
    return 2;
  }
  if (*(char *)((longlong)param_1 + 0xed) != '\0') {
    puStack_30 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_28 = (uint *)0x0;
    }
    else {
      puStack_28 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar3 = puStack_28;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_1417aab20(param_1,&puStack_30,0);
    if (puVar3 == (uint *)0x0) {
      uVar5 = 0x14000;
    }
    else {
      uVar5 = *puVar3;
    }
    if (((*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar5 * 8) != 0) &&
        ((longlong *)param_1[3] != (longlong *)0x0)) &&
       (cVar4 = (**(code **)(*(longlong *)param_1[3] + 0x48))(), cVar4 != '\0')) {
      if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar3);
        FUN_140015180(0x1434c8668,puVar3);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      return 1;
    }
    if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar3);
      FUN_140015180(0x1434c8668,puVar3);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  return 1;
}

