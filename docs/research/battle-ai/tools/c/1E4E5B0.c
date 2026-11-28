
void FUN_141e4e5b0(undefined4 *param_1,longlong *param_2)

{
  longlong *plVar1;
  bool bVar2;
  bool bVar3;
  char cVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong *plVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  plVar1 = *(longlong **)(param_1 + 0xc);
  if (plVar1 != (longlong *)0x0) {
    plVar6 = (longlong *)*plVar1;
    if (((plVar6 == (longlong *)0x0) ||
        (cVar4 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar4 == '\0')) || (plVar6 == param_2)) {
      bVar2 = false;
      uVar9 = 100;
    }
    else {
      bVar2 = true;
      lVar5 = FUN_140685840();
      uVar9 = *(undefined4 *)(lVar5 + 0x1774);
    }
    lVar5 = FUN_140685840();
    if (bVar2) {
      uVar8 = *(undefined4 *)(lVar5 + 6000);
    }
    else {
      uVar8 = *(undefined4 *)(lVar5 + 0x1764);
    }
    plVar7 = *(longlong **)(param_1 + 2);
    if ((plVar7 == (longlong *)0x0) ||
       (cVar4 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar4 == '\0')) {
      plVar7 = (longlong *)0x0;
    }
    else {
      plVar7 = (longlong *)plVar7[3];
    }
    if (((plVar7 == (longlong *)0x0) ||
        (cVar4 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar4 == '\0')) ||
       (((char)plVar7[0x3c] == '\0' && ((*(byte *)(plVar7 + 0x51) & 4) == 0)))) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) {
      FUN_141d5ba80(plVar1,plVar7);
    }
    else {
      if (!bVar2) {
        plVar6 = param_2;
      }
      FUN_141d5bb40(plVar1,plVar6,*param_1,uVar9,uVar8);
    }
  }
  return;
}

