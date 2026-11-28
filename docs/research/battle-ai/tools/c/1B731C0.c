
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b731c0(longlong param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  code *pcVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 *puVar15;
  undefined8 *puVar16;
  char cVar17;
  ushort uVar18;
  longlong lVar19;
  ulonglong uVar20;
  undefined8 uVar21;
  undefined8 *puVar22;
  longlong lVar23;
  longlong lVar24;
  undefined8 *puVar25;
  uint uVar26;
  undefined8 uVar27;
  longlong *plVar28;
  longlong *plVar29;
  undefined1 *puVar30;
  longlong *plVar31;
  longlong *plVar32;
  bool bVar33;
  undefined4 uVar34;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  undefined4 auStack_38 [6];
  ulonglong uStack_20;
  
  uStack_20 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  plVar29 = (longlong *)0x0;
  uStack_278 = 100000;
  auStack_274[0] = 0;
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  uVar18 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar28 = plVar29;
  if ((ushort)(uVar18 - 1) < 0x1450) {
    plVar28 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar18 * 8);
  }
  bVar1 = *(byte *)(param_1 + 0x10);
  plVar32 = plVar29;
  if ((byte)(bVar1 - 1) < 0x32) {
    if (0x32 < (ulonglong)bVar1) {
      FUN_140584f70();
      pcVar5 = (code *)swi(3);
      (*pcVar5)();
      return;
    }
    plVar32 = *(longlong **)(_DAT_142e98bc8 + 0x580ca0 + (ulonglong)bVar1 * 8);
  }
  if ((plVar28 != (longlong *)0x0) &&
     (cVar17 = (**(code **)(*plVar28 + 0x48))(plVar28), cVar17 != '\0')) {
    cVar17 = (**(code **)(*plVar28 + 0x48))(plVar28);
    plVar31 = plVar29;
    if (cVar17 != '\0') {
      plVar31 = (longlong *)plVar28[3];
    }
    if ((plVar31 != (longlong *)0x0) &&
       (cVar17 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar17 != '\0')) {
      plVar29 = (longlong *)plVar31[0x3b];
    }
    if ((plVar29 == (longlong *)0x0) ||
       (cVar17 = (**(code **)(*plVar29 + 0x48))(plVar29), cVar17 == '\0')) {
      iVar2 = *(int *)(param_1 + 0xc);
      iVar4 = *(int *)(param_1 + 0x10);
      if (iVar2 != 0) {
        if (iVar2 == 1) {
          uStack_44 = (uint)(iVar4 < 0x21);
        }
        else if (iVar2 == 2) {
          uStack_44 = (uint)(iVar4 == 0x20);
        }
        else if (iVar2 == 3) {
          uStack_44 = (uint)(0x1f < iVar4);
        }
        else if (iVar2 == 4) {
          uStack_44 = (uint)(0x20 < iVar4);
        }
        goto LAB_141b73372;
      }
      bVar33 = SBORROW4(iVar4,0x20);
      iVar4 = iVar4 + -0x20;
    }
    else {
      iVar2 = *(int *)(param_1 + 0xc);
      uVar3 = *(uint *)(param_1 + 0x10);
      uVar26 = (uint)*(byte *)(plVar29 + 1);
      if (iVar2 != 0) {
        if (iVar2 == 1) {
          uStack_44 = (uint)((int)uVar3 <= (int)uVar26);
        }
        else if (iVar2 == 2) {
          uStack_44 = (uint)(uVar3 == uVar26);
        }
        else if (iVar2 == 3) {
          uStack_44 = (uint)((int)uVar26 <= (int)uVar3);
        }
        else if (iVar2 == 4) {
          uStack_44 = (uint)((int)(uint)*(byte *)(plVar29 + 1) < (int)uVar3);
        }
        goto LAB_141b73372;
      }
      bVar33 = SBORROW4(uVar3,uVar26);
      iVar4 = uVar3 - uVar26;
    }
    uStack_44 = (uint)(bVar33 != iVar4 < 0);
  }
