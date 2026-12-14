
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc6b20(undefined8 param_1,longlong *param_2)

{
  short sVar1;
  code *pcVar2;
  longlong *plVar3;
  longlong *plVar4;
  short *psVar5;
  char cVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  short *psVar10;
  undefined8 uVar11;
  longlong lVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  undefined8 unaff_RBX;
  ulonglong uVar15;
  undefined8 unaff_RBP;
  undefined1 *puVar16;
  undefined8 uStackX_10;
  undefined1 auStackX_18 [8];
  undefined4 auStackX_20 [2];
  undefined8 uStack_20;
  
  uStack_20 = 0x141bc6b2f;
  lVar7 = FUN_141229490();
  lVar7 = -lVar7;
  *(undefined8 *)((longlong)&uStackX_10 + lVar7) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002508 + lVar7) = unaff_RBX;
  *(undefined8 *)(&stack0x00002518 + lVar7) = unaff_RBP;
  *(ulonglong *)(&stack0x000024d8 + lVar7) =
       _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffe8 + lVar7);
  if (param_2 == (longlong *)0x0) goto LAB_141bc6eb2;
  pcVar2 = *(code **)(*param_2 + 0x48);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6b72;
  cVar6 = (*pcVar2)(param_2);
  if (cVar6 == '\0') goto LAB_141bc6eb2;
  plVar3 = (longlong *)param_2[0x11];
  plVar4 = (longlong *)param_2[0x12];
  if (plVar3 == (longlong *)0x0) goto LAB_141bc6eb2;
  pcVar2 = *(code **)(*plVar3 + 0x48);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6b9a;
  cVar6 = (*pcVar2)(plVar3);
  if ((cVar6 == '\0') || (plVar4 == (longlong *)0x0)) goto LAB_141bc6eb2;
  pcVar2 = *(code **)(*plVar4 + 0x48);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6bb4;
  cVar6 = (*pcVar2)(plVar4);
  if (cVar6 == '\0') goto LAB_141bc6eb2;
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6bd1;
  FUN_14124e4c0(&stack0x000020d8 + lVar7,0,0x200);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6be6;
  FUN_14124e4c0(&stack0x000022d8 + lVar7,0,0x200);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6bf2;
  FUN_141720240(&DAT_142c64650);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6bfa;
  lVar8 = FUN_141b435f0(plVar3);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6c05;
  lVar9 = FUN_141b45160(param_2);
  puVar16 = (undefined1 *)0x142c65d98;
  for (lVar12 = 0x200; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  if (lVar9 != 0) {
    *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6c22;
    FUN_140014c70();
    *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6c27;
    FUN_140014c70();
    *(undefined1 **)((longlong)&uStack_20 + lVar7) = &LAB_141bc6c3c;
    FUN_140014510();
  }
  puVar16 = (undefined1 *)0x142c65f98;
  for (lVar9 = 0x200; lVar9 != 0; lVar9 = lVar9 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  if (lVar8 != 0) {
    *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6c56;
    FUN_140014c70();
    *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6c5b;
    FUN_140014c70();
    *(undefined1 **)((longlong)&uStack_20 + lVar7) = &LAB_141bc6c70;
    FUN_140014510();
  }
  puVar16 = (undefined1 *)0x142c66198;
  for (lVar8 = 0x200; lVar8 != 0; lVar8 = lVar8 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  puVar16 = (undefined1 *)0x142c66398;
  for (lVar8 = 0x200; lVar8 != 0; lVar8 = lVar8 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  puVar16 = (undefined1 *)0x142c66598;
  for (lVar8 = 0x200; lVar8 != 0; lVar8 = lVar8 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  pcVar2 = *(code **)(_DAT_142c64650 + 8);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6cb2;
  psVar10 = (short *)(*pcVar2)(&DAT_142c64650,0x35c49);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6cba;
  FUN_140014c70();
  uVar15 = 0;
  uVar13 = 0;
  uVar14 = uVar15;
  if (psVar10 != (short *)0x0) {
    sVar1 = *psVar10;
    psVar5 = psVar10;
    while (uVar14 = uVar13, sVar1 != 0) {
      psVar5 = psVar5 + 1;
      uVar13 = (ulonglong)((int)uVar13 + 1);
      sVar1 = *psVar5;
    }
  }
  uVar14 = uVar14 + 1;
  if (uVar14 < 0x100) {
    if (uVar14 != 0) goto LAB_141bc6cf3;
  }
  else {
    uVar14 = 0xff;
LAB_141bc6cf3:
    lVar8 = lVar7 - (longlong)psVar10;
    uVar13 = uVar15;
    do {
      *(short *)(&stack0x000020d8 + lVar8 + (longlong)psVar10) = *psVar10;
      psVar10 = psVar10 + 1;
      uVar13 = (ulonglong)((int)uVar13 + 1);
    } while (uVar13 < uVar14);
  }
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6d1d;
  lVar8 = FUN_141b435f0(plVar4);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6d28;
  lVar9 = FUN_141b45160(param_2);
  puVar16 = (undefined1 *)0x142c65d98;
  for (lVar12 = 0x200; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  if (lVar9 != 0) {
    *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6d45;
    FUN_140014c70();
    *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6d4a;
    FUN_140014c70();
    *(undefined1 **)((longlong)&uStack_20 + lVar7) = &LAB_141bc6d5f;
    FUN_140014510();
  }
  puVar16 = (undefined1 *)0x142c65f98;
  for (lVar9 = 0x200; lVar9 != 0; lVar9 = lVar9 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  if (lVar8 != 0) {
    *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6d79;
    FUN_140014c70();
    *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6d7e;
    FUN_140014c70();
    *(undefined1 **)((longlong)&uStack_20 + lVar7) = &LAB_141bc6d93;
    FUN_140014510();
  }
  puVar16 = (undefined1 *)0x142c66198;
  for (lVar8 = 0x200; lVar8 != 0; lVar8 = lVar8 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  puVar16 = (undefined1 *)0x142c66398;
  for (lVar8 = 0x200; lVar8 != 0; lVar8 = lVar8 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  puVar16 = (undefined1 *)0x142c66598;
  for (lVar8 = 0x200; lVar8 != 0; lVar8 = lVar8 + -1) {
    *puVar16 = 0;
    puVar16 = puVar16 + 1;
  }
  pcVar2 = *(code **)(_DAT_142c64650 + 8);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6dd5;
  uVar11 = (*pcVar2)(&DAT_142c64650,0x35c49);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6deb;
  FUN_1417204c0(&stack0x000022d8 + lVar7,uVar11,0xff);
  *(undefined1 **)(&stack0x000020b8 + lVar7) = &stack0x000020d8 + lVar7;
  *(undefined1 **)(&stack0x000020c0 + lVar7) = &stack0x000022d8 + lVar7;
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6e1c;
  uVar11 = FUN_1417daf60(0x142c64398,0x338);
  *(undefined8 *)(&stack0x000020c8 + lVar7) = uVar11;
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6e2e;
  FUN_140583360(auStackX_18 + lVar7);
  *(undefined4 *)((longlong)auStackX_20 + lVar7) = 3;
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6e48;
  psVar10 = (short *)FUN_1417daf60(0x142c64398,0xd51);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6e50;
  FUN_140014c70();
  if (psVar10 != (short *)0x0) {
    sVar1 = *psVar10;
    psVar5 = psVar10;
    while (sVar1 != 0) {
      psVar5 = psVar5 + 1;
      uVar15 = (ulonglong)((int)uVar15 + 1);
      sVar1 = *psVar5;
    }
  }
  uVar13 = 0xfff;
  if (uVar15 < 0xfff) {
    uVar13 = uVar15;
  }
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6e88;
  FUN_1417204c0(&stack0x00000030 + lVar7,psVar10,uVar13);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6e9a;
  FUN_140596db0(&stack0x000020b8 + lVar7,auStackX_18 + lVar7);
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6ea9;
  FUN_140583420(&stack0x00002048 + lVar7);
LAB_141bc6eb2:
  *(undefined8 *)((longlong)&uStack_20 + lVar7) = 0x141bc6ec2;
  FUN_1412286e0(*(ulonglong *)(&stack0x000024d8 + lVar7) ^
                (ulonglong)(&stack0xffffffffffffffe8 + lVar7));
  return;
}

