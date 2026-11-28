
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6bab0(longlong param_1)

{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  byte bVar15;
  char cVar16;
  ushort uVar17;
  longlong lVar18;
  longlong lVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  longlong lVar22;
  undefined8 uVar23;
  undefined8 *puVar24;
  longlong *plVar25;
  undefined1 *puVar26;
  longlong *plVar27;
  undefined4 uVar28;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uVar12 = _DAT_142e9c960;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  plVar27 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  bVar15 = FUN_141b6b930();
  uStack_34 = (uint)bVar15;
  FUN_141720240(&DAT_142c64650);
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar25 = plVar27;
  if ((ushort)(uVar17 - 1) < 0x1450) {
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
  }
  bVar15 = FUN_141b4bef0(*(undefined4 *)(param_1 + 0xc));
  if ((byte)(bVar15 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar15) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    plVar27 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar15 * 8);
  }
  if ((plVar25 == (longlong *)0x0) ||
     (cVar16 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar16 == '\0')) {
    lVar18 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar18 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar18 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  lVar19 = _DAT_142c0a268;
  puVar26 = (undefined1 *)0x142c65d98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar18);
    lVar19 = _DAT_142c0a268;
  }
  if ((plVar27 == (longlong *)0x0) ||
     (cVar16 = (**(code **)(*plVar27 + 0x48))(plVar27), lVar19 = _DAT_142c0a268, cVar16 == '\0')) {
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar19 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x139 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar19 = FUN_141b44ad0(plVar27);
  }
  puVar26 = (undefined1 *)0x142c65f98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar19);
  }
  if ((_DAT_142e99c98 == 0) || (cVar16 = *(char *)(_DAT_142e99c98 + 0x188), cVar16 == -1)) {
    cVar16 = FUN_1416ac280();
  }
  if (cVar16 != '\x02') {
    if ((_DAT_142e99c98 == 0) || (cVar16 = *(char *)(_DAT_142e99c98 + 0x188), cVar16 == -1)) {
      cVar16 = FUN_1416ac280();
    }
    if (cVar16 != '\x03') {
      uVar23 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar23 = 0x30d68;
      }
      goto LAB_141b6bd3a;
    }
  }
  uVar23 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar23 = 0x30d6e;
  }
LAB_141b6bd3a:
  lVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
  puVar26 = (undefined1 *)0x142c66198;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c66198,0x1fe,lVar18);
  }
  uVar23 = 0x30dcb;
  if (*(int *)(param_1 + 0x10) == 0) {
    uVar23 = 0x30dca;
  }
  uVar23 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
  uVar20 = FUN_140014c70();
  FUN_140014c50(uVar20,auStack_264,0x2000,uVar23);
  lVar18 = 4;
  puVar13 = auStack_4a8;
  puVar14 = (undefined8 *)&uStack_268;
  do {
    puVar24 = puVar14;
    puVar21 = puVar13;
    uVar23 = puVar24[1];
    uVar20 = puVar24[2];
    uVar10 = puVar24[3];
    *puVar21 = *puVar24;
    puVar21[1] = uVar23;
    uVar23 = puVar24[4];
    uVar11 = puVar24[5];
    puVar21[2] = uVar20;
    puVar21[3] = uVar10;
    uVar20 = puVar24[6];
    uVar10 = puVar24[7];
    puVar21[4] = uVar23;
    puVar21[5] = uVar11;
    uVar23 = puVar24[8];
    uVar11 = puVar24[9];
    puVar21[6] = uVar20;
    puVar21[7] = uVar10;
    uVar20 = puVar24[10];
    uVar10 = puVar24[0xb];
    puVar21[8] = uVar23;
    puVar21[9] = uVar11;
    uVar23 = puVar24[0xc];
    uVar11 = puVar24[0xd];
    puVar21[10] = uVar20;
    puVar21[0xb] = uVar10;
    uVar20 = puVar24[0xe];
    uVar10 = puVar24[0xf];
    puVar21[0xc] = uVar23;
    puVar21[0xd] = uVar11;
    puVar21[0xe] = uVar20;
    puVar21[0xf] = uVar10;
    lVar18 = lVar18 + -1;
    puVar13 = puVar21 + 0x10;
    puVar14 = puVar24 + 0x10;
  } while (lVar18 != 0);
  uVar23 = puVar24[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar20 = puVar24[0x12];
  uVar10 = puVar24[0x13];
  puVar21[0x10] = puVar24[0x10];
  puVar21[0x11] = uVar23;
  uVar28 = *(undefined4 *)(puVar24 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar24 + 0xa4);
  uVar4 = *(undefined4 *)(puVar24 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar24 + 0xac);
  puVar21[0x12] = uVar20;
  puVar21[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar24 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar24 + 0xb4);
  uVar8 = *(undefined4 *)(puVar24 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar24 + 0xbc);
  *(undefined4 *)(puVar21 + 0x14) = uVar28;
  *(undefined4 *)((longlong)puVar21 + 0xa4) = uVar3;
  *(undefined4 *)(puVar21 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar21 + 0xac) = uVar5;
  *(undefined4 *)(puVar21 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar21 + 0xb4) = uVar7;
  *(undefined4 *)(puVar21 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar21 + 0xbc) = uVar9;
  FUN_141b46c80(uVar12,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

