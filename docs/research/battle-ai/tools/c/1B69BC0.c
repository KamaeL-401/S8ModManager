
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b69bc0(longlong param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  char cVar13;
  undefined1 uVar14;
  ushort uVar15;
  longlong lVar16;
  longlong lVar17;
  ulonglong uVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  undefined8 *puVar22;
  undefined8 uVar23;
  longlong *plVar24;
  longlong *plVar25;
  undefined1 *puVar26;
  undefined4 uVar27;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  undefined4 uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  undefined4 auStack_38 [6];
  ulonglong uStack_20;
  
  uStack_20 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  plVar24 = (longlong *)0x0;
  uStack_278 = 100000;
  auStack_274[0] = 0;
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar25 = plVar24;
  if ((ushort)(uVar15 - 1) < 0x1450) {
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8);
  }
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 0xc),0);
  if ((ushort)(uVar15 - 1) < 0x1450) {
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8);
  }
  lVar16 = _DAT_142e98bc8 + 0x72c8;
  if ((((((plVar25 != (longlong *)0x0) &&
         (cVar13 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar13 != '\0')) &&
        (plVar24 != (longlong *)0x0)) &&
       (cVar13 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar13 != '\0')) &&
      ((((longlong *)plVar25[2] == (longlong *)0x0 ||
        (cVar13 = (**(code **)(*(longlong *)plVar25[2] + 0x48))(), cVar13 == '\0')) ||
       (*(char *)(plVar25[2] + 8) != '\r')))) &&
     ((((longlong *)plVar24[2] == (longlong *)0x0 ||
       (cVar13 = (**(code **)(*(longlong *)plVar24[2] + 0x48))(), cVar13 == '\0')) ||
      (*(char *)(plVar24[2] + 8) != '\r')))) {
    uVar14 = FUN_141712670(lVar16,(short)plVar25[1],(short)plVar24[1]);
    cVar13 = FUN_1417b0ab0(uVar14);
    uStack_44 = func_0x000141b8f4c0((int)cVar13,*(undefined4 *)(param_1 + 0x14),
                                    *(undefined4 *)(param_1 + 0x10));
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar25 == (longlong *)0x0) ||
     (cVar13 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar13 == '\0')) {
    lVar16 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  lVar17 = _DAT_142c0a268;
  puVar26 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar16);
    lVar17 = _DAT_142c0a268;
  }
  if ((plVar24 == (longlong *)0x0) ||
     (cVar13 = (**(code **)(*plVar24 + 0x48))(plVar24), lVar17 = _DAT_142c0a268, cVar13 == '\0')) {
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar17 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar17 = FUN_141b44e40(*(undefined4 *)(param_1 + 0xc));
  }
  puVar26 = (undefined1 *)0x142c65f98;
  for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar17);
  }
  lVar16 = FUN_1417ba150(*(undefined1 *)(param_1 + 0x14));
  puVar26 = (undefined1 *)0x142c66198;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c66198,0x1fe,lVar16);
  }
  auStack_38[0] = 0x30d5a;
  lVar16 = 4;
  auStack_38[1] = 0x30d59;
  uVar18 = (ulonglong)*(uint *)(param_1 + 0x10);
  if (4 < *(uint *)(param_1 + 0x10)) {
    uVar18 = 4;
  }
  auStack_38[2] = 0x30d58;
  auStack_38[3] = 0x30d57;
  auStack_38[4] = 0x30d56;
  lVar17 = FUN_14171cec0(&DAT_142c64650,auStack_38[uVar18]);
  puVar26 = (undefined1 *)0x142c66398;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c66398,0x1fe,lVar17);
  }
  cVar13 = FUN_141b4be90();
  if (cVar13 == '\0') {
    uVar23 = 0x30e6f;
  }
  else if ((*(int *)(param_1 + 0x10) - 1U & 0xfffffffd) == 0) {
    uVar23 = 0x30e71;
  }
  else if (*(int *)(param_1 + 4) == 0) {
    uVar23 = 0x30e70;
  }
  else {
    uVar23 = 0x30e72;
  }
  uVar23 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
  uVar19 = FUN_140014c70();
  FUN_140014c50(uVar19,auStack_274,0x2000,uVar23);
  puVar11 = auStack_4b8;
  puVar12 = (undefined8 *)&uStack_278;
  do {
    puVar22 = puVar12;
    puVar20 = puVar11;
    uVar23 = puVar22[1];
    uVar19 = puVar22[2];
    uVar9 = puVar22[3];
    *puVar20 = *puVar22;
    puVar20[1] = uVar23;
    uVar23 = puVar22[4];
    uVar10 = puVar22[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar9;
    uVar19 = puVar22[6];
    uVar9 = puVar22[7];
    puVar20[4] = uVar23;
    puVar20[5] = uVar10;
    uVar23 = puVar22[8];
    uVar10 = puVar22[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar9;
    uVar19 = puVar22[10];
    uVar9 = puVar22[0xb];
    puVar20[8] = uVar23;
    puVar20[9] = uVar10;
    uVar23 = puVar22[0xc];
    uVar10 = puVar22[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar9;
    uVar19 = puVar22[0xe];
    uVar9 = puVar22[0xf];
    puVar20[0xc] = uVar23;
    puVar20[0xd] = uVar10;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar9;
    lVar16 = lVar16 + -1;
    puVar11 = puVar20 + 0x10;
    puVar12 = puVar22 + 0x10;
  } while (lVar16 != 0);
  uVar23 = puVar22[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar19 = puVar22[0x12];
  uVar9 = puVar22[0x13];
  puVar20[0x10] = puVar22[0x10];
  puVar20[0x11] = uVar23;
  uVar27 = *(undefined4 *)(puVar22 + 0x14);
  uVar2 = *(undefined4 *)((longlong)puVar22 + 0xa4);
  uVar3 = *(undefined4 *)(puVar22 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar22 + 0xac);
  puVar20[0x12] = uVar19;
  puVar20[0x13] = uVar9;
  uVar5 = *(undefined4 *)(puVar22 + 0x16);
  uVar6 = *(undefined4 *)((longlong)puVar22 + 0xb4);
  uVar7 = *(undefined4 *)(puVar22 + 0x17);
  uVar8 = *(undefined4 *)((longlong)puVar22 + 0xbc);
  *(undefined4 *)(puVar20 + 0x14) = uVar27;
  *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar2;
  *(undefined4 *)(puVar20 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar20 + 0xac) = uVar4;
  *(undefined4 *)(puVar20 + 0x16) = uVar5;
  *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar6;
  *(undefined4 *)(puVar20 + 0x17) = uVar7;
  *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar8;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar1 != 0);
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_4e8);
  return;
}

