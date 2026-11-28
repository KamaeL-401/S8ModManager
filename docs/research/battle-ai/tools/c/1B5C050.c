
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5c050(longlong param_1)

{
  ushort uVar1;
  longlong *plVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  char cVar7;
  uint uVar8;
  longlong lVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  byte bVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  longlong lVar20;
  longlong lVar21;
  undefined8 *puVar22;
  longlong lVar23;
  undefined8 uVar24;
  int iVar25;
  int iVar26;
  uint *puVar27;
  uint uVar28;
  longlong lVar29;
  longlong *plVar30;
  undefined1 *puVar31;
  uint *puVar32;
  undefined4 uVar33;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined1 auStack_578 [32];
  uint auStack_558 [2];
  undefined *puStack_550;
  uint *puStack_548;
  longlong lStack_540;
  undefined8 uStack_538;
  undefined8 auStack_528 [72];
  undefined4 uStack_2e8;
  undefined2 auStack_2e4 [280];
  uint uStack_b4;
  undefined2 uStack_b0;
  undefined4 uStack_ac;
  int aiStack_a8 [28];
  ulonglong uStack_38;
  
  uStack_538 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_578;
  uStack_2e8 = 100000;
  puVar27 = (uint *)0x0;
  auStack_2e4[0] = 0;
  uStack_b0 = 0;
  iVar25 = 0;
  uStack_ac = 0;
  lStack_540 = param_1;
  if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
     (cVar7 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar7 != '\0')) {
    uVar33 = FUN_14124e4c0(aiStack_a8,0,0x68);
    plVar30 = (longlong *)(_DAT_142e98bc8 + 0x574290);
    if (plVar30 != (longlong *)(_DAT_142e98bc8 + 0x574f18)) {
      do {
        plVar2 = (longlong *)*plVar30;
        if ((((plVar2 != (longlong *)0x0) &&
             (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), uVar33 = extraout_XMM0_Da,
             cVar7 != '\0')) && (*(char *)((longlong)plVar2 + 0x39) != '\0')) &&
           ((byte)(*(byte *)((longlong)plVar2 + 0xe) - 1) < 0x1a)) {
          aiStack_a8[(ulonglong)*(byte *)((longlong)plVar2 + 0xe) - 1] =
               aiStack_a8[(ulonglong)*(byte *)((longlong)plVar2 + 0xe) - 1] + 1;
        }
        plVar30 = plVar30 + 1;
      } while (plVar30 != (longlong *)(_DAT_142e98bc8 + 0x574f18));
    }
    puStack_550 = &UNK_1425788e0;
    if (_DAT_143b94b30 == _DAT_143b94b28) {
      puStack_548 = (uint *)0x0;
    }
    else {
      puStack_548 = (uint *)FUN_140011170(0x143b94af8);
      uVar33 = extraout_XMM0_Da_00;
    }
    puVar32 = puStack_548;
    if ((puStack_548 != (uint *)0x0) && (_DAT_143b94ab8 != 0)) {
      FUN_140014da0(uVar33,*puStack_548);
    }
    uVar28 = *(uint *)(param_1 + 0xc);
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      auStack_558[0] = uVar28;
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar25 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = *(uint *)(param_1 + 0x10);
    iVar26 = 0;
    iVar13 = iVar26;
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      auStack_558[0] = uVar28;
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar13 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = *(uint *)(param_1 + 0x14);
    iVar14 = iVar26;
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      auStack_558[0] = uVar28;
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar14 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = *(uint *)(param_1 + 0x18);
    iVar15 = iVar26;
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      auStack_558[0] = uVar28;
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar15 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = *(uint *)(param_1 + 0x1c);
    iVar16 = iVar26;
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      auStack_558[0] = uVar28;
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar16 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = *(uint *)(param_1 + 0x20);
    iVar17 = iVar26;
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      auStack_558[0] = uVar28;
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar17 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = *(uint *)(param_1 + 0x24);
    iVar18 = iVar26;
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      auStack_558[0] = uVar28;
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar18 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = *(uint *)(param_1 + 0x28);
    iVar19 = iVar26;
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      auStack_558[0] = uVar28;
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar19 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = *(uint *)(param_1 + 0x2c);
    auStack_558[0] = uVar28;
    if ((byte)((char)uVar28 - 1U) < 0x1a) {
      FUN_140012ad0(&puStack_550,auStack_558);
      iVar26 = aiStack_a8[(ulonglong)(uVar28 & 0xff) - 1];
    }
    uVar28 = iVar25 + iVar13 + iVar14 + iVar15 + iVar16 + iVar17 + iVar18 + iVar19 + iVar26;
    uStack_b4 = (uint)(*(uint *)(param_1 + 8) <= uVar28);
    FUN_141720240(&DAT_142c64650);
    lVar9 = FUN_141b44e40(0x235b);
    puVar31 = (undefined1 *)0x142c65d98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar31 = 0;
      puVar31 = puVar31 + 1;
    }
    if (lVar9 != 0) {
      FUN_140014c70();
      uVar33 = FUN_140014c70();
      FUN_140014510(uVar33,0x142c65d98,0x1fe,lVar9);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 8);
    if (puVar32 == (uint *)0x0) {
      uVar8 = 0x14000;
    }
    else {
      uVar8 = *puVar32;
    }
    if ((_DAT_143b94ac0 != 0) && (uVar8 < _DAT_143b94af0)) {
      puVar27 = *(uint **)(_DAT_143b94ac0 + (ulonglong)uVar8 * 8);
    }
    _DAT_142c65d74 = uVar28;
    if (puVar27 != (uint *)0x0) {
      uVar28 = 1;
      lVar9 = _DAT_142c64390;
      lVar20 = _DAT_142c0a268;
      do {
        lVar23 = 0x2680;
        bVar12 = (byte)*puVar27;
        if ((bVar12 != 0) && (bVar12 < 0x1b)) {
          lVar29 = lVar20;
          if ((byte)(bVar12 - 1) < 0x1a) {
            aiStack_a8[0] = 0x26812680;
            aiStack_a8[1] = 0x26832682;
            aiStack_a8[2] = 0x26852684;
            aiStack_a8[3] = 0x26872686;
            aiStack_a8[4] = 0x26892688;
            aiStack_a8[5] = 0x268b268a;
            aiStack_a8[6] = 0x268d268c;
            aiStack_a8[7] = 0x268f268e;
            aiStack_a8[8] = 0x26912690;
            aiStack_a8[9] = 0x26932692;
            aiStack_a8[10] = 0x26952694;
            aiStack_a8[0xb] = 0x26972696;
            aiStack_a8[0xc] = 0x26992698;
            uVar1 = *(ushort *)((longlong)aiStack_a8 + (ulonglong)(*puVar27 & 0xff) * 2 + -2);
            if (((uVar1 < 0x5824) && (*(char *)(lVar9 + 0xc) == '\x01')) &&
               (*(char *)(lVar9 + 0x14) == '\0')) {
              lVar23 = (ulonglong)*(ushort *)(lVar9 + 10) * (ulonglong)uVar1;
              lVar29 = (ulonglong)*(uint *)(lVar23 + (ulonglong)*(uint *)(lVar9 + 0x10) + lVar9) +
                       (ulonglong)*(uint *)(lVar9 + 0x10) + lVar9;
            }
          }
          if (uVar28 < 10) {
            puVar31 = (undefined1 *)((ulonglong)uVar28 * 0x200 + 0x142c65d98);
            for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
              *puVar31 = 0;
              puVar31 = puVar31 + 1;
            }
            if (lVar29 != 0) {
              FUN_140014c70(0,lVar23);
              uVar33 = FUN_140014c70();
              FUN_140014510(uVar33,(ulonglong)uVar28 * 0x200 + 0x142c65d98,0x1fe,lVar29);
              lVar9 = _DAT_142c64390;
              lVar20 = _DAT_142c0a268;
            }
          }
          uVar28 = uVar28 + 1;
        }
        puVar27 = *(uint **)(puVar27 + 2);
        puVar32 = puStack_548;
        param_1 = lStack_540;
      } while (puVar27 != (uint *)0x0);
    }
    uVar28 = 0x14000;
    uVar24 = 0x30e65;
    if (puVar32 != (uint *)0x0) {
      uVar28 = *puVar32;
    }
    switch(*(undefined8 *)(_DAT_143b94ad8 + (ulonglong)uVar28 * 8)) {
    case 2:
      uVar24 = 0x30e66;
      break;
    case 3:
      uVar24 = 0x30e67;
      break;
    case 4:
      uVar24 = 0x30e68;
      break;
    case 5:
      uVar24 = 0x30e69;
      break;
    case 6:
      uVar24 = 0x30e6a;
      break;
    case 7:
      uVar24 = 0x30e6b;
      break;
    case 8:
      uVar24 = 0x30e6c;
      break;
    case 9:
      uVar24 = 0x30e6d;
    }
    uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
    uVar10 = FUN_140014c70();
    FUN_140014c50(uVar10,auStack_2e4,0x2000,uVar24);
    lVar9 = 4;
    puVar5 = (undefined8 *)&uStack_2e8;
    puVar6 = auStack_528;
    do {
      puVar22 = puVar6;
      puVar11 = puVar5;
      uVar24 = puVar11[1];
      *puVar22 = *puVar11;
      puVar22[1] = uVar24;
      uVar24 = puVar11[3];
      puVar22[2] = puVar11[2];
      puVar22[3] = uVar24;
      uVar24 = puVar11[5];
      puVar22[4] = puVar11[4];
      puVar22[5] = uVar24;
      uVar24 = puVar11[7];
      puVar22[6] = puVar11[6];
      puVar22[7] = uVar24;
      uVar24 = puVar11[9];
      puVar22[8] = puVar11[8];
      puVar22[9] = uVar24;
      uVar24 = puVar11[0xb];
      puVar22[10] = puVar11[10];
      puVar22[0xb] = uVar24;
      uVar24 = puVar11[0xd];
      puVar22[0xc] = puVar11[0xc];
      puVar22[0xd] = uVar24;
      uVar24 = puVar11[0xf];
      puVar22[0xe] = puVar11[0xe];
      puVar22[0xf] = uVar24;
      lVar9 = lVar9 + -1;
      puVar5 = puVar11 + 0x10;
      puVar6 = puVar22 + 0x10;
    } while (lVar9 != 0);
    uVar24 = puVar11[0x11];
    puVar22[0x10] = puVar11[0x10];
    puVar22[0x11] = uVar24;
    uVar24 = puVar11[0x13];
    puVar22[0x12] = puVar11[0x12];
    puVar22[0x13] = uVar24;
    uVar33 = *(undefined4 *)((longlong)puVar11 + 0xa4);
    uVar3 = *(undefined4 *)(puVar11 + 0x15);
    uVar4 = *(undefined4 *)((longlong)puVar11 + 0xac);
    *(undefined4 *)(puVar22 + 0x14) = *(undefined4 *)(puVar11 + 0x14);
    *(undefined4 *)((longlong)puVar22 + 0xa4) = uVar33;
    *(undefined4 *)(puVar22 + 0x15) = uVar3;
    *(undefined4 *)((longlong)puVar22 + 0xac) = uVar4;
    uVar33 = *(undefined4 *)((longlong)puVar11 + 0xb4);
    uVar3 = *(undefined4 *)(puVar11 + 0x17);
    uVar4 = *(undefined4 *)((longlong)puVar11 + 0xbc);
    *(undefined4 *)(puVar22 + 0x16) = *(undefined4 *)(puVar11 + 0x16);
    *(undefined4 *)((longlong)puVar22 + 0xb4) = uVar33;
    *(undefined4 *)(puVar22 + 0x17) = uVar3;
    *(undefined4 *)((longlong)puVar22 + 0xbc) = uVar4;
    uVar33 = FUN_141b46c80(_DAT_142e9c960,auStack_528,*(int *)(param_1 + 4) != 0);
    if ((puVar32 != (uint *)0x0) && (_DAT_143b94ab8 != 0)) {
      FUN_140014da0(uVar33,*puVar32);
      FUN_140015180(0x143b94af8,puVar32);
    }
  }
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_578);
  return;
}

