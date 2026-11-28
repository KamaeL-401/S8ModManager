
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b7c9f0(longlong param_1)

{
  int iVar1;
  code *pcVar2;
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
  ushort uVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  byte bVar19;
  longlong lVar20;
  undefined8 *puVar21;
  undefined8 uVar22;
  undefined1 *puVar23;
  undefined4 uVar24;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  uint uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  lVar16 = 0;
  uStack_258 = 100000;
  bVar19 = *(byte *)(param_1 + 8);
  auStack_254[0] = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  lVar20 = _DAT_142e98bc8 + 0x1ebde8;
  if (*(char *)(_DAT_142e98bc8 + 0x1ebdf8) == '\0') {
    lVar20 = lVar16;
  }
  uStack_24 = 0;
  if ((byte)(bVar19 - 1) < 100) {
    if (100 < (ulonglong)bVar19) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    lVar16 = *(longlong *)(_DAT_142e98bc8 + 0x58a670 + (ulonglong)bVar19 * 8);
  }
  if ((lVar20 != 0) && (lVar16 != 0)) {
    if ((*(longlong **)(lVar20 + 8) == (longlong *)0x0) ||
       (cVar14 = (**(code **)(**(longlong **)(lVar20 + 8) + 0x48))(), cVar14 == '\0')) {
      bVar19 = 0;
    }
    else {
      bVar19 = *(byte *)(*(longlong *)(lVar20 + 8) + 8);
    }
    uStack_24 = (uint)((uint)bVar19 == *(uint *)(param_1 + 8));
  }
  FUN_141720240(&DAT_142c64650);
  uVar15 = *(short *)(lVar16 + 10) + 0x52d6;
  lVar16 = _DAT_142c0a268;
  if ((((uVar15 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) && (_DAT_142c64390 != 0))
     && (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
    lVar16 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar15 +
                       _DAT_142c64390 + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10)) +
             _DAT_142c64390 + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10);
  }
  puVar23 = (undefined1 *)0x142c65d98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar24 = FUN_140014c70();
    FUN_140014510(uVar24,0x142c65d98,0x1fe,lVar16);
  }
  uVar22 = 0x30d6b;
  if (*(int *)(param_1 + 4) != 0) {
    uVar22 = 0x30d6c;
  }
  lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  puVar23 = (undefined1 *)0x142c65f98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar24 = FUN_140014c70();
    FUN_140014510(uVar24,0x142c65f98,0x1fe,lVar16);
  }
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30edd);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_254,0x2000,uVar22);
  lVar16 = 4;
  puVar12 = auStack_498;
  puVar13 = (undefined8 *)&uStack_258;
  do {
    puVar21 = puVar13;
    puVar18 = puVar12;
    uVar22 = puVar21[1];
    uVar17 = puVar21[2];
    uVar10 = puVar21[3];
    *puVar18 = *puVar21;
    puVar18[1] = uVar22;
    uVar22 = puVar21[4];
    uVar11 = puVar21[5];
    puVar18[2] = uVar17;
    puVar18[3] = uVar10;
    uVar17 = puVar21[6];
    uVar10 = puVar21[7];
    puVar18[4] = uVar22;
    puVar18[5] = uVar11;
    uVar22 = puVar21[8];
    uVar11 = puVar21[9];
    puVar18[6] = uVar17;
    puVar18[7] = uVar10;
    uVar17 = puVar21[10];
    uVar10 = puVar21[0xb];
    puVar18[8] = uVar22;
    puVar18[9] = uVar11;
    uVar22 = puVar21[0xc];
    uVar11 = puVar21[0xd];
    puVar18[10] = uVar17;
    puVar18[0xb] = uVar10;
    uVar17 = puVar21[0xe];
    uVar10 = puVar21[0xf];
    puVar18[0xc] = uVar22;
    puVar18[0xd] = uVar11;
    puVar18[0xe] = uVar17;
    puVar18[0xf] = uVar10;
    lVar16 = lVar16 + -1;
    puVar12 = puVar18 + 0x10;
    puVar13 = puVar21 + 0x10;
  } while (lVar16 != 0);
  uVar22 = puVar21[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar17 = puVar21[0x12];
  uVar10 = puVar21[0x13];
  puVar18[0x10] = puVar21[0x10];
  puVar18[0x11] = uVar22;
  uVar24 = *(undefined4 *)(puVar21 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar4 = *(undefined4 *)(puVar21 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar21 + 0xac);
  puVar18[0x12] = uVar17;
  puVar18[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar21 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar8 = *(undefined4 *)(puVar21 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar24;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar3;
  *(undefined4 *)(puVar18 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar5;
  *(undefined4 *)(puVar18 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar7;
  *(undefined4 *)(puVar18 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar9;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar1 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

