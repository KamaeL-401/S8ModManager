
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b79320(longlong param_1)

{
  uint uVar1;
  int iVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  byte bVar8;
  char cVar9;
  ushort uVar10;
  longlong lVar11;
  ulonglong uVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  longlong lVar15;
  longlong lVar16;
  undefined8 *puVar17;
  undefined8 uVar18;
  uint uVar19;
  longlong *plVar20;
  uint uVar21;
  longlong *plVar22;
  undefined1 *puVar23;
  longlong *plVar24;
  longlong *plVar25;
  undefined4 uVar26;
  undefined1 auStack_568 [40];
  undefined8 uStack_540;
  undefined *puStack_538;
  undefined1 auStack_518 [8];
  longlong *plStack_510;
  longlong *plStack_508;
  longlong *plStack_4f0;
  undefined8 auStack_4d8 [72];
  undefined4 uStack_298;
  undefined2 auStack_294 [280];
  uint uStack_64;
  undefined2 uStack_60;
  undefined4 uStack_5c;
  undefined *puStack_58;
  longlong *plStack_50;
  longlong *plStack_48;
  ulonglong uStack_38;
  
  uStack_540 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_568;
  uStack_298 = 100000;
  plVar20 = (longlong *)0x0;
  auStack_294[0] = 0;
  uVar19 = 0;
  uStack_64 = 0;
  uStack_60 = 0;
  uStack_5c = 0;
  uVar10 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar24 = plVar20;
  if ((ushort)(uVar10 - 1) < 0x1450) {
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar10 * 8);
  }
  bVar8 = FUN_141b45980(*(undefined4 *)(param_1 + 8));
  plVar22 = plVar20;
  if ((byte)(bVar8 - 1) < 0x78) {
    if (0x78 < (ulonglong)bVar8) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar22 = *(longlong **)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar8 * 8);
  }
  bVar8 = *(byte *)(param_1 + 0xc);
  plVar25 = plVar20;
  if ((byte)(bVar8 - 1) < 0x16) {
    if (0x16 < (ulonglong)bVar8) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x585528 + (ulonglong)bVar8 * 8);
  }
  uVar21 = uVar19;
  if ((plVar22 != (longlong *)0x0) &&
     (cVar9 = (**(code **)(*plVar22 + 0x48))(plVar22), cVar9 != '\0')) {
    if (plVar25 == (longlong *)0x0) goto LAB_141b797a8;
    cVar9 = (**(code **)(*plVar25 + 0x48))(plVar25);
    if (cVar9 != '\0') {
      FUN_14170f940(plVar22,auStack_518);
      puStack_58 = &UNK_1425955c8;
      puStack_538 = &UNK_1425955c8;
      uVar21 = 0;
      plStack_48 = plStack_508;
      plStack_50 = plStack_510;
joined_r0x000141b794a8:
      if (plStack_50 != plStack_4f0) {
        plVar22 = (longlong *)*plStack_50;
        if (((plVar22 != (longlong *)0x0) &&
            (cVar9 = (**(code **)(*plVar22 + 0x48))(plVar22), cVar9 != '\0')) &&
           ((longlong *)plVar22[3] == plVar25)) {
          plVar20 = (longlong *)(ulonglong)((int)plVar20 + 1);
        }
        do {
          uVar21 = (uint)plVar20;
          plStack_50 = (longlong *)plStack_50[1];
          if (plStack_50 == plStack_48) break;
          cVar9 = (**(code **)(puStack_58 + 8))(&puStack_58);
        } while (cVar9 == '\0');
        goto joined_r0x000141b794a8;
      }
      uVar1 = *(uint *)(param_1 + 0x14);
      iVar2 = *(int *)(param_1 + 0x10);
      if (iVar2 == 0) {
        uStack_64 = (uint)((int)uVar21 < (int)uVar1);
      }
      else if (iVar2 == 1) {
        uStack_64 = (uint)((int)uVar21 <= (int)uVar1);
      }
      else if (iVar2 == 2) {
        uStack_64 = (uint)(uVar21 == uVar1);
      }
      else if (iVar2 == 3) {
        uStack_64 = (uint)((int)uVar1 <= (int)uVar21);
      }
      else {
        uStack_64 = uVar19;
        if (iVar2 == 4) {
          uStack_64 = (uint)((int)uVar1 < (int)uVar21);
        }
      }
    }
  }
  if ((plVar25 == (longlong *)0x0) ||
     (cVar9 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar9 == '\0')) goto LAB_141b797a8;
  FUN_141720240(&DAT_142c64650);
  lVar11 = FUN_141b44550(plVar24);
  puVar23 = (undefined1 *)0x142c65d98;
  for (lVar15 = 0x200; lVar15 != 0; lVar15 = lVar15 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar11 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar11);
  }
  puStack_58 = (undefined *)0x30d4f00030d50;
  plStack_50 = (longlong *)0x30d4d00030d4e;
  plStack_48 = (longlong *)CONCAT44(plStack_48._4_4_,0x30d4c);
  lVar11 = 4;
  uVar12 = (ulonglong)*(uint *)(param_1 + 0x10);
  if (4 < *(uint *)(param_1 + 0x10)) {
    uVar12 = 4;
  }
  lVar15 = FUN_14171cec0(&DAT_142c64650,*(undefined4 *)((longlong)&puStack_58 + uVar12 * 4));
  puVar23 = (undefined1 *)0x142c65f98;
  for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65f98,0x1fe,lVar15);
  }
  lVar15 = FUN_141b44240(plVar25);
  puVar23 = (undefined1 *)0x142c66198;
  for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c66198,0x1fe,lVar15);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x14);
  _DAT_142c65d74 = uVar21;
  cVar9 = FUN_141b4be90();
  if (cVar9 == '\0') {
    uVar18 = 0x30e52;
LAB_141b796e0:
    uVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar18);
    uVar13 = FUN_140014c70();
    FUN_140014c50(uVar13,auStack_294,0x2000,uVar18);
  }
  else {
    iVar2 = *(int *)(param_1 + 0x10);
    if (iVar2 == 0) {
      uVar18 = 0x30e57;
      goto LAB_141b796e0;
    }
    if (iVar2 == 1) {
      uVar18 = 0x30e56;
      goto LAB_141b796e0;
    }
    if (iVar2 == 2) {
      uVar18 = 0x30e55;
      goto LAB_141b796e0;
    }
    if (iVar2 == 3) {
      uVar18 = 0x30e54;
      goto LAB_141b796e0;
    }
    if (iVar2 == 4) {
      uVar18 = 0x30e53;
      goto LAB_141b796e0;
    }
  }
  puVar6 = auStack_4d8;
  puVar7 = (undefined8 *)&uStack_298;
  do {
    puVar17 = puVar7;
    puVar14 = puVar6;
    uVar18 = puVar17[1];
    *puVar14 = *puVar17;
    puVar14[1] = uVar18;
    uVar18 = puVar17[3];
    puVar14[2] = puVar17[2];
    puVar14[3] = uVar18;
    uVar18 = puVar17[5];
    puVar14[4] = puVar17[4];
    puVar14[5] = uVar18;
    uVar18 = puVar17[7];
    puVar14[6] = puVar17[6];
    puVar14[7] = uVar18;
    uVar18 = puVar17[9];
    puVar14[8] = puVar17[8];
    puVar14[9] = uVar18;
    uVar18 = puVar17[0xb];
    puVar14[10] = puVar17[10];
    puVar14[0xb] = uVar18;
    uVar18 = puVar17[0xd];
    puVar14[0xc] = puVar17[0xc];
    puVar14[0xd] = uVar18;
    uVar18 = puVar17[0xf];
    puVar14[0xe] = puVar17[0xe];
    puVar14[0xf] = uVar18;
    lVar11 = lVar11 + -1;
    puVar6 = puVar14 + 0x10;
    puVar7 = puVar17 + 0x10;
  } while (lVar11 != 0);
  uVar18 = puVar17[0x11];
  puVar14[0x10] = puVar17[0x10];
  puVar14[0x11] = uVar18;
  uVar18 = puVar17[0x13];
  puVar14[0x12] = puVar17[0x12];
  puVar14[0x13] = uVar18;
  uVar26 = *(undefined4 *)((longlong)puVar17 + 0xa4);
  uVar4 = *(undefined4 *)(puVar17 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar17 + 0xac);
  *(undefined4 *)(puVar14 + 0x14) = *(undefined4 *)(puVar17 + 0x14);
  *(undefined4 *)((longlong)puVar14 + 0xa4) = uVar26;
  *(undefined4 *)(puVar14 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar14 + 0xac) = uVar5;
  uVar26 = *(undefined4 *)((longlong)puVar17 + 0xb4);
  uVar4 = *(undefined4 *)(puVar17 + 0x17);
  uVar5 = *(undefined4 *)((longlong)puVar17 + 0xbc);
  *(undefined4 *)(puVar14 + 0x16) = *(undefined4 *)(puVar17 + 0x16);
  *(undefined4 *)((longlong)puVar14 + 0xb4) = uVar26;
  *(undefined4 *)(puVar14 + 0x17) = uVar4;
  *(undefined4 *)((longlong)puVar14 + 0xbc) = uVar5;
  FUN_141b46c80(_DAT_142e9c960,auStack_4d8,*(int *)(param_1 + 4) != 0);
LAB_141b797a8:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_568);
  return;
}

