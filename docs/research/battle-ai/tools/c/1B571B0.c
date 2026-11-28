
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b571b0(longlong param_1)

{
  byte bVar1;
  int iVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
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
  undefined8 *puVar21;
  undefined8 uVar22;
  longlong *plVar23;
  undefined1 *puVar24;
  undefined4 uVar25;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  undefined4 uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  plVar23 = (longlong *)0x0;
  uStack_258 = 100000;
  auStack_254[0] = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  uStack_24 = FUN_140660cf0();
  bVar1 = *(byte *)(param_1 + 8);
  if ((byte)(bVar1 - 1) < 0x14) {
    if (0x14 < (ulonglong)bVar1) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x5855e0 + (ulonglong)bVar1 * 8);
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar23 == (longlong *)0x0) ||
     (cVar15 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar15 == '\0')) {
    lVar17 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) != '\x01') ||
       ((_DAT_142c643a0 == 0 || (*(char *)(_DAT_142c643a0 + 0x14) != '\0')))) goto LAB_141b572c1;
    lVar20 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7;
    lVar17 = _DAT_142c643a0;
  }
  else {
    uVar16 = *(short *)((longlong)plVar23 + 10) + 0x4bc7;
    lVar17 = _DAT_142c0a268;
    if ((((0x5823 < uVar16) || (*(char *)(_DAT_142c64390 + 0xc) != '\x01')) || (_DAT_142c64390 == 0)
        ) || (*(char *)(_DAT_142c64390 + 0x14) != '\0')) goto LAB_141b572c1;
    lVar20 = (ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar16;
    lVar17 = _DAT_142c64390;
  }
  lVar17 = (ulonglong)*(uint *)(lVar20 + (ulonglong)*(uint *)(lVar17 + 0x10) + lVar17) +
           (ulonglong)*(uint *)(lVar17 + 0x10) + lVar17;
LAB_141b572c1:
  puVar24 = (undefined1 *)0x142c65d98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65d98,0x1fe,lVar17);
  }
  if ((_DAT_142e99c98 == 0) || (cVar15 = *(char *)(_DAT_142e99c98 + 0x188), cVar15 == -1)) {
    cVar15 = FUN_1416ac280();
  }
  if (cVar15 == '\x01') {
    uVar22 = 0x30d6f;
    if (*(int *)(param_1 + 4) != 0) {
      uVar22 = 0x30d70;
    }
  }
  else {
    uVar22 = 0x30d6d;
    if (*(int *)(param_1 + 4) != 0) {
      uVar22 = 0x30d6e;
    }
  }
  lVar17 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  puVar24 = (undefined1 *)0x142c65f98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65f98,0x1fe,lVar17);
  }
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30d7b);
  uVar18 = FUN_140014c70();
  FUN_140014c50(uVar18,auStack_254,0x2000,uVar22);
  lVar17 = 4;
  puVar13 = auStack_498;
  puVar14 = (undefined8 *)&uStack_258;
  do {
    puVar21 = puVar14;
    puVar19 = puVar13;
    uVar22 = puVar21[1];
    uVar18 = puVar21[2];
    uVar11 = puVar21[3];
    *puVar19 = *puVar21;
    puVar19[1] = uVar22;
    uVar22 = puVar21[4];
    uVar12 = puVar21[5];
    puVar19[2] = uVar18;
    puVar19[3] = uVar11;
    uVar18 = puVar21[6];
    uVar11 = puVar21[7];
    puVar19[4] = uVar22;
    puVar19[5] = uVar12;
    uVar22 = puVar21[8];
    uVar12 = puVar21[9];
    puVar19[6] = uVar18;
    puVar19[7] = uVar11;
    uVar18 = puVar21[10];
    uVar11 = puVar21[0xb];
    puVar19[8] = uVar22;
    puVar19[9] = uVar12;
    uVar22 = puVar21[0xc];
    uVar12 = puVar21[0xd];
    puVar19[10] = uVar18;
    puVar19[0xb] = uVar11;
    uVar18 = puVar21[0xe];
    uVar11 = puVar21[0xf];
    puVar19[0xc] = uVar22;
    puVar19[0xd] = uVar12;
    puVar19[0xe] = uVar18;
    puVar19[0xf] = uVar11;
    lVar17 = lVar17 + -1;
    puVar13 = puVar19 + 0x10;
    puVar14 = puVar21 + 0x10;
  } while (lVar17 != 0);
  uVar22 = puVar21[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar18 = puVar21[0x12];
  uVar11 = puVar21[0x13];
  puVar19[0x10] = puVar21[0x10];
  puVar19[0x11] = uVar22;
  uVar25 = *(undefined4 *)(puVar21 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar5 = *(undefined4 *)(puVar21 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar21 + 0xac);
  puVar19[0x12] = uVar18;
  puVar19[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar21 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar9 = *(undefined4 *)(puVar21 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar19 + 0x14) = uVar25;
  *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar4;
  *(undefined4 *)(puVar19 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar19 + 0xac) = uVar6;
  *(undefined4 *)(puVar19 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar8;
  *(undefined4 *)(puVar19 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar2 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

