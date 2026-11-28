
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b760f0(longlong param_1)

{
  byte bVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  bool bVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  char cVar9;
  ushort uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  longlong *plVar13;
  longlong lVar14;
  undefined8 *puVar15;
  longlong *plVar16;
  longlong *plVar17;
  longlong lVar18;
  undefined8 *puVar19;
  longlong lVar20;
  uint uVar21;
  longlong *plVar22;
  longlong *plVar23;
  undefined1 *puVar24;
  longlong *plVar25;
  longlong *plVar26;
  longlong *plVar27;
  undefined4 uVar28;
  undefined1 auStack_7c8 [32];
  longlong lStack_7a8;
  longlong *plStack_7a0;
  undefined *puStack_798;
  longlong *plStack_790;
  longlong *plStack_788;
  longlong *plStack_778;
  longlong *plStack_770;
  longlong *plStack_768;
  undefined8 uStack_760;
  undefined *puStack_758;
  undefined1 auStack_738 [8];
  longlong *plStack_730;
  longlong *plStack_728;
  longlong *plStack_710;
  undefined8 auStack_6f8 [72];
  undefined8 uStack_4b8;
  undefined4 uStack_284;
  undefined2 uStack_280;
  undefined4 uStack_27c;
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  undefined4 uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_760 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_7c8;
  uStack_278 = 100000;
  plVar22 = (longlong *)0x0;
  auStack_274[0] = 0;
  uStack_40 = 0;
  bVar6 = false;
  uStack_3c = 0;
  lStack_7a8 = param_1;
  uVar10 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar25 = plVar22;
  if ((ushort)(uVar10 - 1) < 0x1450) {
    plVar26 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar10 * 8);
    if ((((plVar26 != (longlong *)0x0) &&
         (cVar9 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar9 != '\0')) &&
        ((longlong *)plVar26[2] != (longlong *)0x0)) &&
       ((cVar9 = (**(code **)(*(longlong *)plVar26[2] + 0x48))(), cVar9 != '\0' &&
        (*(char *)(plVar26[2] + 8) == '\x01')))) {
      plVar25 = (longlong *)plVar26[3];
    }
  }
  else {
    plVar26 = (longlong *)0x0;
  }
  bVar1 = *(byte *)(param_1 + 0xc);
  plVar23 = plVar22;
  if ((byte)(bVar1 - 1) < 0x16) {
    if (0x16 < (ulonglong)bVar1) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x585528 + (ulonglong)bVar1 * 8);
  }
  plStack_7a0 = plVar23;
  if (((plVar26 == (longlong *)0x0) ||
      (cVar9 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar9 == '\0')) ||
     (((longlong *)plVar26[2] == (longlong *)0x0 ||
      ((cVar9 = (**(code **)(*(longlong *)plVar26[2] + 0x48))(), cVar9 == '\0' ||
       (*(char *)(plVar26[2] + 8) != '\x01')))))) {
    bVar6 = true;
  }
  if (((plVar23 != (longlong *)0x0) &&
      (cVar9 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar9 != '\0')) && (!bVar6)) {
    plStack_778 = (longlong *)0x0;
    plStack_768 = (longlong *)0x0;
    plStack_770 = (longlong *)0x0;
    uStack_44 = 1;
    FUN_14170fcc0(plStack_7a0,auStack_738);
    puStack_798 = &UNK_142596890;
    puStack_758 = &UNK_142596890;
    plVar23 = plVar22;
    plVar27 = plVar22;
    plVar2 = plVar22;
    plStack_788 = plStack_728;
    plStack_790 = plStack_730;
joined_r0x000141b762bf:
    if (plStack_790 != plStack_710) {
      plVar2 = (longlong *)*plStack_790;
      if ((plVar2 != (longlong *)0x0) &&
         (cVar9 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar9 != '\0')) {
        uStack_4b8._0_4_ = 100000;
        uStack_4b8._4_2_ = 0;
        uStack_280 = 0;
        uStack_27c = 0;
        uStack_284 = 1;
        plVar16 = plVar22;
        if (((longlong *)plVar2[0x12] != (longlong *)0x0) &&
           (cVar9 = (**(code **)(*(longlong *)plVar2[0x12] + 0x48))(), cVar9 != '\0')) {
          plVar16 = *(longlong **)(plVar2[0x12] + 0x10);
        }
        if (plVar16 != plVar25) {
          uStack_44 = 0;
          uStack_284 = 0;
        }
        uVar11 = FUN_141b44ad0(plVar2);
        uVar12 = FUN_140014c70();
        FUN_140014c50(uVar12,(undefined4 *)((longlong)&uStack_4b8 + 4),0x2000,uVar11);
        if (plVar23 == plVar27) {
          FUN_140669570(&plStack_778,plVar27,&uStack_4b8);
          plVar23 = plStack_768;
          plVar27 = plStack_770;
        }
        else {
          lVar20 = 4;
          plVar2 = plVar27;
          plVar16 = &uStack_4b8;
          do {
            plVar17 = plVar16;
            plVar13 = plVar2;
            lVar14 = plVar17[1];
            *plVar13 = *plVar17;
            plVar13[1] = lVar14;
            lVar14 = plVar17[3];
            plVar13[2] = plVar17[2];
            plVar13[3] = lVar14;
            lVar14 = plVar17[5];
            plVar13[4] = plVar17[4];
            plVar13[5] = lVar14;
            lVar14 = plVar17[7];
            plVar13[6] = plVar17[6];
            plVar13[7] = lVar14;
            lVar14 = plVar17[9];
            plVar13[8] = plVar17[8];
            plVar13[9] = lVar14;
            lVar14 = plVar17[0xb];
            plVar13[10] = plVar17[10];
            plVar13[0xb] = lVar14;
            lVar14 = plVar17[0xd];
            plVar13[0xc] = plVar17[0xc];
            plVar13[0xd] = lVar14;
            lVar14 = plVar17[0xf];
            plVar13[0xe] = plVar17[0xe];
            plVar13[0xf] = lVar14;
            lVar20 = lVar20 + -1;
            plVar2 = plVar13 + 0x10;
            plVar16 = plVar17 + 0x10;
          } while (lVar20 != 0);
          lVar20 = plVar17[0x11];
          plVar13[0x10] = plVar17[0x10];
          plVar13[0x11] = lVar20;
          lVar20 = plVar17[0x13];
          plVar13[0x12] = plVar17[0x12];
          plVar13[0x13] = lVar20;
          uVar28 = *(undefined4 *)((longlong)plVar17 + 0xa4);
          lVar20 = plVar17[0x15];
          uVar4 = *(undefined4 *)((longlong)plVar17 + 0xac);
          *(int *)(plVar13 + 0x14) = (int)plVar17[0x14];
          *(undefined4 *)((longlong)plVar13 + 0xa4) = uVar28;
          *(int *)(plVar13 + 0x15) = (int)lVar20;
          *(undefined4 *)((longlong)plVar13 + 0xac) = uVar4;
          lVar20 = plVar17[0x17];
          plVar13[0x16] = plVar17[0x16];
          plVar13[0x17] = lVar20;
          plStack_770 = plVar27 + 0x48;
          plVar27 = plStack_770;
        }
      }
      do {
        plStack_790 = (longlong *)plStack_790[1];
        plVar2 = plStack_778;
        if (plStack_790 == plStack_788) break;
        cVar9 = (**(code **)(puStack_798 + 8))(&puStack_798);
        plVar2 = plStack_778;
      } while (cVar9 == '\0');
      goto joined_r0x000141b762bf;
    }
    FUN_141720240(&DAT_142c64650);
    lVar20 = lStack_7a8;
    uVar11 = 0x30d67;
    if (*(int *)(lStack_7a8 + 4) != 0) {
      uVar11 = 0x30d68;
    }
    lVar14 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar11);
    puVar24 = (undefined1 *)0x142c65d98;
    for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar14 != 0) {
      FUN_140014c70();
      uVar28 = FUN_140014c70();
      FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar14);
    }
    lVar14 = FUN_141b44550(plVar26);
    puVar24 = (undefined1 *)0x142c65f98;
    for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar14 != 0) {
      FUN_140014c70();
      uVar28 = FUN_140014c70();
      FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar14);
    }
    lVar14 = FUN_141b44240(plStack_7a0);
    puVar24 = (undefined1 *)0x142c66198;
    for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar14 != 0) {
      FUN_140014c70();
      uVar28 = FUN_140014c70();
      FUN_140014510(uVar28,0x142c66198,0x1fe,lVar14);
    }
    uVar11 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e5a);
    uVar12 = FUN_140014c70();
    FUN_140014c50(uVar12,auStack_274,0x2000,uVar11);
    uStack_40 = CONCAT11(uStack_40._1_1_,1);
    lVar14 = 4;
    puVar7 = &uStack_4b8;
    puVar8 = (undefined8 *)&uStack_278;
    do {
      puVar19 = puVar8;
      puVar15 = puVar7;
      uVar11 = puVar19[1];
      *puVar15 = *puVar19;
      puVar15[1] = uVar11;
      uVar11 = puVar19[3];
      puVar15[2] = puVar19[2];
      puVar15[3] = uVar11;
      uVar11 = puVar19[5];
      puVar15[4] = puVar19[4];
      puVar15[5] = uVar11;
      uVar11 = puVar19[7];
      puVar15[6] = puVar19[6];
      puVar15[7] = uVar11;
      uVar11 = puVar19[9];
      puVar15[8] = puVar19[8];
      puVar15[9] = uVar11;
      uVar11 = puVar19[0xb];
      puVar15[10] = puVar19[10];
      puVar15[0xb] = uVar11;
      uVar11 = puVar19[0xd];
      puVar15[0xc] = puVar19[0xc];
      puVar15[0xd] = uVar11;
      uVar11 = puVar19[0xf];
      puVar15[0xe] = puVar19[0xe];
      puVar15[0xf] = uVar11;
      lVar14 = lVar14 + -1;
      puVar7 = puVar15 + 0x10;
      puVar8 = puVar19 + 0x10;
    } while (lVar14 != 0);
    uVar11 = puVar19[0x11];
    puVar15[0x10] = puVar19[0x10];
    puVar15[0x11] = uVar11;
    uVar11 = puVar19[0x13];
    puVar15[0x12] = puVar19[0x12];
    puVar15[0x13] = uVar11;
    uVar28 = *(undefined4 *)((longlong)puVar19 + 0xa4);
    uVar4 = *(undefined4 *)(puVar19 + 0x15);
    uVar5 = *(undefined4 *)((longlong)puVar19 + 0xac);
    *(undefined4 *)(puVar15 + 0x14) = *(undefined4 *)(puVar19 + 0x14);
    *(undefined4 *)((longlong)puVar15 + 0xa4) = uVar28;
    *(undefined4 *)(puVar15 + 0x15) = uVar4;
    *(undefined4 *)((longlong)puVar15 + 0xac) = uVar5;
    uVar28 = *(undefined4 *)((longlong)puVar19 + 0xb4);
    uVar4 = *(undefined4 *)(puVar19 + 0x17);
    uVar5 = *(undefined4 *)((longlong)puVar19 + 0xbc);
    *(undefined4 *)(puVar15 + 0x16) = *(undefined4 *)(puVar19 + 0x16);
    *(undefined4 *)((longlong)puVar15 + 0xb4) = uVar28;
    *(undefined4 *)(puVar15 + 0x17) = uVar4;
    *(undefined4 *)((longlong)puVar15 + 0xbc) = uVar5;
    FUN_141b46c80(_DAT_142e9c960,&uStack_4b8,*(int *)(lVar20 + 4) != 0);
    if (plVar2 != plVar27) {
      lVar20 = ((longlong)plVar27 - (longlong)plVar2) / 0x12 +
               ((longlong)plVar27 - (longlong)plVar2 >> 0x3f);
      plVar25 = plVar2;
      do {
        uVar21 = (int)plVar22 + 1;
        plVar22 = (longlong *)(ulonglong)uVar21;
        lVar14 = 4;
        plVar26 = &uStack_4b8;
        plVar23 = plVar25;
        do {
          plVar13 = plVar23;
          plVar16 = plVar26;
          lVar18 = plVar13[1];
          *plVar16 = *plVar13;
          plVar16[1] = lVar18;
          lVar18 = plVar13[3];
          plVar16[2] = plVar13[2];
          plVar16[3] = lVar18;
          lVar18 = plVar13[5];
          plVar16[4] = plVar13[4];
          plVar16[5] = lVar18;
          lVar18 = plVar13[7];
          plVar16[6] = plVar13[6];
          plVar16[7] = lVar18;
          lVar18 = plVar13[9];
          plVar16[8] = plVar13[8];
          plVar16[9] = lVar18;
          lVar18 = plVar13[0xb];
          plVar16[10] = plVar13[10];
          plVar16[0xb] = lVar18;
          lVar18 = plVar13[0xd];
          plVar16[0xc] = plVar13[0xc];
          plVar16[0xd] = lVar18;
          lVar18 = plVar13[0xf];
          plVar16[0xe] = plVar13[0xe];
          plVar16[0xf] = lVar18;
          lVar14 = lVar14 + -1;
          plVar26 = plVar16 + 0x10;
          plVar23 = plVar13 + 0x10;
        } while (lVar14 != 0);
        lVar14 = plVar13[0x11];
        plVar16[0x10] = plVar13[0x10];
        plVar16[0x11] = lVar14;
        lVar14 = plVar13[0x13];
        plVar16[0x12] = plVar13[0x12];
        plVar16[0x13] = lVar14;
        lVar14 = plVar13[0x15];
        plVar16[0x14] = plVar13[0x14];
        plVar16[0x15] = lVar14;
        lVar14 = plVar13[0x17];
        plVar16[0x16] = plVar13[0x16];
        plVar16[0x17] = lVar14;
        if (uVar21 == (int)(lVar20 >> 5) - (int)(lVar20 >> 0x3f)) {
          uStack_280 = CONCAT11(uStack_280._1_1_,(char)uStack_280 + -1);
        }
        lVar14 = 4;
        puVar7 = auStack_6f8;
        puVar8 = &uStack_4b8;
        do {
          puVar19 = puVar8;
          puVar15 = puVar7;
          uVar11 = puVar19[1];
          *puVar15 = *puVar19;
          puVar15[1] = uVar11;
          uVar11 = puVar19[3];
          puVar15[2] = puVar19[2];
          puVar15[3] = uVar11;
          uVar11 = puVar19[5];
          puVar15[4] = puVar19[4];
          puVar15[5] = uVar11;
          uVar11 = puVar19[7];
          puVar15[6] = puVar19[6];
          puVar15[7] = uVar11;
          uVar11 = puVar19[9];
          puVar15[8] = puVar19[8];
          puVar15[9] = uVar11;
          uVar11 = puVar19[0xb];
          puVar15[10] = puVar19[10];
          puVar15[0xb] = uVar11;
          uVar11 = puVar19[0xd];
          puVar15[0xc] = puVar19[0xc];
          puVar15[0xd] = uVar11;
          uVar11 = puVar19[0xf];
          puVar15[0xe] = puVar19[0xe];
          puVar15[0xf] = uVar11;
          lVar14 = lVar14 + -1;
          puVar7 = puVar15 + 0x10;
          puVar8 = puVar19 + 0x10;
        } while (lVar14 != 0);
        uVar11 = puVar19[0x11];
        puVar15[0x10] = puVar19[0x10];
        puVar15[0x11] = uVar11;
        uVar11 = puVar19[0x13];
        puVar15[0x12] = puVar19[0x12];
        puVar15[0x13] = uVar11;
        uVar28 = *(undefined4 *)((longlong)puVar19 + 0xa4);
        uVar4 = *(undefined4 *)(puVar19 + 0x15);
        uVar5 = *(undefined4 *)((longlong)puVar19 + 0xac);
        *(undefined4 *)(puVar15 + 0x14) = *(undefined4 *)(puVar19 + 0x14);
        *(undefined4 *)((longlong)puVar15 + 0xa4) = uVar28;
        *(undefined4 *)(puVar15 + 0x15) = uVar4;
        *(undefined4 *)((longlong)puVar15 + 0xac) = uVar5;
        uVar28 = *(undefined4 *)((longlong)puVar19 + 0xb4);
        uVar4 = *(undefined4 *)(puVar19 + 0x17);
        uVar5 = *(undefined4 *)((longlong)puVar19 + 0xbc);
        *(undefined4 *)(puVar15 + 0x16) = *(undefined4 *)(puVar19 + 0x16);
        *(undefined4 *)((longlong)puVar15 + 0xb4) = uVar28;
        *(undefined4 *)(puVar15 + 0x17) = uVar4;
        *(undefined4 *)((longlong)puVar15 + 0xbc) = uVar5;
        FUN_141b46c80(_DAT_142e9c960,auStack_6f8,0);
        plVar25 = plVar25 + 0x48;
      } while (plVar25 != plVar27);
    }
    if (plVar2 != (longlong *)0x0) {
      lVar20 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar20 + 0x28) + 0x58))(*(longlong **)(lVar20 + 0x28),plVar2);
    }
  }
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_7c8);
  return;
}

