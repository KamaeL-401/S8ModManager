
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417d7130(longlong *param_1,undefined **param_2)

{
  uint *puVar1;
  undefined *puVar2;
  int *piVar3;
  longlong lVar4;
  undefined **ppuVar5;
  int iVar6;
  longlong lVar7;
  undefined **ppuVar8;
  undefined8 *puVar9;
  ulonglong uVar10;
  longlong *plVar11;
  undefined **ppuVar12;
  undefined **ppuVar13;
  longlong *plVar14;
  undefined8 uVar15;
  uint uVar16;
  float fVar17;
  float fVar18;
  undefined1 auStack_1e8 [32];
  longlong *plStack_1c8;
  longlong *plStack_1c0;
  undefined4 uStack_1b8;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  uint *puStack_198;
  undefined **ppuStack_190;
  undefined8 uStack_188;
  undefined **ppuStack_180;
  undefined8 uStack_178;
  undefined *puStack_170;
  longlong *plStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined **ppuStack_138;
  longlong *plStack_130;
  longlong *plStack_128;
  undefined8 uStack_120;
  undefined4 uStack_118;
  undefined4 uStack_114;
  undefined4 uStack_110;
  undefined4 uStack_10c;
  undefined4 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined4 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined4 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined4 uStack_60;
  ulonglong uStack_58;
  
  uStack_120 = 0xfffffffffffffffe;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)auStack_1e8;
  ppuStack_180 = param_2;
  plStack_128 = param_1;
  FUN_1405a14c0();
  if (*(int *)(param_2 + 1) < 1) goto LAB_1417d7bca;
  ppuVar12 = (undefined **)0x0;
  uStack_1a8 = 0;
  if (param_1[0x441] == 0) {
    if ((undefined8 *)param_1[0x442] != (undefined8 *)0x0) {
      uStack_1a8 = *(undefined8 *)param_1[0x442];
    }
  }
  else {
    lVar7 = *(longlong *)(param_1[0x441] + 0x488);
    if ((lVar7 != 0) && (lVar7 = *(longlong *)(*(longlong *)(lVar7 + 0x148) + 0x18), lVar7 != 0)) {
      FUN_141d12120(lVar7,&uStack_1a8);
      uStack_1a0 = (undefined *)CONCAT44((int)uStack_1a8._4_4_,(int)(float)uStack_1a8);
      uStack_1a8 = uStack_1a0;
    }
  }
  uStack_118 = 0;
  uStack_114 = (float)uStack_1a8;
  uStack_110 = (undefined4)((ulonglong)uStack_1a8 >> 0x20);
  uStack_10c = 0x780;
  uStack_108 = 0x438;
  uStack_100 = 0;
  uStack_f8 = 0;
  uStack_f0 = 0;
  uStack_e8 = 0;
  uStack_e0 = 0;
  uStack_d8 = 0;
  uStack_d0 = 0;
  uStack_c8 = 0;
  uStack_c0 = 0xffffffff;
  puStack_170 = (undefined *)0x0;
  plStack_168 = (longlong *)0x0;
  uStack_160 = 0;
  uStack_158 = 0;
  uStack_150 = 0;
  uStack_148 = 0;
  uStack_140 = 0;
  ppuStack_138 = (undefined **)0x0;
  uStack_b8 = _DAT_1427b72a0;
  uStack_b0 = _UNK_1427b72a8;
  uStack_a8 = 0x438;
  uStack_a0 = 0;
  uStack_98 = 0;
  uStack_90 = 0;
  uStack_88 = 0;
  uStack_80 = 0;
  uStack_7c = 0;
  uStack_78 = 0;
  uStack_74 = 0;
  uStack_70 = 0;
  uStack_68 = 0;
  uStack_60 = 0xffffffff;
  uStack_1b8 = 0;
  plStack_1c0 = (longlong *)0x0;
  plStack_1c8 = (longlong *)CONCAT44(plStack_1c8._4_4_,0x438);
  FUN_141edf550(param_1,0,0,0x780);
  plVar11 = param_1 + 0x28;
  plStack_130 = plVar11;
  if ((int)param_1[0x2a] == 0) {
    FUN_141d13e60(plVar11,&uStack_118,2,param_1);
  }
  plStack_1c8 = (longlong *)CONCAT44(plStack_1c8._4_4_,0x438);
  (**(code **)(*param_1 + 0x230))(param_1,0,0,0x780);
  (**(code **)(*param_1 + 0x1b0))(param_1);
  lVar7 = FUN_140014ed0();
  uStack_1a0 = (undefined *)CONCAT44(uStack_1a0._4_4_,0x35);
  puStack_198 = (uint *)0x0;
  ppuVar8 = (undefined **)
            (**(code **)(**(longlong **)(lVar7 + 0x118) + 0x28))
                      (*(longlong **)(lVar7 + 0x118),0x1a8,&uStack_1a0);
  ppuVar13 = ppuVar12;
  ppuStack_190 = ppuVar8;
  if (ppuVar8 != (undefined **)0x0) {
    FUN_141ede250(ppuVar8);
    *ppuVar8 = &UNK_142691df8;
    ppuVar8[0x34] = (undefined *)0x0;
    ppuVar13 = ppuVar8;
  }
  param_1[0x452] = (longlong)ppuVar13;
  plStack_1c0 = (longlong *)(longlong)(int)param_1[0x3f];
  plStack_1c8 = (longlong *)param_1[0x3e];
  FUN_1417cf9e0(ppuVar13);
  lVar7 = param_1[0x452];
  if (*(longlong *)(lVar7 + 0x1a0) != 0) {
    FUN_141d17190(*(longlong *)(lVar7 + 0x1a0) + 0x140,3,param_1 + 0x41,1);
    lVar7 = param_1[0x452];
  }
  puStack_170 = &UNK_14268e478;
  ppuStack_138 = &puStack_170;
  plStack_168 = param_1;
  FUN_1405b21d0(lVar7,&puStack_170);
  ppuVar13 = (undefined **)param_1[0x452];
  ppuStack_190 = ppuVar13;
  if (0 < (int)param_1[0x2a]) {
    plVar14 = param_1 + 0x2e;
    ppuVar8 = ppuVar12;
    do {
      if (*plVar14 != 0) {
        puVar1 = *(uint **)(*plVar14 + 8);
        ppuVar5 = ppuVar12;
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar16 = *puVar1;
          if ((_DAT_1434c8630 != 0) && (uVar16 < _DAT_1434c8660)) {
            ppuVar5 = *(undefined ***)(_DAT_1434c8630 + (ulonglong)uVar16 * 8);
          }
        }
        for (; ppuVar5 != (undefined **)0x0; ppuVar5 = (undefined **)ppuVar5[1]) {
          if (*(int *)*ppuVar5 == 0) {
            if (*(longlong *)((longlong)*ppuVar5 + 8) == 0) goto LAB_1417d74ab;
            goto LAB_1417d77c1;
          }
        }
      }
      uVar16 = (int)ppuVar8 + 1;
      ppuVar8 = (undefined **)(ulonglong)uVar16;
      plVar14 = plVar14 + 1;
    } while ((int)uVar16 < 2);
