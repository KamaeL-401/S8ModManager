
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b7fe40(longlong param_1)

{
  int iVar1;
  int iVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  char cVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  longlong lVar19;
  undefined8 *puVar20;
  longlong *plVar21;
  undefined8 uVar22;
  int iVar23;
  ulonglong uVar24;
  longlong *plVar25;
  undefined1 *puVar26;
  undefined4 uVar27;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  undefined4 uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  plVar21 = (longlong *)0x0;
  auStack_254[0] = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  uStack_258 = 0x78;
  plVar25 = plVar21;
  if ((ushort)(*(short *)(param_1 + 8) + 500U) < 0x4b0) {
    uVar24 = (ulonglong)(ushort)(*(short *)(param_1 + 8) + 0x1f5);
    if (0x4b0 < uVar24) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + uVar24 * 8);
  }
  if (*(char *)((longlong)plVar25 + 0xf9) == '\0') {
    iVar23 = 0;
  }
  else {
    iVar1 = *(int *)(param_1 + 0xc);
    iVar2 = *(int *)(param_1 + 0x10);
    iVar23 = ((uint)*(byte *)(_DAT_142e98bc8 + 0x72d2) +
             ((uint)*(ushort *)(_DAT_142e98bc8 + 0x72d0) - (*(uint *)(plVar25 + 0x20) & 0xffff)) *
             0xc) - (*(uint *)(plVar25 + 0x20) >> 0x10 & 0xff);
    if (iVar1 == 0) {
      plVar21 = (longlong *)(ulonglong)(iVar23 < iVar2);
    }
    else if (iVar1 == 1) {
      plVar21 = (longlong *)(ulonglong)(iVar23 <= iVar2);
    }
    else if (iVar1 == 2) {
      plVar21 = (longlong *)(ulonglong)(iVar23 == iVar2);
    }
    else if (iVar1 == 3) {
      plVar21 = (longlong *)(ulonglong)(iVar2 <= iVar23);
    }
    else if (iVar1 == 4) {
      plVar21 = (longlong *)(ulonglong)(iVar2 < iVar23);
    }
  }
  uStack_24 = SUB84(plVar21,0);
  FUN_141720240(&DAT_142c64650);
  cVar15 = (**(code **)(*plVar25 + 0x48))(plVar25);
  if (cVar15 == '\0') {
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
    lVar16 = func_0x0001417101f0(plVar25);
  }
  puVar26 = (undefined1 *)0x142c65d98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar16);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
  lVar16 = FUN_141b4c180(*(undefined4 *)(param_1 + 0xc));
  puVar26 = (undefined1 *)0x142c65f98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar16);
  }
  _DAT_142c65d74 = iVar23;
  cVar15 = FUN_141b4be90();
  if ((cVar15 == '\0') || (*(int *)(param_1 + 0xc) != 3)) {
    cVar15 = FUN_141b4be90();
    if ((cVar15 == '\0') || (uVar22 = 0x30dd2, *(int *)(param_1 + 0xc) != 1)) {
      uVar22 = 0x30dd0;
    }
  }
  else {
    uVar22 = 0x30dd1;
  }
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_254,0x2000,uVar22);
  lVar16 = 4;
  puVar13 = auStack_498;
  puVar14 = (undefined8 *)&uStack_258;
  do {
    puVar20 = puVar14;
    puVar18 = puVar13;
    uVar22 = puVar20[1];
    uVar17 = puVar20[2];
    uVar11 = puVar20[3];
    *puVar18 = *puVar20;
    puVar18[1] = uVar22;
    uVar22 = puVar20[4];
    uVar12 = puVar20[5];
    puVar18[2] = uVar17;
    puVar18[3] = uVar11;
    uVar17 = puVar20[6];
    uVar11 = puVar20[7];
    puVar18[4] = uVar22;
    puVar18[5] = uVar12;
    uVar22 = puVar20[8];
    uVar12 = puVar20[9];
    puVar18[6] = uVar17;
    puVar18[7] = uVar11;
    uVar17 = puVar20[10];
    uVar11 = puVar20[0xb];
    puVar18[8] = uVar22;
    puVar18[9] = uVar12;
    uVar22 = puVar20[0xc];
    uVar12 = puVar20[0xd];
    puVar18[10] = uVar17;
    puVar18[0xb] = uVar11;
    uVar17 = puVar20[0xe];
    uVar11 = puVar20[0xf];
    puVar18[0xc] = uVar22;
    puVar18[0xd] = uVar12;
    puVar18[0xe] = uVar17;
    puVar18[0xf] = uVar11;
    lVar16 = lVar16 + -1;
    puVar13 = puVar18 + 0x10;
    puVar14 = puVar20 + 0x10;
  } while (lVar16 != 0);
  uVar22 = puVar20[0x11];
  iVar23 = *(int *)(param_1 + 4);
  uVar17 = puVar20[0x12];
  uVar11 = puVar20[0x13];
  puVar18[0x10] = puVar20[0x10];
  puVar18[0x11] = uVar22;
  uVar27 = *(undefined4 *)(puVar20 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar20 + 0xa4);
  uVar5 = *(undefined4 *)(puVar20 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar20 + 0xac);
  puVar18[0x12] = uVar17;
  puVar18[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar20 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar20 + 0xb4);
  uVar9 = *(undefined4 *)(puVar20 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar20 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar27;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar4;
  *(undefined4 *)(puVar18 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar6;
  *(undefined4 *)(puVar18 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar8;
  *(undefined4 *)(puVar18 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar23 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

