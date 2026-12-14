
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b40490(longlong *param_1,longlong *param_2,longlong *param_3,undefined8 *param_4,
                  char param_5,char param_6,undefined4 *param_7)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  code *pcVar6;
  char cVar7;
  char cVar8;
  uint uVar9;
  undefined8 *puVar10;
  undefined8 uVar11;
  ulonglong uVar12;
  longlong *plVar13;
  longlong lVar14;
  undefined8 *puVar15;
  undefined8 uVar16;
  short *psVar17;
  longlong lVar18;
  int iVar19;
  uint uVar20;
  longlong *plVar21;
  undefined1 *puVar22;
  longlong *plVar23;
  byte bVar24;
  ulonglong uVar25;
  byte bVar26;
  undefined8 *puVar27;
  undefined1 auStack_a8 [32];
  undefined8 uStack_88;
  byte bStack_78;
  byte bStack_77;
  longlong *plStack_70;
  undefined8 *puStack_68;
  ulonglong uStack_60;
  undefined4 *puStack_58;
  undefined8 uStack_50;
  ulonglong uStack_48;
  
  uStack_50 = 0xfffffffffffffffe;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_a8;
  puStack_58 = param_7;
  if (param_7 != (undefined4 *)0x0) {
    *param_7 = 0;
  }
  plStack_70 = param_1;
  if ((param_1 == (longlong *)0x0) || (cVar7 = (**(code **)(*param_1 + 0x48))(), cVar7 == '\0'))
  goto LAB_141b411a4;
  bStack_77 = 0;
  puStack_68 = (undefined8 *)0x0;
  uStack_60 = 0;
  puVar10 = (undefined8 *)FUN_140010f60();
  puVar15 = (undefined8 *)*param_3;
  puStack_68 = puVar10;
  uVar25 = uStack_60;
  for (puVar4 = (undefined8 *)*puVar15; puVar4 != puVar15; puVar4 = (undefined8 *)*puVar4) {
    bVar24 = *(byte *)(puVar4 + 2);
    bStack_78 = bVar24;
    if ((0x96 < bVar24) || (*(byte *)((ulonglong)bVar24 + 0x1cf + (longlong)plStack_70) < 3)) {
      if ((param_2 == (longlong *)0x0) ||
         (cVar7 = (**(code **)(*param_2 + 0x48))(param_2), cVar7 == '\0')) {
        puVar27 = (undefined8 *)puVar10[1];
        uVar11 = FUN_14066a3b0();
        if (uStack_60 == 0xaaaaaaaaaaaaaa9) {
          FUN_141227b78(&UNK_142575aa0);
          pcVar6 = (code *)swi(3);
          (*pcVar6)();
          return;
        }
      }
      else {
        if ((0x96 < bVar24) || (*(char *)((ulonglong)bVar24 + 0x1cf + (longlong)param_2) == '\0'))
        goto LAB_141b405ed;
        puVar27 = (undefined8 *)puVar10[1];
        uVar11 = FUN_14066a3b0();
        if (uStack_60 == 0xaaaaaaaaaaaaaa9) goto LAB_141b411ce;
      }
      puVar10[1] = uVar11;
      uVar25 = uStack_60 + 1;
      *puVar27 = uVar11;
      puVar10 = puStack_68;
      uStack_60 = uVar25;
    }
LAB_141b405ed:
    param_1 = plStack_70;
  }
  if (uVar25 == 0) {
LAB_141b406da:
    uVar25 = param_4[1];
    if (uVar25 != 0) {
      plVar13 = *(longlong **)*param_4;
      cVar7 = (char)plVar13[2];
      if (1 < uVar25) {
        iVar19 = 0;
        if (1 < (int)uVar25) {
          bVar24 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
          sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
          uVar2 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
          uVar3 = *(ushort *)(plStack_70 + 1);
          plVar13 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
          if ((plVar13 == (longlong *)0x0) ||
             (cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar7 == '\0')) {
            uVar20 = 0;
          }
          else {
            uVar20 = (uint)*(ushort *)(plVar13 + 1);
          }
          uVar20 = (uint)(ushort)((bVar24 - 1) + sVar1 * 0xc) + (uint)uVar2 + (uint)uVar3 + uVar20;
          uVar9 = (uVar20 & 0xf) + 1;
          uVar12 = (ulonglong)uVar9;
          if (uVar9 != 0) {
            do {
              uVar20 = uVar20 * 0x693d4b5 + 0xd6faaf49;
              uVar20 = uVar20 * 0x10000 | uVar20 >> 0x10;
              uVar12 = uVar12 - 1;
            } while (uVar12 != 0);
          }
          uVar20 = uVar20 * 0x41c64e6d + 0x3039;
          iVar19 = (int)(uVar20 * 0x10000 & 0x7fffffff | uVar20 >> 0x10) % (int)uVar25;
          plVar13 = *(longlong **)*param_4;
        }
        for (; 0 < iVar19; iVar19 = iVar19 + -1) {
          plVar13 = (longlong *)*plVar13;
        }
        if (iVar19 < 0) {
          uVar25 = (ulonglong)(uint)-iVar19;
          do {
            plVar13 = (longlong *)plVar13[1];
            uVar25 = uVar25 - 1;
          } while (uVar25 != 0);
        }
        cVar7 = (char)plVar13[2];
      }
      puVar15 = (undefined8 *)*puVar10;
      *puVar10 = puVar10;
      puVar10[1] = puVar10;
      uVar25 = 0;
      uStack_60 = 0;
      while (puVar15 != puVar10) {
        puVar4 = (undefined8 *)*puVar15;
        lVar14 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar14 + 0x28) + 0x58))(*(longlong **)(lVar14 + 0x28),puVar15);
        puVar15 = puVar4;
      }
      plVar13 = (longlong *)(_DAT_142e98bc8 + 0x583d00);
      uVar12 = uVar25;
      if (plVar13 != (longlong *)(_DAT_142e98bc8 + 0x5841b8)) {
        do {
          plVar23 = (longlong *)*plVar13;
          if ((((plVar23 != (longlong *)0x0) &&
               (cVar8 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar8 != '\0')) &&
              (*(char *)((longlong)plVar23 + 0xc) == cVar7)) &&
             (((char)plVar23[8] == '\0' &&
              ((0x96 < *(byte *)(plVar23 + 1) ||
               (*(byte *)((ulonglong)*(byte *)(plVar23 + 1) + 0x1cf + (longlong)plStack_70) < 3)))))
             ) {
            if ((param_2 == (longlong *)0x0) ||
               (cVar8 = (**(code **)(*param_2 + 0x48))(param_2), cVar8 == '\0')) {
              bStack_78 = *(byte *)(plVar23 + 1);
              puVar15 = (undefined8 *)puVar10[1];
              uVar11 = FUN_14066a3b0();
              if (uStack_60 == 0xaaaaaaaaaaaaaa9) {
                FUN_141227b78(&UNK_142575aa0);
                pcVar6 = (code *)swi(3);
                (*pcVar6)();
                return;
              }
            }
            else {
              bVar24 = *(byte *)(plVar23 + 1);
              if ((0x96 < bVar24) ||
                 (*(char *)((ulonglong)bVar24 + 0x1cf + (longlong)param_2) == '\0'))
              goto LAB_141b4092b;
              puVar15 = (undefined8 *)puVar10[1];
              bStack_78 = bVar24;
              uVar11 = FUN_14066a3b0(bVar24,puVar10,puVar15,&bStack_78);
              if (uStack_60 == 0xaaaaaaaaaaaaaa9) {
                FUN_141227b78(&UNK_142575aa0);
                pcVar6 = (code *)swi(3);
                (*pcVar6)();
                return;
              }
            }
            puVar10[1] = uVar11;
            uVar12 = uStack_60 + 1;
            *puVar15 = uVar11;
            puVar10 = puStack_68;
            uStack_60 = uVar12;
          }
LAB_141b4092b:
          plVar13 = plVar13 + 1;
        } while (plVar13 != (longlong *)(_DAT_142e98bc8 + 0x5841b8));
        if (uVar12 != 0) {
          if (1 < (int)uVar12) {
            bVar24 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
            sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
            uVar2 = *(ushort *)(plStack_70 + 1);
            uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
            plVar13 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
            if ((plVar13 == (longlong *)0x0) ||
               (cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar7 == '\0')) {
              uVar20 = 0;
            }
            else {
              uVar20 = (uint)*(ushort *)(plVar13 + 1);
            }
            uVar20 = (uint)(ushort)((bVar24 - 1) + sVar1 * 0xc) + (uint)uVar2 + (uint)uVar3 + uVar20
            ;
            uVar9 = (uVar20 & 0xf) + 1;
            uVar25 = (ulonglong)uVar9;
            if (uVar9 != 0) {
              do {
                uVar20 = uVar20 * 0x693d4b5 + 0xd6faaf49;
                uVar20 = uVar20 * 0x10000 | uVar20 >> 0x10;
                uVar25 = uVar25 - 1;
              } while (uVar25 != 0);
            }
            uVar20 = uVar20 * 0x41c64e6d + 0x3039;
            uVar25 = (longlong)(int)(uVar20 * 0x10000 & 0x7fffffff | uVar20 >> 0x10) %
                     (longlong)(int)uVar12 & 0xffffffff;
          }
          puVar15 = (undefined8 *)*puVar10;
          uVar20 = (uint)uVar25;
          while (0 < (int)uVar20) {
            puVar15 = (undefined8 *)*puVar15;
            uVar20 = (int)uVar25 - 1;
            uVar25 = (ulonglong)uVar20;
          }
          if ((int)uVar20 < 0) {
            uVar25 = (ulonglong)-uVar20;
            do {
              puVar15 = (undefined8 *)puVar15[1];
              uVar25 = uVar25 - 1;
            } while (uVar25 != 0);
          }
          bStack_77 = *(byte *)(puVar15 + 2);
          bVar24 = bStack_77;
          if (bStack_77 != 0) goto LAB_141b40a2f;
        }
      }
    }
    uVar25 = 0;
    bVar24 = bStack_77;
    if (param_5 != '\0') {
      puVar15 = (undefined8 *)*puVar10;
      *puVar10 = puVar10;
      puVar10[1] = puVar10;
      uStack_60 = 0;
      while (puVar15 != puVar10) {
        puVar4 = (undefined8 *)*puVar15;
        lVar14 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar14 + 0x28) + 0x58))(*(longlong **)(lVar14 + 0x28),puVar15);
        puVar15 = puVar4;
      }
      plVar13 = (longlong *)(_DAT_142e98bc8 + 0x583d00);
      uVar12 = uVar25;
      bVar24 = bStack_77;
      if (plVar13 != (longlong *)(_DAT_142e98bc8 + 0x5841b8)) {
        do {
          plVar23 = (longlong *)*plVar13;
          if ((((plVar23 != (longlong *)0x0) &&
               (cVar7 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar7 != '\0')) &&
              ((char)plVar23[8] == '\0')) &&
             ((0x96 < *(byte *)(plVar23 + 1) ||
              (*(byte *)((ulonglong)*(byte *)(plVar23 + 1) + 0x1cf + (longlong)plStack_70) < 3)))) {
            if ((param_2 == (longlong *)0x0) ||
               (cVar7 = (**(code **)(*param_2 + 0x48))(param_2), cVar7 == '\0')) {
              bStack_78 = *(byte *)(plVar23 + 1);
              puVar15 = (undefined8 *)puVar10[1];
              uVar11 = FUN_14066a3b0();
              if (uStack_60 == 0xaaaaaaaaaaaaaa9) {
                FUN_141227b78(&UNK_142575aa0);
                pcVar6 = (code *)swi(3);
                (*pcVar6)();
                return;
              }
            }
            else {
              bVar24 = *(byte *)(plVar23 + 1);
              if ((0x96 < bVar24) ||
                 (*(char *)((ulonglong)bVar24 + 0x1cf + (longlong)param_2) == '\0'))
              goto LAB_141b40c55;
              puVar15 = (undefined8 *)puVar10[1];
              bStack_78 = bVar24;
              uVar11 = FUN_14066a3b0(bVar24,puVar10,puVar15,&bStack_78);
              if (uStack_60 == 0xaaaaaaaaaaaaaa9) {
                FUN_141227b78(&UNK_142575aa0);
                pcVar6 = (code *)swi(3);
                (*pcVar6)();
                return;
              }
            }
            puVar10[1] = uVar11;
            uVar12 = uStack_60 + 1;
            *puVar15 = uVar11;
            puVar10 = puStack_68;
            uStack_60 = uVar12;
          }
LAB_141b40c55:
          plVar13 = plVar13 + 1;
        } while (plVar13 != (longlong *)(_DAT_142e98bc8 + 0x5841b8));
        bVar24 = bStack_77;
        if (uVar12 != 0) {
          if (1 < (int)uVar12) {
            bVar24 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
            sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
            uVar2 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
            uVar3 = *(ushort *)(plStack_70 + 1);
            plVar13 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
            if ((plVar13 == (longlong *)0x0) ||
               (cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar7 == '\0')) {
              uVar20 = 0;
            }
            else {
              uVar20 = (uint)*(ushort *)(plVar13 + 1);
            }
            uVar20 = (uint)(ushort)((bVar24 - 1) + sVar1 * 0xc) + (uint)uVar2 + (uint)uVar3 + uVar20
            ;
            uVar9 = (uVar20 & 0xf) + 1;
            uVar25 = (ulonglong)uVar9;
            if (uVar9 != 0) {
              do {
                uVar20 = uVar20 * 0x693d4b5 + 0xd6faaf49;
                uVar20 = uVar20 * 0x10000 | uVar20 >> 0x10;
                uVar25 = uVar25 - 1;
              } while (uVar25 != 0);
            }
            uVar20 = uVar20 * 0x41c64e6d + 0x3039;
            uVar25 = (longlong)(int)(uVar20 * 0x10000 & 0x7fffffff | uVar20 >> 0x10) %
                     (longlong)(int)uVar12 & 0xffffffff;
          }
          puVar10 = (undefined8 *)*puVar10;
          uVar20 = (uint)uVar25;
          while (0 < (int)uVar20) {
            puVar10 = (undefined8 *)*puVar10;
            uVar20 = (int)uVar25 - 1;
            uVar25 = (ulonglong)uVar20;
          }
          if ((int)uVar20 < 0) {
            uVar25 = (ulonglong)-uVar20;
            do {
              puVar10 = (undefined8 *)puVar10[1];
              uVar25 = uVar25 - 1;
            } while (uVar25 != 0);
          }
          bVar24 = *(byte *)(puVar10 + 2);
        }
      }
    }
  }
  else {
    uVar12 = 0;
    if (1 < (int)uVar25) {
      bVar24 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
      sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
      uVar2 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
      uVar3 = *(ushort *)(param_1 + 1);
      plVar13 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      if ((plVar13 == (longlong *)0x0) ||
         (cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar7 == '\0')) {
        uVar20 = 0;
      }
      else {
        uVar20 = (uint)*(ushort *)(plVar13 + 1);
      }
      uVar20 = (uint)(ushort)((bVar24 - 1) + sVar1 * 0xc) + (uint)uVar2 + (uint)uVar3 + uVar20;
      uVar9 = (uVar20 & 0xf) + 1;
      uVar12 = (ulonglong)uVar9;
      if (uVar9 != 0) {
        do {
          uVar20 = uVar20 * 0x693d4b5 + 0xd6faaf49;
          uVar20 = uVar20 * 0x10000 | uVar20 >> 0x10;
          uVar12 = uVar12 - 1;
        } while (uVar12 != 0);
      }
      uVar20 = uVar20 * 0x41c64e6d + 0x3039;
      uVar12 = (longlong)(int)(uVar20 * 0x10000 & 0x7fffffff | uVar20 >> 0x10) %
               (longlong)(int)uVar25 & 0xffffffff;
    }
    puVar15 = (undefined8 *)*puVar10;
    uVar20 = (uint)uVar12;
    while (0 < (int)uVar20) {
      puVar15 = (undefined8 *)*puVar15;
      uVar20 = (int)uVar12 - 1;
      uVar12 = (ulonglong)uVar20;
    }
    if ((int)uVar20 < 0) {
      uVar25 = (ulonglong)-uVar20;
      do {
        puVar15 = (undefined8 *)puVar15[1];
        uVar25 = uVar25 - 1;
      } while (uVar25 != 0);
    }
    bStack_77 = *(byte *)(puVar15 + 2);
    bVar24 = bStack_77;
    if (bStack_77 == 0) goto LAB_141b406da;
  }
