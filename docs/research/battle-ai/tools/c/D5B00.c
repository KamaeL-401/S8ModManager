
void FUN_1400d5b00(undefined8 *param_1,char *param_2,undefined4 *param_3,longlong *param_4)

{
  undefined4 *puVar1;
  char cVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  longlong lVar10;
  int iVar11;
  longlong lVar12;
  char *pcVar13;
  undefined1 *puVar14;
  ulonglong uVar15;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar16;
  undefined4 auStack_a0 [2];
  undefined8 uStack_98;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined8 uStack_88;
  undefined1 auStack_80 [56];
  undefined8 uStack_48;
  
  uStack_90 = 0;
  auStack_a0[0] = 0x79;
  uStack_98 = 0;
  puVar8 = (undefined8 *)
           (**(code **)(*(longlong *)*param_1 + 0x40))
                     ((longlong *)*param_1,0x4b8,0x10,auStack_a0,0xfffffffffffffffe);
  *(undefined4 *)(puVar8 + 1) = 0xffffffff;
  puVar8[9] = 0;
  puVar8[10] = 0;
  *(undefined4 *)(puVar8 + 0xb) = 0;
  puVar8[0xc] = 0;
  puVar8[0xd] = 0;
  *(undefined1 *)(puVar8 + 0xe) = 0;
  puVar14 = (undefined1 *)((longlong)puVar8 + 0x71);
  for (lVar12 = 0x20; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar14 = 0;
    puVar14 = puVar14 + 1;
  }
  *puVar8 = &UNK_1425edce8;
  *(undefined4 *)(puVar8 + 0x8f) = 1;
  *(undefined8 *)((longlong)puVar8 + 0x47c) = 1;
  *(undefined4 *)((longlong)puVar8 + 0x484) = 0;
  puVar8[0x91] = 0;
  *(undefined4 *)((longlong)puVar8 + 0x494) = 0;
  puVar8[0x93] = &UNK_14271e4b8;
  puVar8[0x94] = 0;
  puVar8[0x95] = 0;
  uVar9 = FUN_140010f60(0,0,0);
  puVar8[0x94] = uVar9;
  *(undefined1 *)(puVar8 + 0x96) = 0;
  uVar16 = *param_3;
  uVar5 = param_3[1];
  uVar6 = param_3[2];
  uVar7 = param_3[3];
  *(undefined4 *)(puVar8 + 0x8f) = uVar16;
  *(undefined4 *)((longlong)puVar8 + 0x47c) = uVar5;
  *(undefined4 *)(puVar8 + 0x90) = uVar6;
  *(undefined4 *)((longlong)puVar8 + 0x484) = uVar7;
  pcVar13 = param_2;
  do {
    cVar2 = *pcVar13;
    pcVar13[(longlong)puVar8 + (0x71 - (longlong)param_2)] = cVar2;
    pcVar13 = pcVar13 + 1;
  } while (cVar2 != '\0');
  uStack_48 = 0;
  puVar3 = (undefined8 *)param_4[7];
  uStack_88 = puVar8;
  if (puVar3 != (undefined8 *)0x0) {
    uStack_48 = (**(code **)*puVar3)(puVar3,auStack_80);
    uVar16 = extraout_XMM0_Da;
  }
  FUN_141be50f0(uVar16,puVar8,auStack_80);
  lVar12 = param_1[6];
  iVar11 = ((int)lVar12 + 1) - *(int *)(param_1 + 7);
  if (iVar11 < 1) {
    lVar10 = param_1[8];
  }
  else {
    uVar15 = (longlong)iVar11 + 0x3fU & 0xffffffffffffffc0;
    auStack_a0[0] = 0x35;
    uStack_98 = 0;
    lVar10 = (**(code **)(*(longlong *)param_1[5] + 0x48))
                       ((longlong *)param_1[5],param_1[8],(param_1[7] + uVar15) * 0x10,auStack_a0);
    param_1[7] = param_1[7] + uVar15;
    param_1[8] = lVar10;
    lVar12 = param_1[6];
  }
  puVar1 = (undefined4 *)(lVar10 + lVar12 * 0x10);
  *puVar1 = uStack_90;
  puVar1[1] = uStack_8c;
  puVar1[2] = (undefined4)uStack_88;
  puVar1[3] = uStack_88._4_4_;
  param_1[6] = param_1[6] + 1;
  plVar4 = (longlong *)param_4[7];
  if (plVar4 != (longlong *)0x0) {
    (**(code **)(*plVar4 + 0x20))(plVar4,plVar4 != param_4);
    param_4[7] = 0;
  }
  return;
}

