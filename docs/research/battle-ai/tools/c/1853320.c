
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141853320(undefined8 param_1,undefined8 param_2)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  code *pcVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  uint *puVar9;
  char cVar10;
  char cVar11;
  undefined1 uVar12;
  int iVar13;
  longlong lVar14;
  longlong lVar15;
  undefined8 uVar16;
  longlong *plVar17;
  ulonglong uVar18;
  undefined2 uVar19;
  longlong lVar20;
  uint uVar21;
  undefined8 unaff_RBX;
  undefined8 *puVar22;
  undefined8 uVar23;
  longlong *plVar24;
  longlong *plVar25;
  uint uVar26;
  undefined1 *puVar27;
  undefined8 extraout_XMM0_Qa;
  undefined8 auStackX_8 [2];
  longlong lStackX_18;
  longlong lStackX_20;
  uint uStack_2220;
  undefined8 uStack_2218;
  undefined1 *puStack_2210;
  undefined1 *puStack_2208;
  undefined1 *puStack_2200;
  longlong lStack_21f8;
  longlong lStack_21f0;
  undefined4 uStack_21e8;
  undefined2 uStack_21e4;
  undefined1 uStack_21e2;
  undefined4 uStack_21e0;
  undefined1 uStack_21dc;
  uint *puStack_21d8;
  uint *puStack_21d0;
  undefined8 uStack_21c8;
  undefined8 uStack_21c0;
  undefined1 auStack_21b8 [56];
  undefined8 uStack_2180;
  undefined1 auStack_2178 [8192];
  undefined1 auStack_178 [40];
  undefined8 uStack_150;
  undefined8 uStack_148;
  ulonglong uStack_140;
  undefined8 uStack_138;
  longlong lStack_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined1 auStack_118 [88];
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_68;
  undefined4 uStack_60;
  undefined2 uStack_5c;
  undefined8 uStack_58;
  ulonglong uStack_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x14185333e;
  lVar14 = FUN_141229490();
  lVar14 = -lVar14;
  uStack_21c0 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002298 + lVar14) = unaff_RBX;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar14);
  *(undefined8 *)((longlong)&lStackX_18 + lVar14) = param_1;
  *(undefined8 *)((longlong)&lStackX_20 + lVar14) = param_2;
  plVar17 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  *(longlong **)(&stack0x00000028 + lVar14) = plVar17;
  if (plVar17 == (longlong *)0x0) goto LAB_14185414e;
  pcVar6 = *(code **)(*plVar17 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185338e;
  cVar10 = (*pcVar6)();
  if ((cVar10 == '\0') || (*(longlong **)((longlong)&lStackX_18 + lVar14) == (longlong *)0x0))
  goto LAB_14185414e;
  pcVar6 = *(code **)(**(longlong **)((longlong)&lStackX_18 + lVar14) + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418533aa;
  cVar10 = (*pcVar6)();
  if ((cVar10 == '\0') || (*(longlong **)((longlong)&lStackX_20 + lVar14) == (longlong *)0x0))
  goto LAB_14185414e;
  pcVar6 = *(code **)(**(longlong **)((longlong)&lStackX_20 + lVar14) + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418533c6;
  cVar10 = (*pcVar6)();
  if (cVar10 == '\0') goto LAB_14185414e;
  *(undefined8 *)(&stack0x00000030 + lVar14) = 0;
  *(undefined8 *)(&stack0x00000038 + lVar14) = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418533e5;
  lVar15 = FUN_1400b4a00(extraout_XMM0_Qa,0,0);
  *(longlong *)(&stack0x00000030 + lVar14) = lVar15;
  uStack_140 = uStack_140 & 0xffffffffffff0000;
  uStack_138 = 0;
  lStack_130 = 0;
  uStack_128 = 0;
  uStack_120._0_4_ = (uint)uStack_120 & 0xffffff00;
  uStack_120 = CONCAT44(0xffffffff,(uint)uStack_120);
  uStack_c0 = 0;
  uStack_b8 = 0;
  uStack_b0 = 0;
  uStack_a8 = 0;
  uStack_68 = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853441;
  FUN_1400b3c30(auStack_118);
  puVar27 = auStack_2178;
  for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  puVar27 = auStack_178;
  for (lVar20 = 0x28; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  uStack_150 = 0;
  uStack_148 = 0;
  uStack_140 = uStack_140 & 0xffffffffffff0000;
  uStack_138 = 0;
  lStack_130 = 0;
  uStack_128 = 0;
  uStack_120._0_4_ = (uint)uStack_120 & 0xffffff00;
  uStack_120 = CONCAT44(0xffffffff,(uint)uStack_120);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418534a0;
  FUN_1400b3c30(auStack_118);
  uStack_60 = 0xffffffff;
  uStack_5c = 0;
  uStack_58 = 0;
  *(undefined2 *)(&stack0x00000040 + lVar14) = 0;
  uStack_2220 = uStack_2220 & 0xffffff00;
  puStack_2210 = auStack_2178;
  puStack_2208 = &stack0x00000040 + lVar14;
  puStack_2200 = &stack0x00000028 + lVar14;
  lStack_21f8 = (longlong)&lStackX_20 + lVar14;
  lStack_21f0 = (longlong)&lStackX_18 + lVar14;
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853514;
  cVar10 = FUN_14175ddd0(*(undefined8 *)((longlong)&lStackX_18 + lVar14),
                         *(undefined8 *)((longlong)&lStackX_20 + lVar14),2);
  uVar21 = 0;
  if (cVar10 == '\0') {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853903;
    FUN_1405db830(&puStack_2210);
    *(undefined2 *)(&stack0x00000040 + lVar14) = 0x94;
    lStack_130 = *(longlong *)((longlong)&lStackX_18 + lVar14);
    uStack_140 = *(ulonglong *)(&stack0x00000040 + lVar14);
    uStack_138 = *(undefined8 *)(&stack0x00000048 + lVar14);
    uStack_128 = 0;
    uStack_120 = CONCAT44(0xffffffff,uStack_2220);
    _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)&lStackX_20 + lVar14) + 8);
    _DAT_142c6719a =
         CONCAT22(*(undefined2 *)(*(longlong *)(&stack0x00000028 + lVar14) + 8),
                  *(undefined2 *)(lStack_130 + 8));
    _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853981;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x66913);
    puVar27 = auStack_2178;
    for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418539a0;
    uVar16 = FUN_1417204c0(auStack_2178,uVar16,0xfff);
    uStack_150 = *(undefined8 *)((longlong)&lStackX_20 + lVar14);
    puVar22 = *(undefined8 **)(lVar15 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418539bf;
    uVar16 = FUN_1400d41e0(uVar16,lVar15,puVar22,auStack_2178);
    if (*(longlong *)(&stack0x00000038 + lVar14) == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418541be;
      FUN_141227b78(&UNK_142575aa0);
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
    *(longlong *)(&stack0x00000038 + lVar14) = *(longlong *)(&stack0x00000038 + lVar14) + 1;
    *(undefined8 *)(lVar15 + 8) = uVar16;
    *puVar22 = uVar16;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418539f6;
    FUN_1405db830(&puStack_2210);
    *(undefined2 *)(&stack0x00000040 + lVar14) = 0x92;
    lVar15 = *(longlong *)((longlong)&lStackX_18 + lVar14);
    if (*(char *)(lVar15 + 0x81) == '\x03') {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853a1e;
      cVar10 = FUN_1417b6aa0(lVar15,*(undefined8 *)((longlong)&lStackX_20 + lVar14),0);
      if (cVar10 == '\x02') {
        *(undefined2 *)(&stack0x00000040 + lVar14) = 0x4b;
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853a3d;
        cVar10 = FUN_141799dd0(*(undefined8 *)((longlong)&lStackX_18 + lVar14),
                               *(undefined8 *)((longlong)&lStackX_20 + lVar14));
        uVar19 = 0x4c;
        if (cVar10 == '\0') {
          uVar19 = 0x4a;
        }
        *(undefined2 *)(&stack0x00000040 + lVar14) = uVar19;
      }
      lVar15 = *(longlong *)((longlong)&lStackX_18 + lVar14);
    }
    lStack_130 = *(longlong *)((longlong)&lStackX_20 + lVar14);
    uStack_140 = *(ulonglong *)(&stack0x00000040 + lVar14);
    uStack_138 = *(undefined8 *)(&stack0x00000048 + lVar14);
    uStack_128 = 0;
    uStack_120 = CONCAT44(0xffffffff,uStack_2220);
    _DAT_142c67198 = *(undefined2 *)(lVar15 + 8);
    _DAT_142c6719a =
         CONCAT22(*(undefined2 *)(*(longlong *)(&stack0x00000028 + lVar14) + 8),
                  *(undefined2 *)(lStack_130 + 8));
    _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853ac6;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x66914);
    puVar27 = auStack_2178;
    for (lVar15 = 0x2000; lVar15 != 0; lVar15 = lVar15 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853ae5;
    uVar16 = FUN_1417204c0(auStack_2178,uVar16,0xfff);
    uStack_150 = *(undefined8 *)((longlong)&lStackX_18 + lVar14);
    lVar15 = *(longlong *)(&stack0x00000030 + lVar14);
    puVar22 = *(undefined8 **)(lVar15 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853b09;
    uVar16 = FUN_1400d41e0(uVar16,lVar15,puVar22,auStack_2178);
    lVar20 = *(longlong *)(&stack0x00000038 + lVar14);
    if (lVar20 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418541cb;
      FUN_141227b78(&UNK_142575aa0);
      goto LAB_1418541cc;
    }
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853525;
    FUN_1405db830(&puStack_2210);
    *(undefined2 *)(&stack0x00000040 + lVar14) = 0x94;
    lStack_130 = *(longlong *)((longlong)&lStackX_18 + lVar14);
    uStack_140 = *(ulonglong *)(&stack0x00000040 + lVar14);
    uStack_138 = *(undefined8 *)(&stack0x00000048 + lVar14);
    uStack_128 = 0;
    uStack_120 = CONCAT44(0xffffffff,uStack_2220);
    _DAT_142c67198 = *(undefined2 *)(*(longlong *)(&stack0x00000028 + lVar14) + 8);
    _DAT_142c6719a = (ulonglong)*(ushort *)(lStack_130 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185359b;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x6690e);
    puVar27 = auStack_2178;
    for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418535ba;
    uVar16 = FUN_1417204c0(auStack_2178,uVar16,0xfff);
    uStack_150 = *(undefined8 *)(&stack0x00000028 + lVar14);
    puVar22 = *(undefined8 **)(lVar15 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418535d9;
    uVar16 = FUN_1400d41e0(uVar16,lVar15,puVar22,auStack_2178);
    if (*(longlong *)(&stack0x00000038 + lVar14) == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141854197;
      FUN_141227b78(&UNK_142575aa0);
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
    *(longlong *)(&stack0x00000038 + lVar14) = *(longlong *)(&stack0x00000038 + lVar14) + 1;
    *(undefined8 *)(lVar15 + 8) = uVar16;
    *puVar22 = uVar16;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853610;
    FUN_1405db830(&puStack_2210);
    *(undefined2 *)(&stack0x00000040 + lVar14) = 0x95;
    lStack_130 = *(longlong *)((longlong)&lStackX_18 + lVar14);
    uStack_140 = *(ulonglong *)(&stack0x00000040 + lVar14);
    uStack_138 = *(undefined8 *)(&stack0x00000048 + lVar14);
    uStack_128 = 0;
    uStack_120 = CONCAT44(0xffffffff,uStack_2220);
    _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)&lStackX_20 + lVar14) + 8);
    _DAT_142c6719a =
         CONCAT22(*(undefined2 *)(*(longlong *)(&stack0x00000028 + lVar14) + 8),
                  *(undefined2 *)(lStack_130 + 8));
    _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185368e;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x6690f);
    puVar27 = auStack_2178;
    for (lVar15 = 0x2000; lVar15 != 0; lVar15 = lVar15 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418536ad;
    uVar16 = FUN_1417204c0(auStack_2178,uVar16,0xfff);
    uStack_150 = *(undefined8 *)((longlong)&lStackX_20 + lVar14);
    lVar15 = *(longlong *)(&stack0x00000030 + lVar14);
    puVar22 = *(undefined8 **)(lVar15 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418536d1;
    uVar16 = FUN_1400d41e0(uVar16,lVar15,puVar22,auStack_2178);
    if (*(longlong *)(&stack0x00000038 + lVar14) == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418541a4;
      FUN_141227b78(&UNK_142575aa0);
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
    *(longlong *)(&stack0x00000038 + lVar14) = *(longlong *)(&stack0x00000038 + lVar14) + 1;
    *(undefined8 *)(lVar15 + 8) = uVar16;
    *puVar22 = uVar16;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418536fe;
    FUN_1405db830(&puStack_2210);
    *(undefined2 *)(&stack0x00000040 + lVar14) = 0x92;
    lVar15 = *(longlong *)((longlong)&lStackX_18 + lVar14);
    if (*(char *)(lVar15 + 0x81) == '\x03') {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853726;
      cVar10 = FUN_1417b6aa0(lVar15,*(undefined8 *)((longlong)&lStackX_20 + lVar14),0);
      if (cVar10 == '\x02') {
        *(undefined2 *)(&stack0x00000040 + lVar14) = 0x4b;
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853745;
        cVar10 = FUN_141799dd0(*(undefined8 *)((longlong)&lStackX_18 + lVar14),
                               *(undefined8 *)((longlong)&lStackX_20 + lVar14));
        uVar19 = 0x4c;
        if (cVar10 == '\0') {
          uVar19 = 0x4a;
        }
        *(undefined2 *)(&stack0x00000040 + lVar14) = uVar19;
      }
      lVar15 = *(longlong *)((longlong)&lStackX_18 + lVar14);
    }
    lStack_130 = *(longlong *)((longlong)&lStackX_20 + lVar14);
    uStack_140 = *(ulonglong *)(&stack0x00000040 + lVar14);
    uStack_138 = *(undefined8 *)(&stack0x00000048 + lVar14);
    uStack_128 = 0;
    uStack_120 = CONCAT44(0xffffffff,uStack_2220);
    _DAT_142c67198 = *(undefined2 *)(lVar15 + 8);
    _DAT_142c6719a =
         CONCAT22(*(undefined2 *)(*(longlong *)(&stack0x00000028 + lVar14) + 8),
                  *(undefined2 *)(lStack_130 + 8));
    _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418537ce;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x66910);
    puVar27 = auStack_2178;
    for (lVar15 = 0x2000; lVar15 != 0; lVar15 = lVar15 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418537ed;
    uVar16 = FUN_1417204c0(auStack_2178,uVar16,0xfff);
    uStack_150 = *(undefined8 *)((longlong)&lStackX_18 + lVar14);
    lVar15 = *(longlong *)(&stack0x00000030 + lVar14);
    puVar22 = *(undefined8 **)(lVar15 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853811;
    uVar16 = FUN_1400d41e0(uVar16,lVar15,puVar22,auStack_2178);
    if (*(longlong *)(&stack0x00000038 + lVar14) == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418541b1;
      FUN_141227b78(&UNK_142575aa0);
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
    *(longlong *)(&stack0x00000038 + lVar14) = *(longlong *)(&stack0x00000038 + lVar14) + 1;
    *(undefined8 *)(lVar15 + 8) = uVar16;
    *puVar22 = uVar16;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185383e;
    FUN_1405db830(&puStack_2210);
    *(undefined2 *)(&stack0x00000040 + lVar14) = 0x3c;
    lStack_130 = *(longlong *)((longlong)&lStackX_18 + lVar14);
    uStack_140 = *(ulonglong *)(&stack0x00000040 + lVar14);
    uStack_138 = *(undefined8 *)(&stack0x00000048 + lVar14);
    uStack_128 = 0;
    uStack_120 = CONCAT44(0xffffffff,uStack_2220);
    _DAT_142c67198 = *(undefined2 *)(*(longlong *)(&stack0x00000028 + lVar14) + 8);
    _DAT_142c6719a = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418538a1;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x66911);
    puVar27 = auStack_2178;
    for (lVar15 = 0x2000; lVar15 != 0; lVar15 = lVar15 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418538c0;
    uVar16 = FUN_1417204c0(auStack_2178,uVar16,0xfff);
    uStack_150 = *(undefined8 *)(&stack0x00000028 + lVar14);
    lVar15 = *(longlong *)(&stack0x00000030 + lVar14);
    puVar22 = *(undefined8 **)(lVar15 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418538e4;
    uVar16 = FUN_1400d41e0(uVar16,lVar15,puVar22,auStack_2178);
    lVar20 = *(longlong *)(&stack0x00000038 + lVar14);
    if (lVar20 == 0x7b4dc992aa063) {
LAB_14185417e:
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185418a;
      FUN_141227b78(&UNK_142575aa0);
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
  }
  *(undefined8 *)(lVar15 + 8) = uVar16;
  *puVar22 = uVar16;
  *(longlong *)(&stack0x00000038 + lVar14) = lVar20 + 1;
  if (lVar20 + 1 != 0) {
    (&stack0xffffffffffffffe8)[lVar14] = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853b4c;
    FUN_1400b3e80(&stack0x00000030 + lVar14,0,1);
    *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141853b56;
    FUN_1400b4980(&stack0x00000030 + lVar14);
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853b68;
  FUN_14175bac0(*(undefined8 *)(&stack0x00000028 + lVar14),0x5e,0,0);
  (&stack0xffffffffffffffe8)[lVar14] = 1;
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853b79;
  FUN_1405c0a20(*(undefined8 *)(&stack0x00000028 + lVar14),0x5e);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853b88;
  cVar10 = FUN_1417acd70(*(undefined8 *)((longlong)&lStackX_18 + lVar14),
                         *(undefined8 *)((longlong)&lStackX_20 + lVar14));
  if (cVar10 == '\x01') {
    uVar26 = 5;
  }
  else {
    uVar26 = (cVar10 == '\x02') + 3;
  }
  puStack_21d8 = (uint *)0x0;
  puStack_21d0 = (uint *)0x0;
  uStack_21c8 = 0;
  puStack_2210 = (undefined1 *)0x0;
  puStack_2200 = (undefined1 *)0x0;
  lStack_21f8 = _DAT_1427b2810;
  lStack_21f0 = _UNK_1427b2818;
  uStack_21e8 = 0x10000;
  uStack_21e4 = 0;
  uStack_21e2 = 0;
  uStack_21e0 = 0;
  uStack_21dc = 0;
  uStack_2218 = *(undefined8 *)((longlong)&lStackX_20 + lVar14);
  puStack_2208 = (undefined1 *)0x0;
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853bfc;
  FUN_140033f50(&puStack_2210,0,&uStack_2218);
  lStack_21f8 = (ulonglong)uVar26 << 0x20;
  lStack_21f0 = 0x100000003;
  uStack_21e8 = CONCAT31(uStack_21e8._1_3_,1);
  *(undefined8 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853c2c;
  FUN_1417ace20(&puStack_2210,*(undefined8 *)((longlong)&lStackX_18 + lVar14),&puStack_21d8,0);
  uVar26 = uVar21;
  if (puStack_21d8 == puStack_21d0) goto LAB_141853c3c;
  if ((longlong)puStack_21d0 - (longlong)puStack_21d8 >> 2 == 0) {
LAB_1418541cc:
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418541d1;
    FUN_14001d5f0();
    pcVar6 = (code *)swi(3);
    (*pcVar6)();
    return;
  }
  uVar26 = *puStack_21d8;
  if ((int)uVar26 < 1) {
LAB_141853c3c:
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853c41;
    lVar15 = FUN_140685840();
    if (*(int *)(lVar15 + 0x2b58) < (int)uVar26) {
      uVar23 = 0x27128;
      uVar16 = 0x3e;
    }
    else {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853ce7;
      lVar15 = FUN_140685840();
      if (*(int *)(lVar15 + 0x2b5c) < (int)uVar26) {
        uVar23 = 0x27129;
        uVar16 = 0x3d;
      }
      else if ((int)uVar26 < 1) {
        uVar23 = 0x2712b;
        uVar16 = 0x42;
      }
      else {
        uVar23 = 0x2712a;
        uVar16 = 0x3d;
      }
    }
  }
  else {
    plVar17 = *(longlong **)((longlong)&lStackX_20 + lVar14);
    plVar25 = *(longlong **)((longlong)&lStackX_18 + lVar14);
    if ((plVar25 == plVar17) || (plVar25 == (longlong *)0x0)) goto LAB_141853c3c;
    pcVar6 = *(code **)(*plVar25 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853c8f;
    cVar11 = (*pcVar6)(plVar25);
    if ((cVar11 == '\0') || (plVar17 == (longlong *)0x0)) goto LAB_141853c3c;
    pcVar6 = *(code **)(*plVar17 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853ca1;
    cVar11 = (*pcVar6)(plVar17);
    if (cVar11 == '\0') goto LAB_141853c3c;
    lVar15 = plVar17[1];
    lVar20 = plVar25[1];
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853cc1;
    cVar11 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)lVar20,(short)lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853ccc;
    FUN_1417b0ab0(cVar11);
    if (cVar11 != 'c') goto LAB_141853c3c;
    uVar23 = 0x2714a;
    uVar16 = 0x3e;
  }
  *(undefined4 *)(&stack0xffffffffffffffe8 + lVar14) = 1;
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853d33;
  FUN_141565f40(_DAT_142e99738 + 0x140,uVar16,0,0);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853d3f;
  FUN_141720240(&DAT_142c64650);
  _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)&lStackX_18 + lVar14) + 8);
  _DAT_142c6719a = (ulonglong)*(ushort *)(*(longlong *)((longlong)&lStackX_20 + lVar14) + 8);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853d7c;
  uVar16 = FUN_14171cec0(&DAT_142c64650,uVar23);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853d89;
  FUN_14000fd60(uVar16,0,0);
  plVar17 = *(longlong **)((longlong)&lStackX_20 + lVar14);
  plVar25 = *(longlong **)((longlong)&lStackX_18 + lVar14);
  plVar24 = (longlong *)0x0;
  if (plVar25 == (longlong *)0x0) {
LAB_141853df8:
    if ((plVar24 != plVar17) && (plVar24 != (longlong *)0x0)) {
      pcVar6 = *(code **)(*plVar24 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853e13;
      cVar11 = (*pcVar6)(plVar24);
      if ((cVar11 != '\0') && (plVar17 != (longlong *)0x0)) {
        pcVar6 = *(code **)(*plVar17 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853e2d;
        cVar11 = (*pcVar6)(plVar17);
        if (cVar11 != '\0') {
          lVar15 = plVar17[1];
          lVar20 = plVar24[1];
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853e51;
          uVar12 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)lVar20,(short)lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853e59;
          cVar11 = FUN_1417b0ab0(uVar12);
          if ('\x04' < cVar11) {
            uStack_2218 = 0x1f500000001;
            uVar26 = 1;
            uVar18 = 1;
            plVar17 = (longlong *)0x0;
            do {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853e8f;
              iVar13 = FUN_1417abbf0(uVar18 & 0xffff);
              if (iVar13 != 0) {
                plVar25 = (longlong *)0x0;
                if ((ushort)((short)uVar18 - 1U) < 500) {
                  if (500 < (uVar18 & 0xffff)) {
                    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185417d;
                    FUN_140584f70();
                    goto LAB_14185417e;
                  }
                  plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar18 & 0xffff) * 8);
                }
                pcVar6 = *(code **)(*plVar25 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853ecd;
                cVar11 = (*pcVar6)(plVar25);
                if (cVar11 != '\0') {
                  if (*(char *)((longlong)plVar25 + 0xe) == 'R') {
                    plVar17 = (longlong *)
                              (ulonglong)
                              ((int)plVar17 + (uint)*(ushort *)((longlong)plVar25 + 0x12));
                  }
                  if (*(char *)((longlong)plVar25 + 0x14) == 'R') {
                    plVar17 = (longlong *)(ulonglong)((int)plVar17 + (uint)*(ushort *)(plVar25 + 3))
                    ;
                  }
                  if (*(char *)((longlong)plVar25 + 0x1a) == 'R') {
                    plVar17 = (longlong *)
                              (ulonglong)
                              ((int)plVar17 + (uint)*(ushort *)((longlong)plVar25 + 0x1e));
                  }
                }
              }
              uVar26 = uVar26 + 1;
              uVar18 = (ulonglong)uVar26;
            } while (uVar26 != 0x1f5);
            if (0 < (int)plVar17) {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853f0b;
              lVar15 = FUN_140685840();
              if (cVar10 == '\x01') {
                iVar13 = *(int *)(lVar15 + 0x2238);
              }
              else if (cVar10 == '\x02') {
                iVar13 = *(int *)(lVar15 + 0x223c);
              }
              else {
                iVar13 = *(int *)(lVar15 + 0x2240);
              }
              uVar2 = *(ushort *)(*(longlong *)((longlong)&lStackX_20 + lVar14) + 8);
              uVar3 = *(ushort *)(*(longlong *)((longlong)&lStackX_18 + lVar14) + 8);
              bVar1 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
              sVar4 = *(short *)(_DAT_142e98bc8 + 0x72d0);
              uVar5 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
              plVar17 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
              if (plVar17 != (longlong *)0x0) {
                pcVar6 = *(code **)(*plVar17 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853f91;
                cVar10 = (*pcVar6)(plVar17);
                if (cVar10 != '\0') {
                  uVar21 = (uint)*(ushort *)(plVar17 + 1);
                }
              }
              uVar21 = (uint)(ushort)((bVar1 - 1) + sVar4 * 0xc) + (uint)uVar5 + (uint)uVar3 +
                       (uint)uVar2 + uVar21;
              uVar26 = (uVar21 & 0xf) + 1;
              uVar18 = (ulonglong)uVar26;
              if (uVar26 != 0) {
                do {
                  uVar21 = uVar21 * 0x693d4b5 + 0xd6faaf49;
                  uVar21 = uVar21 * 0x10000 | uVar21 >> 0x10;
                  uVar18 = uVar18 - 1;
                } while (uVar18 != 0);
              }
              uVar21 = uVar21 * 0x41c64e6d + 0x3039;
              if ((int)((uVar21 * 0x10000 & 0x7fffffff | uVar21 >> 0x10) % 100) < iVar13) {
                uStack_2180 = 0;
                *(undefined8 *)((longlong)auStackX_8 + lVar14) = 0;
                (&stack0x00000000)[lVar14] = 0;
                (&stack0xfffffffffffffff8)[lVar14] = 1;
                (&stack0xfffffffffffffff0)[lVar14] = 1;
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185401d;
                FUN_141794160(*(undefined8 *)((longlong)&lStackX_18 + lVar14),
                              *(undefined8 *)((longlong)&lStackX_20 + lVar14),2,auStack_21b8);
                *(undefined4 *)(&stack0xffffffffffffffe8 + lVar14) = 1;
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141854040;
                FUN_141565f40(_DAT_142e99738 + 0x140,0x3e,0,0);
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185404c;
                FUN_141720240(&DAT_142c64650);
                _DAT_142c67198 = *(undefined2 *)(*(longlong *)((longlong)&lStackX_18 + lVar14) + 8);
                _DAT_142c6719a =
                     (ulonglong)*(ushort *)(*(longlong *)((longlong)&lStackX_20 + lVar14) + 8);
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185408c;
                uVar16 = FUN_14171cec0(&DAT_142c64650,0x27127);
                *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141854099;
                FUN_14000fd60(uVar16,0,0);
              }
            }
          }
        }
      }
    }
  }
  else {
    pcVar6 = *(code **)(*plVar25 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853da1;
    cVar11 = (*pcVar6)(plVar25);
    if ((cVar11 == '\0') || (plVar17 == (longlong *)0x0)) {
LAB_141853dee:
      plVar24 = *(longlong **)((longlong)&lStackX_18 + lVar14);
      plVar17 = *(longlong **)((longlong)&lStackX_20 + lVar14);
      goto LAB_141853df8;
    }
    pcVar6 = *(code **)(*plVar17 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853db3;
    cVar11 = (*pcVar6)(plVar17);
    if (cVar11 == '\0') goto LAB_141853dee;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853dc9;
    plVar17 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar25,plVar17);
    if (plVar17 == (longlong *)0x0) goto LAB_141853dee;
    pcVar6 = *(code **)(*plVar17 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141853dda;
    cVar11 = (*pcVar6)(plVar17);
    if (((cVar11 == '\0') || ((char)plVar17[3] != '\x02')) ||
       ((*(byte *)((longlong)plVar17 + 0x19) & 1) != 0)) goto LAB_141853dee;
  }
  puVar27 = puStack_2210;
  *(uint *)(_DAT_142e98bc8 + 0x71e4) = *(uint *)(_DAT_142e98bc8 + 0x71e4) | 0x4000;
  if (puStack_2210 != (undefined1 *)0x0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418540b8;
    lVar15 = FUN_140014ed0();
    plVar17 = *(longlong **)(lVar15 + 0x28);
    pcVar6 = *(code **)(*plVar17 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418540c5;
    (*pcVar6)(plVar17,puVar27);
  }
  puVar9 = puStack_21d8;
  if (puStack_21d8 != (uint *)0x0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418540d4;
    lVar15 = FUN_140014ed0();
    plVar17 = *(longlong **)(lVar15 + 0x28);
    pcVar6 = *(code **)(*plVar17 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418540e1;
    (*pcVar6)(plVar17,puVar9);
    puStack_21d8 = (uint *)0x0;
    puStack_21d0 = (uint *)0x0;
    uStack_21c8 = 0;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1418540fa;
  FUN_1400b3de0(auStack_118);
  puVar22 = *(undefined8 **)(&stack0x00000030 + lVar14);
  puVar7 = (undefined8 *)*puVar22;
  *puVar22 = puVar22;
  puVar22[1] = puVar22;
  while (puVar7 != puVar22) {
    puVar8 = (undefined8 *)*puVar7;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185411f;
    FUN_1400b3de0(puVar7 + 0x40e);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141854125;
    lVar15 = FUN_140014ed0();
    plVar17 = *(longlong **)(lVar15 + 0x28);
    pcVar6 = *(code **)(*plVar17 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141854132;
    (*pcVar6)(plVar17,puVar7);
    puVar7 = puVar8;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141854140;
  lVar15 = FUN_140014ed0();
  plVar17 = *(longlong **)(lVar15 + 0x28);
  pcVar6 = *(code **)(*plVar17 + 0x58);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185414d;
  (*pcVar6)(plVar17,puVar22);
LAB_14185414e:
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14185415d;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar14));
  return;
}

