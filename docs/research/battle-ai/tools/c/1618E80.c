
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141618e80(longlong *param_1)

{
  uint *puVar1;
  uint uVar2;
  int *piVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  longlong lVar8;
  undefined8 uVar9;
  longlong *plVar10;
  int iVar11;
  longlong *plVar12;
  undefined8 in_stack_fffffffffffffe38;
  undefined4 uVar13;
  longlong lStack_1a8;
  longlong lStack_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined4 uStack_138;
  undefined8 uStack_130;
  undefined4 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined4 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined4 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined4 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined4 uStack_30;
  
  uStack_158 = 0xfffffffffffffffe;
  uStack_198 = CONCAT44(uStack_198._4_4_,0x26f);
  uStack_148 = _DAT_1427b72b0;
  uStack_140 = _UNK_1427b72b8;
  uStack_138 = 0x438;
  uStack_130 = uStack_198;
  uStack_f0 = 0xffffffff;
  uStack_178 = 0;
  uStack_170 = 0;
  uStack_168 = 0;
  uStack_160 = 0;
  uStack_e8 = _DAT_1427b72a0;
  uStack_e0 = _UNK_1427b72a8;
  uStack_d8 = 0x438;
  uStack_d0 = 0;
  uStack_c8 = 0;
  uStack_c0 = 0;
  uStack_b8 = 0;
  uStack_b0 = 0;
  uStack_a8 = 0;
  uStack_a0 = 0;
  uStack_98 = 0;
  uStack_90 = 0xffffffff;
  uStack_190 = _DAT_142c0a268;
  uStack_198 = 0xffff;
  uStack_188 = 0x60000001;
  plVar12 = (longlong *)0x0;
  uStack_180 = 0;
  uStack_88 = _DAT_1427b72d0;
  uStack_80 = _UNK_1427b72d8;
  uStack_78 = 200;
  uStack_70 = 0xffff;
  uStack_68 = _DAT_142c0a268;
  uStack_60 = 0x60000001;
  uStack_58 = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  uStack_48 = 0;
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_38 = 0;
  uStack_30 = 0xffffffff;
  uVar9 = CONCAT44((int)((ulonglong)in_stack_fffffffffffffe38 >> 0x20),0x438);
  FUN_141edf550(param_1,0,0,0x780,uVar9,0,0);
  uVar13 = (undefined4)((ulonglong)uVar9 >> 0x20);
  plVar6 = param_1 + 0x28;
  if ((int)param_1[0x2a] == 0) {
    FUN_141d13e60(plVar6,&uStack_148,3,param_1);
  }
  (**(code **)(*param_1 + 0x230))(param_1,0,0,0x780,CONCAT44(uVar13,0x438));
  (**(code **)(*param_1 + 0x1b0))(param_1);
  puVar1 = (uint *)(*(longlong *)(param_1[0x29] + 0x10) + 0x104);
  *puVar1 = *puVar1 | 0x40;
  lVar4 = FUN_140014ed0();
  lStack_1a8 = CONCAT44(lStack_1a8._4_4_,0x35);
  lStack_1a0 = 0;
  plVar5 = (longlong *)
           (**(code **)(**(longlong **)(lVar4 + 0x118) + 0x28))
                     (*(longlong **)(lVar4 + 0x118),0x1b8,&lStack_1a8);
  plVar10 = plVar12;
  if (plVar5 != (longlong *)0x0) {
    FUN_141ede250(plVar5);
    *plVar5 = (longlong)&UNK_1425c3d48;
    plVar5[0x34] = 0;
    plVar5[0x35] = 0;
    *(undefined4 *)(plVar5 + 0x36) = 0;
    plVar10 = plVar5;
  }
  param_1[0x46] = (longlong)plVar10;
  uVar13 = 1;
  FUN_141ee0de0(plVar10,0,0,param_1,&UNK_141ff7fa0,0,0,0);
  *(undefined4 *)(plVar10 + 0x34) = 0;
  *(undefined4 *)((longlong)plVar10 + 0x1a4) = 1;
  *(undefined4 *)(plVar10 + 0x36) = 0;
  plVar10[0x35] = 0;
  FUN_141d16aa0(plVar6,1,param_1[0x46],0x14,CONCAT44(uVar13,1));
  lVar4 = param_1[0x2a];
  if ((int)lVar4 < 2) goto LAB_1416191ee;
  iVar11 = 1;
  plVar6 = (longlong *)FUN_141d15440(plVar6);
  if (plVar6 == (longlong *)0x0) {
    if (param_1[0x30] != 0) {
      puVar1 = *(uint **)(param_1[0x30] + 8);
      if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141619178:
        puVar7 = (undefined8 *)0x0;
      }
      else {
        uVar2 = *puVar1;
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_141619178;
        puVar7 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
      }
      for (; puVar7 != (undefined8 *)0x0; puVar7 = (undefined8 *)puVar7[1]) {
        piVar3 = (int *)*puVar7;
        if ((piVar3 != (int *)0x0) && (*piVar3 == iVar11)) {
          plVar6 = *(longlong **)(piVar3 + 2);
          goto LAB_14161919b;
        }
      }
    }
    plVar6 = (longlong *)0x0;
  }
