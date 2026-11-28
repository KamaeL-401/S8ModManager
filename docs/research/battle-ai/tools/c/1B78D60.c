
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b78d60(longlong param_1)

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
  char cVar10;
  ushort uVar11;
  longlong lVar12;
  ulonglong uVar13;
  undefined8 uVar14;
  undefined8 *puVar15;
  longlong lVar16;
  longlong lVar17;
  undefined8 *puVar18;
  undefined8 uVar19;
  uint uVar20;
  longlong *plVar21;
  uint uVar22;
  longlong *plVar23;
  undefined1 *puVar24;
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
  plVar21 = (longlong *)0x0;
  auStack_294[0] = 0;
  uVar20 = 0;
  uStack_64 = 0;
  uStack_60 = 0;
  uStack_5c = 0;
  uVar11 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar25 = plVar21;
  if ((ushort)(uVar11 - 1) < 0x1450) {
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar11 * 8);
  }
  bVar8 = FUN_141b45980(*(undefined4 *)(param_1 + 8));
  plVar23 = plVar21;
  if ((byte)(bVar8 - 1) < 0x78) {
    if (0x78 < (ulonglong)bVar8) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar8 * 8);
  }
  cVar10 = *(char *)(param_1 + 0xc);
  uVar22 = uVar20;
  if ((plVar23 != (longlong *)0x0) &&
     (cVar9 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar9 != '\0')) {
    FUN_14170f940(plVar23,auStack_518);
    puStack_58 = &UNK_1425955c8;
    puStack_538 = &UNK_1425955c8;
    uVar22 = 0;
    plStack_48 = plStack_508;
    plStack_50 = plStack_510;
joined_r0x000141b78eac:
    if (plStack_50 != plStack_4f0) {
      plVar23 = (longlong *)*plStack_50;
      if ((((plVar23 != (longlong *)0x0) &&
           (cVar9 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar9 != '\0')) &&
          ((longlong *)plVar23[3] != (longlong *)0x0)) &&
         ((cVar9 = (**(code **)(*(longlong *)plVar23[3] + 0x48))(), cVar9 != '\0' &&
          (*(char *)(plVar23[3] + 0x11) == cVar10)))) {
        plVar21 = (longlong *)(ulonglong)((int)plVar21 + 1);
      }
      do {
        uVar22 = (uint)plVar21;
        plStack_50 = (longlong *)plStack_50[1];
        if (plStack_50 == plStack_48) break;
        cVar9 = (**(code **)(puStack_58 + 8))(&puStack_58);
      } while (cVar9 == '\0');
      goto joined_r0x000141b78eac;
    }
    uVar1 = *(uint *)(param_1 + 0x14);
    iVar2 = *(int *)(param_1 + 0x10);
    if (iVar2 == 0) {
      uStack_64 = (uint)((int)uVar22 < (int)uVar1);
    }
    else if (iVar2 == 1) {
      uStack_64 = (uint)((int)uVar22 <= (int)uVar1);
    }
    else if (iVar2 == 2) {
      uStack_64 = (uint)(uVar22 == uVar1);
    }
    else if (iVar2 == 3) {
      uStack_64 = (uint)((int)uVar1 <= (int)uVar22);
    }
    else {
      uStack_64 = uVar20;
      if (iVar2 == 4) {
        uStack_64 = (uint)((int)uVar1 < (int)uVar22);
      }
    }
  }
  FUN_141720240(&DAT_142c64650);
  lVar12 = FUN_141b44550(plVar25);
  puVar24 = (undefined1 *)0x142c65d98;
  for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar12 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar12);
  }
  puStack_58 = (undefined *)0x30d4f00030d50;
  plStack_50 = (longlong *)0x30d4d00030d4e;
  plStack_48 = (longlong *)CONCAT44(plStack_48._4_4_,0x30d4c);
  lVar12 = 4;
  uVar13 = (ulonglong)*(uint *)(param_1 + 0x10);
  if (4 < *(uint *)(param_1 + 0x10)) {
    uVar13 = 4;
  }
  lVar16 = FUN_14171cec0(&DAT_142c64650,*(undefined4 *)((longlong)&puStack_58 + uVar13 * 4));
  puVar24 = (undefined1 *)0x142c65f98;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65f98,0x1fe,lVar16);
  }
  lVar16 = FUN_141b44000(cVar10);
  puVar24 = (undefined1 *)0x142c66198;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c66198,0x1fe,lVar16);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x14);
  _DAT_142c65d74 = uVar22;
  if ((_DAT_142e99c98 == 0) || (cVar10 = *(char *)(_DAT_142e99c98 + 0x188), cVar10 == -1)) {
    cVar10 = FUN_1416ac280();
  }
  if (cVar10 == '\0') {
LAB_141b79129:
    uVar19 = 0x30e52;
  }
  else {
    if ((_DAT_142e99c98 == 0) || (cVar10 = *(char *)(_DAT_142e99c98 + 0x188), cVar10 == -1)) {
      cVar10 = FUN_1416ac280();
    }
    if (cVar10 == '\x04') goto LAB_141b79129;
    iVar2 = *(int *)(param_1 + 0x10);
    if (iVar2 == 0) {
      uVar19 = 0x30e57;
    }
    else if (iVar2 == 1) {
      uVar19 = 0x30e56;
    }
    else if (iVar2 == 2) {
      uVar19 = 0x30e55;
    }
    else if (iVar2 == 3) {
      uVar19 = 0x30e54;
    }
    else {
      if (iVar2 != 4) goto LAB_141b7915f;
      uVar19 = 0x30e53;
    }
  }
  uVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar19);
  uVar14 = FUN_140014c70();
  FUN_140014c50(uVar14,auStack_294,0x2000,uVar19);
