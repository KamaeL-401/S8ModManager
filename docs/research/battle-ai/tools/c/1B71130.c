
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b71130(longlong param_1)

{
  int iVar1;
  longlong *plVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  char cVar14;
  longlong lVar15;
  undefined8 uVar16;
  undefined8 *puVar17;
  longlong lVar18;
  undefined8 *puVar19;
  undefined8 uVar20;
  undefined1 *puVar21;
  undefined4 uVar22;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  uint uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  lVar15 = _DAT_142e98bc8;
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  uStack_258 = 100000;
  auStack_254[0] = 0;
  uStack_24 = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  if ((((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
       (cVar14 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar14 != '\0')) &&
      (plVar2 = *(longlong **)(*(longlong *)(lVar15 + 0xe0) + 0x18), plVar2 != (longlong *)0x0)) &&
     (cVar14 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar14 != '\0')) {
    uStack_24 = (uint)((char)plVar2[1] == '\x1c');
  }
  FUN_141720240(&DAT_142c64650);
  plVar2 = *(longlong **)(lVar15 + 0xe0);
  if ((plVar2 == (longlong *)0x0) || (cVar14 = (**(code **)(*plVar2 + 0x48))(), cVar14 == '\0')) {
    lVar15 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar15 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13f +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar15 = FUN_141b44e40(0x235b);
  }
  puVar21 = (undefined1 *)0x142c65d98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar21 = 0;
    puVar21 = puVar21 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar22 = FUN_140014c70();
    FUN_140014510(uVar22,0x142c65d98,0x1fe,lVar15);
  }
  uVar20 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar20 = 0x30d6e;
  }
  lVar15 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar20);
  puVar21 = (undefined1 *)0x142c65f98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar21 = 0;
    puVar21 = puVar21 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar22 = FUN_140014c70();
    FUN_140014510(uVar22,0x142c65f98,0x1fe,lVar15);
  }
  uVar20 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e0b);
  uVar16 = FUN_140014c70();
  FUN_140014c50(uVar16,auStack_254,0x2000,uVar20);
  lVar15 = 4;
  puVar12 = auStack_498;
  puVar13 = (undefined8 *)&uStack_258;
  do {
    puVar19 = puVar13;
    puVar17 = puVar12;
    uVar20 = puVar19[1];
    uVar16 = puVar19[2];
    uVar10 = puVar19[3];
    *puVar17 = *puVar19;
    puVar17[1] = uVar20;
    uVar20 = puVar19[4];
    uVar11 = puVar19[5];
    puVar17[2] = uVar16;
    puVar17[3] = uVar10;
    uVar16 = puVar19[6];
    uVar10 = puVar19[7];
    puVar17[4] = uVar20;
    puVar17[5] = uVar11;
    uVar20 = puVar19[8];
    uVar11 = puVar19[9];
    puVar17[6] = uVar16;
    puVar17[7] = uVar10;
    uVar16 = puVar19[10];
    uVar10 = puVar19[0xb];
    puVar17[8] = uVar20;
    puVar17[9] = uVar11;
    uVar20 = puVar19[0xc];
    uVar11 = puVar19[0xd];
    puVar17[10] = uVar16;
    puVar17[0xb] = uVar10;
    uVar16 = puVar19[0xe];
    uVar10 = puVar19[0xf];
    puVar17[0xc] = uVar20;
    puVar17[0xd] = uVar11;
    puVar17[0xe] = uVar16;
    puVar17[0xf] = uVar10;
    lVar15 = lVar15 + -1;
    puVar12 = puVar17 + 0x10;
    puVar13 = puVar19 + 0x10;
  } while (lVar15 != 0);
  uVar20 = puVar19[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar16 = puVar19[0x12];
  uVar10 = puVar19[0x13];
  puVar17[0x10] = puVar19[0x10];
  puVar17[0x11] = uVar20;
  uVar22 = *(undefined4 *)(puVar19 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar19 + 0xa4);
  uVar4 = *(undefined4 *)(puVar19 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar19 + 0xac);
  puVar17[0x12] = uVar16;
  puVar17[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar19 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar19 + 0xb4);
  uVar8 = *(undefined4 *)(puVar19 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar19 + 0xbc);
  *(undefined4 *)(puVar17 + 0x14) = uVar22;
  *(undefined4 *)((longlong)puVar17 + 0xa4) = uVar3;
  *(undefined4 *)(puVar17 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar17 + 0xac) = uVar5;
  *(undefined4 *)(puVar17 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar17 + 0xb4) = uVar7;
  *(undefined4 *)(puVar17 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar17 + 0xbc) = uVar9;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar1 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

