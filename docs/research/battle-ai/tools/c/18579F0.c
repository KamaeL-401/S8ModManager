
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418579f0(longlong *param_1,longlong *param_2)

{
  code *pcVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  char cVar5;
  longlong lVar6;
  longlong lVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined8 unaff_RBX;
  undefined8 unaff_RSI;
  undefined8 *puVar10;
  undefined1 *puVar11;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined4 uVar12;
  undefined4 unaff_XMM6_Da;
  undefined4 unaff_XMM6_Db;
  undefined4 unaff_XMM6_Dc;
  undefined4 unaff_XMM6_Dd;
  undefined8 auStackX_8 [2];
  longlong alStackX_18 [2];
  undefined1 auStack_2178 [8192];
  undefined1 auStack_178 [8];
  longlong *plStack_170;
  longlong *plStack_150;
  undefined8 uStack_148;
  ulonglong uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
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
  undefined8 uStack_30;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_30 = 0x141857a13;
  lVar6 = FUN_141229490();
  lVar6 = -lVar6;
  *(undefined8 *)(&stack0x00000050 + lVar6) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000021e8 + lVar6) = unaff_RBX;
  *(undefined8 *)(&stack0x000021f0 + lVar6) = unaff_RSI;
  *(undefined4 *)(&stack0x00002198 + lVar6) = unaff_XMM6_Da;
  *(undefined4 *)(&stack0x0000219c + lVar6) = unaff_XMM6_Db;
  *(undefined4 *)(&stack0x000021a0 + lVar6) = unaff_XMM6_Dc;
  *(undefined4 *)(&stack0x000021a4 + lVar6) = unaff_XMM6_Dd;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar6);
  pcVar1 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857a54;
  cVar5 = (*pcVar1)();
  if ((cVar5 == '\0') || (param_2 == (longlong *)0x0)) goto LAB_141857ef7;
  pcVar1 = *(code **)(*param_2 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857a6e;
  cVar5 = (*pcVar1)(param_2);
  if (cVar5 == '\0') goto LAB_141857ef7;
  pcVar1 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857a7f;
  cVar5 = (*pcVar1)(param_1);
  if ((cVar5 == '\0') ||
     (uVar12 = extraout_XMM0_Da, param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    pcVar1 = *(code **)(*param_2 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857a9f;
    cVar5 = (*pcVar1)(param_2);
    if ((cVar5 != '\0') &&
       (uVar12 = extraout_XMM0_Da_00, param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0)))
    goto LAB_141857abb;
  }
  else {
LAB_141857abb:
    *(undefined8 *)((longlong)alStackX_18 + lVar6) = 0;
    *(undefined8 *)((longlong)alStackX_18 + lVar6 + 8) = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857acf;
    lVar7 = FUN_1400b4a00(uVar12,0,0);
    *(longlong *)((longlong)alStackX_18 + lVar6) = lVar7;
    uStack_140 = uStack_140 & 0xffffffffffff0000;
    uStack_138 = 0;
    uStack_130 = 0;
    uStack_128 = 0;
    uStack_120._0_4_ = (uint)uStack_120 & 0xffffff00;
    uStack_120 = CONCAT44(0xffffffff,(uint)uStack_120);
    uStack_c0 = 0;
    uStack_b8 = 0;
    uStack_b0 = 0;
    uStack_a8 = 0;
    uStack_68 = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857b2b;
    FUN_1400b3c30(auStack_118);
    puVar11 = auStack_2178;
    for (lVar9 = 0x2000; lVar9 != 0; lVar9 = lVar9 + -1) {
      *puVar11 = 0;
      puVar11 = puVar11 + 1;
    }
    puVar11 = auStack_178;
    for (lVar9 = 0x28; lVar9 != 0; lVar9 = lVar9 + -1) {
      *puVar11 = 0;
      puVar11 = puVar11 + 1;
    }
    plStack_150 = (longlong *)0x0;
    uStack_148 = 0;
    uStack_140 = uStack_140 & 0xffffffffffff0000;
    uStack_138 = 0;
    uStack_130 = 0;
    uStack_128 = 0;
    uStack_120._0_4_ = (uint)uStack_120 & 0xffffff00;
    uStack_120 = CONCAT44(0xffffffff,(uint)uStack_120);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857b8a;
    FUN_1400b3c30(auStack_118);
    uStack_60 = 0xffffffff;
    uStack_5c = 0;
    uStack_58 = 0;
    (&stack0x00000048)[lVar6] = 0;
    *(undefined4 *)(&stack0x0000004c + lVar6) = 0xffffffff;
    plStack_170 = param_2;
    if ((short)param_2[1] == 0x138d) {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857bce;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)param_2[1];
      _DAT_142c6719a = 0;
      *(undefined2 *)(&stack0x00000028 + lVar6) = 0xde;
      *(longlong **)(&stack0x00000030 + lVar6) = param_2;
      (&stack0x00000048)[lVar6] = 1;
      uStack_140 = *(ulonglong *)(&stack0x00000028 + lVar6);
      uStack_138 = *(undefined8 *)(&stack0x00000030 + lVar6);
      uStack_130 = 0;
      uStack_128 = 0;
      uStack_120 = *(undefined8 *)(&stack0x00000048 + lVar6);
      puVar10 = *(undefined8 **)(lVar7 + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857c36;
      plStack_150 = param_2;
      uVar8 = FUN_1400d41e0((int)uStack_120,lVar7,puVar10,auStack_2178);
      lVar9 = *(longlong *)((longlong)alStackX_18 + lVar6 + 8);
      if (lVar9 == 0x7b4dc992aa063) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857f4d;
        FUN_141227b78(&UNK_142575aa0);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
LAB_141857c52:
      *(undefined8 *)(lVar7 + 8) = uVar8;
      *puVar10 = uVar8;
    }
    else {
      if (*(char *)((longlong)param_2 + 0x81) == '\b') {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857c70;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_2[1];
        _DAT_142c6719a = 0;
        *(undefined2 *)(&stack0x00000028 + lVar6) = 0x104;
        *(longlong **)(&stack0x00000030 + lVar6) = param_2;
        (&stack0x00000048)[lVar6] = 1;
        uStack_140 = *(ulonglong *)(&stack0x00000028 + lVar6);
        uStack_138 = *(undefined8 *)(&stack0x00000030 + lVar6);
        uStack_130 = 0;
        uStack_128 = 0;
        uStack_120 = *(undefined8 *)(&stack0x00000048 + lVar6);
        puVar10 = *(undefined8 **)(lVar7 + 8);
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857cd8;
        plStack_150 = param_2;
        uVar8 = FUN_1400d41e0((int)uStack_120,lVar7,puVar10,auStack_2178);
        lVar9 = *(longlong *)((longlong)alStackX_18 + lVar6 + 8);
        if (lVar9 == 0x7b4dc992aa063) {
          *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857f40;
          FUN_141227b78(&UNK_142575aa0);
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
        goto LAB_141857c52;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857cfe;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)param_2[1];
      _DAT_142c6719a = (ulonglong)*(ushort *)(param_1 + 1);
      *(undefined2 *)(&stack0x00000028 + lVar6) = 0x43;
      *(longlong **)(&stack0x00000030 + lVar6) = param_2;
      uStack_140 = *(ulonglong *)(&stack0x00000028 + lVar6);
      uStack_138 = *(undefined8 *)(&stack0x00000030 + lVar6);
      uStack_130 = 0;
      uStack_128 = 0;
      uStack_120 = *(undefined8 *)(&stack0x00000048 + lVar6);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857d73;
      plStack_150 = param_2;
      uVar8 = FUN_14171cec0(&DAT_142c64650,0x668be);
      puVar11 = auStack_2178;
      for (lVar9 = 0x2000; lVar9 != 0; lVar9 = lVar9 + -1) {
        *puVar11 = 0;
        puVar11 = puVar11 + 1;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857d92;
      uVar12 = FUN_1417204c0(auStack_2178,uVar8,0xfff);
      puVar10 = *(undefined8 **)(lVar7 + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857da5;
      uVar8 = FUN_1400d41e0(uVar12,lVar7,puVar10,auStack_2178);
      lVar9 = *(longlong *)((longlong)alStackX_18 + lVar6 + 8);
      if (lVar9 == 0x7b4dc992aa063) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857f5a;
        FUN_141227b78(&UNK_142575aa0);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
      *(longlong *)((longlong)alStackX_18 + lVar6 + 8) = lVar9 + 1;
      *(undefined8 *)(lVar7 + 8) = uVar8;
      *puVar10 = uVar8;
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857ddc;
      FUN_1400b3d40(auStack_2178);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857dfb;
      plStack_170 = param_2;
      plStack_150 = param_2;
      uVar8 = FUN_14171cec0(&DAT_142c64650,0x668bf);
      puVar11 = auStack_2178;
      for (lVar7 = 0x2000; lVar7 != 0; lVar7 = lVar7 + -1) {
        *puVar11 = 0;
        puVar11 = puVar11 + 1;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857e1a;
      uVar12 = FUN_1417204c0(auStack_2178,uVar8,0xfff);
      lVar7 = *(longlong *)((longlong)alStackX_18 + lVar6);
      puVar10 = *(undefined8 **)(lVar7 + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857e32;
      uVar8 = FUN_1400d41e0(uVar12,lVar7,puVar10,auStack_2178);
      lVar9 = *(longlong *)((longlong)alStackX_18 + lVar6 + 8);
      if (lVar9 == 0x7b4dc992aa063) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857f33;
        FUN_141227b78(&UNK_142575aa0);
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
      *(undefined8 *)(lVar7 + 8) = uVar8;
      *puVar10 = uVar8;
    }
    *(longlong *)((longlong)alStackX_18 + lVar6 + 8) = lVar9 + 1;
    (&stack0xfffffffffffffff8)[lVar6] = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857e68;
    FUN_1400b3e80((longlong)alStackX_18 + lVar6,0,1);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857e75;
    FUN_1400b3de0(auStack_118);
    puVar10 = *(undefined8 **)((longlong)alStackX_18 + lVar6);
    puVar2 = (undefined8 *)*puVar10;
    *puVar10 = puVar10;
    puVar10[1] = puVar10;
    while (puVar2 != puVar10) {
      puVar3 = (undefined8 *)*puVar2;
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857e9f;
      FUN_1400b3de0(puVar2 + 0x40e);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857ea5;
      lVar7 = FUN_140014ed0();
      plVar4 = *(longlong **)(lVar7 + 0x28);
      pcVar1 = *(code **)(*plVar4 + 0x58);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857eb2;
      (*pcVar1)(plVar4,puVar2);
      puVar2 = puVar3;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857ec0;
    lVar7 = FUN_140014ed0();
    plVar4 = *(longlong **)(lVar7 + 0x28);
    pcVar1 = *(code **)(*plVar4 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857ecd;
    (*pcVar1)(plVar4,puVar10);
  }
  *(uint *)(param_2 + 100) = *(uint *)(param_2 + 100) | 0x1000;
  *(undefined8 *)((longlong)auStackX_8 + lVar6) = 0;
  *(longlong **)((longlong)alStackX_18 + lVar6 + -0x18) = param_2;
  (&stack0xfffffffffffffff8)[lVar6] = 0;
  *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141857ef7;
  FUN_14179e360(param_1,0,0,1);
LAB_141857ef7:
  *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141857f06;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar6));
  return;
}