LAB_141b7915f:
  puVar6 = auStack_4d8;
  puVar7 = (undefined8 *)&uStack_298;
  do {
    puVar18 = puVar7;
    puVar15 = puVar6;
    uVar19 = puVar18[1];
    *puVar15 = *puVar18;
    puVar15[1] = uVar19;
    uVar19 = puVar18[3];
    puVar15[2] = puVar18[2];
    puVar15[3] = uVar19;
    uVar19 = puVar18[5];
    puVar15[4] = puVar18[4];
    puVar15[5] = uVar19;
    uVar19 = puVar18[7];
    puVar15[6] = puVar18[6];
    puVar15[7] = uVar19;
    uVar19 = puVar18[9];
    puVar15[8] = puVar18[8];
    puVar15[9] = uVar19;
    uVar19 = puVar18[0xb];
    puVar15[10] = puVar18[10];
    puVar15[0xb] = uVar19;
    uVar19 = puVar18[0xd];
    puVar15[0xc] = puVar18[0xc];
    puVar15[0xd] = uVar19;
    uVar19 = puVar18[0xf];
    puVar15[0xe] = puVar18[0xe];
    puVar15[0xf] = uVar19;
    lVar12 = lVar12 + -1;
    puVar6 = puVar15 + 0x10;
    puVar7 = puVar18 + 0x10;
  } while (lVar12 != 0);
  uVar19 = puVar18[0x11];
  puVar15[0x10] = puVar18[0x10];
  puVar15[0x11] = uVar19;
  uVar19 = puVar18[0x13];
  puVar15[0x12] = puVar18[0x12];
  puVar15[0x13] = uVar19;
  uVar26 = *(undefined4 *)((longlong)puVar18 + 0xa4);
  uVar4 = *(undefined4 *)(puVar18 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar18 + 0xac);
  *(undefined4 *)(puVar15 + 0x14) = *(undefined4 *)(puVar18 + 0x14);
  *(undefined4 *)((longlong)puVar15 + 0xa4) = uVar26;
  *(undefined4 *)(puVar15 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar15 + 0xac) = uVar5;
  uVar26 = *(undefined4 *)((longlong)puVar18 + 0xb4);
  uVar4 = *(undefined4 *)(puVar18 + 0x17);
  uVar5 = *(undefined4 *)((longlong)puVar18 + 0xbc);
  *(undefined4 *)(puVar15 + 0x16) = *(undefined4 *)(puVar18 + 0x16);
  *(undefined4 *)((longlong)puVar15 + 0xb4) = uVar26;
  *(undefined4 *)(puVar15 + 0x17) = uVar4;
  *(undefined4 *)((longlong)puVar15 + 0xbc) = uVar5;
  FUN_141b46c80(_DAT_142e9c960,auStack_4d8,*(int *)(param_1 + 4) != 0);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_568);
  return;
}

