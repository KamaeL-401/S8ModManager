
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b813b0(longlong param_1)

{
  uint uVar1;
  int iVar2;
  longlong *plVar3;
  code *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  short *psVar15;
  undefined8 *puVar16;
  undefined8 *puVar17;
  byte bVar18;
  char cVar19;
  longlong lVar20;
  short *psVar21;
  undefined8 uVar22;
  undefined8 *puVar23;
  ulonglong uVar24;
  undefined8 uVar25;
  undefined8 *puVar26;
  ushort uVar27;
  uint uVar29;
  ulonglong uVar30;
  longlong lVar31;
  undefined1 auStack_4b8 [32];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  uint uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  short sVar28;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4b8;
  uVar1 = *(uint *)(param_1 + 8);
  uVar30 = 0;
  auStack_254[0] = 0;
  uStack_258 = 100000;
  uStack_20 = 0;
  uVar29 = 0;
  uStack_1c = 0;
  if (uVar1 < 100) {
    bVar18 = *(byte *)((ulonglong)uVar1 + 0x1ed580 + _DAT_142e98bc8);
  }
  else {
    bVar18 = 0;
  }
  uStack_24 = (uint)bVar18;
  switch(uVar1) {
  case 10:
    FUN_141720240(&DAT_142c64650);
    lVar20 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar20 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x102 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
    FUN_14171fea0(&DAT_142c64650,lVar20,0);
    uVar25 = 0x30da5;
    _DAT_142c65d70 = 1;
    break;
  case 0xb:
    FUN_141720240(&DAT_142c64650);
    uVar25 = 0x30da6;
    break;
  default:
    goto LAB_141b816a5;
  case 0xf:
    FUN_141720240(&DAT_142c64650);
    uVar25 = 0x30da7;
    break;
  case 0x10:
    FUN_141720240(&DAT_142c64650);
    plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    uVar24 = uVar30;
    if ((plVar3 != (longlong *)0x0) &&
       (cVar19 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar19 != '\0')) {
      uVar24 = plVar3[3];
    }
    uVar25 = FUN_141b447c0(uVar24);
    FUN_14171fea0(&DAT_142c64650,uVar25,0);
    _DAT_142c65d70 = 1;
    uVar25 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x21d0e8));
    FUN_14171fea0(&DAT_142c64650,uVar25,1);
    uVar25 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x21d288));
    FUN_14171fea0(&DAT_142c64650,uVar25,2);
    uVar25 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x21d2b0));
    FUN_14171fea0(&DAT_142c64650,uVar25,3);
    uVar25 = 0x30da8;
    break;
  case 0x11:
    FUN_141720240(&DAT_142c64650);
    _DAT_142c65d70 = 3;
    uRam0000000142c67198 = CONCAT22(uRam0000000142c67198._2_2_,0x1b8);
    uVar25 = 0x30da9;
    break;
  case 0x12:
    FUN_141720240(&DAT_142c64650);
    _DAT_142c65d70 = 1;
    uRam0000000142c67198 = CONCAT22(uRam0000000142c67198._2_2_,0x290);
    uVar25 = 0x30daa;
    break;
  case 0x17:
    FUN_141720240(&DAT_142c64650);
    uVar25 = 0x30dab;
    uRam0000000142c67198 = 0x2090303;
    break;
  case 0x2b:
    FUN_141720240(&DAT_142c64650);
    uRam0000000142c67198 = CONCAT22(uRam0000000142c67198._2_2_,0x254);
    uVar25 = FUN_141b44550(*(undefined8 *)(_DAT_142e98bc8 + 0x21dbb0));
    FUN_14171fea0(&DAT_142c64650,uVar25,0);
    uVar25 = 0x30dac;
  }
  uVar25 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar25);
  uVar22 = FUN_140014c70();
  FUN_140014c50(uVar22,auStack_254,0x2000,uVar25);