LAB_1417d74ab:
    if (0 < (int)param_1[0x2a]) {
      FUN_141d10f00(*(undefined8 *)param_1[0x29],&uStack_1a0);
      uStack_1a8 = CONCAT44((int)uStack_1a0._4_4_,(int)(float)uStack_1a0);
      (**(code **)(*ppuVar13 + 0xa0))(ppuVar13,&uStack_1a8);
      if ((0 < (int)param_1[0x2a]) && (*(longlong *)param_1[0x29] != 0)) {
        uStack_1a0 = &UNK_142702348;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_198 = (uint *)0x0;
        }
        else {
          puStack_198 = (uint *)FUN_140011170(0x1434c8668);
        }
        puVar1 = puStack_198;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        puVar9 = (undefined8 *)param_1[0x29];
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        uVar15 = *puVar9;
        if (puVar1 == (uint *)0x0) {
          uVar16 = 0x14000;
        }
        else {
          uVar16 = *puVar1;
        }
        puVar9 = (undefined8 *)FUN_140011050(0x1434c8620,uVar16,1);
        if (puVar9 != (undefined8 *)0x0) {
          *puVar9 = uVar15;
        }
        plVar11 = plStack_130;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
          plVar11 = plStack_130;
        }
        while( true ) {
          param_1 = plStack_128;
          if (puVar1 == (uint *)0x0) {
            uVar16 = 0x14000;
          }
          else {
            uVar16 = *puVar1;
          }
          if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar16 * 8) == 0) break;
          if (puVar1 == (uint *)0x0) {
            uVar10 = 0x14000;
          }
          else {
            uVar10 = (ulonglong)*puVar1;
          }
          ppuVar13 = ppuVar12;
          if ((_DAT_1434c8638 != 0) && ((uint)uVar10 < _DAT_1434c8660)) {
            ppuVar13 = *(undefined ***)(_DAT_1434c8638 + uVar10 * 8);
          }
          puVar2 = *ppuVar13;
          *(uint *)(puVar2 + 0x104) = *(uint *)(puVar2 + 0x104) | 0x40;
          iVar6 = (int)*(short *)(puVar2 + 0x10e);
          if (*(undefined **)(plVar11[1] + (longlong)*(short *)(puVar2 + 0x10e) * 8) != puVar2) {
            iVar6 = iVar6 + -1;
          }
          *(undefined8 *)(plVar11[1] + (longlong)iVar6 * 8) = 0;
          FUN_1400b4750(&uStack_1a0);
          iVar6 = (**(code **)(*(longlong *)(puVar2 + 0x18) + 0x18))(puVar2 + 0x18);
          ppuVar13 = ppuVar12;
          if (0 < iVar6) {
            do {
              uVar16 = (**(code **)(*(longlong *)(puVar2 + 0x18) + 0x18))(puVar2 + 0x18);
              ppuVar8 = ppuVar12;
              if ((uint)ppuVar13 < uVar16) {
                ppuVar8 = *(undefined ***)(*(longlong *)(puVar2 + 0x48) + (longlong)ppuVar13 * 8);
              }
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              if (puVar1 == (uint *)0x0) {
                uVar16 = 0x14000;
              }
              else {
                uVar16 = *puVar1;
              }
              puVar9 = (undefined8 *)FUN_140011050(0x1434c8620,uVar16,1);
              if (puVar9 != (undefined8 *)0x0) {
                *puVar9 = ppuVar8;
              }
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
              uVar16 = (uint)ppuVar13 + 1;
              iVar6 = (**(code **)(*(longlong *)(puVar2 + 0x18) + 0x18))(puVar2 + 0x18);
              ppuVar13 = (undefined **)(ulonglong)uVar16;
            } while ((int)uVar16 < iVar6);
          }
        }
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar1);
          FUN_140015180(0x1434c8668,puVar1);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        plVar11 = param_1 + 0x28;
        ppuVar13 = ppuStack_190;
        param_2 = ppuStack_180;
      }
      *(undefined4 *)((longlong)ppuVar13 + 0x8c) = 1;
      *(undefined4 *)(ppuVar13 + 0x11) = 0;
      lVar7 = FUN_140014ed0();
      ppuStack_180 = (undefined **)CONCAT44(ppuStack_180._4_4_,0x37);
      uStack_178 = 0;
      puVar9 = (undefined8 *)
               (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x28))
                         (*(longlong **)(lVar7 + 0x28),0x10,&ppuStack_180);
      *puVar9 = 0;
      puVar9[1] = ppuVar13;
      FUN_141d0d250(plVar11,puVar9,1);
      *(undefined4 *)*plVar11 = 0x14;
    }
  }
