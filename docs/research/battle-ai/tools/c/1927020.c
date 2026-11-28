
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141927020(longlong *param_1,longlong *param_2,longlong param_3,longlong *param_4)

{
  code *pcVar1;
  longlong *plVar2;
  char cVar3;
  longlong lVar4;
  undefined8 uVar5;
  longlong lVar6;
  longlong lVar7;
  undefined8 *puVar8;
  undefined1 *puVar9;
  longlong *plVar10;
  longlong *plVar11;
  uint uVar12;
  uint uVar13;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined4 extraout_XMM0_Da_01;
  undefined4 extraout_XMM0_Da_02;
  undefined4 extraout_XMM0_Da_03;
  undefined4 extraout_XMM0_Da_04;
  undefined4 extraout_XMM0_Da_05;
  undefined4 extraout_XMM0_Da_06;
  undefined4 extraout_XMM0_Da_07;
  undefined4 extraout_XMM0_Da_08;
  undefined4 extraout_XMM0_Da_09;
  undefined4 extraout_XMM0_Da_10;
  undefined4 uVar14;
  undefined1 auStack_188 [24];
  longlong *plStack_170;
  longlong *plStack_168;
  longlong *plStack_160;
  undefined8 uStack_158;
  undefined2 uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined1 uStack_130;
  undefined4 uStack_12c;
  undefined1 auStack_128 [88];
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_78;
  undefined4 uStack_70;
  undefined2 uStack_6c;
  undefined8 uStack_68;
  ulonglong uStack_58;
  undefined8 uStack_48;
  
  uStack_48 = 0x14192703f;
  lVar4 = FUN_141229490();
  lVar4 = -lVar4;
  *(undefined8 *)(&stack0xffffffffffffffe8 + lVar4) = 0xfffffffffffffffe;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc0 + lVar4);
  *(longlong **)(&stack0xffffffffffffffe0 + lVar4) = param_4;
  uVar12 = 0;
  uStack_150 = 0;
  uStack_148 = 0;
  uStack_140 = 0;
  uStack_138 = 0;
  uStack_130 = 0;
  uStack_12c = 0xffffffff;
  uStack_d0 = 0;
  uStack_c8 = 0;
  uStack_c0 = 0;
  uStack_b8 = 0;
  uStack_78 = 0;
  *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419270c4;
  FUN_1400b3c30(auStack_128);
  puVar9 = &stack0xfffffffffffffff0 + lVar4;
  for (lVar7 = 0x2000; lVar7 != 0; lVar7 = lVar7 + -1) {
    *puVar9 = 0;
    puVar9 = puVar9 + 1;
  }
  puVar9 = auStack_188;
  for (lVar7 = 0x28; lVar7 != 0; lVar7 = lVar7 + -1) {
    *puVar9 = 0;
    puVar9 = puVar9 + 1;
  }
  plStack_160 = (longlong *)0x0;
  uStack_158 = 0;
  uStack_150 = 0;
  uStack_148 = 0;
  uStack_140 = 0;
  uStack_138 = 0;
  uStack_130 = 0;
  uStack_12c = 0xffffffff;
  *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927124;
  FUN_1400b3c30(auStack_128);
  uStack_70 = 0xffffffff;
  uStack_6c = 0;
  uStack_68 = 0;
  if (param_1 == *(longlong **)(param_3 + 0x300)) {
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927157;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c6719a = (undefined2)param_1[1];
    _DAT_142c67198 = (undefined2)param_2[1];
    _DAT_142c6719c = 0;
    _DAT_142c671a0 = 0;
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192718e;
    uVar5 = FUN_14171cec0(&DAT_142c64650,0x428836);
    puVar9 = &stack0xfffffffffffffff0 + lVar4;
    for (lVar7 = 0x2000; lVar7 != 0; lVar7 = lVar7 + -1) {
      *puVar9 = 0;
      puVar9 = puVar9 + 1;
    }
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419271af;
    FUN_1417204c0(&stack0xfffffffffffffff0 + lVar4,uVar5,0xfff);
    pcVar1 = *(code **)(*param_1 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419271b8;
    cVar3 = (*pcVar1)(param_1);
    if (cVar3 != '\0') {
      pcVar1 = *(code **)(*param_2 + 0x48);
      *(undefined1 **)((longlong)&uStack_48 + lVar4) = &LAB_1419271c5;
      (*pcVar1)(param_2);
    }
    pcVar1 = *(code **)(*param_1 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419271ce;
    cVar3 = (*pcVar1)(param_1);
    if ((cVar3 == '\0') ||
       (uVar14 = extraout_XMM0_Da, param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      pcVar1 = *(code **)(*param_2 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419271eb;
      cVar3 = (*pcVar1)(param_2);
      uVar14 = extraout_XMM0_Da_00;
      if ((cVar3 == '\0') ||
         (plVar11 = param_1, plVar10 = param_2, param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0)))
      goto LAB_141927204;
    }
    else {
LAB_141927204:
      plVar11 = param_2;
      plVar10 = param_1;
    }
    if (plVar10 != (longlong *)0x0) {
      pcVar1 = *(code **)(*plVar10 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927218;
      cVar3 = (*pcVar1)(plVar10);
      uVar14 = extraout_XMM0_Da_01;
      if (cVar3 != '\0') {
        plStack_170 = plVar10;
      }
    }
    if (plVar11 != (longlong *)0x0) {
      pcVar1 = *(code **)(*plVar11 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192723a;
      cVar3 = (*pcVar1)(plVar11);
      uVar14 = extraout_XMM0_Da_02;
      if (cVar3 != '\0') {
        plStack_168 = plVar11;
      }
    }
    lVar7 = *param_4;
    puVar8 = *(undefined8 **)(lVar7 + 8);
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192726c;
    plStack_160 = param_2;
    uVar5 = FUN_1400d41e0(uVar14,lVar7,puVar8,&stack0xfffffffffffffff0 + lVar4);
    lVar6 = param_4[1];
    if (lVar6 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927610;
      FUN_141227b78(&UNK_142575aa0);
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  else {
    if (param_1 != *(longlong **)(param_3 + 0x308)) {
      if (param_1 != (longlong *)0x0) {
        pcVar1 = *(code **)(*param_1 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419273f3;
        cVar3 = (*pcVar1)(param_1);
        if (cVar3 != '\0') {
          plVar11 = (longlong *)(param_3 + 0x30);
LAB_141927402:
          uVar13 = 0;
          plVar10 = plVar11;
          if ((longlong *)*plVar11 == (longlong *)0x0) goto LAB_141927428;
          pcVar1 = *(code **)(*(longlong *)*plVar11 + 0x48);
          *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927411;
          cVar3 = (*pcVar1)();
          if ((cVar3 == '\0') || (*(short *)(*plVar11 + 8) != (short)param_1[1]))
          goto LAB_141927428;
LAB_14192746d:
          if (uVar12 != 0xffffffff) {
            *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927483;
            FUN_141720240(&DAT_142c64650);
            _DAT_142c6719a = (undefined2)param_1[1];
            _DAT_142c67198 = (undefined2)param_2[1];
            _DAT_142c6719c = 0;
            _DAT_142c671a0 = 0;
            *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419274bd;
            uVar5 = FUN_14171cec0(&DAT_142c64650,0x428838);
            puVar9 = &stack0xfffffffffffffff0 + lVar4;
            for (lVar7 = 0x2000; lVar7 != 0; lVar7 = lVar7 + -1) {
              *puVar9 = 0;
              puVar9 = puVar9 + 1;
            }
            *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419274de;
            FUN_1417204c0(&stack0xfffffffffffffff0 + lVar4,uVar5,0xfff);
            pcVar1 = *(code **)(*param_1 + 0x48);
            *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419274e7;
            cVar3 = (*pcVar1)(param_1);
            if (cVar3 != '\0') {
              pcVar1 = *(code **)(*param_2 + 0x48);
              *(undefined1 **)((longlong)&uStack_48 + lVar4) = &LAB_1419274f4;
              (*pcVar1)(param_2);
            }
            pcVar1 = *(code **)(*param_1 + 0x48);
            *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419274fd;
            cVar3 = (*pcVar1)(param_1);
            if ((cVar3 == '\0') ||
               (uVar14 = extraout_XMM0_Da_07, param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
              pcVar1 = *(code **)(*param_2 + 0x48);
              *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192751a;
              cVar3 = (*pcVar1)(param_2);
              uVar14 = extraout_XMM0_Da_08;
              if ((cVar3 == '\0') ||
                 (plVar11 = param_1, plVar10 = param_2,
                 param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) goto LAB_141927533;
            }
            else {
LAB_141927533:
              plVar11 = param_2;
              plVar10 = param_1;
            }
            if (plVar10 != (longlong *)0x0) {
              pcVar1 = *(code **)(*plVar10 + 0x48);
              *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927547;
              cVar3 = (*pcVar1)(plVar10);
              uVar14 = extraout_XMM0_Da_09;
              if (cVar3 != '\0') {
                plStack_170 = plVar10;
              }
            }
            if (plVar11 != (longlong *)0x0) {
              pcVar1 = *(code **)(*plVar11 + 0x48);
              *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927569;
              cVar3 = (*pcVar1)(plVar11);
              uVar14 = extraout_XMM0_Da_10;
              if (cVar3 != '\0') {
                plStack_168 = plVar11;
              }
            }
            param_4 = *(longlong **)(&stack0xffffffffffffffe0 + lVar4);
            lVar7 = *param_4;
            puVar8 = *(undefined8 **)(lVar7 + 8);
            *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419275a0;
            plStack_160 = param_2;
            uVar5 = FUN_1400d41e0(uVar14,lVar7,puVar8,&stack0xfffffffffffffff0 + lVar4);
            lVar6 = param_4[1];
            if (lVar6 == 0x7b4dc992aa063) {
              *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927603;
              FUN_141227b78(&UNK_142575aa0);
              pcVar1 = (code *)swi(3);
              (*pcVar1)();
              return;
            }
            goto LAB_1419275ba;
          }
        }
      }
      goto LAB_1419275c8;
    }
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419272a9;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c6719a = (undefined2)param_1[1];
    _DAT_142c67198 = (undefined2)param_2[1];
    _DAT_142c6719c = 0;
    _DAT_142c671a0 = 0;
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419272e0;
    uVar5 = FUN_14171cec0(&DAT_142c64650,0x428837);
    puVar9 = &stack0xfffffffffffffff0 + lVar4;
    for (lVar7 = 0x2000; lVar7 != 0; lVar7 = lVar7 + -1) {
      *puVar9 = 0;
      puVar9 = puVar9 + 1;
    }
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927301;
    FUN_1417204c0(&stack0xfffffffffffffff0 + lVar4,uVar5,0xfff);
    pcVar1 = *(code **)(*param_1 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192730a;
    cVar3 = (*pcVar1)(param_1);
    if (cVar3 != '\0') {
      pcVar1 = *(code **)(*param_2 + 0x48);
      *(undefined1 **)((longlong)&uStack_48 + lVar4) = &LAB_141927317;
      (*pcVar1)(param_2);
    }
    pcVar1 = *(code **)(*param_1 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927320;
    cVar3 = (*pcVar1)(param_1);
    if ((cVar3 == '\0') ||
       (uVar14 = extraout_XMM0_Da_03, param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      pcVar1 = *(code **)(*param_2 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192733d;
      cVar3 = (*pcVar1)(param_2);
      uVar14 = extraout_XMM0_Da_04;
      if ((cVar3 == '\0') ||
         (plVar11 = param_1, plVar10 = param_2, param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0)))
      goto LAB_141927356;
    }
    else {
LAB_141927356:
      plVar11 = param_2;
      plVar10 = param_1;
    }
    if (plVar10 != (longlong *)0x0) {
      pcVar1 = *(code **)(*plVar10 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192736a;
      cVar3 = (*pcVar1)(plVar10);
      uVar14 = extraout_XMM0_Da_05;
      if (cVar3 != '\0') {
        plStack_170 = plVar10;
      }
    }
    if (plVar11 != (longlong *)0x0) {
      pcVar1 = *(code **)(*plVar11 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192738c;
      cVar3 = (*pcVar1)(plVar11);
      uVar14 = extraout_XMM0_Da_06;
      if (cVar3 != '\0') {
        plStack_168 = plVar11;
      }
    }
    lVar7 = *param_4;
    puVar8 = *(undefined8 **)(lVar7 + 8);
    *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419273be;
    plStack_160 = param_2;
    uVar5 = FUN_1400d41e0(uVar14,lVar7,puVar8,&stack0xfffffffffffffff0 + lVar4);
    lVar6 = param_4[1];
    if (lVar6 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x14192761d;
      FUN_141227b78(&UNK_142575aa0);
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
LAB_1419275ba:
  param_4[1] = lVar6 + 1;
  *(undefined8 *)(lVar7 + 8) = uVar5;
  *puVar8 = uVar5;
LAB_1419275c8:
  *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419275d4;
  FUN_1400b3de0(auStack_128);
  *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x1419275e3;
  FUN_1412286e0(uStack_58 ^ (ulonglong)(&stack0xffffffffffffffc0 + lVar4));
  return;
LAB_141927428:
  do {
    plVar2 = (longlong *)plVar10[1];
    if (plVar2 != (longlong *)0x0) {
      pcVar1 = *(code **)(*plVar2 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar4) = 0x141927439;
      cVar3 = (*pcVar1)(plVar2);
      if ((cVar3 != '\0') && ((short)plVar2[1] == (short)param_1[1])) goto LAB_14192746d;
    }
    uVar13 = uVar13 + 1;
    plVar10 = plVar10 + 1;
  } while (uVar13 < 2);
  uVar12 = uVar12 + 1;
  plVar11 = plVar11 + 9;
  if (9 < uVar12) goto LAB_1419275c8;
  goto LAB_141927402;
}

