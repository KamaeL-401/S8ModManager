
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bb28e0(void)

{
  short sVar1;
  undefined2 uVar2;
  longlong *plVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  longlong lVar15;
  char cVar16;
  short *psVar17;
  undefined8 *puVar18;
  short *psVar19;
  uint uVar20;
  undefined8 *puVar21;
  undefined8 *puVar22;
  longlong lVar23;
  longlong lVar24;
  uint uVar25;
  undefined8 *puVar26;
  int iVar27;
  longlong lVar28;
  longlong unaff_GS_OFFSET;
  undefined4 uVar29;
  undefined1 auStack_4d8 [32];
  undefined8 auStack_4b8 [72];
  short asStack_278 [280];
  undefined1 uStack_48;
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar3 != (longlong *)0x0) {
    uStack_30 = 0x141bb2902;
    cVar16 = (**(code **)(*plVar3 + 0x48))(plVar3);
    if (cVar16 != '\0') {
      uStack_30 = 0x141bb2912;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)plVar3[1];
      _DAT_142c6719a = 0;
      uStack_30 = 0x141bb293e;
      psVar19 = (short *)(**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650);
      uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
      if (psVar19 != (short *)0x0) {
        iVar27 = 0;
        asStack_278[0] = 0;
        uStack_48 = 0;
        FUN_140014c70();
        uVar25 = 0;
        sVar1 = *psVar19;
        psVar17 = psVar19;
        while (sVar1 != 0) {
          psVar17 = psVar17 + 1;
          uVar25 = uVar25 + 1;
          sVar1 = *psVar17;
        }
        if (0x117 < uVar25) {
          uVar25 = 0x117;
        }
        FUN_140014c70();
        FUN_140014c70();
        uVar20 = 0;
        sVar1 = *psVar19;
        psVar17 = psVar19;
        while (sVar1 != 0) {
          psVar17 = psVar17 + 1;
          uVar20 = uVar20 + 1;
          sVar1 = *psVar17;
        }
        if ((int)uVar25 < (int)uVar20) {
          uVar20 = uVar25;
        }
        FUN_14124e060(asStack_278,psVar19,(ulonglong)uVar20 * 2);
        asStack_278[uVar20] = 0;
        FUN_140014c70();
        lVar15 = _DAT_142ea65b8;
        psVar19 = asStack_278;
        if (asStack_278[0] != 0) {
          do {
            psVar19 = psVar19 + 1;
            iVar27 = iVar27 + 1;
          } while (*psVar19 != 0);
          if ((iVar27 != 0) && (_DAT_142ea65b8 != 0)) {
            lVar28 = 4;
            lVar23 = 4;
            psVar19 = asStack_278;
            puVar26 = auStack_4b8;
            do {
              puVar21 = puVar26;
              psVar17 = psVar19;
              uVar11 = *(undefined8 *)(psVar17 + 4);
              uVar12 = *(undefined8 *)(psVar17 + 8);
              uVar13 = *(undefined8 *)(psVar17 + 0xc);
              *puVar21 = *(undefined8 *)psVar17;
              puVar21[1] = uVar11;
              uVar11 = *(undefined8 *)(psVar17 + 0x10);
              uVar14 = *(undefined8 *)(psVar17 + 0x14);
              puVar21[2] = uVar12;
              puVar21[3] = uVar13;
              uVar12 = *(undefined8 *)(psVar17 + 0x18);
              uVar13 = *(undefined8 *)(psVar17 + 0x1c);
              puVar21[4] = uVar11;
              puVar21[5] = uVar14;
              uVar11 = *(undefined8 *)(psVar17 + 0x20);
              uVar14 = *(undefined8 *)(psVar17 + 0x24);
              puVar21[6] = uVar12;
              puVar21[7] = uVar13;
              uVar12 = *(undefined8 *)(psVar17 + 0x28);
              uVar13 = *(undefined8 *)(psVar17 + 0x2c);
              puVar21[8] = uVar11;
              puVar21[9] = uVar14;
              uVar11 = *(undefined8 *)(psVar17 + 0x30);
              uVar14 = *(undefined8 *)(psVar17 + 0x34);
              puVar21[10] = uVar12;
              puVar21[0xb] = uVar13;
              uVar12 = *(undefined8 *)(psVar17 + 0x38);
              uVar13 = *(undefined8 *)(psVar17 + 0x3c);
              puVar21[0xc] = uVar11;
              puVar21[0xd] = uVar14;
              puVar21[0xe] = uVar12;
              puVar21[0xf] = uVar13;
              lVar23 = lVar23 + -1;
              psVar19 = psVar17 + 0x40;
              puVar26 = puVar21 + 0x10;
            } while (lVar23 != 0);
            uVar11 = *(undefined8 *)(psVar17 + 0x44);
            uVar12 = *(undefined8 *)(psVar17 + 0x48);
            uVar13 = *(undefined8 *)(psVar17 + 0x4c);
            puVar21[0x10] = *(undefined8 *)(psVar17 + 0x40);
            puVar21[0x11] = uVar11;
            uVar4 = *(undefined4 *)(psVar17 + 0x50);
            uVar5 = *(undefined4 *)(psVar17 + 0x52);
            uVar6 = *(undefined4 *)(psVar17 + 0x54);
            uVar7 = *(undefined4 *)(psVar17 + 0x56);
            sVar1 = psVar17[0x58];
            puVar21[0x12] = uVar12;
            puVar21[0x13] = uVar13;
            *(undefined4 *)(puVar21 + 0x14) = uVar4;
            *(undefined4 *)((longlong)puVar21 + 0xa4) = uVar5;
            *(undefined4 *)(puVar21 + 0x15) = uVar6;
            *(undefined4 *)((longlong)puVar21 + 0xac) = uVar7;
            *(short *)(puVar21 + 0x16) = sVar1;
            puVar26 = *(undefined8 **)(_DAT_142ea65b8 + 0x2050);
            puVar21 = *(undefined8 **)(_DAT_142ea65b8 + 0x2058);
            if (puVar26 != puVar21) {
              lVar23 = **(longlong **)(unaff_GS_OFFSET + 0x58);
              do {
                lVar24 = 4;
                psVar19 = asStack_278;
                puVar18 = puVar26;
                do {
                  puVar22 = puVar18;
                  psVar17 = psVar19;
                  uVar11 = puVar22[1];
                  uVar12 = puVar22[2];
                  uVar13 = puVar22[3];
                  *(undefined8 *)psVar17 = *puVar22;
                  *(undefined8 *)(psVar17 + 4) = uVar11;
                  uVar11 = puVar22[4];
                  uVar14 = puVar22[5];
                  *(undefined8 *)(psVar17 + 8) = uVar12;
                  *(undefined8 *)(psVar17 + 0xc) = uVar13;
                  uVar12 = puVar22[6];
                  uVar13 = puVar22[7];
                  *(undefined8 *)(psVar17 + 0x10) = uVar11;
                  *(undefined8 *)(psVar17 + 0x14) = uVar14;
                  uVar11 = puVar22[8];
                  uVar14 = puVar22[9];
                  *(undefined8 *)(psVar17 + 0x18) = uVar12;
                  *(undefined8 *)(psVar17 + 0x1c) = uVar13;
                  uVar12 = puVar22[10];
                  uVar13 = puVar22[0xb];
                  *(undefined8 *)(psVar17 + 0x20) = uVar11;
                  *(undefined8 *)(psVar17 + 0x24) = uVar14;
                  uVar11 = puVar22[0xc];
                  uVar14 = puVar22[0xd];
                  *(undefined8 *)(psVar17 + 0x28) = uVar12;
                  *(undefined8 *)(psVar17 + 0x2c) = uVar13;
                  uVar12 = puVar22[0xe];
                  uVar13 = puVar22[0xf];
                  *(undefined8 *)(psVar17 + 0x30) = uVar11;
                  *(undefined8 *)(psVar17 + 0x34) = uVar14;
                  *(undefined8 *)(psVar17 + 0x38) = uVar12;
                  *(undefined8 *)(psVar17 + 0x3c) = uVar13;
                  lVar24 = lVar24 + -1;
                  psVar19 = psVar17 + 0x40;
                  puVar18 = puVar22 + 0x10;
                } while (lVar24 != 0);
                uVar11 = puVar22[0x11];
                uVar4 = *(undefined4 *)(puVar22 + 0x12);
                uVar5 = *(undefined4 *)((longlong)puVar22 + 0x94);
                uVar6 = *(undefined4 *)(puVar22 + 0x13);
                uVar7 = *(undefined4 *)((longlong)puVar22 + 0x9c);
                *(undefined8 *)(psVar17 + 0x40) = puVar22[0x10];
                *(undefined8 *)(psVar17 + 0x44) = uVar11;
                uVar29 = *(undefined4 *)(puVar22 + 0x14);
                uVar8 = *(undefined4 *)((longlong)puVar22 + 0xa4);
                uVar9 = *(undefined4 *)(puVar22 + 0x15);
                uVar10 = *(undefined4 *)((longlong)puVar22 + 0xac);
                sVar1 = *(short *)(puVar22 + 0x16);
                *(undefined4 *)(psVar17 + 0x48) = uVar4;
                *(undefined4 *)(psVar17 + 0x4a) = uVar5;
                *(undefined4 *)(psVar17 + 0x4c) = uVar6;
                *(undefined4 *)(psVar17 + 0x4e) = uVar7;
                *(undefined4 *)(psVar17 + 0x50) = uVar29;
                *(undefined4 *)(psVar17 + 0x52) = uVar8;
                *(undefined4 *)(psVar17 + 0x54) = uVar9;
                *(undefined4 *)(psVar17 + 0x56) = uVar10;
                psVar17[0x58] = sVar1;
                if ((*(int *)(lVar23 + 4) < _DAT_142e99204) &&
                   (uVar29 = FUN_141228924(&DAT_142e99204), _DAT_142e99204 == -1)) {
                  FUN_141228cf0(&UNK_141fa7bf0);
                  uVar29 = FUN_1412288c4(&DAT_142e99204);
                }
                iVar27 = FUN_14009fe40(uVar29,auStack_4b8,asStack_278,0x400);
                if (iVar27 == 0) {
                  if (_DAT_142ea65b8 != 0) {
                    *(undefined4 *)(_DAT_142ea65b8 + 0x15fc) = 1;
                  }
                  goto code_r0x00014064e0a7;
                }
                puVar26 = (undefined8 *)((longlong)puVar26 + 0x232);
              } while (puVar26 != puVar21);
            }
            puVar26 = *(undefined8 **)(lVar15 + 0x2058);
            if (*(undefined8 **)(lVar15 + 0x2060) == puVar26) {
              FUN_1406816e0(lVar15 + 0x2050,puVar26,auStack_4b8);
            }
            else {
              puVar21 = auStack_4b8;
              do {
                puVar22 = puVar26;
                puVar18 = puVar21;
                uVar11 = puVar18[1];
                uVar12 = puVar18[2];
                uVar13 = puVar18[3];
                *puVar22 = *puVar18;
                puVar22[1] = uVar11;
                uVar11 = puVar18[4];
                uVar14 = puVar18[5];
                puVar22[2] = uVar12;
                puVar22[3] = uVar13;
                uVar12 = puVar18[6];
                uVar13 = puVar18[7];
                puVar22[4] = uVar11;
                puVar22[5] = uVar14;
                uVar11 = puVar18[8];
                uVar14 = puVar18[9];
                puVar22[6] = uVar12;
                puVar22[7] = uVar13;
                uVar12 = puVar18[10];
                uVar13 = puVar18[0xb];
                puVar22[8] = uVar11;
                puVar22[9] = uVar14;
                uVar11 = puVar18[0xc];
                uVar14 = puVar18[0xd];
                puVar22[10] = uVar12;
                puVar22[0xb] = uVar13;
                uVar12 = puVar18[0xe];
                uVar13 = puVar18[0xf];
                puVar22[0xc] = uVar11;
                puVar22[0xd] = uVar14;
                puVar22[0xe] = uVar12;
                puVar22[0xf] = uVar13;
                lVar28 = lVar28 + -1;
                puVar21 = puVar18 + 0x10;
                puVar26 = puVar22 + 0x10;
              } while (lVar28 != 0);
              uVar11 = puVar18[0x11];
              uVar12 = puVar18[0x12];
              uVar13 = puVar18[0x13];
              puVar22[0x10] = puVar18[0x10];
              puVar22[0x11] = uVar11;
              uVar4 = *(undefined4 *)(puVar18 + 0x14);
              uVar5 = *(undefined4 *)((longlong)puVar18 + 0xa4);
              uVar6 = *(undefined4 *)(puVar18 + 0x15);
              uVar7 = *(undefined4 *)((longlong)puVar18 + 0xac);
              uVar2 = *(undefined2 *)(puVar18 + 0x16);
              puVar22[0x12] = uVar12;
              puVar22[0x13] = uVar13;
              *(undefined4 *)(puVar22 + 0x14) = uVar4;
              *(undefined4 *)((longlong)puVar22 + 0xa4) = uVar5;
              *(undefined4 *)(puVar22 + 0x15) = uVar6;
              *(undefined4 *)((longlong)puVar22 + 0xac) = uVar7;
              *(undefined2 *)(puVar22 + 0x16) = uVar2;
              *(longlong *)(lVar15 + 0x2058) = *(longlong *)(lVar15 + 0x2058) + 0x232;
            }
          }
        }
      }
code_r0x00014064e0a7:
      FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_4d8);
      return;
    }
  }
  return;
}

