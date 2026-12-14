
void FUN_1400b0260(undefined8 *param_1,undefined8 param_2,longlong param_3,longlong *param_4)

{
  undefined4 *puVar1;
  char cVar2;
  undefined8 *puVar3;
  longlong *plVar4;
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
                     ((longlong *)*param_1,0x4d8,0x10,auStack_90,0xfffffffffffffffe);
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
  puVar5[0x8f] = 0;
  puVar5[0x90] = 0;
  *(undefined2 *)(puVar5 + 0x91) = 0x101;
  *(undefined1 *)((longlong)puVar5 + 0x48a) = 0;
  puVar5[0x92] = 0;
  *puVar5 = &UNK_1426e02d8;
  uVar12 = FUN_1406acda0(puVar5 + 0x93,param_3);
  *(undefined1 *)(puVar5 + 0x95) = *(undefined1 *)(param_3 + 0x10);
  *(undefined1 *)((longlong)puVar5 + 0x4a9) = *(undefined1 *)(param_3 + 0x11);
  *(undefined2 *)((longlong)puVar5 + 0x4aa) = *(undefined2 *)(param_3 + 0x12);
  puVar5[0x96] = *(undefined8 *)(param_3 + 0x18);
  puVar5[0x97] = *(undefined8 *)(param_3 + 0x20);
  *(undefined4 *)(puVar5 + 0x98) = *(undefined4 *)(param_3 + 0x28);
  *(undefined4 *)((longlong)puVar5 + 0x4c4) = *(undefined4 *)(param_3 + 0x2c);
  *(undefined2 *)(puVar5 + 0x99) = *(undefined2 *)(param_3 + 0x30);
  *(undefined1 *)((longlong)puVar5 + 0x4ca) = *(undefined1 *)(param_3 + 0x32);
  *(undefined1 *)((longlong)puVar5 + 0x4cb) = *(undefined1 *)(param_3 + 0x33);
  *(undefined4 *)(puVar5 + 0x9a) = 0;
  pcVar6 = "CmnEventState";
  do {
    cVar2 = *pcVar6;
    pcVar6[(longlong)puVar5 + -0x1425954f7] = cVar2;
    pcVar6 = pcVar6 + 1;
  } while (cVar2 != '\0');
  uStack_38 = 0;
  puVar3 = (undefined8 *)param_4[7];
  uStack_78 = puVar5;
  if (puVar3 != (undefined8 *)0x0) {
    uStack_38 = (**(code **)*puVar3)(puVar3,auStack_70);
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
  plVar4 = (longlong *)param_4[7];
  if (plVar4 != (longlong *)0x0) {
    (**(code **)(*plVar4 + 0x20))(plVar4,plVar4 != param_4);
    param_4[7] = 0;
  }
  return;
}

