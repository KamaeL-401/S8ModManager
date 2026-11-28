
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5bcf0(longlong param_1)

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
  longlong *plVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  char cVar15;
  uint uVar16;
  ulonglong uVar17;
  longlong lVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  uint uVar22;
  longlong lVar23;
  undefined8 *puVar24;
  uint uVar25;
  longlong *plVar26;
  undefined1 *puVar27;
  longlong lVar28;
  undefined4 uVar29;
  undefined1 auStack_4f8 [32];
  undefined4 uStack_4d8;
  undefined4 uStack_4d4;
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  uint uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  plVar26 = (longlong *)0x0;
  lVar28 = _DAT_142e98bc8 + 0x148;
  uStack_288 = 100000;
  auStack_284[0] = 0;
  uStack_50 = 0;
  uVar25 = 0;
  uStack_4c = 0;
  if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
     (cVar15 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar15 != '\0')) {
    uVar16 = uVar25;
    plVar12 = plVar26;
    if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar22 = **(uint **)(_DAT_142e98bc8 + 0x10);
      if ((_DAT_1434c8630 != 0) && (uVar22 < _DAT_1434c8660)) {
        plVar12 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar22 * 8);
      }
    }
    for (; plVar12 != (longlong *)0x0; plVar12 = (longlong *)plVar12[1]) {
      plVar2 = (longlong *)*plVar12;
      if ((plVar2 != (longlong *)0x0) &&
         (cVar15 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar15 != '\0')) {
        uStack_4d8 = 1;
        uVar16 = 1;
        uStack_4d4 = 0xb;
        do {
          if ((byte)((char)uVar16 - 3U) < 5) {
            uVar22 = (uVar16 & 0xff) - 1;
            if (((0x33 < *(byte *)(plVar2 + 1) - 1) || (10 < uVar22)) ||
               (*(byte *)((ulonglong)uVar22 + lVar28 + (ulonglong)(*(byte *)(plVar2 + 1) - 1) * 0xb)
                < 100)) goto LAB_141b5be30;
          }
          uVar16 = uVar16 + 1;
        } while (uVar16 != 0xb);
        plVar26 = (longlong *)(ulonglong)((int)plVar26 + 1);
      }
LAB_141b5be30:
      uVar16 = (uint)plVar26;
    }
    iVar1 = *(int *)(param_1 + 8);
    uVar22 = *(uint *)(param_1 + 0xc);
    if (iVar1 == 0) {
      uVar25 = (uint)((int)uVar16 < (int)uVar22);
    }
    else if (iVar1 == 1) {
      uVar25 = (uint)((int)uVar16 <= (int)uVar22);
    }
    else if (iVar1 == 2) {
      uVar25 = (uint)(uVar16 == uVar22);
    }
    else if (iVar1 == 3) {
      uVar25 = (uint)((int)uVar22 <= (int)uVar16);
    }
    else if (iVar1 == 4) {
      uVar25 = (uint)((int)uVar22 < (int)uVar16);
    }
    uStack_54 = uVar25;
    FUN_141720240(&DAT_142c64650);
    auStack_48[0] = 0x30d50;
    lVar28 = 4;
    auStack_48[1] = 0x30d4f;
    uVar17 = (ulonglong)*(uint *)(param_1 + 8);
    if (4 < *(uint *)(param_1 + 8)) {
      uVar17 = 4;
    }
    auStack_48[2] = 0x30d4e;
    auStack_48[3] = 0x30d4d;
    auStack_48[4] = 0x30d4c;
    lVar18 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar17]);
    puVar27 = (undefined1 *)0x142c65d98;
    for (lVar23 = 0x200; lVar23 != 0; lVar23 = lVar23 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar18 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c65d98,0x1fe,lVar18);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 0xc);
    _DAT_142c65d74 = uVar16;
    uVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e6e);
    uVar20 = FUN_140014c70();
    FUN_140014c50(uVar20,auStack_284,0x2000,uVar19);
    puVar13 = auStack_4c8;
    puVar14 = (undefined8 *)&uStack_288;
    do {
      puVar24 = puVar14;
      puVar21 = puVar13;
      uVar19 = puVar24[1];
      uVar20 = puVar24[2];
      uVar10 = puVar24[3];
      *puVar21 = *puVar24;
      puVar21[1] = uVar19;
      uVar19 = puVar24[4];
      uVar11 = puVar24[5];
      puVar21[2] = uVar20;
      puVar21[3] = uVar10;
      uVar20 = puVar24[6];
      uVar10 = puVar24[7];
      puVar21[4] = uVar19;
      puVar21[5] = uVar11;
      uVar19 = puVar24[8];
      uVar11 = puVar24[9];
      puVar21[6] = uVar20;
      puVar21[7] = uVar10;
      uVar20 = puVar24[10];
      uVar10 = puVar24[0xb];
      puVar21[8] = uVar19;
      puVar21[9] = uVar11;
      uVar19 = puVar24[0xc];
      uVar11 = puVar24[0xd];
      puVar21[10] = uVar20;
      puVar21[0xb] = uVar10;
      uVar20 = puVar24[0xe];
      uVar10 = puVar24[0xf];
      puVar21[0xc] = uVar19;
      puVar21[0xd] = uVar11;
      puVar21[0xe] = uVar20;
      puVar21[0xf] = uVar10;
      lVar28 = lVar28 + -1;
      puVar13 = puVar21 + 0x10;
      puVar14 = puVar24 + 0x10;
    } while (lVar28 != 0);
    uVar19 = puVar24[0x11];
    iVar1 = *(int *)(param_1 + 4);
    uVar20 = puVar24[0x12];
    uVar10 = puVar24[0x13];
    puVar21[0x10] = puVar24[0x10];
    puVar21[0x11] = uVar19;
    uVar29 = *(undefined4 *)(puVar24 + 0x14);
    uVar3 = *(undefined4 *)((longlong)puVar24 + 0xa4);
    uVar4 = *(undefined4 *)(puVar24 + 0x15);
    uVar5 = *(undefined4 *)((longlong)puVar24 + 0xac);
    puVar21[0x12] = uVar20;
    puVar21[0x13] = uVar10;
    uVar6 = *(undefined4 *)(puVar24 + 0x16);
    uVar7 = *(undefined4 *)((longlong)puVar24 + 0xb4);
    uVar8 = *(undefined4 *)(puVar24 + 0x17);
    uVar9 = *(undefined4 *)((longlong)puVar24 + 0xbc);
    *(undefined4 *)(puVar21 + 0x14) = uVar29;
    *(undefined4 *)((longlong)puVar21 + 0xa4) = uVar3;
    *(undefined4 *)(puVar21 + 0x15) = uVar4;
    *(undefined4 *)((longlong)puVar21 + 0xac) = uVar5;
    *(undefined4 *)(puVar21 + 0x16) = uVar6;
    *(undefined4 *)((longlong)puVar21 + 0xb4) = uVar7;
    *(undefined4 *)(puVar21 + 0x17) = uVar8;
    *(undefined4 *)((longlong)puVar21 + 0xbc) = uVar9;
    FUN_141b46c80(_DAT_142e9c960,auStack_4c8,iVar1 != 0);
  }
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_4f8);
  return;
}

