
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5a060(longlong param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  char cVar13;
  longlong lVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 *puVar17;
  longlong lVar18;
  undefined8 *puVar19;
  longlong lVar20;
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
  
  lVar20 = _DAT_142e98bc8;
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  uStack_258 = 100000;
  auStack_254[0] = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
     (cVar13 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar13 != '\0')) {
    uStack_24 = (uint)(*(uint *)(param_1 + 8) <= (uint)*(ushort *)(lVar20 + 0x5c8e));
    FUN_141720240(&DAT_142c64650);
    lVar14 = FUN_141b44e40(0x235b);
    puVar21 = (undefined1 *)0x142c65d98;
    for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
      *puVar21 = 0;
      puVar21 = puVar21 + 1;
    }
    if (lVar14 != 0) {
      FUN_140014c70();
      uVar22 = FUN_140014c70();
      FUN_140014510(uVar22,0x142c65d98,0x1fe,lVar14);
    }
    lVar14 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar14 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x8c3 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    puVar21 = (undefined1 *)0x142c65f98;
    for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
      *puVar21 = 0;
      puVar21 = puVar21 + 1;
    }
    if (lVar14 != 0) {
      FUN_140014c70();
      uVar22 = FUN_140014c70();
      FUN_140014510(uVar22,0x142c65f98,0x1fe,lVar14);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 8);
    _DAT_142c65d74 = (uint)*(ushort *)(lVar20 + 0x5c8e);
    uVar15 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e5b);
    uVar16 = FUN_140014c70();
    FUN_140014c50(uVar16,auStack_254,0x2000,uVar15);
    lVar20 = 4;
    puVar11 = (undefined8 *)&uStack_258;
    puVar12 = auStack_498;
    do {
      puVar19 = puVar12;
      puVar17 = puVar11;
      uVar15 = puVar17[1];
      uVar16 = puVar17[2];
      uVar9 = puVar17[3];
      *puVar19 = *puVar17;
      puVar19[1] = uVar15;
      uVar15 = puVar17[4];
      uVar10 = puVar17[5];
      puVar19[2] = uVar16;
      puVar19[3] = uVar9;
      uVar16 = puVar17[6];
      uVar9 = puVar17[7];
      puVar19[4] = uVar15;
      puVar19[5] = uVar10;
      uVar15 = puVar17[8];
      uVar10 = puVar17[9];
      puVar19[6] = uVar16;
      puVar19[7] = uVar9;
      uVar16 = puVar17[10];
      uVar9 = puVar17[0xb];
      puVar19[8] = uVar15;
      puVar19[9] = uVar10;
      uVar15 = puVar17[0xc];
      uVar10 = puVar17[0xd];
      puVar19[10] = uVar16;
      puVar19[0xb] = uVar9;
      uVar16 = puVar17[0xe];
      uVar9 = puVar17[0xf];
      puVar19[0xc] = uVar15;
      puVar19[0xd] = uVar10;
      puVar19[0xe] = uVar16;
      puVar19[0xf] = uVar9;
      lVar20 = lVar20 + -1;
      puVar11 = puVar17 + 0x10;
      puVar12 = puVar19 + 0x10;
    } while (lVar20 != 0);
    uVar15 = puVar17[0x11];
    iVar1 = *(int *)(param_1 + 4);
    uVar16 = puVar17[0x12];
    uVar9 = puVar17[0x13];
    puVar19[0x10] = puVar17[0x10];
    puVar19[0x11] = uVar15;
    uVar22 = *(undefined4 *)(puVar17 + 0x14);
    uVar2 = *(undefined4 *)((longlong)puVar17 + 0xa4);
    uVar3 = *(undefined4 *)(puVar17 + 0x15);
    uVar4 = *(undefined4 *)((longlong)puVar17 + 0xac);
    puVar19[0x12] = uVar16;
    puVar19[0x13] = uVar9;
    uVar5 = *(undefined4 *)(puVar17 + 0x16);
    uVar6 = *(undefined4 *)((longlong)puVar17 + 0xb4);
    uVar7 = *(undefined4 *)(puVar17 + 0x17);
    uVar8 = *(undefined4 *)((longlong)puVar17 + 0xbc);
    *(undefined4 *)(puVar19 + 0x14) = uVar22;
    *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar2;
    *(undefined4 *)(puVar19 + 0x15) = uVar3;
    *(undefined4 *)((longlong)puVar19 + 0xac) = uVar4;
    *(undefined4 *)(puVar19 + 0x16) = uVar5;
    *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar6;
    *(undefined4 *)(puVar19 + 0x17) = uVar7;
    *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar8;
    FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar1 != 0);
  }
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