LAB_1417d77c1:
  lVar7 = FUN_140014ed0();
  ppuStack_190 = (undefined **)CONCAT44(ppuStack_190._4_4_,0x35);
  uStack_188 = 0;
  ppuVar8 = (undefined **)
            (**(code **)(**(longlong **)(lVar7 + 0x118) + 0x28))
                      (*(longlong **)(lVar7 + 0x118),0x1e8,&ppuStack_190);
  ppuVar13 = ppuVar12;
  ppuStack_180 = ppuVar8;
  if (ppuVar8 != (undefined **)0x0) {
    FUN_141ede250(ppuVar8);
    *ppuVar8 = &UNK_142601a40;
    ppuVar8[0x34] = (undefined *)0x0;
    ppuVar8[0x3c] = (undefined *)0x0;
    ppuVar13 = ppuVar8;
  }
  param_1[0x453] = (longlong)ppuVar13;
  plStack_1c8 = param_1;
  FUN_14165d950(ppuVar13);
  plStack_1c8 = (longlong *)CONCAT44(plStack_1c8._4_4_,1);
  FUN_141d16aa0(plVar11,1,param_1[0x453]);
  if (param_1[0x444] != param_1[0x445]) {
    FUN_14165d650(param_1[0x453]);
    ppuStack_180 = &puStack_170;
    ppuStack_138 = (undefined **)0x0;
    puVar9 = (undefined8 *)param_1[0x44e];
    if (puVar9 != (undefined8 *)0x0) {
      ppuStack_138 = (undefined **)(**(code **)*puVar9)(puVar9,&puStack_170);
    }
    FUN_14165d500(param_1[0x453],&puStack_170);
  }
  uStack_1a0 = (undefined *)_DAT_142c622f0;
  (**(code **)(*(longlong *)param_1[0x453] + 0xb0))((longlong *)param_1[0x453],_DAT_142c622f0);
  param_1[0x454] = (longlong)param_2[0x411];
  if (param_1[0x442] == 0) {
    fVar17 = (float)((0x438 - *(int *)(param_1[0x452] + 0x2c)) / 2);
    fVar18 = (float)((0x780 - *(int *)(param_1[0x452] + 0x28)) / 2);
    iVar6 = (int)param_1[0x2a];
    ppuVar13 = ppuVar12;
    if (0 < iVar6) {
      plVar11 = param_1 + 0x2e;
      do {
        if (*plVar11 != 0) {
          puVar1 = *(uint **)(*plVar11 + 8);
          ppuVar8 = ppuVar12;
          if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            uVar16 = *puVar1;
            if ((_DAT_1434c8630 != 0) && (uVar16 < _DAT_1434c8660)) {
              ppuVar8 = *(undefined ***)(_DAT_1434c8630 + (ulonglong)uVar16 * 8);
            }
          }
          for (; ppuVar8 != (undefined **)0x0; ppuVar8 = (undefined **)ppuVar8[1]) {
            if (*(int *)*ppuVar8 == 0) {
              ppuVar13 = *(undefined ***)((longlong)*ppuVar8 + 8);
              if (ppuVar13 == (undefined **)0x0) goto LAB_1417d79a9;
              goto LAB_1417d79fc;
            }
          }
        }
        uVar16 = (int)ppuVar13 + 1;
        ppuVar13 = (undefined **)(ulonglong)uVar16;
        plVar11 = plVar11 + 1;
      } while ((int)uVar16 < 2);
LAB_1417d79a9:
      ppuVar13 = ppuVar12;
      if ((0 < iVar6) && (param_1[0x30] != 0)) {
        puVar1 = *(uint **)(param_1[0x30] + 8);
        if ((puVar1 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1417d79d8:
          puVar9 = (undefined8 *)0x0;
        }
        else {
          uVar16 = *puVar1;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar16)) goto LAB_1417d79d8;
          puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar16 * 8);
        }
        for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
          piVar3 = (int *)*puVar9;
          if ((piVar3 != (int *)0x0) && (*piVar3 == 0)) {
            ppuVar13 = *(undefined ***)(piVar3 + 2);
            break;
          }
        }
      }
    }
