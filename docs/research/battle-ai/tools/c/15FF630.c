
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1415ff630(longlong *param_1,longlong *param_2,byte param_3)

{
  int *piVar1;
  undefined4 uVar2;
  char cVar3;
  byte bVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  undefined8 *puVar10;
  bool bVar11;
  longlong lVar12;
  longlong *plVar13;
  undefined1 uVar14;
  uint uVar15;
  int iVar16;
  uint *puVar17;
  uint uVar18;
  undefined *puStack_148;
  longlong *plStack_140;
  longlong *plStack_138;
  undefined *puStack_128;
  uint *puStack_120;
  undefined *puStack_118;
  undefined1 auStack_f8 [8];
  longlong *plStack_f0;
  longlong *plStack_e8;
  longlong *plStack_d0;
  undefined8 uStack_b8;
  undefined1 *puStack_b0;
  undefined1 auStack_a0 [32];
  undefined1 auStack_80 [64];
  
  uStack_b8 = 0xfffffffffffffffe;
  if (((9 < (byte)(param_3 - 1)) || (param_2 == (longlong *)0x0)) ||
     (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 == '\0')) {
LAB_1415ffe6e:
    *(undefined1 *)((longlong)param_1 + 0x294) = 0;
    *(undefined4 *)(param_1 + 0x52) = 0xffffffff;
    bVar11 = false;
    goto LAB_1415ffe83;
  }
  bVar4 = *(byte *)(param_2 + 1);
  plVar9 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  param_1[0x50] = (longlong)param_2;
  *(undefined4 *)(param_1 + 0x51) = 4;
  *(undefined4 *)((longlong)param_1 + 0x28c) = 0xffffffff;
  if ((param_3 == 2) || ((byte)(param_3 - 8) < 3)) {
    lVar12 = param_1[0x2a];
    if (1 < (int)lVar12) {
      iVar16 = 1;
      plVar9 = (longlong *)FUN_141d15440(param_1 + 0x28);
      if (plVar9 == (longlong *)0x0) {
        if (param_1[0x30] != 0) {
          puVar17 = *(uint **)(param_1[0x30] + 8);
          if ((puVar17 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1415ffd79:
            puVar10 = (undefined8 *)0x0;
          }
          else {
            uVar15 = *puVar17;
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar15)) goto LAB_1415ffd79;
            puVar10 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar15 * 8);
          }
          for (; puVar10 != (undefined8 *)0x0; puVar10 = (undefined8 *)puVar10[1]) {
            piVar1 = (int *)*puVar10;
            if ((piVar1 != (int *)0x0) && (*piVar1 == iVar16)) {
              plVar9 = *(longlong **)(piVar1 + 2);
              goto LAB_1415ffd9a;
            }
          }
        }
        plVar9 = (longlong *)0x0;
      }
LAB_1415ffd9a:
      if (((iVar16 < (int)lVar12) &&
          (plVar13 = *(longlong **)(param_1[0x29] + 8), plVar13 != (longlong *)0x0)) &&
         ((puVar10 = (undefined8 *)(**(code **)(*plVar13 + 0x88))(plVar13,0,0),
          *(char *)((longlong)plVar13 + 0x112) != '\x01' ||
          (lVar12 = (**(code **)*puVar10)(puVar10), lVar12 != 0)))) {
        *(uint *)((longlong)plVar13 + 0x104) = *(uint *)((longlong)plVar13 + 0x104) | 0x40;
      }
      if (plVar9 != (longlong *)0x0) {
        (**(code **)(*plVar9 + 0x108))(plVar9,0);
      }
    }
  }
  else {
    if (4 < (byte)(param_3 - 3)) goto LAB_1415ffe6e;
    plVar13 = param_1 + 0x28;
    FUN_141d174b0(plVar13,0x1f);
    FUN_141d174b0(plVar13,0x18);
    uVar5 = FUN_1417f4470();
    uVar5 = FUN_140014490(uVar5);
    uVar15 = bVar4 - 1;
    uVar18 = param_3 - 1;
    if (uVar15 < 0x34) {
      if (uVar18 < 0xb) {
        uVar14 = *(undefined1 *)
                  ((ulonglong)uVar18 + 0x148 + (ulonglong)uVar15 * 0xb + _DAT_142e98bc8);
      }
      else {
        uVar14 = 0;
      }
    }
    else {
      uVar14 = 0;
    }
    lVar12 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar12 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar12 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xe8 + lVar12) +
               lVar12;
    }
    uVar6 = FUN_140014c70();
    FUN_140014c50(uVar6,uVar5,0x2000,lVar12,uVar14,100);
    FUN_141d17190(plVar13,0x22,uVar5);
    iVar16 = 0x22;
    lVar12 = FUN_141d15440(plVar13);
    if ((iVar16 < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0x110) != 0)) {
      FUN_141d167b0(*(longlong *)(param_1[0x29] + 0x110),iVar16 + -0x1d);
    }
    if ((lVar12 != 0) && (*(int *)(*plVar13 + 0xcc0) == 0x15)) {
      FUN_141d167b0(*(undefined8 *)(lVar12 + 0x140),iVar16 + -0x1d);
    }
    if ((((0x23 < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0x118) != 0)) &&
        (iVar16 = *(int *)(*plVar13 + 0xd20), 1 < iVar16)) && ((iVar16 < 5 || (iVar16 - 7U < 2)))) {
      FUN_141d122d0(*(longlong *)(param_1[0x29] + 0x118),0x287,param_1,1,1,0,1);
    }
    if (((uVar15 < 0x34) && (uVar18 < 0xb)) &&
       (*(char *)((ulonglong)uVar18 + 900 + (ulonglong)uVar15 * 0xb + _DAT_142e98bc8) != '\0')) {
      uVar5 = 1;
    }
    else {
      uVar5 = 0;
    }
    FUN_141d174b0(plVar13,0x23,uVar5);
    puStack_128 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_120 = (uint *)0x0;
    }
    else {
      puStack_120 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar17 = puStack_120;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    puStack_b0 = auStack_a0;
    uVar5 = FUN_141710880(param_1[0x50],auStack_a0,0);
    uVar6 = FUN_141710900(param_1[0x50],auStack_80,0);
    func_0x0001400b0680(auStack_f8,uVar6,uVar5);
    puStack_148 = &UNK_142595610;
    puStack_118 = &UNK_142595610;
    plStack_138 = plStack_e8;
    plStack_140 = plStack_f0;
joined_r0x0001415ff9bc:
    if (plStack_140 != plStack_d0) {
      plVar13 = (longlong *)*plStack_140;
      plVar7 = (longlong *)plVar13[2];
      if ((((plVar7 != (longlong *)0x0) &&
           (cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 != '\0')) &&
          (2 < (byte)((char)plVar7[1] - 0xcU))) &&
         ((cVar3 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar3 == '\0' ||
          (plVar13 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
        cVar3 = (**(code **)(*plVar13 + 0x48))(plVar13);
        if (cVar3 == '\0') {
          plVar7 = (longlong *)0x0;
        }
        else {
          plVar7 = (longlong *)plVar13[0x65];
        }
        if ((plVar7 == (longlong *)0x0) ||
           (cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 == '\0')) {
          bVar4 = 0;
        }
        else {
          bVar4 = *(byte *)(plVar7 + 1);
        }
        if (bVar4 == param_3) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar17 == (uint *)0x0) {
            uVar15 = 0x14000;
          }
          else {
            uVar15 = *puVar17;
          }
          plVar7 = (longlong *)FUN_140011050(0x1434c8620,uVar15,1);
          if (plVar7 != (longlong *)0x0) {
            *plVar7 = (longlong)plVar13;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
      do {
        plStack_140 = (longlong *)plStack_140[1];
        if (plStack_140 == plStack_138) break;
        cVar3 = (**(code **)(puStack_148 + 8))(&puStack_148);
      } while (cVar3 == '\0');
      goto joined_r0x0001415ff9bc;
    }
    FUN_140168d10(&puStack_128,1);
    uVar2 = _DAT_142756574;
    iVar16 = 0;
    if ((puVar17 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1415ffb1f:
      plVar13 = (longlong *)0x0;
    }
    else {
      if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puVar17)) goto LAB_1415ffb1f;
      plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar17 * 8);
    }
    if (plVar13 != (longlong *)0x0) {
      lVar12 = 0;
      plVar7 = param_1 + 0x42;
      iVar16 = 0;
      do {
        puVar17 = puStack_120;
        if (4 < lVar12) break;
        plVar8 = (longlong *)*plVar13;
        FUN_141602ca0(plVar7[-5],plVar8);
        if ((((plVar9 == (longlong *)0x0) ||
             (cVar3 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar3 == '\0')) ||
            (plVar8 == (longlong *)0x0)) ||
           (((cVar3 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar3 == '\0' ||
             (plVar8 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar9,plVar8),
             plVar8 == (longlong *)0x0)) ||
            ((cVar3 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar3 == '\0' ||
             (((char)plVar8[3] != '\x02' || ((*(byte *)((longlong)plVar8 + 0x19) & 1) != 0)))))))) {
          plVar8 = (longlong *)*plVar7;
          FUN_141ede800(plVar8);
          (**(code **)(*plVar8 + 0x108))(plVar8,0);
        }
        else {
          plVar8 = (longlong *)*plVar7;
          FUN_141ede800(plVar8);
          (**(code **)(*plVar8 + 0x108))(plVar8,1);
          FUN_141ed4880(plVar8 + 0x15,_DAT_142115ac8,0,uVar2);
        }
        plVar13 = (longlong *)plVar13[1];
        iVar16 = iVar16 + 1;
        lVar12 = lVar12 + 1;
        plVar7 = plVar7 + 1;
        puVar17 = puStack_120;
      } while (plVar13 != (longlong *)0x0);
    }
    lVar12 = (longlong)iVar16;
    if (lVar12 < 5) {
      plVar9 = param_1 + lVar12 + 0x42;
      lVar12 = 5 - lVar12;
      do {
        plVar13 = (longlong *)plVar9[-5];
        plVar13[0x34] = 0;
        (**(code **)(*plVar13 + 0x108))(plVar13,0);
        plVar13 = (longlong *)*plVar9;
        FUN_141ede800(plVar13);
        (**(code **)(*plVar13 + 0x108))(plVar13);
        plVar9 = plVar9 + 1;
        lVar12 = lVar12 + -1;
      } while (lVar12 != 0);
    }
    *(undefined4 *)(param_1 + 0x51) = 2;
    *(undefined4 *)((longlong)param_1 + 0x28c) = 0x1f;
    if ((puVar17 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar17);
      FUN_140015180(0x1434c8668,puVar17);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  FUN_141600110(param_1);
  FUN_141ed8320(param_1,_DAT_142115ab8);
  uVar15 = func_0x0001418219e0(param_3);
  bVar11 = uVar15 < 10;
  if (bVar11) {
    *(byte *)((longlong)param_1 + 0x294) = param_3;
    *(uint *)(param_1 + 0x52) = uVar15;
  }
  if (param_1[0x3c] != 0) {
    FUN_141603870(param_1[0x3c],param_2,param_3);
  }
  if (param_1[0x3b] != 0) {
    FUN_141609ed0(param_1[0x3b],param_2,param_3);
    (**(code **)(*(longlong *)param_1[0x3b] + 0x108))((longlong *)param_1[0x3b],0);
  }
LAB_1415ffe83:
                    /* WARNING: Could not recover jumptable at 0x0001415ffea4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 0x108))(param_1,bVar11);
  return;
}

