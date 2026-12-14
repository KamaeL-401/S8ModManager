
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1416af9d0(ulonglong *param_1,int param_2)

{
  float fVar1;
  ulonglong uVar2;
  double dVar3;
  byte bVar4;
  int iVar5;
  longlong *plVar6;
  ulonglong uVar7;
  longlong lVar8;
  longlong lVar9;
  longlong *plVar10;
  undefined1 auStack_108 [32];
  undefined8 *puStack_e8;
  undefined4 uStack_e0;
  longlong *aplStack_d8 [2];
  undefined8 uStack_c8;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined8 uStack_b4;
  undefined4 uStack_ac;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined8 uStack_8c;
  undefined8 uStack_84;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined8 uStack_74;
  undefined4 uStack_6c;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined4 uStack_50;
  undefined8 uStack_4c;
  undefined2 uStack_44;
  ulonglong uStack_38;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_108;
  uVar2 = *param_1;
  plVar10 = (longlong *)0x0;
  plVar6 = plVar10;
  if (_DAT_142ea6858 != 0) {
    if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
      iVar5 = FUN_14125eb40();
      plVar6 = (longlong *)(longlong)iVar5;
    }
    else {
      QueryPerformanceCounter(aplStack_d8);
      plVar6 = aplStack_d8[0];
    }
  }
  dVar3 = 0.0;
  uVar7 = (ulonglong)((longlong)plVar6 * 1000) / *(ulonglong *)(_DAT_142ea6858 + 0x18);
  if (uVar2 < uVar7) {
    lVar9 = uVar7 - uVar2;
    dVar3 = (double)lVar9;
    if (lVar9 < 0) {
      dVar3 = dVar3 + _DAT_1427aad98;
    }
    dVar3 = dVar3 / _DAT_1427aab38;
  }
  *param_1 = uVar7;
  lVar9 = *(longlong *)(_DAT_142e99c98 + 400);
  if ((*(longlong *)(_DAT_142e9a748 + 0x30) != 0) && (lVar9 != 0)) {
    plVar10 = *(longlong **)(*(longlong *)(_DAT_142e9a748 + 0x30) + 0x20);
  }
  if (param_2 != -1) {
    iVar5 = (int)param_1[0x2d];
    if (iVar5 != param_2) {
      if (iVar5 != 0) {
        *(int *)((longlong)param_1 + 0x164) = iVar5;
        *(undefined4 *)(param_1 + 0x2c) = 0x3f800000;
      }
      *(int *)(param_1 + 0x2d) = param_2;
      iVar5 = param_2;
    }
    uStack_a8 = _DAT_1427b83d0;
    uStack_a0 = _UNK_1427b83d8;
    fVar1 = *(float *)(param_1 + 0x2c);
    uStack_c8 = 1;
    uStack_b4 = 0;
    uStack_ac = 0;
    uStack_98 = 0x3f800000;
    uStack_94 = 0x10;
    uStack_90 = 1;
    uStack_8c = 0x3f800000;
    uStack_74 = 0xffffffffffffffff;
    uStack_6c = 0;
    uStack_4c = 0;
    uStack_44 = 0;
    uStack_c0 = 1;
    uStack_bc = 1;
    uStack_b8 = 1;
    uStack_84 = 0;
    uStack_7c = 0xbf800000;
    uStack_78 = 0xbf800000;
    uStack_68 = 0xffffffffffffffff;
    uStack_58 = 0;
    uStack_60 = 0xffffffffffffffff;
    uStack_50 = 0;
    if (fVar1 <= 0.0) {
      uStack_74 = CONCAT44(0xffffffff,iVar5);
    }
    else {
      uStack_4c = 0x200000000;
      uStack_68 = CONCAT44(iVar5,*(undefined4 *)((longlong)param_1 + 0x164));
      uStack_58 = CONCAT44(_DAT_142756574 - fVar1,fVar1);
    }
    puStack_e8 = &uStack_c8;
    uStack_e0 = 0xffffffff;
    (**(code **)(*plVar10 + 0x490))(plVar10,0,lVar9,8);
    lVar8 = FUN_1417ea330();
    bVar4 = func_0x0001417ea420(lVar8 + 8,0x14);
    if (bVar4 < 2) {
      *(undefined4 *)((longlong)plVar10 + 0x1024) = 0;
      *(undefined4 *)(plVar10 + 0x2eb) = 0;
      *(undefined4 *)(plVar10 + 0x170) = 1;
      if (bVar4 == 0) {
        *(undefined4 *)(plVar10 + 0x250) = 0;
        *(undefined4 *)((longlong)plVar10 + 0x16a4) = 0;
        *(undefined4 *)(plVar10 + 0x2e2) = 0;
        *(undefined4 *)((longlong)plVar10 + 0x171c) = 0;
      }
    }
    else if (0x438 < *(int *)(_DAT_142ea67d8 + 0xc)) {
      *(undefined4 *)((longlong)plVar10 + 0x16a4) = 0x33;
    }
  }
  FUN_1416af890(param_1,lVar9,plVar10,(float)dVar3);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_108);
  return;
}

