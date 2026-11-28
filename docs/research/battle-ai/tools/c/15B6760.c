
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1415b6760(longlong param_1,longlong *param_2,char param_3)

{
  byte bVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined4 *puVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  longlong lVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  longlong lVar19;
  int iVar20;
  ulonglong uVar21;
  uint in_stack_ffffffffffffff78;
  longlong *plStack_60;
  longlong lStack_58;
  undefined *puStack_50;
  undefined4 *puStack_48;
  
  *(longlong **)(param_1 + 0x1b8) = param_2;
  *(char *)(param_1 + 0x1c8) = param_3;
  if (param_2 == (longlong *)0x0) {
    return;
  }
  cVar5 = (**(code **)(*param_2 + 0x48))(param_2);
  if (cVar5 == '\0') {
    return;
  }
  lVar19 = *(longlong *)(param_1 + 0x1b8);
  *(undefined8 *)(param_1 + 0x1c0) = *(undefined8 *)(lVar19 + 0x20);
  uVar15 = 0;
  if (*(longlong *)(param_1 + 0x1a0) != 0) {
    for (uVar21 = 1; (byte)((char)uVar21 - 1U) < 5; uVar21 = (ulonglong)(byte)((char)uVar21 + 1)) {
      plVar11 = *(longlong **)(param_1 + 0x1a0);
      *(undefined1 *)(uVar21 + 0x334 + (longlong)plVar11) = 0;
      uVar8 = (**(code **)(*plVar11 + 0x240))(plVar11,(int)uVar21 + -1);
      FUN_141d17280(plVar11 + 0x28,uVar8);
      (**(code **)(*(longlong *)plVar11[uVar21 + 0x67] + 0x108))
                ((longlong *)plVar11[uVar21 + 0x67],0);
    }
    lVar19 = *(longlong *)(param_1 + 0x1b8);
    uVar15 = *(undefined8 *)(param_1 + 0x1a0);
  }
  FUN_141617180(uVar15,lVar19);
  uVar15 = 0;
  uVar7 = 0;
  iVar10 = 3;
  uVar6 = 2;
  uVar9 = (uint)*(byte *)(param_1 + 0x1c8);
  if (uVar9 == 1) {
    uVar6 = 1;
    iVar20 = 0;
  }
  else if (uVar9 == 0xb) {
    iVar20 = 0;
  }
  else if (uVar9 == 0x15) {
    uVar6 = 3;
    iVar20 = 0;
  }
  else {
    iVar20 = uVar9 - 0x1f;
    if (iVar20 == 0) {
      uVar6 = 4;
    }
    else {
      uVar6 = uVar7;
      if (iVar20 == 10) {
        uVar6 = 5;
      }
    }
  }
  plStack_60 = (longlong *)0x0;
  lStack_58 = 0;
  plVar11 = (longlong *)FUN_140123cc0(iVar20,0,0);
  plStack_60 = plVar11;
  (**(code **)(**(longlong **)(param_1 + 0x1a8) + 0x108))(*(longlong **)(param_1 + 0x1a8),0);
  if (uVar6 != 0) {
    puStack_50 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_48 = (undefined4 *)0x0;
    }
    else {
      puStack_48 = (undefined4 *)FUN_140011170(0x1434c8668);
    }
    puVar4 = puStack_48;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    uVar16 = *(undefined8 *)(param_1 + 0x1b8);
    if (puVar4 == (undefined4 *)0x0) {
      uVar8 = 0x14000;
    }
    else {
      uVar8 = *puVar4;
    }
    puVar12 = (undefined8 *)FUN_140011050(0x1434c8620,uVar8,1);
    if (puVar12 != (undefined8 *)0x0) {
      *puVar12 = uVar16;
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    in_stack_ffffffffffffff78 = in_stack_ffffffffffffff78 & 0xffffff00;
    FUN_1417a78a0(uVar6,&puStack_50,&plStack_60);
    plVar11 = plStack_60;
    if (lStack_58 == 0) {
      plVar13 = (longlong *)FUN_141798350(uVar6);
      if ((plVar13 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar5 != '\0')) {
        FUN_14162f870(*(undefined8 *)(param_1 + 0x1a8),plVar13,0,1,in_stack_ffffffffffffff78);
        goto LAB_1415b6a20;
      }
    }
    else {
      bVar1 = *(byte *)(*plStack_60 + 0x10);
      if ((byte)(bVar1 - 1) < 0x96) {
        if (0x96 < (ulonglong)bVar1) {
          FUN_140584f70();
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        uVar15 = *(undefined8 *)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)bVar1 * 8);
      }
      FUN_14162cb10(*(undefined8 *)(param_1 + 0x1a8),uVar15,*(undefined8 *)(param_1 + 0x1b8),1);
LAB_1415b6a20:
      (**(code **)(**(longlong **)(param_1 + 0x1a8) + 0x108))(*(longlong **)(param_1 + 0x1a8),1);
    }
    puVar4 = puStack_48;
    if ((puStack_48 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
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
  lVar19 = param_1 + 0x140;
  if (4 < *(int *)(param_1 + 0x150)) {
    plVar13 = (longlong *)FUN_141d15440(lVar19,4);
    if (plVar13 == (longlong *)0x0) {
      plVar13 = (longlong *)func_0x000141d15980(lVar19,4);
    }
    plVar2 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0x20);
    if ((plVar2 != (longlong *)0x0) &&
       ((puVar12 = (undefined8 *)(**(code **)(*plVar2 + 0x88))(plVar2,0,0),
        *(char *)((longlong)plVar2 + 0x112) != '\x01' ||
        (lVar14 = (**(code **)*puVar12)(puVar12), lVar14 != 0)))) {
      *(uint *)((longlong)plVar2 + 0x104) = *(uint *)((longlong)plVar2 + 0x104) | 0x40;
    }
    if (plVar13 != (longlong *)0x0) {
      (**(code **)(*plVar13 + 0x108))(plVar13,0);
    }
  }
  if ((*(char *)(param_1 + 0x1c8) == '\x1f') &&
     (cVar5 = *(char *)(*(longlong *)(param_1 + 0x1c0) + 0x105), cVar5 != '\0')) {
    FUN_141d174b0(lVar19,4,1);
    FUN_141d17640(lVar19,4,(cVar5 == '\x03') + 0x226,param_1,1);
  }
  uVar15 = 0;
  if (param_3 == '\x01') {
    uVar15 = 1;
  }
  else if (param_3 == '\v') {
    uVar15 = 2;
  }
  else if (param_3 == '\x15') {
    uVar15 = 4;
  }
  else if (param_3 == '\x1f') {
    uVar15 = 3;
  }
  else if (param_3 == ')') {
    uVar15 = 5;
  }
  uVar15 = FUN_1417983f0(uVar15);
  FUN_141d17190(lVar19,3,uVar15,1);
  FUN_141d17280(lVar19,3,5);
  cVar5 = *(char *)(param_1 + 0x1c8);
  if (cVar5 == '\x01') {
    iVar10 = 1;
  }
  else if (cVar5 == '\v') {
    iVar10 = 2;
  }
  else if (cVar5 == '\x15') {
    iVar10 = 4;
  }
  else if (cVar5 != '\x1f') {
    if (cVar5 != ')') goto LAB_1415b6ed3;
    iVar10 = 5;
  }
  lVar14 = *(longlong *)(param_1 + 0x1c0);
  if (iVar10 == 1) {
    uVar6 = *(ushort *)(lVar14 + 0xce);
  }
  else if (iVar10 == 2) {
    uVar6 = *(ushort *)(lVar14 + 0xd2);
  }
  else if (iVar10 == 3) {
    uVar6 = (ushort)*(byte *)(lVar14 + 0xde);
  }
  else if (iVar10 == 4) {
    uVar6 = *(ushort *)(lVar14 + 0xd6);
  }
  else {
    uVar6 = uVar7;
    if (iVar10 == 5) {
      uVar6 = *(ushort *)(lVar14 + 0xda);
    }
  }
  uVar15 = FUN_1417f4470();
  uVar15 = FUN_140014490(uVar15);
  uVar16 = FUN_140014c70();
  FUN_140014c50(uVar16,uVar15,0x2000,&UNK_1420a6e3c,uVar6);
  FUN_141d17190(lVar19,7,uVar15);
  lVar14 = *(longlong *)(param_1 + 0x1c0);
  if (iVar10 == 1) {
    uVar7 = *(ushort *)(lVar14 + 0xce);
  }
  else if (iVar10 == 2) {
    uVar7 = *(ushort *)(lVar14 + 0xd2);
  }
  else if (iVar10 == 3) {
    uVar7 = (ushort)*(byte *)(lVar14 + 0xde);
  }
  else if (iVar10 == 4) {
    uVar7 = *(ushort *)(lVar14 + 0xd6);
  }
  else if (iVar10 == 5) {
    uVar7 = *(ushort *)(lVar14 + 0xda);
  }
  uVar9 = FUN_141798550(lVar14,*(undefined1 *)(param_1 + 0x1c8),*(undefined8 *)(param_1 + 0x1b8),0,
                        100,0,0);
  iVar10 = FUN_14179cfb0(*(undefined8 *)(param_1 + 0x1c0),*(undefined1 *)(param_1 + 0x1c8));
  if (((int)uVar9 < iVar10) && (uVar9 == uVar7)) {
    uVar9 = uVar9 + 1;
  }
  iVar20 = uVar9 - uVar7;
  uVar15 = FUN_1417f4470();
  uVar15 = FUN_140014490(uVar15);
  uVar16 = FUN_1417f4470();
  uVar16 = FUN_140014490(uVar16);
  uVar17 = FUN_1417f4470();
  uVar17 = FUN_140014490(uVar17);
  uVar18 = FUN_140014c70();
  FUN_140014c50(uVar18,uVar17,0x2000,&UNK_1420a6e3c,uVar9);
  FUN_141ebb440(uVar15,uVar17,0x100);
  lVar14 = _DAT_142c0a268;
  if (iVar20 < 0) {
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar14 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar14 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x1f2 + lVar14) +
               lVar14;
    }
  }
  else if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
          (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar14 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    lVar14 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x219 + lVar14) +
             lVar14;
  }
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,uVar16,0x100,lVar14,iVar20);
  FUN_141ebb440(uVar15,uVar16,0x100);
  FUN_141d17190(lVar19,5,uVar15);
  if (iVar20 == 0) {
    uVar8 = 1;
LAB_1415b6e88:
    FUN_141d17280(lVar19,5,uVar8);
  }
  else {
    if (0 < iVar20) {
      uVar8 = 7;
      goto LAB_1415b6e88;
    }
    if (iVar20 < 0) {
      uVar8 = 9;
      goto LAB_1415b6e88;
    }
  }
  if (-1 < iVar10) {
    FUN_14162eac0(*(undefined8 *)(param_1 + 0x1b0),(uint)uVar7,iVar10);
    FUN_14162be40(*(undefined8 *)(param_1 + 0x1b0),uVar9,iVar10);
  }
  FUN_141d174b0(lVar19,8,1);
LAB_1415b6ed3:
  plVar13 = (longlong *)*plVar11;
  *plVar11 = (longlong)plVar11;
  plVar11[1] = (longlong)plVar11;
  while (plVar13 != plVar11) {
    plVar2 = (longlong *)*plVar13;
    lVar19 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar19 + 0x28) + 0x58))(*(longlong **)(lVar19 + 0x28),plVar13);
    plVar13 = plVar2;
  }
  lVar19 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar19 + 0x28) + 0x58))(*(longlong **)(lVar19 + 0x28),plVar11);
  return;
}

