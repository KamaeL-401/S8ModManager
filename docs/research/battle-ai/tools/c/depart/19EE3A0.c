
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419ee3a0(longlong param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  ulonglong uVar10;
  longlong lVar11;
  undefined4 uVar12;
  int iVar13;
  undefined4 uVar14;
  uint uVar15;
  undefined4 uVar16;
  bool bVar17;
  
  plVar2 = *(longlong **)(param_1 + 0x248);
  uVar15 = 0;
  iVar13 = 0;
  if (((longlong *)*plVar2 == (longlong *)0x0) ||
     (cVar4 = (**(code **)(*(longlong *)*plVar2 + 0x48))(), cVar4 == '\0')) {
    iVar6 = iVar13;
    if (((longlong *)plVar2[1] != (longlong *)0x0) &&
       (cVar4 = (**(code **)(*(longlong *)plVar2[1] + 0x48))(), cVar4 != '\0')) {
      iVar6 = *(int *)(plVar2[1] + 500);
    }
  }
  else {
    iVar6 = *(int *)(*plVar2 + 0xbc);
  }
  plVar2 = (longlong *)(param_1 + 600);
  iVar5 = FUN_14189c540(plVar2);
  iVar5 = iVar5 + *(int *)(param_1 + 0x254);
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  uVar9 = FUN_140014c70();
  FUN_140014c50(uVar9,uVar8,0x2000,&UNK_1420a6e3c,iVar6);
  plVar1 = (longlong *)(param_1 + 0x140);
  FUN_141d17190(plVar1,0x62,uVar8);
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  uVar9 = FUN_140014c70();
  FUN_140014c50(uVar9,uVar8,0x2000,&UNK_1420a6e3c,iVar6 - iVar5);
  FUN_141d17190(plVar1,100,uVar8);
  uVar16 = 9;
  uVar8 = 1;
  if (iVar5 != 0) {
    uVar8 = 9;
  }
  FUN_141d17280(plVar1,100,uVar8);
  plVar3 = *(longlong **)(param_1 + 0x248);
  if (((longlong *)*plVar3 == (longlong *)0x0) ||
     (cVar4 = (**(code **)(*(longlong *)*plVar3 + 0x48))(), cVar4 == '\0')) {
    iVar6 = iVar13;
    if (((longlong *)plVar3[1] != (longlong *)0x0) &&
       (cVar4 = (**(code **)(*(longlong *)plVar3[1] + 0x48))(), cVar4 != '\0')) {
      iVar6 = *(int *)(plVar3[1] + 0x1f8);
    }
  }
  else {
    iVar6 = *(int *)(*plVar3 + 0xc0);
  }
  iVar5 = FUN_14189c5e0(plVar2);
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  uVar9 = FUN_140014c70();
  FUN_140014c50(uVar9,uVar8,0x2000,&UNK_1420a6e3c,iVar6);
  FUN_141d17190(plVar1,0x66,uVar8);
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  uVar9 = FUN_140014c70();
  uVar14 = 1;
  if (iVar5 != 0) {
    uVar14 = 9;
  }
  FUN_140014c50(uVar9,uVar8,0x2000,&UNK_1420a6e3c,iVar6 - iVar5);
  FUN_141d17190(plVar1,0x68,uVar8);
  FUN_141d17280(plVar1,0x68,uVar14);
  iVar6 = FUN_1418991b0(plVar2);
  uVar7 = FUN_1418991b0(plVar2);
  if (uVar7 == 0) {
LAB_1419ee606:
    uVar14 = 9;
    if (iVar6 != 0) goto LAB_1419ee612;
  }
  else {
    uVar10 = FUN_141899240(plVar2);
    uVar15 = (uint)((uVar10 & 0xffffffff) / (ulonglong)uVar7);
    if (0x1e < uVar15) {
      uVar15 = 0x1e;
    }
    if (uVar15 < 0x1e) goto LAB_1419ee606;
  }
  uVar14 = 1;
LAB_1419ee612:
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  lVar11 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar11 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x244 +
                       (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
  }
  uVar9 = FUN_140014c70();
  FUN_140014c50(uVar9,uVar8,0x2000,lVar11,uVar15);
  if ((_DAT_142e99c98 == 0) || (cVar4 = *(char *)(_DAT_142e99c98 + 0x188), cVar4 == -1)) {
    cVar4 = FUN_1416ac280();
  }
  uVar12 = 0xab;
  if (cVar4 != '\x01') {
    uVar12 = 0x69;
  }
  FUN_141d17190(plVar1,uVar12,uVar8,1);
  FUN_141d17280(plVar1,uVar12,uVar14);
  if (((longlong *)*plVar2 == (longlong *)0x0) ||
     (cVar4 = (**(code **)(*(longlong *)*plVar2 + 0x48))(), cVar4 == '\0')) {
    if ((*(longlong **)(param_1 + 0x260) != (longlong *)0x0) &&
       (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x260) + 0x48))(), cVar4 != '\0')) {
      iVar13 = *(int *)(*(longlong *)(param_1 + 0x260) + 0x1fc);
    }
  }
  else {
    iVar13 = *(int *)(*plVar2 + 0xc4);
  }
  iVar6 = FUN_14189d160(plVar2);
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  uVar9 = FUN_140014c70();
  FUN_140014c50(uVar9,uVar8,0x2000,&UNK_1420a6e3c,iVar13);
  FUN_141d17190(plVar1,0x6b,uVar8);
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  uVar9 = FUN_140014c70();
  if (iVar6 == 0) {
    uVar16 = 1;
  }
  FUN_140014c50(uVar9,uVar8,0x2000,&UNK_1420a6e3c,iVar13 - iVar6);
  FUN_141d17190(plVar1,0x6d,uVar8);
  iVar13 = 0x6d;
  lVar11 = FUN_141d15440();
  if ((iVar13 < 0) || (*(int *)(param_1 + 0x150) <= iVar13)) {
    bVar17 = false;
  }
  else {
    bVar17 = *(longlong *)(*(longlong *)(param_1 + 0x148) + (longlong)iVar13 * 8) != 0;
  }
  if (bVar17) {
    FUN_141d167b0(*(undefined8 *)(*(longlong *)(param_1 + 0x148) + (longlong)iVar13 * 8),uVar16);
  }
  if ((lVar11 != 0) && (*(int *)((longlong)iVar13 * 0x60 + *plVar1) == 0x15)) {
    FUN_141d167b0(*(undefined8 *)(lVar11 + 0x140),uVar16);
  }
  return;
}

