
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141601600(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  uint *puVar1;
  int *piVar2;
  longlong *plVar3;
  char cVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong *plVar7;
  undefined8 uVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  longlong *plVar11;
  int iVar12;
  longlong *plVar13;
  uint uVar14;
  int *piVar15;
  longlong lVar16;
  int iVar17;
  undefined1 auStack_108 [32];
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined4 uStack_d8;
  undefined8 uStack_d0;
  undefined **ppuStack_c8;
  undefined4 auStack_c0 [2];
  undefined8 uStack_b8;
  longlong *plStack_b0;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined *puStack_a0;
  longlong *plStack_98;
  undefined **ppuStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined4 uStack_48;
  ulonglong uStack_40;
  
  uStack_60 = 0xfffffffffffffffe;
  uStack_40 = _DAT_142c03448 ^ (ulonglong)auStack_108;
  plStack_b0 = param_1;
  if ((_DAT_142e99c98 == 0) || (cVar4 = *(char *)(_DAT_142e99c98 + 0x188), cVar4 == -1)) {
    cVar4 = FUN_1416ac280();
  }
  plVar13 = (longlong *)0x0;
  uStack_d0 = 0;
  uStack_d8 = 0;
  uStack_e0 = 0;
  puStack_e8 = &UNK_142001d38;
  if (cVar4 != '\x01') {
    puStack_e8 = &UNK_142001d10;
  }
  FUN_141ee0de0(param_1,0,0,param_4);
  FUN_141d17320(param_1,_DAT_14219ed20,0x12);
  FUN_141d17320(param_1,_DAT_14219ed28,0x13);
  FUN_141d17320(param_1,_DAT_14219ed30,0x229);
  FUN_141d17320(param_1,_DAT_14219ed38,0x287);
  FUN_141d17320(param_1,_DAT_14219ed48,0x12);
  FUN_141d17320(param_1,_DAT_14219ed50,0x63d);
  FUN_141d17320(param_1,_DAT_14219ed58,0x667);
  FUN_141d17320(param_1,_DAT_14219ed60,0x668);
  FUN_141d17320(param_1,_DAT_14219ed68,0x640);
  FUN_141d17320(param_1,_DAT_14219ed40,0x3aa);
  uStack_58 = _DAT_1427b35e0;
  uStack_50 = _UNK_1427b35e8;
  uStack_48 = 7;
  plVar11 = param_1 + 0x28;
  piVar15 = (int *)&uStack_58;
  plVar10 = param_1 + 0x42;
  lVar16 = 5;
  do {
    iVar17 = *piVar15;
    FUN_141d17570(plVar11,&uStack_a8,iVar17);
    lVar5 = FUN_140014ed0();
    auStack_c0[0] = 0x35;
    uStack_b8 = 0;
    plVar6 = (longlong *)
             (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                       (*(longlong **)(lVar5 + 0x118),0x1a0,auStack_c0);
    plVar7 = plVar13;
    ppuStack_c8 = (undefined **)plVar6;
    if (plVar6 != (longlong *)0x0) {
      FUN_141ede250(plVar6);
      *plVar6 = (longlong)&UNK_1425e54e8;
      plVar7 = plVar6;
    }
    *plVar10 = (longlong)plVar7;
    uStack_d0 = 0;
    uStack_d8 = 0;
    uStack_e0 = 0;
    puStack_e8 = &UNK_142001c50;
    FUN_141ee0de0(plVar7,0,0,plStack_b0);
    FUN_141d17320(plVar7,_DAT_14219eba8,0x65e);
    (**(code **)(*plVar7 + 0x108))(plVar7,0);
    *(uint *)(plVar7 + 8) = *(uint *)(plVar7 + 8) | 8;
    puStack_e8 = (undefined *)((ulonglong)puStack_e8 & 0xffffffff00000000);
    FUN_141d16aa0(plVar11,iVar17,*plVar10,0x14);
    plVar7 = (longlong *)FUN_141d15440(plVar11,iVar17);
    if ((((plVar7 == (longlong *)0x0) && (plVar7 = plVar13, -1 < iVar17)) &&
        (iVar17 < (int)param_1[0x2a])) && (param_1[0x30] != 0)) {
      puVar1 = *(uint **)(param_1[0x30] + 8);
      if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1416018ad:
        puVar9 = (undefined8 *)0x0;
      }
      else {
        uVar14 = *puVar1;
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_1416018ad;
        puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
      }
      for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
        piVar2 = (int *)*puVar9;
        if ((piVar2 != (int *)0x0) && (*piVar2 == iVar17)) {
          plVar7 = *(longlong **)(piVar2 + 2);
          break;
        }
      }
    }
    FUN_141ed4f50(param_1[0x2b],iVar17,plVar7);
    plVar10 = plVar10 + 1;
    piVar15 = piVar15 + 1;
    lVar16 = lVar16 + -1;
  } while (lVar16 != 0);
  uStack_58 = _DAT_1427b4090;
  uStack_50 = _UNK_1427b4098;
  uStack_48 = 0xd;
  piVar15 = (int *)&uStack_58;
  plVar10 = plStack_b0 + 0x3d;
  lVar16 = 5;
  do {
    iVar17 = *piVar15;
    FUN_141d17570(plVar11,&uStack_a8,iVar17);
    lVar5 = FUN_140014ed0();
    auStack_c0[0] = 0x35;
    uStack_b8 = 0;
    plVar6 = (longlong *)
             (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                       (*(longlong **)(lVar5 + 0x118),0x1b0,auStack_c0);
    plVar7 = plVar13;
    ppuStack_c8 = (undefined **)plVar6;
    if (plVar6 != (longlong *)0x0) {
      FUN_141ede250(plVar6);
      *plVar6 = (longlong)&UNK_1425e5728;
      plVar6[0x34] = 0;
      plVar6[0x35] = 0;
      plVar7 = plVar6;
    }
    *plVar10 = (longlong)plVar7;
    FUN_141602ee0(plVar7,uStack_a8,uStack_a4,plStack_b0);
    (**(code **)(*(longlong *)*plVar10 + 0x108))((longlong *)*plVar10,0);
    puStack_e8 = (undefined *)((ulonglong)puStack_e8 & 0xffffffff00000000);
    FUN_141d16aa0(plVar11,iVar17,*plVar10,0x14);
    plVar7 = (longlong *)FUN_141d15440(plVar11,iVar17);
    if ((((plVar7 == (longlong *)0x0) && (plVar7 = plVar13, -1 < iVar17)) &&
        (iVar17 < (int)param_1[0x2a])) && (param_1[0x30] != 0)) {
      puVar1 = *(uint **)(param_1[0x30] + 8);
      if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141601a19:
        puVar9 = (undefined8 *)0x0;
      }
      else {
        uVar14 = *puVar1;
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_141601a19;
        puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
      }
      for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
        piVar2 = (int *)*puVar9;
        if ((piVar2 != (int *)0x0) && (*piVar2 == iVar17)) {
          plVar7 = *(longlong **)(piVar2 + 2);
          break;
        }
      }
    }
    FUN_141ed4f50(param_1[0x2b],iVar17,plVar7);
    plVar10 = plVar10 + 1;
    piVar15 = piVar15 + 1;
    lVar16 = lVar16 + -1;
  } while (lVar16 != 0);
  lVar16 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar16 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    lVar16 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x7fa + lVar16) +
             lVar16;
  }
  plVar10 = plVar13;
  if (0x1c < (int)param_1[0x2a]) {
    plVar7 = param_1 + 0x2e;
    plVar6 = plVar13;
    do {
      if (*plVar7 != 0) {
        puVar1 = *(uint **)(*plVar7 + 8);
        plVar3 = plVar13;
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 != 0) && (uVar14 < _DAT_1434c8660)) {
            plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
          }
        }
        for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
          if (*(int *)*plVar3 == 0x1c) {
            plVar10 = *(longlong **)((int *)*plVar3 + 2);
            goto LAB_141601b15;
          }
        }
      }
      uVar14 = (int)plVar6 + 1;
      plVar6 = (longlong *)(ulonglong)uVar14;
      plVar7 = plVar7 + 1;
    } while ((int)uVar14 < 2);
  }
