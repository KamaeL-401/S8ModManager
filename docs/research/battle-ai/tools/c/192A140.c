
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14192a140(longlong *param_1,longlong *param_2,char param_3,longlong param_4)

{
  longlong lVar1;
  uint *puVar2;
  char cVar3;
  byte bVar4;
  uint uVar5;
  ulonglong uVar6;
  longlong *plVar7;
  longlong *plVar8;
  undefined8 uStackX_8;
  longlong *plStackX_10;
  undefined *puStack_40;
  uint *puStack_38;
  
  plVar8 = (longlong *)0x0;
  if ((param_1 != (longlong *)0x0) &&
     (cVar3 = (**(code **)(*param_1 + 0x48))(), lVar1 = _DAT_142e98bc8, cVar3 != '\0')) {
    if (*(char *)(_DAT_142e98bc8 + 0x7280) == '\0') {
      uVar5 = *(byte *)((longlong)param_1 + 0xed) - 1;
      plVar7 = (longlong *)(ulonglong)uVar5;
      if ((int)uVar5 < 1) {
        plVar7 = plVar8;
      }
      bVar4 = (byte)plVar7;
      if (0xf < (byte)plVar7) {
        bVar4 = 0xf;
      }
      *(byte *)((longlong)param_1 + 0xed) = bVar4;
    }
    else {
      if ((*(byte *)(_DAT_142e98bc8 + 0x7229) != 0) &&
         (uVar5 = *(byte *)(_DAT_142e98bc8 + 0x7229) - 1, uVar5 < 4)) {
        *(char *)(_DAT_142e98bc8 + 0x7229) = (char)uVar5;
      }
      *(undefined1 *)(lVar1 + 0x7281) = 1;
    }
    plVar7 = *(longlong **)(lVar1 + 0xe0);
    if ((((plVar7 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 != '\0')) &&
        ((short)plVar7[1] == (short)param_1[1])) &&
       ((param_3 != '\0' && (*(char *)(lVar1 + 0xea) != '\0')))) {
      FUN_1417275e0();
    }
  }
  if ((param_2 != (longlong *)0x0) &&
     (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 != '\0')) {
    *(uint *)(param_2 + 100) = *(uint *)(param_2 + 100) | 1;
  }
  puStack_40 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_38 = (uint *)0x0;
  }
  else {
    puStack_38 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar2 = puStack_38;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if (param_4 != 0) {
    uStackX_8 = 0;
    plStackX_10 = plVar8;
    if ((*(uint **)(param_4 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar5 = **(uint **)(param_4 + 8);
      if ((_DAT_1434c8630 != 0) && (uVar5 < _DAT_1434c8660)) {
        plStackX_10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar5 * 8);
      }
    }
    FUN_140030340(&puStack_40,&plStackX_10,&uStackX_8);
  }
  if (puVar2 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar2;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (plVar8 = (longlong *)0x0, *puVar2 < _DAT_1434c8660)) {
        plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar2 * 8);
      }
    }
    for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
      *(uint *)(*plVar8 + 800) = *(uint *)(*plVar8 + 800) | 1;
    }
  }
  if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar2);
    FUN_140015180(0x1434c8668,puVar2);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

