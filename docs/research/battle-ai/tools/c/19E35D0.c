
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419e35d0(longlong param_1)

{
  byte bVar1;
  byte bVar2;
  float fVar3;
  float fVar4;
  char cVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  longlong *plVar9;
  undefined8 uVar10;
  longlong *plVar11;
  longlong *plVar12;
  undefined8 *puVar13;
  longlong lVar14;
  undefined2 uVar15;
  int iVar16;
  int *piVar17;
  undefined2 uVar18;
  uint uVar19;
  uint uVar20;
  longlong lVar21;
  undefined1 auStack_a8 [32];
  int iStack_88;
  int iStack_78;
  int aiStack_70 [4];
  int aiStack_60 [4];
  ulonglong uStack_50;
  
  uStack_50 = _DAT_142c03448 ^ (ulonglong)auStack_a8;
  if (*(int *)(*(longlong *)(param_1 + 0x238) + 0x20) - 1U < 2) {
    lVar21 = 0x590;
    uVar20 = 0x5a0;
  }
  else {
    lVar21 = 0x598;
    uVar20 = 0x5a8;
  }
  plVar12 = *(longlong **)(param_1 + lVar21);
  if ((plVar12 == (longlong *)0x0) ||
     (cVar5 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar5 == '\0')) {
    lVar21 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar21 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar21 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 + lVar21) +
               lVar21;
    }
  }
  else {
    lVar21 = FUN_141713db0(plVar12);
  }
  lVar14 = param_1 + 0x140;
  FUN_141d17190(lVar14,0x3b,lVar21,1);
  plVar9 = (longlong *)FUN_141d15440(lVar14,0x3a);
  if (plVar9 == (longlong *)0x0) {
    plVar9 = (longlong *)func_0x000141d15980(lVar14);
  }
  uVar18 = 0x896;
  if ((plVar12 == (longlong *)0x0) ||
     (cVar5 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar5 == '\0')) {
    uVar15 = 0x896;
  }
  else {
    uVar15 = *(undefined2 *)((longlong)plVar12 + 0x2e);
  }
  (**(code **)(*plVar9 + 600))(plVar9,uVar15);
  fVar4 = _DAT_1427aace8;
  fVar3 = _DAT_1427aa48c;
  if ((plVar12 == (longlong *)0x0) ||
     (cVar5 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar5 == '\0')) {
    lVar21 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar21 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar21 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 + lVar21) +
               lVar21;
    }
  }
  else {
    bVar1 = *(byte *)((longlong)plVar12 + 0x119);
    lVar21 = FUN_140685840();
    iVar16 = *(int *)(lVar21 + 0x2d90);
    bVar2 = *(byte *)((longlong)plVar12 + 0xac);
    iVar6 = FUN_141795f20(plVar12,3,0,0);
    iVar7 = FUN_14175c360(plVar12,3,0);
    iVar8 = FUN_14175c6a0(plVar12,3);
    iStack_88 = iVar7 + iVar8 + iVar6 +
                (int)((float)bVar2 * (fVar4 - (float)iVar16 * (float)bVar1) * fVar3);
    if (iStack_88 < 2) {
      iStack_88 = 1;
    }
    uVar10 = FUN_1417f4470();
    lVar21 = FUN_140014490(uVar10);
    uVar10 = FUN_140014c70();
    FUN_140014c50(uVar10,lVar21,0x2000,&UNK_1420a6e3c);
  }
  FUN_141d17190(lVar14,0x48,lVar21,1);
  plVar9 = *(longlong **)(param_1 + (ulonglong)uVar20);
  if ((plVar9 == (longlong *)0x0) || (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 == '\0'))
  {
    lVar21 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar21 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar21 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 + lVar21) +
               lVar21;
    }
  }
  else {
    lVar21 = FUN_141713db0(plVar9);
  }
  FUN_141d17190(lVar14,0x3d,lVar21,1);
  plVar11 = (longlong *)FUN_141d15440(lVar14,0x3c);
  if (plVar11 == (longlong *)0x0) {
    plVar11 = (longlong *)func_0x000141d15980(lVar14);
  }
  if ((plVar9 != (longlong *)0x0) && (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0'))
  {
    uVar18 = *(undefined2 *)((longlong)plVar9 + 0x2e);
  }
  (**(code **)(*plVar11 + 600))(plVar11,uVar18);
  if ((plVar9 == (longlong *)0x0) || (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 == '\0'))
  {
    lVar21 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar21 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar21 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 + lVar21) +
               lVar21;
    }
  }
  else {
    bVar1 = *(byte *)((longlong)plVar9 + 0x119);
    lVar21 = FUN_140685840();
    iVar16 = *(int *)(lVar21 + 0x2d90);
    bVar2 = *(byte *)((longlong)plVar9 + 0xac);
    iVar6 = FUN_141795f20(plVar9,3,0,0);
    iVar7 = FUN_14175c360(plVar9,3,0);
    iVar8 = FUN_14175c6a0(plVar9,3);
    iVar16 = iVar7 + iVar8 + iVar6 +
             (int)((float)bVar2 * (fVar4 - (float)iVar16 * (float)bVar1) * fVar3);
    if (iVar16 < 2) {
      iVar16 = 1;
    }
    uVar10 = FUN_1417f4470();
    lVar21 = FUN_140014490(uVar10);
    uVar10 = FUN_140014c70();
    iStack_88 = iVar16;
    FUN_140014c50(uVar10,lVar21,0x2000,&UNK_1420a6e3c);
  }
  FUN_141d17190(lVar14,0x49,lVar21,1);
  uVar20 = 0;
  aiStack_70[0] = 0x40;
  aiStack_70[1] = 0x3f;
  aiStack_70[2] = 0x48;
  aiStack_60[0] = 0x41;
  aiStack_60[1] = 0x42;
  aiStack_60[2] = 0x49;
  if ((plVar12 == (longlong *)0x0) ||
     (cVar5 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar5 == '\0')) {
    iStack_78 = 0;
  }
  else {
    bVar1 = *(byte *)((longlong)plVar12 + 0x119);
    lVar21 = FUN_140685840();
    iVar16 = *(int *)(lVar21 + 0x2d90);
    bVar2 = *(byte *)((longlong)plVar12 + 0xac);
    iVar6 = FUN_141795f20(plVar12,3,0,0);
    iVar7 = FUN_14175c360(plVar12,3,0);
    iVar8 = FUN_14175c6a0(plVar12,3);
    iStack_78 = iVar8 + iVar7 + iVar6 +
                (int)((float)bVar2 * (fVar4 - (float)iVar16 * (float)bVar1) * fVar3);
    if (iStack_78 < 2) {
      iStack_78 = 1;
    }
  }
  iVar16 = 0;
  if ((plVar9 != (longlong *)0x0) && (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0'))
  {
    bVar1 = *(byte *)((longlong)plVar9 + 0x119);
    lVar21 = FUN_140685840();
    iVar16 = *(int *)(lVar21 + 0x2d90);
    bVar2 = *(byte *)((longlong)plVar9 + 0xac);
    iVar6 = FUN_141795f20(plVar9,3,0,0);
    iVar7 = FUN_14175c360(plVar9,3,0);
    iVar8 = FUN_14175c6a0(plVar9,3);
    iVar16 = iVar6 + iVar8 + iVar7 +
             (int)((float)bVar2 * (fVar4 - (float)iVar16 * (float)bVar1) * fVar3);
    if (iVar16 < 2) {
      iVar16 = 1;
    }
  }
  iVar6 = iStack_78;
  if ((iStack_78 == 0) || (iStack_78 < iVar16)) {
    uVar10 = 0x142c0a9d0;
    uVar19 = uVar20;
  }
  else {
    uVar10 = 0x142c0aa00;
    uVar19 = 1;
  }
  FUN_141d174b0(lVar14,0x40,uVar19);
  piVar17 = aiStack_70;
  uVar19 = uVar20;
  do {
    iVar7 = *piVar17;
    if (((-1 < iVar7) && (iVar7 < *(int *)(param_1 + 0x150))) &&
       (lVar21 = *(longlong *)(*(longlong *)(param_1 + 0x148) + (longlong)iVar7 * 8), lVar21 != 0))
    {
      FUN_141d10480(lVar21,uVar10);
    }
    uVar19 = uVar19 + 1;
    piVar17 = piVar17 + 1;
  } while (uVar19 < 3);
  if ((iVar16 == 0) || (iVar16 <= iVar6)) {
    lVar21 = 0x76;
    if (0x41 < *(int *)(param_1 + 0x150)) {
      plVar12 = (longlong *)FUN_141d15440(lVar14,0x41);
      if (plVar12 == (longlong *)0x0) {
        plVar12 = (longlong *)func_0x000141d15980(lVar14);
      }
      plVar9 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0x208);
      if ((plVar9 != (longlong *)0x0) &&
         ((puVar13 = (undefined8 *)(**(code **)(*plVar9 + 0x88))(plVar9,0,0),
          *(char *)((longlong)plVar9 + 0x112) != '\x01' ||
          (lVar14 = (**(code **)*puVar13)(puVar13), lVar14 != 0)))) {
        *(uint *)((longlong)plVar9 + 0x104) = *(uint *)((longlong)plVar9 + 0x104) | 0x40;
      }
      if (plVar12 != (longlong *)0x0) {
        (**(code **)(*plVar12 + 0x108))(plVar12,0);
      }
    }
  }
  else {
    FUN_141d174b0(lVar14,0x41,1);
    lVar21 = 0x79;
  }
  piVar17 = aiStack_60;
  do {
    iVar16 = *piVar17;
    if (((-1 < iVar16) && (iVar16 < *(int *)(param_1 + 0x150))) &&
       (lVar14 = *(longlong *)(*(longlong *)(param_1 + 0x148) + (longlong)iVar16 * 8), lVar14 != 0))
    {
      FUN_141d10480(lVar14,lVar21 * 0x10 + 0x142c0a270);
    }
    uVar20 = uVar20 + 1;
    piVar17 = piVar17 + 1;
  } while (uVar20 < 3);
  FUN_1412286e0(uStack_50 ^ (ulonglong)auStack_a8);
  return;
}

