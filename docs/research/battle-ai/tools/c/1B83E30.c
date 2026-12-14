
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b83e30(longlong param_1,short param_2,short param_3)

{
  int *piVar1;
  short sVar2;
  undefined8 uVar3;
  longlong lVar4;
  uint uVar5;
  char cVar6;
  longlong lVar7;
  undefined8 uVar8;
  longlong *plVar9;
  short sVar10;
  uint uVar11;
  uint uVar12;
  longlong lVar13;
  
  if ((param_2 != 0) &&
     (((_DAT_142ea65b8 == 0 || (_DAT_142ea65b8 == -0x110)) ||
      ((*(uint *)(_DAT_142ea65b8 + 300) >> 2 & 1) == 0)))) {
    if (param_2 == 8) {
      uVar3 = *(undefined8 *)(param_1 + 0x140);
      sVar10 = 0x3c;
      if (param_3 != -1) {
        sVar10 = param_3;
      }
      cVar6 = FUN_141c67f90();
      if (((cVar6 == '\0') && (cVar6 = FUN_1405b1d70(), cVar6 == '\0')) && (-1 < sVar10)) {
        uVar8 = FUN_14000f0b0();
        FUN_1405b3dd0(uVar8);
        FUN_141be4fd0(uVar3);
      }
      return;
    }
    if (param_2 == 9) {
      lVar7 = *(longlong *)(param_1 + 0x140);
      sVar10 = 0x14;
      if (param_3 != -1) {
        sVar10 = param_3;
      }
      if (-1 < sVar10) {
        uVar5 = (sVar10 * 1000) / 0x3c;
        cVar6 = FUN_1405b1d70();
        uVar11 = 0;
        uVar12 = uVar11;
        if ((cVar6 == '\0') && (uVar12 = uVar5, (int)uVar5 < 0)) {
          uVar12 = 500;
        }
        plVar9 = (longlong *)FUN_14000f740();
        FUN_141d0f360(plVar9);
        FUN_141d0f2d0(plVar9);
        piVar1 = (int *)(*plVar9 + 0x1c0);
        FUN_141629440(*plVar9,uVar12,piVar1);
        *(uint *)(plVar9 + 1) = (uint)(*piVar1 == 0);
        FUN_1417c34d0(lVar7,(int)sVar10);
        lVar4 = *(longlong *)(lVar7 + 0x488);
        do {
          lVar13 = (longlong)(int)uVar11;
          plVar9 = *(longlong **)(lVar4 + 0x2e0 + lVar13 * 8);
          if (plVar9 != (longlong *)0x0) {
            (**(code **)(*plVar9 + 0x48))();
            plVar9 = *(longlong **)(lVar4 + 0x2e0 + lVar13 * 8);
            if (plVar9 != (longlong *)0x0) {
              (**(code **)(*plVar9 + 0x48))();
            }
            plVar9 = *(longlong **)(*(longlong *)(lVar4 + 0x1a0 + lVar13 * 8) + 0x1a0);
            (**(code **)(*plVar9 + 0x108))(plVar9,0);
            *(undefined8 *)(lVar4 + 0x2e0 + lVar13 * 8) = 0;
          }
          uVar11 = uVar11 + 1;
        } while (uVar11 < 5);
        lVar7 = *(longlong *)(lVar7 + 0x488);
        (**(code **)(**(longlong **)(lVar7 + 0x1e0) + 0x108))(*(longlong **)(lVar7 + 0x1e0),0);
        plVar9 = *(longlong **)(*(longlong *)(lVar7 + 0x1e0) + 0x1a0);
        (**(code **)(*plVar9 + 0x108))(plVar9,0);
        FUN_1417c5810(lVar7);
      }
    }
    else if (param_2 == 10) {
      sVar10 = 0x14;
      if (param_3 != -1) {
        sVar10 = param_3;
      }
      sVar2 = *(short *)(param_1 + 0x150 + (longlong)*(int *)(param_1 + 0x5150) * 0x50);
      if (0 < sVar2) {
        FUN_141d11920((longlong)*(int *)(param_1 + 0x5150) * 10,(int)sVar2);
      }
      uVar3 = *(undefined8 *)(param_1 + 0x140);
      if ((-1 < sVar10) &&
         ((lVar7 = FUN_14000f740(), *(uint *)(lVar7 + 8) < 2 ||
          (lVar7 = FUN_14000f740(), *(int *)(lVar7 + 8) == 4)))) {
        FUN_1405b1d70();
        uVar8 = FUN_14000f740();
        FUN_141d16d20(uVar8);
        FUN_1417c34d0(uVar3,(int)sVar10);
      }
    }
  }
  return;
}

