
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14186a3c0(longlong *param_1)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong *plVar7;
  undefined8 uVar8;
  longlong *plVar9;
  undefined4 auStack_30 [2];
  undefined8 uStack_28;
  
  lVar4 = FUN_140014ed0();
  auStack_30[0] = 0x35;
  plVar7 = (longlong *)0x0;
  uStack_28 = 0;
  plVar5 = (longlong *)
           (**(code **)(**(longlong **)(lVar4 + 0x118) + 0x28))
                     (*(longlong **)(lVar4 + 0x118),0x1c0,auStack_30);
  plVar9 = plVar7;
  if (plVar5 != (longlong *)0x0) {
    lVar4 = *param_1;
    FUN_141ede250(plVar5);
    *plVar5 = (longlong)&UNK_14269a488;
    plVar5[0x35] = lVar4;
    plVar9 = plVar5;
  }
  param_1[2] = (longlong)plVar9;
  FUN_141edf550(plVar9,0,0,0x780,0x438,0,0);
  (**(code **)(*plVar9 + 0x230))(plVar9,0,0,0x780,0x438);
  (**(code **)(*plVar9 + 0x1b0))(plVar9);
  *(uint *)(plVar9 + 8) = *(uint *)(plVar9 + 8) | 8;
  lVar4 = FUN_140014ed0();
  auStack_30[0] = 0x35;
  uStack_28 = 0;
  plVar6 = (longlong *)
           (**(code **)(**(longlong **)(lVar4 + 0x118) + 0x28))
                     (*(longlong **)(lVar4 + 0x118),0x1d0,auStack_30);
  plVar5 = plVar7;
  if (plVar6 != (longlong *)0x0) {
    lVar4 = plVar9[0x35];
    FUN_141ede250(plVar6);
    *plVar6 = (longlong)&UNK_14269d158;
    *(undefined4 *)(plVar6 + 0x36) = 0xffffffff;
    *(undefined4 *)((longlong)plVar6 + 0x1b4) = 0;
    *(undefined4 *)(plVar6 + 0x37) = 0xffffffff;
    *(undefined4 *)((longlong)plVar6 + 0x1bc) = 0;
    plVar6[0x39] = lVar4;
    plVar6[0x34] = 0;
    plVar6[0x35] = 0;
    *(undefined2 *)(plVar6 + 0x38) = 0;
    plVar5 = plVar6;
  }
  plVar9[0x36] = (longlong)plVar5;
  FUN_141894520(plVar5);
  lVar4 = FUN_140014ed0();
  auStack_30[0] = 0x35;
  uStack_28 = 0;
  lVar4 = (**(code **)(**(longlong **)(lVar4 + 0x118) + 0x28))
                    (*(longlong **)(lVar4 + 0x118),0x1c8,auStack_30);
  if (lVar4 != 0) {
    plVar7 = (longlong *)FUN_141894710(lVar4,plVar9[0x35]);
  }
  plVar9[0x37] = (longlong)plVar7;
  FUN_1418948c0(plVar7);
  (**(code **)(*plVar9 + 0x120))(plVar9,1);
  (**(code **)(*(longlong *)param_1[2] + 0x48))();
  param_1[4] = *(longlong *)(param_1[2] + 0x1b8);
  param_1[0xc] = *(longlong *)(param_1[2] + 0x1b0);
  *(undefined4 *)(param_1 + 0xd) = 0;
  lVar4 = param_1[0x18];
  if (lVar4 != 0) {
    uVar1 = *(undefined8 *)(_DAT_142e99c98 + 400);
    uVar8 = FUN_14000f410();
    iVar3 = FUN_141ec1f90(uVar8,lVar4);
    if (iVar3 != 0) {
      (**(code **)(*(longlong *)param_1[0x18] + 0x50))();
    }
    (**(code **)(*(longlong *)param_1[0x18] + 0x38))((longlong *)param_1[0x18],uVar1);
    puVar2 = (undefined8 *)param_1[0x18];
    if (puVar2 != (undefined8 *)0x0) {
      (**(code **)*puVar2)(puVar2,1);
    }
  }
  param_1[0x18] = 0;
  return 1;
}