LAB_141601b15:
  uVar8 = FUN_141d0de10(plVar11,0x1c,lVar16);
  if ((0x1c < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0xe0) != 0)) {
    FUN_141d154e0(*(longlong *)(param_1[0x29] + 0xe0),uVar8);
  }
  if (plVar10 != (longlong *)0x0) {
    iVar17 = *(int *)(*plVar11 + 0xa80);
    if (iVar17 == 10) {
LAB_141601ba5:
      (**(code **)(*plVar10 + 0x298))(plVar10,uVar8);
    }
    else if (0x10 < iVar17) {
      if (iVar17 < 0x14) goto LAB_141601ba5;
      if (iVar17 == 0x15) {
        FUN_141d154e0(plVar10[0x28],uVar8);
        if (*(int *)((longlong)plVar10 + 0x14c) != 0) {
          FUN_141ec2de0(plVar10);
        }
      }
      else if (iVar17 == 0x1a) {
        FUN_1416179b0(plVar10,uVar8,0);
      }
    }
  }
  plVar10 = plVar13;
  if (0x1c < (int)param_1[0x2a]) {
    plVar7 = param_1 + 0x2e;
    plVar6 = plVar13;
    do {
      if (*plVar7 != 0) {
        puVar1 = *(uint **)(*plVar7 + 8);
        plVar3 = plVar13;
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 != 0) && (uVar14 < _DAT_1434c8660)) {
            plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
          }
        }
        for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
          if (*(int *)*plVar3 == 0x1c) {
            plVar10 = *(longlong **)((int *)*plVar3 + 2);
            goto LAB_141601c35;
          }
        }
      }
      uVar14 = (int)plVar6 + 1;
      plVar6 = (longlong *)(ulonglong)uVar14;
      plVar7 = plVar7 + 1;
    } while ((int)uVar14 < 2);
  }
