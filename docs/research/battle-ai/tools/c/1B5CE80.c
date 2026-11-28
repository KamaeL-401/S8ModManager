
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5ce80(longlong param_1)

{
  ushort uVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  bool bVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  char cVar16;
  int iVar17;
  longlong lVar18;
  ulonglong uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 *puVar22;
  longlong lVar23;
  longlong lVar24;
  undefined8 *puVar25;
  int iVar26;
  int iVar27;
  longlong *plVar28;
  undefined1 *puVar29;
  undefined4 uVar30;
  undefined1 auStack_4f8 [48];
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  uint uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  uStack_288 = 100000;
  auStack_284[0] = 0;
  uStack_50 = 0;
  lVar18 = _DAT_142e98bc8 + 0x71e8;
  uStack_4c = 0;
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  iVar27 = 1;
  lVar23 = _DAT_142e98bc8;
  iVar26 = 0;
  do {
    plVar28 = (longlong *)(lVar23 + 0x588ef0);
    bVar13 = true;
    if (plVar28 != (longlong *)(lVar23 + 0x589e98)) {
      do {
        plVar3 = (longlong *)*plVar28;
        if ((((plVar3 != (longlong *)0x0) &&
             (cVar16 = (**(code **)(*plVar3 + 0x48))(plVar3), lVar23 = _DAT_142e98bc8,
             cVar16 != '\0')) &&
            (((byte)(*(char *)((longlong)plVar3 + 0xc) - 9U) < 3 ||
             ((cVar16 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar16 == '\0' ||
              (lVar23 = _DAT_142e98bc8, plVar3[5] != 0)))))) &&
           ((lVar23 = _DAT_142e98bc8, *(char *)((longlong)plVar3 + 0xc) == (char)iVar27 &&
            (((cVar16 = (**(code **)(*plVar3 + 0x48))(plVar3), lVar23 = _DAT_142e98bc8,
              cVar16 == '\0' || (uVar1 = *(ushort *)(plVar3 + 1), 499 < (ushort)(uVar1 - 1))) ||
             ((*(byte *)((ulonglong)(uVar1 >> 3) + lVar18) & '\x01' << ((byte)uVar1 & 7)) == 0))))))
        {
          bVar13 = false;
          break;
        }
        plVar28 = plVar28 + 1;
      } while (plVar28 != (longlong *)(lVar23 + 0x589e98));
    }
    iVar17 = iVar26 + 1;
    if (!bVar13) {
      iVar17 = iVar26;
    }
    iVar27 = iVar27 + 1;
    iVar26 = iVar17;
    if (0xb < iVar27) {
      iVar26 = *(int *)(param_1 + 8);
      iVar27 = *(int *)(param_1 + 0xc);
      if (iVar26 == 0) {
        uStack_54 = (uint)(iVar17 < iVar27);
      }
      else if (iVar26 == 1) {
        uStack_54 = (uint)(iVar17 <= iVar27);
      }
      else if (iVar26 == 2) {
        uStack_54 = (uint)(iVar17 == iVar27);
      }
      else if (iVar26 == 3) {
        uStack_54 = (uint)(iVar27 <= iVar17);
      }
      else if (iVar26 == 4) {
        uStack_54 = (uint)(iVar27 < iVar17);
      }
      else {
        uStack_54 = 0;
      }
      FUN_141720240(&DAT_142c64650);
      if ((plVar2 == (longlong *)0x0) ||
         (cVar16 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar16 == '\0')) {
        lVar18 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar18 = (ulonglong)
                   *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13f + _DAT_142c643a0 +
                            (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                   (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
        }
      }
      else {
        lVar18 = FUN_141b44e40(0x235b);
      }
      puVar29 = (undefined1 *)0x142c65d98;
      for (lVar23 = 0x200; lVar23 != 0; lVar23 = lVar23 + -1) {
        *puVar29 = 0;
        puVar29 = puVar29 + 1;
      }
      if (lVar18 != 0) {
        FUN_140014c70();
        uVar30 = FUN_140014c70();
        FUN_140014510(uVar30,0x142c65d98,0x1fe,lVar18);
      }
      _DAT_142c65d70 = *(undefined4 *)(param_1 + 0xc);
      lVar18 = 4;
      _DAT_142c65d78 = 0;
      _DAT_142c65d80 = 0;
      auStack_48[0] = 0x30d5a;
      uVar19 = (ulonglong)*(uint *)(param_1 + 8);
      if (4 < *(uint *)(param_1 + 8)) {
        uVar19 = 4;
      }
      auStack_48[1] = 0x30d59;
      auStack_48[2] = 0x30d58;
      auStack_48[3] = 0x30d57;
      auStack_48[4] = 0x30d56;
      _DAT_142c65d74 = iVar17;
      lVar23 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar19]);
      puVar29 = (undefined1 *)0x142c65f98;
      for (lVar24 = 0x200; lVar24 != 0; lVar24 = lVar24 + -1) {
        *puVar29 = 0;
        puVar29 = puVar29 + 1;
      }
      if (lVar23 != 0) {
        FUN_140014c70();
        uVar30 = FUN_140014c70();
        FUN_140014510(uVar30,0x142c65f98,0x1fe,lVar23);
      }
      uVar20 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30edb);
      uVar21 = FUN_140014c70();
      FUN_140014c50(uVar21,auStack_284,0x2000,uVar20);
      puVar14 = auStack_4c8;
      puVar15 = (undefined8 *)&uStack_288;
      do {
        puVar25 = puVar15;
        puVar22 = puVar14;
        uVar20 = puVar25[1];
        uVar21 = puVar25[2];
        uVar11 = puVar25[3];
        *puVar22 = *puVar25;
        puVar22[1] = uVar20;
        uVar20 = puVar25[4];
        uVar12 = puVar25[5];
        puVar22[2] = uVar21;
        puVar22[3] = uVar11;
        uVar21 = puVar25[6];
        uVar11 = puVar25[7];
        puVar22[4] = uVar20;
        puVar22[5] = uVar12;
        uVar20 = puVar25[8];
        uVar12 = puVar25[9];
        puVar22[6] = uVar21;
        puVar22[7] = uVar11;
        uVar21 = puVar25[10];
        uVar11 = puVar25[0xb];
        puVar22[8] = uVar20;
        puVar22[9] = uVar12;
        uVar20 = puVar25[0xc];
        uVar12 = puVar25[0xd];
        puVar22[10] = uVar21;
        puVar22[0xb] = uVar11;
        uVar21 = puVar25[0xe];
        uVar11 = puVar25[0xf];
        puVar22[0xc] = uVar20;
        puVar22[0xd] = uVar12;
        puVar22[0xe] = uVar21;
        puVar22[0xf] = uVar11;
        lVar18 = lVar18 + -1;
        puVar14 = puVar22 + 0x10;
        puVar15 = puVar25 + 0x10;
      } while (lVar18 != 0);
      uVar20 = puVar25[0x11];
      iVar26 = *(int *)(param_1 + 4);
      uVar21 = puVar25[0x12];
      uVar11 = puVar25[0x13];
      puVar22[0x10] = puVar25[0x10];
      puVar22[0x11] = uVar20;
      uVar30 = *(undefined4 *)(puVar25 + 0x14);
      uVar4 = *(undefined4 *)((longlong)puVar25 + 0xa4);
      uVar5 = *(undefined4 *)(puVar25 + 0x15);
      uVar6 = *(undefined4 *)((longlong)puVar25 + 0xac);
      puVar22[0x12] = uVar21;
      puVar22[0x13] = uVar11;
      uVar7 = *(undefined4 *)(puVar25 + 0x16);
      uVar8 = *(undefined4 *)((longlong)puVar25 + 0xb4);
      uVar9 = *(undefined4 *)(puVar25 + 0x17);
      uVar10 = *(undefined4 *)((longlong)puVar25 + 0xbc);
      *(undefined4 *)(puVar22 + 0x14) = uVar30;
      *(undefined4 *)((longlong)puVar22 + 0xa4) = uVar4;
      *(undefined4 *)(puVar22 + 0x15) = uVar5;
      *(undefined4 *)((longlong)puVar22 + 0xac) = uVar6;
      *(undefined4 *)(puVar22 + 0x16) = uVar7;
      *(undefined4 *)((longlong)puVar22 + 0xb4) = uVar8;
      *(undefined4 *)(puVar22 + 0x17) = uVar9;
      *(undefined4 *)((longlong)puVar22 + 0xbc) = uVar10;
      FUN_141b46c80(_DAT_142e9c960,auStack_4c8,iVar26 != 0);
      FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_4f8);
      return;
    }
  } while( true );
}

