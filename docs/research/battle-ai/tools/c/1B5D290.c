
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5d290(longlong param_1)

{
  int iVar1;
  int iVar2;
  longlong *plVar3;
  longlong *plVar4;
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
  longlong lVar18;
  ulonglong uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 *puVar22;
  longlong lVar23;
  longlong lVar24;
  undefined8 *puVar25;
  uint uVar26;
  int iVar27;
  uint uVar28;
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
  
  lVar18 = _DAT_142e98bc8;
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  iVar27 = 0;
  uStack_288 = 100000;
  auStack_284[0] = 0;
  uVar28 = 1;
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  uStack_54 = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  do {
    if ((ushort)((short)uVar28 - 1U) < 500) {
      uVar26 = uVar28 & 0xffff;
      if (500 < (ulonglong)uVar26) {
        FUN_140584f70();
        pcVar5 = (code *)swi(3);
        (*pcVar5)();
        return;
      }
      plVar4 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (ulonglong)uVar26 * 8);
      if ((((plVar4 != (longlong *)0x0) &&
           (cVar17 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar17 != '\0')) &&
          (((byte)(*(char *)((longlong)plVar4 + 0xc) - 9U) < 3 ||
           ((cVar17 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar17 == '\0' || (plVar4[5] != 0))))))
         && ((*(byte *)((ulonglong)(uVar26 >> 3) + 0x71e8 + lVar18) & '\x01' << ((byte)uVar26 & 7))
             != 0)) {
        iVar27 = iVar27 + 1;
      }
    }
    uVar28 = uVar28 + 1;
  } while ((int)uVar28 < 0x1f5);
  iVar1 = *(int *)(param_1 + 8);
  iVar2 = *(int *)(param_1 + 0xc);
  if (iVar1 == 0) {
    uStack_54 = (uint)(iVar27 < iVar2);
  }
  else if (iVar1 == 1) {
    uStack_54 = (uint)(iVar27 <= iVar2);
  }
  else if (iVar1 == 2) {
    uStack_54 = (uint)(iVar27 == iVar2);
  }
  else if (iVar1 == 3) {
    uStack_54 = (uint)(iVar2 <= iVar27);
  }
  else if (iVar1 == 4) {
    uStack_54 = (uint)(iVar2 < iVar27);
  }
  else {
    uStack_54 = 0;
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar3 == (longlong *)0x0) ||
     (cVar17 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar17 == '\0')) {
    lVar18 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar18 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13f +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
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
  _DAT_142c65d74 = iVar27;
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
  uVar20 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30eda);
  uVar21 = FUN_140014c70();
  FUN_140014c50(uVar21,auStack_284,0x2000,uVar20);
  puVar15 = (undefined8 *)&uStack_288;
  puVar16 = auStack_4c8;
  do {
    puVar25 = puVar16;
    puVar22 = puVar15;
    uVar20 = puVar22[1];
    uVar21 = puVar22[2];
    uVar13 = puVar22[3];
    *puVar25 = *puVar22;
    puVar25[1] = uVar20;
    uVar20 = puVar22[4];
    uVar14 = puVar22[5];
    puVar25[2] = uVar21;
    puVar25[3] = uVar13;
    uVar21 = puVar22[6];
    uVar13 = puVar22[7];
    puVar25[4] = uVar20;
    puVar25[5] = uVar14;
    uVar20 = puVar22[8];
    uVar14 = puVar22[9];
    puVar25[6] = uVar21;
    puVar25[7] = uVar13;
    uVar21 = puVar22[10];
    uVar13 = puVar22[0xb];
    puVar25[8] = uVar20;
    puVar25[9] = uVar14;
    uVar20 = puVar22[0xc];
    uVar14 = puVar22[0xd];
    puVar25[10] = uVar21;
    puVar25[0xb] = uVar13;
    uVar21 = puVar22[0xe];
    uVar13 = puVar22[0xf];
    puVar25[0xc] = uVar20;
    puVar25[0xd] = uVar14;
    puVar25[0xe] = uVar21;
    puVar25[0xf] = uVar13;
    lVar18 = lVar18 + -1;
    puVar15 = puVar22 + 0x10;
    puVar16 = puVar25 + 0x10;
  } while (lVar18 != 0);
  uVar20 = puVar22[0x11];
  iVar27 = *(int *)(param_1 + 4);
  uVar21 = puVar22[0x12];
  uVar13 = puVar22[0x13];
  puVar25[0x10] = puVar22[0x10];
  puVar25[0x11] = uVar20;
  uVar30 = *(undefined4 *)(puVar22 + 0x14);
  uVar6 = *(undefined4 *)((longlong)puVar22 + 0xa4);
  uVar7 = *(undefined4 *)(puVar22 + 0x15);
  uVar8 = *(undefined4 *)((longlong)puVar22 + 0xac);
  puVar25[0x12] = uVar21;
  puVar25[0x13] = uVar13;
  uVar9 = *(undefined4 *)(puVar22 + 0x16);
  uVar10 = *(undefined4 *)((longlong)puVar22 + 0xb4);
  uVar11 = *(undefined4 *)(puVar22 + 0x17);
  uVar12 = *(undefined4 *)((longlong)puVar22 + 0xbc);
  *(undefined4 *)(puVar25 + 0x14) = uVar30;
  *(undefined4 *)((longlong)puVar25 + 0xa4) = uVar6;
  *(undefined4 *)(puVar25 + 0x15) = uVar7;
  *(undefined4 *)((longlong)puVar25 + 0xac) = uVar8;
  *(undefined4 *)(puVar25 + 0x16) = uVar9;
  *(undefined4 *)((longlong)puVar25 + 0xb4) = uVar10;
  *(undefined4 *)(puVar25 + 0x17) = uVar11;
  *(undefined4 *)((longlong)puVar25 + 0xbc) = uVar12;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,iVar27 != 0);
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_4f8);
  return;
}