LAB_141601c35:
  if ((0x1c < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0xe0) != 0)) {
    FUN_141d167b0(*(longlong *)(param_1[0x29] + 0xe0),5);
  }
  if ((plVar10 != (longlong *)0x0) && (*(int *)(*plVar11 + 0xa80) == 0x15)) {
    FUN_141d167b0(plVar10[0x28],5);
  }
  lVar16 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar16 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    lVar16 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x7fa + lVar16) +
             lVar16;
  }
  plVar10 = plVar13;
  if (0x21 < (int)param_1[0x2a]) {
    plVar7 = param_1 + 0x2e;
    plVar6 = plVar13;
    do {
      if (*plVar7 != 0) {
        puVar1 = *(uint **)(*plVar7 + 8);
        plVar3 = plVar13;
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 != 0) && (uVar14 < _DAT_1434c8660)) {
            plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
          }
        }
        for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
          if (*(int *)*plVar3 == 0x21) {
            plVar10 = *(longlong **)((int *)*plVar3 + 2);
            goto LAB_141601d45;
          }
        }
      }
      uVar14 = (int)plVar6 + 1;
      plVar6 = (longlong *)(ulonglong)uVar14;
      plVar7 = plVar7 + 1;
    } while ((int)uVar14 < 2);
  }
LAB_141601d45:
  uVar8 = FUN_141d0de10(plVar11,0x21,lVar16);
  if ((0x21 < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0x108) != 0)) {
    FUN_141d154e0(*(longlong *)(param_1[0x29] + 0x108),uVar8);
  }
  if (plVar10 != (longlong *)0x0) {
    iVar17 = *(int *)(*plVar11 + 0xc60);
    if (iVar17 == 10) {
LAB_141601dd5:
      (**(code **)(*plVar10 + 0x298))(plVar10,uVar8);
    }
    else if (0x10 < iVar17) {
      if (iVar17 < 0x14) goto LAB_141601dd5;
      if (iVar17 == 0x15) {
        FUN_141d154e0(plVar10[0x28],uVar8);
        if (*(int *)((longlong)plVar10 + 0x14c) != 0) {
          FUN_141ec2de0(plVar10);
        }
      }
      else if (iVar17 == 0x1a) {
        FUN_1416179b0(plVar10,uVar8,0);
      }
    }
  }
  plVar10 = plVar13;
  if (0x21 < (int)param_1[0x2a]) {
    plVar7 = param_1 + 0x2e;
    plVar6 = plVar13;
    do {
      if (*plVar7 != 0) {
        puVar1 = *(uint **)(*plVar7 + 8);
        plVar3 = plVar13;
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 != 0) && (uVar14 < _DAT_1434c8660)) {
            plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
          }
        }
        for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
          if (*(int *)*plVar3 == 0x21) {
            plVar10 = *(longlong **)((int *)*plVar3 + 2);
            goto LAB_141601e65;
          }
        }
      }
      uVar14 = (int)plVar6 + 1;
      plVar6 = (longlong *)(ulonglong)uVar14;
      plVar7 = plVar7 + 1;
    } while ((int)uVar14 < 2);
  }
