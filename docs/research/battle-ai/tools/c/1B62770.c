
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b62770(longlong param_1)

{
  code *pcVar1;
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
  byte bVar13;
  char cVar14;
  longlong lVar15;
  ulonglong uVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  int iVar19;
  longlong lVar20;
  undefined8 *puVar21;
  undefined8 uVar22;
  longlong *plVar23;
  longlong lVar24;
  uint uVar25;
  ushort uVar26;
  uint uVar27;
  undefined1 *puVar28;
  uint uVar29;
  undefined4 uVar30;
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
  bVar13 = FUN_141b4bef0(*(undefined4 *)(param_1 + 8));
  lVar15 = _DAT_142e98bc8;
  plVar23 = (longlong *)0x0;
  uVar27 = 0;
  if ((byte)(bVar13 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar13) {
      FUN_140584f70();
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar13 * 8);
  }
  if ((((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
       (cVar14 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar14 != '\0')) &&
      (*(longlong *)(*(longlong *)(lVar15 + 0xe0) + 0x18) != 0)) &&
     ((plVar23 != (longlong *)0x0 && ((longlong *)plVar23[0x12] != (longlong *)0x0)))) {
    (**(code **)(*(longlong *)plVar23[0x12] + 0x48))();
  }
  uVar25 = *(uint *)(param_1 + 0x10);
  lVar15 = FUN_1417ea330();
  cVar14 = func_0x0001417ea420(lVar15 + 8,0x5c);
  if (cVar14 == '\0') {
    lVar15 = FUN_140685840();
    iVar19 = *(int *)(lVar15 + 0x23c0);
  }
  else {
    if (cVar14 != '\x02') goto LAB_141b6285b;
    lVar15 = FUN_140685840();
    iVar19 = *(int *)(lVar15 + 0x23c4);
  }
  uVar25 = ((iVar19 + 100) * uVar25) / 100;
LAB_141b6285b:
  uStack_278 = 100000;
  uVar26 = 0;
  auStack_274[0] = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  if ((plVar23 != (longlong *)0x0) &&
     (cVar14 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar14 != '\0')) {
    uVar26 = *(ushort *)((longlong)plVar23 + 0xd6);
  }
  iVar19 = *(int *)(param_1 + 0xc);
  uVar29 = (uint)uVar26;
  if (iVar19 == 0) {
    uVar27 = (uint)((int)uVar29 < (int)uVar25);
  }
  else if (iVar19 == 1) {
    uVar27 = (uint)((int)uVar29 <= (int)uVar25);
  }
  else if (iVar19 == 2) {
    uVar27 = (uint)(uVar29 == uVar25);
  }
  else if (iVar19 == 3) {
    uVar27 = (uint)((int)uVar25 <= (int)uVar29);
  }
  else if (iVar19 == 4) {
    uVar27 = (uint)((int)uVar25 < (int)uVar29);
  }
  uStack_44 = uVar27;
  FUN_141720240(&DAT_142c64650);
  if ((plVar23 == (longlong *)0x0) ||
     (cVar14 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar14 == '\0')) {
    lVar15 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar15 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x139 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar15 = FUN_141b44ad0(plVar23);
  }
  lVar24 = _DAT_142c0a268;
  puVar28 = (undefined1 *)0x142c65d98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar28 = 0;
    puVar28 = puVar28 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar30 = FUN_140014c70();
    FUN_140014510(uVar30,0x142c65d98,0x1fe,lVar15);
    lVar24 = _DAT_142c0a268;
  }
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar24 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x804 +
                       (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
  }
  puVar28 = (undefined1 *)0x142c65f98;
  for (lVar15 = 0x200; lVar15 != 0; lVar15 = lVar15 + -1) {
    *puVar28 = 0;
    puVar28 = puVar28 + 1;
  }
  if (lVar24 != 0) {
    FUN_140014c70();
    uVar30 = FUN_140014c70();
    FUN_140014510(uVar30,0x142c65f98,0x1fe,lVar24);
  }
  auStack_38[0] = 0x30d5a;
  lVar15 = 4;
  auStack_38[1] = 0x30d59;
  uVar16 = (ulonglong)*(uint *)(param_1 + 0xc);
  if (4 < *(uint *)(param_1 + 0xc)) {
    uVar16 = 4;
  }
  auStack_38[2] = 0x30d58;
  auStack_38[3] = 0x30d57;
  auStack_38[4] = 0x30d56;
  lVar24 = FUN_14171cec0(&DAT_142c64650,auStack_38[uVar16]);
  puVar28 = (undefined1 *)0x142c66198;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar28 = 0;
    puVar28 = puVar28 + 1;
  }
  if (lVar24 != 0) {
    FUN_140014c70();
    uVar30 = FUN_140014c70();
    FUN_140014510(uVar30,0x142c66198,0x1fe,lVar24);
  }
  _DAT_142c65d70 = uVar25;
  _DAT_142c65d74 = uVar29;
  cVar14 = FUN_141b4be90();
  if (cVar14 == '\0') {
    uVar22 = 0x30dbc;
  }
  else if ((*(int *)(param_1 + 0xc) - 1U & 0xfffffffd) == 0) {
    uVar22 = 0x30dbe;
  }
  else if (*(int *)(param_1 + 4) == 0) {
    uVar22 = 0x30dbd;
  }
  else {
    uVar22 = 0x30dbe;
  }
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_274,0x2000,uVar22);
  puVar11 = auStack_4b8;
  puVar12 = (undefined8 *)&uStack_278;
  do {
    puVar21 = puVar12;
    puVar18 = puVar11;
    uVar22 = puVar21[1];
    uVar17 = puVar21[2];
    uVar9 = puVar21[3];
    *puVar18 = *puVar21;
    puVar18[1] = uVar22;
    uVar22 = puVar21[4];
    uVar10 = puVar21[5];
    puVar18[2] = uVar17;
    puVar18[3] = uVar9;
    uVar17 = puVar21[6];
    uVar9 = puVar21[7];
    puVar18[4] = uVar22;
    puVar18[5] = uVar10;
    uVar22 = puVar21[8];
    uVar10 = puVar21[9];
    puVar18[6] = uVar17;
    puVar18[7] = uVar9;
    uVar17 = puVar21[10];
    uVar9 = puVar21[0xb];
    puVar18[8] = uVar22;
    puVar18[9] = uVar10;
    uVar22 = puVar21[0xc];
    uVar10 = puVar21[0xd];
    puVar18[10] = uVar17;
    puVar18[0xb] = uVar9;
    uVar17 = puVar21[0xe];
    uVar9 = puVar21[0xf];
    puVar18[0xc] = uVar22;
    puVar18[0xd] = uVar10;
    puVar18[0xe] = uVar17;
    puVar18[0xf] = uVar9;
    lVar15 = lVar15 + -1;
    puVar11 = puVar18 + 0x10;
    puVar12 = puVar21 + 0x10;
  } while (lVar15 != 0);
  uVar22 = puVar21[0x11];
  iVar19 = *(int *)(param_1 + 4);
  uVar17 = puVar21[0x12];
  uVar9 = puVar21[0x13];
  puVar18[0x10] = puVar21[0x10];
  puVar18[0x11] = uVar22;
  uVar30 = *(undefined4 *)(puVar21 + 0x14);
  uVar2 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar3 = *(undefined4 *)(puVar21 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar21 + 0xac);
  puVar18[0x12] = uVar17;
  puVar18[0x13] = uVar9;
  uVar5 = *(undefined4 *)(puVar21 + 0x16);
  uVar6 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar7 = *(undefined4 *)(puVar21 + 0x17);
  uVar8 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar30;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar2;
  *(undefined4 *)(puVar18 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar4;
  *(undefined4 *)(puVar18 + 0x16) = uVar5;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar6;
  *(undefined4 *)(puVar18 + 0x17) = uVar7;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar8;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar19 != 0);
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_4e8);
  return;
}

