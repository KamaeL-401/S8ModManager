
void FUN_14059e2d0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,longlong *param_4)

{
  undefined4 *puVar1;
  char cVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  char *pcVar6;
  longlong lVar7;
  int iVar8;
  longlong lVar9;
  undefined1 *puVar10;
  ulonglong uVar11;
  undefined4 uVar12;
  undefined4 extraout_XMM0_Da;
  undefined4 auStack_90 [2];
  undefined8 uStack_88;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined8 uStack_78;
  undefined1 auStack_70 [56];
  undefined8 uStack_38;
  
  uStack_80 = 0;
  auStack_90[0] = 0x79;
  uStack_88 = 0;
  puVar5 = (undefined8 *)
           (**(code **)(*(longlong *)*param_1 + 0x40))
                     ((longlong *)*param_1,0x25a8,0x10,auStack_90,0xfffffffffffffffe);
  *(undefined4 *)(puVar5 + 1) = 0xffffffff;
  puVar5[9] = 0;
  puVar5[10] = 0;
  *(undefined4 *)(puVar5 + 0xb) = 0;
  puVar5[0xc] = 0;
  puVar5[0xd] = 0;
  *(undefined1 *)(puVar5 + 0xe) = 0;
  puVar10 = (undefined1 *)((longlong)puVar5 + 0x71);
  for (lVar9 = 0x20; lVar9 != 0; lVar9 = lVar9 + -1) {
    *puVar10 = 0;
    puVar10 = puVar10 + 1;
  }
  *puVar5 = &UNK_14268c9c0;
  FUN_140583360(puVar5 + 0x90);
  plVar3 = (longlong *)puVar5[9];
  if (plVar3 != (longlong *)0x0) {
    (**(code **)(*plVar3 + 0x20))(plVar3,plVar3 != puVar5 + 2);
    puVar5[9] = 0;
  }
  uVar12 = FUN_1405a14c0(puVar5 + 0x90,param_3);
  *puVar5 = &UNK_14268d708;
  puVar5[0x4ac] = 0;
  puVar5[0x4b4] = 0;
  if (puVar5[0x496] != puVar5[0x497]) {
    *(undefined4 *)(puVar5 + 0x4a3) = 1;
  }
  pcVar6 = "CmnEventMenuFooterState";
  do {
    cVar2 = *pcVar6;
    pcVar6[(longlong)puVar5 + -0x142689727] = cVar2;
    pcVar6 = pcVar6 + 1;
  } while (cVar2 != '\0');
  uStack_38 = 0;
  puVar4 = (undefined8 *)param_4[7];
  uStack_78 = puVar5;
  if (puVar4 != (undefined8 *)0x0) {
    uStack_38 = (**(code **)*puVar4)(puVar4,auStack_70);
    uVar12 = extraout_XMM0_Da;
  }
  FUN_141be50f0(uVar12,puVar5,auStack_70);
  lVar9 = param_1[6];
  iVar8 = ((int)lVar9 + 1) - *(int *)(param_1 + 7);
  if (iVar8 < 1) {
    lVar7 = param_1[8];
  }
  else {
    uVar11 = (longlong)iVar8 + 0x3fU & 0xffffffffffffffc0;
    auStack_90[0] = 0x35;
    uStack_88 = 0;
    lVar7 = (**(code **)(*(longlong *)param_1[5] + 0x48))
                      ((longlong *)param_1[5],param_1[8],(param_1[7] + uVar11) * 0x10,auStack_90);
    param_1[7] = param_1[7] + uVar11;
    param_1[8] = lVar7;
    lVar9 = param_1[6];
  }
  puVar1 = (undefined4 *)(lVar7 + lVar9 * 0x10);
  *puVar1 = uStack_80;
  puVar1[1] = uStack_7c;
  puVar1[2] = (undefined4)uStack_78;
  puVar1[3] = uStack_78._4_4_;
  param_1[6] = param_1[6] + 1;
  plVar3 = (longlong *)param_4[7];
  if (plVar3 != (longlong *)0x0) {
    (**(code **)(*plVar3 + 0x20))(plVar3,plVar3 != param_4);
    param_4[7] = 0;
  }
  return;
}

