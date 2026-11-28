
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b7f540(longlong param_1)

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
  ulonglong uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  undefined8 *puVar22;
  longlong *plVar23;
  int iVar24;
  longlong *plVar25;
  undefined1 *puVar26;
  undefined4 uVar27;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  undefined4 uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  undefined4 auStack_38 [6];
  ulonglong uStack_20;
  
  uStack_20 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  plVar23 = (longlong *)0x0;
  auStack_274[0] = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  uStack_278 = 0x7d;
  plVar25 = plVar23;
  if ((ushort)(*(short *)(param_1 + 8) + 500U) < 0x4b0) {
    uVar17 = (ulonglong)(ushort)(*(short *)(param_1 + 8) + 0x1f5);
    if (0x4b0 < uVar17) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + uVar17 * 8);
  }
  if (*(char *)((longlong)plVar25 + 0xfc) != '\0') {
    if (*(char *)((longlong)plVar25 + 0xf9) == '\0') {
      iVar24 = 0;
    }
    else {
      iVar1 = *(int *)(param_1 + 0x10);
      iVar2 = *(int *)(param_1 + 0xc);
      iVar24 = (((uint)*(ushort *)(_DAT_142e98bc8 + 0x72d0) - (*(uint *)(plVar25 + 0x20) & 0xffff))
                * 0xc - (*(uint *)(plVar25 + 0x20) >> 0x10 & 0xff)) +
               (uint)*(byte *)(_DAT_142e98bc8 + 0x72d2);
      if (iVar2 == 0) {
        plVar23 = (longlong *)(ulonglong)(iVar24 < iVar1);
      }
      else if (iVar2 == 1) {
        plVar23 = (longlong *)(ulonglong)(iVar24 <= iVar1);
      }
      else if (iVar2 == 2) {
        plVar23 = (longlong *)(ulonglong)(iVar24 == iVar1);
      }
      else if (iVar2 == 3) {
        plVar23 = (longlong *)(ulonglong)(iVar1 <= iVar24);
      }
      else if (iVar2 == 4) {
        plVar23 = (longlong *)(ulonglong)(iVar1 < iVar24);
      }
    }
    uStack_44 = SUB84(plVar23,0);
    FUN_141720240(&DAT_142c64650);
    cVar15 = (**(code **)(*plVar25 + 0x48))(plVar25);
    if (cVar15 == '\0') {
      lVar16 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar16 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x135 + _DAT_142c643a0 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
      }
    }
    else {
      lVar16 = func_0x0001417101f0(plVar25);
    }
    puVar26 = (undefined1 *)0x142c65d98;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar27 = FUN_140014c70();
      FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar16);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
    auStack_38[0] = 0x30d46;
    uVar17 = (ulonglong)*(uint *)(param_1 + 0xc);
    if (5 < *(uint *)(param_1 + 0xc)) {
      uVar17 = 5;
    }
    auStack_38[1] = 0x30d45;
    auStack_38[2] = 0x30d44;
    auStack_38[3] = 0x30d43;
    auStack_38[4] = 0x30d41;
    auStack_38[5] = 0x30d42;
    lVar16 = FUN_14171cec0(&DAT_142c64650,auStack_38[uVar17]);
    puVar26 = (undefined1 *)0x142c65f98;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar27 = FUN_140014c70();
      FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar16);
    }
    _DAT_142c65d74 = iVar24;
    uVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30dd0);
    uVar19 = FUN_140014c70();
    FUN_140014c50(uVar19,auStack_274,0x2000,uVar18);
    lVar16 = 4;
    puVar13 = auStack_4b8;
    puVar14 = (undefined8 *)&uStack_278;
    do {
      puVar22 = puVar14;
      puVar20 = puVar13;
      uVar18 = puVar22[1];
      uVar19 = puVar22[2];
      uVar11 = puVar22[3];
      *puVar20 = *puVar22;
      puVar20[1] = uVar18;
      uVar18 = puVar22[4];
      uVar12 = puVar22[5];
      puVar20[2] = uVar19;
      puVar20[3] = uVar11;
      uVar19 = puVar22[6];
      uVar11 = puVar22[7];
      puVar20[4] = uVar18;
      puVar20[5] = uVar12;
      uVar18 = puVar22[8];
      uVar12 = puVar22[9];
      puVar20[6] = uVar19;
      puVar20[7] = uVar11;
      uVar19 = puVar22[10];
      uVar11 = puVar22[0xb];
      puVar20[8] = uVar18;
      puVar20[9] = uVar12;
      uVar18 = puVar22[0xc];
      uVar12 = puVar22[0xd];
      puVar20[10] = uVar19;
      puVar20[0xb] = uVar11;
      uVar19 = puVar22[0xe];
      uVar11 = puVar22[0xf];
      puVar20[0xc] = uVar18;
      puVar20[0xd] = uVar12;
      puVar20[0xe] = uVar19;
      puVar20[0xf] = uVar11;
      lVar16 = lVar16 + -1;
      puVar13 = puVar20 + 0x10;
      puVar14 = puVar22 + 0x10;
    } while (lVar16 != 0);
    uVar18 = puVar22[0x11];
    iVar24 = *(int *)(param_1 + 4);
    uVar19 = puVar22[0x12];
    uVar11 = puVar22[0x13];
    puVar20[0x10] = puVar22[0x10];
    puVar20[0x11] = uVar18;
    uVar27 = *(undefined4 *)(puVar22 + 0x14);
    uVar4 = *(undefined4 *)((longlong)puVar22 + 0xa4);
    uVar5 = *(undefined4 *)(puVar22 + 0x15);
    uVar6 = *(undefined4 *)((longlong)puVar22 + 0xac);
    puVar20[0x12] = uVar19;
    puVar20[0x13] = uVar11;
    uVar7 = *(undefined4 *)(puVar22 + 0x16);
    uVar8 = *(undefined4 *)((longlong)puVar22 + 0xb4);
    uVar9 = *(undefined4 *)(puVar22 + 0x17);
    uVar10 = *(undefined4 *)((longlong)puVar22 + 0xbc);
    *(undefined4 *)(puVar20 + 0x14) = uVar27;
    *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar4;
    *(undefined4 *)(puVar20 + 0x15) = uVar5;
    *(undefined4 *)((longlong)puVar20 + 0xac) = uVar6;
    *(undefined4 *)(puVar20 + 0x16) = uVar7;
    *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar8;
    *(undefined4 *)(puVar20 + 0x17) = uVar9;
    *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar10;
    FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar24 != 0);
  }
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_4e8);
  return;
}

