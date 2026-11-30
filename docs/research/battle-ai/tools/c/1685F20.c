
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141685f20(undefined8 *param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  longlong *plVar3;
  undefined *puVar4;
  uint *puVar5;
  undefined8 uVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  uint uVar9;
  longlong lVar10;
  longlong *plVar11;
  longlong *plVar12;
  undefined1 auStack_9e8 [32];
  undefined *puStack_9c8;
  ulonglong uStack_9c0;
  undefined8 *puStack_9b8;
  undefined4 uStack_9b0;
  undefined2 uStack_9a8;
  undefined2 uStack_9a6;
  undefined4 uStack_9a4;
  uint *puStack_9a0;
  undefined8 uStack_998;
  undefined8 uStack_990;
  undefined8 uStack_988;
  undefined4 uStack_980;
  undefined4 uStack_97c;
  undefined8 uStack_978;
  undefined8 uStack_970;
  longlong alStack_968 [4];
  undefined4 uStack_948;
  undefined4 uStack_944;
  undefined8 uStack_940;
  undefined8 uStack_938;
  undefined8 uStack_930;
  undefined8 uStack_928;
  undefined8 uStack_920;
  undefined8 uStack_918;
  undefined8 uStack_910;
  undefined8 uStack_908;
  undefined4 uStack_900;
  undefined4 uStack_8fc;
  undefined8 uStack_8f8;
  uint uStack_8f0;
  undefined4 uStack_8ec;
  undefined8 uStack_8e8;
  undefined8 uStack_8e0;
  ulonglong uStack_8d8;
  undefined8 auStack_8c8 [252];
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined8 uStack_38;
  undefined8 uStack_30;
  ulonglong uStack_28;
  
  uStack_8f8 = 0xfffffffffffffffe;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_9e8;
  *(int *)((longlong)param_1 + 0x234) = param_2;
  uStack_8e0 = _DAT_1427b1d80;
  uStack_8d8 = _UNK_1427b1d88;
  uStack_8f0 = uStack_8f0 & 0xffffff00;
  puVar4 = &UNK_142006b60;
  if (param_2 != 0) {
    puVar4 = &UNK_142006b58;
  }
  lVar10 = -1;
  do {
    lVar10 = lVar10 + 1;
  } while (puVar4[lVar10] != '\0');
  FUN_140172e20(&uStack_8f0,puVar4);
  FUN_1400b0080(&uStack_8f0,&UNK_141febab4,1);
  FUN_1400b0080(&uStack_8f0,&UNK_142006ae0,0xd);
  puStack_9a0 = &uStack_8f0;
  if (0xf < uStack_8d8) {
    puStack_9a0 = (uint *)CONCAT44(uStack_8ec,uStack_8f0);
  }
  lVar10 = FUN_140014ed0();
  uStack_988 = *(undefined8 *)(lVar10 + 0x100);
  uStack_9a8 = 0xffff;
  uStack_9a6 = 0xffff;
  plVar12 = (longlong *)0x0;
  uStack_998 = 0xffffffff00000000;
  uStack_990 = 0;
  uStack_980 = 0;
  puVar5 = (uint *)FUN_1417d9ee0(uStack_988,&uStack_9a8,alStack_968);
  if (0xf < uStack_8d8) {
    uVar6 = CONCAT44(uStack_8ec,uStack_8f0);
    lVar10 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar10 + 0x28) + 0x58))(*(longlong **)(lVar10 + 0x28),uVar6);
  }
  *param_1 = puVar5;
  uVar9 = *puVar5;
  *(uint *)(param_1 + 0x37) = uVar9;
  puVar5 = puVar5 + 1;
  lVar10 = FUN_140014ed0();
  alStack_968[0] = CONCAT44(alStack_968[0]._4_4_,0x7a);
  alStack_968[1] = 0;
  uVar6 = (**(code **)(**(longlong **)(lVar10 + 0x100) + 0x28))
                    (*(longlong **)(lVar10 + 0x100),(ulonglong)uVar9 << 3,alStack_968);
  param_1[1] = uVar6;
  plVar7 = plVar12;
  if (*(int *)(param_1 + 0x37) != 0) {
    do {
      *(uint *)(param_1[1] + (longlong)plVar7 * 8) = *puVar5;
      *(uint *)(param_1[1] + 4 + (longlong)plVar7 * 8) = puVar5[1];
      puVar5 = puVar5 + 2;
      uVar9 = (int)plVar7 + 1;
      plVar7 = (longlong *)(ulonglong)uVar9;
    } while (uVar9 < *(uint *)(param_1 + 0x37));
  }
  if ((_DAT_142e99c98 == 0) || (*(char *)(_DAT_142e99c98 + 0x188) == -1)) {
    FUN_1416ac280();
  }
  FUN_14163dad0(param_1);
  puVar8 = auStack_8c8;
  plVar7 = plVar12;
  do {
    puStack_9a0 = (uint *)_DAT_142c0a268;
    uStack_998 = 0x50000001;
    uStack_990 = CONCAT44(uStack_990._4_4_,0x76);
    *puVar8 = _DAT_1427b7270;
    puVar8[1] = _UNK_1427b7278;
    puVar8[2] = CONCAT44(uStack_944,0x28);
    puVar8[3] = CONCAT44(uStack_9a4,CONCAT22(uStack_9a6,0xffff));
    puVar8[4] = _DAT_142c0a268;
    puVar8[5] = 0x50000001;
    puVar8[6] = uStack_990;
    puVar8[7] = uStack_988;
    puVar8[8] = CONCAT44(uStack_97c,uStack_980);
    puVar8[9] = uStack_978;
    puVar8[10] = uStack_970;
    puVar8[0xb] = CONCAT44(uStack_8fc,0xffffffff);
    uVar9 = (int)plVar7 + 1;
    plVar7 = (longlong *)(ulonglong)uVar9;
    puVar8 = puVar8 + 0xc;
  } while (uVar9 < 0x17);
  uStack_d0 = CONCAT44(uStack_9a4,0xd95);
  uStack_a8 = CONCAT44(uStack_97c,uStack_980);
  uStack_e8 = _DAT_1427b6cf0;
  uStack_e0 = _UNK_1427b6cf8;
  uStack_d8 = CONCAT44(uStack_944,0x100);
  uStack_c8 = _DAT_142c0a268;
  uStack_c0 = 0x50000001;
  uStack_b8 = uStack_990;
  uStack_b0 = uStack_988;
  uStack_a0 = uStack_978;
  uStack_90 = CONCAT44(uStack_8fc,0xffffffff);
  uStack_98 = uStack_970;
  uStack_9a8 = 0xd96;
  uStack_9a6 = 0;
  uStack_948 = 0x100;
  uStack_940 = CONCAT44(uStack_9a4,0xd96);
  uStack_938 = _DAT_142c0a268;
  uStack_930 = 0x50000001;
  uStack_928 = uStack_990;
  uStack_918 = CONCAT44(uStack_97c,uStack_980);
  uStack_920 = uStack_988;
  uStack_910 = uStack_978;
  uVar6 = uStack_910;
  uStack_908 = uStack_970;
  uStack_900 = 0xffffffff;
  uStack_88 = _DAT_1427b6cf0;
  uStack_80 = _UNK_1427b6cf8;
  uStack_78 = CONCAT44(uStack_944,0x100);
  uStack_68 = _DAT_142c0a268;
  uStack_60 = 0x50000001;
  uStack_58 = uStack_990;
  uStack_50 = uStack_988;
  uStack_910._0_4_ = (undefined4)uStack_978;
  uStack_910._4_4_ = (undefined4)((ulonglong)uStack_978 >> 0x20);
  uStack_48 = uStack_980;
  uStack_44 = uStack_97c;
  uStack_40 = (undefined4)uStack_910;
  uStack_3c = uStack_910._4_4_;
  uStack_30 = CONCAT44(uStack_8fc,0xffffffff);
  uStack_38 = uStack_970;
  uStack_910 = uVar6;
  uStack_70 = uStack_940;
  lVar10 = FUN_140014ed0();
  uStack_8f0 = 0x35;
  uStack_8e8 = 0;
  alStack_968[0] =
       (**(code **)(**(longlong **)(lVar10 + 0x118) + 0x28))
                 (*(longlong **)(lVar10 + 0x118),0x1a0,&uStack_8f0);
  plVar7 = plVar12;
  if (alStack_968[0] != 0) {
    plVar7 = (longlong *)FUN_141ede250(alStack_968[0]);
  }
  param_1[0x36] = plVar7;
  uStack_9b0 = 0x17;
  puStack_9b8 = auStack_8c8;
  uStack_9c0 = 0;
  puStack_9c8 = (undefined *)CONCAT44(puStack_9c8._4_4_,0x438);
  (**(code **)(*plVar7 + 0x228))(plVar7,0,0,0x780);
  (**(code **)(*(longlong *)param_1[0x36] + 0x80))((longlong *)param_1[0x36],0xc);
  plVar7 = plVar12;
  do {
    plVar11 = *(longlong **)(*(longlong *)(param_1[0x36] + 0x148) + (longlong)(int)plVar7 * 8);
    if ((plVar11 != (longlong *)0x0) &&
       ((puVar8 = (undefined8 *)(**(code **)(*plVar11 + 0x88))(plVar11,0,0),
        *(char *)((longlong)plVar11 + 0x112) != '\x01' ||
        (lVar10 = (**(code **)*puVar8)(puVar8), lVar10 != 0)))) {
      *(uint *)((longlong)plVar11 + 0x104) = *(uint *)((longlong)plVar11 + 0x104) | 0x40;
    }
    uVar9 = (int)plVar7 + 1;
    plVar7 = (longlong *)(ulonglong)uVar9;
  } while (uVar9 < 0x17);
  puStack_9b8 = (undefined8 *)0x0;
  uStack_9c0 = uStack_9c0 & 0xffffffff00000000;
  puStack_9c8 = &UNK_142006af0;
  (**(code **)(param_1[2] + 0x220))(param_1 + 2,0,0,0);
  (**(code **)(param_1[2] + 0x80))(param_1 + 2,0xc);
  FUN_141d17320(param_1 + 2,_DAT_1421a0e98,0xd95);
  FUN_141d17320(param_1 + 2,_DAT_1421a0ea0,0xd96);
  FUN_141d17320(param_1 + 2,_DAT_1421a0ea8,0xd97);
  FUN_141d16e10(param_1 + 0x2a,0x1d,param_1[0x36]);
  plVar7 = plVar12;
  if (*(int *)(param_1 + 0x2c) < 0x1e) goto LAB_1416864e6;
  plVar7 = param_1 + 0x30;
  plVar11 = plVar12;
  do {
    if (*plVar7 != 0) {
      puVar5 = *(uint **)(*plVar7 + 8);
      plVar3 = plVar12;
      if ((puVar5 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar9 = *puVar5;
        if ((_DAT_1434c8630 != 0) && (uVar9 < _DAT_1434c8660)) {
          plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
        }
      }
      for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
        if (*(int *)*plVar3 == 0x1d) {
          plVar7 = *(longlong **)((int *)*plVar3 + 2);
          if (plVar7 == (longlong *)0x0) goto LAB_14168648d;
          goto LAB_1416864e6;
        }
      }
    }
    uVar9 = (int)plVar11 + 1;
    plVar11 = (longlong *)(ulonglong)uVar9;
    plVar7 = plVar7 + 1;
  } while ((int)uVar9 < 2);
