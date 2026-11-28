
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419f3490(longlong param_1,longlong *param_2,longlong *param_3)

{
  uint uVar1;
  uint uVar2;
  longlong *plVar3;
  undefined4 *puVar4;
  undefined8 uVar5;
  uint *puVar6;
  int *piVar7;
  code *pcVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  undefined8 *puVar13;
  longlong lVar14;
  longlong lVar15;
  int iVar16;
  undefined8 *puVar17;
  int iVar18;
  undefined8 *puVar19;
  undefined8 *puVar20;
  ulonglong uStackX_8;
  undefined4 auStackX_10 [2];
  longlong lStackX_18;
  longlong *plStackX_20;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  int iStack_98;
  uint uStack_94;
  longlong lStack_90;
  longlong lStack_88;
  longlong lStack_80;
  longlong lStack_78;
  longlong lStack_70;
  longlong lStack_68;
  longlong lStack_60;
  longlong lStack_58;
  longlong lStack_50;
  
  lStack_78 = *param_3;
  param_1 = param_1 + 0x140;
  lVar15 = param_3[4];
  lVar12 = param_3[5];
  lStack_88 = param_3[1];
  lStack_60 = param_3[2];
  lStack_80 = lVar12;
  lStack_70 = lVar15;
  lStack_68 = param_1;
  lStack_58 = lStack_78;
  lStack_50 = lStack_88;
  lVar9 = FUN_141d15440(param_1,1);
  if (lVar9 == 0) {
    lVar9 = func_0x000141d15980(param_1);
  }
  lVar10 = FUN_141d15440(param_1,2);
  if (lVar10 == 0) {
    lVar10 = func_0x000141d15980(param_1);
  }
  lStackX_18 = lVar10;
  lVar11 = FUN_141d15440(param_1,4);
  if (lVar11 == 0) {
    lVar11 = func_0x000141d15980(lStack_68);
  }
  plStackX_20 = param_2;
  lStack_90 = lVar11;
  FUN_140618c30(&plStackX_20,lStack_78,lVar9);
  FUN_140618c30(&plStackX_20,lVar9,lVar11);
  plVar3 = (longlong *)param_2[1];
  puVar19 = (undefined8 *)0x0;
  uStackX_8 = uStackX_8 & 0xffffffffffffff00;
  auStackX_10[0] = 0;
  if ((longlong *)param_2[2] == plVar3) {
    FUN_14061b6e0(param_2,plVar3,&lStackX_18,&lStack_58,auStackX_10,&uStackX_8);
    lVar10 = lStackX_18;
  }
  else {
    plVar3[1] = lStack_78;
    *plVar3 = lVar10;
    *(undefined4 *)(plVar3 + 2) = 0;
    *(undefined1 *)((longlong)plVar3 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  plVar3 = (longlong *)param_2[1];
  uStackX_8 = uStackX_8 & 0xffffffffffffff00;
  auStackX_10[0] = 2;
  if ((longlong *)param_2[2] == plVar3) {
    FUN_14061b6e0(param_2,plVar3,&lStackX_18,&lStack_90,auStackX_10,&uStackX_8);
    lVar11 = lStack_90;
  }
  else {
    *plVar3 = lVar10;
    plVar3[1] = lVar11;
    *(undefined4 *)(plVar3 + 2) = 2;
    *(undefined1 *)((longlong)plVar3 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  FUN_140618c30(&plStackX_20,lVar11,lVar15);
  plVar3 = (longlong *)param_2[1];
  uStackX_8 = uStackX_8 & 0xffffffffffffff00;
  auStackX_10[0] = 2;
  if ((longlong *)param_2[2] == plVar3) {
    FUN_14061b6e0(param_2,plVar3,&lStack_70,&lStack_88,auStackX_10,&uStackX_8);
    lVar9 = lStack_88;
    lVar15 = lStack_70;
  }
  else {
    plVar3[1] = lStack_50;
    *plVar3 = lVar15;
    *(undefined4 *)(plVar3 + 2) = 2;
    *(undefined1 *)((longlong)plVar3 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
    lVar9 = lStack_50;
  }
  plVar3 = (longlong *)param_2[1];
  uStackX_8 = uStackX_8 & 0xffffffffffffff00;
  auStackX_10[0] = 0;
  if ((longlong *)param_2[2] == plVar3) {
    FUN_14061b6e0(param_2,plVar3,&lStack_80,&lStack_90,auStackX_10,&uStackX_8);
    lVar12 = lStack_80;
  }
  else {
    *plVar3 = lVar12;
    plVar3[1] = lVar11;
    *(undefined4 *)(plVar3 + 2) = 0;
    *(undefined1 *)((longlong)plVar3 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  plVar3 = (longlong *)param_2[1];
  uStackX_8 = uStackX_8 & 0xffffffffffffff00;
  auStackX_10[0] = 2;
  if ((longlong *)param_2[2] == plVar3) {
    FUN_14061b6e0(param_2,plVar3,&lStack_80,&lStack_88,auStackX_10,&uStackX_8);
  }
  else {
    *plVar3 = lVar12;
    plVar3[1] = lVar9;
    *(undefined4 *)(plVar3 + 2) = 2;
    *(undefined1 *)((longlong)plVar3 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  puVar13 = (undefined8 *)param_3[6];
  puVar20 = (undefined8 *)((ulonglong)(param_3[7] + (7 - (longlong)puVar13)) >> 3);
  if ((undefined8 *)param_3[7] < puVar13) {
    puVar20 = puVar19;
  }
  puVar17 = puVar19;
  if (puVar20 != (undefined8 *)0x0) {
    do {
      puVar4 = (undefined4 *)param_2[1];
      uVar5 = *puVar13;
      uStack_94 = uStack_94 & 0xffffff00;
      iStack_98 = 0;
      uStack_a8 = (undefined8 *)uVar5;
      uStack_a0 = (undefined8 *)lVar15;
      if ((undefined4 *)param_2[2] == puVar4) {
        FUN_1400347a0(param_2,puVar4,&uStack_a8);
      }
      else {
        uStack_a8._0_4_ = (undefined4)uVar5;
        uStack_a8._4_4_ = (undefined4)((ulonglong)uVar5 >> 0x20);
        uStack_a0._0_4_ = (undefined4)lVar15;
        uStack_a0._4_4_ = (undefined4)((ulonglong)lVar15 >> 0x20);
        *puVar4 = (undefined4)uStack_a8;
        puVar4[1] = uStack_a8._4_4_;
        puVar4[2] = (undefined4)uStack_a0;
        puVar4[3] = uStack_a0._4_4_;
        *(ulonglong *)(puVar4 + 4) = (ulonglong)uStack_94 << 0x20;
        param_2[1] = param_2[1] + 0x18;
      }
      puVar13 = puVar13 + 1;
      puVar17 = (undefined8 *)((longlong)puVar17 + 1);
    } while (puVar17 != puVar20);
  }
  lVar9 = lStack_68;
  iVar18 = 1;
  uStack_a8 = (undefined8 *)FUN_141d15440(lStack_68);
  uVar2 = _DAT_1434c8660;
  lVar12 = _DAT_1434c8630;
  lVar15 = _DAT_1434c8628;
  if (((uStack_a8 == (undefined8 *)0x0) && (uStack_a8 = puVar19, iVar18 < *(int *)(lVar9 + 0x10)))
     && (*(longlong *)(lVar9 + 0x40) != 0)) {
    puVar6 = *(uint **)(*(longlong *)(lVar9 + 0x40) + 8);
    puVar13 = puVar19;
    if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar1 = *puVar6;
      if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
        puVar13 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      }
    }
    for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
      piVar7 = (int *)*puVar13;
      if ((piVar7 != (int *)0x0) && (*piVar7 == iVar18)) {
        uStack_a8 = *(undefined8 **)(piVar7 + 2);
        break;
      }
    }
  }
  iVar18 = 2;
  uStack_a0 = (undefined8 *)FUN_141d15440(lVar9);
  if (((uStack_a0 == (undefined8 *)0x0) && (uStack_a0 = puVar19, iVar18 < *(int *)(lVar9 + 0x10)))
     && (*(longlong *)(lVar9 + 0x40) != 0)) {
    puVar6 = *(uint **)(*(longlong *)(lVar9 + 0x40) + 8);
    puVar13 = puVar19;
    if ((puVar6 != (uint *)0x0) && (lVar15 != 0)) {
      uVar1 = *puVar6;
      if ((lVar12 != 0) && (uVar1 < uVar2)) {
        puVar13 = *(undefined8 **)(lVar12 + (ulonglong)uVar1 * 8);
      }
    }
    for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
      piVar7 = (int *)*puVar13;
      if ((piVar7 != (int *)0x0) && (*piVar7 == iVar18)) {
        uStack_a0 = *(undefined8 **)(piVar7 + 2);
        break;
      }
    }
  }
  puVar4 = (undefined4 *)param_2[1];
  iStack_98 = 3;
  uStack_94 = CONCAT31(uStack_94._1_3_,1);
  if ((undefined4 *)param_2[2] == puVar4) {
    FUN_1400347a0(param_2,puVar4,&uStack_a8);
  }
  else {
    uStack_a0._4_4_ = (undefined4)((ulonglong)uStack_a0 >> 0x20);
    *puVar4 = (undefined4)uStack_a8;
    puVar4[1] = uStack_a8._4_4_;
    puVar4[2] = (undefined4)uStack_a0;
    puVar4[3] = uStack_a0._4_4_;
    *(ulonglong *)(puVar4 + 4) = CONCAT44(uStack_94,3);
    param_2[1] = param_2[1] + 0x18;
  }
  iVar18 = 2;
  uStack_a8 = (undefined8 *)FUN_141d15440(lVar9);
  uVar2 = _DAT_1434c8660;
  lVar12 = _DAT_1434c8630;
  lVar15 = _DAT_1434c8628;
  if (((uStack_a8 == (undefined8 *)0x0) && (uStack_a8 = puVar19, iVar18 < *(int *)(lVar9 + 0x10)))
     && (*(longlong *)(lVar9 + 0x40) != 0)) {
    puVar6 = *(uint **)(*(longlong *)(lVar9 + 0x40) + 8);
    puVar13 = puVar19;
    if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar1 = *puVar6;
      if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
        puVar13 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      }
    }
    for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
      piVar7 = (int *)*puVar13;
      if ((piVar7 != (int *)0x0) && (*piVar7 == iVar18)) {
        uStack_a8 = *(undefined8 **)(piVar7 + 2);
        break;
      }
    }
  }
  iVar18 = 1;
  uStack_a0 = (undefined8 *)FUN_141d15440(lVar9);
  iStack_98 = iVar18;
  if (((uStack_a0 == (undefined8 *)0x0) && (uStack_a0 = puVar19, iStack_98 < *(int *)(lVar9 + 0x10))
      ) && (*(longlong *)(lVar9 + 0x40) != 0)) {
    puVar6 = *(uint **)(*(longlong *)(lVar9 + 0x40) + 8);
    puVar13 = puVar19;
    if ((puVar6 != (uint *)0x0) && (lVar15 != 0)) {
      uVar1 = *puVar6;
      if ((lVar12 != 0) && (uVar1 < uVar2)) {
        puVar13 = *(undefined8 **)(lVar12 + (ulonglong)uVar1 * 8);
      }
    }
    for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
      piVar7 = (int *)*puVar13;
      if ((piVar7 != (int *)0x0) && (*piVar7 == iStack_98)) {
        uStack_a0 = *(undefined8 **)(piVar7 + 2);
        break;
      }
    }
  }
  uStack_94 = CONCAT31(uStack_94._1_3_,(char)iStack_98);
  puVar4 = (undefined4 *)param_2[1];
  if ((undefined4 *)param_2[2] == puVar4) {
    FUN_1400347a0(param_2,puVar4,&uStack_a8);
  }
  else {
    uStack_a0._4_4_ = (undefined4)((ulonglong)uStack_a0 >> 0x20);
    *puVar4 = (undefined4)uStack_a8;
    puVar4[1] = uStack_a8._4_4_;
    puVar4[2] = (undefined4)uStack_a0;
    puVar4[3] = uStack_a0._4_4_;
    *(ulonglong *)(puVar4 + 4) = CONCAT44(uStack_94,iStack_98);
    param_2[1] = param_2[1] + 0x18;
  }
  lVar12 = param_2[1];
  lVar15 = *param_2;
  lVar10 = lVar12 - lVar15 >> 0x3f;
  if ((lVar12 - lVar15) / 0x18 + lVar10 != lVar10) {
    uStackX_8 = 0;
    lVar11 = 0;
    lVar10 = _DAT_1434c8630;
    do {
      if ((ulonglong)((lVar12 - lVar15) / 0x18) <= uStackX_8) goto LAB_1419f3c41;
      iVar18 = (int)puVar19;
      if (*(longlong *)(lVar15 + lVar11) == lStack_60) {
        iVar16 = 4;
        lVar12 = FUN_141d15440(lVar9);
        if (lVar12 == 0) {
          if ((iVar16 < *(int *)(lVar9 + 0x10)) && (*(longlong *)(lVar9 + 0x40) != 0)) {
            puVar6 = *(uint **)(*(longlong *)(lVar9 + 0x40) + 8);
            if ((puVar6 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1419f3aba:
              puVar13 = (undefined8 *)0x0;
            }
            else {
              uVar2 = *puVar6;
              if ((lVar10 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_1419f3aba;
              puVar13 = *(undefined8 **)(lVar10 + (ulonglong)uVar2 * 8);
            }
            for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
              piVar7 = (int *)*puVar13;
              if ((piVar7 != (int *)0x0) && (*piVar7 == iVar16)) {
                lVar12 = *(longlong *)(piVar7 + 2);
                goto LAB_1419f3ad8;
              }
            }
          }
          lVar12 = 0;
        }
LAB_1419f3ad8:
        if (((longlong *)(lVar15 + lVar11))[1] != lVar12) goto LAB_1419f3b10;
        lVar15 = *param_2 + (longlong)iVar18 * 0x18;
        lVar10 = lVar15 + 0x18;
        lVar12 = param_2[1] - lVar10;
LAB_1419f3bc4:
        FUN_14124e060(lVar15,lVar10,lVar12);
        param_2[1] = param_2[1] + -0x18;
        lVar12 = param_2[1];
        lVar10 = _DAT_1434c8630;
      }
      else {
LAB_1419f3b10:
        lVar12 = param_2[1];
        if ((ulonglong)((lVar12 - lVar15) / 0x18) <= uStackX_8) {
LAB_1419f3c41:
          FUN_14001d5f0();
          pcVar8 = (code *)swi(3);
          (*pcVar8)();
          return;
        }
        iVar16 = 4;
        lVar14 = FUN_141d15440(lVar9);
        if (lVar14 == 0) {
          if ((iVar16 < *(int *)(lVar9 + 0x10)) && (*(longlong *)(lVar9 + 0x40) != 0)) {
            puVar6 = *(uint **)(*(longlong *)(lVar9 + 0x40) + 8);
            if ((puVar6 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1419f3b80:
              puVar13 = (undefined8 *)0x0;
            }
            else {
              uVar2 = *puVar6;
              if ((lVar10 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_1419f3b80;
              puVar13 = *(undefined8 **)(lVar10 + (ulonglong)uVar2 * 8);
            }
            for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
              piVar7 = (int *)*puVar13;
              if ((piVar7 != (int *)0x0) && (*piVar7 == iVar16)) {
                lVar14 = *(longlong *)(piVar7 + 2);
                goto LAB_1419f3b9e;
              }
            }
          }
          lVar14 = 0;
        }
LAB_1419f3b9e:
        if ((*(longlong *)(lVar15 + lVar11) == lVar14) &&
           (*(longlong *)(lVar15 + 8 + lVar11) == lStack_60)) {
          lVar15 = lVar15 + (longlong)iVar18 * 0x18;
          lVar10 = lVar15 + 0x18;
          lVar12 = lVar12 - lVar10;
          goto LAB_1419f3bc4;
        }
        puVar19 = (undefined8 *)(ulonglong)(iVar18 + 1);
        uStackX_8 = uStackX_8 + 1;
        lVar11 = lVar11 + 0x18;
      }
      lVar15 = *param_2;
    } while ((ulonglong)(longlong)(int)puVar19 < (ulonglong)((lVar12 - lVar15) / 0x18));
  }
  return;
}

