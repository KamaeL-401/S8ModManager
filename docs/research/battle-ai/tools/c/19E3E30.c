
void FUN_1419e3e30(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong lVar6;
  int iVar7;
  undefined4 uVar8;
  bool bVar9;
  
  plVar1 = *(longlong **)(param_1 + 0x238);
  if ((longlong *)*plVar1 != (longlong *)0x0) {
    cVar2 = (**(code **)(*(longlong *)*plVar1 + 0x48))();
    if (cVar2 != '\0') {
      iVar7 = *(int *)(*plVar1 + 0xbc);
      goto LAB_1419e3e92;
    }
  }
  if ((longlong *)plVar1[1] != (longlong *)0x0) {
    cVar2 = (**(code **)(*(longlong *)plVar1[1] + 0x48))();
    if (cVar2 != '\0') {
      iVar7 = *(int *)(plVar1[1] + 500);
      goto LAB_1419e3e92;
    }
  }
  iVar7 = 0;
LAB_1419e3e92:
  iVar3 = FUN_14189c540(*(undefined8 *)(param_1 + 0x238));
  if (*(char *)(param_1 + 0x57a) == '\0') {
    iVar3 = iVar3 + *(int *)(param_1 + 0x5c0);
  }
  uVar4 = FUN_1417f4470();
  uVar4 = FUN_140014490(uVar4);
  uVar5 = FUN_140014c70();
  FUN_140014c50(uVar5,uVar4,0x2000,&UNK_1420a6e3c,iVar7);
  plVar1 = (longlong *)(param_1 + 0x140);
  FUN_141d17190(plVar1,0xe,uVar4,1);
  uVar4 = FUN_1417f4470();
  uVar4 = FUN_140014490(uVar4);
  uVar5 = FUN_140014c70();
  FUN_140014c50(uVar5,uVar4,0x2000,&UNK_1420a6e3c,iVar7 - iVar3);
  FUN_141d17190(plVar1,0x10,uVar4,1);
  uVar8 = 1;
  if (iVar3 != 0) {
    uVar8 = 9;
  }
  iVar7 = 0x10;
  lVar6 = FUN_141d15440();
  if ((iVar7 < 0) || (*(int *)(param_1 + 0x150) <= iVar7)) {
    bVar9 = false;
  }
  else {
    bVar9 = *(longlong *)(*(longlong *)(param_1 + 0x148) + (longlong)iVar7 * 8) != 0;
  }
  if (bVar9) {
    FUN_141d167b0(*(undefined8 *)(*(longlong *)(param_1 + 0x148) + (longlong)iVar7 * 8),uVar8);
  }
  if ((lVar6 != 0) && (*(int *)((longlong)iVar7 * 0x60 + *plVar1) == 0x15)) {
    FUN_141d167b0(*(undefined8 *)(lVar6 + 0x140),uVar8);
  }
  return;
}

