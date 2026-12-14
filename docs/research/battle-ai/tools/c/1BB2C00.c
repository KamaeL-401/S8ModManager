
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bb2c00(longlong param_1)

{
  short sVar1;
  undefined2 uVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  ushort uVar12;
  short *psVar13;
  undefined8 *puVar14;
  longlong lVar15;
  longlong lVar16;
  longlong lVar17;
  short *psVar18;
  uint uVar19;
  undefined8 *puVar20;
  undefined8 *puVar21;
  longlong lVar22;
  uint uVar23;
  undefined8 *puVar24;
  int iVar25;
  undefined8 uVar26;
  undefined1 *puVar27;
  longlong unaff_GS_OFFSET;
  undefined4 uVar28;
  undefined4 uVar29;
  undefined1 auStack_4d8 [32];
  undefined8 auStack_4b8 [72];
  short asStack_278 [280];
  undefined1 uStack_48;
  undefined1 *puStack_40;
  ulonglong uStack_38;
  
  uVar3 = *(undefined8 *)(_DAT_142e98bc8 + 0xe0);
  puStack_40 = (undefined1 *)0x141bb2c2f;
  uVar12 = FUN_141b45c10(*(undefined4 *)(param_1 + 4),0);
  if ((ushort)(uVar12 - 1) < 0x1450) {
    uVar26 = *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar12 * 8);
  }
  else {
    uVar26 = 0;
  }
  puStack_40 = (undefined1 *)0x141bb2c5e;
  FUN_141720240(&DAT_142c64650);
  puStack_40 = (undefined1 *)0x141bb2c67;
  lVar15 = FUN_1417ba150(*(undefined1 *)(param_1 + 8));
  puStack_40 = (undefined1 *)0x141bb2c72;
  lVar16 = FUN_141b45160(uVar26);
  puStack_40 = (undefined1 *)0x141bb2c7d;
  lVar17 = FUN_141b45160(uVar3);
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar17 != 0) {
    puStack_40 = (undefined1 *)0x141bb2c9a;
    FUN_140014c70();
    puStack_40 = (undefined1 *)0x141bb2c9f;
    uVar29 = FUN_140014c70();
    puStack_40 = &LAB_141bb2cb4;
    FUN_140014510(uVar29,0x142c65d98,0x1fe,lVar17);
  }
  puVar27 = (undefined1 *)0x142c65f98;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar16 != 0) {
    puStack_40 = (undefined1 *)0x141bb2cce;
    FUN_140014c70();
    puStack_40 = (undefined1 *)0x141bb2cd3;
    uVar29 = FUN_140014c70();
    puStack_40 = &LAB_141bb2ce8;
    FUN_140014510(uVar29,0x142c65f98,0x1fe,lVar16);
  }
  puVar27 = (undefined1 *)0x142c66198;
  for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar15 != 0) {
    puStack_40 = (undefined1 *)0x141bb2d02;
    FUN_140014c70();
    puStack_40 = (undefined1 *)0x141bb2d07;
    uVar29 = FUN_140014c70();
    puStack_40 = &LAB_141bb2d1c;
    FUN_140014510(uVar29,0x142c66198,0x1fe,lVar15);
  }
  puVar27 = (undefined1 *)0x142c66398;
  for (lVar15 = 0x200; lVar15 != 0; lVar15 = lVar15 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  puVar27 = (undefined1 *)0x142c66598;
  for (lVar15 = 0x200; lVar15 != 0; lVar15 = lVar15 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  puStack_40 = (undefined1 *)0x141bb2d50;
  psVar18 = (short *)(**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650);
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  if (psVar18 != (short *)0x0) {
    iVar25 = 0;
    asStack_278[0] = 0;
    uStack_48 = 0;
    FUN_140014c70();
    uVar23 = 0;
    sVar1 = *psVar18;
    psVar13 = psVar18;
    while (sVar1 != 0) {
      psVar13 = psVar13 + 1;
      uVar23 = uVar23 + 1;
      sVar1 = *psVar13;
    }
    if (0x117 < uVar23) {
      uVar23 = 0x117;
    }
    FUN_140014c70();
    FUN_140014c70();
    uVar19 = 0;
    sVar1 = *psVar18;
    psVar13 = psVar18;
    while (sVar1 != 0) {
      psVar13 = psVar13 + 1;
      uVar19 = uVar19 + 1;
      sVar1 = *psVar13;
    }
    if ((int)uVar23 < (int)uVar19) {
      uVar19 = uVar23;
    }
    FUN_14124e060(asStack_278,psVar18,(ulonglong)uVar19 * 2);
    asStack_278[uVar19] = 0;
    FUN_140014c70();
    lVar15 = _DAT_142ea65b8;
    psVar18 = asStack_278;
    if (asStack_278[0] != 0) {
      do {
        psVar18 = psVar18 + 1;
        iVar25 = iVar25 + 1;
      } while (*psVar18 != 0);
      if ((iVar25 != 0) && (_DAT_142ea65b8 != 0)) {
        lVar17 = 4;
        lVar16 = 4;
        psVar18 = asStack_278;
        puVar24 = auStack_4b8;
        do {
          puVar20 = puVar24;
          psVar13 = psVar18;
          uVar3 = *(undefined8 *)(psVar13 + 4);
          uVar26 = *(undefined8 *)(psVar13 + 8);
          uVar10 = *(undefined8 *)(psVar13 + 0xc);
          *puVar20 = *(undefined8 *)psVar13;
          puVar20[1] = uVar3;
          uVar3 = *(undefined8 *)(psVar13 + 0x10);
          uVar11 = *(undefined8 *)(psVar13 + 0x14);
          puVar20[2] = uVar26;
          puVar20[3] = uVar10;
          uVar26 = *(undefined8 *)(psVar13 + 0x18);
          uVar10 = *(undefined8 *)(psVar13 + 0x1c);
          puVar20[4] = uVar3;
          puVar20[5] = uVar11;
          uVar3 = *(undefined8 *)(psVar13 + 0x20);
          uVar11 = *(undefined8 *)(psVar13 + 0x24);
          puVar20[6] = uVar26;
          puVar20[7] = uVar10;
          uVar26 = *(undefined8 *)(psVar13 + 0x28);
          uVar10 = *(undefined8 *)(psVar13 + 0x2c);
          puVar20[8] = uVar3;
          puVar20[9] = uVar11;
          uVar3 = *(undefined8 *)(psVar13 + 0x30);
          uVar11 = *(undefined8 *)(psVar13 + 0x34);
          puVar20[10] = uVar26;
          puVar20[0xb] = uVar10;
          uVar26 = *(undefined8 *)(psVar13 + 0x38);
          uVar10 = *(undefined8 *)(psVar13 + 0x3c);
          puVar20[0xc] = uVar3;
          puVar20[0xd] = uVar11;
          puVar20[0xe] = uVar26;
          puVar20[0xf] = uVar10;
          lVar16 = lVar16 + -1;
          psVar18 = psVar13 + 0x40;
          puVar24 = puVar20 + 0x10;
        } while (lVar16 != 0);
        uVar3 = *(undefined8 *)(psVar13 + 0x44);
        uVar26 = *(undefined8 *)(psVar13 + 0x48);
        uVar10 = *(undefined8 *)(psVar13 + 0x4c);
        puVar20[0x10] = *(undefined8 *)(psVar13 + 0x40);
        puVar20[0x11] = uVar3;
        uVar29 = *(undefined4 *)(psVar13 + 0x50);
        uVar4 = *(undefined4 *)(psVar13 + 0x52);
        uVar5 = *(undefined4 *)(psVar13 + 0x54);
        uVar6 = *(undefined4 *)(psVar13 + 0x56);
        sVar1 = psVar13[0x58];
        puVar20[0x12] = uVar26;
        puVar20[0x13] = uVar10;
        *(undefined4 *)(puVar20 + 0x14) = uVar29;
        *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar4;
        *(undefined4 *)(puVar20 + 0x15) = uVar5;
        *(undefined4 *)((longlong)puVar20 + 0xac) = uVar6;
        *(short *)(puVar20 + 0x16) = sVar1;
        puVar24 = *(undefined8 **)(_DAT_142ea65b8 + 0x2050);
        puVar20 = *(undefined8 **)(_DAT_142ea65b8 + 0x2058);
        if (puVar24 != puVar20) {
          lVar16 = **(longlong **)(unaff_GS_OFFSET + 0x58);
          do {
            lVar22 = 4;
            psVar18 = asStack_278;
            puVar14 = puVar24;
            do {
              puVar21 = puVar14;
              psVar13 = psVar18;
              uVar3 = puVar21[1];
              uVar26 = puVar21[2];
              uVar10 = puVar21[3];
              *(undefined8 *)psVar13 = *puVar21;
              *(undefined8 *)(psVar13 + 4) = uVar3;
              uVar3 = puVar21[4];
              uVar11 = puVar21[5];
              *(undefined8 *)(psVar13 + 8) = uVar26;
              *(undefined8 *)(psVar13 + 0xc) = uVar10;
              uVar26 = puVar21[6];
              uVar10 = puVar21[7];
              *(undefined8 *)(psVar13 + 0x10) = uVar3;
              *(undefined8 *)(psVar13 + 0x14) = uVar11;
              uVar3 = puVar21[8];
              uVar11 = puVar21[9];
              *(undefined8 *)(psVar13 + 0x18) = uVar26;
              *(undefined8 *)(psVar13 + 0x1c) = uVar10;
              uVar26 = puVar21[10];
              uVar10 = puVar21[0xb];
              *(undefined8 *)(psVar13 + 0x20) = uVar3;
              *(undefined8 *)(psVar13 + 0x24) = uVar11;
              uVar3 = puVar21[0xc];
              uVar11 = puVar21[0xd];
              *(undefined8 *)(psVar13 + 0x28) = uVar26;
              *(undefined8 *)(psVar13 + 0x2c) = uVar10;
              uVar26 = puVar21[0xe];
              uVar10 = puVar21[0xf];
              *(undefined8 *)(psVar13 + 0x30) = uVar3;
              *(undefined8 *)(psVar13 + 0x34) = uVar11;
              *(undefined8 *)(psVar13 + 0x38) = uVar26;
              *(undefined8 *)(psVar13 + 0x3c) = uVar10;
              lVar22 = lVar22 + -1;
              psVar18 = psVar13 + 0x40;
              puVar14 = puVar21 + 0x10;
            } while (lVar22 != 0);
            uVar3 = puVar21[0x11];
            uVar29 = *(undefined4 *)(puVar21 + 0x12);
            uVar4 = *(undefined4 *)((longlong)puVar21 + 0x94);
            uVar5 = *(undefined4 *)(puVar21 + 0x13);
            uVar6 = *(undefined4 *)((longlong)puVar21 + 0x9c);
            *(undefined8 *)(psVar13 + 0x40) = puVar21[0x10];
            *(undefined8 *)(psVar13 + 0x44) = uVar3;
            uVar28 = *(undefined4 *)(puVar21 + 0x14);
            uVar7 = *(undefined4 *)((longlong)puVar21 + 0xa4);
            uVar8 = *(undefined4 *)(puVar21 + 0x15);
            uVar9 = *(undefined4 *)((longlong)puVar21 + 0xac);
            sVar1 = *(short *)(puVar21 + 0x16);
            *(undefined4 *)(psVar13 + 0x48) = uVar29;
            *(undefined4 *)(psVar13 + 0x4a) = uVar4;
            *(undefined4 *)(psVar13 + 0x4c) = uVar5;
            *(undefined4 *)(psVar13 + 0x4e) = uVar6;
            *(undefined4 *)(psVar13 + 0x50) = uVar28;
            *(undefined4 *)(psVar13 + 0x52) = uVar7;
            *(undefined4 *)(psVar13 + 0x54) = uVar8;
            *(undefined4 *)(psVar13 + 0x56) = uVar9;
            psVar13[0x58] = sVar1;
            if ((*(int *)(lVar16 + 4) < iRam0000000142e99204) &&
               (uVar28 = FUN_141228924(0x142e99204), iRam0000000142e99204 == -1)) {
              FUN_141228cf0(&UNK_141fa7bf0);
              uVar28 = FUN_1412288c4(0x142e99204);
            }
            iVar25 = FUN_14009fe40(uVar28,auStack_4b8,asStack_278,0x400);
            if (iVar25 == 0) {
              if (_DAT_142ea65b8 != 0) {
                *(undefined4 *)(_DAT_142ea65b8 + 0x15fc) = 1;
              }
              goto code_r0x00014064e0a7;
            }
            puVar24 = (undefined8 *)((longlong)puVar24 + 0x232);
          } while (puVar24 != puVar20);
        }
        puVar24 = *(undefined8 **)(lVar15 + 0x2058);
        if (*(undefined8 **)(lVar15 + 0x2060) == puVar24) {
          FUN_1406816e0(lVar15 + 0x2050,puVar24,auStack_4b8);
        }
        else {
          puVar20 = auStack_4b8;
          do {
            puVar21 = puVar24;
            puVar14 = puVar20;
            uVar3 = puVar14[1];
            uVar26 = puVar14[2];
            uVar10 = puVar14[3];
            *puVar21 = *puVar14;
            puVar21[1] = uVar3;
            uVar3 = puVar14[4];
            uVar11 = puVar14[5];
            puVar21[2] = uVar26;
            puVar21[3] = uVar10;
            uVar26 = puVar14[6];
            uVar10 = puVar14[7];
            puVar21[4] = uVar3;
            puVar21[5] = uVar11;
            uVar3 = puVar14[8];
            uVar11 = puVar14[9];
            puVar21[6] = uVar26;
            puVar21[7] = uVar10;
            uVar26 = puVar14[10];
            uVar10 = puVar14[0xb];
            puVar21[8] = uVar3;
            puVar21[9] = uVar11;
            uVar3 = puVar14[0xc];
            uVar11 = puVar14[0xd];
            puVar21[10] = uVar26;
            puVar21[0xb] = uVar10;
            uVar26 = puVar14[0xe];
            uVar10 = puVar14[0xf];
            puVar21[0xc] = uVar3;
            puVar21[0xd] = uVar11;
            puVar21[0xe] = uVar26;
            puVar21[0xf] = uVar10;
            lVar17 = lVar17 + -1;
            puVar20 = puVar14 + 0x10;
            puVar24 = puVar21 + 0x10;
          } while (lVar17 != 0);
          uVar3 = puVar14[0x11];
          uVar26 = puVar14[0x12];
          uVar10 = puVar14[0x13];
          puVar21[0x10] = puVar14[0x10];
          puVar21[0x11] = uVar3;
          uVar29 = *(undefined4 *)(puVar14 + 0x14);
          uVar4 = *(undefined4 *)((longlong)puVar14 + 0xa4);
          uVar5 = *(undefined4 *)(puVar14 + 0x15);
          uVar6 = *(undefined4 *)((longlong)puVar14 + 0xac);
          uVar2 = *(undefined2 *)(puVar14 + 0x16);
          puVar21[0x12] = uVar26;
          puVar21[0x13] = uVar10;
          *(undefined4 *)(puVar21 + 0x14) = uVar29;
          *(undefined4 *)((longlong)puVar21 + 0xa4) = uVar4;
          *(undefined4 *)(puVar21 + 0x15) = uVar5;
          *(undefined4 *)((longlong)puVar21 + 0xac) = uVar6;
          *(undefined2 *)(puVar21 + 0x16) = uVar2;
          *(longlong *)(lVar15 + 0x2058) = *(longlong *)(lVar15 + 0x2058) + 0x232;
        }
      }
    }
  }
code_r0x00014064e0a7:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_4d8);
  return;
}

