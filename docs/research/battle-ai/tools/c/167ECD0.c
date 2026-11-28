
void FUN_14167ecd0(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  undefined1 uVar2;
  undefined8 uVar3;
  uint uVar4;
  longlong *plVar5;
  longlong lVar6;
  uint uVar7;
  uint auStackX_18 [2];
  uint auStackX_20 [2];
  uint auStack_38 [4];
  
  plVar5 = (longlong *)(param_1 + 0x210);
  uVar7 = 0;
  do {
    uVar4 = 0;
    lVar6 = 0x1d0;
    do {
      if ((param_2 == 0) || (plVar1 = *(longlong **)(param_2 + 0x238), plVar1 == (longlong *)0x0)) {
        if (uVar4 < 9) {
          uVar3 = *(undefined8 *)(lVar6 + *plVar5);
        }
        else {
          uVar3 = 0;
        }
        uVar2 = 0;
      }
      else {
        auStackX_18[0] = (uint)(*(int *)(param_1 + 0x3d4) != 0);
        auStackX_20[0] = uVar4;
        auStack_38[0] = uVar7;
        uVar2 = (**(code **)(*plVar1 + 0x10))(plVar1,auStack_38,auStackX_20,auStackX_18);
        if (uVar4 < 9) {
          uVar3 = *(undefined8 *)(lVar6 + *plVar5);
        }
        else {
          uVar3 = 0;
        }
      }
      FUN_1416663a0(uVar3,uVar2);
      uVar4 = uVar4 + 1;
      lVar6 = lVar6 + 8;
    } while (uVar4 < 9);
    uVar7 = uVar7 + 1;
    plVar5 = plVar5 + 1;
  } while (uVar7 < 7);
  return;
}

