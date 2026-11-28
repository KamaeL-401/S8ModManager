
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b7b5c0(longlong param_1)

{
  short sVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint *puVar6;
  char cVar7;
  ushort uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  longlong lVar16;
  undefined8 uVar17;
  short *psVar18;
  short *psVar19;
  undefined8 *puVar20;
  undefined8 *puVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  int iVar26;
  ulonglong uVar27;
  uint uVar28;
  int iVar29;
  undefined1 *puVar30;
  ulonglong uVar31;
  ulonglong uVar32;
  uint uVar33;
  int iVar34;
  undefined4 *puVar35;
  bool bVar36;
  undefined4 in_XMM0_Da;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar37;
  undefined1 auStack_508 [32];
  undefined4 auStack_4e8 [2];
  undefined *puStack_4e0;
  uint *puStack_4d8;
  longlong lStack_4d0;
  undefined8 uStack_4c8;
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  short asStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_4c8 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_508;
  uStack_278 = 100000;
  puVar35 = (undefined4 *)0x0;
  asStack_274[0] = 0;
  uStack_40 = 0;
  iVar34 = 0;
  uStack_3c = 0;
  puStack_4e0 = &UNK_1425788e0;
  lStack_4d0 = param_1;
  if (_DAT_143b94b30 == _DAT_143b94b28) {
    puStack_4d8 = (uint *)0x0;
  }
  else {
    puStack_4d8 = (uint *)FUN_140011170(0x143b94af8);
    in_XMM0_Da = extraout_XMM0_Da;
  }
  puVar6 = puStack_4d8;
  if ((puStack_4d8 != (uint *)0x0) && (_DAT_143b94ab8 != 0)) {
    FUN_140014da0(in_XMM0_Da,*puStack_4d8);
  }
  auStack_4e8[0] = *(undefined4 *)(param_1 + 8);
  uVar8 = FUN_141b45c10(auStack_4e8[0],0);
  uVar28 = 1;
  if ((((ushort)(uVar8 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8),
      plVar2 != (longlong *)0x0)) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    FUN_140012ad0(&puStack_4e0,auStack_4e8);
    plVar3 = (longlong *)plVar2[2];
    if (*(int *)(param_1 + 0x28) == 0) {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || (iVar26 = 1, *(char *)(plVar2[2] + 8) != '\x01')) goto LAB_141b7b71f;
    }
    else {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || ((*(char *)(plVar2[2] + 8) != '\x01' && (*(char *)(plVar2[2] + 8) != '\b'))))
      goto LAB_141b7b71f;
      iVar26 = 1;
    }
  }
  else {
LAB_141b7b71f:
    iVar26 = iVar34;
  }
  auStack_4e8[0] = *(undefined4 *)(param_1 + 0xc);
  uVar8 = FUN_141b45c10(auStack_4e8[0],0);
  if ((((ushort)(uVar8 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8),
      plVar2 != (longlong *)0x0)) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    FUN_140012ad0(&puStack_4e0,auStack_4e8);
    plVar3 = (longlong *)plVar2[2];
    if (*(int *)(param_1 + 0x28) == 0) {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || (iVar9 = 1, *(char *)(plVar2[2] + 8) != '\x01')) goto LAB_141b7b7b8;
    }
    else {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || ((*(char *)(plVar2[2] + 8) != '\x01' && (*(char *)(plVar2[2] + 8) != '\b'))))
      goto LAB_141b7b7b8;
      iVar9 = 1;
    }
  }
  else {
LAB_141b7b7b8:
    iVar9 = iVar34;
  }
  auStack_4e8[0] = *(undefined4 *)(param_1 + 0x10);
  uVar8 = FUN_141b45c10(auStack_4e8[0],0);
  if ((((ushort)(uVar8 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8),
      plVar2 != (longlong *)0x0)) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    FUN_140012ad0(&puStack_4e0,auStack_4e8);
    plVar3 = (longlong *)plVar2[2];
    if (*(int *)(param_1 + 0x28) == 0) {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || (iVar10 = 1, *(char *)(plVar2[2] + 8) != '\x01')) goto LAB_141b7b854;
    }
    else {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || ((*(char *)(plVar2[2] + 8) != '\x01' && (*(char *)(plVar2[2] + 8) != '\b'))))
      goto LAB_141b7b854;
      iVar10 = 1;
    }
  }
  else {
LAB_141b7b854:
    iVar10 = iVar34;
  }
  auStack_4e8[0] = *(undefined4 *)(param_1 + 0x14);
  uVar8 = FUN_141b45c10(auStack_4e8[0],0);
  if ((((ushort)(uVar8 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8),
      plVar2 != (longlong *)0x0)) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    FUN_140012ad0(&puStack_4e0,auStack_4e8);
    plVar3 = (longlong *)plVar2[2];
    if (*(int *)(param_1 + 0x28) == 0) {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || (iVar11 = 1, *(char *)(plVar2[2] + 8) != '\x01')) goto LAB_141b7b8ef;
    }
    else {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || ((*(char *)(plVar2[2] + 8) != '\x01' && (*(char *)(plVar2[2] + 8) != '\b'))))
      goto LAB_141b7b8ef;
      iVar11 = 1;
    }
  }
  else {
LAB_141b7b8ef:
    iVar11 = iVar34;
  }
  auStack_4e8[0] = *(undefined4 *)(param_1 + 0x18);
  uVar8 = FUN_141b45c10(auStack_4e8[0],0);
  iVar34 = 0;
  if ((((ushort)(uVar8 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8),
      plVar2 != (longlong *)0x0)) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    FUN_140012ad0(&puStack_4e0,auStack_4e8);
    plVar3 = (longlong *)plVar2[2];
    if (*(int *)(param_1 + 0x28) == 0) {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || (iVar12 = 1, *(char *)(plVar2[2] + 8) != '\x01')) goto LAB_141b7b98a;
    }
    else {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || ((*(char *)(plVar2[2] + 8) != '\x01' && (*(char *)(plVar2[2] + 8) != '\b'))))
      goto LAB_141b7b98a;
      iVar12 = 1;
    }
  }
  else {
LAB_141b7b98a:
    iVar12 = iVar34;
  }
  auStack_4e8[0] = *(undefined4 *)(param_1 + 0x1c);
  uVar8 = FUN_141b45c10(auStack_4e8[0],0);
  if ((((ushort)(uVar8 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8),
      plVar2 != (longlong *)0x0)) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    FUN_140012ad0(&puStack_4e0,auStack_4e8);
    plVar3 = (longlong *)plVar2[2];
    if (*(int *)(param_1 + 0x28) == 0) {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || (iVar13 = 1, *(char *)(plVar2[2] + 8) != '\x01')) goto LAB_141b7ba25;
    }
    else {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || ((*(char *)(plVar2[2] + 8) != '\x01' && (*(char *)(plVar2[2] + 8) != '\b'))))
      goto LAB_141b7ba25;
      iVar13 = 1;
    }
  }
  else {
LAB_141b7ba25:
    iVar13 = iVar34;
  }
  auStack_4e8[0] = *(undefined4 *)(param_1 + 0x20);
  uVar8 = FUN_141b45c10(auStack_4e8[0],0);
  if ((((ushort)(uVar8 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8),
      plVar2 != (longlong *)0x0)) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    FUN_140012ad0(&puStack_4e0,auStack_4e8);
    plVar3 = (longlong *)plVar2[2];
    if (*(int *)(param_1 + 0x28) == 0) {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || (iVar14 = 1, *(char *)(plVar2[2] + 8) != '\x01')) goto LAB_141b7bac0;
    }
    else {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || ((*(char *)(plVar2[2] + 8) != '\x01' && (*(char *)(plVar2[2] + 8) != '\b'))))
      goto LAB_141b7bac0;
      iVar14 = 1;
    }
  }
  else {
LAB_141b7bac0:
    iVar14 = iVar34;
  }
  auStack_4e8[0] = *(undefined4 *)(param_1 + 0x24);
  uVar8 = FUN_141b45c10(auStack_4e8[0],0);
  if ((((ushort)(uVar8 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8),
      plVar2 != (longlong *)0x0)) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    FUN_140012ad0(&puStack_4e0,auStack_4e8);
    plVar3 = (longlong *)plVar2[2];
    if (*(int *)(param_1 + 0x28) == 0) {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || (iVar29 = 1, *(char *)(plVar2[2] + 8) != '\x01')) goto LAB_141b7bb5b;
    }
    else {
      if (((plVar3 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar3 + 0x48))(), cVar7 == '\0'))
         || ((*(char *)(plVar2[2] + 8) != '\x01' && (*(char *)(plVar2[2] + 8) != '\b'))))
      goto LAB_141b7bb5b;
      iVar29 = 1;
    }
  }
  else {
LAB_141b7bb5b:
    iVar29 = iVar34;
  }
  iVar29 = iVar26 + iVar9 + iVar10 + iVar11 + iVar12 + iVar13 + iVar14 + iVar29;
  uVar33 = 0x14000;
  uVar15 = uVar33;
  if (puVar6 != (uint *)0x0) {
    uVar15 = *puVar6;
  }
  bVar36 = iVar29 == *(int *)(_DAT_143b94ad8 + (ulonglong)uVar15 * 8);
  if (*(int *)(param_1 + 4) != 0) {
    bVar36 = iVar29 != 0;
  }
  uStack_44 = (uint)bVar36;
  FUN_141720240(&DAT_142c64650);
  uVar24 = 0x30d65;
  if (*(int *)(param_1 + 4) != 0) {
    uVar24 = 0x30d66;
  }
  lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  puVar30 = (undefined1 *)0x142c65d98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar30 = 0;
    puVar30 = puVar30 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar37 = FUN_140014c70();
    FUN_140014510(uVar37,0x142c65d98,0x1fe,lVar16);
  }
  if (puVar6 != (uint *)0x0) {
    uVar33 = *puVar6;
  }
  if ((_DAT_143b94ac0 != 0) && (uVar33 < _DAT_143b94af0)) {
    puVar35 = *(undefined4 **)(_DAT_143b94ac0 + (ulonglong)uVar33 * 8);
  }
  for (; puVar35 != (undefined4 *)0x0; puVar35 = *(undefined4 **)(puVar35 + 2)) {
    lVar16 = FUN_141b44e40(*puVar35);
    if (uVar28 < 10) {
      puVar30 = (undefined1 *)((ulonglong)uVar28 * 0x200 + 0x142c65d98);
      for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
        *puVar30 = 0;
        puVar30 = puVar30 + 1;
      }
      if (lVar16 != 0) {
        FUN_140014c70();
        uVar37 = FUN_140014c70();
        FUN_140014510(uVar37,(ulonglong)uVar28 * 0x200 + 0x142c65d98,0x1fe,lVar16);
      }
    }
    uVar28 = uVar28 + 1;
    param_1 = lStack_4d0;
  }
  uVar28 = 0x14000;
  uVar24 = 0x30de0;
  if (puVar6 == (uint *)0x0) {
    uVar33 = 0x14000;
  }
  else {
    uVar33 = *puVar6;
  }
  switch(*(undefined8 *)(_DAT_143b94ad8 + (ulonglong)uVar33 * 8)) {
  case 3:
    uVar24 = 0x30de1;
    break;
  case 4:
    uVar24 = 0x30de2;
    break;
  case 5:
    uVar24 = 0x30de3;
    break;
  case 6:
    uVar24 = 0x30de4;
    break;
  case 7:
    uVar24 = 0x30de5;
    break;
  case 8:
    uVar24 = 0x30de6;
  }
  if (puVar6 == (uint *)0x0) {
    uVar33 = 0x14000;
  }
  else {
    uVar33 = *puVar6;
  }
  if (*(longlong *)(_DAT_143b94ad8 + (ulonglong)uVar33 * 8) == 1) {
    if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
      cVar7 = FUN_1416ac280();
    }
    if (cVar7 != '\0') {
      if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
        cVar7 = FUN_1416ac280();
      }
      if (cVar7 != '\x04') {
        if (*(int *)(param_1 + 4) == 0) {
          uVar25 = 0x30ddb;
        }
        else {
          uVar25 = 0x30ddc;
        }
        goto LAB_141b7be43;
      }
    }
    uVar25 = 0x30dda;
  }
  else {
    if (puVar6 == (uint *)0x0) {
      uVar33 = 0x14000;
    }
    else {
      uVar33 = *puVar6;
    }
    if (*(ulonglong *)(_DAT_143b94ad8 + (ulonglong)uVar33 * 8) < 2) goto LAB_141b7be79;
    if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
      cVar7 = FUN_1416ac280();
    }
    if (cVar7 != '\0') {
      if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
        cVar7 = FUN_1416ac280();
      }
      if (cVar7 != '\x04') {
        uVar25 = 0x30dde;
        if (*(int *)(param_1 + 4) != 0) {
          uVar25 = 0x30ddf;
        }
        goto LAB_141b7be43;
      }
    }
    uVar25 = 0x30ddd;
  }
