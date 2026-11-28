
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b65ff0(longlong param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  char cVar14;
  ushort uVar15;
  longlong lVar16;
  ulonglong uVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  longlong lVar21;
  undefined8 *puVar22;
  undefined8 uVar23;
  longlong *plVar24;
  ushort uVar25;
  uint uVar26;
  undefined1 *puVar27;
  uint uVar28;
  undefined4 uVar29;
  undefined1 auStack_508 [32];
  undefined8 auStack_4e8 [72];
  undefined4 uStack_2a8;
  undefined2 auStack_2a4 [280];
  uint uStack_74;
  undefined2 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  uint uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  longlong alStack_50 [4];
  longlong lStack_30;
  ulonglong uStack_28;
  
  lVar16 = _DAT_142e98bc8;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_508;
  plVar24 = (longlong *)0x0;
  uStack_2a8 = 100000;
  uVar25 = 0;
  auStack_2a4[0] = 0;
  uStack_70 = 0;
  uVar26 = 0;
  uStack_6c = 0;
  if (*(int *)(param_1 + 0xc) != 3) {
    uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
    if ((ushort)(uVar15 - 1) < 0x1450) {
      plVar24 = *(longlong **)(lVar16 + 0x21bdf0 + (ulonglong)uVar15 * 8);
    }
    uStack_68 = uStack_68 & 0xffff0000;
    uVar15 = uVar25;
    if ((plVar24 != (longlong *)0x0) &&
       (cVar14 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar14 != '\0')) {
      uVar15 = *(ushort *)((longlong)plVar24 + 0x106);
    }
    uStack_68 = CONCAT22(uVar15,(undefined2)uStack_68);
    uVar15 = uVar25;
    if ((plVar24 != (longlong *)0x0) &&
       (cVar14 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar14 != '\0')) {
      uVar15 = *(ushort *)((longlong)plVar24 + 0x104);
    }
    uStack_64 = (uint)uVar15;
    if ((plVar24 != (longlong *)0x0) &&
       (cVar14 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar14 != '\0')) {
      uVar25 = *(ushort *)(plVar24 + 0x21);
    }
    iVar1 = *(int *)(param_1 + 0x10);
    uVar2 = *(uint *)(param_1 + 0x14);
    uStack_60 = CONCAT22(uStack_60._2_2_,uVar25);
    uVar28 = (uint)*(ushort *)((longlong)&uStack_68 + (longlong)*(int *)(param_1 + 0xc) * 2);
    if (iVar1 == 0) {
      uVar26 = (uint)((int)uVar28 < (int)uVar2);
    }
    else if (iVar1 == 1) {
      uVar26 = (uint)((int)uVar28 <= (int)uVar2);
    }
    else if (iVar1 == 2) {
      uVar26 = (uint)(uVar28 == uVar2);
    }
    else if (iVar1 == 3) {
      uVar26 = (uint)((int)uVar2 <= (int)uVar28);
    }
    else if (iVar1 == 4) {
      uVar26 = (uint)((int)uVar2 < (int)uVar28);
    }
    alStack_50[0] = _DAT_142c0a268;
    alStack_50[1] = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      alStack_50[1] =
           (ulonglong)
           *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x111 +
                     (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    alStack_50[2] = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      alStack_50[2] =
           (ulonglong)
           *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x112 +
                     (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    alStack_50[3] = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      alStack_50[3] =
           (ulonglong)
           *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x113 +
                     (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    lStack_30 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lStack_30 = (ulonglong)
                  *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x114 +
                            (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                  (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    uStack_74 = uVar26;
    FUN_141720240(&DAT_142c64650);
    if ((plVar24 == (longlong *)0x0) ||
       (cVar14 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar14 == '\0')) {
      lVar16 = _DAT_142c0a268;
      if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
         ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
        lVar16 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    else {
      lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
    }
    puVar27 = (undefined1 *)0x142c65d98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c65d98,0x1fe,lVar16);
    }
    lVar16 = alStack_50[*(int *)(param_1 + 0xc)];
    puVar27 = (undefined1 *)0x142c65f98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c65f98,0x1fe,lVar16);
    }
    uStack_68 = 0x30d5a;
    lVar16 = 4;
    uStack_64 = 0x30d59;
    uVar17 = (ulonglong)*(uint *)(param_1 + 0x10);
    if (4 < *(uint *)(param_1 + 0x10)) {
      uVar17 = 4;
    }
    uStack_60 = 0x30d58;
    uStack_5c = 0x30d57;
    uStack_58 = 0x30d56;
    lVar20 = FUN_14171cec0(&DAT_142c64650,(&uStack_68)[uVar17]);
    puVar27 = (undefined1 *)0x142c66198;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar20 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c66198,0x1fe,lVar20);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x14);
    _DAT_142c65d74 = uVar28;
    cVar14 = FUN_141b4be90();
    if (cVar14 == '\0') {
      uVar23 = 0x30ed6;
    }
    else if ((*(int *)(param_1 + 0x10) - 1U & 0xfffffffd) == 0) {
      uVar23 = 0x30ed8;
    }
    else if (*(int *)(param_1 + 4) == 0) {
      uVar23 = 0x30ed7;
    }
    else {
      uVar23 = 0x30ed8;
    }
    uVar23 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
    uVar18 = FUN_140014c70();
    FUN_140014c50(uVar18,auStack_2a4,0x2000,uVar23);
    puVar12 = auStack_4e8;
    puVar13 = (undefined8 *)&uStack_2a8;
    do {
      puVar22 = puVar13;
      puVar19 = puVar12;
      uVar23 = puVar22[1];
      uVar18 = puVar22[2];
      uVar10 = puVar22[3];
      *puVar19 = *puVar22;
      puVar19[1] = uVar23;
      uVar23 = puVar22[4];
      uVar11 = puVar22[5];
      puVar19[2] = uVar18;
      puVar19[3] = uVar10;
      uVar18 = puVar22[6];
      uVar10 = puVar22[7];
      puVar19[4] = uVar23;
      puVar19[5] = uVar11;
      uVar23 = puVar22[8];
      uVar11 = puVar22[9];
      puVar19[6] = uVar18;
      puVar19[7] = uVar10;
      uVar18 = puVar22[10];
      uVar10 = puVar22[0xb];
      puVar19[8] = uVar23;
      puVar19[9] = uVar11;
      uVar23 = puVar22[0xc];
      uVar11 = puVar22[0xd];
      puVar19[10] = uVar18;
      puVar19[0xb] = uVar10;
      uVar18 = puVar22[0xe];
      uVar10 = puVar22[0xf];
      puVar19[0xc] = uVar23;
      puVar19[0xd] = uVar11;
      puVar19[0xe] = uVar18;
      puVar19[0xf] = uVar10;
      lVar16 = lVar16 + -1;
      puVar12 = puVar19 + 0x10;
      puVar13 = puVar22 + 0x10;
    } while (lVar16 != 0);
    uVar23 = puVar22[0x11];
    iVar1 = *(int *)(param_1 + 4);
    uVar18 = puVar22[0x12];
    uVar10 = puVar22[0x13];
    puVar19[0x10] = puVar22[0x10];
    puVar19[0x11] = uVar23;
    uVar29 = *(undefined4 *)(puVar22 + 0x14);
    uVar3 = *(undefined4 *)((longlong)puVar22 + 0xa4);
    uVar4 = *(undefined4 *)(puVar22 + 0x15);
    uVar5 = *(undefined4 *)((longlong)puVar22 + 0xac);
    puVar19[0x12] = uVar18;
    puVar19[0x13] = uVar10;
    uVar6 = *(undefined4 *)(puVar22 + 0x16);
    uVar7 = *(undefined4 *)((longlong)puVar22 + 0xb4);
    uVar8 = *(undefined4 *)(puVar22 + 0x17);
    uVar9 = *(undefined4 *)((longlong)puVar22 + 0xbc);
    *(undefined4 *)(puVar19 + 0x14) = uVar29;
    *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar3;
    *(undefined4 *)(puVar19 + 0x15) = uVar4;
    *(undefined4 *)((longlong)puVar19 + 0xac) = uVar5;
    *(undefined4 *)(puVar19 + 0x16) = uVar6;
    *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar7;
    *(undefined4 *)(puVar19 + 0x17) = uVar8;
    *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar9;
    FUN_141b46c80(_DAT_142e9c960,auStack_4e8,iVar1 != 0);
  }
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_508);
  return;
}

