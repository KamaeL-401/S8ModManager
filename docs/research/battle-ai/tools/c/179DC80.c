
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_14179dc80(char param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  code *pcVar2;
  float fVar3;
  undefined4 *puVar4;
  longlong *plVar5;
  float fVar6;
  char cVar7;
  byte bVar8;
  int iVar9;
  longlong lVar10;
  undefined8 *puVar11;
  longlong *plVar12;
  ulonglong uVar13;
  undefined4 uVar14;
  uint uVar15;
  byte bVar16;
  int iVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  undefined *puStack_c0;
  undefined4 *puStack_b8;
  longlong *plStack_b0;
  undefined8 uStack_a8;
  ulonglong uStack_90;
  
  if ((param_2 == (longlong *)0x0) ||
     (cVar7 = (**(code **)(*param_2 + 0x48))(param_2,param_2,param_3,param_4,0xfffffffffffffffe),
     fVar3 = _DAT_1427aace8, cVar7 == '\0')) {
    return 0;
  }
  iVar17 = 0;
  uVar15 = 1;
  if (param_1 == '\x01') {
    bVar16 = *(byte *)((longlong)param_2 + 0x119);
    lVar10 = FUN_140685840();
    fVar21 = (float)*(byte *)((longlong)param_2 + 0xaa) *
             (fVar3 - (float)*(int *)(lVar10 + 0x2d90) * (float)bVar16) * _DAT_1427aa48c;
    iVar17 = FUN_14175c1b0(param_2);
    iVar17 = (int)fVar21 + iVar17;
  }
  else {
    if (param_1 == '\x02') {
      bVar16 = *(byte *)((longlong)param_2 + 0x119);
      lVar10 = FUN_140685840();
      iVar17 = *(int *)(lVar10 + 0x2d90);
      bVar8 = *(byte *)((longlong)param_2 + 0xab);
    }
    else if (param_1 == '\x03') {
      bVar16 = *(byte *)((longlong)param_2 + 0x119);
      lVar10 = FUN_140685840();
      iVar17 = *(int *)(lVar10 + 0x2d90);
      bVar8 = *(byte *)((longlong)param_2 + 0xac);
    }
    else if (param_1 == '\x04') {
      bVar16 = *(byte *)((longlong)param_2 + 0x119);
      lVar10 = FUN_140685840();
      iVar17 = *(int *)(lVar10 + 0x2d90);
      bVar8 = *(byte *)((longlong)param_2 + 0xad);
    }
    else {
      if (param_1 != '\x05') goto LAB_14179de1b;
      bVar16 = *(byte *)((longlong)param_2 + 0x119);
      lVar10 = FUN_140685840();
      iVar17 = *(int *)(lVar10 + 0x2d90);
      bVar8 = *(byte *)((longlong)param_2 + 0xae);
    }
    iVar17 = (int)((float)bVar8 * (fVar3 - (float)iVar17 * (float)bVar16) * _DAT_1427aa48c);
  }
  if (iVar17 < 2) {
    iVar17 = 1;
  }
LAB_14179de1b:
  lVar10 = FUN_140685840();
  fVar21 = ((float)*(int *)(lVar10 + 0x33c8) * (float)iVar17) / fVar3;
  puStack_c0 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_b8 = (undefined4 *)0x0;
  }
  else {
    puStack_b8 = (undefined4 *)FUN_140011170(0x1434c8668);
  }
  puVar4 = puStack_b8;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (puVar4 == (undefined4 *)0x0) {
    uVar14 = 0x14000;
  }
  else {
    uVar14 = *puVar4;
  }
  puVar11 = (undefined8 *)FUN_140011050(0x1434c8620,uVar14,1);
  if (puVar11 != (undefined8 *)0x0) {
    *puVar11 = param_2;
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  iVar17 = FUN_14175c040(0xd,&puStack_c0);
  fVar18 = ((float)iVar17 * fVar21) / fVar3;
  fVar20 = 0.0;
  fVar19 = fVar18;
  if ((0.0 < (float)iVar17) && (fVar19 = _DAT_142756574, _DAT_142756574 <= fVar18)) {
    fVar19 = fVar18;
  }
  fVar18 = 0.0;
  plStack_b0 = (longlong *)0x0;
  uStack_a8 = 0;
  plStack_b0 = (longlong *)FUN_14015d890();
  FUN_14175af40(&puStack_c0,&plStack_b0,0x54);
  plVar5 = plStack_b0;
  plVar12 = (longlong *)*plStack_b0;
  fVar22 = 0.0;
  if (plVar12 != plStack_b0) {
    do {
      uStack_90 = plVar12[4];
      fVar6 = (float)(uStack_90 & 0xffffffff);
      if ((float)(uStack_90 & 0xffffffff) <= fVar18) {
        fVar6 = fVar18;
      }
      fVar18 = fVar6;
      plVar12 = (longlong *)*plVar12;
    } while (plVar12 != plStack_b0);
    if ((0.0 < fVar18) && (fVar22 = (fVar18 * fVar21) / fVar3, fVar22 <= _DAT_142756574)) {
      fVar22 = _DAT_142756574;
    }
  }
  iVar17 = 0;
  uVar13 = 1;
  do {
    iVar9 = FUN_1417abbf0(uVar13 & 0xffff);
    if (iVar9 != 0) {
      if ((ushort)((short)uVar13 - 1U) < 500) {
        if (500 < (uVar13 & 0xffff)) {
          FUN_140584f70();
          pcVar2 = (code *)swi(3);
          uVar13 = (*pcVar2)();
          return uVar13;
        }
        plVar12 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar13 & 0xffff) * 8);
      }
      else {
        plVar12 = (longlong *)0x0;
      }
      cVar7 = (**(code **)(*plVar12 + 0x48))(plVar12);
      if (cVar7 != '\0') {
        if (*(char *)((longlong)plVar12 + 0xe) == '\x05') {
          iVar17 = iVar17 + (uint)*(ushort *)((longlong)plVar12 + 0x12);
        }
        if (*(char *)((longlong)plVar12 + 0x14) == '\x05') {
          iVar17 = iVar17 + (uint)*(ushort *)(plVar12 + 3);
        }
        if (*(char *)((longlong)plVar12 + 0x1a) == '\x05') {
          iVar17 = iVar17 + (uint)*(ushort *)((longlong)plVar12 + 0x1e);
        }
      }
    }
    uVar15 = uVar15 + 1;
    uVar13 = (ulonglong)uVar15;
  } while (uVar15 != 0x1f5);
  cVar7 = (**(code **)(*param_2 + 0x48))(param_2);
  if ((cVar7 != '\0') && (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    lVar10 = FUN_140685840();
    fVar20 = ((float)iVar17 * fVar21 * (float)*(int *)(lVar10 + 0x33cc)) / fVar3;
  }
  plVar12 = (longlong *)*plVar5;
  *plVar5 = (longlong)plVar5;
  plVar5[1] = (longlong)plVar5;
  while (plVar12 != plVar5) {
    plVar1 = (longlong *)*plVar12;
    lVar10 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar10 + 0x28) + 0x58))(*(longlong **)(lVar10 + 0x28),plVar12);
    plVar12 = plVar1;
  }
  lVar10 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar10 + 0x28) + 0x58))(*(longlong **)(lVar10 + 0x28),plVar5);
  puVar4 = puStack_b8;
  if ((puStack_b8 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar4);
    FUN_140015180(0x1434c8668,puVar4);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return (ulonglong)(uint)(int)(fVar19 + fVar21 + fVar22 + fVar20);
}

