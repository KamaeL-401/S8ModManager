
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14185bc50(longlong *param_1,undefined8 param_2)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  code *pcVar5;
  bool bVar6;
  uint *puVar7;
  char cVar8;
  undefined1 uVar9;
  byte bVar10;
  char cVar11;
  char cVar12;
  undefined2 uVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  undefined4 uVar17;
  longlong lVar18;
  longlong lVar19;
  ulonglong uVar20;
  undefined8 uVar21;
  undefined8 *puVar22;
  undefined8 *puVar23;
  longlong *plVar24;
  longlong *plVar25;
  longlong lVar26;
  uint *puVar27;
  undefined8 uVar28;
  byte bVar29;
  undefined4 uVar30;
  int iVar31;
  longlong lVar32;
  uint uVar33;
  longlong lVar34;
  int iVar35;
  undefined8 unaff_RBX;
  undefined **ppuVar36;
  longlong *plVar37;
  longlong *plVar38;
  undefined4 *puVar39;
  undefined1 *puVar40;
  char cVar41;
  uint **ppuVar42;
  bool bVar43;
  undefined4 unaff_XMM6_Da;
  undefined4 unaff_XMM6_Db;
  undefined4 unaff_XMM6_Dc;
  undefined4 unaff_XMM6_Dd;
  undefined1 auStackX_8 [8];
  undefined1 auStackX_10 [8];
  longlong alStackX_18 [2];
  undefined4 uStack_4518;
  undefined4 uStack_4514;
  uint uStack_4508;
  undefined1 auStack_44c8 [8200];
  longlong lStack_24c0;
  undefined8 uStack_24b0;
  undefined8 uStack_24a8;
  longlong lStack_24a0;
  undefined8 uStack_2490;
  undefined8 uStack_2488;
  undefined4 uStack_2480;
  undefined4 uStack_247c;
  undefined4 uStack_2478;
  undefined4 uStack_2474;
  undefined8 uStack_2470;
  undefined1 auStack_2468 [208];
  undefined4 uStack_2398;
  undefined2 uStack_2394;
  undefined1 auStack_2392 [130];
  undefined4 uStack_2310;
  undefined1 auStack_230c [520];
  undefined4 uStack_2104;
  undefined8 uStack_380;
  undefined8 uStack_378;
  undefined8 uStack_370;
  undefined8 uStack_360;
  undefined8 uStack_358;
  undefined4 uStack_350;
  undefined4 uStack_34c;
  undefined4 uStack_348;
  undefined4 uStack_344;
  undefined8 uStack_340;
  undefined1 auStack_338 [208];
  uint *apuStack_268 [2];
  uint *puStack_258;
  ulonglong uStack_250;
  undefined8 uStack_248;
  undefined4 uStack_240;
  undefined2 uStack_23c;
  undefined1 uStack_23a;
  undefined4 uStack_238;
  undefined1 uStack_234;
  undefined *puStack_228;
  uint *puStack_220;
  uint auStack_218 [28];
  uint auStack_1a8 [28];
  uint auStack_138 [28];
  uint auStack_c8 [28];
  ulonglong uStack_58;
  undefined8 uStack_40;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_40 = 0x14185bc76;
  lVar18 = FUN_141229490();
  lVar18 = -lVar18;
  *(undefined8 *)(&stack0x00004578 + lVar18) = unaff_RBX;
  *(undefined4 *)(&stack0x00004518 + lVar18) = unaff_XMM6_Da;
  *(undefined4 *)(&stack0x0000451c + lVar18) = unaff_XMM6_Db;
  *(undefined4 *)(&stack0x00004520 + lVar18) = unaff_XMM6_Dc;
  *(undefined4 *)(&stack0x00004524 + lVar18) = unaff_XMM6_Dd;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar18);
  *(longlong **)((longlong)alStackX_18 + lVar18 + 8) = param_1;
  *(undefined8 *)((longlong)alStackX_18 + lVar18) = param_2;
  pcVar5 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bcb2;
  cVar8 = (*pcVar5)();
  if ((cVar8 == '\0') || (*(longlong **)((longlong)alStackX_18 + lVar18) == (longlong *)0x0))
  goto LAB_14185e625;
  pcVar5 = *(code **)(**(longlong **)((longlong)alStackX_18 + lVar18) + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bcce;
  cVar8 = (*pcVar5)();
  lVar34 = _DAT_142e98bc8;
  if (cVar8 == '\0') goto LAB_14185e625;
  *(undefined4 *)(&stack0x0000002c + lVar18) = 0;
  (&stack0x00000030)[lVar18] = 0;
  (&stack0x00000029)[lVar18] = 0;
  plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18);
  plVar37 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
  plVar38 = (longlong *)0x0;
  if (plVar37 == (longlong *)0x0) {
LAB_14185bdce:
    *(undefined1 **)(&stack0x00000038 + lVar18) = &stack0x0000002c + lVar18;
    *(longlong *)(&stack0x00000040 + lVar18) = (longlong)alStackX_18 + lVar18;
    plVar25 = (longlong *)0x0;
    if (plVar38 == (longlong *)0x0) {
LAB_14185be1c:
      (&stack0x0000002a)[lVar18] = 0;
    }
    else {
      pcVar5 = *(code **)(*plVar38 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bdf9;
      cVar8 = (*pcVar5)(plVar38);
      if (cVar8 == '\0') {
        plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
        goto LAB_14185be1c;
      }
      (&stack0x0000002a)[lVar18] = plVar38 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
      plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
    }
    plVar37 = *(longlong **)((longlong)alStackX_18 + lVar18);
    if ((plVar25 != plVar37) && (plVar25 != (longlong *)0x0)) {
      pcVar5 = *(code **)(*plVar25 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185be46;
      cVar8 = (*pcVar5)(plVar25);
      if ((cVar8 == '\0') || (plVar37 == (longlong *)0x0)) goto LAB_14185bf13;
      pcVar5 = *(code **)(*plVar37 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185be60;
      cVar8 = (*pcVar5)(plVar37);
      if (cVar8 == '\0') goto LAB_14185bf13;
      lVar19 = plVar37[1];
      lVar26 = plVar25[1];
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185be84;
      uVar9 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)lVar26,(short)lVar19);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185be8c;
      cVar8 = FUN_1417b0ab0(uVar9);
      (&stack0x00000028)[lVar18] = cVar8;
      if ((((cVar8 != '\x06') ||
           (uVar1 = *(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8),
           0x144f < (ushort)(uVar1 - 1))) ||
          (iVar35 = *(int *)(_DAT_142e98bc8 + 0x226078 + (ulonglong)uVar1 * 4), iVar35 == -1)) ||
         (*(char *)((longlong)iVar35 + 0x6ad0 + _DAT_142e98bc8) != 'd')) goto LAB_14185bf18;
      uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bed6;
      FUN_1418579f0(uVar21);
      lVar34 = *(longlong *)((longlong)alStackX_18 + lVar18);
      if (((ushort)(*(ushort *)(lVar34 + 8) - 1) < 0x1450) &&
         (iVar35 = *(int *)(_DAT_142e98bc8 + 0x226078 + (ulonglong)*(ushort *)(lVar34 + 8) * 4),
         iVar35 != -1)) {
        *(undefined1 *)((longlong)iVar35 + 0x6ad0 + _DAT_142e98bc8) = 0;
        goto LAB_14185e616;
      }
LAB_14185e61b:
      uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
      *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185e625;
      FUN_1418592f0(uVar21,lVar34);
LAB_14185e625:
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e634;
      FUN_1412286e0(uStack_58 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar18));
      return;
    }
LAB_14185bf13:
    (&stack0x00000028)[lVar18] = 0x9c;
LAB_14185bf18:
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bf1d;
    lVar19 = FUN_140685840();
    iVar35 = *(int *)(lVar19 + 0x2134);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bf29;
    lVar19 = FUN_140685840();
    puStack_228 = (undefined *)CONCAT44(puStack_228._4_4_,*(undefined4 *)(lVar19 + 0x2138));
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bf3a;
    lVar19 = FUN_140685840();
    iVar31 = *(int *)(lVar19 + 0x213c);
    uVar1 = *(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
    uVar2 = *(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
    bVar10 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
    sVar3 = *(short *)(_DAT_142e98bc8 + 0x72d0);
    uVar4 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    if (plVar25 == (longlong *)0x0) {
LAB_14185bfb1:
      uVar14 = 0;
    }
    else {
      pcVar5 = *(code **)(*plVar25 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bfa7;
      cVar8 = (*pcVar5)(plVar25);
      if (cVar8 == '\0') goto LAB_14185bfb1;
      uVar14 = (uint)*(ushort *)(plVar25 + 1);
    }
    uVar14 = (uint)(ushort)((bVar10 - 1) + sVar3 * 0xc) + (uint)uVar2 + (uint)uVar1 + (uint)uVar4 +
             uVar14;
    uVar15 = (uVar14 & 0xf) + 1;
    uVar20 = (ulonglong)uVar15;
    if (uVar15 != 0) {
      do {
        uVar14 = uVar14 * 0x693d4b5 + 0xd6faaf49;
        uVar14 = uVar14 * 0x10000 | uVar14 >> 0x10;
        uVar20 = uVar20 - 1;
      } while (uVar20 != 0);
    }
    uVar14 = uVar14 * 0x41c64e6d + 0x3039;
    uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c00c;
    bVar10 = FUN_14175b170(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18));
    plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18);
    if (((ushort)(*(ushort *)(plVar25 + 1) - 1) < 0x1450) &&
       (iVar16 = *(int *)(_DAT_142e98bc8 + 0x226078 + (ulonglong)*(ushort *)(plVar25 + 1) * 4),
       iVar16 != -1)) {
      bVar29 = *(byte *)((longlong)iVar16 + 0x5cb2 + lVar34);
    }
    else {
      bVar29 = 0;
    }
    plVar37 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
    if ((plVar37 == plVar25) || (plVar37 == (longlong *)0x0)) {
LAB_14185c0b4:
      cVar8 = '\0';
    }
    else {
      pcVar5 = *(code **)(*plVar37 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c061;
      cVar8 = (*pcVar5)(plVar37);
      if ((cVar8 == '\0') || (plVar25 == (longlong *)0x0)) {
LAB_14185c0aa:
        plVar37 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
        plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18);
        goto LAB_14185c0b4;
      }
      pcVar5 = *(code **)(*plVar25 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c073;
      cVar8 = (*pcVar5)(plVar25);
      if (cVar8 == '\0') goto LAB_14185c0aa;
      lVar19 = plVar25[1];
      lVar26 = plVar37[1];
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c093;
      cVar8 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)lVar26,(short)lVar19);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c09e;
      FUN_1417b0ab0(cVar8);
      plVar37 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
      plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18);
    }
    apuStack_268[0] = (uint *)0x1;
    apuStack_268[1] = (uint *)((ulonglong)apuStack_268[1] & 0xffffffffff000000);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c0eb;
    iVar16 = FUN_14177b0f0(plVar37,plVar25,2,apuStack_268);
    uVar15 = *(uint *)(&stack0x00000030 + lVar18);
    if (((int)((uVar14 * 0x10000 & 0x7fffffff | uVar14 >> 0x10) % 100) <
         (int)((int)(0x4b - (uint)bVar10) / iVar35 + (int)cVar8 / iVar31 +
              (uint)bVar29 * (int)puStack_228)) && (uVar15 = uVar15 & 0xff, iVar16 != 0)) {
      uVar15 = 1;
    }
    iVar35 = 2;
    cVar8 = (&stack0x0000002a)[lVar18];
    cVar41 = (char)uVar15;
    if (cVar8 != '\0') {
      plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
      if (plVar25 == (longlong *)0x0) {
LAB_14185c185:
        bVar43 = false;
      }
      else {
        pcVar5 = *(code **)(*plVar25 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c156;
        cVar11 = (*pcVar5)(plVar25);
        if ((cVar11 == '\0') || (plVar25 != *(longlong **)(_DAT_142e98bc8 + 0xe0)))
        goto LAB_14185c185;
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c17c;
        cVar11 = FUN_141740660(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18));
        if (cVar11 == '\0') goto LAB_14185c185;
        bVar43 = true;
      }
      plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
      if (plVar25 == (longlong *)0x0) {
LAB_14185c1cc:
        bVar6 = false;
      }
      else {
        pcVar5 = *(code **)(*plVar25 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c19b;
        cVar11 = (*pcVar5)(plVar25);
        if ((cVar11 == '\0') || (plVar25 != *(longlong **)(_DAT_142e98bc8 + 0xe0)))
        goto LAB_14185c1cc;
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c1c4;
        cVar11 = FUN_141740b40(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18),0,0);
        if (cVar11 == '\0') goto LAB_14185c1cc;
        bVar6 = true;
      }
      if (bVar43) {
        if (bVar6) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c1ed;
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
          uVar14 = 0;
          _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8)
          ;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c22d;
          uVar21 = FUN_14171cec0(&DAT_142c64650,0x668d7);
          uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c23e;
          FUN_140595f60(uVar13,uVar21);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c24a;
          FUN_141720240(&DAT_142c64650);
          puVar27 = auStack_218;
          for (lVar19 = 100; lVar19 != 0; lVar19 = lVar19 + -1) {
            *(undefined1 *)puVar27 = 0;
            puVar27 = (uint *)((longlong)puVar27 + 1);
          }
          puVar27 = auStack_1a8;
          for (lVar19 = 100; lVar19 != 0; lVar19 = lVar19 + -1) {
            *(undefined1 *)puVar27 = 0;
            puVar27 = (uint *)((longlong)puVar27 + 1);
          }
          puVar27 = auStack_138;
          for (lVar19 = 100; lVar19 != 0; lVar19 = lVar19 + -1) {
            *(undefined1 *)puVar27 = 0;
            puVar27 = (uint *)((longlong)puVar27 + 1);
          }
          apuStack_268[0] = auStack_218;
          apuStack_268[1] = auStack_1a8;
          puStack_258 = auStack_138;
          puStack_228 = (undefined *)CONCAT26(puStack_228._6_2_,0x33803370336);
          ppuVar42 = apuStack_268;
          ppuVar36 = &puStack_228;
          do {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c2dc;
            FUN_141720240(&DAT_142c64650);
            lVar19 = _DAT_142c0a268;
            if ((((*(ushort *)ppuVar36 < 0xd8e) && (*(char *)(_DAT_142c643a0 + 0xc) == '\x01')) &&
                (_DAT_142c643a0 != 0)) && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
              lVar19 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
              lVar19 = (ulonglong)
                       *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) *
                                 (ulonglong)*(ushort *)ppuVar36 + lVar19) + lVar19;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c322;
            uVar21 = FUN_140014c70();
            *(longlong *)(&stack0xffffffffffffffe8 + lVar18) = lVar19;
            puVar27 = *ppuVar42;
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c33f;
            FUN_140014c50(uVar21,puVar27,0x2000,&UNK_14208abb0);
            uVar14 = uVar14 + 1;
            ppuVar36 = (undefined **)((longlong)ppuVar36 + 2);
            ppuVar42 = ppuVar42 + 1;
          } while (uVar14 < 3);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c35a;
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c37b;
          uVar21 = FUN_14171cec0(&DAT_142c64650,0x27119);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c38f;
          iVar35 = FUN_1417d9900(apuStack_268,3,uVar21);
          cVar8 = (&stack0x0000002a)[lVar18];
          if (iVar35 == 0) goto LAB_14185c6ae;
          if (iVar35 == 1) goto LAB_14185c4f9;
          if (iVar35 == 2) goto LAB_14185c3b1;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c3ef;
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
          _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8)
          ;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c42f;
          uVar21 = FUN_14171cec0(&DAT_142c64650,0x668d7);
          uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c440;
          FUN_140595f60(uVar13,uVar21);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c44c;
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
          _DAT_142c6719a = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c468;
          cVar11 = FUN_1417b7ca0();
          uVar21 = 0x27110;
          if (cVar11 != '\0') {
            uVar21 = 0x27126;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c483;
          uVar21 = FUN_14171cec0(&DAT_142c64650,uVar21);
          (&stack0xfffffffffffffff0)[lVar18] = 0;
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 0x7fffffff;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c4a3;
          iVar31 = FUN_140016710(uVar21,0x4d0,0x4ac,0);
          if (iVar31 != 0) {
LAB_14185c4f9:
            if (_DAT_142ea65b8 != 0) {
              *(undefined2 *)(_DAT_142ea65b8 + 0x110) =
                   *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
            }
            cVar8 = *(char *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 0x30);
            if (cVar8 == '\0') {
              uVar21 = 0x2e;
LAB_14185c533:
              *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c53a;
              FUN_141b8aad0(uVar21,0);
            }
            else if (cVar8 == '\x01') {
              uVar21 = 0x2f;
              goto LAB_14185c533;
            }
            auStackX_10[lVar18] = 0;
            auStackX_8[lVar18] = 0;
            (&stack0xfffffffffffffff8)[lVar18] = 0;
            *(undefined1 **)(&stack0xfffffffffffffff0 + lVar18) = &stack0x00000038 + lVar18;
            *(undefined8 *)(&stack0xffffffffffffffe8 + lVar18) = 0;
            uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c571;
            FUN_1417926b0(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18),2,0);
            uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c580;
            FUN_1418592f0(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18));
            if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
              *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c5a2;
              FUN_141bcc0a0();
            }
            goto LAB_14185e625;
          }
        }