LAB_1417d79fc:
    if ((0 < iVar6) && (*(longlong *)param_1[0x29] != 0)) {
      FUN_141d12640(*(longlong *)param_1[0x29],fVar18,fVar17);
    }
    if (ppuVar13 != (undefined **)0x0) {
      (**(code **)(*ppuVar13 + 0x88))(ppuVar13,fVar18,fVar17);
    }
  }
  if (param_1[0x441] != 0) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 8;
    lVar7 = param_1[0x441];
    if (((*(longlong *)(lVar7 + 0x488) != 0) &&
        (lVar4 = *(longlong *)(*(longlong *)(lVar7 + 0x488) + 0x1e0), lVar4 != 0)) &&
       (lVar4 = *(longlong *)(lVar4 + 0x1a8), lVar4 != 0)) {
      lVar4 = lVar4 + 0x140;
      plVar11 = (longlong *)FUN_141d15440(lVar4,4);
      if (plVar11 == (longlong *)0x0) {
        plVar11 = (longlong *)func_0x000141d15980(lVar4);
      }
      if (plVar11 != (longlong *)0x0) {
        (**(code **)(*plVar11 + 0x110))(plVar11,0);
        lVar7 = param_1[0x441];
      }
    }
    if (((*(longlong *)(lVar7 + 0x488) != 0) &&
        (lVar7 = *(longlong *)(*(longlong *)(lVar7 + 0x488) + 0x1e0), lVar7 != 0)) &&
       (lVar7 = *(longlong *)(lVar7 + 0x1a8), lVar7 != 0)) {
      uVar15 = 3;
      if (*(int *)(lVar7 + 0x1b8) == 0) {
        uVar15 = 0x7fffffff;
      }
      plVar11 = (longlong *)FUN_141d15440(lVar7 + 0x140,uVar15);
      if ((plVar11 != (longlong *)0x0) ||
         (plVar11 = (longlong *)func_0x000141d15980(lVar7 + 0x140), plVar11 != (longlong *)0x0)) {
        (**(code **)(*plVar11 + 0x110))(plVar11,0);
      }
    }
  }
  FUN_1416902b0(param_1[0x3b]);
  (**(code **)(*param_1 + 0x80))(param_1,0xb);
  if (param_1[0x450] != 0) {
    lVar7 = FUN_140014ed0();
    ppuStack_190 = (undefined **)CONCAT44(ppuStack_190._4_4_,0x35);
    uStack_188 = 0;
    ppuStack_180 = (undefined **)
                   (**(code **)(**(longlong **)(lVar7 + 0x118) + 0x28))
                             (*(longlong **)(lVar7 + 0x118),0x1c8,&ppuStack_190);
    if (ppuStack_180 != (undefined **)0x0) {
      ppuVar12 = (undefined **)FUN_1417d8df0(ppuStack_180);
    }
    param_1[0x455] = (longlong)ppuVar12;
    plStack_1c8 = (longlong *)param_1[0x453];
    plStack_1c0 = param_1;
    FUN_1417d8e40(ppuVar12,(int)*(float *)param_1[0x450],(int)((float *)param_1[0x450])[1],
                  param_1[0x441] != 0);
  }
LAB_1417d7bca:
  FUN_1412286e0(uStack_58 ^ (ulonglong)auStack_1e8);
  return;
}

