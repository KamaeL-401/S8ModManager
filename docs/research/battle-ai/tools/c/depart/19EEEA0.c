
void FUN_1419eeea0(longlong param_1,longlong *param_2,longlong *param_3)

{
  longlong lVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  ulonglong uVar5;
  longlong lVar6;
  longlong *plVar7;
  longlong lVar8;
  longlong lVar9;
  ulonglong uVar10;
  longlong *plStackX_8;
  longlong lStackX_10;
  longlong *plStackX_18;
  longlong lStackX_20;
  longlong lStack_88;
  longlong lStack_80;
  longlong *plStack_78;
  longlong lStack_70;
  longlong lStack_68;
  longlong lStack_60;
  longlong alStack_58 [3];
  
  lStack_70 = *param_3;
  param_1 = param_1 + 0x140;
  lVar8 = param_3[4];
  lVar9 = param_3[5];
  lStackX_20 = param_3[1];
  lStackX_10 = lVar8;
  plStackX_18 = param_3;
  lStack_88 = lVar9;
  lStack_68 = lStackX_20;
  alStack_58[0] = lStack_70;
  lVar1 = FUN_141d15440(param_1,4);
  if (lVar1 == 0) {
    lVar1 = func_0x000141d15980(param_1);
  }
  lStack_60 = lVar1;
  lVar2 = FUN_141d15440(param_1,0xe);
  if (lVar2 == 0) {
    lVar2 = func_0x000141d15980(param_1);
  }
  plVar7 = (longlong *)*param_2;
  plVar3 = (longlong *)param_2[1];
  plStackX_8 = param_2;
  lStack_80 = lVar2;
  plStack_78 = param_2;
  if (plVar7 != plVar3) {
    plVar4 = plVar7 + 3;
    do {
      if (((*(uint *)(plVar4 + -1) & 0xfffffffd) == 0) &&
         ((*plVar7 == lVar1 || (plVar4[-2] == lVar1)))) {
        FUN_14124e060(plVar7,plVar4,(longlong)plVar3 - (longlong)plVar4);
        param_2[1] = param_2[1] + -0x18;
        plVar3 = (longlong *)param_2[1];
      }
      else {
        plVar7 = plVar7 + 3;
        plVar4 = plVar4 + 3;
      }
      param_3 = plStackX_18;
    } while (plVar7 != plVar3);
    if ((longlong *)*param_2 != plVar3) {
      plVar7 = (longlong *)*param_2 + 3;
      do {
        if (((*(uint *)(plVar7 + -1) & 0xfffffffd) == 0) &&
           ((plVar7[-3] == lVar2 || (plVar7[-2] == lVar2)))) {
          FUN_14124e060(plVar7 + -3,plVar7,(longlong)plVar3 - (longlong)plVar7);
          param_2[1] = param_2[1] + -0x18;
          plVar3 = (longlong *)param_2[1];
        }
        else {
          plVar7 = plVar7 + 3;
        }
      } while (plVar7 + -3 != plVar3);
    }
  }
  FUN_140618f50(&plStackX_8,lVar1,lVar2);
  FUN_140618f50(&plStackX_8,lVar8,lVar9);
  FUN_140618c30(&plStack_78,lStack_70,lVar1);
  FUN_140618c30(&plStack_78,lVar1,lVar8);
  plVar7 = (longlong *)param_2[1];
  plStackX_18 = (longlong *)((ulonglong)plStackX_18 & 0xffffffffffffff00);
  plStackX_8._0_4_ = 2;
  if ((longlong *)param_2[2] == plVar7) {
    FUN_14061b6e0(param_2,plVar7,&lStackX_10,&lStackX_20,&plStackX_8,&plStackX_18);
    lVar6 = lStackX_20;
    lVar8 = lStackX_10;
  }
  else {
    plVar7[1] = lStack_68;
    *plVar7 = lVar8;
    *(undefined4 *)(plVar7 + 2) = 2;
    *(undefined1 *)((longlong)plVar7 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
    lVar6 = lStack_68;
  }
  plVar7 = (longlong *)param_2[1];
  plStackX_18 = (longlong *)((ulonglong)plStackX_18 & 0xffffffffffffff00);
  plStackX_8._0_4_ = 0;
  if ((longlong *)param_2[2] == plVar7) {
    FUN_14061b6e0(param_2,plVar7,&lStack_88,&lStack_60,&plStackX_8,&plStackX_18);
    lVar9 = lStack_88;
  }
  else {
    plVar7[1] = lVar1;
    *(undefined4 *)(plVar7 + 2) = 0;
    *(undefined1 *)((longlong)plVar7 + 0x14) = 0;
    *plVar7 = lVar9;
    param_2[1] = param_2[1] + 0x18;
  }
  uVar5 = 0;
  plVar7 = (longlong *)param_2[1];
  plStackX_18 = (longlong *)((ulonglong)plStackX_18 & 0xffffffffffffff00);
  plStackX_8._0_4_ = 2;
  if ((longlong *)param_2[2] == plVar7) {
    FUN_14061b6e0(param_2,plVar7,&lStack_88,&lStackX_20,&plStackX_8,&plStackX_18);
  }
  else {
    *plVar7 = lVar9;
    plVar7[1] = lVar6;
    *(undefined4 *)(plVar7 + 2) = 2;
    *(undefined1 *)((longlong)plVar7 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  plVar7 = (longlong *)param_2[1];
  plStackX_18 = (longlong *)((ulonglong)plStackX_18 & 0xffffffffffffff00);
  plStackX_8._0_4_ = 0;
  if ((longlong *)param_2[2] == plVar7) {
    FUN_14061b6e0(param_2,plVar7,&lStack_80,alStack_58,&plStackX_8,&plStackX_18);
    lVar2 = lStack_80;
  }
  else {
    plVar7[1] = lStack_70;
    *plVar7 = lVar2;
    *(undefined4 *)(plVar7 + 2) = 0;
    *(undefined1 *)((longlong)plVar7 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  plVar7 = (longlong *)param_2[1];
  plStackX_18 = (longlong *)((ulonglong)plStackX_18 & 0xffffffffffffff00);
  plStackX_8 = (longlong *)CONCAT44(plStackX_8._4_4_,2);
  if ((longlong *)param_2[2] == plVar7) {
    FUN_14061b6e0(param_2,plVar7,&lStack_80,&lStackX_10,&plStackX_8,&plStackX_18);
    lVar8 = lStackX_10;
  }
  else {
    *plVar7 = lVar2;
    plVar7[1] = lVar8;
    *(undefined4 *)(plVar7 + 2) = 2;
    *(undefined1 *)((longlong)plVar7 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  plVar7 = (longlong *)param_3[6];
  uVar10 = (ulonglong)(param_3[7] + (7 - (longlong)plVar7)) >> 3;
  if ((longlong *)param_3[7] < plVar7) {
    uVar10 = uVar5;
  }
  if (uVar10 != 0) {
    do {
      plVar3 = (longlong *)param_2[1];
      lStackX_20 = *plVar7;
      plStackX_18 = (longlong *)((ulonglong)plStackX_18 & 0xffffffffffffff00);
      plStackX_8 = (longlong *)((ulonglong)plStackX_8 & 0xffffffff00000000);
      if ((longlong *)param_2[2] == plVar3) {
        FUN_14061b6e0(param_2,plVar3,&lStackX_20,&lStackX_10,&plStackX_8,&plStackX_18);
        lVar8 = lStackX_10;
      }
      else {
        *plVar3 = lStackX_20;
        plVar3[1] = lVar8;
        *(undefined4 *)(plVar3 + 2) = 0;
        *(undefined1 *)((longlong)plVar3 + 0x14) = 0;
        param_2[1] = param_2[1] + 0x18;
      }
      plVar7 = plVar7 + 1;
      uVar5 = uVar5 + 1;
    } while (uVar5 != uVar10);
  }
  return;
}

