
void FUN_1400e7340(undefined8 *param_1,undefined8 param_2,undefined8 param_3,longlong *param_4)

{
  undefined4 *puVar1;
  char cVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  char *pcVar6;
  longlong lVar7;
  longlong lVar8;
  int iVar9;
  ulonglong uVar10;
  undefined4 uVar11;
  undefined4 extraout_XMM0_Da;
  undefined4 auStack_80 [2];
  undefined8 uStack_78;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined8 uStack_68;
  undefined1 auStack_60 [56];
  undefined8 uStack_28;
  
  uStack_70 = 0;
  auStack_80[0] = 0x79;
  uStack_78 = 0;
  puVar5 = (undefined8 *)
           (**(code **)(*(longlong *)*param_1 + 0x40))
                     ((longlong *)*param_1,0x538,0x10,auStack_80,0xfffffffffffffffe);
  uVar11 = FUN_1400118b0(puVar5,param_3);
  *puVar5 = &UNK_1425b2658;
  puVar5[0xa5] = 0;
  plVar3 = (longlong *)puVar5[0x98];
  if ((plVar3 != (longlong *)0x0) && (*plVar3 != plVar3[1])) {
    *(undefined4 *)((longlong)puVar5 + 0x4dc) = 1;
  }
  pcVar6 = "CmnYesNoFooterState";
  do {
    cVar2 = *pcVar6;
    pcVar6[(longlong)puVar5 + -0x1425b20d7] = cVar2;
    pcVar6 = pcVar6 + 1;
  } while (cVar2 != '\0');
  uStack_28 = 0;
  puVar4 = (undefined8 *)param_4[7];
  uStack_68 = puVar5;
  if (puVar4 != (undefined8 *)0x0) {
    uStack_28 = (**(code **)*puVar4)(puVar4,auStack_60);
    uVar11 = extraout_XMM0_Da;
  }
  FUN_141be50f0(uVar11,puVar5,auStack_60);
  lVar8 = param_1[6];
  iVar9 = ((int)lVar8 + 1) - *(int *)(param_1 + 7);
  if (iVar9 < 1) {
    lVar7 = param_1[8];
  }
  else {
    uVar10 = (longlong)iVar9 + 0x3fU & 0xffffffffffffffc0;
    auStack_80[0] = 0x35;
    uStack_78 = 0;
    lVar7 = (**(code **)(*(longlong *)param_1[5] + 0x48))
                      ((longlong *)param_1[5],param_1[8],(param_1[7] + uVar10) * 0x10,auStack_80);
    param_1[7] = param_1[7] + uVar10;
    param_1[8] = lVar7;
    lVar8 = param_1[6];
  }
  puVar1 = (undefined4 *)(lVar7 + lVar8 * 0x10);
  *puVar1 = uStack_70;
  puVar1[1] = uStack_6c;
  puVar1[2] = (undefined4)uStack_68;
  puVar1[3] = uStack_68._4_4_;
  param_1[6] = param_1[6] + 1;
  plVar3 = (longlong *)param_4[7];
  if (plVar3 != (longlong *)0x0) {
    (**(code **)(*plVar3 + 0x20))(plVar3,plVar3 != param_4);
    param_4[7] = 0;
  }
  return;
}

