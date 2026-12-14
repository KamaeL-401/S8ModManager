
void FUN_141711320(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  char cVar3;
  byte bVar4;
  uint uVar5;
  uint uVar6;
  longlong *plVar7;
  longlong lVar8;
  byte bVar9;
  undefined8 uVar10;
  longlong *plStack_20;
  undefined8 uStack_18;
  longlong lStack_10;
  
  uVar10 = 0xfffffffffffffffe;
  plVar7 = *(longlong **)(param_1 + 0x10);
  *(longlong **)(param_1 + 0x10) = param_2;
  if (plVar7 == param_2) {
    return;
  }
  bVar4 = *(byte *)(param_1 + 0xed);
  if ((param_2 == (longlong *)0x0) ||
     (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 == '\0')) {
    bVar9 = 0xf;
  }
  else {
    bVar9 = *(byte *)(*(longlong *)(param_1 + 0x10) + 0xd);
  }
  if ((uint)bVar4 < (uint)bVar9) {
    return;
  }
  uVar5 = FUN_141790650(param_1);
  plStack_20 = (longlong *)0x0;
  uStack_18 = 0;
  plStack_20 = (longlong *)FUN_14015d890();
  FUN_141797b10(param_1,&plStack_20,0x66,param_4,uVar10);
  plVar2 = plStack_20;
  plVar7 = (longlong *)*plStack_20;
  if (plVar7 != plStack_20) {
    do {
      lStack_10 = plVar7[4];
      plVar7 = (longlong *)*plVar7;
    } while (plVar7 != plStack_20);
    uVar6 = (uint)lStack_10;
    if (uVar5 < (uint)lStack_10) goto LAB_1417113ef;
  }
  uVar6 = uVar5;
LAB_1417113ef:
  uVar6 = uVar6 + bVar9;
  uVar5 = (uint)bVar4;
  if (uVar6 <= bVar4) {
    uVar5 = uVar6;
  }
  bVar4 = (byte)uVar5;
  if (0xf < bVar4) {
    bVar4 = 0xf;
  }
  *(byte *)(param_1 + 0xed) = bVar4;
  plVar7 = (longlong *)*plStack_20;
  *plStack_20 = (longlong)plStack_20;
  plStack_20[1] = (longlong)plStack_20;
  while (plVar7 != plVar2) {
    plVar1 = (longlong *)*plVar7;
    lVar8 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x58))(*(longlong **)(lVar8 + 0x28),plVar7);
    plVar7 = plVar1;
  }
  lVar8 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x58))(*(longlong **)(lVar8 + 0x28),plVar2);
  return;
}