LAB_14168648d:
  plVar7 = plVar12;
  if ((*(int *)(param_1 + 0x2c) < 0x1e) || (param_1[0x32] == 0)) goto LAB_1416864e6;
  puVar5 = *(uint **)(param_1[0x32] + 8);
  if ((puVar5 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1416864c2:
    puVar8 = (undefined8 *)0x0;
  }
  else {
    uVar9 = *puVar5;
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar9)) goto LAB_1416864c2;
    puVar8 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
  }
  for (; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)puVar8[1]) {
    piVar2 = (int *)*puVar8;
    if ((piVar2 != (int *)0x0) && (*piVar2 == 0x1d)) {
      plVar7 = *(longlong **)(piVar2 + 2);
      break;
    }
  }
LAB_1416864e6:
  FUN_141ed4f50(param_1[0x2d],0x1d,plVar7);
  (**(code **)(param_1[2] + 0x48))(param_1 + 2);
  if ((((0x1a < *(int *)(param_1 + 0x2c)) && (*(longlong *)(param_1[0x2b] + 0xd0) != 0)) &&
      (iVar1 = *(int *)(param_1[0x2a] + 0x9c0), 1 < iVar1)) && ((iVar1 < 5 || (iVar1 - 7U < 2)))) {
    puStack_9b8 = (undefined8 *)CONCAT71(puStack_9b8._1_7_,1);
    uStack_9c0 = uStack_9c0 & 0xffffffff00000000;
    puStack_9c8 = (undefined *)CONCAT44(puStack_9c8._4_4_,1);
    FUN_141d122d0(*(longlong *)(param_1[0x2b] + 0xd0),0xd97,param_1 + 2,1);
  }
  param_1[0x42] = 0;
  param_1[0x43] = 10;
  param_1[0x44] = 0;
  *(undefined4 *)(param_1 + 0x46) = 1;
  *(undefined4 *)(param_1 + 0x45) = 0x7f7fffff;
  *(undefined4 *)((longlong)param_1 + 0x22c) = 0x7f7fffff;
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_9e8);
  return;
}

