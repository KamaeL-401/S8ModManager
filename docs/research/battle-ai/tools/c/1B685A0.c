
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b685a0(longlong param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  uint *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  char cVar7;
  ushort uVar8;
  uint uVar9;
  longlong lVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  longlong lVar13;
  undefined8 uVar14;
  undefined8 *puVar15;
  longlong *plVar16;
  int iVar17;
  undefined1 *puVar18;
  undefined4 uVar19;
  undefined1 auStack_4e8 [40];
  undefined *puStack_4c0;
  uint *puStack_4b8;
  undefined8 uStack_4b0;
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_4b0 = 0xfffffffffffffffe;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  uVar8 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar16 = (longlong *)0x0;
  if ((ushort)(uVar8 - 1) < 0x1450) {
    plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8);
  }
  iVar17 = 3;
  if ((plVar16 != (longlong *)0x0) &&
     (cVar7 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar7 != '\0')) {
    iVar17 = 3;
    if ((char)plVar16[6] == '\x01') {
      iVar17 = 1;
    }
  }
  uVar3 = _DAT_142e9c960;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  puStack_4c0 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_4b8 = (uint *)0x0;
  }
  else {
    puStack_4b8 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar4 = puStack_4b8;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_1417b88d0(plVar16,2,&puStack_4c0,0);
  if (puVar4 == (uint *)0x0) {
    uVar9 = 0x14000;
  }
  else {
    uVar9 = *puVar4;
  }
  uStack_34 = (uint)(iVar17 != *(int *)(_DAT_1434c8648 + (ulonglong)uVar9 * 8));
  FUN_141720240(&DAT_142c64650);
  if ((plVar16 == (longlong *)0x0) ||
     (cVar7 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar7 == '\0')) {
    lVar10 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar10 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar10 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + lVar10) +
               lVar10;
    }
  }
  else {
    lVar10 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  puVar18 = (undefined1 *)0x142c65d98;
  for (lVar13 = 0x200; lVar13 != 0; lVar13 = lVar13 + -1) {
    *puVar18 = 0;
    puVar18 = puVar18 + 1;
  }
  if (lVar10 != 0) {
    FUN_140014c70();
    uVar19 = FUN_140014c70();
    FUN_140014510(uVar19,0x142c65d98,0x1fe,lVar10);
  }
  if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
    cVar7 = FUN_1416ac280();
  }
  if (cVar7 != '\x02') {
    if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
      cVar7 = FUN_1416ac280();
    }
    if (cVar7 != '\x03') {
      uVar14 = 0x30d6b;
      if (*(int *)(param_1 + 4) != 0) {
        uVar14 = 0x30d6c;
      }
      goto LAB_141b6880a;
    }
  }
  uVar14 = 0x30d65;
  if (*(int *)(param_1 + 4) != 0) {
    uVar14 = 0x30d66;
  }
LAB_141b6880a:
  lVar10 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar14);
  puVar18 = (undefined1 *)0x142c65f98;
  for (lVar13 = 0x200; lVar13 != 0; lVar13 = lVar13 + -1) {
    *puVar18 = 0;
    puVar18 = puVar18 + 1;
  }
  if (lVar10 != 0) {
    FUN_140014c70();
    uVar19 = FUN_140014c70();
    FUN_140014510(uVar19,0x142c65f98,0x1fe,lVar10);
  }
  uVar14 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e2d);
  uVar11 = FUN_140014c70();
  FUN_140014c50(uVar11,auStack_264,0x2000,uVar14);
  lVar10 = 4;
  puVar5 = auStack_4a8;
  puVar6 = (undefined8 *)&uStack_268;
  do {
    puVar15 = puVar6;
    puVar12 = puVar5;
    uVar14 = puVar15[1];
    *puVar12 = *puVar15;
    puVar12[1] = uVar14;
    uVar14 = puVar15[3];
    puVar12[2] = puVar15[2];
    puVar12[3] = uVar14;
    uVar14 = puVar15[5];
    puVar12[4] = puVar15[4];
    puVar12[5] = uVar14;
    uVar14 = puVar15[7];
    puVar12[6] = puVar15[6];
    puVar12[7] = uVar14;
    uVar14 = puVar15[9];
    puVar12[8] = puVar15[8];
    puVar12[9] = uVar14;
    uVar14 = puVar15[0xb];
    puVar12[10] = puVar15[10];
    puVar12[0xb] = uVar14;
    uVar14 = puVar15[0xd];
    puVar12[0xc] = puVar15[0xc];
    puVar12[0xd] = uVar14;
    uVar14 = puVar15[0xf];
    puVar12[0xe] = puVar15[0xe];
    puVar12[0xf] = uVar14;
    lVar10 = lVar10 + -1;
    puVar5 = puVar12 + 0x10;
    puVar6 = puVar15 + 0x10;
  } while (lVar10 != 0);
  uVar14 = puVar15[0x11];
  puVar12[0x10] = puVar15[0x10];
  puVar12[0x11] = uVar14;
  uVar14 = puVar15[0x13];
  puVar12[0x12] = puVar15[0x12];
  puVar12[0x13] = uVar14;
  uVar19 = *(undefined4 *)((longlong)puVar15 + 0xa4);
  uVar1 = *(undefined4 *)(puVar15 + 0x15);
  uVar2 = *(undefined4 *)((longlong)puVar15 + 0xac);
  *(undefined4 *)(puVar12 + 0x14) = *(undefined4 *)(puVar15 + 0x14);
  *(undefined4 *)((longlong)puVar12 + 0xa4) = uVar19;
  *(undefined4 *)(puVar12 + 0x15) = uVar1;
  *(undefined4 *)((longlong)puVar12 + 0xac) = uVar2;
  uVar19 = *(undefined4 *)((longlong)puVar15 + 0xb4);
  uVar1 = *(undefined4 *)(puVar15 + 0x17);
  uVar2 = *(undefined4 *)((longlong)puVar15 + 0xbc);
  *(undefined4 *)(puVar12 + 0x16) = *(undefined4 *)(puVar15 + 0x16);
  *(undefined4 *)((longlong)puVar12 + 0xb4) = uVar19;
  *(undefined4 *)(puVar12 + 0x17) = uVar1;
  *(undefined4 *)((longlong)puVar12 + 0xbc) = uVar2;
  FUN_141b46c80(uVar3,auStack_4a8,*(int *)(param_1 + 4) != 0);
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
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4e8);
  return;
}

