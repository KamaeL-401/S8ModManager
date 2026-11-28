
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141600110(longlong param_1)

{
  longlong *plVar1;
  int iVar2;
  uint *puVar3;
  int *piVar4;
  longlong *plVar5;
  char cVar6;
  undefined1 uVar7;
  uint uVar8;
  longlong *plVar9;
  undefined8 *puVar10;
  longlong lVar11;
  longlong *plVar12;
  int iVar13;
  uint uVar14;
  
  if ((*(longlong **)(param_1 + 0x280) != (longlong *)0x0) &&
     (cVar6 = (**(code **)(**(longlong **)(param_1 + 0x280) + 0x48))(), cVar6 != '\0')) {
    plVar1 = (longlong *)(param_1 + 0x140);
    plVar12 = (longlong *)0x0;
    iVar2 = *(int *)(param_1 + 0x150);
    if (0xe < iVar2) {
      iVar13 = 0xe;
      plVar9 = (longlong *)FUN_141d15440(plVar1);
      if ((plVar9 == (longlong *)0x0) && (plVar9 = plVar12, *(longlong *)(param_1 + 0x180) != 0)) {
        puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
        plVar5 = plVar12;
        if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = *puVar3;
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plVar5 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        for (; plVar5 != (longlong *)0x0; plVar5 = (longlong *)plVar5[1]) {
          piVar4 = (int *)*plVar5;
          if ((piVar4 != (int *)0x0) && (*piVar4 == iVar13)) {
            plVar9 = *(longlong **)(piVar4 + 2);
            break;
          }
        }
      }
      if (((iVar13 < iVar2) &&
          (plVar5 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0x70), plVar5 != (longlong *)0x0
          )) && ((puVar10 = (undefined8 *)(**(code **)(*plVar5 + 0x88))(plVar5,0,0),
                 *(char *)((longlong)plVar5 + 0x112) != '\x01' ||
                 (lVar11 = (**(code **)*puVar10)(puVar10), lVar11 != 0)))) {
        *(uint *)((longlong)plVar5 + 0x104) = *(uint *)((longlong)plVar5 + 0x104) | 0x40;
      }
      if (plVar9 != (longlong *)0x0) {
        (**(code **)(*plVar9 + 0x108))(plVar9,0);
      }
    }
    iVar2 = *(int *)(param_1 + 0x150);
    if (0x12 < iVar2) {
      iVar13 = 0x12;
      plVar9 = (longlong *)FUN_141d15440(plVar1);
      if ((plVar9 == (longlong *)0x0) && (plVar9 = plVar12, *(longlong *)(param_1 + 0x180) != 0)) {
        puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
        plVar5 = plVar12;
        if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = *puVar3;
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plVar5 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        for (; plVar5 != (longlong *)0x0; plVar5 = (longlong *)plVar5[1]) {
          piVar4 = (int *)*plVar5;
          if ((piVar4 != (int *)0x0) && (*piVar4 == iVar13)) {
            plVar9 = *(longlong **)(piVar4 + 2);
            break;
          }
        }
      }
      if (((iVar13 < iVar2) &&
          (plVar5 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0x90), plVar5 != (longlong *)0x0
          )) && ((puVar10 = (undefined8 *)(**(code **)(*plVar5 + 0x88))(plVar5,0,0),
                 *(char *)((longlong)plVar5 + 0x112) != '\x01' ||
                 (lVar11 = (**(code **)*puVar10)(puVar10), lVar11 != 0)))) {
        *(uint *)((longlong)plVar5 + 0x104) = *(uint *)((longlong)plVar5 + 0x104) | 0x40;
      }
      if (plVar9 != (longlong *)0x0) {
        (**(code **)(*plVar9 + 0x108))(plVar9,0);
      }
    }
    iVar2 = *(int *)(param_1 + 0x150);
    if (0x13 < iVar2) {
      iVar13 = 0x13;
      plVar9 = (longlong *)FUN_141d15440(plVar1);
      if ((plVar9 == (longlong *)0x0) && (plVar9 = plVar12, *(longlong *)(param_1 + 0x180) != 0)) {
        puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
        plVar5 = plVar12;
        if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = *puVar3;
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plVar5 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        for (; plVar5 != (longlong *)0x0; plVar5 = (longlong *)plVar5[1]) {
          piVar4 = (int *)*plVar5;
          if ((piVar4 != (int *)0x0) && (*piVar4 == iVar13)) {
            plVar9 = *(longlong **)(piVar4 + 2);
            break;
          }
        }
      }
      if (((iVar13 < iVar2) &&
          (plVar5 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0x98), plVar5 != (longlong *)0x0
          )) && ((puVar10 = (undefined8 *)(**(code **)(*plVar5 + 0x88))(plVar5,0,0),
                 *(char *)((longlong)plVar5 + 0x112) != '\x01' ||
                 (lVar11 = (**(code **)*puVar10)(puVar10), lVar11 != 0)))) {
        *(uint *)((longlong)plVar5 + 0x104) = *(uint *)((longlong)plVar5 + 0x104) | 0x40;
      }
      if (plVar9 != (longlong *)0x0) {
        (**(code **)(*plVar9 + 0x108))(plVar9,0);
      }
    }
    iVar2 = *(int *)(param_1 + 0x150);
    if (0xf < iVar2) {
      iVar13 = 0xf;
      plVar9 = (longlong *)FUN_141d15440(plVar1);
      if ((plVar9 == (longlong *)0x0) && (plVar9 = plVar12, *(longlong *)(param_1 + 0x180) != 0)) {
        puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
        plVar5 = plVar12;
        if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = *puVar3;
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plVar5 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        for (; plVar5 != (longlong *)0x0; plVar5 = (longlong *)plVar5[1]) {
          piVar4 = (int *)*plVar5;
          if ((piVar4 != (int *)0x0) && (*piVar4 == iVar13)) {
            plVar9 = *(longlong **)(piVar4 + 2);
            break;
          }
        }
      }
      if (((iVar13 < iVar2) &&
          (plVar5 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0x78), plVar5 != (longlong *)0x0
          )) && ((puVar10 = (undefined8 *)(**(code **)(*plVar5 + 0x88))(plVar5,0,0),
                 *(char *)((longlong)plVar5 + 0x112) != '\x01' ||
                 (lVar11 = (**(code **)*puVar10)(puVar10), lVar11 != 0)))) {
        *(uint *)((longlong)plVar5 + 0x104) = *(uint *)((longlong)plVar5 + 0x104) | 0x40;
      }
      if (plVar9 != (longlong *)0x0) {
        (**(code **)(*plVar9 + 0x108))(plVar9,0);
      }
    }
    lVar11 = _DAT_142e98bc8;
    if ((((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
         (cVar6 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar6 != '\0')) &&
        (plVar9 = *(longlong **)(*(longlong *)(lVar11 + 0xe0) + 0x20), plVar9 != (longlong *)0x0))
       && (cVar6 = (**(code **)(*plVar9 + 0x48))(), cVar6 != '\0')) {
      if ((*(longlong **)(lVar11 + 0xe0) != (longlong *)0x0) &&
         (cVar6 = (**(code **)(**(longlong **)(lVar11 + 0xe0) + 0x48))(), cVar6 != '\0')) {
        plVar12 = *(longlong **)(*(longlong *)(lVar11 + 0xe0) + 0x20);
      }
      if (plVar12 == *(longlong **)(param_1 + 0x280)) {
        plVar12 = *(longlong **)(lVar11 + 0xe0);
        uVar7 = func_0x000141821960(*(undefined4 *)(param_1 + 0x290));
        if (((plVar12 != (longlong *)0x0) &&
            (cVar6 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar6 != '\0')) &&
           (cVar6 = FUN_141796340(plVar12,uVar7), cVar6 != '\0')) {
          uVar8 = FUN_1417963c0(plVar12);
          FUN_141d174b0(plVar1,0xe,1);
          if (uVar8 < 200) {
            uVar14 = uVar8 % 100;
          }
          else {
            uVar14 = 100;
          }
          FUN_141ed8550(param_1,_DAT_142115ac0,uVar14);
          FUN_141d174b0(plVar1,0x12,1);
          if ((((0x12 < *(int *)(param_1 + 0x150)) &&
               (lVar11 = *(longlong *)(*(longlong *)(param_1 + 0x148) + 0x90), lVar11 != 0)) &&
              (iVar2 = *(int *)(*plVar1 + 0x6c0), 1 < iVar2)) && ((iVar2 < 5 || (iVar2 - 7U < 2))))
          {
            FUN_141d122d0(lVar11,0x668 - (uint)(uVar8 < 100),param_1,1,1,0,1);
          }
          FUN_141d174b0(plVar1,0x13,1);
          if (((0x13 < *(int *)(param_1 + 0x150)) &&
              (lVar11 = *(longlong *)(*(longlong *)(param_1 + 0x148) + 0x98), lVar11 != 0)) &&
             ((iVar2 = *(int *)(*plVar1 + 0x720), 1 < iVar2 && ((iVar2 < 5 || (iVar2 - 7U < 2))))))
          {
            FUN_141d122d0(lVar11,0x668 - (uint)(uVar8 < 200),param_1,1,1,0,1);
          }
          FUN_141d174b0(plVar1,0x15,99 < uVar8);
          FUN_141d174b0(plVar1,0xf,99 < uVar8);
        }
      }
    }
  }
  return;
}

