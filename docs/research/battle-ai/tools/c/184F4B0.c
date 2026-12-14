
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14184f4b0(longlong *param_1,ulonglong param_2)

{
  longlong *plVar1;
  code *pcVar2;
  undefined8 *puVar3;
  char cVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 uVar7;
  longlong lVar8;
  char cVar9;
  undefined8 unaff_RBX;
  undefined8 unaff_RSI;
  undefined1 *puVar10;
  undefined8 *puVar11;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar12;
  undefined1 auStackX_8 [8];
  undefined1 auStackX_10 [8];
  undefined1 auStackX_18 [16];
  undefined1 auStack_168 [24];
  longlong *plStack_150;
  longlong *plStack_148;
  longlong *plStack_140;
  undefined8 uStack_138;
  undefined2 uStack_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined1 uStack_110;
  undefined4 uStack_10c;
  undefined1 auStack_108 [88];
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_58;
  undefined4 uStack_50;
  undefined2 uStack_4c;
  undefined8 uStack_48;
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x14184f4cb;
  lVar5 = FUN_141229490();
  lVar5 = -lVar5;
  *(undefined8 *)(&stack0x00000038 + lVar5) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000021c8 + lVar5) = unaff_RBX;
  *(undefined8 *)(&stack0x000021d0 + lVar5) = unaff_RSI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar5);
  cVar9 = (char)param_2;
  plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar1 == (longlong *)0x0) goto LAB_14184f89e;
  pcVar2 = *(code **)(*plVar1 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f51f;
  cVar4 = (*pcVar2)(plVar1);
  if ((cVar4 == '\0') || (param_1 == (longlong *)0x0)) goto LAB_14184f89e;
  pcVar2 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f539;
  cVar4 = (*pcVar2)(param_1);
  if ((cVar4 == '\0') || (4 < (byte)(cVar9 - 1U))) goto LAB_14184f89e;
  *(undefined8 *)(&stack0x00000028 + lVar5) = 0;
  *(undefined8 *)(&stack0x00000030 + lVar5) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f564;
  puVar6 = (undefined8 *)FUN_1400b4a00(extraout_XMM0_Da,0,0);
  *(undefined8 **)(&stack0x00000028 + lVar5) = puVar6;
  uStack_130 = 0;
  uStack_128 = 0;
  uStack_120 = 0;
  uStack_118 = 0;
  uStack_110 = 0;
  uStack_10c = 0xffffffff;
  uStack_b0 = 0;
  uStack_a8 = 0;
  uStack_a0 = 0;
  uStack_98 = 0;
  uStack_58 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f5c0;
  FUN_1400b3c30(auStack_108);
  puVar10 = &stack0x00000048 + lVar5;
  for (lVar8 = 0x2000; lVar8 != 0; lVar8 = lVar8 + -1) {
    *puVar10 = 0;
    puVar10 = puVar10 + 1;
  }
  puVar10 = auStack_168;
  for (lVar8 = 0x28; lVar8 != 0; lVar8 = lVar8 + -1) {
    *puVar10 = 0;
    puVar10 = puVar10 + 1;
  }
  plStack_140 = (longlong *)0x0;
  uStack_138 = 0;
  uStack_130 = 0;
  uStack_128 = 0;
  uStack_120 = 0;
  uStack_118 = 0;
  uStack_110 = 0;
  uStack_10c = 0xffffffff;
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f620;
  FUN_1400b3c30(auStack_108);
  uStack_50 = 0xffffffff;
  uStack_4c = 0;
  uStack_48 = 0;
  if (cVar9 == '\x02') {
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f64d;
    FUN_1400b3d40(&stack0x00000048 + lVar5);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f659;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c6719a = (undefined2)plVar1[1];
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c6719c = 0;
    _DAT_142c671a0 = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f69e;
    plStack_150 = plVar1;
    plStack_148 = param_1;
    uVar7 = FUN_14171cec0(&DAT_142c64650,0x66931);
    puVar10 = &stack0x00000048 + lVar5;
    for (lVar8 = 0x2000; lVar8 != 0; lVar8 = lVar8 + -1) {
      *puVar10 = 0;
      puVar10 = puVar10 + 1;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f6bf;
    uVar12 = FUN_1417204c0(&stack0x00000048 + lVar5,uVar7,0xfff);
    puVar11 = (undefined8 *)puVar6[1];
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f6da;
    plStack_140 = param_1;
    uVar7 = FUN_1400d41e0(uVar12,puVar6,puVar11,&stack0x00000048 + lVar5);
    lVar8 = *(longlong *)(&stack0x00000030 + lVar5);
    if (lVar8 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f8e2;
      FUN_141227b78(&UNK_142575aa0);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
LAB_14184f7b8:
    puVar6[1] = uVar7;
    *puVar11 = uVar7;
    *(longlong *)(&stack0x00000030 + lVar5) = lVar8 + 1;
    (&stack0xfffffffffffffff8)[lVar5] = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f7dc;
    FUN_1400b3e80(&stack0x00000028 + lVar5,0,1);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f7e6;
    FUN_1400b4980(&stack0x00000028 + lVar5);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f7f2;
    uVar12 = FUN_14184fa40(param_1,param_2 & 0xff);
    auStackX_18[lVar5] = 1;
    auStackX_10[lVar5] = 0;
    auStackX_8[lVar5] = 0;
    *(undefined8 *)(auStackX_18 + lVar5 + -0x18) = 0;
    (&stack0xfffffffffffffff8)[lVar5] = 1;
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f81d;
    FUN_14175cbd0(param_1,param_2 & 0xff,uVar12,0);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f835;
    FUN_14175bac0(plVar1,(cVar9 != '\x02') + 'b',0,0);
    puVar6 = *(undefined8 **)(&stack0x00000028 + lVar5);
  }
  else if (cVar9 == '\x03') {
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f70f;
    FUN_1400b3d40(&stack0x00000048 + lVar5);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f71b;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c6719a = (undefined2)plVar1[1];
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c6719c = 0;
    _DAT_142c671a0 = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f760;
    plStack_150 = plVar1;
    plStack_148 = param_1;
    uVar7 = FUN_14171cec0(&DAT_142c64650,0x66933);
    puVar10 = &stack0x00000048 + lVar5;
    for (lVar8 = 0x2000; lVar8 != 0; lVar8 = lVar8 + -1) {
      *puVar10 = 0;
      puVar10 = puVar10 + 1;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f781;
    uVar12 = FUN_1417204c0(&stack0x00000048 + lVar5,uVar7,0xfff);
    puVar11 = (undefined8 *)puVar6[1];
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f79c;
    plStack_140 = param_1;
    uVar7 = FUN_1400d41e0(uVar12,puVar6,puVar11,&stack0x00000048 + lVar5);
    lVar8 = *(longlong *)(&stack0x00000030 + lVar5);
    if (lVar8 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f8d5;
      FUN_141227b78(&UNK_142575aa0);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    goto LAB_14184f7b8;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f846;
  FUN_1400b3de0(auStack_108);
  puVar11 = (undefined8 *)*puVar6;
  *puVar6 = puVar6;
  puVar6[1] = puVar6;
  while (puVar11 != puVar6) {
    puVar3 = (undefined8 *)*puVar11;
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f86f;
    FUN_1400b3de0(puVar11 + 0x40e);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f875;
    lVar8 = FUN_140014ed0();
    plVar1 = *(longlong **)(lVar8 + 0x28);
    pcVar2 = *(code **)(*plVar1 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f882;
    (*pcVar2)(plVar1,puVar11);
    puVar11 = puVar3;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f890;
  lVar8 = FUN_140014ed0();
  plVar1 = *(longlong **)(lVar8 + 0x28);
  pcVar2 = *(code **)(*plVar1 + 0x58);
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f89d;
  (*pcVar2)(plVar1,puVar6);
LAB_14184f89e:
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14184f8ad;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar5));
  return;
}

