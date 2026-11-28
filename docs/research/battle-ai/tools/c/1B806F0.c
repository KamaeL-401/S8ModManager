
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b806f0(longlong param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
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
  undefined8 *puVar15;
  char cVar16;
  longlong lVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  undefined8 *puVar21;
  longlong *plVar22;
  undefined8 uVar23;
  int iVar24;
  longlong *plVar25;
  undefined1 *puVar26;
  undefined4 uVar27;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  uint uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  plVar22 = (longlong *)0x0;
  auStack_254[0] = 0;
  uVar1 = *(ushort *)(param_1 + 8);
  uStack_24 = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  uStack_258 = 0x73;
  plVar25 = plVar22;
  if ((ushort)(uVar1 - 1) < 300) {
    if (300 < (ulonglong)uVar1) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x583038 + (ulonglong)uVar1 * 8);
  }
  if (*(char *)((longlong)plVar25 + 100) == '\0') {
    plVar22 = (longlong *)0x1;
  }
  else if (*(char *)((longlong)plVar25 + 0x61) != '\0') {
    iVar2 = *(int *)(param_1 + 0xc);
    iVar3 = *(int *)(param_1 + 0x10);
    iVar24 = (((uint)*(ushort *)(_DAT_142e98bc8 + 0x72d0) -
              (*(uint *)((longlong)plVar25 + 0x6e) & 0xffff)) * 0xc -
             (*(uint *)((longlong)plVar25 + 0x6e) >> 0x10 & 0xff)) +
             (uint)*(byte *)(_DAT_142e98bc8 + 0x72d2);
    if (iVar2 == 0) {
      uStack_24 = (uint)(iVar24 < iVar3);
    }
    else if (iVar2 == 1) {
      uStack_24 = (uint)(iVar24 <= iVar3);
    }
    else if (iVar2 == 2) {
      uStack_24 = (uint)(iVar24 == iVar3);
    }
    else if (iVar2 == 3) {
      uStack_24 = (uint)(iVar3 <= iVar24);
    }
    else if (iVar2 == 4) {
      uStack_24 = (uint)(iVar3 < iVar24);
    }
    FUN_141720240(&DAT_142c64650);
    cVar16 = (**(code **)(*plVar25 + 0x48))(plVar25);
    if (cVar16 == '\0') {
      lVar17 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar17 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x136 + _DAT_142c643a0 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
      }
    }
    else {
      lVar17 = func_0x00014170d800(plVar25);
    }
    puVar26 = (undefined1 *)0x142c65d98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar27 = FUN_140014c70();
      FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar17);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
    lVar17 = FUN_141b4c180(*(undefined4 *)(param_1 + 0xc));
    puVar26 = (undefined1 *)0x142c65f98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar27 = FUN_140014c70();
      FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar17);
    }
    _DAT_142c65d74 = iVar24;
    cVar16 = FUN_141b4be90();
    if ((cVar16 == '\0') || (*(int *)(param_1 + 0xc) != 3)) {
      cVar16 = FUN_141b4be90();
      if ((cVar16 == '\0') || (uVar23 = 0x30e1b, *(int *)(param_1 + 0xc) != 1)) {
        uVar23 = 0x30e19;
      }
    }
    else {
      uVar23 = 0x30e1a;
    }
    uVar23 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
    uVar18 = FUN_140014c70();
    FUN_140014c50(uVar18,auStack_254,0x2000,uVar23);
    lVar17 = 4;
    puVar14 = auStack_498;
    puVar15 = (undefined8 *)&uStack_258;
    do {
      puVar21 = puVar15;
      puVar19 = puVar14;
      uVar23 = puVar21[1];
      uVar18 = puVar21[2];
      uVar12 = puVar21[3];
      *puVar19 = *puVar21;
      puVar19[1] = uVar23;
      uVar23 = puVar21[4];
      uVar13 = puVar21[5];
      puVar19[2] = uVar18;
      puVar19[3] = uVar12;
      uVar18 = puVar21[6];
      uVar12 = puVar21[7];
      puVar19[4] = uVar23;
      puVar19[5] = uVar13;
      uVar23 = puVar21[8];
      uVar13 = puVar21[9];
      puVar19[6] = uVar18;
      puVar19[7] = uVar12;
      uVar18 = puVar21[10];
      uVar12 = puVar21[0xb];
      puVar19[8] = uVar23;
      puVar19[9] = uVar13;
      uVar23 = puVar21[0xc];
      uVar13 = puVar21[0xd];
      puVar19[10] = uVar18;
      puVar19[0xb] = uVar12;
      uVar18 = puVar21[0xe];
      uVar12 = puVar21[0xf];
      puVar19[0xc] = uVar23;
      puVar19[0xd] = uVar13;
      puVar19[0xe] = uVar18;
      puVar19[0xf] = uVar12;
      lVar17 = lVar17 + -1;
      puVar14 = puVar19 + 0x10;
      puVar15 = puVar21 + 0x10;
    } while (lVar17 != 0);
    uVar23 = puVar21[0x11];
    iVar2 = *(int *)(param_1 + 4);
    uVar18 = puVar21[0x12];
    uVar12 = puVar21[0x13];
    puVar19[0x10] = puVar21[0x10];
    puVar19[0x11] = uVar23;
    uVar27 = *(undefined4 *)(puVar21 + 0x14);
    uVar5 = *(undefined4 *)((longlong)puVar21 + 0xa4);
    uVar6 = *(undefined4 *)(puVar21 + 0x15);
    uVar7 = *(undefined4 *)((longlong)puVar21 + 0xac);
    puVar19[0x12] = uVar18;
    puVar19[0x13] = uVar12;
    uVar8 = *(undefined4 *)(puVar21 + 0x16);
    uVar9 = *(undefined4 *)((longlong)puVar21 + 0xb4);
    uVar10 = *(undefined4 *)(puVar21 + 0x17);
    uVar11 = *(undefined4 *)((longlong)puVar21 + 0xbc);
    *(undefined4 *)(puVar19 + 0x14) = uVar27;
    *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar5;
    *(undefined4 *)(puVar19 + 0x15) = uVar6;
    *(undefined4 *)((longlong)puVar19 + 0xac) = uVar7;
    *(undefined4 *)(puVar19 + 0x16) = uVar8;
    *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar9;
    *(undefined4 *)(puVar19 + 0x17) = uVar10;
    *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar11;
    FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar2 != 0);
    plVar22 = (longlong *)(ulonglong)uStack_24;
  }
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8,plVar22);
  return;
}