LAB_141b7be43:
  uVar25 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar25);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,asStack_274,0x2000,uVar25);
LAB_141b7be79:
  if (*(int *)(param_1 + 0x28) != 0) {
    psVar18 = (short *)(**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e96);
    FUN_140014c70();
    uVar27 = 0;
    psVar19 = asStack_274;
    sVar1 = asStack_274[0];
    while (sVar1 != 0) {
      psVar19 = psVar19 + 1;
      uVar27 = (ulonglong)((int)uVar27 + 1);
      sVar1 = *psVar19;
    }
    FUN_140014c70();
    uVar31 = 0;
    if (psVar18 != (short *)0x0) {
      sVar1 = *psVar18;
      psVar19 = psVar18;
      while (sVar1 != 0) {
        psVar19 = psVar19 + 1;
        uVar31 = (ulonglong)((int)uVar31 + 1);
        sVar1 = *psVar19;
      }
      if (0x800 < (int)uVar31) {
        uVar31 = 0x800;
      }
    }
    FUN_14124e060(asStack_274 + uVar27,psVar18,uVar31 * 2);
    asStack_274[(uint)((int)uVar27 + (int)uVar31)] = 0;
  }
  if (puVar6 != (uint *)0x0) {
    uVar28 = *puVar6;
  }
  if (*(longlong *)(_DAT_143b94ad8 + (ulonglong)uVar28 * 8) == 1) {
    puVar23 = (undefined8 *)&uStack_278;
    lVar16 = 4;
    puVar20 = auStack_4b8;
    do {
      uVar24 = puVar23[1];
      *puVar20 = *puVar23;
      puVar20[1] = uVar24;
      uVar24 = puVar23[3];
      puVar20[2] = puVar23[2];
      puVar20[3] = uVar24;
      uVar24 = puVar23[5];
      puVar20[4] = puVar23[4];
      puVar20[5] = uVar24;
      uVar24 = puVar23[7];
      puVar20[6] = puVar23[6];
      puVar20[7] = uVar24;
      uVar24 = puVar23[9];
      puVar20[8] = puVar23[8];
      puVar20[9] = uVar24;
      uVar24 = puVar23[0xb];
      puVar20[10] = puVar23[10];
      puVar20[0xb] = uVar24;
      uVar24 = puVar23[0xd];
      puVar20[0xc] = puVar23[0xc];
      puVar20[0xd] = uVar24;
      puVar21 = puVar20 + 0x10;
      uVar24 = puVar23[0xf];
      puVar20[0xe] = puVar23[0xe];
      puVar20[0xf] = uVar24;
      puVar23 = puVar23 + 0x10;
      lVar16 = lVar16 + -1;
      puVar20 = puVar21;
    } while (lVar16 != 0);
  }
  else {
    FUN_140014c70();
    uVar27 = 0;
    psVar19 = asStack_274;
    sVar1 = asStack_274[0];
    while (sVar1 != 0) {
      psVar19 = psVar19 + 1;
      uVar27 = (ulonglong)((int)uVar27 + 1);
      sVar1 = *psVar19;
    }
    FUN_140014c70();
    uVar31 = 0;
    psVar19 = (short *)&UNK_142006bd4;
    do {
      psVar19 = psVar19 + 1;
      uVar28 = (int)uVar31 + 1;
      uVar31 = (ulonglong)uVar28;
    } while (*psVar19 != 0);
    uVar32 = 0x800;
    if ((int)uVar28 < 0x801) {
      uVar32 = uVar31;
    }
    FUN_14124e060(asStack_274 + uVar27,&UNK_142006bd4,uVar32 * 2);
    asStack_274[(uint)((int)uVar27 + (int)uVar32)] = 0;
    uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
    FUN_141ebb440(asStack_274,uVar24,0x800);
    puVar23 = (undefined8 *)&uStack_278;
    lVar16 = 4;
    puVar20 = auStack_4b8;
    do {
      uVar24 = puVar23[1];
      *puVar20 = *puVar23;
      puVar20[1] = uVar24;
      uVar24 = puVar23[3];
      puVar20[2] = puVar23[2];
      puVar20[3] = uVar24;
      uVar24 = puVar23[5];
      puVar20[4] = puVar23[4];
      puVar20[5] = uVar24;
      uVar24 = puVar23[7];
      puVar20[6] = puVar23[6];
      puVar20[7] = uVar24;
      uVar24 = puVar23[9];
      puVar20[8] = puVar23[8];
      puVar20[9] = uVar24;
      uVar24 = puVar23[0xb];
      puVar20[10] = puVar23[10];
      puVar20[0xb] = uVar24;
      uVar24 = puVar23[0xd];
      puVar20[0xc] = puVar23[0xc];
      puVar20[0xd] = uVar24;
      puVar21 = puVar20 + 0x10;
      uVar24 = puVar23[0xf];
      puVar20[0xe] = puVar23[0xe];
      puVar20[0xf] = uVar24;
      puVar23 = puVar23 + 0x10;
      lVar16 = lVar16 + -1;
      puVar20 = puVar21;
    } while (lVar16 != 0);
  }
  uVar24 = puVar23[1];
  *puVar21 = *puVar23;
  puVar21[1] = uVar24;
  uVar24 = puVar23[3];
  puVar21[2] = puVar23[2];
  puVar21[3] = uVar24;
  uVar37 = *(undefined4 *)((longlong)puVar23 + 0x24);
  uVar4 = *(undefined4 *)(puVar23 + 5);
  uVar5 = *(undefined4 *)((longlong)puVar23 + 0x2c);
  *(undefined4 *)(puVar21 + 4) = *(undefined4 *)(puVar23 + 4);
  *(undefined4 *)((longlong)puVar21 + 0x24) = uVar37;
  *(undefined4 *)(puVar21 + 5) = uVar4;
  *(undefined4 *)((longlong)puVar21 + 0x2c) = uVar5;
  uVar37 = *(undefined4 *)((longlong)puVar23 + 0x34);
  uVar4 = *(undefined4 *)(puVar23 + 7);
  uVar5 = *(undefined4 *)((longlong)puVar23 + 0x3c);
  iVar34 = *(int *)(param_1 + 4);
  *(undefined4 *)(puVar21 + 6) = *(undefined4 *)(puVar23 + 6);
  *(undefined4 *)((longlong)puVar21 + 0x34) = uVar37;
  *(undefined4 *)(puVar21 + 7) = uVar4;
  *(undefined4 *)((longlong)puVar21 + 0x3c) = uVar5;
  uVar37 = FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar34 != 0);
  if ((puVar6 != (uint *)0x0) && (_DAT_143b94ab8 != 0)) {
    FUN_140014da0(uVar37,*puVar6);
    FUN_140015180(0x143b94af8,puVar6);
  }
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_508);
  return;
}

