
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418fb3b0(longlong *param_1,longlong *param_2)

{
  undefined4 uVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  char cVar5;
  char cVar6;
  int iVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  longlong lVar10;
  longlong lVar11;
  undefined1 uVar12;
  undefined4 uVar13;
  longlong *plStackX_8;
  undefined1 auStackX_18 [8];
  longlong lStackX_20;
  undefined **ppuVar14;
  undefined **ppuVar15;
  undefined8 in_stack_fffffffffffffe68;
  undefined8 in_stack_fffffffffffffe70;
  undefined4 uVar16;
  undefined *puStack_168;
  undefined4 *puStack_160;
  undefined *puStack_158;
  undefined4 *puStack_150;
  longlong lStack_148;
  undefined8 uStack_140;
  undefined1 *puStack_138;
  longlong lStack_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined4 uStack_108;
  undefined2 uStack_104;
  undefined1 uStack_102;
  undefined4 uStack_100;
  undefined1 uStack_fc;
  longlong lStack_e8;
  longlong lStack_e0;
  undefined1 auStack_d8 [8];
  undefined4 *puStack_d0;
  longlong lStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined1 auStack_b0 [16];
  undefined8 uStack_a0;
  undefined1 auStack_98 [16];
  undefined1 auStack_88 [80];
  
  uVar16 = (undefined4)((ulonglong)in_stack_fffffffffffffe70 >> 0x20);
  uVar13 = (undefined4)((ulonglong)in_stack_fffffffffffffe68 >> 0x20);
  uStack_a0 = 0xfffffffffffffffe;
  if ((longlong *)*param_1 == (longlong *)0x0) {
    return;
  }
  cVar5 = (**(code **)(*(longlong *)*param_1 + 0x48))();
  if (cVar5 == '\0') {
    return;
  }
  if ((longlong *)param_1[3] == (longlong *)0x0) {
    return;
  }
  cVar5 = (**(code **)(*(longlong *)param_1[3] + 0x48))();
  if (cVar5 == '\0') {
    return;
  }
  if ((longlong *)param_1[4] == (longlong *)0x0) {
    return;
  }
  cVar5 = (**(code **)(*(longlong *)param_1[4] + 0x48))();
  if (cVar5 == '\0') {
    return;
  }
  if ((longlong *)param_1[1] == (longlong *)0x0) {
    return;
  }
  cVar5 = (**(code **)(*(longlong *)param_1[1] + 0x48))();
  if (cVar5 == '\0') {
    return;
  }
  if ((longlong *)param_1[2] == (longlong *)0x0) {
    return;
  }
  cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))();
  if (cVar5 == '\0') {
    return;
  }
  cVar5 = func_0x00014001ad90(param_1 + 6);
  if (cVar5 != '\0') {
    return;
  }
  if ((int)param_1[8] < 1) {
    return;
  }
  ppuVar15 = (undefined **)param_1[1];
  lStack_148 = FUN_1417121d0(ppuVar15);
  lStackX_20 = *param_1;
  uStack_140 = FUN_1417121d0(lStackX_20);
  lStack_e0 = param_1[2];
  plVar2 = *(longlong **)(lStack_e0 + 0xc0);
  lVar3 = plVar2[4];
  plVar4 = (longlong *)param_1[3];
  lStack_e8 = param_1[4];
  FUN_1400e5620(auStack_d8,param_1 + 6);
  lVar11 = lStackX_20;
  uVar1 = (undefined4)param_1[8];
  ppuVar14 = ppuVar15;
  cVar5 = FUN_1418f4870(plVar2,plVar4,uStack_140,lStackX_20,ppuVar15,lStack_148,
                        CONCAT44(uVar13,uVar1));
  plStackX_8 = (longlong *)CONCAT71(plStackX_8._1_7_,cVar5);
  if (cVar5 != '\0') {
    FUN_14189bce0(param_2);
    *param_2 = lVar3;
    param_2[1] = 0;
    param_2[2] = lVar11;
    param_2[3] = 0;
    func_0x000141899d10(param_2,2);
    param_2[5] = (longlong)ppuVar15;
    FUN_141899e30();
    FUN_14189b9d0(param_2);
    uVar8 = FUN_1400e5620(auStack_98,auStack_d8);
    FUN_141462cc0(uVar8,param_2,0,uVar1);
    cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2);
    if ((cVar5 == '\0') || (plVar2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      cVar5 = (char)plStackX_8;
    }
    else {
      puStack_158 = &UNK_14258bfe8;
      puStack_150 = (undefined4 *)0x0;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_150 = (undefined4 *)0x0;
      }
      else {
        puStack_150 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      puStack_168 = &UNK_14258bfa8;
      puStack_160 = (undefined4 *)0x0;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_160 = (undefined4 *)0x0;
      }
      else {
        puStack_160 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      auStackX_18[0] = 0;
      puStack_138 = auStack_b0;
      uVar8 = FUN_14001c6e0(auStack_b0,&puStack_168);
      uVar9 = FUN_1400e5620(&lStack_c8,auStack_d8);
      ppuVar15 = &puStack_168;
      ppuVar14 = &puStack_158;
      FUN_1405e8f40(auStack_88,param_2,uVar9,uVar8,ppuVar14,ppuVar15,auStackX_18,
                    CONCAT44(uVar16,uVar1),0,1,1);
      uVar8 = FUN_1405ea270(&lStack_130,auStack_88);
      iVar7 = FUN_141431570(uVar8);
      while (iVar7 == 0) {
        uVar13 = (undefined4)((ulonglong)ppuVar14 >> 0x20);
        FUN_141720240(&DAT_142c64650);
        uVar8 = FUN_14171cec0(&DAT_142c64650,0xeb17);
        ppuVar15 = (undefined **)((ulonglong)ppuVar15 & 0xffffffffffffff00);
        ppuVar14 = (undefined **)CONCAT44(uVar13,0x7fffffff);
        iVar7 = FUN_140016710(uVar8,0x4d0,0x4ac,0,ppuVar14,ppuVar15);
        if (iVar7 != 0) {
          cVar5 = '\0';
          FUN_1418f5170(lStackX_20,plVar4);
          goto LAB_1418fb753;
        }
        uVar8 = FUN_1405ea270(&lStack_130,auStack_88);
        iVar7 = FUN_141431570(uVar8);
      }
      cVar5 = (char)plStackX_8;
LAB_1418fb753:
      FUN_1400eb200(auStack_88);
      puStack_168 = &UNK_14258bfa8;
      uVar13 = 0x14000;
      if ((puStack_160 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_160 == (undefined4 *)0x0) {
          uVar16 = 0x14000;
        }
        else {
          uVar16 = *puStack_160;
        }
        FUN_140015010(0x1434c8620,uVar16);
        FUN_140015180(0x1434c8668,puStack_160);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puStack_160 = (undefined4 *)0x0;
      puStack_158 = &UNK_14258bfe8;
      if ((puStack_150 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_150 != (undefined4 *)0x0) {
          uVar13 = *puStack_150;
        }
        FUN_140015010(0x1434c8620,uVar13);
        FUN_140015180(0x1434c8668,puStack_150);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puStack_150 = (undefined4 *)0x0;
      lVar11 = lStackX_20;
    }
    cVar6 = (**(code **)(*plVar2 + 0x48))(plVar2);
    if (((cVar6 == '\0') || (plVar2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
       (cVar6 = FUN_141899380(param_2), cVar6 != '\0')) {
      ppuVar14 = (undefined **)0x2;
      cVar6 = FUN_1418fc720(plVar2,lVar11,uStack_140,2,2,lStack_148,lStack_e8,0);
      if (cVar6 == '\0') {
        FUN_141899670(param_2);
      }
    }
    if (cVar5 != '\0') goto LAB_1418fbaa6;
  }
  cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2);
  if ((cVar5 == '\0') || (plVar2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    if (plVar4 != (longlong *)0x0) {
      cVar5 = (**(code **)(*plVar4 + 0x48))(plVar4);
      if ((cVar5 != '\0') && (plVar4 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) goto LAB_1418fb928;
      goto LAB_1418fb96c;
    }
LAB_1418fb989:
    cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2);
    if ((cVar5 != '\0') && (plVar2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) goto LAB_1418fb9a6;
    uVar12 = 0;
  }
  else {
LAB_1418fb928:
    FUN_141720240(&DAT_142c64650);
    DAT_142c671ac = *(undefined1 *)(plVar2[3] + 8);
    _DAT_142c67198 = (undefined2)plVar4[1];
    uVar8 = FUN_14171cec0(&DAT_142c64650,0xeaf4);
    FUN_14000fd60(uVar8,0,0);
LAB_1418fb96c:
    cVar5 = (**(code **)(*plVar4 + 0x48))(plVar4);
    if ((cVar5 == '\0') || (plVar4 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) goto LAB_1418fb989;
LAB_1418fb9a6:
    uVar12 = 1;
  }
  lVar11 = lStack_e0;
  lVar3 = lStack_148;
  if (*(char *)(lStack_148 + 8) != *(char *)(lStack_e0 + 8)) {
    lVar10 = FUN_140685840();
    FUN_141773630(lVar3,lVar11,*(undefined4 *)(lVar10 + 0x510),0,ppuVar14,uVar12);
  }
  lStack_130 = 0;
  uStack_120 = 0;
  uStack_118 = _DAT_1427b2810;
  uStack_110 = _UNK_1427b2818;
  uStack_108 = 0x10000;
  uStack_104 = 0;
  uStack_102 = 0;
  uStack_100 = 0;
  uStack_fc = 0;
  uStack_128 = 0;
  plStackX_8 = plVar2;
  FUN_140033f50(&lStack_130,0,&plStackX_8);
  uStack_118 = _DAT_1427b2330;
  uStack_110 = _UNK_1427b2338;
  uStack_108 = CONCAT22(uStack_108._2_2_,1);
  uStack_104 = CONCAT11(uVar12,(undefined1)uStack_104);
  lStack_c8 = 0;
  uStack_c0 = 0;
  uStack_b8 = 0;
  FUN_1417ace20(&lStack_130,plVar4,&lStack_c8,0,0);
  lVar3 = lStack_c8;
  if (lStack_c8 != 0) {
    lVar11 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar11 + 0x28) + 0x58))(*(longlong **)(lVar11 + 0x28),lVar3);
  }
  FUN_14189d4c0(param_2);
  lVar3 = lStack_130;
  if (lStack_130 != 0) {
    lVar11 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar11 + 0x28) + 0x58))(*(longlong **)(lVar11 + 0x28),lVar3);
  }
LAB_1418fbaa6:
  if ((puStack_d0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puStack_d0);
    FUN_140015180(0x1434c8668,puStack_d0);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

