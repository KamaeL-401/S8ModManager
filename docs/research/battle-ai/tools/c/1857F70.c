
/* WARNING: Removing unreachable block (ram,0x000141859275) */
/* WARNING: Removing unreachable block (ram,0x00014185928f) */
/* WARNING: Removing unreachable block (ram,0x000141859282) */
/* WARNING: Removing unreachable block (ram,0x0001418592d0) */
/* WARNING: Removing unreachable block (ram,0x0001418592b6) */
/* WARNING: Removing unreachable block (ram,0x0001418592c3) */
/* WARNING: Removing unreachable block (ram,0x00014185929c) */
/* WARNING: Removing unreachable block (ram,0x000141859268) */
/* WARNING: Removing unreachable block (ram,0x00014185924e) */
/* WARNING: Removing unreachable block (ram,0x0001418592a9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141857f70(longlong *param_1,longlong *param_2,longlong *param_3)

{
  code *pcVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  char cVar6;
  undefined1 uVar7;
  undefined2 uVar8;
  uint uVar9;
  int iVar10;
  undefined4 uVar11;
  longlong lVar12;
  longlong lVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  ulonglong uVar17;
  longlong lVar18;
  undefined8 unaff_RBX;
  undefined8 *puVar19;
  longlong *plVar20;
  undefined1 *puVar21;
  undefined4 *puVar22;
  undefined8 extraout_XMM0_Qa;
  undefined8 extraout_XMM0_Qa_00;
  undefined4 unaff_XMM6_Da;
  undefined4 unaff_XMM6_Db;
  undefined4 uVar23;
  undefined4 unaff_XMM6_Dc;
  undefined4 unaff_XMM6_Dd;
  ulonglong auStackX_8 [2];
  undefined8 uStackX_18;
  undefined8 uStackX_20;
  longlong lStack_21b8;
  undefined1 uStack_21a8;
  char cStack_21a7;
  int iStack_21a0;
  undefined4 uStack_219c;
  longlong *plStack_2198;
  undefined8 uStack_2190;
  undefined4 uStack_2188;
  undefined2 uStack_2184;
  undefined1 auStack_2182 [130];
  undefined4 uStack_2100;
  undefined1 auStack_20fc [520];
  undefined4 uStack_1ef4;
  undefined1 auStack_188 [24];
  longlong *plStack_170;
  longlong *plStack_168;
  longlong *plStack_160;
  undefined8 uStack_158;
  ulonglong uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined1 auStack_128 [88];
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_78;
  undefined4 uStack_70;
  undefined2 uStack_6c;
  undefined8 uStack_68;
  ulonglong uStack_58;
  undefined8 uStack_40;
  
  if (param_3 == (longlong *)0x0) {
    return;
  }
  uStack_40 = 0x141857f96;
  lVar12 = FUN_141229490();
  lVar12 = -lVar12;
  uStack_2190 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002220 + lVar12) = unaff_RBX;
  *(undefined4 *)(&stack0x000021b8 + lVar12) = unaff_XMM6_Da;
  *(undefined4 *)(&stack0x000021bc + lVar12) = unaff_XMM6_Db;
  *(undefined4 *)(&stack0x000021c0 + lVar12) = unaff_XMM6_Dc;
  *(undefined4 *)(&stack0x000021c4 + lVar12) = unaff_XMM6_Dd;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar12);
  pcVar1 = *(code **)(*param_3 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141857fd4;
  cVar6 = (*pcVar1)(param_3);
  if ((cVar6 == '\0') || (param_1 == (longlong *)0x0)) goto LAB_14185920f;
  pcVar1 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141857fee;
  cVar6 = (*pcVar1)(param_1);
  if ((cVar6 == '\0') || (param_2 == (longlong *)0x0)) goto LAB_14185920f;
  pcVar1 = *(code **)(*param_2 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858008;
  cVar6 = (*pcVar1)(param_2);
  if (cVar6 == '\0') goto LAB_14185920f;
  plVar20 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  iStack_21a0 = 0;
  uStack_219c = 3;
  plStack_2198 = plVar20;
  if (*(char *)((longlong)param_3 + 0xe) != '\x19') {
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185804d;
    FUN_1418598b0(param_1,param_2,param_3,&iStack_21a0);
  }
  iVar10 = iStack_21a0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858059;
  cVar6 = FUN_1417b0580(param_1);
  uVar15 = extraout_XMM0_Qa;
  if (cVar6 == '\0') {
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858065;
    cVar6 = FUN_1417b0580(param_2);
    uVar15 = extraout_XMM0_Qa_00;
    if (cVar6 != '\0') goto LAB_14185806d;
  }
  else {
LAB_14185806d:
    *(undefined8 *)(&stack0x00000040 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858080;
    lVar13 = FUN_1400b4a00(uVar15,0,0);
    *(longlong *)(&stack0x00000040 + lVar12) = lVar13;
    uStack_150 = uStack_150 & 0xffffffffffff0000;
    uStack_148 = 0;
    uStack_140 = 0;
    uStack_138 = 0;
    uStack_130._0_4_ = (uint)uStack_130 & 0xffffff00;
    uStack_130 = CONCAT44(0xffffffff,(uint)uStack_130);
    uStack_d0 = 0;
    uStack_c8 = 0;
    uStack_c0 = 0;
    uStack_b8 = 0;
    uStack_78 = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418580dc;
    FUN_1400b3c30(auStack_128);
    puVar22 = &uStack_2188;
    for (lVar18 = 0x2000; lVar18 != 0; lVar18 = lVar18 + -1) {
      *(undefined1 *)puVar22 = 0;
      puVar22 = (undefined4 *)((longlong)puVar22 + 1);
    }
    puVar21 = auStack_188;
    for (lVar18 = 0x28; lVar18 != 0; lVar18 = lVar18 + -1) {
      *puVar21 = 0;
      puVar21 = puVar21 + 1;
    }
    plStack_160 = (longlong *)0x0;
    uStack_158 = 0;
    uStack_150 = uStack_150 & 0xffffffffffff0000;
    uStack_148 = 0;
    uStack_140 = 0;
    uStack_138 = 0;
    uStack_130._0_4_ = (uint)uStack_130 & 0xffffff00;
    uStack_130 = CONCAT44(0xffffffff,(uint)uStack_130);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185813b;
    FUN_1400b3c30(auStack_128);
    uStack_70 = 0xffffffff;
    uStack_6c = 0;
    uStack_68 = 0;
    (&stack0x00000028)[lVar12] = 0;
    *(undefined4 *)(&stack0x0000002c + lVar12) = 0xffffffff;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185816d;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c6719a = (ulonglong)*(ushort *)(param_2 + 1);
    cVar6 = *(char *)((longlong)param_3 + 0xe);
    *(longlong **)((longlong)auStackX_8 + lVar12 + 8) = param_1;
    *(longlong **)((longlong)&uStackX_18 + lVar12) = param_2;
    *(undefined8 *)((longlong)&uStackX_20 + lVar12) = 0;
    uVar15 = *(undefined8 *)(&stack0x00000028 + lVar12);
    uVar11 = (undefined4)uVar15;
    uVar23 = (undefined4)((ulonglong)uVar15 >> 0x20);
    uStack_140 = CONCAT44(*(undefined4 *)((longlong)&uStackX_18 + lVar12 + 4),
                          *(undefined4 *)((longlong)&uStackX_18 + lVar12));
    uStack_138 = CONCAT44(*(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4),
                          *(undefined4 *)((longlong)&uStackX_20 + lVar12));
    plStack_170 = param_1;
    plStack_168 = param_2;
    plStack_160 = param_1;
    uStack_130 = uVar15;
    if (cVar6 == '\x19') {
      *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x94;
      uStack_150 = *(undefined8 *)((longlong)auStackX_8 + lVar12);
      uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858206;
      uVar14 = FUN_14171cec0(&DAT_142c64650,0x668af);
      puVar22 = &uStack_2188;
      for (lVar18 = 0x2000; lVar18 != 0; lVar18 = lVar18 + -1) {
        *(undefined1 *)puVar22 = 0;
        puVar22 = (undefined4 *)((longlong)puVar22 + 1);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858225;
      uVar14 = FUN_1417204c0(&uStack_2188,uVar14,0xfff);
      puVar19 = *(undefined8 **)(lVar13 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858238;
      uVar14 = FUN_1400d41e0(uVar14,lVar13,puVar19,&uStack_2188);
      *(undefined8 *)(lVar13 + 8) = uVar14;
      *puVar19 = uVar14;
      *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0;
      *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8) = 0;
      *(undefined8 *)((longlong)&uStackX_18 + lVar12) = 0;
      uStack_150 = *(undefined8 *)((longlong)auStackX_8 + lVar12);
      uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
      uStack_140 = CONCAT44(*(undefined4 *)((longlong)&uStackX_18 + lVar12 + 4),
                            *(undefined4 *)((longlong)&uStackX_18 + lVar12));
      uStack_138 = CONCAT44(*(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4),
                            *(undefined4 *)((longlong)&uStackX_20 + lVar12));
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418582a5;
      uStack_130 = uVar15;
      uVar14 = FUN_14171cec0(&DAT_142c64650,0x668b0);
      puVar22 = &uStack_2188;
      for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
        *(undefined1 *)puVar22 = 0;
        puVar22 = (undefined4 *)((longlong)puVar22 + 1);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418582c4;
      uVar14 = FUN_1417204c0(&uStack_2188,uVar14,0xfff);
      lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
      puVar19 = *(undefined8 **)(lVar13 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418582dc;
      uVar14 = FUN_1400d41e0(uVar14,lVar13,puVar19,&uStack_2188);
      *(undefined8 *)(lVar13 + 8) = uVar14;
      *puVar19 = uVar14;
      if ((short)param_2[1] == 0x138d) {
        uVar8 = 0xd6;
LAB_14185831e:
        *(undefined2 *)((longlong)auStackX_8 + lVar12) = uVar8;
        *(longlong **)((longlong)auStackX_8 + lVar12 + 8) = param_2;
        *(longlong **)((longlong)&uStackX_18 + lVar12) = param_1;
        (&stack0x00000028)[lVar12] = 1;
        uStack_150 = *(ulonglong *)((longlong)auStackX_8 + lVar12);
        uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
        uStack_140 = *(undefined8 *)((longlong)&uStackX_18 + lVar12);
        uStack_138 = *(undefined8 *)((longlong)&uStackX_20 + lVar12);
        uVar15 = *(undefined8 *)(&stack0x00000028 + lVar12);
        uStack_70 = 0x3d;
        plStack_170 = param_1;
        plStack_168 = param_2;
        plStack_160 = param_2;
        uStack_130 = uVar15;
      }
      else {
        if (*(char *)((longlong)param_2 + 0x81) == '\b') {
          uVar8 = 0x103;
          goto LAB_14185831e;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858388;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_2[1];
        _DAT_142c6719a = (ulonglong)*(ushort *)(param_1 + 1);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418583b7;
        FUN_1400b3d40(&uStack_2188);
        *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x3e;
        *(longlong **)((longlong)auStackX_8 + lVar12 + 8) = param_2;
        *(longlong **)((longlong)&uStackX_18 + lVar12) = param_1;
        uStack_150 = *(ulonglong *)((longlong)auStackX_8 + lVar12);
        uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
        uStack_140 = CONCAT44(*(undefined4 *)((longlong)&uStackX_18 + lVar12 + 4),
                              *(undefined4 *)((longlong)&uStackX_18 + lVar12));
        uStack_138 = CONCAT44(*(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4),
                              *(undefined4 *)((longlong)&uStackX_20 + lVar12));
        uStack_70 = 0x3d;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185841b;
        plStack_170 = param_1;
        plStack_168 = param_2;
        plStack_160 = param_2;
        uStack_130 = uVar15;
        uVar15 = FUN_14171cec0(&DAT_142c64650,0x668b4);
        puVar22 = &uStack_2188;
        for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
          *(undefined1 *)puVar22 = 0;
          puVar22 = (undefined4 *)((longlong)puVar22 + 1);
        }
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14185843a;
        uVar15 = FUN_1417204c0(&uStack_2188,uVar15,0xfff);
      }
      lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
      puVar19 = *(undefined8 **)(lVar13 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858452;
      uVar15 = FUN_1400d41e0(uVar15,lVar13,puVar19,&uStack_2188);
    }
    else {
      *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x94;
      uStack_150 = *(undefined8 *)((longlong)auStackX_8 + lVar12);
      uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
      if (cVar6 == '\x1a') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185848e;
        uVar14 = func_0x000141712500(param_3);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418584a0;
        FUN_14171fea0(&DAT_142c64650,uVar14,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418584b1;
        uVar14 = FUN_14171cec0(&DAT_142c64650,0x668b1);
        puVar22 = &uStack_2188;
        for (lVar18 = 0x2000; lVar18 != 0; lVar18 = lVar18 + -1) {
          *(undefined1 *)puVar22 = 0;
          puVar22 = (undefined4 *)((longlong)puVar22 + 1);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418584d0;
        uVar14 = FUN_1417204c0(&uStack_2188,uVar14,0xfff);
        puVar19 = *(undefined8 **)(lVar13 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418584e3;
        uVar14 = FUN_1400d41e0(uVar14,lVar13,puVar19,&uStack_2188);
        lVar18 = 1;
        lStack_21b8 = 1;
        *(undefined8 *)(lVar13 + 8) = uVar14;
        *puVar19 = uVar14;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185851b;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_2[1];
        _DAT_142c6719a = (ulonglong)*(ushort *)(param_1 + 1);
        *(longlong **)((longlong)auStackX_8 + lVar12 + 8) = param_2;
        *(longlong **)((longlong)&uStackX_18 + lVar12) = param_1;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858554;
        FUN_1400b3d40(&uStack_2188);
        if ((short)param_2[1] == 0x138d) {
          *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0xd6;
          (&stack0x00000028)[lVar12] = 1;
          uVar11 = (undefined4)*(undefined8 *)(&stack0x00000028 + lVar12);
          uVar23 = (undefined4)((ulonglong)*(undefined8 *)(&stack0x00000028 + lVar12) >> 0x20);
          lStack_21b8 = lVar18;
          plStack_170 = param_1;
          plStack_168 = param_2;
          plStack_160 = param_2;
LAB_14185883c:
          uStack_70 = 0x3d;
        }
        else {
          if (*(char *)((longlong)param_2 + 0x81) == '\b') {
            *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x103;
            (&stack0x00000028)[lVar12] = 1;
            uVar11 = (undefined4)*(undefined8 *)(&stack0x00000028 + lVar12);
            uVar23 = (undefined4)((ulonglong)*(undefined8 *)(&stack0x00000028 + lVar12) >> 0x20);
            plStack_170 = param_1;
            plStack_168 = param_2;
            plStack_160 = param_2;
            goto LAB_14185883c;
          }
          if (iVar10 == 5) {
            uVar15 = 0x668b6;
          }
          else {
            if (iVar10 != 4) {
              if (iVar10 == 3) {
                uVar14 = 0x668b8;
                lStack_21b8 = lVar18;
                plStack_170 = param_1;
                plStack_168 = param_2;
                plStack_160 = param_2;
              }
              else {
                uVar4 = *(undefined4 *)((longlong)&uStackX_18 + lVar12 + 4);
                uVar5 = *(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4);
                *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x3e;
                uStack_140 = CONCAT44(uVar4,*(undefined4 *)((longlong)&uStackX_18 + lVar12));
                uStack_138 = CONCAT44(uVar5,*(undefined4 *)((longlong)&uStackX_20 + lVar12));
                uStack_150 = *(undefined8 *)((longlong)auStackX_8 + lVar12);
                uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185864c;
                plStack_170 = param_1;
                plStack_168 = param_2;
                plStack_160 = param_2;
                uStack_130 = uVar15;
                uVar15 = FUN_1417f4470();
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858654;
                uVar15 = FUN_140014490(uVar15);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185865f;
                uVar14 = func_0x000141712500(param_3);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858667;
                uVar16 = FUN_140014c70();
                *(undefined8 *)(&stack0xffffffffffffffe8 + lVar12) = uVar14;
                if (iVar10 == 2) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185868e;
                  FUN_140014c50(uVar16,uVar15,0x2000,&UNK_14208abc8);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185869a;
                  FUN_141720240(&DAT_142c64650);
                  _DAT_142c67198 = (undefined2)param_2[1];
                  _DAT_142c6719a = (ulonglong)*(ushort *)(param_1 + 1);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418586d2;
                  FUN_14171fea0(&DAT_142c64650,uVar15,0);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418586e3;
                  uVar15 = FUN_14171cec0(&DAT_142c64650,0x668cc);
                  puVar22 = &uStack_2188;
                  for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                    *(undefined1 *)puVar22 = 0;
                    puVar22 = (undefined4 *)((longlong)puVar22 + 1);
                  }
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858702;
                  uVar15 = FUN_1417204c0(&uStack_2188,uVar15,0xfff);
                  lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
                  puVar19 = *(undefined8 **)(lVar13 + 8);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185871a;
                  uVar15 = FUN_1400d41e0(uVar15,lVar13,puVar19,&uStack_2188);
                  uVar14 = 0x668ba;
                }
                else {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185874b;
                  FUN_140014c50(uVar16,uVar15,0x2000,&UNK_14208abc0);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858757;
                  FUN_141720240(&DAT_142c64650);
                  _DAT_142c67198 = (undefined2)param_2[1];
                  _DAT_142c6719a = (ulonglong)*(ushort *)(param_1 + 1);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185878f;
                  FUN_14171fea0(&DAT_142c64650,uVar15,0);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418587a0;
                  uVar15 = FUN_14171cec0(&DAT_142c64650,0x668cd);
                  puVar22 = &uStack_2188;
                  for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                    *(undefined1 *)puVar22 = 0;
                    puVar22 = (undefined4 *)((longlong)puVar22 + 1);
                  }
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418587bf;
                  uVar15 = FUN_1417204c0(&uStack_2188,uVar15,0xfff);
                  lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
                  puVar19 = *(undefined8 **)(lVar13 + 8);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418587d7;
                  uVar15 = FUN_1400d41e0(uVar15,lVar13,puVar19,&uStack_2188);
                  uVar14 = 0x668bc;
                }
                lStack_21b8 = 2;
                *(undefined8 *)(lVar13 + 8) = uVar15;
                *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8) = 0;
                *(undefined8 *)((longlong)&uStackX_18 + lVar12) = 0;
                *puVar19 = uVar15;
              }
              *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x8b;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185881d;
              uVar15 = FUN_14171cec0(&DAT_142c64650,uVar14);
              puVar22 = &uStack_2188;
              for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                *(undefined1 *)puVar22 = 0;
                puVar22 = (undefined4 *)((longlong)puVar22 + 1);
              }
              *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14185883c;
              FUN_1417204c0(&uStack_2188,uVar15,0xfff);
              goto LAB_14185883c;
            }
            uVar15 = 0x668b7;
          }
          *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x98;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418585df;
          plStack_170 = param_1;
          plStack_168 = param_2;
          plStack_160 = param_2;
          uVar15 = FUN_14171cec0(&DAT_142c64650,uVar15);
          puVar22 = &uStack_2188;
          for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
            *(undefined1 *)puVar22 = 0;
            puVar22 = (undefined4 *)((longlong)puVar22 + 1);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418585fe;
          FUN_1417204c0(&uStack_2188,uVar15,0xfff);
          uStack_70 = 0x42;
          lStack_21b8 = lVar18;
        }
        uStack_150 = *(ulonglong *)((longlong)auStackX_8 + lVar12);
        uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
        uStack_140 = CONCAT44(*(undefined4 *)((longlong)&uStackX_18 + lVar12 + 4),
                              *(undefined4 *)((longlong)&uStackX_18 + lVar12));
        uStack_138 = CONCAT44(*(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4),
                              *(undefined4 *)((longlong)&uStackX_20 + lVar12));
        uStack_130 = CONCAT44(uVar23,uVar11);
        lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
        puVar19 = *(undefined8 **)(lVar13 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185887e;
        uVar15 = FUN_1400d41e0();
        if (lStack_21b8 == 0x7b4dc992aa063) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141859267;
          FUN_141227b78(&UNK_142575aa0);
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418588a0;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_1[1];
        _DAT_142c6719a = (ulonglong)*(ushort *)(param_2 + 1);
        _DAT_142c671d4 = (undefined2)param_3[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418588e4;
        uVar14 = FUN_14171cec0(&DAT_142c64650,0x668b2);
        puVar22 = &uStack_2188;
        for (lVar18 = 0x2000; lVar18 != 0; lVar18 = lVar18 + -1) {
          *(undefined1 *)puVar22 = 0;
          puVar22 = (undefined4 *)((longlong)puVar22 + 1);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858903;
        uVar14 = FUN_1417204c0(&uStack_2188,uVar14,0xfff);
        puVar19 = *(undefined8 **)(lVar13 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858916;
        uVar14 = FUN_1400d41e0(uVar14,lVar13,puVar19,&uStack_2188);
        *(undefined8 *)(lVar13 + 8) = uVar14;
        *puVar19 = uVar14;
        *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0;
        *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8) = 0;
        *(undefined8 *)((longlong)&uStackX_18 + lVar12) = 0;
        uStack_150 = *(undefined8 *)((longlong)auStackX_8 + lVar12);
        uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
        uStack_140 = CONCAT44(*(undefined4 *)((longlong)&uStackX_18 + lVar12 + 4),
                              *(undefined4 *)((longlong)&uStackX_18 + lVar12));
        uStack_138 = CONCAT44(*(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4),
                              *(undefined4 *)((longlong)&uStackX_20 + lVar12));
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858993;
        plStack_170 = param_1;
        plStack_168 = param_2;
        plStack_160 = param_1;
        uStack_130 = uVar15;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_1[1];
        _DAT_142c6719a = (ulonglong)*(ushort *)(param_2 + 1);
        _DAT_142c671d4 = (undefined2)param_3[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418589d5;
        uVar14 = FUN_14171cec0(&DAT_142c64650,0x668b3);
        puVar22 = &uStack_2188;
        for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
          *(undefined1 *)puVar22 = 0;
          puVar22 = (undefined4 *)((longlong)puVar22 + 1);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418589f4;
        uVar14 = FUN_1417204c0(&uStack_2188,uVar14,0xfff);
        lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
        puVar19 = *(undefined8 **)(lVar13 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858a0c;
        uVar14 = FUN_1400d41e0(uVar14,lVar13,puVar19,&uStack_2188);
        lStack_21b8 = 2;
        *(undefined8 *)(lVar13 + 8) = uVar14;
        *puVar19 = uVar14;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858a3a;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_2[1];
        _DAT_142c6719a = (ulonglong)*(ushort *)(param_1 + 1);
        *(longlong **)((longlong)auStackX_8 + lVar12 + 8) = param_2;
        *(longlong **)((longlong)&uStackX_18 + lVar12) = param_1;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858a73;
        FUN_1400b3d40(&uStack_2188);
        if ((short)param_2[1] == 0x138d) {
          *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0xd6;
          (&stack0x00000028)[lVar12] = 1;
          uVar11 = (undefined4)*(undefined8 *)(&stack0x00000028 + lVar12);
          uVar23 = (undefined4)((ulonglong)*(undefined8 *)(&stack0x00000028 + lVar12) >> 0x20);
          plStack_170 = param_1;
          plStack_168 = param_2;
          plStack_160 = param_2;
LAB_141858cb9:
          uStack_70 = 0x3d;
        }
        else {
          if (*(char *)((longlong)param_2 + 0x81) == '\b') {
            *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x103;
            (&stack0x00000028)[lVar12] = 1;
            uVar11 = (undefined4)*(undefined8 *)(&stack0x00000028 + lVar12);
            uVar23 = (undefined4)((ulonglong)*(undefined8 *)(&stack0x00000028 + lVar12) >> 0x20);
            plStack_170 = param_1;
            plStack_168 = param_2;
            plStack_160 = param_2;
            goto LAB_141858cb9;
          }
          if (iVar10 == 5) {
            uVar15 = 0x668b6;
          }
          else {
            if (iVar10 != 4) {
              if (iVar10 == 3) {
                uVar14 = 0x668b8;
                plStack_170 = param_1;
                plStack_168 = param_2;
                plStack_160 = param_2;
              }
              else {
                uVar4 = *(undefined4 *)((longlong)&uStackX_18 + lVar12 + 4);
                uVar5 = *(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4);
                *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x3e;
                uStack_140 = CONCAT44(uVar4,*(undefined4 *)((longlong)&uStackX_18 + lVar12));
                uStack_138 = CONCAT44(uVar5,*(undefined4 *)((longlong)&uStackX_20 + lVar12));
                uStack_150 = *(undefined8 *)((longlong)auStackX_8 + lVar12);
                uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858b72;
                plStack_170 = param_1;
                plStack_168 = param_2;
                plStack_160 = param_2;
                uStack_130 = uVar15;
                FUN_141720240(&DAT_142c64650);
                _DAT_142c67198 = (undefined2)param_2[1];
                _DAT_142c6719a = (ulonglong)*(ushort *)(param_1 + 1);
                _DAT_142c671d4 = (undefined2)param_3[1];
                if (iVar10 == 2) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858bba;
                  uVar15 = FUN_14171cec0(&DAT_142c64650,0x668b9);
                  puVar22 = &uStack_2188;
                  for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                    *(undefined1 *)puVar22 = 0;
                    puVar22 = (undefined4 *)((longlong)puVar22 + 1);
                  }
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858bd9;
                  uVar15 = FUN_1417204c0(&uStack_2188,uVar15,0xfff);
                  lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
                  puVar19 = *(undefined8 **)(lVar13 + 8);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858bf1;
                  uVar15 = FUN_1400d41e0(uVar15,lVar13,puVar19,&uStack_2188);
                  uVar14 = 0x668ba;
                }
                else {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858c1d;
                  uVar15 = FUN_14171cec0(&DAT_142c64650,0x668bb);
                  puVar22 = &uStack_2188;
                  for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                    *(undefined1 *)puVar22 = 0;
                    puVar22 = (undefined4 *)((longlong)puVar22 + 1);
                  }
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858c3c;
                  uVar15 = FUN_1417204c0(&uStack_2188,uVar15,0xfff);
                  lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
                  puVar19 = *(undefined8 **)(lVar13 + 8);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858c54;
                  uVar15 = FUN_1400d41e0(uVar15,lVar13,puVar19,&uStack_2188);
                  uVar14 = 0x668bc;
                }
                lStack_21b8 = 3;
                *(undefined8 *)(lVar13 + 8) = uVar15;
                *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8) = 0;
                *(undefined8 *)((longlong)&uStackX_18 + lVar12) = 0;
                *puVar19 = uVar15;
              }
              *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x8b;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858c9a;
              uVar15 = FUN_14171cec0(&DAT_142c64650,uVar14);
              puVar22 = &uStack_2188;
              for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                *(undefined1 *)puVar22 = 0;
                puVar22 = (undefined4 *)((longlong)puVar22 + 1);
              }
              *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_141858cb9;
              FUN_1417204c0(&uStack_2188,uVar15,0xfff);
              goto LAB_141858cb9;
            }
            uVar15 = 0x668b7;
          }
          *(undefined2 *)((longlong)auStackX_8 + lVar12) = 0x98;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858afe;
          plStack_170 = param_1;
          plStack_168 = param_2;
          plStack_160 = param_2;
          uVar15 = FUN_14171cec0(&DAT_142c64650,uVar15);
          puVar22 = &uStack_2188;
          for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
            *(undefined1 *)puVar22 = 0;
            puVar22 = (undefined4 *)((longlong)puVar22 + 1);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858b1d;
          FUN_1417204c0(&uStack_2188,uVar15,0xfff);
          uStack_70 = 0x42;
        }
        uStack_150 = *(ulonglong *)((longlong)auStackX_8 + lVar12);
        uStack_148 = *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8);
        uStack_140 = CONCAT44(*(undefined4 *)((longlong)&uStackX_18 + lVar12 + 4),
                              *(undefined4 *)((longlong)&uStackX_18 + lVar12));
        uStack_138 = CONCAT44(*(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4),
                              *(undefined4 *)((longlong)&uStackX_20 + lVar12));
        uStack_130 = CONCAT44(uVar23,uVar11);
        lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
        puVar19 = *(undefined8 **)(lVar13 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858cfb;
        uVar15 = FUN_1400d41e0();
        if (lStack_21b8 == 0x7b4dc992aa063) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185924d;
          FUN_141227b78(&UNK_142575aa0);
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
      }
    }
    *(undefined8 *)(lVar13 + 8) = uVar15;
    (&stack0xffffffffffffffe8)[lVar12] = 0;
    *puVar19 = uVar15;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858d31;
    FUN_1400b3e80(&stack0x00000040 + lVar12,0,1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858d3e;
    FUN_1400b3de0(auStack_128);
    puVar19 = *(undefined8 **)(&stack0x00000040 + lVar12);
    puVar2 = (undefined8 *)*puVar19;
    *puVar19 = puVar19;
    puVar19[1] = puVar19;
    while (puVar2 != puVar19) {
      puVar3 = (undefined8 *)*puVar2;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858d6f;
      FUN_1400b3de0(puVar2 + 0x40e);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858d75;
      lVar13 = FUN_140014ed0();
      plVar20 = *(longlong **)(lVar13 + 0x28);
      pcVar1 = *(code **)(*plVar20 + 0x58);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858d82;
      (*pcVar1)(plVar20,puVar2);
      puVar2 = puVar3;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858d90;
    lVar13 = FUN_140014ed0();
    plVar20 = *(longlong **)(lVar13 + 0x28);
    pcVar1 = *(code **)(*plVar20 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858d9d;
    (*pcVar1)(plVar20,puVar19);
    plVar20 = plStack_2198;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858db5;
  FUN_14175bac0(param_1,0x52,0,0);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858dbd;
  cVar6 = FUN_1417b0580(param_1);
  if (cVar6 != '\0') {
    *(uint *)(param_2 + 100) = *(uint *)(param_2 + 100) | 0x400;
    lVar13 = _DAT_142e98bc8;
    *(undefined2 *)((longlong)param_2 + 0x31a) = *(undefined2 *)(_DAT_142e98bc8 + 0x72d0);
    *(undefined1 *)((longlong)param_2 + 0x31c) = *(undefined1 *)(lVar13 + 0x72d2);
    uVar9 = *(ushort *)(lVar13 + 0x5bc0) + 1;
    uVar8 = (undefined2)uVar9;
    if (0xffff < uVar9) {
      uVar8 = 0xffff;
    }
    *(undefined2 *)(lVar13 + 0x5bc0) = uVar8;
    if ((*(longlong **)(lVar13 + 0x5b40) == param_2) && (*(byte *)(lVar13 + 0x1ed578) < 10)) {
      *(byte *)(lVar13 + 0x1ed578) = *(byte *)(lVar13 + 0x1ed578) + 1;
    }
    if ((*(longlong **)(lVar13 + 0x5b68) == param_2) && (*(byte *)(lVar13 + 0x1ed579) < 10)) {
      *(byte *)(lVar13 + 0x1ed579) = *(byte *)(lVar13 + 0x1ed579) + 1;
    }
    if ((*(longlong **)(lVar13 + 0x5b90) == param_2) && (*(byte *)(lVar13 + 0x1ed57a) < 10)) {
      *(byte *)(lVar13 + 0x1ed57a) = *(byte *)(lVar13 + 0x1ed57a) + 1;
    }
  }
  if (*(char *)((longlong)param_3 + 0xe) == '\x19') {
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858e79;
    FUN_141727130(0xffffffff,0,1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858e95;
    FUN_141706f60(_DAT_142e98bc8 + 0x72c8,plVar20,param_2,100);
    uVar17 = (ulonglong)*(byte *)(_DAT_142e98bc8 + 0x5c90) + 1;
    if (0xff < uVar17) {
      uVar17 = 0xff;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858ec1;
    FUN_1416ed310(_DAT_142e98bc8 + 0xd8,uVar17 & 0xff);
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 1;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858ee7;
    FUN_141565f40(_DAT_142e99738 + 0x140,2,0,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858ef3;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_2[1];
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858f13;
    FUN_1417b9e00(&uStack_21a8,param_1,param_2,0xfffffc17);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858f1c;
    uVar15 = FUN_1417ba150(cStack_21a7);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858f2e;
    FUN_14171fea0(&DAT_142c64650,uVar15,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858f3f;
    uVar15 = FUN_14171cec0(&DAT_142c64650,0x3a98b);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858f4c;
    FUN_14000fd60(uVar15,0,0);
    lVar13 = _DAT_142e98bc8;
    if (cStack_21a7 == '\x06') {
      *(undefined1 *)(_DAT_142e98bc8 + 0x1ed58b) = 1;
    }
    if ((*(uint *)(lVar13 + 0x71e4) >> 0xd & 1) == 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858f76;
      lVar13 = FUN_140685840();
      (&stack0xffffffffffffffe8)[lVar12] = 0;
      uVar11 = *(undefined4 *)(lVar13 + 0x21f4);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858f8e;
      iVar10 = FUN_141798090(uVar11,0,0,0);
      if (0 < iVar10) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858fa9;
        FUN_14124e4c0(auStack_2182,0,0x80);
        uStack_2100 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858fbe;
        FUN_14124e4c0(auStack_20fc,0,0x208);
        uStack_2188 = 1;
        uStack_2184 = (undefined2)plVar20[1];
        uStack_1ef4 = 0x5c;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141858fe3;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)plVar20[1];
        _DAT_142c6719a = 0;
        _DAT_142c65d74 = 0;
        _DAT_142c65d7c = 0;
        pcVar1 = *(code **)(_DAT_142c64650 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185902b;
        _DAT_142c65d70 = iVar10;
        uVar15 = (*pcVar1)(&DAT_142c64650,0xef447);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141859033;
        uVar14 = FUN_140014c70();
        *(undefined8 *)(&stack0xffffffffffffffe8 + lVar12) = uVar15;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141859051;
        FUN_140014c50(uVar14,auStack_20fc,0x208,&UNK_14208abb8);
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_141859064;
        FUN_141389590(0x142edbb60,&uStack_2188,1);
      }
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185906f;
    FUN_1418579f0(param_1,param_2);
  }
  else {
    *(undefined8 *)((longlong)auStackX_8 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStackX_18 + lVar12) = 0;
    *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8) = 0;
    *(undefined8 *)((longlong)&uStackX_20 + lVar12) = _DAT_1427b2810;
    *(undefined8 *)(&stack0x00000028 + lVar12) = _UNK_1427b2818;
    *(undefined4 *)(&stack0x00000030 + lVar12) = 0x10000;
    *(undefined2 *)(&stack0x00000034 + lVar12) = 0;
    (&stack0x00000036)[lVar12] = 0;
    *(undefined4 *)(&stack0x00000038 + lVar12) = 0;
    (&stack0x0000003c)[lVar12] = 0;
    *(undefined8 *)(&stack0x00000040 + lVar12) = 0;
    if (3 < iVar10) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418590cc;
      FUN_14001d6f0((longlong)auStackX_8 + lVar12);
      goto LAB_14185920f;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418590d9;
    uVar7 = FUN_1417b0580(param_1);
    *(undefined8 *)((longlong)auStackX_8 + lVar12 + 8) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418590f5;
    plStack_2198 = param_2;
    FUN_140033f50((longlong)auStackX_8 + lVar12,0,&plStack_2198);
    *(undefined4 *)((longlong)&uStackX_20 + lVar12) = 0;
    *(undefined4 *)((longlong)&uStackX_20 + lVar12 + 4) = uStack_219c;
    *(undefined4 *)(&stack0x00000028 + lVar12) = 0;
    *(undefined4 *)(&stack0x0000002c + lVar12) = 1;
    (&stack0x00000030)[lVar12] = 1;
    (&stack0x00000035)[lVar12] = uVar7;
    (&stack0x00000032)[lVar12] = 1;
    *(undefined8 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141859137;
    FUN_1417ace20((longlong)auStackX_8 + lVar12,plVar20,&stack0x00000040 + lVar12,0);
    cVar6 = *(char *)((longlong)param_3 + 0xe);
    if (cVar6 != '\x19') {
      if (cVar6 == '\x1a') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185916b;
        iVar10 = FUN_1416fb430(param_3);
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_141859177;
        func_0x0001417103a0(param_1,-iVar10);
      }
      else if (cVar6 != '\0') {
        (&stack0xfffffffffffffff0)[lVar12] = 0;
        (&stack0xffffffffffffffe8)[lVar12] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141859161;
        FUN_1417b8fa0(param_2,param_3,0);
      }
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141859182;
    cVar6 = FUN_141855160(param_1,param_2);
    if (cVar6 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185918e;
      uVar7 = FUN_1417b0580(param_1);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185919f;
      uVar11 = FUN_1417651b0(param_3,param_2,1);
      (&stack0x00000000)[lVar12] = 0;
      (&stack0xfffffffffffffff8)[lVar12] = uVar7;
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418591c0;
      FUN_1417b28c0(param_2,6,uVar11);
    }
    lVar13 = *(longlong *)(&stack0x00000040 + lVar12);
    if (lVar13 != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418591d0;
      lVar18 = FUN_140014ed0();
      plVar20 = *(longlong **)(lVar18 + 0x28);
      pcVar1 = *(code **)(*plVar20 + 0x58);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418591dd;
      (*pcVar1)(plVar20,lVar13);
      *(undefined8 *)(&stack0x00000040 + lVar12) = 0;
      *(undefined8 *)(&stack0x00000048 + lVar12) = 0;
    }
    *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1418591f5;
    FUN_14001d6f0((longlong)auStackX_8 + lVar12);
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1418591fd;
  cVar6 = FUN_1417b0580(param_1);
  if (cVar6 != '\0') {
    *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14185920f;
    FUN_1417b6aa0(param_1,param_2,0);
  }
LAB_14185920f:
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14185921e;
  FUN_1412286e0(uStack_58 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar12));
  return;
}

