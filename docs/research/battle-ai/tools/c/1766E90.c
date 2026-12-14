
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141766e90(longlong *param_1,char param_2)

{
  longlong *plVar1;
  code *pcVar2;
  float fVar3;
  float fVar4;
  undefined4 *puVar5;
  longlong *plVar6;
  char cVar7;
  byte bVar8;
  int iVar9;
  int iVar10;
  longlong lVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  ulonglong uVar14;
  undefined4 uVar15;
  uint uVar16;
  byte bVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  undefined *puStack_a0;
  undefined4 *puStack_98;
  longlong *plStack_90;
  undefined8 uStack_88;
  ulonglong uStack_70;
  
  if ((param_1 == (longlong *)0x0) ||
     (cVar7 = (**(code **)(*param_1 + 0x48))(), fVar4 = _DAT_1427aace8, cVar7 == '\0')) {
    return 0;
  }
  fVar18 = 0.0;
  uVar16 = 1;
  if (param_2 == '\x01') {
    bVar17 = *(byte *)((longlong)param_1 + 0x119);
    lVar11 = FUN_140685840();
    fVar18 = (float)*(byte *)((longlong)param_1 + 0xaa) *
             (fVar4 - (float)*(int *)(lVar11 + 0x2d90) * (float)bVar17) * _DAT_1427aa48c;
    iVar9 = FUN_14175c1b0(param_1);
    iVar9 = iVar9 + (int)fVar18;
    if (iVar9 < 2) {
      iVar9 = 1;
    }
  }
  else {
    if (param_2 == '\x02') {
      bVar17 = *(byte *)((longlong)param_1 + 0x119);
      lVar11 = FUN_140685840();
      iVar9 = *(int *)(lVar11 + 0x2d90);
      bVar8 = *(byte *)((longlong)param_1 + 0xab);
    }
    else if (param_2 == '\x03') {
      bVar17 = *(byte *)((longlong)param_1 + 0x119);
      lVar11 = FUN_140685840();
      iVar9 = *(int *)(lVar11 + 0x2d90);
      bVar8 = *(byte *)((longlong)param_1 + 0xac);
    }
    else if (param_2 == '\x04') {
      bVar17 = *(byte *)((longlong)param_1 + 0x119);
      lVar11 = FUN_140685840();
      iVar9 = *(int *)(lVar11 + 0x2d90);
      bVar8 = *(byte *)((longlong)param_1 + 0xad);
    }
    else {
      if (param_2 != '\x05') goto LAB_141767030;
      bVar17 = *(byte *)((longlong)param_1 + 0x119);
      lVar11 = FUN_140685840();
      iVar9 = *(int *)(lVar11 + 0x2d90);
      bVar8 = *(byte *)((longlong)param_1 + 0xae);
    }
    iVar9 = (int)((float)bVar8 * (fVar4 - (float)iVar9 * (float)bVar17) * _DAT_1427aa48c);
    if (iVar9 < 2) {
      iVar9 = 1;
    }
  }
  fVar18 = (float)iVar9;
LAB_141767030:
  lVar11 = FUN_140685840();
  fVar18 = ((float)*(int *)(lVar11 + 0x33c0) * fVar18) / fVar4;
  puStack_a0 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_98 = (undefined4 *)0x0;
  }
  else {
    puStack_98 = (undefined4 *)FUN_140011170(0x1434c8668);
  }
  puVar5 = puStack_98;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (puVar5 == (undefined4 *)0x0) {
    uVar15 = 0x14000;
  }
  else {
    uVar15 = *puVar5;
  }
  puVar12 = (undefined8 *)FUN_140011050(0x1434c8620,uVar15,1);
  if (puVar12 != (undefined8 *)0x0) {
    *puVar12 = param_1;
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  iVar9 = FUN_14175c040(0xd,&puStack_a0);
  fVar20 = ((float)iVar9 * fVar18) / fVar4;
  fVar21 = fVar20;
  if ((0.0 < (float)iVar9) && (fVar21 = _DAT_142756574, _DAT_142756574 <= fVar20)) {
    fVar21 = fVar20;
  }
  fVar19 = 0.0;
  plStack_90 = (longlong *)0x0;
  uStack_88 = 0;
  plStack_90 = (longlong *)FUN_14015d890();
  FUN_14175af40(&puStack_a0,&plStack_90,0x54);
  plVar6 = plStack_90;
  plVar13 = (longlong *)*plStack_90;
  fVar20 = 0.0;
  if (plVar13 != plStack_90) {
    do {
      uStack_70 = plVar13[4];
      fVar3 = (float)(uStack_70 & 0xffffffff);
      if ((float)(uStack_70 & 0xffffffff) <= fVar19) {
        fVar3 = fVar19;
      }
      plVar13 = (longlong *)*plVar13;
      fVar19 = fVar3;
    } while (plVar13 != plStack_90);
    if ((0.0 < fVar3) && (fVar20 = (fVar3 * fVar18) / fVar4, fVar20 <= _DAT_142756574)) {
      fVar20 = _DAT_142756574;
    }
  }
  iVar9 = 0;
  uVar14 = 1;
  do {
    iVar10 = FUN_1417abbf0(uVar14 & 0xffff);
    if (iVar10 != 0) {
      if ((ushort)((short)uVar14 - 1U) < 500) {
        if (500 < (uVar14 & 0xffff)) {
          FUN_140584f70();
          pcVar2 = (code *)swi(3);
          uVar14 = (*pcVar2)();
          return uVar14;
        }
        plVar13 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar14 & 0xffff) * 8);
      }
      else {
        plVar13 = (longlong *)0x0;
      }
      cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13);
      if (cVar7 != '\0') {
        if (*(char *)((longlong)plVar13 + 0xe) == '\x05') {
          iVar9 = iVar9 + (uint)*(ushort *)((longlong)plVar13 + 0x12);
        }
        if (*(char *)((longlong)plVar13 + 0x14) == '\x05') {
          iVar9 = iVar9 + (uint)*(ushort *)(plVar13 + 3);
        }
        if (*(char *)((longlong)plVar13 + 0x1a) == '\x05') {
          iVar9 = iVar9 + (uint)*(ushort *)((longlong)plVar13 + 0x1e);
        }
      }
    }
    uVar16 = uVar16 + 1;
    uVar14 = (ulonglong)uVar16;
  } while (uVar16 != 0x1f5);
  lVar11 = FUN_140685840();
  iVar10 = *(int *)(lVar11 + 0x33c4);
  plVar13 = (longlong *)*plVar6;
  *plVar6 = (longlong)plVar6;
  plVar6[1] = (longlong)plVar6;
  while (plVar13 != plVar6) {
    plVar1 = (longlong *)*plVar13;
    lVar11 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar11 + 0x28) + 0x58))(*(longlong **)(lVar11 + 0x28),plVar13);
    plVar13 = plVar1;
  }
  lVar11 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar11 + 0x28) + 0x58))(*(longlong **)(lVar11 + 0x28),plVar6);
  puVar5 = puStack_98;
  if ((puStack_98 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar5);
    FUN_140015180(0x1434c8668,puVar5);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return (ulonglong)
         (uint)(int)(fVar21 + fVar18 + fVar20 + ((float)iVar9 * fVar18 * (float)iVar10) / fVar4);
}