LAB_141601e65:
  if ((0x21 < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0x108) != 0)) {
    FUN_141d167b0(*(longlong *)(param_1[0x29] + 0x108),5);
  }
  if ((plVar10 != (longlong *)0x0) && (*(int *)(*plVar11 + 0xc60) == 0x15)) {
    FUN_141d167b0(plVar10[0x28],5);
  }
  lVar16 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar16 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    lVar16 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x7f9 + lVar16) +
             lVar16;
  }
  plVar10 = plVar13;
  if (0x1a < (int)param_1[0x2a]) {
    plVar7 = param_1 + 0x2e;
    plVar6 = plVar13;
    do {
      if (*plVar7 != 0) {
        puVar1 = *(uint **)(*plVar7 + 8);
        plVar3 = plVar13;
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 != 0) && (uVar14 < _DAT_1434c8660)) {
            plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
          }
        }
        for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
          if (*(int *)*plVar3 == 0x1a) {
            plVar10 = *(longlong **)((int *)*plVar3 + 2);
            goto LAB_141601f75;
          }
        }
      }
      uVar14 = (int)plVar6 + 1;
      plVar6 = (longlong *)(ulonglong)uVar14;
      plVar7 = plVar7 + 1;
    } while ((int)uVar14 < 2);
  }
LAB_141601f75:
  uVar8 = FUN_141d0de10(plVar11,0x1a,lVar16);
  if ((0x1a < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0xd0) != 0)) {
    FUN_141d154e0(*(longlong *)(param_1[0x29] + 0xd0),uVar8);
  }
  if (plVar10 != (longlong *)0x0) {
    iVar17 = *(int *)(*plVar11 + 0x9c0);
    if (iVar17 == 10) {
LAB_141602005:
      (**(code **)(*plVar10 + 0x298))(plVar10,uVar8);
    }
    else if (0x10 < iVar17) {
      if (iVar17 < 0x14) goto LAB_141602005;
      if (iVar17 == 0x15) {
        FUN_141d154e0(plVar10[0x28],uVar8);
        if (*(int *)((longlong)plVar10 + 0x14c) != 0) {
          FUN_141ec2de0(plVar10);
        }
      }
      else if (iVar17 == 0x1a) {
        FUN_1416179b0(plVar10,uVar8,0);
      }
    }
  }
  plVar10 = plVar13;
  if (0x1a < (int)param_1[0x2a]) {
    plVar7 = param_1 + 0x2e;
    plVar6 = plVar13;
    do {
      if (*plVar7 != 0) {
        puVar1 = *(uint **)(*plVar7 + 8);
        plVar3 = plVar13;
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 != 0) && (uVar14 < _DAT_1434c8660)) {
            plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
          }
        }
        for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
          if (*(int *)*plVar3 == 0x1a) {
            plVar10 = *(longlong **)((int *)*plVar3 + 2);
            goto LAB_141602095;
          }
        }
      }
      uVar14 = (int)plVar6 + 1;
      plVar6 = (longlong *)(ulonglong)uVar14;
      plVar7 = plVar7 + 1;
    } while ((int)uVar14 < 2);
  }
