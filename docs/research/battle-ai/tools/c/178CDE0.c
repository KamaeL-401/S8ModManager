
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14178cde0(longlong param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined4 uVar5;
  longlong *plVar6;
  code *pcVar7;
  char cVar8;
  byte bVar9;
  undefined2 uVar10;
  short sVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  longlong lVar17;
  longlong lVar18;
  ulonglong uVar19;
  undefined8 uVar20;
  uint uVar21;
  uint uVar22;
  longlong lVar23;
  longlong lVar24;
  ulonglong uVar25;
  longlong lVar26;
  undefined8 *puVar27;
  undefined8 uVar28;
  ulonglong uVar29;
  ulonglong uVar30;
  longlong *plVar31;
  ulonglong uVar32;
  undefined1 *puVar33;
  short *psVar34;
  short *psVar35;
  char cVar36;
  longlong *plVar37;
  byte bVar38;
  short sVar39;
  bool bVar40;
  bool bVar41;
  undefined8 extraout_XMM0_Qa;
  double dVar42;
  undefined8 extraout_XMM0_Qa_00;
  undefined1 auStack_268 [32];
  longlong **pplStack_248;
  uint uStack_240;
  undefined4 uStack_238;
  undefined2 uStack_228;
  undefined2 uStack_226;
  uint auStack_220 [2];
  uint auStack_218 [2];
  longlong lStack_210;
  longlong lStack_208;
  undefined2 uStack_200;
  ushort uStack_1fe;
  undefined4 uStack_1fc;
  longlong *plStack_1f8;
  longlong lStack_1f0;
  longlong lStack_1e8;
  ulonglong uStack_1e0;
  undefined8 *puStack_1d8;
  ulonglong uStack_1d0;
  longlong lStack_1c8;
  longlong *plStack_1c0;
  undefined8 uStack_1b8;
  longlong lStack_1b0;
  longlong lStack_1a8;
  uint *puStack_1a0;
  uint *puStack_198;
  longlong lStack_190;
  undefined4 auStack_188 [2];
  undefined1 *puStack_180;
  undefined1 *puStack_178;
  short *psStack_170;
  undefined1 *puStack_168;
  short *psStack_160;
  uint uStack_158;
  undefined8 uStack_150;
  undefined *puStack_148;
  longlong lStack_140;
  undefined **ppuStack_110;
  undefined *puStack_108;
  longlong lStack_100;
  undefined **ppuStack_d0;
  short asStack_c8 [4];
  short asStack_c0 [8];
  short asStack_b0 [8];
  short asStack_a0 [8];
  undefined1 auStack_90 [12];
  undefined1 auStack_84 [20];
  undefined1 auStack_70 [24];
  undefined1 auStack_58 [24];
  ulonglong uStack_40;
  
  if (param_1 != 0) {
    uStack_150 = 0xfffffffffffffffe;
    uStack_40 = _DAT_142c03448 ^ (ulonglong)auStack_268;
    lStack_210 = param_1;
    lVar17 = FUN_14000f0b0();
    lVar18 = _DAT_142e98bc8;
    lStack_1b0 = *(longlong *)(lVar17 + 0x48);
    if (lStack_1b0 != 0) {
      lStack_208 = _DAT_142e98bc8;
      uVar12 = FUN_14178ec00(param_1);
      uVar19 = (ulonglong)uVar12;
      if (uVar12 < 3) {
        plVar31 = (longlong *)(_DAT_142e98bc8 + 0x576c88);
        if (plVar31 != (longlong *)(_DAT_142e98bc8 + 0x57a4d0)) {
          uStack_1e0 = 0xfb500000fa1;
          uVar30 = 0;
          uVar12 = 0;
          uVar32 = uVar30;
          plVar37 = plVar31;
LAB_14178ceb0:
          iVar13 = 0xfa1;
LAB_14178cec0:
          if ((short)iVar13 != *(short *)(*plVar37 + 8)) goto code_r0x00014178cec5;
          if (0x3847 < uVar32) goto LAB_14178eafd;
          lVar17 = *(longlong *)(uVar32 + (longlong)plVar31);
          lStack_1a8 = lVar17;
          if ((lVar17 == 0) || (sVar39 = 0, *(short *)(lVar17 + 0x34) != 0)) goto LAB_14178ceee;
          if (lVar17 == 0) goto LAB_14178cefb;
          bVar9 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
          sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
          uVar2 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
          uVar3 = *(ushort *)(param_1 + 8);
          plVar31 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
          if (plVar31 == (longlong *)0x0) {
LAB_14178cf87:
            uVar21 = uVar12;
          }
          else {
            cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31);
            if (cVar8 == '\0') goto LAB_14178cf87;
            uVar21 = (uint)*(ushort *)(plVar31 + 1);
          }
          uVar21 = (uint)(ushort)((bVar9 - 1) + sVar1 * 0xc) + (uint)uVar2 + (uint)uVar3 + 0x80016 +
                   uVar21;
          uVar14 = (uVar21 & 0xf) + 1;
          uVar32 = (ulonglong)uVar14;
          if (uVar14 != 0) {
            do {
              uVar21 = uVar21 * 0x693d4b5 + 0xd6faaf49;
              uVar21 = uVar21 * 0x10000 | uVar21 >> 0x10;
              uVar32 = uVar32 - 1;
            } while (uVar32 != 0);
          }
          uVar21 = uVar21 * 0x41c64e6d + 0x3039 >> 0x10 & 1;
          pplStack_248 = (longlong **)CONCAT44(pplStack_248._4_4_,1);
          auStack_218[0] = uVar21;
          FUN_141565f40(_DAT_142e99738 + 0x140,0x3e,0,0);
          FUN_141720240(&DAT_142c64650);
          cVar8 = (char)uVar21;
          if (cVar8 == '\0') {
            _DAT_142c6719a = *(undefined2 *)(param_1 + 8);
            _DAT_142c67198 = *(undefined2 *)(*(longlong *)(lVar18 + 0xe0) + 8);
            uVar28 = 0x120167;
LAB_14178d03e:
            _DAT_142c6719c = 0;
            _DAT_142c671a0 = 0;
            uVar28 = FUN_14171cec0(&DAT_142c64650,uVar28);
            FUN_140596770(uVar28);
          }
          else if (cVar8 == '\x01') {
            _DAT_142c6719a = *(undefined2 *)(param_1 + 8);
            _DAT_142c67198 = *(undefined2 *)(*(longlong *)(lVar18 + 0xe0) + 8);
            uVar28 = 0x120168;
            goto LAB_14178d03e;
          }
          lVar24 = lStack_1b0;
          puVar33 = auStack_70;
          for (lVar23 = 0x16; lVar23 != 0; lVar23 = lVar23 + -1) {
            *puVar33 = 0;
            puVar33 = puVar33 + 1;
          }
          puVar33 = auStack_58;
          for (lVar23 = 0x16; lVar23 != 0; lVar23 = lVar23 + -1) {
            *puVar33 = 0;
            puVar33 = puVar33 + 1;
          }
          psVar34 = asStack_c8;
          for (lVar23 = 6; lVar23 != 0; lVar23 = lVar23 + -1) {
            *(undefined1 *)psVar34 = 0;
            psVar34 = (short *)((longlong)psVar34 + 1);
          }
          puVar33 = auStack_90;
          for (lVar23 = 0x1a; lVar23 != 0; lVar23 = lVar23 + -1) {
            *puVar33 = 0;
            puVar33 = puVar33 + 1;
          }
          psVar34 = asStack_a0;
          for (lVar23 = 0xe; lVar23 != 0; lVar23 = lVar23 + -1) {
            *(undefined1 *)psVar34 = 0;
            psVar34 = (short *)((longlong)psVar34 + 1);
          }
          auStack_188[0] = 1;
          puStack_180 = auStack_70;
          puStack_178 = auStack_58;
          psStack_170 = asStack_c8;
          puStack_168 = auStack_90;
          psStack_160 = asStack_a0;
          uStack_158 = auStack_218[0] & 0xff ^ 1;
          puStack_148 = &UNK_14268bca8;
          lStack_140 = lStack_1b0;
          ppuStack_110 = &puStack_148;
          uVar28 = FUN_14000f0b0();
          FUN_1400d34a0(uVar28,&UNK_142082910,auStack_188,&puStack_148);
          FUN_141be4fd0(lVar24);
          psVar34 = asStack_c0;
          for (lVar24 = 0xe; lVar24 != 0; lVar24 = lVar24 + -1) {
            *(undefined1 *)psVar34 = 0;
            psVar34 = (short *)((longlong)psVar34 + 1);
          }
          FUN_141ebb440(asStack_c0,auStack_90,6);
          psVar34 = asStack_b0;
          for (lVar24 = 0xe; lVar24 != 0; lVar24 = lVar24 + -1) {
            *(undefined1 *)psVar34 = 0;
            psVar34 = (short *)((longlong)psVar34 + 1);
          }
          FUN_141ebb440(asStack_b0,auStack_84,6);
          FUN_14170e740(_DAT_142e98bc8 + 0x72c8,*(undefined2 *)(lVar17 + 8),auStack_70);
          FUN_14170e7f0(_DAT_142e98bc8 + 0x72c8,*(undefined2 *)(lVar17 + 8),auStack_58);
          if ((ushort)(*(ushort *)(lVar17 + 8) - 0xfa1) < 0x14) {
            uVar32 = (ulonglong)(*(ushort *)(lVar17 + 8) - 0xfa1);
            if (0x13 < uVar32) {
              FUN_140584f70();
              pcVar7 = (code *)swi(3);
              (*pcVar7)();
              return;
            }
            psVar35 = asStack_c8;
            lVar24 = _DAT_142e98bc8 + 0x1dbc7c;
            FUN_140014c70();
            psVar34 = asStack_c8;
            uVar21 = uVar12;
            uVar29 = uVar30;
            while (asStack_c8[0] != 0) {
              psVar34 = psVar34 + 1;
              uVar21 = (int)uVar29 + 1;
              uVar29 = (ulonglong)uVar21;
              asStack_c8[0] = *psVar34;
            }
            uVar29 = (ulonglong)uVar21 + 1;
            if (uVar29 < 4) {
              if (uVar29 == 0) goto LAB_14178d274;
            }
            else {
              uVar29 = 3;
            }
            uVar25 = uVar30;
            do {
              *(short *)((longlong)psVar35 + ((lVar24 + uVar32 * 0x3e2) - (longlong)asStack_c8)) =
                   *psVar35;
              psVar35 = psVar35 + 1;
              uVar25 = (ulonglong)((int)uVar25 + 1);
            } while (uVar25 < uVar29);
          }
LAB_14178d274:
          if ((ushort)(*(ushort *)(lVar17 + 8) - 0xfa1) < 0x14) {
            uVar32 = (ulonglong)(*(ushort *)(lVar17 + 8) - 0xfa1);
            if (0x13 < uVar32) {
              FUN_140584f70();
              pcVar7 = (code *)swi(3);
              (*pcVar7)();
              return;
            }
            psVar35 = asStack_c0;
            lVar24 = _DAT_142e98bc8 + 0x1dbc82;
            FUN_140014c70();
            psVar34 = asStack_c0;
            uVar29 = uVar30;
            while (asStack_c0[0] != 0) {
              psVar34 = psVar34 + 1;
              uVar12 = (int)uVar29 + 1;
              uVar29 = (ulonglong)uVar12;
              asStack_c0[0] = *psVar34;
            }
            uVar29 = (ulonglong)uVar12 + 1;
            if (uVar29 < 8) {
              if (uVar29 == 0) goto LAB_14178d329;
            }
            else {
              uVar29 = 7;
            }
            uVar25 = uVar30;
            do {
              *(short *)((longlong)psVar35 + ((lVar24 + uVar32 * 0x3e2) - (longlong)asStack_c0)) =
                   *psVar35;
              psVar35 = psVar35 + 1;
              uVar25 = (ulonglong)((int)uVar25 + 1);
            } while (uVar25 < uVar29);
          }
LAB_14178d329:
          uVar12 = 0;
          if ((ushort)(*(ushort *)(lVar17 + 8) - 0xfa1) < 0x14) {
            uVar32 = (ulonglong)(*(ushort *)(lVar17 + 8) - 0xfa1);
            if (0x13 < uVar32) {
              FUN_140584f70();
              pcVar7 = (code *)swi(3);
              (*pcVar7)();
              return;
            }
            psVar35 = asStack_b0;
            lVar24 = _DAT_142e98bc8 + 0x1dbc90;
            FUN_140014c70();
            psVar34 = asStack_b0;
            uVar29 = uVar30;
            uVar21 = uVar12;
            while (asStack_b0[0] != 0) {
              psVar34 = psVar34 + 1;
              uVar21 = (int)uVar29 + 1;
              uVar29 = (ulonglong)uVar21;
              asStack_b0[0] = *psVar34;
            }
            uVar29 = (ulonglong)uVar21 + 1;
            if (uVar29 < 8) {
              if (uVar29 == 0) goto LAB_14178d3d9;
            }
            else {
              uVar29 = 7;
            }
            uVar25 = uVar30;
            do {
              *(short *)((longlong)psVar35 + ((lVar24 + uVar32 * 0x3e2) - (longlong)asStack_b0)) =
                   *psVar35;
              psVar35 = psVar35 + 1;
              uVar25 = (ulonglong)((int)uVar25 + 1);
            } while (uVar25 < uVar29);
          }
LAB_14178d3d9:
          if ((ushort)(*(ushort *)(lVar17 + 8) - 0xfa1) < 0x14) {
            uVar32 = (ulonglong)(*(ushort *)(lVar17 + 8) - 0xfa1);
            if (0x13 < uVar32) {
              FUN_140584f70();
              goto LAB_14178eb1b;
            }
            psVar35 = asStack_a0;
            lVar24 = _DAT_142e98bc8 + 0x1dbc9e;
            FUN_140014c70();
            psVar34 = asStack_a0;
            uVar29 = uVar30;
            while (asStack_a0[0] != 0) {
              psVar34 = psVar34 + 1;
              uVar29 = (ulonglong)((int)uVar29 + 1);
              asStack_a0[0] = *psVar34;
            }
            uVar29 = uVar29 + 1;
            uVar25 = 7;
            if ((7 < uVar29) || (uVar25 = uVar29, uVar29 != 0)) {
              uVar29 = uVar30;
              do {
                *(short *)((longlong)psVar35 + ((lVar24 + uVar32 * 0x3e2) - (longlong)asStack_a0)) =
                     *psVar35;
                psVar35 = psVar35 + 1;
                uVar29 = (ulonglong)((int)uVar29 + 1);
              } while (uVar29 < uVar25);
            }
          }
          bVar9 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
          sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
          uVar2 = *(ushort *)(lStack_210 + 8);
          uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
          plVar31 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
          uVar21 = uVar12;
          if ((plVar31 != (longlong *)0x0) &&
             (cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar8 != '\0')) {
            uVar21 = (uint)*(ushort *)(plVar31 + 1);
          }
          uVar21 = (uint)(ushort)((bVar9 - 1) + sVar1 * 0xc) + (uint)uVar2 + (uint)uVar3 + 0x80017 +
                   uVar21;
          uVar14 = (uVar21 & 0xf) + 1;
          uVar32 = (ulonglong)uVar14;
          if (uVar14 != 0) {
            do {
              uVar21 = uVar21 * 0x693d4b5 + 0xd6faaf49;
              uVar21 = uVar21 * 0x10000 | uVar21 >> 0x10;
              uVar32 = uVar32 - 1;
            } while (uVar32 != 0);
          }
          uVar21 = uVar21 * 0x41c64e6d + 0x3039;
          uVar21 = (uVar21 * 0x10000 & 0x7fffffff | uVar21 >> 0x10) % 100;
          lVar24 = FUN_140685840();
          if ((int)uVar21 < *(int *)(lVar24 + 0x380c)) {
            *(undefined1 *)(uVar19 * 0x28 + 0x5b58 + lVar18) = 1;
            cVar8 = '\x01';
          }
          else {
            lVar24 = FUN_140685840();
            if ((int)uVar21 < *(int *)(lVar24 + 0x3810)) {
              *(undefined1 *)(uVar19 * 0x28 + 0x5b58 + lVar18) = 2;
              cVar8 = '\x02';
            }
            else {
              *(undefined1 *)(uVar19 * 0x28 + 0x5b58 + lVar18) = 3;
              cVar8 = '\x03';
            }
          }
          lStack_1e8 = uVar19 * 0x28;
          uStack_228 = CONCAT11(uStack_228._1_1_,cVar8);
          uVar21 = 1;
          uStack_200 = 1;
          uStack_1fe = 0;
          uStack_1fc = 6;
          plStack_1f8 = (longlong *)0x6;
          uStack_1e0 = uVar19;
          do {
            lVar24 = lStack_210;
            bVar9 = (char)uVar21 - 1;
            if (bVar9 < 5) {
              auStack_220[0] =
                   CONCAT31(auStack_220[0]._1_3_,
                            *(undefined1 *)
                             ((ulonglong)(uVar21 & 0xff) + 0x38 + *(longlong *)(lVar18 + 0xe0)));
            }
            else {
              auStack_220[0] = (uint)auStack_220[0]._1_3_ << 8;
            }
            uVar14 = uVar21 & 0xff;
            if ((byte)((char)uVar21 - 1U) < 5) {
              uStack_226 = CONCAT11(uStack_226._1_1_,
                                    *(undefined1 *)((ulonglong)(uVar21 & 0xff) + 0x38 + lStack_210))
              ;
            }
            else {
              uStack_226 = (ushort)uStack_226._1_1_ << 8;
            }
            if (cVar8 == '\x01') {
              puStack_1d8 = (undefined8 *)FUN_140685840();
              lStack_1c8 = FUN_140685840();
              uVar2 = *(ushort *)(lVar24 + 8);
              lVar18 = FUN_140685840();
              iVar13 = *(int *)(lVar18 + 0x381c);
              uStack_200 = (undefined2)iVar13;
              uStack_1fe = (ushort)((uint)iVar13 >> 0x10);
              uVar19 = uVar30;
              if (1 < iVar13) {
                bVar38 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
                sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
                uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
                plVar31 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
                uVar22 = uVar12;
                if ((plVar31 != (longlong *)0x0) &&
                   (cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar8 != '\0')) {
                  uVar22 = (uint)*(ushort *)(plVar31 + 1);
                }
                uVar22 = uVar22 + 0x70d89 +
                         (uint)uVar2 + uVar3 + uVar14 + (uint)(ushort)((bVar38 - 1) + sVar1 * 0xc);
                uVar14 = (uVar22 & 0xf) + 1;
                uVar19 = (ulonglong)uVar14;
                if (uVar14 != 0) {
                  do {
                    uVar14 = uVar22 * 0x693d4b5 + 0xd6faaf49;
                    uVar22 = uVar14 * 0x10000 | uVar14 >> 0x10;
                    uVar19 = uVar19 - 1;
                  } while (uVar19 != 0);
                }
                uVar14 = uVar22 * 0x41c64e6d + 0x3039;
                uVar19 = (longlong)(int)(uVar14 * 0x10000 & 0x7fffffff | uVar14 >> 0x10) %
                         (longlong)CONCAT22(uStack_1fe,uStack_200) & 0xffffffff;
              }
              cVar36 = (char)uVar19;
              cVar8 = (char)((int)(((uint)(byte)uStack_226 + (auStack_220[0] & 0xff)) *
                                  *(int *)((longlong)puStack_1d8 + 0x3814)) /
                            *(int *)(lStack_1c8 + 0x3818));
            }
            else if (cVar8 == '\x02') {
              lStack_1c8 = FUN_140685840();
              puStack_1d8 = (undefined8 *)FUN_140685840();
              uVar2 = *(ushort *)(lVar24 + 8);
              lVar18 = FUN_140685840();
              iVar13 = *(int *)(lVar18 + 0x3828);
              uStack_200 = (undefined2)iVar13;
              uStack_1fe = (ushort)((uint)iVar13 >> 0x10);
              uVar19 = uVar30;
              if (1 < iVar13) {
                bVar38 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
                sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
                uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
                plVar31 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
                uVar22 = uVar12;
                if ((plVar31 != (longlong *)0x0) &&
                   (cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar8 != '\0')) {
                  uVar22 = (uint)*(ushort *)(plVar31 + 1);
                }
                uVar22 = uVar22 + 0x73d49 +
                         (uint)uVar2 + uVar3 + uVar14 + (uint)(ushort)((bVar38 - 1) + sVar1 * 0xc);
                uVar14 = (uVar22 & 0xf) + 1;
                uVar19 = (ulonglong)uVar14;
                if (uVar14 != 0) {
                  do {
                    uVar14 = uVar22 * 0x693d4b5 + 0xd6faaf49;
                    uVar22 = uVar14 * 0x10000 | uVar14 >> 0x10;
                    uVar19 = uVar19 - 1;
                  } while (uVar19 != 0);
                }
                uVar14 = uVar22 * 0x41c64e6d + 0x3039;
                uVar19 = (longlong)(int)(uVar14 * 0x10000 & 0x7fffffff | uVar14 >> 0x10) %
                         (longlong)CONCAT22(uStack_1fe,uStack_200) & 0xffffffff;
              }
              cVar36 = (char)uVar19;
              cVar8 = (char)((int)(((uint)(byte)uStack_226 + (auStack_220[0] & 0xff)) *
                                  *(int *)(lStack_1c8 + 0x3820)) /
                            *(int *)((longlong)puStack_1d8 + 0x3824));
            }
            else {
              lStack_1c8 = FUN_140685840();
              puStack_1d8 = (undefined8 *)FUN_140685840();
              uVar2 = *(ushort *)(lVar24 + 8);
              lVar18 = FUN_140685840();
              iVar13 = *(int *)(lVar18 + 0x3834);
              uStack_200 = (undefined2)iVar13;
              uStack_1fe = (ushort)((uint)iVar13 >> 0x10);
              uVar19 = uVar30;
              if (1 < iVar13) {
                bVar38 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
                sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
                uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
                plVar31 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
                uVar22 = uVar12;
                if ((plVar31 != (longlong *)0x0) &&
                   (cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar8 != '\0')) {
                  uVar22 = (uint)*(ushort *)(plVar31 + 1);
                }
                uVar22 = uVar22 + 0x60d89 +
                         (uint)uVar2 + uVar3 + uVar14 + (uint)(ushort)((bVar38 - 1) + sVar1 * 0xc);
                uVar14 = (uVar22 & 0xf) + 1;
                uVar19 = (ulonglong)uVar14;
                if (uVar14 != 0) {
                  do {
                    uVar14 = uVar22 * 0x693d4b5 + 0xd6faaf49;
                    uVar22 = uVar14 * 0x10000 | uVar14 >> 0x10;
                    uVar19 = uVar19 - 1;
                  } while (uVar19 != 0);
                }
                uVar14 = uVar22 * 0x41c64e6d + 0x3039;
                uVar19 = (longlong)(int)(uVar14 * 0x10000 & 0x7fffffff | uVar14 >> 0x10) %
                         (longlong)CONCAT22(uStack_1fe,uStack_200) & 0xffffffff;
              }
              cVar36 = (char)uVar19;
              cVar8 = (char)((int)(((uint)(byte)uStack_226 + (auStack_220[0] & 0xff)) *
                                  *(int *)(lStack_1c8 + 0x382c)) / *(int *)(puStack_1d8 + 0x706));
            }
            lVar18 = lStack_208;
            lVar24 = lStack_210;
            if (bVar9 < 5) {
              *(char *)(lVar17 + 0x38 + (ulonglong)(uVar21 & 0xff)) = cVar8 + cVar36;
              *(char *)(lVar17 + 0xa9 + (ulonglong)(uVar21 & 0xff)) = cVar8 + cVar36;
            }
            uVar21 = uVar21 + 1;
            cVar8 = (char)uStack_228;
          } while (uVar21 != (uint)plStack_1f8);
          plVar31 = *(longlong **)(*(longlong *)(lStack_208 + 0xe0) + 0x88);
          plVar37 = *(longlong **)(lStack_210 + 0x88);
          if (plVar31 == (longlong *)0x0) {
LAB_14178da8d:
            if ((plVar37 != (longlong *)0x0) &&
               (cVar8 = (**(code **)(*plVar37 + 0x48))(plVar37), plVar31 = plVar37, cVar8 != '\0'))
            goto LAB_14178daaa;
          }
          else {
            cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31);
            if (((cVar8 == '\0') || (plVar37 == (longlong *)0x0)) ||
               (cVar8 = (**(code **)(*plVar37 + 0x48))(plVar37), cVar8 == '\0')) {
              cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31);
              if (cVar8 == '\0') goto LAB_14178da8d;
            }
            else {
              uVar2 = *(ushort *)(*(longlong *)(lVar18 + 0xe0) + 8);
              bVar9 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
              sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
              uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
              uVar4 = *(ushort *)(lStack_210 + 8);
              plVar6 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
              uVar21 = uVar12;
              if ((plVar6 != (longlong *)0x0) &&
                 (cVar8 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar8 != '\0')) {
                uVar21 = (uint)*(ushort *)(plVar6 + 1);
              }
              uVar21 = (uint)(ushort)((bVar9 - 1) + sVar1 * 0xc) + (uint)uVar3 + (uint)uVar2 +
                       (uint)uVar4 + 0x80017 + uVar21;
              uVar14 = (uVar21 & 0xf) + 1;
              uVar19 = (ulonglong)uVar14;
              if (uVar14 != 0) {
                do {
                  uVar21 = uVar21 * 0x693d4b5 + 0xd6faaf49;
                  uVar21 = uVar21 * 0x10000 | uVar21 >> 0x10;
                  uVar19 = uVar19 - 1;
                } while (uVar19 != 0);
              }
              lVar24 = lStack_210;
              if ((uVar21 * 0x41c64e6d + 0x3039 >> 0x10 & 1) != 0) {
                plVar31 = plVar37;
              }
            }
LAB_14178daaa:
            if ((plVar31 != (longlong *)0x0) &&
               (cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar8 != '\0')) {
              bVar9 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
              sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
              uVar2 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
              uVar3 = *(ushort *)(plVar31 + 1);
              uVar4 = *(ushort *)(lVar24 + 8);
              plVar37 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
              uVar21 = uVar12;
              if ((plVar37 != (longlong *)0x0) &&
                 (cVar8 = (**(code **)(*plVar37 + 0x48))(plVar37), cVar8 != '\0')) {
                uVar21 = (uint)*(ushort *)(plVar37 + 1);
              }
              uVar21 = (uint)(ushort)((bVar9 - 1) + sVar1 * 0xc) + (uint)uVar2 + (uint)uVar3 +
                       (uint)uVar4 + 0x80018 + uVar21;
              uVar14 = (uVar21 & 0xf) + 1;
              uVar19 = (ulonglong)uVar14;
              if (uVar14 != 0) {
                do {
                  uVar21 = uVar21 * 0x693d4b5 + 0xd6faaf49;
                  uVar21 = uVar21 * 0x10000 | uVar21 >> 0x10;
                  uVar19 = uVar19 - 1;
                } while (uVar19 != 0);
              }
              uVar21 = uVar21 * 0x41c64e6d + 0x3039;
              uVar21 = (uVar21 * 0x10000 & 0x7fffffff | uVar21 >> 0x10) % 100;
              if ((char)uStack_228 == '\x01') {
                lVar24 = FUN_140685840();
                bVar41 = SBORROW4(uVar21,*(int *)(lVar24 + 0x3894));
                bVar40 = (int)(uVar21 - *(int *)(lVar24 + 0x3894)) < 0;
              }
              else if ((char)uStack_228 == '\x02') {
                lVar24 = FUN_140685840();
                bVar41 = SBORROW4(uVar21,*(int *)(lVar24 + 0x3898));
                bVar40 = (int)(uVar21 - *(int *)(lVar24 + 0x3898)) < 0;
              }
              else {
                if ((char)uStack_228 != '\x03') goto LAB_14178dbc8;
                lVar24 = FUN_140685840();
                bVar41 = SBORROW4(uVar21,*(int *)(lVar24 + 0x389c));
                bVar40 = (int)(uVar21 - *(int *)(lVar24 + 0x389c)) < 0;
              }
              if (bVar41 != bVar40) {
                *(longlong **)(lVar17 + 0x88) = plVar31;
                *(undefined4 *)(lVar17 + 0x374) = 0xffffffff;
              }
            }
          }
LAB_14178dbc8:
          plStack_1c0 = (longlong *)0x0;
          uStack_1b8 = 0;
          plStack_1c0 = (longlong *)FUN_14059ceb0();
          lVar24 = lStack_210;
          lVar18 = *(longlong *)(lVar18 + 0xe0);
          uVar28 = extraout_XMM0_Qa;
          if (lVar18 != 0) {
            uVar28 = FUN_14178b530(lVar18,lStack_210,&plStack_1c0);
          }
          plVar37 = plStack_1c0;
          lStack_1c8 = *plStack_1c0;
          FUN_14059d980(uVar28,lStack_1c8,plStack_1c0);
          auStack_220[0] = 0;
          plVar31 = (longlong *)*plVar37;
          uVar21 = 0;
          uVar19 = uVar30;
          if (plVar31 != plVar37) {
            do {
              uVar14 = *(uint *)(plVar31 + 2);
              uStack_200 = (undefined2)uVar14;
              uStack_1fe = (ushort)(uVar14 >> 0x10);
              bVar9 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
              sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
              uVar2 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
              uVar3 = *(ushort *)(lVar24 + 8);
              plVar37 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
              uVar22 = uVar21;
              if ((plVar37 != (longlong *)0x0) &&
                 (cVar8 = (**(code **)(*plVar37 + 0x48))(plVar37), cVar8 != '\0')) {
                uVar22 = (uint)*(ushort *)(plVar37 + 1);
              }
              uVar22 = (uint)(ushort)((bVar9 - 1) + sVar1 * 0xc) + (uVar14 >> 0x10) +
                       (uVar14 & 0xff) + (uint)uVar2 + (uint)uVar3 + 0x80018 + uVar22;
              uVar15 = (uVar22 & 0xf) + 1;
              uVar32 = (ulonglong)uVar15;
              if (uVar15 != 0) {
                do {
                  uVar22 = uVar22 * 0x693d4b5 + 0xd6faaf49;
                  uVar22 = uVar22 * 0x10000 | uVar22 >> 0x10;
                  uVar32 = uVar32 - 1;
                } while (uVar32 != 0);
              }
              uVar22 = uVar22 * 0x41c64e6d + 0x3039;
              cVar8 = (char)uStack_228;
              lVar18 = FUN_140685840();
              uVar2 = uStack_1fe;
              if (cVar8 == '\x01') {
                iVar13 = *(int *)(lVar18 + 0x3838);
              }
              else if (cVar8 == '\x02') {
                iVar13 = *(int *)(lVar18 + 0x383c);
              }
              else {
                iVar13 = *(int *)(lVar18 + 0x3840);
              }
              if ((int)((uVar22 * 0x10000 & 0x7fffffff | uVar22 >> 0x10) % 100) < iVar13) {
                bVar9 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
                sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
                uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
                uVar15 = (uint)uStack_1fe;
                plVar37 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
                uVar22 = uVar21;
                if ((plVar37 != (longlong *)0x0) &&
                   (cVar8 = (**(code **)(*plVar37 + 0x48))(plVar37), cVar8 != '\0')) {
                  uVar22 = (uint)*(ushort *)(plVar37 + 1);
                }
                uVar22 = (uint)(ushort)((bVar9 - 1) + sVar1 * 0xc) + (uint)uVar3 + (uVar14 & 0xff) +
                         uVar15 + 0x80019 + uVar22;
                uVar15 = (uVar22 & 0xf) + 1;
                uVar19 = (ulonglong)uVar15;
                if (uVar15 != 0) {
                  do {
                    uVar22 = uVar22 * 0x693d4b5 + 0xd6faaf49;
                    uVar22 = uVar22 * 0x10000 | uVar22 >> 0x10;
                    uVar19 = uVar19 - 1;
                  } while (uVar19 != 0);
                }
                uVar22 = uVar22 * 0x41c64e6d + 0x3039;
                uVar22 = (uVar22 * 0x10000 & 0x7fffffff | uVar22 >> 0x10) % 100;
                lVar18 = FUN_140685840();
                cVar8 = (char)uVar14;
                if ((int)uVar22 < *(int *)(lVar18 + 0x3844)) {
                  lVar18 = FUN_1416c89b0(_DAT_142e98bc8,uVar2);
                  bVar9 = (byte)*(undefined2 *)(lVar18 + 0xc);
                  if (cVar8 == '\x02') {
                    if (bVar9 < 0x97) {
                      *(undefined1 *)((ulonglong)bVar9 + 0x1cf + lVar17) = 3;
                      *(undefined4 *)(lVar17 + 0x374) = 0xffffffff;
                    }
                  }
                  else if (bVar9 < 0x97) {
                    *(undefined1 *)((ulonglong)bVar9 + 0x138 + lVar17) = 3;
                  }
                }
                else {
                  lVar18 = FUN_140685840();
                  if ((int)uVar22 < *(int *)(lVar18 + 0x3848)) {
                    lVar18 = FUN_1416c89b0(_DAT_142e98bc8,uVar2);
                    bVar9 = (byte)*(undefined2 *)(lVar18 + 0xc);
                    if (cVar8 == '\x02') {
                      if (bVar9 < 0x97) {
                        *(undefined1 *)((ulonglong)bVar9 + 0x1cf + lVar17) = 2;
                        *(undefined4 *)(lVar17 + 0x374) = 0xffffffff;
                      }
                    }
                    else if (bVar9 < 0x97) {
                      *(undefined1 *)((ulonglong)bVar9 + 0x138 + lVar17) = 2;
                    }
                  }
                  else {
                    lVar18 = FUN_1416c89b0(_DAT_142e98bc8,uVar2);
                    bVar9 = (byte)*(undefined2 *)(lVar18 + 0xc);
                    if (cVar8 == '\x02') {
                      if (bVar9 < 0x97) {
                        *(undefined1 *)((ulonglong)bVar9 + 0x1cf + lVar17) = 1;
                        *(undefined4 *)(lVar17 + 0x374) = 0xffffffff;
                      }
                    }
                    else if (bVar9 < 0x97) {
                      *(undefined1 *)((ulonglong)bVar9 + 0x138 + lVar17) = 1;
                    }
                  }
                }
                auStack_220[0] = auStack_220[0] + 1;
                uVar19 = (ulonglong)auStack_220[0];
                cVar8 = (char)uStack_228;
              }
              lVar18 = FUN_140685840();
              iVar13 = (int)uVar19;
              if (cVar8 == '\x01') {
                bVar41 = SBORROW4(iVar13,*(int *)(lVar18 + 0x384c));
                bVar40 = iVar13 - *(int *)(lVar18 + 0x384c) < 0;
              }
              else if (cVar8 == '\x02') {
                bVar41 = SBORROW4(iVar13,*(int *)(lVar18 + 0x3850));
                bVar40 = iVar13 - *(int *)(lVar18 + 0x3850) < 0;
              }
              else {
                bVar41 = SBORROW4(iVar13,*(int *)(lVar18 + 0x3854));
                bVar40 = iVar13 - *(int *)(lVar18 + 0x3854) < 0;
              }
            } while ((bVar41 != bVar40) &&
                    (plVar31 = (longlong *)*plVar31, lVar24 = lStack_210, plVar31 != plStack_1c0));
          }
          cVar8 = (char)auStack_218[0];
          *(char *)(lVar17 + 0x30) = cVar8;
          if (cVar8 == '\0') {
            uVar10 = 0x408;
LAB_14178df50:
            *(undefined2 *)(lVar17 + 0x2e) = uVar10;
          }
          else if (cVar8 == '\x01') {
            uVar10 = 0x40a;
            goto LAB_14178df50;
          }
          FUN_141711320(lVar17,*(undefined8 *)(_DAT_142e98bc8 + 0x585640));
          *(undefined2 *)(lVar17 + 0x34) = *(undefined2 *)(_DAT_142e98bc8 + 0x72d0);
          lVar18 = FUN_1417ea330();
          sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
          cVar8 = func_0x0001417ea420(lVar18 + 8,0x39);
          sVar11 = 10;
          if (cVar8 != '\0') {
            sVar11 = 0xf;
          }
          *(short *)(lVar17 + 0x32) = sVar11 + sVar1;
          uVar2 = *(ushort *)(lStack_210 + 8);
          lVar18 = FUN_140685840();
          iVar13 = *(int *)(lVar18 + 0x386c);
          if (1 < iVar13) {
            bVar9 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
            sVar39 = *(short *)(_DAT_142e98bc8 + 0x72d0);
            uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
            plVar31 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
            uVar14 = uVar21;
            if ((plVar31 != (longlong *)0x0) &&
               (cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar8 != '\0')) {
              uVar14 = (uint)*(ushort *)(plVar31 + 1);
            }
            uVar14 = (uint)(ushort)((bVar9 - 1) + sVar39 * 0xc) + (uint)uVar3 + (uint)uVar2 +
                     0x80020 + uVar14;
            uVar22 = (uVar14 & 0xf) + 1;
            uVar19 = (ulonglong)uVar22;
            if (uVar22 != 0) {
              do {
                uVar14 = uVar14 * 0x693d4b5 + 0xd6faaf49;
                uVar14 = uVar14 * 0x10000 | uVar14 >> 0x10;
                uVar19 = uVar19 - 1;
              } while (uVar19 != 0);
            }
            uVar14 = uVar14 * 0x41c64e6d + 0x3039;
            sVar39 = (short)((int)(uVar14 * 0x10000 & 0x7fffffff | uVar14 >> 0x10) % iVar13);
          }
          lVar18 = lStack_210;
          uVar10 = *(undefined2 *)(lStack_210 + 8);
          lVar24 = FUN_140685840();
          uStack_238 = 0;
          uStack_240 = 0;
          pplStack_248._0_4_ = 0x80021;
          sVar11 = FUN_1417f35d0(2,*(undefined4 *)(lVar24 + 0x3870),1,uVar10);
          sVar1 = *(short *)(lVar17 + 0x34);
          lVar23 = FUN_140685840();
          lVar24 = lStack_208;
          *(short *)(lVar17 + 0x36) = (*(short *)(lVar23 + 0x3868) - sVar39) + sVar11 + sVar1;
          *(undefined8 *)(lVar17 + 0x40) = *(undefined8 *)(*(longlong *)(lStack_208 + 0xe0) + 0x40);
          if (*(char *)(*(longlong *)(lStack_208 + 0xe0) + 0x30) == '\0') {
            *(longlong *)(lVar17 + 0x48) = *(longlong *)(lStack_208 + 0xe0);
            *(longlong *)(lVar17 + 0x50) = lVar18;
          }
          else {
            *(longlong *)(lVar17 + 0x48) = lVar18;
            *(undefined8 *)(lVar17 + 0x50) = *(undefined8 *)(lStack_208 + 0xe0);
          }
          *(char *)(lVar17 + 0x5c) = *(char *)(*(longlong *)(lStack_208 + 0xe0) + 0x5c) + '\x01';
          bVar9 = *(byte *)(*(longlong *)(lStack_208 + 0xe0) + 0x5d);
          if (0x96 < bVar9) {
            bVar9 = 0x96;
          }
          *(byte *)(lVar17 + 0x5d) = bVar9;
          uVar10 = *(undefined2 *)(lVar18 + 8);
          lVar23 = FUN_140685840();
          uStack_238 = 0;
          uStack_240 = 0;
          pplStack_248._0_4_ = 0x800001;
          iVar13 = FUN_1417f35d0(2,*(undefined4 *)(lVar23 + 0x3858),1,uVar10);
          uVar10 = *(undefined2 *)(lVar18 + 8);
          lVar23 = FUN_140685840();
          uStack_238 = 0;
          uStack_240 = 0;
          pplStack_248._0_4_ = 0x800002;
          iVar16 = FUN_1417f35d0(2,*(undefined4 *)(lVar23 + 0x385c),1,uVar10);
          uVar14 = (((*(byte *)(*(longlong *)(lVar24 + 0xe0) + 0x5e) & 0xf) +
                     (*(byte *)(lVar18 + 0x5e) & 0xf) >> 1) - iVar13) + iVar16;
          uVar19 = uVar30;
          if ((-1 < (int)uVar14) && (uVar19 = (ulonglong)uVar14, 0xf < (int)uVar14)) {
            uVar19 = 0xf;
          }
          bVar9 = (byte)uVar19;
          if (0xf < (byte)uVar19) {
            bVar9 = 0xf;
          }
          *(ushort *)(lVar17 + 0x5e) = *(ushort *)(lVar17 + 0x5e) & 0xfff0;
          *(ushort *)(lVar17 + 0x5e) = *(ushort *)(lVar17 + 0x5e) | (ushort)(bVar9 & 0xf);
          uVar10 = *(undefined2 *)(lVar18 + 8);
          lVar23 = FUN_140685840();
          uStack_238 = 0;
          uStack_240 = 0;
          pplStack_248._0_4_ = 0x800003;
          iVar13 = FUN_1417f35d0(2,*(undefined4 *)(lVar23 + 0x3860),1,uVar10);
          uVar10 = *(undefined2 *)(lVar18 + 8);
          lVar23 = FUN_140685840();
          uStack_238 = 0;
          uStack_240 = 0;
          pplStack_248 = (longlong **)CONCAT44(pplStack_248._4_4_,0x800004);
          iVar16 = FUN_1417f35d0(2,*(undefined4 *)(lVar23 + 0x3864),1,uVar10);
          lVar23 = FUN_140685840();
          bVar9 = *(byte *)(lVar23 + 0x24cc);
          lVar23 = FUN_140685840();
          uVar14 = (((uint)*(byte *)(lVar23 + 0x24cc) + (uint)bVar9 >> 1) - iVar13) + iVar16;
          if ((-1 < (int)uVar14) && (uVar30 = (ulonglong)uVar14, 0xf < (int)uVar14)) {
            uVar30 = 0xf;
          }
          bVar9 = (byte)uVar30;
          if (0xf < (byte)uVar30) {
            bVar9 = 0xf;
          }
          *(ushort *)(lVar17 + 0x5e) = *(ushort *)(lVar17 + 0x5e) & 0xff0f;
          *(ushort *)(lVar17 + 0x5e) = *(ushort *)(lVar17 + 0x5e) | (ushort)(bVar9 & 0xf) << 4;
          bVar9 = *(byte *)(*(longlong *)(lVar24 + 0xe0) + 0x62);
          if (bVar9 < *(byte *)(lVar18 + 0x62)) {
            bVar9 = *(byte *)(lVar18 + 0x62);
          }
          *(byte *)(lVar17 + 0x62) = bVar9;
          if (*(char *)(lVar17 + 0x30) == '\0') {
            lVar23 = *(longlong *)(lVar17 + 0x48);
          }
          else {
            lVar23 = *(longlong *)(lVar17 + 0x50);
          }
          bVar9 = *(byte *)(lVar23 + 0x70);
          *(byte *)(lVar17 + 0x70) = bVar9;
          *(uint *)(lVar17 + 0x68) = (uint)bVar9;
          *(undefined1 *)(lVar17 + 0x81) = 0xd;
          bVar9 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
          sVar39 = *(short *)(_DAT_142e98bc8 + 0x72d0);
          uVar2 = *(ushort *)(lVar18 + 8);
          uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
          plVar31 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
          if ((plVar31 != (longlong *)0x0) &&
             (cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar8 != '\0')) {
            uVar21 = (uint)*(ushort *)(plVar31 + 1);
          }
          lVar23 = _DAT_142e98bc8;
          uVar21 = (uint)(ushort)((bVar9 - 1) + sVar39 * 0xc) + (uint)uVar2 + (uint)uVar3 + 0x800005
                   + uVar21;
          uVar14 = (uVar21 & 0xf) + 1;
          uVar19 = (ulonglong)uVar14;
          if (uVar14 != 0) {
            do {
              uVar21 = uVar21 * 0x693d4b5 + 0xd6faaf49;
              uVar21 = uVar21 * 0x10000 | uVar21 >> 0x10;
              uVar19 = uVar19 - 1;
            } while (uVar19 != 0);
          }
          if ((uVar21 * 0x41c64e6d + 0x3039 >> 0x10 & 1) == 0) {
            dVar42 = (double)func_0x000141261a10();
          }
          else {
            dVar42 = (double)func_0x00014125fb74();
          }
          *(char *)(lVar17 + 0x82) = (char)(int)dVar42;
          bVar9 = *(byte *)(lVar23 + 0x72d2);
          sVar39 = *(short *)(lVar23 + 0x72d0);
          uVar2 = *(ushort *)(lVar18 + 8);
          uVar3 = *(ushort *)(lVar23 + 0x7358);
          plVar31 = *(longlong **)(lVar23 + 0xe0);
          if ((plVar31 != (longlong *)0x0) &&
             (cVar8 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar8 != '\0')) {
            uVar12 = (uint)*(ushort *)(plVar31 + 1);
          }
          uVar21 = uVar12 + 0x800006 +
                   (uint)(ushort)((bVar9 - 1) + sVar39 * 0xc) + (uint)uVar2 + (uint)uVar3;
          uVar12 = (uVar21 & 0xf) + 1;
          uVar19 = (ulonglong)uVar12;
          if (uVar12 != 0) {
            do {
              uVar12 = uVar21 * 0x693d4b5 + 0xd6faaf49;
              uVar21 = uVar12 * 0x10000 | uVar12 >> 0x10;
              uVar19 = uVar19 - 1;
            } while (uVar19 != 0);
          }
          lVar23 = lVar18;
          if ((uVar21 * 0x41c64e6d + 0x3039 >> 0x10 & 1) == 0) {
            lVar23 = *(longlong *)(lVar24 + 0xe0);
          }
          *(undefined1 *)(lVar17 + 0x60) = *(undefined1 *)(lVar23 + 0x60);
          *(undefined1 *)(lVar17 + 100) = *(undefined1 *)(lVar23 + 100);
          *(undefined1 *)(lVar17 + 0x80) = *(undefined1 *)(lVar23 + 0x80);
          if ((*(byte *)(lVar23 + 0x83) & 1) == 0) {
            *(byte *)(lVar17 + 0x83) = *(byte *)(lVar17 + 0x83) & 0xfe;
          }
          else {
            *(byte *)(lVar17 + 0x83) = *(byte *)(lVar17 + 0x83) | 1;
          }
          if ((*(byte *)(lVar23 + 0x83) & 2) == 0) {
            bVar9 = *(byte *)(lVar17 + 0x83) & 0xfd;
          }
          else {
            bVar9 = *(byte *)(lVar17 + 0x83) | 2;
          }
          *(byte *)(lVar17 + 0x83) = bVar9;
          if ((*(byte *)(lVar23 + 0x83) & 4) == 0) {
            bVar9 = bVar9 & 0xfb;
          }
          else {
            bVar9 = bVar9 | 4;
          }
          *(byte *)(lVar17 + 0x83) = bVar9;
          if ((*(byte *)(lVar23 + 0x83) & 8) == 0) {
            bVar9 = bVar9 & 0xf7;
          }
          else {
            bVar9 = bVar9 | 8;
          }
          *(byte *)(lVar17 + 0x83) = bVar9;
          FUN_141720240(&DAT_142c64650);
          uVar28 = *(undefined8 *)(lVar17 + 0x48);
          uVar20 = FUN_141713db0(*(undefined8 *)(lVar17 + 0x50));
          uVar28 = FUN_141713db0(uVar28);
          pplStack_248 = (longlong **)0x0;
          FUN_14171ff10(&DAT_142c64650,uVar28,uVar20,0);
          uVar28 = FUN_14171cec0(&DAT_142c64650,0x120165);
          FUN_14170e420(_DAT_142e98bc8 + 0x72c8,*(undefined2 *)(lVar17 + 8),uVar28);
          iVar13 = FUN_1417b82d0(5);
          iVar16 = FUN_1417b82d0(4);
          uVar12 = (iVar16 + iVar13) / 2;
          FUN_141706f60(_DAT_142e98bc8 + 0x72c8,lVar17,*(undefined8 *)(lVar17 + 0x48),uVar12 & 0xff)
          ;
          FUN_141706f60(_DAT_142e98bc8 + 0x72c8,lVar17,*(undefined8 *)(lVar17 + 0x50),uVar12 & 0xff)
          ;
          lVar23 = lStack_1e8;
          if ((char)uStack_228 == '\x01') {
            uVar12 = 1;
            lStack_208 = 0x600000001;
            do {
              lVar18 = FUN_140685840();
              if ((byte)((char)uVar12 - 1U) < 5) {
                *(undefined1 *)((ulonglong)(uVar12 & 0xff) + lVar23 + 0x5b58 + lVar24) =
                     *(undefined1 *)(lVar18 + 0x3874);
              }
              uVar12 = uVar12 + 1;
            } while (uVar12 != 6);
          }
          else {
            uVar12 = 1;
            if ((char)uStack_228 == '\x02') {
              lStack_208 = 0x600000001;
              do {
                lVar18 = FUN_140685840();
                if ((byte)((char)uVar12 - 1U) < 5) {
                  *(undefined1 *)((ulonglong)(uVar12 & 0xff) + lVar23 + 0x5b58 + lVar24) =
                       *(undefined1 *)(lVar18 + 0x3878);
                }
                uVar12 = uVar12 + 1;
              } while (uVar12 != 6);
            }
            else {
              uStack_200 = 1;
              uStack_1fe = 0;
              uStack_1fc = 6;
              plStack_1f8 = (longlong *)0x6;
              uVar19 = 1;
              do {
                bVar9 = (char)uVar19 - 1;
                if (bVar9 < 5) {
                  bVar38 = *(byte *)((uVar19 & 0xff) + 0xa9 + *(longlong *)(lVar24 + 0xe0));
                }
                else {
                  bVar38 = 0;
                }
                if ((byte)((char)uVar19 - 1U) < 5) {
                  uVar21 = (uint)*(byte *)(lVar18 + 0xa9 + (uVar19 & 0xff));
                }
                else {
                  uVar21 = 0;
                }
                lVar17 = FUN_140685840();
                if (bVar9 < 5) {
                  *(char *)((uVar19 & 0xff) + lVar23 + 0x5b58 + lStack_208) =
                       (char)((longlong)(ulonglong)(uVar21 + bVar38) /
                             (longlong)*(int *)(lVar17 + 0x387c));
                }
                uVar12 = uVar12 + 1;
                uVar19 = (ulonglong)uVar12;
                lVar24 = lStack_208;
                lVar17 = lStack_1a8;
              } while (uVar12 != (uint)plStack_1f8);
            }
          }
          lVar18 = lStack_210;
          iVar13 = 0;
          lVar23 = FUN_140685840();
          uVar5 = *(undefined4 *)(lVar23 + 0x2c9c);
          uVar12 = 1;
          lStack_208 = 0x600000001;
          do {
            if ((byte)((char)uVar12 - 1U) < 5) {
              *(char *)((ulonglong)(uVar12 & 0xff) + lStack_1e8 + 0x5b5d + lVar24) = (char)uVar5;
            }
            uVar12 = uVar12 + 1;
          } while (uVar12 != 6);
          uVar10 = 0x88c;
          if ((char)auStack_218[0] == '\0') {
            uVar10 = 0x877;
          }
          auStack_220[0] = CONCAT22(auStack_220[0]._2_2_,uVar10);
          puStack_1d8 = (undefined8 *)0x0;
          uStack_1d0 = 0;
          puStack_1d8 = (undefined8 *)FUN_140010f60(0x877,0,0);
          plStack_1f8 = (longlong *)0x0;
          lStack_1f0 = 0;
          plStack_1f8 = (longlong *)FUN_140010f60(extraout_XMM0_Qa_00,0,0);
          plVar31 = (longlong *)*plStack_1f8;
          *plStack_1f8 = (longlong)plStack_1f8;
          plStack_1f8[1] = (longlong)plStack_1f8;
          lStack_1f0 = 0;
          if (plVar31 != plStack_1f8) {
            do {
              plVar37 = (longlong *)*plVar31;
              lVar23 = FUN_140014ed0();
              (**(code **)(**(longlong **)(lVar23 + 0x28) + 0x58))
                        (*(longlong **)(lVar23 + 0x28),plVar31);
              plVar31 = plVar37;
            } while (plVar37 != plStack_1f8);
          }
          plVar37 = plStack_1f8;
          uStack_226 = *(short *)(*(longlong *)(lVar24 + 0xe0) + 0x2e);
          plVar31 = (longlong *)plStack_1f8[1];
          lVar23 = FUN_140594760(uStack_226,plStack_1f8,plVar31,&uStack_226);
          plVar6 = plStack_1f8;
          lVar26 = 0xaaaaaaaaaaaaaa9 - lStack_1f0;
          if (lVar26 == 0) {
LAB_14178eb1b:
            FUN_141227b78(&UNK_142575aa0);
            pcVar7 = (code *)swi(3);
            (*pcVar7)();
            return;
          }
          lStack_1f0 = lStack_1f0 + 1;
          plVar37[1] = lVar23;
          *plVar31 = lVar23;
          uStack_228 = *(undefined2 *)(lVar18 + 0x2e);
          plVar31 = (longlong *)plStack_1f8[1];
          lVar23 = FUN_140594760(lVar26,plStack_1f8,plVar31,&uStack_228);
          uVar12 = auStack_218[0];
          if (lStack_1f0 == 0xaaaaaaaaaaaaaa9) {
            FUN_141227b78(&UNK_142575aa0);
LAB_14178eafd:
            FUN_140584f70();
            pcVar7 = (code *)swi(3);
            (*pcVar7)();
            return;
          }
          lStack_1f0 = lStack_1f0 + 1;
          plVar6[1] = lVar23;
          *plVar31 = lVar23;
          pplStack_248 = &plStack_1f8;
          FUN_141f1c720(auStack_218[0] & 0xff,0,&puStack_1d8,1);
          uStack_238 = 0x800007;
          uStack_240 = (uint)*(ushort *)(_DAT_142e98bc8 + 0x72d0);
          pplStack_248 = (longlong **)CONCAT44(pplStack_248._4_4_,(uint)*(ushort *)(lVar18 + 8));
          iVar16 = FUN_1417f35d0(2,uStack_1d0 & 0xffffffff,1,
                                 *(undefined2 *)(*(longlong *)(lVar24 + 0xe0) + 8));
          lVar23 = lStack_1b0;
          puVar27 = (undefined8 *)*puStack_1d8;
          if (uStack_1d0 != 0) {
            do {
              if (iVar13 == iVar16) {
                auStack_220[0] = CONCAT22(auStack_220[0]._2_2_,*(undefined2 *)(puVar27 + 2));
                break;
              }
              puVar27 = (undefined8 *)*puVar27;
              iVar13 = iVar13 + 1;
            } while ((ulonglong)(longlong)iVar13 < uStack_1d0);
          }
          if ((char)uVar12 == '\0') {
            lVar26 = *(longlong *)(lVar17 + 0x48);
          }
          else {
            lVar26 = *(longlong *)(lVar17 + 0x50);
          }
          auStack_218[0] = (uint)*(byte *)(lVar26 + 0x70);
          puStack_1a0 = auStack_220;
          puStack_198 = auStack_218;
          puStack_108 = &UNK_14268bc70;
          lStack_100 = lStack_1b0;
          ppuStack_d0 = &puStack_108;
          lStack_190 = lVar17;
          uVar28 = FUN_14000f0b0();
          FUN_14059db70(uVar28);
          lVar23 = *(longlong *)(lVar23 + 0x50);
          if (lVar23 != 0) {
            LOCK();
            *(undefined4 *)(lVar23 + 0x70) = 1;
            UNLOCK();
            SetEvent(*(undefined8 *)(lVar23 + 0x60));
            WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar23 + 8) + 0x20),0xffffffff);
          }
          uVar19 = uStack_1e0;
          *(undefined2 *)(lStack_1e8 + 0x5b64 + lVar24) = (undefined2)auStack_220[0];
          *(undefined2 *)(lVar24 + 0x5b66 + uStack_1e0 * 0x28) = (undefined2)auStack_218[0];
          FUN_140010c50(&plStack_1f8);
          plVar31 = plStack_1f8;
          lVar23 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar23 + 0x28) + 0x58))
                    (*(longlong **)(lVar23 + 0x28),plVar31);
          FUN_140010c50(&puStack_1d8);
          puVar27 = puStack_1d8;
          lVar23 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar23 + 0x28) + 0x58))
                    (*(longlong **)(lVar23 + 0x28),puVar27);
          lVar23 = _DAT_142ea65b8;
          if (_DAT_142ea65b8 != 0) {
            *(undefined2 *)(_DAT_142ea65b8 + 0x110) = *(undefined2 *)(lVar18 + 8);
          }
          if (lVar23 != 0) {
            *(undefined2 *)(lVar23 + 0x112) = *(undefined2 *)(lVar17 + 8);
          }
          FUN_141b8aad0(0x28,0);
          if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
            FUN_141bcc0a0();
          }
          if ((uint)*(byte *)(_DAT_142e98bc8 + 0x72d2) +
              (*(byte *)(_DAT_142e98bc8 + 0x72d2) / 3) * -3 == 1) {
            uVar28 = FUN_14000f740();
            FUN_141d16d20(uVar28);
          }
          *(longlong *)(lVar24 + 0x5b50 + uVar19 * 0x28) = lVar17;
          FUN_14059cc20(&plStack_1c0);
          FUN_1400e3d20(plStack_1c0,0x18);
        }
      }
    }
LAB_14178cefb:
    FUN_1412286e0(uStack_40 ^ (ulonglong)auStack_268);
  }
  return;
code_r0x00014178cec5:
  iVar13 = iVar13 + 1;
  if (iVar13 == 0xfb5) goto LAB_14178ceee;
  goto LAB_14178cec0;
LAB_14178ceee:
  uVar32 = uVar32 + 8;
  plVar37 = plVar37 + 1;
  if (plVar37 == (longlong *)(_DAT_142e98bc8 + 0x57a4d0)) goto LAB_14178cefb;
  goto LAB_14178ceb0;
}