LAB_141b816a5:
  lVar20 = _DAT_142e9c960;
  if (*(int *)(param_1 + 8) - 0x32U < 0x32) {
    sVar28 = (short)*(int *)(param_1 + 8);
    uVar27 = sVar28 + 0x15f;
    uVar24 = uVar30;
    if ((ushort)(sVar28 + 0x15eU) < 600) {
      if (600 < (ulonglong)uVar27) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar24 = *(ulonglong *)(_DAT_142e98bc8 + 0x5759c0 + (ulonglong)uVar27 * 8);
    }
    psVar21 = (short *)FUN_14175fc40(uVar24);
    FUN_140014c70();
    if (psVar21 != (short *)0x0) {
      sVar28 = *psVar21;
      psVar15 = psVar21;
      while (sVar28 != 0) {
        psVar15 = psVar15 + 1;
        uVar29 = (int)uVar30 + 1;
        uVar30 = (ulonglong)uVar29;
        sVar28 = *psVar15;
      }
    }
    FUN_141720240(&DAT_142c64650);
    if (uVar29 == 0) {
      uVar25 = 0x30e8c;
    }
    else {
      FUN_14171fea0(&DAT_142c64650,psVar21,0);
      uVar25 = 0x30dad;
    }
    uVar25 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar25);
    uVar22 = FUN_140014c70();
    FUN_140014c50(uVar22,auStack_254,0x2000,uVar25);
    lVar20 = _DAT_142e9c960;
    *(ushort *)(_DAT_142e9c960 + 0x3b2) = uVar27;
  }
  lVar31 = 4;
  puVar16 = (undefined8 *)&uStack_258;
  puVar17 = auStack_498;
  do {
    puVar26 = puVar17;
    puVar23 = puVar16;
    uVar25 = puVar23[1];
    uVar22 = puVar23[2];
    uVar13 = puVar23[3];
    *puVar26 = *puVar23;
    puVar26[1] = uVar25;
    uVar25 = puVar23[4];
    uVar14 = puVar23[5];
    puVar26[2] = uVar22;
    puVar26[3] = uVar13;
    uVar22 = puVar23[6];
    uVar13 = puVar23[7];
    puVar26[4] = uVar25;
    puVar26[5] = uVar14;
    uVar25 = puVar23[8];
    uVar14 = puVar23[9];
    puVar26[6] = uVar22;
    puVar26[7] = uVar13;
    uVar22 = puVar23[10];
    uVar13 = puVar23[0xb];
    puVar26[8] = uVar25;
    puVar26[9] = uVar14;
    uVar25 = puVar23[0xc];
    uVar14 = puVar23[0xd];
    puVar26[10] = uVar22;
    puVar26[0xb] = uVar13;
    uVar22 = puVar23[0xe];
    uVar13 = puVar23[0xf];
    puVar26[0xc] = uVar25;
    puVar26[0xd] = uVar14;
    puVar26[0xe] = uVar22;
    puVar26[0xf] = uVar13;
    lVar31 = lVar31 + -1;
    puVar16 = puVar23 + 0x10;
    puVar17 = puVar26 + 0x10;
  } while (lVar31 != 0);
  uVar25 = puVar23[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar22 = puVar23[0x12];
  uVar13 = puVar23[0x13];
  puVar26[0x10] = puVar23[0x10];
  puVar26[0x11] = uVar25;
  uVar5 = *(undefined4 *)(puVar23 + 0x14);
  uVar6 = *(undefined4 *)((longlong)puVar23 + 0xa4);
  uVar7 = *(undefined4 *)(puVar23 + 0x15);
  uVar8 = *(undefined4 *)((longlong)puVar23 + 0xac);
  puVar26[0x12] = uVar22;
  puVar26[0x13] = uVar13;
  uVar9 = *(undefined4 *)(puVar23 + 0x16);
  uVar10 = *(undefined4 *)((longlong)puVar23 + 0xb4);
  uVar11 = *(undefined4 *)(puVar23 + 0x17);
  uVar12 = *(undefined4 *)((longlong)puVar23 + 0xbc);
  *(undefined4 *)(puVar26 + 0x14) = uVar5;
  *(undefined4 *)((longlong)puVar26 + 0xa4) = uVar6;
  *(undefined4 *)(puVar26 + 0x15) = uVar7;
  *(undefined4 *)((longlong)puVar26 + 0xac) = uVar8;
  *(undefined4 *)(puVar26 + 0x16) = uVar9;
  *(undefined4 *)((longlong)puVar26 + 0xb4) = uVar10;
  *(undefined4 *)(puVar26 + 0x17) = uVar11;
  *(undefined4 *)((longlong)puVar26 + 0xbc) = uVar12;
  FUN_141b46c80(lVar20,auStack_498,iVar2 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4b8);
  return;
}