LAB_141b40a2f:
  plVar13 = plStack_70;
  bVar26 = 0;
  if (bVar24 == 0) {
LAB_141b40d6d:
    if ((byte)(bVar24 - 1) < 0x96) {
      if (0x96 < (ulonglong)bVar24) {
        FUN_140584f70();
        pcVar6 = (code *)swi(3);
        (*pcVar6)();
        return;
      }
      plVar13 = *(longlong **)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)bVar24 * 8);
    }
    else {
      plVar13 = (longlong *)0x0;
    }
    plVar23 = plStack_70;
    if (param_6 == '\0') {
      FUN_141720240(&DAT_142c64650);
      plVar23 = plStack_70;
      if (bVar24 == 0) {
        uVar11 = FUN_14171cec0(&DAT_142c64650,0x3a9d2);
        FUN_14000fd60(uVar11,0,0);
        plVar23 = plStack_70;
      }
      else if ((bVar24 < 0x97) &&
              (*(char *)((ulonglong)bVar24 + 0x1cf + (longlong)plStack_70) == '\x01')) {
        _DAT_142c67198 = (undefined2)plStack_70[1];
        if ((plVar13 != (longlong *)0x0) &&
           (cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar7 != '\0')) {
          lVar14 = _DAT_142c0a268;
          if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
             ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
            lVar14 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
            lVar14 = (ulonglong)
                     *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x125 + lVar14) +
                     lVar14;
          }
          psVar17 = (short *)FUN_141b43900(plVar13);
          puVar22 = (undefined1 *)0x142c65d98;
          for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
            *puVar22 = 0;
            puVar22 = puVar22 + 1;
          }
          if (lVar14 != 0) {
            FUN_140014c70();
            FUN_140014c70();
            FUN_140014510();
          }
          puVar22 = (undefined1 *)0x142c65f98;
          for (lVar14 = 0x200; lVar14 != 0; lVar14 = lVar14 + -1) {
            *puVar22 = 0;
            puVar22 = puVar22 + 1;
          }
          if (psVar17 != (short *)0x0) {
            FUN_140014c70();
            sVar1 = *psVar17;
            while (sVar1 != 0) {
              psVar17 = psVar17 + 1;
              sVar1 = *psVar17;
            }
            FUN_140014c70();
            FUN_140014510();
          }
          puVar22 = (undefined1 *)0x142c66198;
          for (lVar14 = 0x200; lVar14 != 0; lVar14 = lVar14 + -1) {
            *puVar22 = 0;
            puVar22 = puVar22 + 1;
          }
          puVar22 = (undefined1 *)0x142c66398;
          for (lVar14 = 0x200; lVar14 != 0; lVar14 = lVar14 + -1) {
            *puVar22 = 0;
            puVar22 = puVar22 + 1;
          }
          puVar22 = (undefined1 *)0x142c66598;
          for (lVar14 = 0x200; lVar14 != 0; lVar14 = lVar14 + -1) {
            *puVar22 = 0;
            puVar22 = puVar22 + 1;
          }
        }
        uStack_88 = CONCAT44(uStack_88._4_4_,1);
        FUN_141565f40(_DAT_142e99738 + 0x140,2,0,0);
        uVar11 = FUN_14171cec0(&DAT_142c64650,0x3a9d0);
        FUN_14000fd60(uVar11,0,0);
      }
      else {
        _DAT_142c67198 = (undefined2)plStack_70[1];
        if ((plVar13 != (longlong *)0x0) &&
           (cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar7 != '\0')) {
          uVar11 = FUN_1417daf60(0x142c64398,0x125);
          uVar16 = FUN_141b43900(plVar13);
          uStack_88 = 0;
          FUN_14171ff10(&DAT_142c64650,uVar11,uVar16,0);
        }
        _DAT_142c65d70 = bVar26 - 1;
        _DAT_142c65d74 = (uint)bVar26;
        uStack_88 = CONCAT44(uStack_88._4_4_,1);
        FUN_141565f40(_DAT_142e99738 + 0x140,2,0,0);
        uVar11 = FUN_14171cec0(&DAT_142c64650,0x3a9d1);
        FUN_14000fd60(uVar11,0,0);
      }
    }
    uVar2 = *(ushort *)(_DAT_142e9c960 + 0x3b0);
    if ((ushort)(uVar2 - 1) < 0x4b0) {
      if (0x4b0 < (ulonglong)uVar2) {
        FUN_140584f70();
LAB_141b411ce:
        FUN_141227b78(&UNK_142575aa0);
        pcVar6 = (code *)swi(3);
        (*pcVar6)();
        return;
      }
      plVar21 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar2 * 8);
      if ((((plVar21 != (longlong *)0x0) &&
           (cVar7 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar7 != '\0')) &&
          (*(char *)((longlong)plVar21 + 0xc) == '\x01')) &&
         ((_DAT_142ea65b8 == 0 || (*(int *)(_DAT_142ea65b8 + 0x1600) == 0)))) {
        if ((bVar24 < 0x97) && (*(char *)((ulonglong)bVar24 + 0x1cf + (longlong)plVar23) == '\x01'))
        {
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = (undefined2)plVar23[1];
          _DAT_142c6719a = 0;
          uVar11 = FUN_1417daf60(0x142c64398,0x125);
          uVar16 = FUN_141b43900(plVar13);
          uStack_88 = 0;
          FUN_14171ff10(&DAT_142c64650,uVar11,uVar16,0);
          uVar11 = 0x35beb;
        }
        else {
          _DAT_142c67198 = (undefined2)plVar23[1];
          uVar11 = FUN_1417daf60(0x142c64398,0x125);
          uVar16 = FUN_141b43900(plVar13);
          uStack_88 = 0;
          FUN_14171ff10(&DAT_142c64650,uVar11,uVar16,0);
          _DAT_142c65d70 = bVar26 - 1;
          _DAT_142c65d74 = (uint)bVar26;
          uVar11 = 0x35bec;
        }
        uVar11 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar11);
        FUN_14064dd30(uVar11,0,0);
      }
    }
  }
  else {
    if (bVar24 < 0x97) {
      bVar26 = *(byte *)((ulonglong)bVar24 + 0x1cf + (longlong)plStack_70);
    }
    bVar26 = bVar26 + 1;
    if (bVar26 < 4) {
      plVar23 = (longlong *)(_DAT_142e98bc8 + 0x558a20);
      for (plVar21 = (longlong *)(_DAT_142e98bc8 + 0x557758); plVar21 != plVar23;
          plVar21 = plVar21 + 1) {
        plVar5 = (longlong *)*plVar21;
        if ((((plVar5 != (longlong *)0x0) &&
             (cVar7 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar7 != '\0')) &&
            (*(char *)((longlong)plVar5 + 10) == '\x02')) &&
           (((ushort)bVar24 == *(ushort *)((longlong)plVar5 + 0xc) &&
            ((uint)bVar26 == (int)*(char *)((longlong)plVar5 + 0xe))))) {
          uVar2 = *(ushort *)(plVar5 + 1);
          if ((ushort)(uVar2 - 1) < 600) {
            if (600 < (ulonglong)uVar2) {
              FUN_140584f70();
              pcVar6 = (code *)swi(3);
              (*pcVar6)();
              return;
            }
            uVar11 = *(undefined8 *)(_DAT_142e98bc8 + 0x557758 + (ulonglong)uVar2 * 8);
          }
          else {
            uVar11 = 0;
          }
          FUN_141791a30(plVar13,uVar11);
          if (puStack_58 != (undefined4 *)0x0) {
            *puStack_58 = 1;
          }
        }
      }
      goto LAB_141b40d6d;
    }
  }
  FUN_140010c50(&puStack_68);
  lVar14 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar14 + 0x28) + 0x58))(*(longlong **)(lVar14 + 0x28),puStack_68);
LAB_141b411a4:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_a8);
  return;
}

