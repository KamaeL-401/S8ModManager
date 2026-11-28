
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b798d0(longlong param_1)

{
  int iVar1;
  int iVar2;
  longlong *plVar3;
  code *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  byte bVar9;
  char cVar10;
  ushort uVar11;
  int iVar12;
  undefined8 uVar13;
  longlong lVar14;
  undefined8 *puVar15;
  longlong lVar16;
  undefined8 *puVar17;
  undefined8 uVar18;
  undefined1 *puVar19;
  undefined4 uVar20;
  undefined1 auStack_518 [40];
  undefined8 uStack_4f0;
  undefined1 auStack_4e8 [64];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_4f0 = 0xfffffffffffffffe;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_518;
  uStack_268 = 100000;
  uVar18 = 0;
  auStack_264[0] = 0;
  iVar12 = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar11 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar11 - 1) < 0x1450) {
    uVar18 = *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar11 * 8);
  }
  bVar9 = FUN_141b45980(*(undefined4 *)(param_1 + 8));
  if ((byte)(bVar9 - 1) < 0x78) {
    if (0x78 < (ulonglong)bVar9) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    plVar3 = *(longlong **)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar9 * 8);
    if ((plVar3 != (longlong *)0x0) &&
       (cVar10 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar10 != '\0')) {
      uVar13 = FUN_14170f940(plVar3,auStack_4e8);
      iVar12 = FUN_140123910(uVar13);
      iVar1 = *(int *)(param_1 + 0x10);
      iVar2 = *(int *)(param_1 + 0xc);
      if (iVar2 == 0) {
        uStack_34 = (uint)(iVar12 < iVar1);
      }
      else if (iVar2 == 1) {
        uStack_34 = (uint)(iVar12 <= iVar1);
      }
      else if (iVar2 == 2) {
        uStack_34 = (uint)(iVar12 == iVar1);
      }
      else if (iVar2 == 3) {
        uStack_34 = (uint)(iVar1 <= iVar12);
      }
      else if (iVar2 == 4) {
        uStack_34 = (uint)(iVar1 < iVar12);
      }
    }
  }
  FUN_141720240(&DAT_142c64650);
  lVar14 = FUN_141b44550(uVar18);
  puVar19 = (undefined1 *)0x142c65d98;
  for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar19 = 0;
    puVar19 = puVar19 + 1;
  }
  if (lVar14 != 0) {
    FUN_140014c70();
    uVar20 = FUN_140014c70();
    FUN_140014510(uVar20,0x142c65d98,0x1fe,lVar14);
  }
  lVar14 = FUN_141b4c3e0(*(undefined4 *)(param_1 + 0xc));
  puVar19 = (undefined1 *)0x142c65f98;
  for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar19 = 0;
    puVar19 = puVar19 + 1;
  }
  if (lVar14 != 0) {
    FUN_140014c70();
    uVar20 = FUN_140014c70();
    FUN_140014510(uVar20,0x142c65f98,0x1fe,lVar14);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
  _DAT_142c65d74 = iVar12;
  cVar10 = FUN_141b4be90();
  if (cVar10 == '\0') {
    uVar18 = 0x30de7;
  }
  else if ((*(int *)(param_1 + 0xc) - 1U & 0xfffffffd) == 0) {
    uVar18 = 0x30de9;
  }
  else {
    uVar18 = 0x30de8;
  }
  uVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar18);
  uVar13 = FUN_140014c70();
  FUN_140014c50(uVar13,auStack_264,0x2000,uVar18);
  lVar14 = 4;
  puVar7 = auStack_4a8;
  puVar8 = (undefined8 *)&uStack_268;
  do {
    puVar17 = puVar8;
    puVar15 = puVar7;
    uVar18 = puVar17[1];
    *puVar15 = *puVar17;
    puVar15[1] = uVar18;
    uVar18 = puVar17[3];
    puVar15[2] = puVar17[2];
    puVar15[3] = uVar18;
    uVar18 = puVar17[5];
    puVar15[4] = puVar17[4];
    puVar15[5] = uVar18;
    uVar18 = puVar17[7];
    puVar15[6] = puVar17[6];
    puVar15[7] = uVar18;
    uVar18 = puVar17[9];
    puVar15[8] = puVar17[8];
    puVar15[9] = uVar18;
    uVar18 = puVar17[0xb];
    puVar15[10] = puVar17[10];
    puVar15[0xb] = uVar18;
    uVar18 = puVar17[0xd];
    puVar15[0xc] = puVar17[0xc];
    puVar15[0xd] = uVar18;
    uVar18 = puVar17[0xf];
    puVar15[0xe] = puVar17[0xe];
    puVar15[0xf] = uVar18;
    lVar14 = lVar14 + -1;
    puVar7 = puVar15 + 0x10;
    puVar8 = puVar17 + 0x10;
  } while (lVar14 != 0);
  uVar18 = puVar17[0x11];
  puVar15[0x10] = puVar17[0x10];
  puVar15[0x11] = uVar18;
  uVar18 = puVar17[0x13];
  puVar15[0x12] = puVar17[0x12];
  puVar15[0x13] = uVar18;
  uVar20 = *(undefined4 *)((longlong)puVar17 + 0xa4);
  uVar5 = *(undefined4 *)(puVar17 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar17 + 0xac);
  *(undefined4 *)(puVar15 + 0x14) = *(undefined4 *)(puVar17 + 0x14);
  *(undefined4 *)((longlong)puVar15 + 0xa4) = uVar20;
  *(undefined4 *)(puVar15 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar15 + 0xac) = uVar6;
  uVar20 = *(undefined4 *)((longlong)puVar17 + 0xb4);
  uVar5 = *(undefined4 *)(puVar17 + 0x17);
  uVar6 = *(undefined4 *)((longlong)puVar17 + 0xbc);
  *(undefined4 *)(puVar15 + 0x16) = *(undefined4 *)(puVar17 + 0x16);
  *(undefined4 *)((longlong)puVar15 + 0xb4) = uVar20;
  *(undefined4 *)(puVar15 + 0x17) = uVar5;
  *(undefined4 *)((longlong)puVar15 + 0xbc) = uVar6;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,*(int *)(param_1 + 4) != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_518);
  return;
}