LAB_14161919b:
  if (((iVar11 < (int)lVar4) &&
      (plVar10 = *(longlong **)(param_1[0x29] + 8), plVar10 != (longlong *)0x0)) &&
     ((puVar7 = (undefined8 *)(**(code **)(*plVar10 + 0x88))(plVar10,0,0),
      *(char *)((longlong)plVar10 + 0x112) != '\x01' ||
      (lVar4 = (**(code **)*puVar7)(puVar7), lVar4 != 0)))) {
    *(uint *)((longlong)plVar10 + 0x104) = *(uint *)((longlong)plVar10 + 0x104) | 0x40;
  }
  if (plVar6 != (longlong *)0x0) {
    (**(code **)(*plVar6 + 0x108))(plVar6,0);
  }
LAB_1416191ee:
  lVar4 = FUN_141804ef0(*(undefined8 *)(_DAT_142e99c98 + 400));
  param_1[0x3f] = lVar4;
  *(undefined4 *)(param_1 + 0x4a) = 0;
  *(undefined4 *)((longlong)param_1 + 0x254) = 0xffffffff;
  lVar4 = FUN_140014ed0();
  lStack_1a8 = CONCAT44(lStack_1a8._4_4_,0x35);
  lStack_1a0 = 0;
  lVar4 = (**(code **)(**(longlong **)(lVar4 + 0x118) + 0x28))
                    (*(longlong **)(lVar4 + 0x118),0x140,&lStack_1a8);
  plVar6 = plVar12;
  if (lVar4 != 0) {
    plVar6 = (longlong *)FUN_141edf460(lVar4);
  }
  param_1[0x44] = (longlong)plVar6;
  (**(code **)(*plVar6 + 0x1a0))(plVar6,0,0,0,&UNK_142002f30,0,0,0);
  plVar6 = plVar12;
  if ((*(longlong *)(param_1[0x44] + 0x98) != 0) &&
     (lVar4 = *(longlong *)(*(longlong *)(param_1[0x44] + 0x98) + 0x10), lVar4 != 0)) {
    plVar6 = (longlong *)(lVar4 + 0x18);
    puVar7 = (undefined8 *)(**(code **)(*plVar6 + 0x10))(plVar6,2);
    plVar6 = (longlong *)*puVar7;
  }
  *(uint *)((longlong)plVar6 + 0x104) = *(uint *)((longlong)plVar6 + 0x104) | 0x40;
  lVar4 = FUN_141804ef0(*(undefined8 *)(_DAT_142e99c98 + 400));
  param_1[0x45] = lVar4;
  if (lVar4 == 0) {
    *(undefined8 *)(_DAT_142e99c98 + 0x1d0) = 0;
  }
  else {
    plVar6 = *(longlong **)(lVar4 + 0x20);
    lVar4 = (**(code **)(*plVar6 + 0x28))(plVar6);
    plVar10 = plVar12;
    if ((*(longlong *)(param_1[0x44] + 0x98) != 0) &&
       (lVar8 = *(longlong *)(*(longlong *)(param_1[0x44] + 0x98) + 0x10), lVar8 != 0)) {
      plVar10 = (longlong *)(lVar8 + 0x18);
      puVar7 = (undefined8 *)(**(code **)(*plVar10 + 0x10))(plVar10,1);
      plVar10 = (longlong *)*puVar7;
    }
    lVar8 = (**(code **)(*plVar6 + 0x30))(plVar6,0);
    if (plVar10 != (longlong *)0x0) {
      if (*(char *)((longlong)plVar10 + 0x112) != '\x0e') {
        plVar10 = plVar12;
      }
      if (plVar10 != (longlong *)0x0) {
        plVar10[0x34] = lVar8;
        plVar10[0x35] = lVar4;
      }
    }
    lVar8 = (**(code **)(*param_1 + 400))();
    lStack_1a0._3_5_ = (uint5)((ulonglong)lStack_1a0 >> 0x18);
    lStack_1a0._0_3_ = 0x10000;
    lStack_1a8 = lVar4;
    uVar9 = FUN_140aadba0(*(undefined8 *)(lVar8 + 0x10),&UNK_142002f48,&lStack_1a8,0,1);
    lStack_1a8 = 0;
    lStack_1a0 = (ulonglong)lStack_1a0._3_5_ << 0x18;
    plVar6 = (longlong *)
             (**(code **)(**(longlong **)param_1[0x29] + 0x88))(*(longlong **)param_1[0x29],0,0);
    (**(code **)(*plVar6 + 0x20))(plVar6,uVar9);
    *(undefined8 *)(_DAT_142e99c98 + 0x1d0) = 0;
  }
  return 1;
}

