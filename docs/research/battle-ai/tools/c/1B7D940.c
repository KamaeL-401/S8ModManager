
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b7d940(longlong param_1)

{
  ushort uVar1;
  int iVar2;
  undefined8 *puVar3;
  code *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  char cVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  longlong lVar19;
  undefined8 *puVar20;
  undefined8 uVar21;
  longlong lVar22;
  longlong *plVar23;
  undefined1 *puVar24;
  ushort uVar25;
  undefined4 uVar26;
  undefined1 auStack_4d8 [32];
  ushort auStack_4b8 [8];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  lVar22 = 0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uVar25 = *(short *)(param_1 + 8) + 0x1f5;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  if ((ushort)(*(short *)(param_1 + 8) + 500U) < 0x4b0) {
    if (0x4b0 < (ulonglong)uVar25) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar25 * 8);
    if ((plVar23 != (longlong *)0x0) &&
       (cVar15 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar15 != '\0')) {
      if (*(int *)(param_1 + 0xc) == 0) {
        uStack_34 = (uint)*(byte *)((longlong)plVar23 + 0xfc);
      }
      else {
        uStack_34 = (uint)*(byte *)((longlong)plVar23 + 0xfd);
      }
    }
  }
  else {
    plVar23 = (longlong *)0x0;
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar23 == (longlong *)0x0) ||
     (cVar15 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar15 == '\0')) {
    lVar16 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x135 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar16 = func_0x0001417101f0(plVar23);
  }
  puVar24 = (undefined1 *)0x142c65d98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar16);
  }
  uVar21 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar21 = 0x30d6e;
  }
  lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  puVar24 = (undefined1 *)0x142c65f98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65f98,0x1fe,lVar16);
  }
  if ((_DAT_142e99c98 == 0) || (cVar15 = *(char *)(_DAT_142e99c98 + 0x188), cVar15 == -1)) {
    cVar15 = FUN_1416ac280();
  }
  if ((cVar15 != '\x01') || (uVar21 = 0x30e8f, *(int *)(param_1 + 4) == 0)) {
    uVar21 = 0x30e8e;
  }
  uVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_264,0x2000,uVar21);
  lVar16 = 4;
  puVar3 = auStack_4a8;
  puVar14 = (undefined8 *)&uStack_268;
  do {
    puVar20 = puVar14;
    puVar18 = puVar3;
    uVar21 = puVar20[1];
    uVar17 = puVar20[2];
    uVar12 = puVar20[3];
    *puVar18 = *puVar20;
    puVar18[1] = uVar21;
    uVar21 = puVar20[4];
    uVar13 = puVar20[5];
    puVar18[2] = uVar17;
    puVar18[3] = uVar12;
    uVar17 = puVar20[6];
    uVar12 = puVar20[7];
    puVar18[4] = uVar21;
    puVar18[5] = uVar13;
    uVar21 = puVar20[8];
    uVar13 = puVar20[9];
    puVar18[6] = uVar17;
    puVar18[7] = uVar12;
    uVar17 = puVar20[10];
    uVar12 = puVar20[0xb];
    puVar18[8] = uVar21;
    puVar18[9] = uVar13;
    uVar21 = puVar20[0xc];
    uVar13 = puVar20[0xd];
    puVar18[10] = uVar17;
    puVar18[0xb] = uVar12;
    uVar17 = puVar20[0xe];
    uVar12 = puVar20[0xf];
    puVar18[0xc] = uVar21;
    puVar18[0xd] = uVar13;
    puVar18[0xe] = uVar17;
    puVar18[0xf] = uVar12;
    lVar16 = lVar16 + -1;
    puVar3 = puVar18 + 0x10;
    puVar14 = puVar20 + 0x10;
  } while (lVar16 != 0);
  uVar21 = puVar20[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar17 = puVar20[0x12];
  uVar12 = puVar20[0x13];
  puVar18[0x10] = puVar20[0x10];
  puVar18[0x11] = uVar21;
  uVar26 = *(undefined4 *)(puVar20 + 0x14);
  uVar5 = *(undefined4 *)((longlong)puVar20 + 0xa4);
  uVar6 = *(undefined4 *)(puVar20 + 0x15);
  uVar7 = *(undefined4 *)((longlong)puVar20 + 0xac);
  puVar18[0x12] = uVar17;
  puVar18[0x13] = uVar12;
  uVar8 = *(undefined4 *)(puVar20 + 0x16);
  uVar9 = *(undefined4 *)((longlong)puVar20 + 0xb4);
  uVar10 = *(undefined4 *)(puVar20 + 0x17);
  uVar11 = *(undefined4 *)((longlong)puVar20 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar26;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar5;
  *(undefined4 *)(puVar18 + 0x15) = uVar6;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar7;
  *(undefined4 *)(puVar18 + 0x16) = uVar8;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar9;
  *(undefined4 *)(puVar18 + 0x17) = uVar10;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar11;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar2 != 0);
  if (*(int *)(param_1 + 4) != 0) {
    uVar1 = *(ushort *)(_DAT_142e9c960 + 0x3b0);
    if ((ushort)(uVar1 - 1) < 0x4b0) {
      if (0x4b0 < (ulonglong)uVar1) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      lVar22 = *(longlong *)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar1 * 8);
    }
    lVar16 = *(longlong *)(lVar22 + 0xd8);
    puVar3 = *(undefined8 **)(lVar16 + 8);
    auStack_4b8[0] = uVar25;
    uVar21 = FUN_140594760(uVar1,lVar16,puVar3,auStack_4b8);
    if (*(longlong *)(lVar22 + 0xe0) == 0xaaaaaaaaaaaaaa9) {
      FUN_141227b78(&UNK_142575aa0);
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    *(longlong *)(lVar22 + 0xe0) = *(longlong *)(lVar22 + 0xe0) + 1;
    *(undefined8 *)(lVar16 + 8) = uVar21;
    *puVar3 = uVar21;
  }
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

