
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141ca1380(longlong *param_1)

{
  uint *puVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  undefined8 uVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar11;
  ulonglong in_stack_ffffffffffffff98;
  undefined8 in_stack_ffffffffffffffa0;
  uint uVar12;
  undefined4 auStack_58 [2];
  undefined8 uStack_50;
  longlong *plStack_48;
  undefined4 auStack_40 [2];
  undefined8 uStack_38;
  undefined8 uStack_30;
  longlong *plStack_28;
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar12 = (uint)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  uStack_30 = 0xfffffffffffffffe;
  cVar2 = (**(code **)(*param_1 + 0xa0))();
  cVar3 = FUN_1413aa4f0();
  plVar9 = (longlong *)0x0;
  if (cVar3 != '\0') {
    cVar2 = '\0';
  }
  if ((((_DAT_142ea65b8 == -0xe0) || (*(longlong *)(_DAT_142ea65b8 + 0x108) == 0)) ||
      (iVar4 = FUN_141ede760(), iVar4 == 0)) && (cVar2 != '\0')) {
    lVar5 = FUN_14000f410();
    *(undefined1 *)(lVar5 + 0x5fc) = 1;
    uVar6 = FUN_14000f410();
    FUN_141ed2d40(uVar6,0);
  }
  if (param_1[0x92] == 0) {
    lVar5 = FUN_140014ed0();
    auStack_40[0] = 0x35;
    uStack_38 = 0;
    plVar7 = (longlong *)
             (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                       (*(longlong **)(lVar5 + 0x118),0x1f0,auStack_40);
    plVar8 = plVar9;
    plStack_28 = plVar7;
    if (plVar7 != (longlong *)0x0) {
      FUN_14124e4c0(plVar7,0,0x1f0);
      FUN_141ede250(plVar7);
      *(undefined1 *)(plVar7 + 0x34) = 0;
      plVar7[0x35] = 0;
      plVar7[0x36] = 0;
      plVar7[0x37] = 0;
      plVar7[0x38] = 0;
      *(undefined2 *)(plVar7 + 0x39) = 0;
      *plVar7 = (longlong)&UNK_142575cd0;
      *(undefined4 *)(plVar7 + 0x3a) = 0xffffffff;
      plVar7[0x3b] = 0;
      plVar7[0x3c] = 0;
      plVar7[0x3d] = 0;
      lVar5 = FUN_140014ed0();
      auStack_58[0] = 0x35;
      uStack_50 = 0;
      plStack_48 = (longlong *)
                   (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                             (*(longlong **)(lVar5 + 0x118),0x1d8,auStack_58);
      if (plStack_48 != (longlong *)0x0) {
        plVar8 = (longlong *)FUN_141698330(plStack_48);
      }
      plVar7[0x3b] = (longlong)plVar8;
      FUN_1416983a0(plVar8,0);
      *(uint *)(plVar7 + 8) = *(uint *)(plVar7 + 8) | 0x40000;
      *plVar7 = (longlong)&UNK_1425776a0;
      plVar8 = plVar7;
    }
    param_1[0x92] = (longlong)plVar8;
    in_stack_ffffffffffffff98 = 0;
    (**(code **)(*plVar8 + 0x228))
              (plVar8,0,0,*(undefined4 *)(_DAT_142ea67d8 + 8),
               CONCAT44(uVar11,*(undefined4 *)(_DAT_142ea67d8 + 0xc)),0,0,(ulonglong)uVar12 << 0x20)
    ;
    (**(code **)(*(longlong *)param_1[0x92] + 0x48))();
    uVar6 = FUN_14000f410();
    FUN_141ede400(uVar6,param_1[0x92]);
  }
  lVar5 = FUN_140014ed0();
  auStack_58[0] = 0x35;
  uStack_50 = 0;
  plVar7 = (longlong *)
           (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                     (*(longlong **)(lVar5 + 0x118),0x47b0,auStack_58);
  plVar8 = plVar9;
  plStack_48 = plVar7;
  if (plVar7 != (longlong *)0x0) {
    FUN_141ede250(plVar7);
    *plVar7 = (longlong)&UNK_1425b2418;
    plVar7[0x3b] = 0;
    plVar7[0x3c] = 0;
    plVar7[0x3d] = 0;
    plVar7[0x3e] = 0;
    FUN_1400aec60(plVar7 + 0x44);
    *(undefined2 *)(plVar7 + 0x495) = 0;
    *(undefined4 *)((longlong)plVar7 + 0x24ac) = 0xffffffff;
    *(undefined4 *)(plVar7 + 0x496) = 0;
    *(undefined4 *)((longlong)plVar7 + 0x24b4) = 0xffffffff;
    *(undefined4 *)(plVar7 + 0x497) = 0;
    plVar7[0x49f] = 0;
    *(undefined4 *)(plVar7 + 0x4a0) = 0;
    plVar7[0x4a1] = 0;
    plVar7[0x4a2] = 0;
    plVar7[0x4a3] = 0;
    plVar7[0x4a4] = 0;
    FUN_1400aec60(plVar7 + 0x4a5);
    plVar8 = plVar7 + 0x34;
    for (lVar5 = 0x10; lVar5 != 0; lVar5 = lVar5 + -1) {
      *(undefined1 *)plVar8 = 0;
      plVar8 = (longlong *)((longlong)plVar8 + 1);
    }
    plVar8 = plVar7 + 0x36;
    for (lVar5 = 0x28; lVar5 != 0; lVar5 = lVar5 + -1) {
      *(undefined1 *)plVar8 = 0;
      plVar8 = (longlong *)((longlong)plVar8 + 1);
    }
    plVar10 = plVar7 + 0x3f;
    for (lVar5 = 0x28; plVar8 = plVar7, lVar5 != 0; lVar5 = lVar5 + -1) {
      *(undefined1 *)plVar10 = 0;
      plVar10 = (longlong *)((longlong)plVar10 + 1);
    }
  }
  param_1[0x8f] = (longlong)plVar8;
  FUN_1413fd5e0(plVar8);
  (**(code **)(*(longlong *)param_1[0x8f] + 0x80))((longlong *)param_1[0x8f],0xb);
  (**(code **)(*(longlong *)param_1[0x8f] + 0x48))();
  lVar5 = param_1[0x8f];
  if ((*(longlong *)(lVar5 + 0x1d8) != 0) &&
     (plVar8 = *(longlong **)(*(longlong *)(lVar5 + 0x1d8) + 0x1b0), plVar8 != (longlong *)0x0)) {
    (**(code **)(*plVar8 + 0x108))(plVar8,1);
    lVar5 = param_1[0x8f];
  }
  if (*(longlong *)(lVar5 + 0x1d8) != 0) {
    FUN_1400b1bc0();
    FUN_1417ea330();
    lVar5 = *(longlong *)(*(longlong *)(lVar5 + 0x1d8) + 0x1b0);
    if (lVar5 != 0) {
      plVar8 = (longlong *)FUN_141d15440(lVar5 + 0x140,3 - (uint)(*(int *)(lVar5 + 0x1b8) != 0));
      if ((plVar8 != (longlong *)0x0) ||
         (plVar8 = (longlong *)func_0x000141d15980(lVar5 + 0x140), plVar8 != (longlong *)0x0)) {
        (**(code **)(*plVar8 + 0x110))(plVar8,0);
      }
    }
  }
  lVar5 = param_1[0x8f];
  puVar1 = (uint *)(lVar5 + 0x40);
  *puVar1 = *puVar1 | 0x8000;
  puVar1 = *(uint **)(lVar5 + 0x68);
  plVar8 = plVar9;
  if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar12 = *puVar1;
    if ((_DAT_1434c8630 != 0) && (uVar12 < _DAT_1434c8660)) {
      plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
    }
  }
  for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
    FUN_141ed8dc0(*plVar8,1);
  }
  lVar5 = FUN_140014ed0();
  auStack_58[0] = 0x35;
  uStack_50 = 0;
  plVar7 = (longlong *)
           (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                     (*(longlong **)(lVar5 + 0x118),0x1a8,auStack_58);
  plVar8 = plVar9;
  plStack_48 = plVar7;
  if (plVar7 != (longlong *)0x0) {
    FUN_141ede250(plVar7);
    *plVar7 = (longlong)&UNK_1425ff7c0;
    plVar8 = plVar7;
  }
  param_1[0x90] = (longlong)plVar8;
  FUN_141ee0de0(plVar8,0,0,0,&UNK_142006a30,0,in_stack_ffffffffffffff98 & 0xffffffff00000000,0);
  *(uint *)(plVar8 + 8) = *(uint *)(plVar8 + 8) | 8;
  FUN_141d17320(plVar8,_DAT_1421a0fc8,0x408);
  *(undefined4 *)(plVar8 + 0x34) = 0xffffffff;
  (**(code **)(*(longlong *)param_1[0x90] + 0x80))((longlong *)param_1[0x90],0xb);
  (**(code **)(*(longlong *)param_1[0x90] + 0x48))();
  lVar5 = param_1[0x90];
  puVar1 = (uint *)(lVar5 + 0x40);
  *puVar1 = *puVar1 | 0x8000;
  puVar1 = *(uint **)(lVar5 + 0x68);
  plVar8 = plVar9;
  if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar12 = *puVar1;
    if ((_DAT_1434c8630 != 0) && (uVar12 < _DAT_1434c8660)) {
      plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
    }
  }
  for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
    FUN_141ed8dc0(*plVar8,1);
  }
  FUN_1416902b0(param_1[0xc]);
  lVar5 = param_1[0xc];
  puVar1 = (uint *)(lVar5 + 0x40);
  *puVar1 = *puVar1 | 0x8000;
  puVar1 = *(uint **)(lVar5 + 0x68);
  lVar5 = _DAT_142ea65b8;
  if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar12 = *puVar1;
    if ((_DAT_1434c8630 != 0) && (plVar9 = (longlong *)0x0, uVar12 < _DAT_1434c8660)) {
      plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
    }
  }
  for (; _DAT_142ea65b8 = lVar5, plVar9 != (longlong *)0x0; plVar9 = (longlong *)plVar9[1]) {
    FUN_141ed8dc0(*plVar9,1);
    lVar5 = _DAT_142ea65b8;
  }
  if ((_DAT_142ea6684 == 0) && (lVar5 != 0)) {
    if ((lVar5 != -0x110) && ((*(uint *)(lVar5 + 300) & 8) == 0)) {
      *(uint *)(lVar5 + 300) = *(uint *)(lVar5 + 300) & 0xfffffffd;
    }
    if (lVar5 != -0x110) {
      *(uint *)(lVar5 + 300) = *(uint *)(lVar5 + 300) & 0xfffffffb;
    }
  }
  _DAT_142ea6684 = _DAT_142ea6684 + 1;
  return 1;
}

