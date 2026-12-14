
void FUN_140669200(undefined8 *param_1,undefined8 param_2,undefined8 param_3,longlong *param_4)

{
  undefined4 *puVar1;
  char cVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  undefined8 uVar5;
  longlong lVar6;
  int iVar7;
  char *pcVar8;
  ulonglong uVar9;
  longlong lVar10;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined4 uVar11;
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
  uVar5 = (**(code **)(*(longlong *)*param_1 + 0x40))
                    ((longlong *)*param_1,0x59f0,0x10,auStack_80,0xfffffffffffffffe);
  lVar6 = FUN_1417d08b0(uVar5,param_3);
  uStack_68 = lVar6;
  if (lVar6 != 0) {
    pcVar8 = (char *)(lVar6 + 0x71);
    lVar10 = (longlong)&UNK_14209df38 - (longlong)pcVar8;
    do {
      cVar2 = pcVar8[lVar10];
      *pcVar8 = cVar2;
      pcVar8 = pcVar8 + 1;
    } while (cVar2 != '\0');
    uStack_28 = 0;
    puVar3 = (undefined8 *)param_4[7];
    uVar11 = extraout_XMM0_Da;
    if (puVar3 != (undefined8 *)0x0) {
      uStack_28 = (**(code **)*puVar3)(puVar3,auStack_60);
      uVar11 = extraout_XMM0_Da_00;
    }
    FUN_141be50f0(uVar11,lVar6,auStack_60);
  }
  lVar6 = param_1[6];
  iVar7 = ((int)lVar6 + 1) - *(int *)(param_1 + 7);
  if (iVar7 < 1) {
    lVar10 = param_1[8];
  }
  else {
    uVar9 = (longlong)iVar7 + 0x3fU & 0xffffffffffffffc0;
    auStack_80[0] = 0x35;
    uStack_78 = 0;
    lVar10 = (**(code **)(*(longlong *)param_1[5] + 0x48))
                       ((longlong *)param_1[5],param_1[8],(param_1[7] + uVar9) * 0x10,auStack_80);
    param_1[7] = param_1[7] + uVar9;
    param_1[8] = lVar10;
    lVar6 = param_1[6];
  }
  puVar1 = (undefined4 *)(lVar10 + lVar6 * 0x10);
  *puVar1 = uStack_70;
  puVar1[1] = uStack_6c;
  puVar1[2] = (undefined4)uStack_68;
  puVar1[3] = uStack_68._4_4_;
  param_1[6] = param_1[6] + 1;
  plVar4 = (longlong *)param_4[7];
  if (plVar4 != (longlong *)0x0) {
    (**(code **)(*plVar4 + 0x20))(plVar4,plVar4 != param_4);
    param_4[7] = 0;
  }
  return;
}

