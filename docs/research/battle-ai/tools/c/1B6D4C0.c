
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6d4c0(longlong param_1)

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
  undefined8 uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  char cVar15;
  ushort uVar16;
  longlong lVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  undefined8 uVar21;
  undefined8 *puVar22;
  undefined1 *puVar23;
  undefined4 uVar24;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uVar12 = _DAT_142e9c960;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  uVar24 = 0;
  auStack_264[0] = 0;
  uStack_268 = 100000;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar16 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  uStack_34 = 0;
  if (((((((ushort)(uVar16 - 1) < 0x1450) &&
         (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8),
         uStack_34 = uVar24, plVar2 != (longlong *)0x0)) &&
        (cVar15 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar15 != '\0')) &&
       ((((longlong *)plVar2[2] == (longlong *)0x0 ||
         (cVar15 = (**(code **)(*(longlong *)plVar2[2] + 0x48))(), cVar15 == '\0')) ||
        (*(char *)(plVar2[2] + 8) != '\r')))) &&
      ((plVar2 = (longlong *)plVar2[3], plVar2 != (longlong *)0x0 &&
       (cVar15 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar15 != '\0')))) &&
     ((*(int *)(param_1 + 0xc) != 0 ||
      (((char)plVar2[0x3c] == '\0' && ((*(byte *)(plVar2 + 0x51) & 4) == 0)))))) {
    uStack_34 = 1;
  }
  FUN_141720240(&DAT_142c64650);
  uVar16 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((((ushort)(uVar16 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8),
      plVar2 != (longlong *)0x0)) && (cVar15 = (**(code **)(*plVar2 + 0x48))(), cVar15 != '\0')) {
    lVar17 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  else {
    lVar17 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar17 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  puVar23 = (undefined1 *)0x142c65d98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar24 = FUN_140014c70();
    FUN_140014510(uVar24,0x142c65d98,0x1fe,lVar17);
  }
  if ((_DAT_142e99c98 == 0) || (cVar15 = *(char *)(_DAT_142e99c98 + 0x188), cVar15 == -1)) {
    cVar15 = FUN_1416ac280();
  }
  if (cVar15 != '\x02') {
    if ((_DAT_142e99c98 == 0) || (cVar15 = *(char *)(_DAT_142e99c98 + 0x188), cVar15 == -1)) {
      cVar15 = FUN_1416ac280();
    }
    if (cVar15 != '\x03') {
      uVar21 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar21 = 0x30d68;
      }
      goto LAB_141b6d6e2;
    }
  }
  uVar21 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar21 = 0x30d6e;
  }
LAB_141b6d6e2:
  lVar17 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  puVar23 = (undefined1 *)0x142c65f98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar24 = FUN_140014c70();
    FUN_140014510(uVar24,0x142c65f98,0x1fe,lVar17);
  }
  uVar21 = 0x30dc8;
  if (*(int *)(param_1 + 0xc) == 0) {
    uVar21 = 0x30dc9;
  }
  uVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  uVar18 = FUN_140014c70();
  FUN_140014c50(uVar18,auStack_264,0x2000,uVar21);
  lVar17 = 4;
  puVar13 = auStack_4a8;
  puVar14 = (undefined8 *)&uStack_268;
  do {
    puVar22 = puVar14;
    puVar19 = puVar13;
    uVar21 = puVar22[1];
    uVar18 = puVar22[2];
    uVar10 = puVar22[3];
    *puVar19 = *puVar22;
    puVar19[1] = uVar21;
    uVar21 = puVar22[4];
    uVar11 = puVar22[5];
    puVar19[2] = uVar18;
    puVar19[3] = uVar10;
    uVar18 = puVar22[6];
    uVar10 = puVar22[7];
    puVar19[4] = uVar21;
    puVar19[5] = uVar11;
    uVar21 = puVar22[8];
    uVar11 = puVar22[9];
    puVar19[6] = uVar18;
    puVar19[7] = uVar10;
    uVar18 = puVar22[10];
    uVar10 = puVar22[0xb];
    puVar19[8] = uVar21;
    puVar19[9] = uVar11;
    uVar21 = puVar22[0xc];
    uVar11 = puVar22[0xd];
    puVar19[10] = uVar18;
    puVar19[0xb] = uVar10;
    uVar18 = puVar22[0xe];
    uVar10 = puVar22[0xf];
    puVar19[0xc] = uVar21;
    puVar19[0xd] = uVar11;
    puVar19[0xe] = uVar18;
    puVar19[0xf] = uVar10;
    lVar17 = lVar17 + -1;
    puVar13 = puVar19 + 0x10;
    puVar14 = puVar22 + 0x10;
  } while (lVar17 != 0);
  uVar21 = puVar22[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar18 = puVar22[0x12];
  uVar10 = puVar22[0x13];
  puVar19[0x10] = puVar22[0x10];
  puVar19[0x11] = uVar21;
  uVar24 = *(undefined4 *)(puVar22 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar22 + 0xa4);
  uVar4 = *(undefined4 *)(puVar22 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar22 + 0xac);
  puVar19[0x12] = uVar18;
  puVar19[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar22 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar22 + 0xb4);
  uVar8 = *(undefined4 *)(puVar22 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar22 + 0xbc);
  *(undefined4 *)(puVar19 + 0x14) = uVar24;
  *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar3;
  *(undefined4 *)(puVar19 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar19 + 0xac) = uVar5;
  *(undefined4 *)(puVar19 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar7;
  *(undefined4 *)(puVar19 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar9;
  FUN_141b46c80(uVar12,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