LAB_141602095:
  if ((0x1a < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0xd0) != 0)) {
    FUN_141d167b0(*(longlong *)(param_1[0x29] + 0xd0),5);
  }
  if ((plVar10 != (longlong *)0x0) && (*(int *)(*plVar11 + 0x9c0) == 0x15)) {
    FUN_141d167b0(plVar10[0x28],5);
  }
  lVar16 = FUN_140014ed0();
  auStack_c0[0] = 0x35;
  uStack_b8 = 0;
  plVar7 = (longlong *)
           (**(code **)(**(longlong **)(lVar16 + 0x118) + 0x28))
                     (*(longlong **)(lVar16 + 0x118),0x2b8,auStack_c0);
  plVar10 = plVar13;
  ppuStack_c8 = (undefined **)plVar7;
  if (plVar7 != (longlong *)0x0) {
    FUN_141ede250(plVar7);
    *plVar7 = (longlong)&UNK_1425e6750;
    plVar7[0x3c] = 0;
    plVar7[0x3d] = 0;
    plVar7[0x45] = 0;
    plVar7[0x4d] = 0;
    plVar7[0x55] = 0;
    *(undefined4 *)(plVar7 + 0x56) = 4;
    plVar7[0x34] = 0;
    plVar7[0x35] = 0;
    plVar7[0x36] = 0;
    plVar7[0x37] = 0;
    plVar7[0x38] = 0;
    plVar7[0x39] = 0;
    plVar7[0x3a] = 0;
    plVar7[0x3b] = 0;
    plVar10 = plVar7;
  }
  plVar7 = plStack_b0;
  plStack_b0[0x3b] = (longlong)plVar10;
  FUN_14160a8f0(plVar10);
  (**(code **)(*(longlong *)plVar7[0x3b] + 0x108))((longlong *)plVar7[0x3b],0);
  puStack_e8 = (undefined *)CONCAT44(puStack_e8._4_4_,1);
  FUN_141d16aa0(plVar11,0x25,plVar7[0x3b]);
  if (0x26 < (int)plVar7[0x2a]) {
    plVar10 = plVar7 + 0x2e;
    plVar6 = plVar13;
    do {
      if (*plVar10 != 0) {
        puVar1 = *(uint **)(*plVar10 + 8);
        plVar3 = plVar13;
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 != 0) && (uVar14 < _DAT_1434c8660)) {
            plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
          }
        }
        for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
          if (*(int *)*plVar3 == 0x26) {
            plVar10 = *(longlong **)((int *)*plVar3 + 2);
            if (plVar10 == (longlong *)0x0) goto LAB_141602261;
            goto LAB_1416022b1;
          }
        }
      }
      uVar14 = (int)plVar6 + 1;
      plVar6 = (longlong *)(ulonglong)uVar14;
      plVar10 = plVar10 + 1;
    } while ((int)uVar14 < 2);
LAB_141602261:
    plVar10 = plVar13;
    if (plVar7[0x30] != 0) {
      puVar1 = *(uint **)(plVar7[0x30] + 8);
      if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_14160228d:
        puVar9 = (undefined8 *)0x0;
      }
      else {
        uVar14 = *puVar1;
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_14160228d;
        puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
      }
      for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
        piVar15 = (int *)*puVar9;
        if ((piVar15 != (int *)0x0) && (*piVar15 == 0x26)) {
          plVar10 = *(longlong **)(piVar15 + 2);
          break;
        }
      }
    }
