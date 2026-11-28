
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b71e30(longlong param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  longlong *plVar4;
  longlong *plVar5;
  code *pcVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 *puVar16;
  undefined8 *puVar17;
  char cVar18;
  char cVar19;
  longlong lVar20;
  undefined8 uVar21;
  undefined8 *puVar22;
  longlong lVar23;
  undefined8 *puVar24;
  undefined8 uVar25;
  longlong *plVar26;
  undefined1 *puVar27;
  undefined4 uVar28;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  bVar1 = *(byte *)(param_1 + 8);
  plVar26 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_30 = 0;
  uVar28 = 0;
  uStack_2c = 0;
  if (199 < (byte)(bVar1 - 1)) goto LAB_141b72189;
  if (200 < (ulonglong)bVar1) {
    FUN_140584f70();
    pcVar6 = (code *)swi(3);
    (*pcVar6)();
    return;
  }
  plVar4 = *(longlong **)(_DAT_142e98bc8 + 0x574f18 + (ulonglong)bVar1 * 8);
  if ((plVar4 == (longlong *)0x0) ||
     (cVar18 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar18 == '\0')) goto LAB_141b72189;
  cVar18 = *(char *)(param_1 + 8);
  if ((*(uint **)(_DAT_142e98bc8 + 0x30) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar2 = **(uint **)(_DAT_142e98bc8 + 0x30);
    if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
      plVar26 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
    }
  }
  for (; plVar26 != (longlong *)0x0; plVar26 = (longlong *)plVar26[1]) {
    plVar5 = (longlong *)*plVar26;
    if ((((plVar5 != (longlong *)0x0) &&
         (cVar19 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar19 != '\0')) &&
        ((longlong *)plVar5[0x17] != (longlong *)0x0)) &&
       ((cVar19 = (**(code **)(*(longlong *)plVar5[0x17] + 0x48))(), cVar19 != '\0' &&
        (cVar18 == *(char *)(plVar5[0x17] + 8))))) goto LAB_141b71f5c;
  }
  uVar28 = 1;
LAB_141b71f5c:
  uStack_34 = uVar28;
  FUN_141720240(&DAT_142c64650);
  lVar20 = FUN_141b43d10(plVar4);
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar23 = 0x200; lVar23 != 0; lVar23 = lVar23 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar20 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar20);
  }
  if ((_DAT_142e99c98 == 0) || (cVar18 = *(char *)(_DAT_142e99c98 + 0x188), cVar18 == -1)) {
    cVar18 = FUN_1416ac280();
  }
  if (cVar18 == '\x02') {
LAB_141b72034:
    uVar25 = 0x30d66;
    if (*(int *)(param_1 + 4) != 0) {
      uVar25 = 0x30d65;
    }
    lVar20 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar25);
    puVar27 = (undefined1 *)0x142c65f98;
    for (lVar23 = 0x200; lVar23 != 0; lVar23 = lVar23 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar20 != 0) {
      FUN_140014c70();
      uVar28 = FUN_140014c70();
      FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar20);
    }
  }
  else {
    if ((_DAT_142e99c98 == 0) || (cVar18 = *(char *)(_DAT_142e99c98 + 0x188), cVar18 == -1)) {
      cVar18 = FUN_1416ac280();
    }
    if (cVar18 == '\x03') goto LAB_141b72034;
    uVar25 = 0x30d6c;
    if (*(int *)(param_1 + 4) != 0) {
      uVar25 = 0x30d6b;
    }
    uVar25 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar25);
    FUN_14171fea0(&DAT_142c64650,uVar25,1);
  }
  uVar25 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e59);
  uVar21 = FUN_140014c70();
  FUN_140014c50(uVar21,auStack_264,0x2000,uVar25);
  lVar20 = 4;
  puVar16 = auStack_4a8;
  puVar17 = (undefined8 *)&uStack_268;
  do {
    puVar24 = puVar17;
    puVar22 = puVar16;
    uVar25 = puVar24[1];
    uVar21 = puVar24[2];
    uVar14 = puVar24[3];
    *puVar22 = *puVar24;
    puVar22[1] = uVar25;
    uVar25 = puVar24[4];
    uVar15 = puVar24[5];
    puVar22[2] = uVar21;
    puVar22[3] = uVar14;
    uVar21 = puVar24[6];
    uVar14 = puVar24[7];
    puVar22[4] = uVar25;
    puVar22[5] = uVar15;
    uVar25 = puVar24[8];
    uVar15 = puVar24[9];
    puVar22[6] = uVar21;
    puVar22[7] = uVar14;
    uVar21 = puVar24[10];
    uVar14 = puVar24[0xb];
    puVar22[8] = uVar25;
    puVar22[9] = uVar15;
    uVar25 = puVar24[0xc];
    uVar15 = puVar24[0xd];
    puVar22[10] = uVar21;
    puVar22[0xb] = uVar14;
    uVar21 = puVar24[0xe];
    uVar14 = puVar24[0xf];
    puVar22[0xc] = uVar25;
    puVar22[0xd] = uVar15;
    puVar22[0xe] = uVar21;
    puVar22[0xf] = uVar14;
    lVar20 = lVar20 + -1;
    puVar16 = puVar22 + 0x10;
    puVar17 = puVar24 + 0x10;
  } while (lVar20 != 0);
  uVar25 = puVar24[0x11];
  iVar3 = *(int *)(param_1 + 4);
  uVar21 = puVar24[0x12];
  uVar14 = puVar24[0x13];
  puVar22[0x10] = puVar24[0x10];
  puVar22[0x11] = uVar25;
  uVar28 = *(undefined4 *)(puVar24 + 0x14);
  uVar7 = *(undefined4 *)((longlong)puVar24 + 0xa4);
  uVar8 = *(undefined4 *)(puVar24 + 0x15);
  uVar9 = *(undefined4 *)((longlong)puVar24 + 0xac);
  puVar22[0x12] = uVar21;
  puVar22[0x13] = uVar14;
  uVar10 = *(undefined4 *)(puVar24 + 0x16);
  uVar11 = *(undefined4 *)((longlong)puVar24 + 0xb4);
  uVar12 = *(undefined4 *)(puVar24 + 0x17);
  uVar13 = *(undefined4 *)((longlong)puVar24 + 0xbc);
  *(undefined4 *)(puVar22 + 0x14) = uVar28;
  *(undefined4 *)((longlong)puVar22 + 0xa4) = uVar7;
  *(undefined4 *)(puVar22 + 0x15) = uVar8;
  *(undefined4 *)((longlong)puVar22 + 0xac) = uVar9;
  *(undefined4 *)(puVar22 + 0x16) = uVar10;
  *(undefined4 *)((longlong)puVar22 + 0xb4) = uVar11;
  *(undefined4 *)(puVar22 + 0x17) = uVar12;
  *(undefined4 *)((longlong)puVar22 + 0xbc) = uVar13;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar3 != 0);
LAB_141b72189:
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

