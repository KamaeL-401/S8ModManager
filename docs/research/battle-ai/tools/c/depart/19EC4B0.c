
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419ec4b0(longlong param_1)

{
  longlong *plVar1;
  uint uVar2;
  uint *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined8 uVar6;
  code *pcVar7;
  undefined8 *puVar8;
  longlong lVar9;
  undefined8 *puVar10;
  longlong lVar11;
  int iVar12;
  longlong lVar13;
  longlong lVar14;
  longlong lVar15;
  ulonglong uVar16;
  longlong lVar17;
  longlong lVar18;
  int iStackX_18;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined4 uStack_48;
  uint uStack_44;
  
  FUN_141ee2930();
  plVar1 = (longlong *)(param_1 + 0x1a8);
  lVar14 = *(longlong *)(param_1 + 0x1b0);
  uVar16 = 0;
  lVar15 = *plVar1;
  iStackX_18 = 0;
  lVar9 = lVar14 - lVar15 >> 0x3f;
  lVar17 = _DAT_1434c8628;
  lVar18 = _DAT_1434c8630;
  if ((lVar14 - lVar15) / 0x18 + lVar9 != lVar9) {
    do {
      if ((ulonglong)((lVar14 - lVar15) / 0x18) <= uVar16) goto LAB_1419ecb55;
      lVar13 = param_1 + 0x140;
      lVar14 = uVar16 * 0x18;
      iVar12 = 0x95;
      lVar9 = FUN_141d15440(lVar13);
      if (lVar9 == 0) {
        if ((iVar12 < *(int *)(param_1 + 0x150)) && (*(longlong *)(param_1 + 0x180) != 0)) {
          puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
          if ((puVar3 == (uint *)0x0) || (lVar17 == 0)) {
LAB_1419ec5ae:
            puVar10 = (undefined8 *)0x0;
          }
          else {
            uVar2 = *puVar3;
            if ((lVar18 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_1419ec5ae;
            puVar10 = *(undefined8 **)(lVar18 + (ulonglong)uVar2 * 8);
          }
          for (; puVar10 != (undefined8 *)0x0; puVar10 = (undefined8 *)puVar10[1]) {
            piVar4 = (int *)*puVar10;
            if ((piVar4 != (int *)0x0) && (*piVar4 == iVar12)) {
              lVar9 = *(longlong *)(piVar4 + 2);
              goto LAB_1419ec5d0;
            }
          }
        }
        lVar9 = 0;
      }
LAB_1419ec5d0:
      if (*(longlong *)(lVar14 + lVar15) == lVar9) {
        lVar15 = *plVar1;
        if ((ulonglong)((*(longlong *)(param_1 + 0x1b0) - lVar15) / 0x18) <= uVar16)
        goto LAB_1419ecb55;
        iVar12 = 0x77;
        lVar9 = FUN_141d15440(lVar13);
        if (lVar9 == 0) {
          if ((iVar12 < *(int *)(param_1 + 0x150)) && (*(longlong *)(param_1 + 0x180) != 0)) {
            puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
            if ((puVar3 == (uint *)0x0) || (lVar17 == 0)) {
LAB_1419ec657:
              puVar10 = (undefined8 *)0x0;
            }
            else {
              uVar2 = *puVar3;
              if ((lVar18 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_1419ec657;
              puVar10 = *(undefined8 **)(lVar18 + (ulonglong)uVar2 * 8);
            }
            for (; puVar10 != (undefined8 *)0x0; puVar10 = (undefined8 *)puVar10[1]) {
              piVar4 = (int *)*puVar10;
              if ((piVar4 != (int *)0x0) && (*piVar4 == iVar12)) {
                lVar9 = *(longlong *)(piVar4 + 2);
                goto LAB_1419ec677;
              }
            }
          }
          lVar9 = 0;
        }
LAB_1419ec677:
        if (*(longlong *)(lVar14 + lVar15 + 8) != lVar9) goto LAB_1419ec6ae;
        lVar15 = *plVar1 + (longlong)iStackX_18 * 0x18;
        lVar14 = lVar15 + 0x18;
        FUN_14124e060(lVar15,lVar14,*(longlong *)(param_1 + 0x1b0) - lVar14);
LAB_1419ec7c9:
        *(longlong *)(param_1 + 0x1b0) = *(longlong *)(param_1 + 0x1b0) + -0x18;
        lVar17 = _DAT_1434c8628;
        lVar18 = _DAT_1434c8630;
      }
      else {
LAB_1419ec6ae:
        lVar15 = *plVar1;
        if ((ulonglong)((*(longlong *)(param_1 + 0x1b0) - lVar15) / 0x18) <= uVar16)
        goto LAB_1419ecb55;
        iVar12 = 0x77;
        lVar9 = FUN_141d15440(lVar13);
        if (lVar9 == 0) {
          if ((iVar12 < *(int *)(param_1 + 0x150)) && (*(longlong *)(param_1 + 0x180) != 0)) {
            puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
            if ((puVar3 == (uint *)0x0) || (lVar17 == 0)) {
LAB_1419ec723:
              puVar10 = (undefined8 *)0x0;
            }
            else {
              uVar2 = *puVar3;
              if ((lVar18 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_1419ec723;
              puVar10 = *(undefined8 **)(lVar18 + (ulonglong)uVar2 * 8);
            }
            for (; puVar10 != (undefined8 *)0x0; puVar10 = (undefined8 *)puVar10[1]) {
              piVar4 = (int *)*puVar10;
              if ((piVar4 != (int *)0x0) && (*piVar4 == iVar12)) {
                lVar9 = *(longlong *)(piVar4 + 2);
                goto LAB_1419ec74b;
              }
            }
          }
          lVar9 = 0;
        }
LAB_1419ec74b:
        if (*(longlong *)(lVar14 + lVar15) == lVar9) {
          lVar9 = *(longlong *)(param_1 + 0x1b0);
          lVar15 = *plVar1;
          if ((ulonglong)((lVar9 - lVar15) / 0x18) <= uVar16) {
LAB_1419ecb55:
            FUN_14001d5f0();
            pcVar7 = (code *)swi(3);
            (*pcVar7)();
            return;
          }
          lVar11 = FUN_141d15440(lVar13,0x95);
          if (lVar11 == 0) {
            lVar11 = func_0x000141d15980(lVar13);
          }
          if (*(longlong *)(lVar14 + 8 + lVar15) == lVar11) {
            lVar15 = lVar15 + (longlong)iStackX_18 * 0x18;
            lVar14 = lVar15 + 0x18;
            FUN_14124e060(lVar15,lVar14,lVar9 - lVar14);
            goto LAB_1419ec7c9;
          }
        }
        iStackX_18 = iStackX_18 + 1;
        uVar16 = uVar16 + 1;
      }
      lVar14 = *(longlong *)(param_1 + 0x1b0);
      lVar15 = *plVar1;
    } while ((ulonglong)(longlong)iStackX_18 < (ulonglong)((lVar14 - lVar15) / 0x18));
  }
  puVar10 = (undefined8 *)0x0;
  lVar14 = param_1 + 0x140;
  uStack_44 = uStack_44 & 0xffffff00;
  iVar12 = 0x95;
  uStack_58 = (undefined8 *)FUN_141d15440(lVar14);
  if (((uStack_58 == (undefined8 *)0x0) && (uStack_58 = puVar10, iVar12 < *(int *)(param_1 + 0x150))
      ) && (*(longlong *)(param_1 + 0x180) != 0)) {
    puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
    puVar8 = puVar10;
    if ((puVar3 != (uint *)0x0) && (lVar17 != 0)) {
      uVar2 = *puVar3;
      if ((lVar18 != 0) && (uVar2 < _DAT_1434c8660)) {
        puVar8 = *(undefined8 **)(lVar18 + (ulonglong)uVar2 * 8);
      }
    }
    for (; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)puVar8[1]) {
      piVar4 = (int *)*puVar8;
      if ((piVar4 != (int *)0x0) && (*piVar4 == iVar12)) {
        uStack_58 = *(undefined8 **)(piVar4 + 2);
        break;
      }
    }
  }
  puVar5 = *(undefined4 **)(param_1 + 0x1b0);
  uStack_48 = 2;
  uVar6 = *(undefined8 *)(*(longlong *)(param_1 + 0x590) + 0x1e0);
  uStack_50 = (undefined8 *)uVar6;
  if (*(undefined4 **)(param_1 + 0x1b8) == puVar5) {
    FUN_1400347a0(plVar1,puVar5,&uStack_58);
  }
  else {
    uStack_58._4_4_ = (undefined4)((ulonglong)uStack_58 >> 0x20);
    uStack_50._0_4_ = (undefined4)uVar6;
    uStack_50._4_4_ = (undefined4)((ulonglong)uVar6 >> 0x20);
    *puVar5 = (undefined4)uStack_58;
    puVar5[1] = uStack_58._4_4_;
    puVar5[2] = (undefined4)uStack_50;
    puVar5[3] = uStack_50._4_4_;
    *(ulonglong *)(puVar5 + 4) = CONCAT44(uStack_44,2);
    *(longlong *)(param_1 + 0x1b0) = *(longlong *)(param_1 + 0x1b0) + 0x18;
  }
  iVar12 = 0x95;
  uStack_44 = uStack_44 & 0xffffff00;
  uStack_58 = *(undefined8 **)(*(longlong *)(param_1 + 0x590) + 0x1e0);
  uStack_50 = (undefined8 *)FUN_141d15440(lVar14);
  if (((uStack_50 == (undefined8 *)0x0) && (uStack_50 = puVar10, iVar12 < *(int *)(param_1 + 0x150))
      ) && (*(longlong *)(param_1 + 0x180) != 0)) {
    puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
    puVar8 = puVar10;
    if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar2 = *puVar3;
      if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
        puVar8 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
      }
    }
    for (; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)puVar8[1]) {
      piVar4 = (int *)*puVar8;
      if ((piVar4 != (int *)0x0) && (*piVar4 == iVar12)) {
        uStack_50 = *(undefined8 **)(piVar4 + 2);
        break;
      }
    }
  }
  puVar5 = *(undefined4 **)(param_1 + 0x1b0);
  uStack_48 = 0;
  if (*(undefined4 **)(param_1 + 0x1b8) == puVar5) {
    FUN_1400347a0(plVar1,puVar5,&uStack_58);
  }
  else {
    uStack_50._4_4_ = (undefined4)((ulonglong)uStack_50 >> 0x20);
    *puVar5 = (undefined4)uStack_58;
    puVar5[1] = uStack_58._4_4_;
    puVar5[2] = (undefined4)uStack_50;
    puVar5[3] = uStack_50._4_4_;
    *(ulonglong *)(puVar5 + 4) = (ulonglong)uStack_44 << 0x20;
    *(longlong *)(param_1 + 0x1b0) = *(longlong *)(param_1 + 0x1b0) + 0x18;
  }
  iVar12 = 0x77;
  uStack_44 = uStack_44 & 0xffffff00;
  uStack_58 = (undefined8 *)FUN_141d15440(lVar14);
  if (((uStack_58 == (undefined8 *)0x0) && (uStack_58 = puVar10, iVar12 < *(int *)(param_1 + 0x150))
      ) && (*(longlong *)(param_1 + 0x180) != 0)) {
    puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
    puVar8 = puVar10;
    if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar2 = *puVar3;
      if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
        puVar8 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
      }
    }
    for (; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)puVar8[1]) {
      piVar4 = (int *)*puVar8;
      if ((piVar4 != (int *)0x0) && (*piVar4 == iVar12)) {
        uStack_58 = *(undefined8 **)(piVar4 + 2);
        break;
      }
    }
  }
  puVar5 = *(undefined4 **)(param_1 + 0x1b0);
  uStack_48 = 0;
  uVar6 = *(undefined8 *)(*(longlong *)(param_1 + 0x590) + 0x1e0);
  uStack_50 = (undefined8 *)uVar6;
  if (*(undefined4 **)(param_1 + 0x1b8) == puVar5) {
    FUN_1400347a0(plVar1,puVar5,&uStack_58);
  }
  else {
    uStack_58._4_4_ = (undefined4)((ulonglong)uStack_58 >> 0x20);
    uStack_50._0_4_ = (undefined4)uVar6;
    uStack_50._4_4_ = (undefined4)((ulonglong)uVar6 >> 0x20);
    *puVar5 = (undefined4)uStack_58;
    puVar5[1] = uStack_58._4_4_;
    puVar5[2] = (undefined4)uStack_50;
    puVar5[3] = uStack_50._4_4_;
    *(ulonglong *)(puVar5 + 4) = (ulonglong)uStack_44 << 0x20;
    *(longlong *)(param_1 + 0x1b0) = *(longlong *)(param_1 + 0x1b0) + 0x18;
  }
  iVar12 = 0x77;
  uStack_44 = uStack_44 & 0xffffff00;
  uStack_58 = *(undefined8 **)(*(longlong *)(param_1 + 0x590) + 0x1e0);
  uStack_50 = (undefined8 *)FUN_141d15440(lVar14);
  if (((uStack_50 == (undefined8 *)0x0) && (uStack_50 = puVar10, iVar12 < *(int *)(param_1 + 0x150))
      ) && (*(longlong *)(param_1 + 0x180) != 0)) {
    puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
    if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar2 = *puVar3;
      if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
        puVar10 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
      }
    }
    for (; puVar10 != (undefined8 *)0x0; puVar10 = (undefined8 *)puVar10[1]) {
      piVar4 = (int *)*puVar10;
      if ((piVar4 != (int *)0x0) && (*piVar4 == iVar12)) {
        uStack_50 = *(undefined8 **)(piVar4 + 2);
        break;
      }
    }
  }
  puVar10 = *(undefined8 **)(param_1 + 0x1b0);
  uStack_48 = 2;
  if (*(undefined8 **)(param_1 + 0x1b8) == puVar10) {
    FUN_1400347a0(plVar1,puVar10,&uStack_58);
  }
  else {
    *puVar10 = uStack_58;
    puVar10[1] = uStack_50;
    puVar10[2] = CONCAT44(uStack_44,2);
    *(longlong *)(param_1 + 0x1b0) = *(longlong *)(param_1 + 0x1b0) + 0x18;
  }
  return;
}

