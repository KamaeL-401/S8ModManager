
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b76900(longlong param_1)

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
  bool bVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  char cVar15;
  byte bVar16;
  ushort uVar17;
  longlong lVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong *plVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  uint uVar25;
  longlong *plVar27;
  longlong *plVar28;
  undefined1 *puVar29;
  longlong *plVar30;
  longlong *plVar31;
  longlong *plVar32;
  longlong *plVar33;
  undefined4 uVar34;
  undefined1 auStack_4e8 [32];
  longlong lStack_4c8;
  longlong *plStack_4c0;
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  undefined4 uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  longlong *plVar26;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  plVar27 = (longlong *)0x0;
  uStack_278 = 100000;
  auStack_274[0] = 0;
  bVar12 = false;
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  lStack_4c8 = param_1;
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar31 = plVar27;
  if ((ushort)(uVar17 - 1) < 0x1450) {
    plVar30 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
    plStack_4c0 = plVar30;
    if ((plVar30 != (longlong *)0x0) &&
       (cVar15 = (**(code **)(*plVar30 + 0x48))(plVar30), cVar15 != '\0')) {
      plVar31 = (longlong *)plVar30[3];
    }
  }
  else {
    plVar30 = (longlong *)0x0;
    plStack_4c0 = (longlong *)0x0;
  }
  bVar16 = FUN_141b4bef0(*(undefined4 *)(param_1 + 0xc));
  plVar33 = plVar27;
  if ((byte)(bVar16 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar16) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    plVar33 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar16 * 8);
  }
  if ((((plVar30 == (longlong *)0x0) ||
       (cVar15 = (**(code **)(*plVar30 + 0x48))(plVar30), cVar15 == '\0')) ||
      ((longlong *)plVar30[2] == (longlong *)0x0)) ||
     ((cVar15 = (**(code **)(*(longlong *)plVar30[2] + 0x48))(), cVar15 == '\0' ||
      (*(char *)(plVar30[2] + 8) != '\x01')))) {
    bVar12 = true;
  }
  if (((plVar33 != (longlong *)0x0) &&
      (cVar15 = (**(code **)(*plVar33 + 0x48))(plVar33), cVar15 != '\0')) && (!bVar12)) {
    plVar32 = plVar33 + 4;
    plVar26 = plVar27;
    plVar28 = plVar27;
    do {
      plVar30 = (longlong *)*plVar32;
      if ((plVar30 != (longlong *)0x0) &&
         (cVar15 = (**(code **)(*plVar30 + 0x48))(plVar30), cVar15 != '\0')) {
        plVar21 = plVar27;
        if (((longlong *)plVar30[0x12] != (longlong *)0x0) &&
           (cVar15 = (**(code **)(*(longlong *)plVar30[0x12] + 0x48))(), cVar15 != '\0')) {
          plVar21 = *(longlong **)(plVar30[0x12] + 0x10);
        }
        if (plVar21 == plVar31) {
          plVar28 = (longlong *)0x1;
        }
        uStack_44 = SUB84(plVar28,0);
      }
      plVar30 = plStack_4c0;
      param_1 = lStack_4c8;
      uVar25 = (int)plVar26 + 1;
      plVar26 = (longlong *)(ulonglong)uVar25;
      plVar32 = plVar32 + 1;
    } while (uVar25 < 6);
    if (*(int *)(lStack_4c8 + 0x10) != 0) {
      if (((longlong *)plVar33[0x12] != (longlong *)0x0) &&
         (cVar15 = (**(code **)(*(longlong *)plVar33[0x12] + 0x48))(), cVar15 != '\0')) {
        plVar27 = *(longlong **)(plVar33[0x12] + 0x10);
      }
      uStack_44 = SUB84(plVar28,0);
      if (plVar27 == plVar31) {
        uStack_44 = 1;
      }
    }
  }
  FUN_141720240(&DAT_142c64650);
  lVar18 = FUN_141b44550(plVar30);
  puVar29 = (undefined1 *)0x142c65d98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar29 = 0;
    puVar29 = puVar29 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar34 = FUN_140014c70();
    FUN_140014510(uVar34,0x142c65d98,0x1fe,lVar18);
  }
  if ((plVar33 == (longlong *)0x0) ||
     (cVar15 = (**(code **)(*plVar33 + 0x48))(plVar33), cVar15 == '\0')) {
    lVar18 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar18 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x139 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar18 = FUN_141b44ad0(plVar33);
  }
  puVar29 = (undefined1 *)0x142c65f98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar29 = 0;
    puVar29 = puVar29 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar34 = FUN_140014c70();
    FUN_140014510(uVar34,0x142c65f98,0x1fe,lVar18);
  }
  uVar24 = 0x30d67;
  if (*(int *)(param_1 + 4) != 0) {
    uVar24 = 0x30d68;
  }
  lVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  puVar29 = (undefined1 *)0x142c66198;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar29 = 0;
    puVar29 = puVar29 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar34 = FUN_140014c70();
    FUN_140014510(uVar34,0x142c66198,0x1fe,lVar18);
  }
  uVar24 = 0x30e24;
  if (*(int *)(param_1 + 0x10) != 0) {
    uVar24 = 0x30e25;
  }
  uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  uVar19 = FUN_140014c70();
  FUN_140014c50(uVar19,auStack_274,0x2000,uVar24);
  lVar18 = 4;
  puVar13 = auStack_4b8;
  puVar14 = (undefined8 *)&uStack_278;
  do {
    puVar23 = puVar14;
    puVar20 = puVar13;
    uVar24 = puVar23[1];
    uVar19 = puVar23[2];
    uVar10 = puVar23[3];
    *puVar20 = *puVar23;
    puVar20[1] = uVar24;
    uVar24 = puVar23[4];
    uVar11 = puVar23[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar10;
    uVar19 = puVar23[6];
    uVar10 = puVar23[7];
    puVar20[4] = uVar24;
    puVar20[5] = uVar11;
    uVar24 = puVar23[8];
    uVar11 = puVar23[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar10;
    uVar19 = puVar23[10];
    uVar10 = puVar23[0xb];
    puVar20[8] = uVar24;
    puVar20[9] = uVar11;
    uVar24 = puVar23[0xc];
    uVar11 = puVar23[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar10;
    uVar19 = puVar23[0xe];
    uVar10 = puVar23[0xf];
    puVar20[0xc] = uVar24;
    puVar20[0xd] = uVar11;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar10;
    lVar18 = lVar18 + -1;
    puVar13 = puVar20 + 0x10;
    puVar14 = puVar23 + 0x10;
  } while (lVar18 != 0);
  uVar24 = puVar23[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar19 = puVar23[0x12];
  uVar10 = puVar23[0x13];
  puVar20[0x10] = puVar23[0x10];
  puVar20[0x11] = uVar24;
  uVar34 = *(undefined4 *)(puVar23 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar23 + 0xa4);
  uVar4 = *(undefined4 *)(puVar23 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar23 + 0xac);
  puVar20[0x12] = uVar19;
  puVar20[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar23 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar23 + 0xb4);
  uVar8 = *(undefined4 *)(puVar23 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar23 + 0xbc);
  *(undefined4 *)(puVar20 + 0x14) = uVar34;
  *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar3;
  *(undefined4 *)(puVar20 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar20 + 0xac) = uVar5;
  *(undefined4 *)(puVar20 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar7;
  *(undefined4 *)(puVar20 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar9;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar1 != 0);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_4e8);
  return;
}