LAB_141b73372:
  FUN_141720240(&DAT_142c64650);
  lVar19 = FUN_141b44550(plVar28);
  puVar30 = (undefined1 *)0x142c65d98;
  for (lVar23 = 0x200; lVar23 != 0; lVar23 = lVar23 + -1) {
    *puVar30 = 0;
    puVar30 = puVar30 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar34 = FUN_140014c70();
    FUN_140014510(uVar34,0x142c65d98,0x1fe,lVar19);
  }
  lVar19 = FUN_141b42f50(plVar32);
  puVar30 = (undefined1 *)0x142c65f98;
  for (lVar23 = 0x200; lVar23 != 0; lVar23 = lVar23 + -1) {
    *puVar30 = 0;
    puVar30 = puVar30 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar34 = FUN_140014c70();
    FUN_140014510(uVar34,0x142c65f98,0x1fe,lVar19);
  }
  auStack_38[0] = 0x30d5a;
  lVar19 = 4;
  auStack_38[1] = 0x30d59;
  uVar20 = (ulonglong)*(uint *)(param_1 + 0xc);
  if (4 < *(uint *)(param_1 + 0xc)) {
    uVar20 = 4;
  }
  auStack_38[2] = 0x30d58;
  auStack_38[3] = 0x30d57;
  auStack_38[4] = 0x30d56;
  lVar23 = FUN_14171cec0(&DAT_142c64650,auStack_38[uVar20]);
  puVar30 = (undefined1 *)0x142c66198;
  for (lVar24 = 0x200; lVar24 != 0; lVar24 = lVar24 + -1) {
    *puVar30 = 0;
    puVar30 = puVar30 + 1;
  }
  if (lVar23 != 0) {
    FUN_140014c70();
    uVar34 = FUN_140014c70();
    FUN_140014510(uVar34,0x142c66198,0x1fe,lVar23);
  }
  if ((*(int *)(param_1 + 4) != 0) && (*(int *)(param_1 + 0xc) == 2)) {
    lVar23 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30d5b);
    puVar30 = (undefined1 *)0x142c66198;
    for (lVar24 = 0x200; lVar24 != 0; lVar24 = lVar24 + -1) {
      *puVar30 = 0;
      puVar30 = puVar30 + 1;
    }
    if (lVar23 != 0) {
      FUN_140014c70();
      uVar34 = FUN_140014c70();
      FUN_140014510(uVar34,0x142c66198,0x1fe,lVar23);
    }
  }
  cVar17 = FUN_141b4be90();
  if (cVar17 == '\0') {
    uVar27 = 0x30e07;
  }
  else if ((*(int *)(param_1 + 0xc) - 1U & 0xfffffffd) == 0) {
    uVar27 = 0x30e09;
  }
  else {
    uVar27 = 0x30e08;
  }
  uVar27 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar27);
  uVar21 = FUN_140014c70();
  FUN_140014c50(uVar21,auStack_274,0x2000,uVar27);
  puVar15 = auStack_4b8;
  puVar16 = (undefined8 *)&uStack_278;
  do {
    puVar25 = puVar16;
    puVar22 = puVar15;
    uVar27 = puVar25[1];
    uVar21 = puVar25[2];
    uVar13 = puVar25[3];
    *puVar22 = *puVar25;
    puVar22[1] = uVar27;
    uVar27 = puVar25[4];
    uVar14 = puVar25[5];
    puVar22[2] = uVar21;
    puVar22[3] = uVar13;
    uVar21 = puVar25[6];
    uVar13 = puVar25[7];
    puVar22[4] = uVar27;
    puVar22[5] = uVar14;
    uVar27 = puVar25[8];
    uVar14 = puVar25[9];
    puVar22[6] = uVar21;
    puVar22[7] = uVar13;
    uVar21 = puVar25[10];
    uVar13 = puVar25[0xb];
    puVar22[8] = uVar27;
    puVar22[9] = uVar14;
    uVar27 = puVar25[0xc];
    uVar14 = puVar25[0xd];
    puVar22[10] = uVar21;
    puVar22[0xb] = uVar13;
    uVar21 = puVar25[0xe];
    uVar13 = puVar25[0xf];
    puVar22[0xc] = uVar27;
    puVar22[0xd] = uVar14;
    puVar22[0xe] = uVar21;
    puVar22[0xf] = uVar13;
    lVar19 = lVar19 + -1;
    puVar15 = puVar22 + 0x10;
    puVar16 = puVar25 + 0x10;
  } while (lVar19 != 0);
  uVar27 = puVar25[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar21 = puVar25[0x12];
  uVar13 = puVar25[0x13];
  puVar22[0x10] = puVar25[0x10];
  puVar22[0x11] = uVar27;
  uVar34 = *(undefined4 *)(puVar25 + 0x14);
  uVar6 = *(undefined4 *)((longlong)puVar25 + 0xa4);
  uVar7 = *(undefined4 *)(puVar25 + 0x15);
  uVar8 = *(undefined4 *)((longlong)puVar25 + 0xac);
  puVar22[0x12] = uVar21;
  puVar22[0x13] = uVar13;
  uVar9 = *(undefined4 *)(puVar25 + 0x16);
  uVar10 = *(undefined4 *)((longlong)puVar25 + 0xb4);
  uVar11 = *(undefined4 *)(puVar25 + 0x17);
  uVar12 = *(undefined4 *)((longlong)puVar25 + 0xbc);
  *(undefined4 *)(puVar22 + 0x14) = uVar34;
  *(undefined4 *)((longlong)puVar22 + 0xa4) = uVar6;
  *(undefined4 *)(puVar22 + 0x15) = uVar7;
  *(undefined4 *)((longlong)puVar22 + 0xac) = uVar8;
  *(undefined4 *)(puVar22 + 0x16) = uVar9;
  *(undefined4 *)((longlong)puVar22 + 0xb4) = uVar10;
  *(undefined4 *)(puVar22 + 0x17) = uVar11;
  *(undefined4 *)((longlong)puVar22 + 0xbc) = uVar12;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar2 != 0);
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_4e8);
  return;
}