LAB_1416022b1:
    plVar6 = *(longlong **)(plVar7[0x29] + 0x130);
    if ((plVar6 != (longlong *)0x0) &&
       ((puVar9 = (undefined8 *)(**(code **)(*plVar6 + 0x88))(plVar6,0,0),
        *(char *)((longlong)plVar6 + 0x112) != '\x01' ||
        (lVar16 = (**(code **)*puVar9)(puVar9), lVar16 != 0)))) {
      *(uint *)((longlong)plVar6 + 0x104) = *(uint *)((longlong)plVar6 + 0x104) | 0x40;
    }
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x108))(plVar10,0);
    }
  }
  lVar16 = FUN_140014ed0();
  auStack_c0[0] = 0x35;
  uStack_b8 = 0;
  plVar6 = (longlong *)
           (**(code **)(**(longlong **)(lVar16 + 0x118) + 0x28))
                     (*(longlong **)(lVar16 + 0x118),0x2d0,auStack_c0);
  plVar10 = plVar13;
  ppuStack_c8 = (undefined **)plVar6;
  if (plVar6 != (longlong *)0x0) {
    FUN_141ede250(plVar6);
    *plVar6 = (longlong)&UNK_1425f0140;
    FUN_141ed7040(plVar6);
    plVar6[0x14] = 0;
    plVar6[0x12] = 0;
    plVar6[0x22] = 0;
    *(undefined4 *)((longlong)plVar6 + 0x134) = 0;
    *(undefined4 *)(plVar6 + 0x34) = 0;
    plVar6[0x35] = 0;
    plVar6[0x36] = 0;
    *(undefined4 *)(plVar6 + 0x37) = 0xffffffff;
    plVar6[0x38] = 0;
    *(undefined4 *)((longlong)plVar6 + 0x1bc) = 1;
    *(undefined4 *)(plVar6 + 0x39) = 0;
    *plVar6 = (longlong)&UNK_1425e6e80;
    plVar6[0x3d] = 0;
    plVar6[0x45] = 0;
    plVar6[0x4d] = 0;
    plVar6[0x55] = 0;
    *(undefined1 *)((longlong)plVar6 + 0x2b4) = 0;
    *(undefined4 *)(plVar6 + 0x57) = 0;
    plVar6[0x3a] = 0;
    plVar6[0x3b] = 0;
    plVar6[0x3c] = 0;
    plVar10 = plVar6;
  }
  plVar7[0x3c] = (longlong)plVar10;
  FUN_141604c60(plVar10);
  puStack_a0 = &UNK_1425dcf08;
  plStack_98 = plVar7;
  ppuStack_68 = &puStack_a0;
  ppuStack_c8 = &puStack_a0;
  FUN_140010830(plVar7[0x3c] + 0x1f0,&puStack_a0);
  if (ppuStack_68 != (undefined **)0x0) {
    (**(code **)(*ppuStack_68 + 0x20))
              (ppuStack_68,CONCAT71((int7)((ulonglong)&puStack_a0 >> 8),ppuStack_68 != &puStack_a0))
    ;
  }
  puStack_a0 = &UNK_1425dce60;
  plStack_98 = plVar7;
  ppuStack_68 = &puStack_a0;
  ppuStack_c8 = &puStack_a0;
  FUN_140010830(plVar7[0x3c] + 0x230,&puStack_a0);
  if (ppuStack_68 != (undefined **)0x0) {
    (**(code **)(*ppuStack_68 + 0x20))
              (ppuStack_68,CONCAT71((int7)((ulonglong)&puStack_a0 >> 8),ppuStack_68 != &puStack_a0))
    ;
  }
  puStack_a0 = &UNK_1425dce98;
  plStack_98 = plVar7;
  ppuStack_68 = &puStack_a0;
  ppuStack_c8 = &puStack_a0;
  FUN_140010830(plVar7[0x3c] + 0x270,&puStack_a0);
  if (ppuStack_68 != (undefined **)0x0) {
    (**(code **)(*ppuStack_68 + 0x20))
              (ppuStack_68,CONCAT71((int7)((ulonglong)&puStack_a0 >> 8),ppuStack_68 != &puStack_a0))
    ;
  }
  puStack_e8 = (undefined *)CONCAT44(puStack_e8._4_4_,1);
  FUN_141d16aa0(plVar11,0x24,plVar7[0x3c]);
  iVar17 = (int)param_1[0x2a];
  if (0xe < iVar17) {
    iVar12 = 0xe;
    plVar10 = (longlong *)FUN_141d15440(plVar11);
    if (plVar10 == (longlong *)0x0) {
      plVar10 = plVar13;
      if (param_1[0x30] != 0) {
        puVar1 = *(uint **)(param_1[0x30] + 8);
        if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141602579:
          puVar9 = (undefined8 *)0x0;
        }
        else {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_141602579;
          puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
        }
        for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
          piVar15 = (int *)*puVar9;
          if ((piVar15 != (int *)0x0) && (*piVar15 == iVar12)) {
            plVar10 = *(longlong **)(piVar15 + 2);
            break;
          }
        }
      }
      iVar17 = (int)param_1[0x2a];
    }
    if (((iVar12 < iVar17) &&
        (plVar6 = *(longlong **)(param_1[0x29] + 0x70), plVar6 != (longlong *)0x0)) &&
       ((puVar9 = (undefined8 *)(**(code **)(*plVar6 + 0x88))(plVar6,0,0),
        *(char *)((longlong)plVar6 + 0x112) != '\x01' ||
        (lVar16 = (**(code **)*puVar9)(puVar9), lVar16 != 0)))) {
      *(uint *)((longlong)plVar6 + 0x104) = *(uint *)((longlong)plVar6 + 0x104) | 0x40;
    }
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x108))(plVar10,0);
    }
  }
  iVar17 = (int)param_1[0x2a];
  if (0x12 < iVar17) {
    iVar12 = 0x12;
    plVar10 = (longlong *)FUN_141d15440(plVar11);
    if (plVar10 == (longlong *)0x0) {
      plVar10 = plVar13;
      if (param_1[0x30] != 0) {
        puVar1 = *(uint **)(param_1[0x30] + 8);
        if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_14160264f:
          puVar9 = (undefined8 *)0x0;
        }
        else {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_14160264f;
          puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
        }
        for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
          piVar15 = (int *)*puVar9;
          if ((piVar15 != (int *)0x0) && (*piVar15 == iVar12)) {
            plVar10 = *(longlong **)(piVar15 + 2);
            break;
          }
        }
      }
      iVar17 = (int)param_1[0x2a];
    }
    if (((iVar12 < iVar17) &&
        (plVar6 = *(longlong **)(param_1[0x29] + 0x90), plVar6 != (longlong *)0x0)) &&
       ((puVar9 = (undefined8 *)(**(code **)(*plVar6 + 0x88))(plVar6,0,0),
        *(char *)((longlong)plVar6 + 0x112) != '\x01' ||
        (lVar16 = (**(code **)*puVar9)(puVar9), lVar16 != 0)))) {
      *(uint *)((longlong)plVar6 + 0x104) = *(uint *)((longlong)plVar6 + 0x104) | 0x40;
    }
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x108))(plVar10,0);
    }
  }
  iVar17 = (int)param_1[0x2a];
  if (0x13 < iVar17) {
    iVar12 = 0x13;
    plVar10 = (longlong *)FUN_141d15440(plVar11);
    if (plVar10 == (longlong *)0x0) {
      plVar10 = plVar13;
      if (param_1[0x30] != 0) {
        puVar1 = *(uint **)(param_1[0x30] + 8);
        if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141602728:
          puVar9 = (undefined8 *)0x0;
        }
        else {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_141602728;
          puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
        }
        for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
          piVar15 = (int *)*puVar9;
          if ((piVar15 != (int *)0x0) && (*piVar15 == iVar12)) {
            plVar10 = *(longlong **)(piVar15 + 2);
            break;
          }
        }
      }
      iVar17 = (int)param_1[0x2a];
    }
    if (((iVar12 < iVar17) &&
        (plVar6 = *(longlong **)(param_1[0x29] + 0x98), plVar6 != (longlong *)0x0)) &&
       ((puVar9 = (undefined8 *)(**(code **)(*plVar6 + 0x88))(plVar6,0,0),
        *(char *)((longlong)plVar6 + 0x112) != '\x01' ||
        (lVar16 = (**(code **)*puVar9)(puVar9), lVar16 != 0)))) {
      *(uint *)((longlong)plVar6 + 0x104) = *(uint *)((longlong)plVar6 + 0x104) | 0x40;
    }
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x108))(plVar10,0);
    }
  }
  iVar17 = (int)param_1[0x2a];
  if (0x15 < iVar17) {
    iVar12 = 0x15;
    plVar10 = (longlong *)FUN_141d15440(plVar11);
    if (plVar10 == (longlong *)0x0) {
      plVar10 = plVar13;
      if (param_1[0x30] != 0) {
        puVar1 = *(uint **)(param_1[0x30] + 8);
        if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141602801:
          puVar9 = (undefined8 *)0x0;
        }
        else {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_141602801;
          puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
        }
        for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
          piVar15 = (int *)*puVar9;
          if ((piVar15 != (int *)0x0) && (*piVar15 == iVar12)) {
            plVar10 = *(longlong **)(piVar15 + 2);
            break;
          }
        }
      }
      iVar17 = (int)param_1[0x2a];
    }
    if (((iVar12 < iVar17) &&
        (plVar6 = *(longlong **)(param_1[0x29] + 0xa8), plVar6 != (longlong *)0x0)) &&
       ((puVar9 = (undefined8 *)(**(code **)(*plVar6 + 0x88))(plVar6,0,0),
        *(char *)((longlong)plVar6 + 0x112) != '\x01' ||
        (lVar16 = (**(code **)*puVar9)(puVar9), lVar16 != 0)))) {
      *(uint *)((longlong)plVar6 + 0x104) = *(uint *)((longlong)plVar6 + 0x104) | 0x40;
    }
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x108))(plVar10,0);
    }
  }
  iVar17 = (int)param_1[0x2a];
  if (0x16 < iVar17) {
    iVar12 = 0x16;
    plVar10 = (longlong *)FUN_141d15440(plVar11);
    if (plVar10 == (longlong *)0x0) {
      plVar10 = plVar13;
      if (param_1[0x30] != 0) {
        puVar1 = *(uint **)(param_1[0x30] + 8);
        if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1416028da:
          puVar9 = (undefined8 *)0x0;
        }
        else {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_1416028da;
          puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
        }
        for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
          piVar15 = (int *)*puVar9;
          if ((piVar15 != (int *)0x0) && (*piVar15 == iVar12)) {
            plVar10 = *(longlong **)(piVar15 + 2);
            break;
          }
        }
      }
      iVar17 = (int)param_1[0x2a];
    }
    if (((iVar12 < iVar17) &&
        (plVar6 = *(longlong **)(param_1[0x29] + 0xb0), plVar6 != (longlong *)0x0)) &&
       ((puVar9 = (undefined8 *)(**(code **)(*plVar6 + 0x88))(plVar6,0,0),
        *(char *)((longlong)plVar6 + 0x112) != '\x01' ||
        (lVar16 = (**(code **)*puVar9)(puVar9), lVar16 != 0)))) {
      *(uint *)((longlong)plVar6 + 0x104) = *(uint *)((longlong)plVar6 + 0x104) | 0x40;
    }
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x108))(plVar10,0);
    }
  }
  iVar17 = (int)param_1[0x2a];
  if (0x17 < iVar17) {
    iVar12 = 0x17;
    plVar10 = (longlong *)FUN_141d15440(plVar11);
    if (plVar10 == (longlong *)0x0) {
      plVar10 = plVar13;
      if (param_1[0x30] != 0) {
        puVar1 = *(uint **)(param_1[0x30] + 8);
        if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1416029b3:
          puVar9 = (undefined8 *)0x0;
        }
        else {
          uVar14 = *puVar1;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_1416029b3;
          puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
        }
        for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
          piVar15 = (int *)*puVar9;
          if ((piVar15 != (int *)0x0) && (*piVar15 == iVar12)) {
            plVar10 = *(longlong **)(piVar15 + 2);
            break;
          }
        }
      }
      iVar17 = (int)param_1[0x2a];
    }
    if (((iVar12 < iVar17) &&
        (plVar6 = *(longlong **)(param_1[0x29] + 0xb8), plVar6 != (longlong *)0x0)) &&
       ((puVar9 = (undefined8 *)(**(code **)(*plVar6 + 0x88))(plVar6,0,0),
        *(char *)((longlong)plVar6 + 0x112) != '\x01' ||
        (lVar16 = (**(code **)*puVar9)(puVar9), lVar16 != 0)))) {
      *(uint *)((longlong)plVar6 + 0x104) = *(uint *)((longlong)plVar6 + 0x104) | 0x40;
    }
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x108))(plVar10,0);
    }
  }
  iVar17 = (int)param_1[0x2a];
  if (iVar17 < 0x15) goto LAB_141602b09;
  iVar12 = 0x14;
  plVar11 = (longlong *)FUN_141d15440(plVar11);
  if (plVar11 == (longlong *)0x0) {
    if (param_1[0x30] != 0) {
      puVar1 = *(uint **)(param_1[0x30] + 8);
      if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141602a8c:
        puVar9 = (undefined8 *)0x0;
      }
      else {
        uVar14 = *puVar1;
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar14)) goto LAB_141602a8c;
        puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar14 * 8);
      }
      for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
        piVar15 = (int *)*puVar9;
        if ((piVar15 != (int *)0x0) && (*piVar15 == iVar12)) {
          plVar13 = *(longlong **)(piVar15 + 2);
          break;
        }
      }
    }
    iVar17 = (int)param_1[0x2a];
    plVar11 = plVar13;
  }
  if (((iVar12 < iVar17) &&
      (plVar13 = *(longlong **)(param_1[0x29] + 0xa0), plVar13 != (longlong *)0x0)) &&
     ((puVar9 = (undefined8 *)(**(code **)(*plVar13 + 0x88))(plVar13,0,0),
      *(char *)((longlong)plVar13 + 0x112) != '\x01' ||
      (lVar16 = (**(code **)*puVar9)(puVar9), lVar16 != 0)))) {
    *(uint *)((longlong)plVar13 + 0x104) = *(uint *)((longlong)plVar13 + 0x104) | 0x40;
  }
  if (plVar11 != (longlong *)0x0) {
    (**(code **)(*plVar11 + 0x108))(plVar11,0);
  }
LAB_141602b09:
  *(uint *)(plVar7 + 8) = *(uint *)(plVar7 + 8) | 8;
  (**(code **)(*plVar7 + 0x80))(plVar7,3);
  *(undefined4 *)((longlong)plVar7 + 0x29c) = 0xffff0000;
  plVar7[0x54] = 0;
  *(undefined2 *)(plVar7 + 0x55) = 1;
  FUN_1412286e0(uStack_40 ^ (ulonglong)auStack_108);
  return;
}

