
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419f0ea0(longlong param_1,longlong *param_2,undefined8 *param_3)

{
  uint uVar1;
  uint *puVar2;
  int *piVar3;
  code *pcVar4;
  longlong lVar5;
  longlong lVar6;
  undefined8 *puVar7;
  int iVar8;
  undefined4 *puVar9;
  longlong lVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  longlong lVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  int iVar17;
  undefined8 uVar18;
  longlong *plStackX_10;
  undefined4 auStackX_18 [2];
  undefined8 uStackX_20;
  undefined8 uStack_88;
  undefined8 uStack_80;
  longlong lStack_78;
  longlong lStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined4 uStack_58;
  uint uStack_54;
  
  uVar11 = param_3[1];
  lStack_78 = param_3[2];
  uVar18 = param_3[4];
  uVar12 = param_3[5];
  uStackX_20 = uVar11;
  uStack_88 = uVar12;
  uStack_80 = uVar18;
  lVar5 = FUN_141d15440(param_1 + 0x140,2);
  if (lVar5 == 0) {
    lVar5 = func_0x000141d15980(param_1 + 0x140);
  }
  plStackX_10 = param_2;
  lStack_70 = lVar5;
  FUN_140618c30(&plStackX_10,*param_3,lVar5);
  FUN_140618c30(&plStackX_10,lVar5,uVar18);
  puVar7 = (undefined8 *)param_2[1];
  plStackX_10 = (longlong *)((ulonglong)plStackX_10 & 0xffffffffffffff00);
  auStackX_18[0] = 2;
  if ((undefined8 *)param_2[2] == puVar7) {
    FUN_14061b6e0(param_2,puVar7,&uStack_80,&uStackX_20,auStackX_18,&plStackX_10);
    uVar11 = uStackX_20;
    uVar18 = uStack_80;
  }
  else {
    *puVar7 = uVar18;
    puVar7[1] = uVar11;
    *(undefined4 *)(puVar7 + 2) = 2;
    *(undefined1 *)((longlong)puVar7 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  puVar7 = (undefined8 *)param_2[1];
  uVar15 = 0;
  plStackX_10 = (longlong *)((ulonglong)plStackX_10 & 0xffffffffffffff00);
  auStackX_18[0] = 0;
  if ((undefined8 *)param_2[2] == puVar7) {
    FUN_14061b6e0(param_2,puVar7,&uStack_88,&lStack_70,auStackX_18,&plStackX_10);
    uVar12 = uStack_88;
  }
  else {
    *puVar7 = uVar12;
    puVar7[1] = lVar5;
    *(undefined4 *)(puVar7 + 2) = 0;
    *(undefined1 *)((longlong)puVar7 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  puVar7 = (undefined8 *)param_2[1];
  plStackX_10 = (longlong *)((ulonglong)plStackX_10 & 0xffffffffffffff00);
  auStackX_18[0] = 2;
  if ((undefined8 *)param_2[2] == puVar7) {
    FUN_14061b6e0(param_2,puVar7,&uStack_88,&uStackX_20,auStackX_18,&plStackX_10);
  }
  else {
    *puVar7 = uVar12;
    puVar7[1] = uVar11;
    *(undefined4 *)(puVar7 + 2) = 2;
    *(undefined1 *)((longlong)puVar7 + 0x14) = 0;
    param_2[1] = param_2[1] + 0x18;
  }
  puVar7 = (undefined8 *)param_3[6];
  puVar9 = (undefined4 *)param_2[1];
  uStack_58 = 0;
  uStack_54 = uStack_54 & 0xffffff00;
  uStack_68 = 0;
  uStack_60 = 0;
  uVar13 = (ulonglong)((longlong)param_3[7] + (7 - (longlong)puVar7)) >> 3;
  if ((undefined8 *)param_3[7] < puVar7) {
    uVar13 = uVar15;
  }
  uVar16 = uVar15;
  if (uVar13 != 0) {
    do {
      uStack_68 = *puVar7;
      uStack_54 = uStack_54 & 0xffffff00;
      uStack_58 = 0;
      uStack_60 = uVar18;
      if ((undefined4 *)param_2[2] == puVar9) {
        FUN_1400347a0(param_2,puVar9,&uStack_68);
      }
      else {
        uStack_68._4_4_ = (undefined4)((ulonglong)uStack_68 >> 0x20);
        uStack_60._0_4_ = (undefined4)uVar18;
        uStack_60._4_4_ = (undefined4)((ulonglong)uVar18 >> 0x20);
        *puVar9 = (undefined4)uStack_68;
        puVar9[1] = uStack_68._4_4_;
        puVar9[2] = (undefined4)uStack_60;
        puVar9[3] = uStack_60._4_4_;
        *(ulonglong *)(puVar9 + 4) = (ulonglong)uStack_54 << 0x20;
        param_2[1] = param_2[1] + 0x18;
      }
      puVar9 = (undefined4 *)param_2[1];
      puVar7 = puVar7 + 1;
      uVar16 = uVar16 + 1;
    } while (uVar16 != uVar13);
  }
  lVar5 = *param_2;
  lVar10 = (longlong)puVar9 - lVar5 >> 0x3f;
  if (((longlong)puVar9 - lVar5) / 0x18 + lVar10 != lVar10) {
    lVar14 = 0;
    lVar10 = _DAT_1434c8630;
    uVar13 = uVar15;
    do {
      if ((ulonglong)(((longlong)puVar9 - lVar5) / 0x18) <= uVar15) goto LAB_1419f1310;
      iVar17 = (int)uVar13;
      if (*(longlong *)(lVar5 + lVar14) == lStack_78) {
        iVar8 = 2;
        lVar6 = FUN_141d15440(param_1 + 0x140);
        if (lVar6 == 0) {
          if ((iVar8 < *(int *)(param_1 + 0x150)) && (*(longlong *)(param_1 + 0x180) != 0)) {
            puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
            if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1419f118b:
              puVar7 = (undefined8 *)0x0;
            }
            else {
              uVar1 = *puVar2;
              if ((lVar10 == 0) || (_DAT_1434c8660 <= uVar1)) goto LAB_1419f118b;
              puVar7 = *(undefined8 **)(lVar10 + (ulonglong)uVar1 * 8);
            }
            for (; puVar7 != (undefined8 *)0x0; puVar7 = (undefined8 *)puVar7[1]) {
              piVar3 = (int *)*puVar7;
              if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
                lVar6 = *(longlong *)(piVar3 + 2);
                goto LAB_1419f11a9;
              }
            }
          }
          lVar6 = 0;
        }
LAB_1419f11a9:
        if (((longlong *)(lVar5 + lVar14))[1] != lVar6) goto LAB_1419f11dd;
        lVar5 = *param_2 + (longlong)iVar17 * 0x18;
        lVar10 = lVar5 + 0x18;
        lVar6 = param_2[1] - lVar10;
LAB_1419f12a2:
        FUN_14124e060(lVar5,lVar10,lVar6);
        param_2[1] = param_2[1] + -0x18;
        puVar9 = (undefined4 *)param_2[1];
        lVar10 = _DAT_1434c8630;
      }
      else {
LAB_1419f11dd:
        puVar9 = (undefined4 *)param_2[1];
        if ((ulonglong)(((longlong)puVar9 - lVar5) / 0x18) <= uVar15) {
LAB_1419f1310:
          FUN_14001d5f0();
          pcVar4 = (code *)swi(3);
          (*pcVar4)();
          return;
        }
        iVar8 = 2;
        lVar6 = FUN_141d15440(param_1 + 0x140);
        if (lVar6 == 0) {
          if ((iVar8 < *(int *)(param_1 + 0x150)) && (*(longlong *)(param_1 + 0x180) != 0)) {
            puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
            if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1419f125e:
              puVar7 = (undefined8 *)0x0;
            }
            else {
              uVar1 = *puVar2;
              if ((lVar10 == 0) || (_DAT_1434c8660 <= uVar1)) goto LAB_1419f125e;
              puVar7 = *(undefined8 **)(lVar10 + (ulonglong)uVar1 * 8);
            }
            for (; puVar7 != (undefined8 *)0x0; puVar7 = (undefined8 *)puVar7[1]) {
              piVar3 = (int *)*puVar7;
              if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
                lVar6 = *(longlong *)(piVar3 + 2);
                goto LAB_1419f127c;
              }
            }
          }
          lVar6 = 0;
        }
LAB_1419f127c:
        if ((*(longlong *)(lVar5 + lVar14) == lVar6) &&
           (*(longlong *)(lVar5 + 8 + lVar14) == lStack_78)) {
          lVar5 = lVar5 + (longlong)iVar17 * 0x18;
          lVar10 = lVar5 + 0x18;
          lVar6 = (longlong)puVar9 - lVar10;
          goto LAB_1419f12a2;
        }
        uVar13 = (ulonglong)(iVar17 + 1);
        uVar15 = uVar15 + 1;
        lVar14 = lVar14 + 0x18;
      }
      lVar5 = *param_2;
    } while ((ulonglong)(longlong)(int)uVar13 < (ulonglong)(((longlong)puVar9 - lVar5) / 0x18));
  }
  return;
}

