
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141787860(longlong *param_1,undefined8 param_2,undefined8 param_3)

{
  code *pcVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  char cVar4;
  undefined1 uVar5;
  char cVar6;
  undefined2 uVar7;
  int iVar8;
  longlong lVar9;
  undefined8 *puVar10;
  longlong lVar11;
  longlong lVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 unaff_RBX;
  longlong *plVar15;
  undefined1 *puVar16;
  undefined8 *puVar17;
  undefined4 uVar18;
  undefined4 unaff_XMM6_Da;
  undefined4 unaff_XMM6_Db;
  undefined4 unaff_XMM6_Dc;
  undefined4 unaff_XMM6_Dd;
  longlong lStackX_8;
  longlong lStackX_10;
  longlong lStackX_18;
  undefined4 auStackX_20 [2];
  longlong lStack_21e8;
  undefined8 uStack_21e0;
  undefined8 uStack_21d8;
  undefined8 uStack_21d0;
  undefined *puStack_21c8;
  longlong lStack_21c0;
  undefined **ppuStack_2190;
  undefined1 auStack_2188 [8192];
  undefined1 auStack_188 [24];
  longlong *plStack_170;
  longlong lStack_168;
  longlong *plStack_160;
  undefined8 uStack_158;
  undefined4 uStack_150;
  undefined4 uStack_14c;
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
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_40 = 0x141787886;
  lVar9 = FUN_141229490();
  lVar9 = -lVar9;
  uStack_21d0 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002250 + lVar9) = unaff_RBX;
  *(undefined4 *)(&stack0x000021e8 + lVar9) = unaff_XMM6_Da;
  *(undefined4 *)(&stack0x000021ec + lVar9) = unaff_XMM6_Db;
  *(undefined4 *)(&stack0x000021f0 + lVar9) = unaff_XMM6_Dc;
  *(undefined4 *)(&stack0x000021f4 + lVar9) = unaff_XMM6_Dd;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar9);
  *(undefined8 *)((longlong)&lStackX_8 + lVar9) = param_2;
  pcVar1 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417878c3;
  cVar4 = (*pcVar1)();
  if ((cVar4 == '\0') || (*(longlong **)((longlong)&lStackX_8 + lVar9) == (longlong *)0x0))
  goto LAB_141788314;
  pcVar1 = *(code **)(**(longlong **)((longlong)&lStackX_8 + lVar9) + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417878df;
  cVar4 = (*pcVar1)();
  if (cVar4 == '\0') goto LAB_141788314;
  pcVar1 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417878f0;
  cVar4 = (*pcVar1)(param_1);
  if ((cVar4 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) goto LAB_141788314;
  lStack_21e8 = 0;
  uStack_21e0 = 0;
  uStack_21d8 = 0;
  lVar12 = _DAT_142c0a268;
  if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
     ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
    lVar12 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    lVar12 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x4c + lVar12) +
             lVar12;
  }
  *(longlong *)((longlong)&lStackX_10 + lVar9) = lVar12;
  *(undefined4 *)((longlong)&lStackX_18 + lVar9) = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x14178796a;
  FUN_140033dd0(&lStack_21e8,0,(longlong)&lStackX_10 + lVar9);
  puStack_21c8 = &UNK_14268bd50;
  lStack_21c0 = (longlong)&lStackX_8 + lVar9;
  ppuStack_2190 = &puStack_21c8;
  plVar2 = *(longlong **)((longlong)&lStackX_8 + lVar9);
  if ((param_1 == plVar2) || (param_1 == (longlong *)0x0)) {
LAB_1417879de:
    cVar4 = -100;
  }
  else {
    pcVar1 = *(code **)(*param_1 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x14178799e;
    cVar4 = (*pcVar1)(param_1);
    if ((cVar4 == '\0') || (plVar2 == (longlong *)0x0)) goto LAB_1417879de;
    pcVar1 = *(code **)(*plVar2 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417879b0;
    cVar4 = (*pcVar1)(plVar2);
    if (cVar4 == '\0') goto LAB_1417879de;
    lVar12 = plVar2[1];
    lVar11 = param_1[1];
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417879d0;
    uVar5 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)lVar11,(short)lVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417879d8;
    cVar4 = FUN_1417b0ab0(uVar5);
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417879ee;
  FUN_1417b5eb0(param_1,*(undefined8 *)((longlong)&lStackX_8 + lVar9));
  *(undefined4 *)(&stack0xffffffffffffffe8 + lVar9) = 1;
  uVar13 = *(undefined8 *)(_DAT_142e98bc8 + 0x585630);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787a14;
  FUN_141758b30(*(undefined8 *)((longlong)&lStackX_8 + lVar9),uVar13,0,0);
  uStack_150 = (uint)uStack_150._2_2_ << 0x10;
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
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787a68;
  FUN_1400b3c30(auStack_128);
  puVar16 = auStack_2188;
  for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  puVar16 = auStack_188;
  for (lVar12 = 0x28; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  plStack_160 = (longlong *)0x0;
  uStack_158 = 0;
  uStack_150 = uStack_150 & 0xffff0000;
  uStack_148 = 0;
  uStack_140 = 0;
  uStack_138 = 0;
  uStack_130._0_4_ = (uint)uStack_130 & 0xffffff00;
  uStack_130 = CONCAT44(0xffffffff,(uint)uStack_130);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787ac7;
  uVar18 = FUN_1400b3c30(auStack_128);
  uStack_70 = 0xffffffff;
  uStack_6c = 0;
  uStack_68 = 0;
  *(undefined8 *)((longlong)&lStackX_10 + lVar9) = 0;
  *(undefined8 *)((longlong)&lStackX_18 + lVar9) = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787af4;
  puVar10 = (undefined8 *)FUN_1400b4a00(uVar18,0,0);
  *(undefined8 **)((longlong)&lStackX_10 + lVar9) = puVar10;
  puVar17 = (undefined8 *)*puVar10;
  *puVar10 = puVar10;
  puVar10[1] = puVar10;
  *(undefined8 *)((longlong)&lStackX_18 + lVar9) = 0;
  while (puVar17 != puVar10) {
    puVar3 = (undefined8 *)*puVar17;
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787b1f;
    FUN_1400b3de0(puVar17 + 0x40e);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787b25;
    lVar12 = FUN_140014ed0();
    plVar2 = *(longlong **)(lVar12 + 0x28);
    pcVar1 = *(code **)(*plVar2 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787b32;
    (*pcVar1)(plVar2,puVar17);
    puVar17 = puVar3;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787b44;
  FUN_1400b3d40(auStack_2188);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787b50;
  FUN_141720240(&DAT_142c64650);
  lStack_168 = *(longlong *)((longlong)&lStackX_8 + lVar9);
  _DAT_142c67198 = (undefined2)param_1[1];
  _DAT_142c6719a = (ulonglong)*(ushort *)(lStack_168 + 8);
  uVar13 = 0x53051;
  if (cVar4 != '\x02') {
    uVar13 = 0x53089;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787bab;
  plStack_170 = param_1;
  plStack_160 = param_1;
  uVar13 = FUN_14171cec0(&DAT_142c64650,uVar13);
  puVar16 = auStack_2188;
  for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787bca;
  uVar18 = FUN_1417204c0(auStack_2188,uVar13,0xfff);
  puVar17 = (undefined8 *)puVar10[1];
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787bdd;
  uVar13 = FUN_1400d41e0(uVar18,puVar10,puVar17,auStack_2188);
  if (*(longlong *)((longlong)&lStackX_18 + lVar9) == 0x7b4dc992aa063) {
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788379;
    FUN_141227b78(&UNK_142575aa0);
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  *(longlong *)((longlong)&lStackX_18 + lVar9) = *(longlong *)((longlong)&lStackX_18 + lVar9) + 1;
  puVar10[1] = uVar13;
  *puVar17 = uVar13;
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787c14;
  FUN_1400b3d40(auStack_2188);
  *(undefined8 *)(&stack0x00000038 + lVar9) = 0;
  (&stack0x00000040)[lVar9] = 0;
  *(undefined4 *)(&stack0x00000044 + lVar9) = 0xffffffff;
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787c32;
  FUN_141720240(&DAT_142c64650);
  lStack_168 = *(longlong *)((longlong)&lStackX_8 + lVar9);
  *(undefined2 *)((longlong)auStackX_20 + lVar9) = 0x95;
  if (cVar4 != '\x02') {
    *(undefined2 *)((longlong)auStackX_20 + lVar9) = 0x94;
  }
  *(longlong **)(&stack0x00000028 + lVar9) = param_1;
  *(longlong *)(&stack0x00000030 + lVar9) = lStack_168;
  uStack_150 = *(undefined4 *)((longlong)auStackX_20 + lVar9);
  uStack_14c = *(undefined4 *)((longlong)auStackX_20 + lVar9 + 4);
  uStack_148 = CONCAT44(*(undefined4 *)(&stack0x0000002c + lVar9),
                        *(undefined4 *)(&stack0x00000028 + lVar9));
  uStack_140 = CONCAT44(*(undefined4 *)(&stack0x00000034 + lVar9),
                        *(undefined4 *)(&stack0x00000030 + lVar9));
  uStack_138 = CONCAT44(*(undefined4 *)(&stack0x0000003c + lVar9),
                        *(undefined4 *)(&stack0x00000038 + lVar9));
  uVar13 = *(undefined8 *)(&stack0x00000040 + lVar9);
  _DAT_142c67198 = (undefined2)param_1[1];
  _DAT_142c6719a = (ulonglong)*(ushort *)(lStack_168 + 8);
  uVar14 = 0x53052;
  if (cVar4 != '\x02') {
    uVar14 = 0x5308a;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787ce9;
  plStack_170 = param_1;
  plStack_160 = param_1;
  uStack_130 = uVar13;
  uVar14 = FUN_14171cec0(&DAT_142c64650,uVar14);
  puVar16 = auStack_2188;
  for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787d08;
  uVar18 = FUN_1417204c0(auStack_2188,uVar14,0xfff);
  lVar12 = *(longlong *)((longlong)&lStackX_10 + lVar9);
  puVar17 = *(undefined8 **)(lVar12 + 8);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787d20;
  uVar14 = FUN_1400d41e0(uVar18,lVar12,puVar17,auStack_2188);
  if (*(longlong *)((longlong)&lStackX_18 + lVar9) == 0x7b4dc992aa063) {
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788386;
    FUN_141227b78(&UNK_142575aa0);
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  *(longlong *)((longlong)&lStackX_18 + lVar9) = *(longlong *)((longlong)&lStackX_18 + lVar9) + 1;
  *(undefined8 *)(lVar12 + 8) = uVar14;
  *puVar17 = uVar14;
  plStack_160 = *(longlong **)((longlong)&lStackX_8 + lVar9);
  uVar7 = 0x95;
  if (cVar4 != '\x02') {
    uVar7 = 0x94;
  }
  *(undefined2 *)((longlong)auStackX_20 + lVar9) = uVar7;
  *(longlong **)(&stack0x00000028 + lVar9) = plStack_160;
  *(longlong **)(&stack0x00000030 + lVar9) = param_1;
  uStack_150 = *(undefined4 *)((longlong)auStackX_20 + lVar9);
  uStack_14c = *(undefined4 *)((longlong)auStackX_20 + lVar9 + 4);
  uStack_148 = CONCAT44(*(undefined4 *)(&stack0x0000002c + lVar9),
                        *(undefined4 *)(&stack0x00000028 + lVar9));
  uStack_140 = CONCAT44(*(undefined4 *)(&stack0x00000034 + lVar9),
                        *(undefined4 *)(&stack0x00000030 + lVar9));
  uStack_138 = CONCAT44(*(undefined4 *)(&stack0x0000003c + lVar9),
                        *(undefined4 *)(&stack0x00000038 + lVar9));
  _DAT_142c67198 = (undefined2)plStack_160[1];
  _DAT_142c6719a = (ulonglong)*(ushort *)(param_1 + 1);
  uVar14 = 0x53053;
  if (cVar4 != '\x02') {
    uVar14 = 0x5308b;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787de2;
  uStack_130 = uVar13;
  uVar13 = FUN_14171cec0(&DAT_142c64650,uVar14);
  puVar16 = auStack_2188;
  for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787e01;
  uVar18 = FUN_1417204c0(auStack_2188,uVar13,0xfff);
  lVar12 = *(longlong *)((longlong)&lStackX_10 + lVar9);
  puVar17 = *(undefined8 **)(lVar12 + 8);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787e19;
  uVar13 = FUN_1400d41e0(uVar18,lVar12,puVar17,auStack_2188);
  if (*(longlong *)((longlong)&lStackX_18 + lVar9) == 0x7b4dc992aa063) {
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788393;
    FUN_141227b78(&UNK_142575aa0);
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  *(longlong *)((longlong)&lStackX_18 + lVar9) = *(longlong *)((longlong)&lStackX_18 + lVar9) + 1;
  *(undefined8 *)(lVar12 + 8) = uVar13;
  *puVar17 = uVar13;
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787e45;
  cVar6 = FUN_14009f150(param_1);
  if (cVar6 == '\0') {
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787fb8;
    cVar6 = FUN_14009f020(param_1);
    if (cVar6 == '\0') {
      (&stack0xffffffffffffffe8)[lVar9] = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787fd4;
      FUN_1400b3e80((longlong)&lStackX_10 + lVar9,0,1);
      plVar2 = (longlong *)param_1[3];
      plVar15 = param_1;
      if (plVar2 != (longlong *)0x0) {
        pcVar1 = *(code **)(*plVar2 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787fe6;
        cVar6 = (*pcVar1)(plVar2);
        if (cVar6 != '\0') {
          plVar15 = (longlong *)plVar2[0x18];
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788002;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)&lStackX_8 + lVar9) + 8);
      _DAT_142c6719a = (ulonglong)*(ushort *)(plVar15 + 1);
      pcVar1 = *(code **)(_DAT_142c64650 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788042;
      uVar13 = (*pcVar1)(&DAT_142c64650,0x138bf);
      *(undefined8 *)(&stack0xfffffffffffffff8 + lVar9) = 0;
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar9) = 0x4ac;
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788065;
      iVar8 = FUN_1400e6d70(uVar13,&lStack_21e8,&puStack_21c8,0x4d0);
      if (iVar8 != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788079;
        FUN_14185b4e0(param_1,*(undefined8 *)((longlong)&lStackX_8 + lVar9),1);
        goto LAB_141788236;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788088;
      FUN_1400b4980((longlong)&lStackX_10 + lVar9);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788091;
      FUN_1400b3d40(auStack_2188);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x14178809d;
      FUN_141720240(&DAT_142c64650);
      lStack_168 = *(longlong *)((longlong)&lStackX_8 + lVar9);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417880c3;
      plStack_170 = param_1;
      plStack_160 = param_1;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)param_1[1];
      _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)&lStackX_8 + lVar9) + 8);
      uVar13 = 0x53054;
      if (cVar4 != '\x02') {
        uVar13 = 0x5308c;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788109;
      uVar13 = FUN_14171cec0(&DAT_142c64650,uVar13);
      puVar16 = auStack_2188;
      for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
        *puVar16 = 0;
        puVar16 = puVar16 + 1;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788128;
      uVar18 = FUN_1417204c0(auStack_2188,uVar13,0xfff);
      lVar12 = *(longlong *)((longlong)&lStackX_10 + lVar9);
      puVar17 = *(undefined8 **)(lVar12 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788140;
      uVar13 = FUN_1400d41e0(uVar18,lVar12,puVar17,auStack_2188);
      lVar11 = *(longlong *)((longlong)&lStackX_18 + lVar9);
      if (lVar11 == 0x7b4dc992aa063) {
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x14178836c;
        FUN_141227b78(&UNK_142575aa0);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
    }
    else {
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788160;
      FUN_1400b3d40(auStack_2188);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x14178816c;
      FUN_141720240(&DAT_142c64650);
      lStack_168 = *(longlong *)((longlong)&lStackX_8 + lVar9);
      _DAT_142c67198 = (undefined2)param_1[1];
      _DAT_142c6719a = (ulonglong)*(ushort *)(lStack_168 + 8);
      uVar13 = 0x53054;
      if (cVar4 != '\x02') {
        uVar13 = 0x5308c;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417881c7;
      plStack_170 = param_1;
      plStack_160 = param_1;
      uVar13 = FUN_14171cec0(&DAT_142c64650,uVar13);
      puVar16 = auStack_2188;
      for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
        *puVar16 = 0;
        puVar16 = puVar16 + 1;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417881e6;
      uVar18 = FUN_1417204c0(auStack_2188,uVar13,0xfff);
      lVar12 = *(longlong *)((longlong)&lStackX_10 + lVar9);
      puVar17 = *(undefined8 **)(lVar12 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417881fe;
      uVar13 = FUN_1400d41e0(uVar18,lVar12,puVar17,auStack_2188);
      lVar11 = *(longlong *)((longlong)&lStackX_18 + lVar9);
      if (lVar11 == 0x7b4dc992aa063) {
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788352;
        FUN_141227b78(&UNK_142575aa0);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
    }
LAB_141788210:
    *(undefined8 *)(lVar12 + 8) = uVar13;
    *(longlong *)((longlong)&lStackX_18 + lVar9) = lVar11 + 1;
    (&stack0xffffffffffffffe8)[lVar9] = 0;
    *puVar17 = uVar13;
    *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141788236;
    FUN_1400b3e80((longlong)&lStackX_10 + lVar9,0,1);
  }
  else {
    (&stack0xffffffffffffffe8)[lVar9] = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787e62;
    FUN_1400b3e80((longlong)&lStackX_10 + lVar9,0,1);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787e6e;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)&lStackX_8 + lVar9) + 8);
    _DAT_142c6719a = 0;
    pcVar1 = *(code **)(_DAT_142c64650 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787e9b;
    uVar13 = (*pcVar1)(&DAT_142c64650,0x138be);
    *(undefined8 *)(&stack0xfffffffffffffff8 + lVar9) = 0;
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar9) = 0x4ac;
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787ebe;
    iVar8 = FUN_1400e6d70(uVar13,&lStack_21e8,&puStack_21c8,0x4d0);
    if (iVar8 == 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787ee1;
      FUN_1400b4980((longlong)&lStackX_10 + lVar9);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787eea;
      FUN_1400b3d40(auStack_2188);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787ef6;
      FUN_141720240(&DAT_142c64650);
      lStack_168 = *(longlong *)((longlong)&lStackX_8 + lVar9);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787f1c;
      plStack_170 = param_1;
      plStack_160 = param_1;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)param_1[1];
      _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)&lStackX_8 + lVar9) + 8);
      uVar13 = 0x53054;
      if (cVar4 != '\x02') {
        uVar13 = 0x5308c;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787f62;
      uVar13 = FUN_14171cec0(&DAT_142c64650,uVar13);
      puVar16 = auStack_2188;
      for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
        *puVar16 = 0;
        puVar16 = puVar16 + 1;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787f81;
      uVar18 = FUN_1417204c0(auStack_2188,uVar13,0xfff);
      lVar12 = *(longlong *)((longlong)&lStackX_10 + lVar9);
      puVar17 = *(undefined8 **)(lVar12 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787f99;
      uVar13 = FUN_1400d41e0(uVar18,lVar12,puVar17,auStack_2188);
      lVar11 = *(longlong *)((longlong)&lStackX_18 + lVar9);
      if (lVar11 == 0x7b4dc992aa063) {
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x14178835f;
        FUN_141227b78(&UNK_142575aa0);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
      goto LAB_141788210;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141787ed2;
    FUN_14185b4e0(param_1,*(undefined8 *)((longlong)&lStackX_8 + lVar9),1);
  }
LAB_141788236:
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x14178823e;
  cVar4 = FUN_14009f020(param_1);
  if ((cVar4 == '\0') &&
     (param_1[3] == *(longlong *)(*(longlong *)((longlong)&lStackX_8 + lVar9) + 0x18))) {
    uVar5 = 1;
  }
  else {
    uVar5 = 0;
  }
  (&stack0xfffffffffffffff0)[lVar9] = uVar5;
  *(undefined4 *)(&stack0xffffffffffffffe8 + lVar9) = 0xffffffff;
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788272;
  FUN_141760c40(5,0,0,param_3);
  puVar17 = *(undefined8 **)((longlong)&lStackX_10 + lVar9);
  puVar10 = (undefined8 *)*puVar17;
  *puVar17 = puVar17;
  puVar17[1] = puVar17;
  while (puVar10 != puVar17) {
    puVar3 = (undefined8 *)*puVar10;
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x14178829f;
    FUN_1400b3de0(puVar10 + 0x40e);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417882a5;
    lVar12 = FUN_140014ed0();
    plVar2 = *(longlong **)(lVar12 + 0x28);
    pcVar1 = *(code **)(*plVar2 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417882b2;
    (*pcVar1)(plVar2,puVar10);
    puVar10 = puVar3;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417882c0;
  lVar12 = FUN_140014ed0();
  plVar2 = *(longlong **)(lVar12 + 0x28);
  pcVar1 = *(code **)(*plVar2 + 0x58);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417882cd;
  (*pcVar1)(plVar2,puVar17);
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417882da;
  FUN_1400b3de0(auStack_128);
  if (ppuStack_2190 != (undefined **)0x0) {
    pcVar1 = *(code **)(*ppuStack_2190 + 0x20);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x1417882f4;
    (*pcVar1)(ppuStack_2190,
              CONCAT71((int7)((ulonglong)&puStack_21c8 >> 8),ppuStack_2190 != &puStack_21c8));
    ppuStack_2190 = (undefined **)0x0;
  }
  lVar12 = lStack_21e8;
  if (lStack_21e8 != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788306;
    lVar11 = FUN_140014ed0();
    plVar2 = *(longlong **)(lVar11 + 0x28);
    pcVar1 = *(code **)(*plVar2 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788313;
    (*pcVar1)(plVar2,lVar12);
  }
LAB_141788314:
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141788323;
  FUN_1412286e0(uStack_58 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar9));
  return;
}

