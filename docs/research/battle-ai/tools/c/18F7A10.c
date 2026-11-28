
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1418f7a10(longlong param_1,longlong *param_2,longlong *param_3,undefined8 *param_4,
                       char param_5,longlong *param_6,char param_7,char param_8)

{
  uint uVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  char cVar5;
  int iVar6;
  undefined4 *puVar7;
  longlong *plVar8;
  longlong lVar9;
  ulonglong uVar10;
  undefined8 uVar11;
  undefined4 uVar12;
  bool bVar13;
  bool bVar14;
  
  if (param_5 != '\0') {
    *param_4 = &UNK_14269d4a0;
    puVar7 = (undefined4 *)param_4[1];
    if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
        puVar7 = (undefined4 *)param_4[1];
      }
      if (puVar7 == (undefined4 *)0x0) {
        uVar12 = 0x14000;
      }
      else {
        uVar12 = *puVar7;
      }
      FUN_140015010(0x1434c8620,uVar12);
      puVar7 = (undefined4 *)FUN_140015180(0x1434c8668,param_4[1]);
      if (_DAT_142e9a6ec != 0) {
        puVar7 = (undefined4 *)LeaveCriticalSection(0x142e9a720);
      }
    }
    param_4[1] = 0;
    return (ulonglong)puVar7 & 0xffffffffffffff00;
  }
  if ((param_6 != (longlong *)0x0) && (cVar5 = (**(code **)(*param_6 + 0x48))(), cVar5 != '\0')) {
    *param_4 = &UNK_14269d4a0;
    puVar7 = (undefined4 *)param_4[1];
    if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
        puVar7 = (undefined4 *)param_4[1];
      }
      if (puVar7 == (undefined4 *)0x0) {
        uVar12 = 0x14000;
      }
      else {
        uVar12 = *puVar7;
      }
      FUN_140015010(0x1434c8620,uVar12);
      puVar7 = (undefined4 *)FUN_140015180(0x1434c8668,param_4[1]);
      if (_DAT_142e9a6ec != 0) {
        puVar7 = (undefined4 *)LeaveCriticalSection(0x142e9a720);
      }
    }
    param_4[1] = 0;
    return (ulonglong)puVar7 & 0xffffffffffffff00;
  }
  if (param_7 != '\0') {
    *param_4 = &UNK_14269d4a0;
    puVar7 = (undefined4 *)param_4[1];
    if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
        puVar7 = (undefined4 *)param_4[1];
      }
      if (puVar7 == (undefined4 *)0x0) {
        uVar12 = 0x14000;
      }
      else {
        uVar12 = *puVar7;
      }
      FUN_140015010(0x1434c8620,uVar12);
      puVar7 = (undefined4 *)FUN_140015180(0x1434c8668,param_4[1]);
      if (_DAT_142e9a6ec != 0) {
        puVar7 = (undefined4 *)LeaveCriticalSection(0x142e9a720);
      }
    }
    param_4[1] = 0;
    return (ulonglong)puVar7 & 0xffffffffffffff00;
  }
  plVar8 = *(longlong **)(param_1 + 0x98);
  if ((plVar8 == (longlong *)0x0) || (cVar5 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar5 == '\0'))
  {
    bVar13 = false;
  }
  else {
    bVar13 = plVar8 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
  }
  if ((*(longlong **)(param_1 + 0x90) != (longlong *)0x0) &&
     (cVar5 = (**(code **)(**(longlong **)(param_1 + 0x90) + 0x48))(), cVar5 != '\0')) {
    plVar8 = *(longlong **)(*(longlong *)(param_1 + 0x90) + 0x20);
    if ((plVar8 == (longlong *)0x0) ||
       (cVar5 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar5 == '\0')) {
      bVar14 = false;
    }
    else {
      bVar14 = plVar8 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
    }
    bVar13 = (bool)(bVar13 | bVar14);
  }
  plVar8 = (longlong *)FUN_1417121d0(param_1);
  if ((plVar8 != (longlong *)0x0) && (cVar5 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar5 != '\0'))
  {
    lVar9 = FUN_1417121d0(param_1);
    plVar8 = *(longlong **)(lVar9 + 0xc0);
    if ((plVar8 == (longlong *)0x0) ||
       (cVar5 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar5 == '\0')) {
      bVar14 = false;
    }
    else {
      bVar14 = plVar8 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
    }
    bVar13 = (bool)(bVar13 | bVar14);
  }
  if ((((param_2 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*param_2 + 0x48))(param_2), cVar5 != '\0')) &&
      (plVar8 = (longlong *)param_2[0x18], plVar8 != (longlong *)0x0)) &&
     ((cVar5 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar5 != '\0' &&
      (plVar8 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
    bVar13 = true;
  }
  if ((param_3 == (longlong *)0x0) ||
     (cVar5 = (**(code **)(*param_3 + 0x48))(param_3), cVar5 == '\0')) {
    bVar14 = false;
  }
  else {
    bVar14 = param_3 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
  }
  if (((uint *)param_4[1] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar1 = *(uint *)param_4[1];
    if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
      plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      goto joined_r0x0001418f7d80;
    }
  }
  plVar8 = (longlong *)0x0;
joined_r0x0001418f7d80:
  for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
    plVar2 = (longlong *)*plVar8;
    if ((((((longlong *)*plVar2 != (longlong *)0x0) &&
          (cVar5 = (**(code **)(*(longlong *)*plVar2 + 0x48))(), cVar5 != '\0')) &&
         ((longlong *)plVar2[3] != (longlong *)0x0)) &&
        (((cVar5 = (**(code **)(*(longlong *)plVar2[3] + 0x48))(), cVar5 != '\0' &&
          (0 < (int)plVar2[5])) &&
         ((plVar3 = (longlong *)*plVar2, plVar3 != (longlong *)0x0 &&
          (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')))))) &&
       ((((cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0' &&
          (plVar3 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) ||
         (((1 < (byte)(*(char *)(plVar3[2] + 8) - 8U) &&
           (((param_8 == '\0' && (((int)plVar2[7] - 2U & 0xfffffffd) == 0)) &&
            (plVar4 = *(longlong **)(plVar3[4] + 0x98), plVar4 != (longlong *)0x0)))) &&
          ((cVar5 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar5 != '\0' &&
           (plVar4 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))))) ||
        ((((1 < (byte)(*(char *)(plVar3[2] + 8) - 8U) &&
           ((param_8 != '\0' && ((int)plVar2[7] == 2)))) &&
          (plVar2 = *(longlong **)(plVar3[3] + 0xc0), plVar2 != (longlong *)0x0)) &&
         ((cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0' &&
          (plVar2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))))))) goto LAB_1418f7f4b;
  }
  if (bVar13 || bVar14) {
LAB_1418f7f4b:
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = *(undefined2 *)(*(longlong *)(_DAT_142e98bc8 + 0xe0) + 8);
    uVar11 = FUN_14171cec0(&DAT_142c64650,0xeaec);
    iVar6 = FUN_140016710(uVar11,0x4d0,0x4ac,0,0x7fffffff,0);
    *param_4 = &UNK_14269d4a0;
    puVar7 = (undefined4 *)param_4[1];
    if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
        puVar7 = (undefined4 *)param_4[1];
      }
      if (puVar7 == (undefined4 *)0x0) {
        uVar12 = 0x14000;
      }
      else {
        uVar12 = *puVar7;
      }
      FUN_140015010(0x1434c8620,uVar12);
      FUN_140015180(0x1434c8668,param_4[1]);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    param_4[1] = 0;
    uVar10 = (ulonglong)(iVar6 != 0);
  }
  else {
    *param_4 = &UNK_14269d4a0;
    puVar7 = (undefined4 *)param_4[1];
    if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
        puVar7 = (undefined4 *)param_4[1];
      }
      if (puVar7 == (undefined4 *)0x0) {
        uVar12 = 0x14000;
      }
      else {
        uVar12 = *puVar7;
      }
      FUN_140015010(0x1434c8620,uVar12);
      puVar7 = (undefined4 *)FUN_140015180(0x1434c8668,param_4[1]);
      if (_DAT_142e9a6ec != 0) {
        puVar7 = (undefined4 *)LeaveCriticalSection(0x142e9a720);
      }
    }
    param_4[1] = 0;
    uVar10 = (ulonglong)puVar7 & 0xffffffffffffff00;
  }
  return uVar10;
}