LAB_14185c4b0:
        if ((bVar43) && (iVar35 == 2)) {
          uVar1 = *(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c4d0;
          lVar19 = FUN_140685840();
          if ((ushort)(uVar1 - 1) < 0x1450) {
            *(undefined1 *)((ulonglong)uVar1 + 0x2e5f + lVar34) = *(undefined1 *)(lVar19 + 0x2144);
          }
        }
      }
      else if (bVar6) {
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c5bb;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
        _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c5fb;
        uVar21 = FUN_14171cec0(&DAT_142c64650,0x668d7);
        uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c60c;
        FUN_140595f60(uVar13,uVar21);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c618;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        _DAT_142c6719a = 0;
        if (*(char *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 0x30) ==
            *(char *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 0x30)) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c64e;
          uVar21 = FUN_14171cec0(&DAT_142c64650,0x2711a);
          (&stack0xfffffffffffffff0)[lVar18] = 0;
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 0x7fffffff;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c66e;
          iVar31 = FUN_140016710(uVar21,0x4d0,0x4ac,0);
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c682;
          uVar21 = FUN_14171cec0(&DAT_142c64650,0x27111);
          (&stack0xfffffffffffffff0)[lVar18] = 0;
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 0x7fffffff;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c6a2;
          iVar31 = FUN_140016710(uVar21,0x4d0,0x4ac,0);
        }
        iVar35 = 2;
        if (iVar31 == 0) {
LAB_14185c3b1:
          uVar1 = *(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c3bf;
          lVar19 = FUN_140685840();
          if ((ushort)(uVar1 - 1) < 0x1450) {
            *(undefined1 *)((ulonglong)uVar1 + 0x42af + lVar34) = *(undefined1 *)(lVar19 + 0x2148);
          }
          goto LAB_14185c4b0;
        }
LAB_14185c6ae:
        puVar23 = (undefined8 *)0x0;
        if (_DAT_142ea65b8 != 0) {
          *(undefined2 *)(_DAT_142ea65b8 + 0x110) =
               *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        }
        apuStack_268[0] = (uint *)&UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c6ee;
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          apuStack_268[1] = (uint *)0x0;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c716;
          apuStack_268[1] = (uint *)FUN_140011170(0x1434c8668);
        }
        puVar27 = apuStack_268[1];
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c736;
          LeaveCriticalSection(0x142e9a720);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c74d;
        FUN_1417b88d0(*(undefined8 *)((longlong)alStackX_18 + lVar18),1,apuStack_268,0);
        puStack_228 = &UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c76a;
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_220 = (uint *)0x0;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c792;
          puStack_220 = (uint *)FUN_140011170(0x1434c8668);
        }
        puVar7 = puStack_220;
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c7b2;
          LeaveCriticalSection(0x142e9a720);
        }
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c7c9;
        FUN_1417b88d0(uVar21,1,&puStack_228,0);
        if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar7 < _DAT_1434c8660)) {
            puVar23 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar7 * 8);
          }
        }
        uVar14 = 0x14000;
        for (; puVar23 != (undefined8 *)0x0; puVar23 = (undefined8 *)puVar23[1]) {
          uVar21 = *puVar23;
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c829;
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar27 == (uint *)0x0) {
            uVar15 = 0x14000;
          }
          else {
            uVar15 = *puVar27;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c844;
          puVar22 = (undefined8 *)FUN_140011050(0x1434c8620,uVar15,1);
          if (puVar22 != (undefined8 *)0x0) {
            *puVar22 = uVar21;
          }
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c862;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        plVar37 = (longlong *)0x0;
        plVar25 = plVar37;
        if ((puVar27 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar27 < _DAT_1434c8660)) {
            plVar25 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar27 * 8);
          }
        }
        plVar38 = plVar37;
        if (plVar25 == (longlong *)0x0) {
LAB_14185c8e8:
          uVar30 = 0x29;
LAB_14185c8ed:
          *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c8f4;
          FUN_141b8aad0(uVar30,0);
        }
        else {
          do {
            uVar15 = (uint)plVar38 + 1;
            if ((*(byte *)(*plVar25 + 0x324) & 1) != 0) {
              uVar15 = (uint)plVar38;
            }
            plVar38 = (longlong *)(ulonglong)uVar15;
            plVar25 = (longlong *)plVar25[1];
          } while (plVar25 != (longlong *)0x0);
          if (uVar15 == 0) goto LAB_14185c8e8;
          if (uVar15 == 1) {
            uVar30 = 0x2a;
            goto LAB_14185c8ed;
          }
          if (uVar15 == 2) {
            uVar30 = 0x2b;
            goto LAB_14185c8ed;
          }
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c90a;
          EnterCriticalSection(0x142e9a720);
        }
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18);
        if (puVar27 == (uint *)0x0) {
          uVar15 = 0x14000;
        }
        else {
          uVar15 = *puVar27;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c92a;
        puVar23 = (undefined8 *)FUN_140011050(0x1434c8620,uVar15,1);
        if (puVar23 != (undefined8 *)0x0) {
          *puVar23 = uVar21;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c948;
          LeaveCriticalSection(0x142e9a720);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c95e;
            EnterCriticalSection(0x142e9a720);
          }
        }
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        if (puVar27 != (uint *)0x0) {
          uVar14 = *puVar27;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c97c;
        puVar23 = (undefined8 *)FUN_140011050(0x1434c8620,uVar14,1);
        if (puVar23 != (undefined8 *)0x0) {
          *puVar23 = uVar21;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185c99a;
          LeaveCriticalSection(0x142e9a720);
        }
        plVar25 = plVar37;
        if ((puVar27 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar27 < _DAT_1434c8660)) {
            plVar25 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar27 * 8);
          }
        }
        for (; plVar25 != (longlong *)0x0; plVar25 = (longlong *)plVar25[1]) {
          plVar38 = (longlong *)*plVar25;
          plVar24 = plVar37;
          if (plVar38 != (longlong *)0x0) {
            pcVar5 = *(code **)(*plVar38 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c9e1;
            cVar8 = (*pcVar5)(plVar38);
            if ((cVar8 != '\0') && (plVar24 = plVar38, plVar37 != (longlong *)0x0)) {
              pcVar5 = *(code **)(*plVar37 + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185c9f3;
              cVar8 = (*pcVar5)(plVar37);
              if (cVar8 != '\0') {
                *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185ca02;
                plVar24 = (longlong *)FUN_141743940(plVar37,plVar38);
              }
            }
          }
          plVar37 = plVar24;
        }
        auStackX_10[lVar18] = 0;
        auStackX_8[lVar18] = 0;
        (&stack0xfffffffffffffff8)[lVar18] = 0;
        *(undefined1 **)(&stack0xfffffffffffffff0 + lVar18) = &stack0x00000038 + lVar18;
        *(longlong **)(&stack0xffffffffffffffe8 + lVar18) = plVar37;
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185ca4a;
        FUN_1417926b0(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18),1,0);
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185ca59;
        FUN_1418592f0(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18));
        if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185ca73;
          FUN_141bcc0a0();
        }
        if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185ca99;
            EnterCriticalSection(0x142e9a720);
          }
          uVar14 = *puVar7;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185caa8;
          FUN_140015010(0x1434c8620,uVar14);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cab7;
          FUN_140015180(0x1434c8668,puVar7);
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cacd;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        if ((puVar27 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185caf3;
            EnterCriticalSection(0x142e9a720);
          }
          uVar14 = *puVar27;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cb02;
          FUN_140015010(0x1434c8620,uVar14);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cb11;
          FUN_140015180(0x1434c8668,puVar27);
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cb27;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        goto LAB_14185e625;
      }
      plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18);
      cVar11 = (&stack0x00000028)[lVar18];
      if ((cVar11 < '\x04') && (*(char *)((longlong)plVar25 + 0x81) != '\b')) {
        plVar37 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
        if (plVar37 != (longlong *)0x0) {
          pcVar5 = *(code **)(*plVar37 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cb6b;
          cVar12 = (*pcVar5)(plVar37);
          if ((cVar12 != '\0') && (plVar25 != (longlong *)0x0)) {
            pcVar5 = *(code **)(*plVar25 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cb85;
            cVar12 = (*pcVar5)(plVar25);
            if (cVar12 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cb9f;
              plVar25 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar37,plVar25);
              if (plVar25 != (longlong *)0x0) {
                pcVar5 = *(code **)(*plVar25 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cbb4;
                cVar12 = (*pcVar5)(plVar25);
                if (((cVar12 != '\0') && ((*(byte *)((longlong)plVar25 + 0x19) & 1) == 0)) &&
                   ((char)plVar25[3] == '\x02')) {
                  if ((&stack0x00000029)[lVar18] == '\x01') {
                    uVar20 = 0x668d3;
                  }
                  else {
                    uVar20 = 0x668a6;
                    if ((&stack0x00000029)[lVar18] == '\x02') {
                      uVar20 = 0x668d4;
                    }
                  }
                  *(undefined2 *)(&stack0x00000038 + lVar18) = 0x3d;
                  *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cc03;
                  FUN_141720240(&DAT_142c64650);
                  *(longlong *)(&stack0x00000040 + lVar18) =
                       *(longlong *)((longlong)alStackX_18 + lVar18);
                  puStack_258 = *(uint **)((longlong)alStackX_18 + lVar18 + 8);
                  _DAT_142c67198 =
                       *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
                  _DAT_142c6719a = (ulonglong)(ushort)puStack_258[2];
                  apuStack_268[0] = *(uint **)(&stack0x00000038 + lVar18);
                  apuStack_268[1] = *(uint **)(&stack0x00000040 + lVar18);
                  *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cc66;
                  uVar21 = FUN_14171cec0(&DAT_142c64650,uVar20 & 0xffffffff);
                  uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
                  *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cc7e;
                  FUN_1405960a0(uVar13,uVar21,apuStack_268);
                  *(undefined4 *)(&stack0x0000002c + lVar18) = 1;
                  goto LAB_14185ced5;
                }
              }
            }
          }
          goto LAB_14185d101;
        }
        goto LAB_14185d106;
      }
      if ((&stack0x00000029)[lVar18] == '\x01') {
        uVar1 = *(ushort *)(plVar25 + 1);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cca4;
        lVar19 = FUN_140685840();
        iVar35 = 0;
        if (1 < *(int *)(lVar19 + 0x20ec)) {
          uVar33 = (uint)(ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) +
                                 *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc) +
                   (uint)*(ushort *)(_DAT_142e98bc8 + 0x7358) + (uint)uVar1;
          uVar14 = (uVar33 & 0xf) + 1;
          uVar20 = (ulonglong)uVar14;
          if (uVar14 != 0) {
            do {
              uVar14 = uVar33 * 0x693d4b5 + 0xd6faaf49;
              uVar33 = uVar14 * 0x10000 | uVar14 >> 0x10;
              uVar20 = uVar20 - 1;
            } while (uVar20 != 0);
          }
          uVar14 = uVar33 * 0x41c64e6d + 0x3039;
          iVar35 = (int)(uVar14 * 0x10000 & 0x7fffffff | uVar14 >> 0x10) % *(int *)(lVar19 + 0x20ec)
          ;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cd32;
        lVar19 = FUN_140685840();
        iVar35 = iVar35 + *(int *)(lVar19 + 0x20e8);
        *(int *)(&stack0x0000002c + lVar18) = iVar35;
        *(undefined2 *)(&stack0x00000038 + lVar18) = 0x3c;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cd52;
        FUN_141720240(&DAT_142c64650);
        *(longlong *)(&stack0x00000040 + lVar18) = *(longlong *)((longlong)alStackX_18 + lVar18);
        puStack_258 = *(uint **)((longlong)alStackX_18 + lVar18 + 8);
        _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        _DAT_142c6719a = (ulonglong)(ushort)puStack_258[2];
        apuStack_268[0] = *(uint **)(&stack0x00000038 + lVar18);
        apuStack_268[1] = *(uint **)(&stack0x00000040 + lVar18);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cdb4;
        uVar21 = FUN_14171cec0(&DAT_142c64650,0x668d5);
        uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cdcc;
        FUN_1405960a0(uVar13,uVar21,apuStack_268);
        if (iVar35 != 0) {
          *(int *)(&stack0x0000002c + lVar18) = iVar35;
        }
        goto LAB_14185ced5;
      }
      if ((&stack0x00000029)[lVar18] == '\x02') {
        uVar1 = *(ushort *)(plVar25 + 1);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185ce01;
        lVar19 = FUN_140685840();
        iVar35 = 0;
        if (1 < *(int *)(lVar19 + 0x20ec)) {
          uVar33 = (uint)(ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) +
                                 *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc) +
                   (uint)*(ushort *)(_DAT_142e98bc8 + 0x7358) + (uint)uVar1;
          uVar14 = (uVar33 & 0xf) + 1;
          uVar20 = (ulonglong)uVar14;
          if (uVar14 != 0) {
            do {
              uVar14 = uVar33 * 0x693d4b5 + 0xd6faaf49;
              uVar33 = uVar14 * 0x10000 | uVar14 >> 0x10;
              uVar20 = uVar20 - 1;
            } while (uVar20 != 0);
          }
          uVar14 = uVar33 * 0x41c64e6d + 0x3039;
          iVar35 = (int)(uVar14 * 0x10000 & 0x7fffffff | uVar14 >> 0x10) % *(int *)(lVar19 + 0x20ec)
          ;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185ce92;
        lVar19 = FUN_140685840();
        *(int *)(&stack0x0000002c + lVar18) = *(int *)(lVar19 + 0x20e8) + iVar35;
        (&stack0xffffffffffffffe8)[lVar18] = 0;
        *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185cebb;
        FUN_1405db4d0(&stack0x00000038 + lVar18,0x3c,0x668d6);
        goto LAB_14185ced5;
      }
      if (*(char *)((longlong)plVar25 + 0x81) != '\b') goto LAB_14185d106;
      apuStack_268[0] = (uint *)0x0;
      apuStack_268[1] = (uint *)0x0;
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cf91;
      puVar27 = (uint *)FUN_1400b4a00();
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cfa4;
      apuStack_268[0] = puVar27;
      FUN_1400b3cd0(auStack_44c8);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cfb8;
      FUN_141720240(&DAT_142c64650);
      uStack_4508 = CONCAT31(uStack_4508._1_3_,1);
      lStack_24c0 = *(longlong *)((longlong)alStackX_18 + lVar18);
      *(longlong *)(&stack0x00000040 + lVar18) = lStack_24c0;
      uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
      uVar13 = *(undefined2 *)(lStack_24c0 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cfed;
      lStack_24a0 = lStack_24c0;
      lVar19 = FUN_140685840();
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cff5;
      lVar26 = FUN_140685840();
      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar18) = 0;
      *(undefined4 *)(&stack0xfffffffffffffff0 + lVar18) = 0;
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 0;
      uVar30 = *(undefined4 *)(lVar19 + 0x20e4);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d020;
      iVar35 = FUN_1417f35d0(0,uVar30,1,uVar13);
      *(int *)(&stack0x0000002c + lVar18) = iVar35 + *(int *)(lVar26 + 0x20e0);
      uVar13 = 0xd6;
      if (*(short *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8) != 0x138d) {
        uVar13 = 0x102;
      }
      *(undefined2 *)(&stack0x00000038 + lVar18) = uVar13;
      uStack_2490 = *(undefined8 *)(&stack0x00000038 + lVar18);
      uStack_2488 = *(undefined8 *)(&stack0x00000040 + lVar18);
      uStack_4518 = (undefined4)uVar21;
      uStack_4514 = (undefined4)((ulonglong)uVar21 >> 0x20);
      uStack_2480 = uStack_4518;
      uStack_247c = uStack_4514;
      uStack_2478 = 0;
      uStack_2474 = 0;
      uStack_2470 = CONCAT44(0xffffffff,uStack_4508);
      puVar23 = *(undefined8 **)(puVar27 + 2);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d080;
      uVar21 = FUN_1400d41e0(0x138d,puVar27,puVar23,auStack_44c8);
      if (apuStack_268[1] != (uint *)0x7b4dc992aa063) {
        apuStack_268[1] = (uint *)((longlong)apuStack_268[1] + 1);
        *(undefined8 *)(puVar27 + 2) = uVar21;
        *puVar23 = uVar21;
        (&stack0xffffffffffffffe8)[lVar18] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d0c4;
        FUN_1400b3e80(apuStack_268,0,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d0d1;
        FUN_1400b3de0(auStack_2468);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d0de;
        FUN_1400b4980(apuStack_268);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d0e4;
        lVar19 = FUN_140014ed0();
        plVar25 = *(longlong **)(lVar19 + 0x28);
        pcVar5 = *(code **)(*plVar25 + 0x58);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d0f5;
        (*pcVar5)(plVar25,apuStack_268[0]);
        goto LAB_14185ced5;
      }
      goto LAB_14185e66a;
    }
    cVar11 = (&stack0x00000028)[lVar18];
LAB_14185d101:
    plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18);
LAB_14185d106:
    uVar33 = *(ushort *)(_DAT_142e98bc8 + 0x7358) + 3 +
             (uint)(ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) +
                           *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc) +
             (uint)*(ushort *)(plVar25 + 1);
    uVar14 = (uVar33 & 0xf) + 1;
    if (uVar14 != 0) {
      uVar20 = (ulonglong)uVar14;
      do {
        uVar14 = uVar33 * 0x693d4b5 + 0xd6faaf49;
        uVar33 = uVar14 * 0x10000 | uVar14 >> 0x10;
        uVar20 = uVar20 - 1;
      } while (uVar20 != 0);
    }
    uVar14 = uVar33 * 0x41c64e6d + 0x3039;
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d18c;
    lVar19 = FUN_140685840();
    bVar10 = *(byte *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 0x83);
    if (((cVar41 == '\0') &&
        ((int)((uVar14 * 0x10000 & 0x7fffffff | uVar14 >> 0x10) % 100) <= *(int *)(lVar19 + 0x2100))
        ) && (((((byte)(bVar10 >> 1 | bVar10) >> 1 | bVar10) & 2) != 0 &&
              ((cVar8 != '\0' &&
               (*(char *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 0x81) != '\b')))))) {
      (&stack0xffffffffffffffe8)[lVar18] = 1;
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d1f8;
      FUN_1405db4d0(&stack0x00000038 + lVar18,0x44,0x668a7,0);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d204;
      FUN_141720240(&DAT_142c64650);
      puVar27 = auStack_138;
      for (lVar19 = 100; lVar19 != 0; lVar19 = lVar19 + -1) {
        *(undefined1 *)puVar27 = 0;
        puVar27 = (uint *)((longlong)puVar27 + 1);
      }
      puVar27 = auStack_1a8;
      for (lVar19 = 100; lVar19 != 0; lVar19 = lVar19 + -1) {
        *(undefined1 *)puVar27 = 0;
        puVar27 = (uint *)((longlong)puVar27 + 1);
      }
      puVar27 = auStack_c8;
      for (lVar19 = 100; lVar19 != 0; lVar19 = lVar19 + -1) {
        *(undefined1 *)puVar27 = 0;
        puVar27 = (uint *)((longlong)puVar27 + 1);
      }
      apuStack_268[0] = auStack_138;
      apuStack_268[1] = auStack_1a8;
      puStack_258 = auStack_c8;
      puStack_228 = (undefined *)CONCAT26(puStack_228._6_2_,0x96609650964);
      uVar14 = 0;
      ppuVar42 = apuStack_268;
      ppuVar36 = &puStack_228;
      do {
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d29c;
        FUN_141720240(&DAT_142c64650);
        uVar1 = *(ushort *)ppuVar36;
        lVar19 = _DAT_142c0a268;
        if (uVar1 < 0xd8e) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d2b4;
          lVar19 = FUN_1417daf60(0x142c64398,uVar1);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d2c5;
        uVar21 = FUN_140014c70();
        *(longlong *)(&stack0xffffffffffffffe8 + lVar18) = lVar19;
        puVar27 = *ppuVar42;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d2e2;
        FUN_140014c50(uVar21,puVar27,0x2000,&UNK_14208aba8);
        uVar14 = uVar14 + 1;
        ppuVar36 = (undefined **)((longlong)ppuVar36 + 2);
        ppuVar42 = ppuVar42 + 1;
      } while (uVar14 < 3);
      puVar27 = auStack_218;
      for (lVar19 = 100; lVar19 != 0; lVar19 = lVar19 + -1) {
        *(undefined1 *)puVar27 = 0;
        puVar27 = (uint *)((longlong)puVar27 + 1);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d30d;
      FUN_141720240(&DAT_142c64650);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d31e;
      uVar21 = FUN_14171cec0(&DAT_142c64650,0x27101);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d326;
      uVar28 = FUN_140014c70();
      *(undefined8 *)(&stack0xffffffffffffffe8 + lVar18) = uVar21;
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d347;
      FUN_140014c50(uVar28,auStack_218,0x2000,&UNK_14208aba0);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d35f;
      iVar35 = FUN_1417d9900(apuStack_268,3,auStack_218);
      if (iVar35 == 0) {
        bVar10 = *(byte *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 0x83) & 2;
joined_r0x00014185d3c9:
        if (bVar10 != 0) {
          (&stack0xffffffffffffffe8)[lVar18] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d3ee;
          FUN_1405db4d0(&stack0x00000038 + lVar18,0x3c,0x668a8,1);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d3fb;
          FUN_141726df0(*(undefined8 *)((longlong)alStackX_18 + lVar18),1);
          goto LAB_14185ced5;
        }
      }
      else {
        if (iVar35 == 1) {
          bVar10 = *(byte *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 0x83) & 4;
          goto joined_r0x00014185d3c9;
        }
        if (iVar35 == 2) {
          bVar10 = *(byte *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 0x83) & 8;
          goto joined_r0x00014185d3c9;
        }
      }
      (&stack0xffffffffffffffe8)[lVar18] = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d391;
      FUN_1405db4d0(&stack0x00000038 + lVar18,0x98,0x668a9,5);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d3a0;
      FUN_141726df0(*(undefined8 *)((longlong)alStackX_18 + lVar18),6);
LAB_14185ced5:
      uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cedf;
      cVar8 = FUN_1417b0580(uVar21);
      if (cVar8 == '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185ceed;
        cVar8 = FUN_1417b0580(*(undefined8 *)((longlong)alStackX_18 + lVar18));
        if (cVar8 != '\0') goto LAB_14185cef5;
      }
      else {
LAB_14185cef5:
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cf01;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        iVar35 = *(int *)(&stack0x0000002c + lVar18);
        if (iVar35 == 1) {
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 1;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dc89;
          FUN_141565f40(_DAT_142e99738 + 0x140,0x3e,0,0);
          uVar21 = 0x27102;
        }
        else if (iVar35 == 2) {
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 1;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dc62;
          FUN_141565f40(_DAT_142e99738 + 0x140,0x3d,0,0);
          uVar21 = 0x27103;
        }
        else if (iVar35 == 3) {
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 1;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dc3b;
          FUN_141565f40(_DAT_142e99738 + 0x140,0x3d,0,0);
          uVar21 = 0x27104;
        }
        else if (iVar35 == 4) {
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 1;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dc14;
          FUN_141565f40(_DAT_142e99738 + 0x140,0x42,0,0);
          uVar21 = 0x27105;
        }
        else {
          if (iVar35 != 5) goto LAB_14185dca7;
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 1;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185cf65;
          FUN_141565f40(_DAT_142e99738 + 0x140,0x43,0,0);
          uVar21 = 0x27106;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dc9a;
        uVar21 = FUN_14171cec0(&DAT_142c64650,uVar21);
        *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185dca7;
        FUN_14000fd60(uVar21,0,0);
      }
LAB_14185dca7:
      uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dcb1;
      cVar8 = FUN_1417b0580(uVar21);
      if (cVar8 == '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dcbf;
        cVar8 = FUN_1417b0580(*(undefined8 *)((longlong)alStackX_18 + lVar18));
        if (cVar8 != '\0') goto LAB_14185dcc8;
        uVar9 = 0;
      }
      else {
LAB_14185dcc8:
        uVar9 = 1;
      }
      cVar8 = '\0';
      if (*(int *)(&stack0x0000002c + lVar18) != 5) {
        apuStack_268[0] = (uint *)0x0;
        puStack_258 = (uint *)0x0;
        apuStack_268[1] = (uint *)0x0;
        uStack_250 = _DAT_1427b2810;
        uStack_248 = _UNK_1427b2818;
        uStack_240 = 0x10000;
        uStack_23c = 0;
        uStack_23a = 0;
        uStack_238 = 0;
        uStack_234 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dd37;
        FUN_1400e25e0(apuStack_268,*(undefined8 *)((longlong)alStackX_18 + lVar18));
        uStack_250 = uStack_250 & 0xffffffff00000000;
        uStack_23c = CONCAT11(uVar9,(char)uStack_23c);
        uStack_240 = CONCAT13(1,(undefined3)uStack_240);
        iVar35 = *(int *)(&stack0x0000002c + lVar18);
        if (iVar35 == 1) {
          lVar19 = 3;
          uStack_248._0_4_ = 1;
LAB_14185ddce:
          uStack_248 = CONCAT44(3,(undefined4)uStack_248);
LAB_14185ddd8:
          uStack_250 = lVar19 << 0x20;
          uStack_240 = CONCAT31(uStack_240._1_3_,1);
        }
        else {
          if (iVar35 == 2) {
            lVar19 = 3;
            uStack_248 = 0x100000003;
            goto LAB_14185ddd8;
          }
          if (iVar35 == 3) {
            lVar19 = 2;
            uStack_248._0_4_ = 3;
            goto LAB_14185ddce;
          }
          if (iVar35 == 4) {
            uStack_250 = 0x100000000;
            uStack_248 = 0x200000003;
            uStack_240 = (uint)uStack_240._1_3_ << 8;
          }
        }
        *(undefined8 *)(&stack0x00000038 + lVar18) = 0;
        *(undefined8 *)(&stack0x00000040 + lVar18) = 0;
        *(undefined8 *)(&stack0x00000048 + lVar18) = 0;
        *(undefined8 *)(&stack0xffffffffffffffe8 + lVar18) = 0;
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185de0b;
        FUN_1417ace20(apuStack_268,uVar21,&stack0x00000038 + lVar18,0);
        cVar8 = (char)uStack_23c;
        lVar19 = *(longlong *)(&stack0x00000038 + lVar18);
        if (lVar19 != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185de21;
          lVar26 = FUN_140014ed0();
          plVar25 = *(longlong **)(lVar26 + 0x28);
          pcVar5 = *(code **)(*plVar25 + 0x58);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185de2e;
          (*pcVar5)(plVar25,lVar19);
          *(undefined8 *)(&stack0x00000038 + lVar18) = 0;
          *(undefined8 *)(&stack0x00000040 + lVar18) = 0;
        }
        *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185de48;
        FUN_14001d6f0(apuStack_268);
      }
      bVar43 = false;
      if (cVar41 == '\0') {
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185de59;
        cVar11 = FUN_1417b0580(uVar21);
        if ((cVar11 != '\0') && (*(int *)(&stack0x0000002c + lVar18) - 1U < 2)) {
          uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
          if (_DAT_142ea65b8 != 0) {
            *(undefined2 *)(_DAT_142ea65b8 + 0x110) = uVar13;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185de90;
          iVar35 = FUN_141b8b120(CONCAT71((uint7)(byte)((ushort)uVar13 >> 8),4),0x4f,0);
          bVar43 = iVar35 != 0;
          if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
            *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185deaf;
            FUN_141bcc0a0();
          }
        }
      }
      uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185deb9;
      cVar11 = FUN_1417b0580(uVar21);
      if ((cVar11 != '\0') && (cVar8 != '\0')) {
        apuStack_268[0] = (uint *)0x0;
        apuStack_268[1] = (uint *)0x0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dedf;
        puVar27 = (uint *)FUN_1400b4a00();
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185def2;
        apuStack_268[0] = puVar27;
        FUN_1400b3cd0(auStack_44c8);
        *(undefined2 *)(&stack0x00000038 + lVar18) = 0;
        uStack_4508 = uStack_4508 & 0xffffff00;
        lStack_24a0 = *(longlong *)((longlong)alStackX_18 + lVar18 + 8);
        *(longlong *)(&stack0x00000040 + lVar18) = lStack_24a0;
        uStack_2490 = *(undefined8 *)(&stack0x00000038 + lVar18);
        uStack_2488 = *(undefined8 *)(&stack0x00000040 + lVar18);
        uStack_4518 = (undefined4)*(undefined8 *)((longlong)alStackX_18 + lVar18);
        uStack_4514 = (undefined4)
                      ((ulonglong)*(undefined8 *)((longlong)alStackX_18 + lVar18) >> 0x20);
        uStack_2480 = uStack_4518;
        uStack_247c = uStack_4514;
        uStack_2478 = 0;
        uStack_2474 = 0;
        uStack_2470 = CONCAT44(0xffffffff,uStack_4508);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185df54;
        FUN_1413f91e0(auStack_44c8,0x18);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185df60;
        FUN_141720240(&DAT_142c64650);
        lVar19 = *(longlong *)((longlong)alStackX_18 + lVar18 + 8);
        _DAT_142c67198 = *(undefined2 *)(lVar19 + 8);
        _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185df9c;
        iVar35 = FUN_1417aca80(lVar19,0x18);
        uVar21 = 0x668db;
        if (iVar35 == 0) {
          uVar21 = 0x668dc;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dfb6;
        uVar21 = FUN_14171cec0(&DAT_142c64650,uVar21);
        puVar40 = auStack_44c8;
        for (lVar19 = 0x2000; lVar19 != 0; lVar19 = lVar19 + -1) {
          *puVar40 = 0;
          puVar40 = puVar40 + 1;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dfd5;
        uVar21 = FUN_1417204c0(auStack_44c8,uVar21,0xfff);
        lStack_24c0 = *(longlong *)((longlong)alStackX_18 + lVar18 + 8);
        puVar23 = *(undefined8 **)(puVar27 + 2);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dff4;
        uVar21 = FUN_1400d41e0(uVar21,puVar27,puVar23,auStack_44c8);
        if (apuStack_268[1] == (uint *)0x7b4dc992aa063) {
LAB_14185e69e:
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e6aa;
          FUN_141227b78(&UNK_142575aa0);
          pcVar5 = (code *)swi(3);
          (*pcVar5)();
          return;
        }
        apuStack_268[1] = (uint *)((longlong)apuStack_268[1] + 1);
        *(undefined8 *)(puVar27 + 2) = uVar21;
        *puVar23 = uVar21;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e025;
        FUN_1400b3d40(auStack_44c8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e031;
        FUN_141720240(&DAT_142c64650);
        lVar19 = *(longlong *)((longlong)alStackX_18 + lVar18 + 8);
        _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        _DAT_142c6719a = (ulonglong)*(ushort *)(lVar19 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e06d;
        iVar35 = FUN_1417aca80(lVar19,0x18);
        uVar21 = 0x668dd;
        if (iVar35 == 0) {
          uVar21 = 0x668de;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e087;
        uVar21 = FUN_14171cec0(&DAT_142c64650,uVar21);
        puVar40 = auStack_44c8;
        for (lVar19 = 0x2000; lVar19 != 0; lVar19 = lVar19 + -1) {
          *puVar40 = 0;
          puVar40 = puVar40 + 1;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e0a6;
        uVar21 = FUN_1417204c0(auStack_44c8,uVar21,0xfff);
        puVar27 = apuStack_268[0];
        lStack_24c0 = *(longlong *)((longlong)alStackX_18 + lVar18);
        puVar23 = *(undefined8 **)(apuStack_268[0] + 2);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e0d3;
        lStack_24a0 = lStack_24c0;
        uVar21 = FUN_1400d41e0(uVar21,apuStack_268[0],puVar23,auStack_44c8);
        if (apuStack_268[1] == (uint *)0x7b4dc992aa063) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e663;
          FUN_141227b78(&UNK_142575aa0);
          goto LAB_14185e664;
        }
        apuStack_268[1] = (uint *)((longlong)apuStack_268[1] + 1);
        *(undefined8 *)(puVar27 + 2) = uVar21;
        *puVar23 = uVar21;
        (&stack0xffffffffffffffe8)[lVar18] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e10e;
        FUN_1400b3e80(apuStack_268,0,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e122;
        FUN_14124e4c0(auStack_2392,0,0x80);
        uStack_2310 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e13d;
        FUN_14124e4c0(auStack_230c,0,0x208);
        uStack_2104 = 0xffffffff;
        uStack_2398 = 1;
        uStack_2394 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
        pcVar5 = *(code **)(_DAT_142c64650 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e174;
        uVar21 = (*pcVar5)(&DAT_142c64650,0x2711d);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e17c;
        uVar28 = FUN_140014c70();
        *(undefined8 *)(&stack0xffffffffffffffe8 + lVar18) = uVar21;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e19d;
        FUN_140014c50(uVar28,auStack_230c,0x208,&UNK_14208abd0);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e1b3;
        FUN_141389590(0x142edbb60,&uStack_2398,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e1c0;
        FUN_1400b3de0(auStack_2468);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e1cd;
        FUN_1400b4980(apuStack_268);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e1d3;
        lVar19 = FUN_140014ed0();
        plVar25 = *(longlong **)(lVar19 + 0x28);
        pcVar5 = *(code **)(*plVar25 + 0x58);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e1e4;
        (*pcVar5)(plVar25,apuStack_268[0]);
      }
      (&stack0x00000028)[lVar18] = 0;
      *(undefined1 **)(&stack0xfffffffffffffff0 + lVar18) = &stack0x00000028 + lVar18;
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) =
           *(undefined4 *)(&stack0x0000002c + lVar18);
      uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e212;
      cVar8 = FUN_1418593b0(uVar15 & 0xff,bVar43,uVar21,
                            *(undefined8 *)((longlong)alStackX_18 + lVar18));
      if (cVar8 != '\0') {
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185e22b;
        FUN_141856a00(*(undefined8 *)((longlong)alStackX_18 + lVar18),uVar21,
                      (&stack0x00000028)[lVar18]);
      }
      lVar19 = *(longlong *)(lVar34 + 0xe0);
      if (cVar41 != '\0') {
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e257;
        cVar8 = FUN_14177a860(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18),iVar16,0);
        if (cVar8 != '\0') {
          if (iVar16 == 2) {
            *(undefined2 *)(&stack0x00000038 + lVar18) = 0x3c;
            *(undefined8 *)(&stack0x00000040 + lVar18) =
                 *(undefined8 *)((longlong)alStackX_18 + lVar18);
            puVar27 = *(uint **)((longlong)alStackX_18 + lVar18 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e291;
            FUN_141720240(&DAT_142c64650);
            _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
            _DAT_142c6719a =
                 (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
            apuStack_268[0] = *(uint **)(&stack0x00000038 + lVar18);
            apuStack_268[1] = *(uint **)(&stack0x00000040 + lVar18);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e2ed;
            puStack_258 = puVar27;
            uVar21 = FUN_14171cec0(&DAT_142c64650,0x668ef);
            uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e305;
            FUN_1405960a0(uVar13,uVar21,apuStack_268);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e30a;
            uVar21 = FUN_1400b1bc0();
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e312;
            FUN_141528670(uVar21,0x22);
          }
          else if (iVar16 == 1) {
            *(undefined2 *)(&stack0x00000038 + lVar18) = 0x3d;
            *(undefined8 *)(&stack0x00000040 + lVar18) =
                 *(undefined8 *)((longlong)alStackX_18 + lVar18);
            puVar27 = *(uint **)((longlong)alStackX_18 + lVar18 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e349;
            FUN_141720240(&DAT_142c64650);
            _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
            _DAT_142c6719a =
                 (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
            apuStack_268[0] = *(uint **)(&stack0x00000038 + lVar18);
            apuStack_268[1] = *(uint **)(&stack0x00000040 + lVar18);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e3a5;
            puStack_258 = puVar27;
            uVar21 = FUN_14171cec0(&DAT_142c64650,0x668f0);
            uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
            *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185e3bd;
            FUN_1405960a0(uVar13,uVar21,apuStack_268);
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e3c8;
      cVar8 = FUN_1416e7940(lVar19);
      lVar26 = *(longlong *)((longlong)alStackX_18 + lVar18 + 8);
      bVar10 = bVar43 ^ 1;
      if ((cVar8 != '\0') && (*(short *)(lVar26 + 8) != *(short *)(lVar19 + 8))) {
        bVar10 = 0;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e3f0;
      cVar8 = FUN_1417b6aa0(lVar26,*(undefined8 *)((longlong)alStackX_18 + lVar18),
                            &stack0x00000038 + lVar18);
      bVar29 = 0;
      if (cVar8 == '\x02') {
        bVar29 = bVar10;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e403;
      cVar8 = FUN_1416e7940(lVar19);
      plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
      if ((cVar8 != '\0') && ((short)plVar25[1] == *(short *)(lVar19 + 8))) {
        plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e424;
      cVar8 = FUN_14178be50(plVar25);
      if (cVar8 == '\0') {
        bVar29 = 0;
      }
      if ((1 < *(int *)(&stack0x0000002c + lVar18) - 4U) && (bVar29 != 0)) {
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e44e;
        uVar14 = FUN_14178ec00(plVar25);
        uVar20 = (ulonglong)uVar14;
        if (2 < uVar14) goto LAB_14185e625;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e462;
        FUN_14178c0f0();
        lVar26 = _DAT_142e98bc8;
        bVar43 = false;
        uVar14 = 0;
        plVar37 = (longlong *)(lVar34 + 0x5b50);
        do {
          if ((uVar14 < 3) && (*(char *)((longlong)plVar37 + -6) != '\0')) {
            bVar6 = true;
            break;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e493;
          cVar8 = FUN_1416e7940();
          if (cVar8 != '\0') {
            if (uVar14 < 3) {
              lVar32 = *plVar37;
            }
            else {
              lVar32 = 0;
            }
            if (*(short *)(lVar32 + 0x34) == *(short *)(lVar26 + 0x72d0)) {
              bVar6 = true;
              goto LAB_14185e4c9;
            }
          }
          uVar14 = uVar14 + 1;
          plVar37 = plVar37 + 5;
          bVar6 = false;
        } while (uVar14 < 3);
        bVar43 = bVar6;
        bVar6 = false;
LAB_14185e4c9:
        if ((((*(char *)(lVar34 + 0x5b49 + uVar20 * 0x28) == '\0') &&
             (*(char *)(lVar34 + 0x5b48 + uVar20 * 0x28) == '\0')) && (!bVar43)) && (!bVar6)) {
          *(undefined1 *)(lVar34 + 0x5b49 + uVar20 * 0x28) = 1;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e50f;
          lVar26 = FUN_140685840();
          *(undefined1 *)(lVar34 + 0x5b4a + uVar20 * 0x28) = *(undefined1 *)(lVar26 + 0x2140);
          uVar30 = _DAT_1427aade4;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e538;
          FUN_141567600(_DAT_142e99738 + 0x50,_DAT_1427aade4);
          lVar34 = _DAT_142e99738;
          if (*(char *)(lVar19 + 0x30) == '\0') {
            *(undefined4 *)(&stack0x00000030 + lVar18) = 0;
            if (plVar25 != (longlong *)0x0) {
              pcVar5 = *(code **)(*plVar25 + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e55d;
              cVar8 = (*pcVar5)(plVar25);
              if (cVar8 != '\0') {
                (&stack0xfffffffffffffff8)[lVar18] = 0;
                *(undefined4 *)(&stack0xfffffffffffffff0 + lVar18) = 0xffffffff;
                *(undefined1 **)(&stack0xffffffffffffffe8 + lVar18) = &stack0x00000030 + lVar18;
                *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e58f;
                uVar17 = FUN_141563320(lVar34,0x107,plVar25,lVar19);
                if (*(int *)(&stack0x00000030 + lVar18) != 0) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e5a5;
                  uVar21 = FUN_14171cec0(&DAT_142c64650);
                  goto LAB_14185e5f7;
                }
              }
            }
          }
          else {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e5bd;
            FUN_141720240(&DAT_142c64650);
            _DAT_142c67198 = (undefined2)plVar25[1];
            _DAT_142c6719a = (ulonglong)*(ushort *)(lVar19 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e5f4;
            uVar21 = FUN_14171cec0(&DAT_142c64650,0x668cb);
            uVar17 = 0;
LAB_14185e5f7:
            lVar34 = plVar25[1];
            *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185e603;
            FUN_1405bd3e0((short)lVar34,uVar21,uVar17);
          }
          *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185e616;
          FUN_141568710(_DAT_142e99738 + 0x50,uVar30);
        }
      }
LAB_14185e616:
      lVar34 = *(longlong *)((longlong)alStackX_18 + lVar18);
      goto LAB_14185e61b;
    }
    uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d40a;
    cVar8 = FUN_1417acd70(uVar21);
    bVar43 = false;
    if (cVar41 == '\0') {
      apuStack_268[0] = *(uint **)((longlong)alStackX_18 + lVar18 + 8);
      apuStack_268[1] = *(uint **)((longlong)alStackX_18 + lVar18);
      puStack_258 = (uint *)CONCAT62(puStack_258._2_6_,0x101);
      uStack_250 = 0;
      uStack_248 = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d450;
      cVar12 = FUN_14178f7d0(apuStack_268);
      if (cVar12 == '\0') {
        plVar25 = *(longlong **)((longlong)alStackX_18 + lVar18);
        plVar37 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
        if (plVar37 != (longlong *)0x0) {
          pcVar5 = *(code **)(*plVar37 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d46c;
          cVar12 = (*pcVar5)(plVar37);
          if ((cVar12 != '\0') && (plVar25 != (longlong *)0x0)) {
            pcVar5 = *(code **)(*plVar25 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d47e;
            cVar12 = (*pcVar5)(plVar25);
            if (cVar12 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d48f;
              iVar35 = FUN_1417aad60(plVar37,0x3d);
              if ((iVar35 != 0) && ((char)plVar37[6] != (char)plVar25[6])) {
                bVar43 = *(char *)((longlong)plVar25 + 0x82) != '\x01';
                goto LAB_14185d4aa;
              }
            }
          }
        }
        bVar43 = false;
      }
    }
LAB_14185d4aa:
    uVar13 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
    *(undefined4 *)(&stack0xfffffffffffffff8 + lVar18) = 0;
    *(undefined4 *)(&stack0xfffffffffffffff0 + lVar18) = 0;
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar18) = 2;
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d4dd;
    iVar35 = FUN_1417f35d0(0,100,1,uVar13);
    if ((cVar41 != '\0') || (bVar43)) {
LAB_14185d514:
      if (((cVar11 == '\x06') || (cVar8 == '\x01')) || (bVar43)) {
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d5f1;
        lVar19 = FUN_140685840();
        if (*(int *)(lVar19 + 0x2108) < iVar35) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d605;
          lVar19 = FUN_140685840();
          if (*(int *)(lVar19 + 0x2108) < iVar35) {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d612;
            lVar19 = FUN_140685840();
            if (iVar35 <= *(int *)(lVar19 + 0x2104)) {
              iVar31 = 2;
              goto LAB_14185d63c;
            }
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d628;
          lVar19 = FUN_140685840();
          iVar31 = 3;
          if (*(int *)(lVar19 + 0x2104) < iVar35) {
            iVar31 = 1;
          }
        }
        else {
          iVar31 = 3;
        }
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d534;
        lVar19 = FUN_140685840();
        if (cVar8 == '\x03') {
          if (*(int *)(lVar19 + 0x2110) < iVar35) {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d551;
            lVar19 = FUN_140685840();
            if (*(int *)(lVar19 + 0x2110) < iVar35) {
              *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d55e;
              lVar19 = FUN_140685840();
              if (iVar35 <= *(int *)(lVar19 + 0x210c)) {
                iVar31 = 4;
                goto LAB_14185d63c;
              }
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d575;
            FUN_140685840();
            iVar31 = 3;
          }
          else {
            iVar31 = 5;
          }
        }
        else if (*(int *)(lVar19 + 0x211c) < iVar35) {
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d596;
          lVar19 = FUN_140685840();
          if (*(int *)(lVar19 + 0x211c) < iVar35) {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d5a3;
            lVar19 = FUN_140685840();
            if (iVar35 <= *(int *)(lVar19 + 0x2118)) {
              iVar31 = 4;
              goto LAB_14185d63c;
            }
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d5ba;
          lVar19 = FUN_140685840();
          if (*(int *)(lVar19 + 0x2118) < iVar35) {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d5c7;
            lVar19 = FUN_140685840();
            if (iVar35 <= *(int *)(lVar19 + 0x2114)) {
              iVar31 = 3;
              goto LAB_14185d63c;
            }
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d5db;
          lVar19 = FUN_140685840();
          iVar31 = (iVar35 <= *(int *)(lVar19 + 0x2114)) + 2;
        }
        else {
          iVar31 = 5;
        }
      }
LAB_14185d63c:
      if (cVar41 != '\0') {
        iVar31 = 2;
      }
    }
    else {
      uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d4f7;
      cVar12 = FUN_141859660(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18));
      if (cVar12 == '\0') goto LAB_14185d514;
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d500;
      lVar19 = FUN_140685840();
      iVar31 = (iVar35 <= *(int *)(lVar19 + 0x2154)) + 4;
    }
    *(int *)(&stack0x0000002c + lVar18) = iVar31;
    uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d650;
    cVar8 = FUN_1417b0580(uVar21);
    if (cVar8 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d65e;
      cVar8 = FUN_1417b0580(*(undefined8 *)((longlong)alStackX_18 + lVar18));
      if (cVar8 == '\0') goto LAB_14185ced5;
    }
    if (!bVar43) {
      if (cVar41 == '\0') {
        uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d830;
        cVar8 = FUN_141859660(uVar21,*(undefined8 *)((longlong)alStackX_18 + lVar18));
        if (cVar8 != '\0') {
          apuStack_268[0] = (uint *)0x0;
          apuStack_268[1] = (uint *)0x0;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d84d;
          puVar27 = (uint *)FUN_1400b4a00();
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d863;
          apuStack_268[0] = puVar27;
          FUN_1400b3cd0(&uStack_2398);
          uStack_4508 = (uint)uStack_4508._1_3_ << 8;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d87b;
          FUN_1400b3d40(&uStack_2398);
          *(undefined2 *)(&stack0x00000038 + lVar18) = 0x43;
          *(undefined8 *)(&stack0x00000040 + lVar18) =
               *(undefined8 *)((longlong)alStackX_18 + lVar18);
          uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
          uStack_360 = *(undefined8 *)(&stack0x00000038 + lVar18);
          uStack_358 = *(undefined8 *)(&stack0x00000040 + lVar18);
          uStack_4518 = (undefined4)uVar21;
          uStack_4514 = (undefined4)((ulonglong)uVar21 >> 0x20);
          uStack_350 = uStack_4518;
          uStack_34c = uStack_4514;
          uStack_348 = 0;
          uStack_344 = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d8d1;
          uStack_340 = CONCAT44(0xffffffff,uStack_4508);
          FUN_1413f91e0(&uStack_2398,0x46);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d8dd;
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
          _DAT_142c6719a =
               (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d91d;
          uVar21 = FUN_14171cec0(&DAT_142c64650,0x66934);
          puVar39 = &uStack_2398;
          for (lVar19 = 0x2000; lVar19 != 0; lVar19 = lVar19 + -1) {
            *(undefined1 *)puVar39 = 0;
            puVar39 = (undefined4 *)((longlong)puVar39 + 1);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d942;
          uVar21 = FUN_1417204c0(&uStack_2398,uVar21,0xfff);
          uStack_380 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
          uStack_378 = *(undefined8 *)((longlong)alStackX_18 + lVar18);
          puVar23 = *(undefined8 **)(puVar27 + 2);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d977;
          uStack_370 = uStack_378;
          uVar21 = FUN_1400d41e0(uVar21,puVar27,puVar23,&uStack_2398);
          if (apuStack_268[1] == (uint *)0x7b4dc992aa063) goto LAB_14185e684;
          apuStack_268[1] = (uint *)((longlong)apuStack_268[1] + 1);
          *(undefined8 *)(puVar27 + 2) = uVar21;
          *puVar23 = uVar21;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d9b5;
          FUN_1400b3d40(&uStack_2398);
          *(undefined2 *)(&stack0x00000038 + lVar18) = 0x45;
          *(undefined8 *)(&stack0x00000040 + lVar18) =
               *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
          uStack_360 = *(undefined8 *)(&stack0x00000038 + lVar18);
          uStack_358 = *(undefined8 *)(&stack0x00000040 + lVar18);
          uStack_4518 = (undefined4)*(undefined8 *)((longlong)alStackX_18 + lVar18);
          uStack_4514 = (undefined4)
                        ((ulonglong)*(undefined8 *)((longlong)alStackX_18 + lVar18) >> 0x20);
          uStack_350 = uStack_4518;
          uStack_34c = uStack_4514;
          uStack_348 = 0;
          uStack_344 = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d9fd;
          uStack_340 = CONCAT44(0xffffffff,uStack_4508);
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
          _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8)
          ;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185da3d;
          uVar21 = FUN_14171cec0(&DAT_142c64650,0x66935);
          puVar39 = &uStack_2398;
          for (lVar19 = 0x2000; lVar19 != 0; lVar19 = lVar19 + -1) {
            *(undefined1 *)puVar39 = 0;
            puVar39 = (undefined4 *)((longlong)puVar39 + 1);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185da62;
          FUN_1417204c0(&uStack_2398,uVar21,0xfff);
          puVar27 = apuStack_268[0];
          uStack_380 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
          uStack_378 = *(undefined8 *)((longlong)alStackX_18 + lVar18);
          puVar23 = *(undefined8 **)(apuStack_268[0] + 2);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185da9e;
          uStack_370 = uStack_380;
          uVar21 = FUN_1400d41e0(uStack_380,apuStack_268[0],puVar23,&uStack_2398);
          if (apuStack_268[1] == (uint *)0x7b4dc992aa063) {
            *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e69d;
            FUN_141227b78(&UNK_142575aa0);
            goto LAB_14185e69e;
          }
          apuStack_268[1] = (uint *)((longlong)apuStack_268[1] + 1);
          *(undefined8 *)(puVar27 + 2) = uVar21;
          *puVar23 = uVar21;
          (&stack0xffffffffffffffe8)[lVar18] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dadc;
          FUN_1400b3e80(apuStack_268,0,1);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dae9;
          FUN_1400b3de0(auStack_338);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185daf6;
          FUN_1400b4980(apuStack_268);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dafc;
          lVar19 = FUN_140014ed0();
          plVar25 = *(longlong **)(lVar19 + 0x28);
          pcVar5 = *(code **)(*plVar25 + 0x58);
          *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185db0d;
          (*pcVar5)(plVar25,apuStack_268[0]);
          goto LAB_14185ced5;
        }
      }
      iVar35 = *(int *)(&stack0x0000002c + lVar18);
      if (iVar35 == 1) {
        (&stack0xffffffffffffffe8)[lVar18] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dbdf;
        FUN_1405db4d0(&stack0x00000038 + lVar18,0x3d,0x668aa,0);
      }
      else if (iVar35 == 2) {
        (&stack0xffffffffffffffe8)[lVar18] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185dbbb;
        FUN_1405db4d0(&stack0x00000038 + lVar18,0x3c,0x668ab,0);
      }
      else if (iVar35 == 3) {
        (&stack0xffffffffffffffe8)[lVar18] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185db99;
        FUN_1405db4d0(&stack0x00000038 + lVar18,0x47,0x668ac,0);
      }
      else if (iVar35 == 4) {
        (&stack0xffffffffffffffe8)[lVar18] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185db77;
        FUN_1405db4d0(&stack0x00000038 + lVar18,0x47,0x668ad,0);
      }
      else if (iVar35 == 5) {
        (&stack0xffffffffffffffe8)[lVar18] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185db55;
        FUN_1405db4d0(&stack0x00000038 + lVar18,0x48,0x668ae,0);
      }
      goto LAB_14185ced5;
    }
    apuStack_268[0] = (uint *)0x0;
    apuStack_268[1] = (uint *)0x0;
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d683;
    puVar27 = (uint *)FUN_1400b4a00();
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d696;
    apuStack_268[0] = puVar27;
    FUN_1400b3cd0(auStack_44c8);
    uStack_4508 = (uint)uStack_4508._1_3_ << 8;
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d6ab;
    FUN_1400b3d40(auStack_44c8);
    *(undefined2 *)(&stack0x00000038 + lVar18) = 0x3e;
    lStack_24a0 = *(longlong *)((longlong)alStackX_18 + lVar18);
    *(longlong *)(&stack0x00000040 + lVar18) = lStack_24a0;
    uVar21 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
    uStack_2490 = *(undefined8 *)(&stack0x00000038 + lVar18);
    uStack_2488 = *(undefined8 *)(&stack0x00000040 + lVar18);
    uStack_4518 = (undefined4)uVar21;
    uStack_4514 = (undefined4)((ulonglong)uVar21 >> 0x20);
    uStack_2480 = uStack_4518;
    uStack_247c = uStack_4514;
    uStack_2478 = 0;
    uStack_2474 = 0;
    uStack_2470 = CONCAT44(0xffffffff,uStack_4508);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d703;
    FUN_1413f91e0(auStack_44c8,0x3d);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d70f;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)alStackX_18 + lVar18) + 8);
    _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)alStackX_18 + lVar18 + 8) + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d74f;
    uVar21 = FUN_14171cec0(&DAT_142c64650,0x66929);
    puVar40 = auStack_44c8;
    for (lVar19 = 0x2000; lVar19 != 0; lVar19 = lVar19 + -1) {
      *puVar40 = 0;
      puVar40 = puVar40 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d76e;
    uVar21 = FUN_1417204c0(auStack_44c8,uVar21,0xfff);
    uStack_24b0 = *(undefined8 *)((longlong)alStackX_18 + lVar18 + 8);
    uStack_24a8 = *(undefined8 *)((longlong)alStackX_18 + lVar18);
    puVar23 = *(undefined8 **)(puVar27 + 2);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d799;
    uVar21 = FUN_1400d41e0(uVar21,puVar27,puVar23,auStack_44c8);
    if (apuStack_268[1] != (uint *)0x7b4dc992aa063) {
      apuStack_268[1] = (uint *)((longlong)apuStack_268[1] + 1);
      *(undefined8 *)(puVar27 + 2) = uVar21;
      *puVar23 = uVar21;
      (&stack0xffffffffffffffe8)[lVar18] = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d7e1;
      FUN_1400b3e80(apuStack_268,0,1);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d7ee;
      FUN_1400b3de0(auStack_2468);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d7fb;
      FUN_1400b4980(apuStack_268);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d801;
      lVar19 = FUN_140014ed0();
      plVar25 = *(longlong **)(lVar19 + 0x28);
      pcVar5 = *(code **)(*plVar25 + 0x58);
      *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185d812;
      (*pcVar5)(plVar25,apuStack_268[0]);
      goto LAB_14185ced5;
    }
  }
  else {
    pcVar5 = *(code **)(*plVar37 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bd0f;
    cVar8 = (*pcVar5)(plVar37);
    if ((cVar8 == '\0') || (plVar25 == (longlong *)0x0)) {
LAB_14185bdc9:
      plVar38 = *(longlong **)((longlong)alStackX_18 + lVar18 + 8);
      goto LAB_14185bdce;
    }
    pcVar5 = *(code **)(*plVar25 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bd29;
    cVar8 = (*pcVar5)(plVar25);
    if (cVar8 == '\0') goto LAB_14185bdc9;
    pcVar5 = *(code **)(*plVar37 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bd3a;
    cVar8 = (*pcVar5)(plVar37);
    if (cVar8 == '\0') goto LAB_14185bdc9;
    pcVar5 = *(code **)(*plVar25 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bd4b;
    cVar8 = (*pcVar5)(plVar25);
    if (cVar8 == '\0') goto LAB_14185bdc9;
    (&stack0x00000029)[lVar18] = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bd67;
    uVar14 = FUN_1416c7c70(_DAT_142e98bc8,plVar37,plVar25);
    if (2999 < uVar14) goto LAB_14185bdc9;
    if ((ulonglong)uVar14 < 3000) {
      plVar38 = *(longlong **)(_DAT_142e98bc8 + 0x57ae38 + (ulonglong)uVar14 * 8);
      if (plVar38 != (longlong *)0x0) {
        pcVar5 = *(code **)(*plVar38 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185bd9a;
        cVar8 = (*pcVar5)(plVar38);
        if ((cVar8 != '\0') &&
           ((((longlong *)plVar38[2] == plVar37 && ((longlong *)plVar38[3] == plVar25)) ||
            (((longlong *)plVar38[2] == plVar25 && ((longlong *)plVar38[3] == plVar37)))))) {
          (&stack0x00000029)[lVar18] = (char)plVar38[1];
          pcVar5 = *(code **)(*plVar38 + 0x48);
          *(undefined1 **)((longlong)&uStack_40 + lVar18) = &LAB_14185bdc9;
          (*pcVar5)(plVar38);
        }
      }
      goto LAB_14185bdc9;
    }
LAB_14185e664:
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e669;
    FUN_140584f70();
LAB_14185e66a:
    *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e676;
    FUN_141227b78(&UNK_142575aa0);
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e683;
  FUN_141227b78(&UNK_142575aa0);
LAB_14185e684:
  *(undefined8 *)((longlong)&uStack_40 + lVar18) = 0x14185e690;
  FUN_141227b78(&UNK_142575aa0);
  pcVar5 = (code *)swi(3);
  (*pcVar5)();
  return;
}

