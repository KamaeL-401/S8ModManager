
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141679860(longlong *param_1)

{
  uint uVar1;
  uint *puVar2;
  int *piVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  char cVar6;
  longlong lVar7;
  longlong *plVar8;
  int iVar9;
  longlong *plVar10;
  float fVar11;
  undefined1 auStack_a8 [32];
  float afStack_88 [2];
  undefined1 auStack_80 [8];
  undefined1 auStack_78 [8];
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined4 uStack_50;
  ulonglong uStack_48;
  
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_a8;
  if ((_DAT_142e99c98 == 0) || (cVar6 = *(char *)(_DAT_142e99c98 + 0x188), cVar6 == -1)) {
    cVar6 = FUN_1416ac280();
  }
  uVar1 = *(int *)((longlong)param_1 + 0x264) - 1;
  if (cVar6 == '\x01') {
    if (uVar1 < 8) {
      plVar8 = param_1 + 0x28;
      FUN_141d16310(plVar8,afStack_88,*(int *)((longlong)param_1 + 0x264) + 1);
      FUN_141d16310(plVar8,auStack_80,10);
      FUN_141d16310(plVar8,afStack_88,1);
      lVar7 = FUN_141d15440(plVar8,10);
      plVar10 = (longlong *)0x0;
      if (((lVar7 == 0) && (10 < (int)param_1[0x2a])) && (param_1[0x30] != 0)) {
        puVar2 = *(uint **)(param_1[0x30] + 8);
        plVar5 = plVar10;
        if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar1 = *puVar2;
          if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
            plVar5 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
          }
        }
        for (; (plVar5 != (longlong *)0x0 &&
               (((int *)*plVar5 == (int *)0x0 || (*(int *)*plVar5 != 10))));
            plVar5 = (longlong *)plVar5[1]) {
        }
      }
      FUN_141d16310(plVar8,auStack_78,10);
      iVar9 = 0xc;
      plVar8 = (longlong *)FUN_141d15440(plVar8);
      if (((plVar8 == (longlong *)0x0) && (plVar8 = plVar10, iVar9 < (int)param_1[0x2a])) &&
         (param_1[0x30] != 0)) {
        puVar2 = *(uint **)(param_1[0x30] + 8);
        if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar1 = *puVar2;
          if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
            plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
          }
        }
        for (; plVar10 != (longlong *)0x0; plVar10 = (longlong *)plVar10[1]) {
          piVar3 = (int *)*plVar10;
          if ((piVar3 != (int *)0x0) && (*piVar3 == iVar9)) {
            plVar8 = *(longlong **)(piVar3 + 2);
            break;
          }
        }
      }
      if ((iVar9 < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0x60) != 0)) {
        FUN_141d10bc0();
      }
      if (plVar8 != (longlong *)0x0) {
        (**(code **)(*plVar8 + 0x88))(plVar8);
      }
    }
    FUN_141d14b00(param_1 + 0x28,afStack_88,0xc);
    if ((float)((int)afStack_88[0] + -0x780) <= 0.0) goto LAB_141679ca3;
    fVar11 = (float)func_0x000141f37f34((float)((int)afStack_88[0] + -0x780) / _DAT_1427aad24);
  }
  else {
    uStack_50 = 9;
    uStack_70 = _DAT_142575ac0;
    uStack_68 = _UNK_142575ac8;
    uStack_60 = _DAT_1427b3850;
    uStack_58 = _UNK_1427b3858;
    if (uVar1 < 8) {
      FUN_141d16310(param_1 + 0x28,afStack_88,1);
      iVar9 = 0xc;
      plVar8 = (longlong *)FUN_141d15440(param_1 + 0x28);
      if (plVar8 == (longlong *)0x0) {
        if (iVar9 < (int)param_1[0x2a]) {
          if (param_1[0x30] == 0) goto LAB_141679c03;
          puVar2 = *(uint **)(param_1[0x30] + 8);
          if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141679be0:
            puVar4 = (undefined8 *)0x0;
          }
          else {
            uVar1 = *puVar2;
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar1)) goto LAB_141679be0;
            puVar4 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
          }
          for (; puVar4 != (undefined8 *)0x0; puVar4 = (undefined8 *)puVar4[1]) {
            piVar3 = (int *)*puVar4;
            if ((piVar3 != (int *)0x0) && (*piVar3 == iVar9)) {
              plVar8 = *(longlong **)(piVar3 + 2);
              break;
            }
          }
          goto LAB_141679c03;
        }
      }
      else {
LAB_141679c03:
        if ((iVar9 < (int)param_1[0x2a]) && (*(longlong *)(param_1[0x29] + 0x60) != 0)) {
          FUN_141d10bc0();
        }
      }
      if (plVar8 != (longlong *)0x0) {
        (**(code **)(*plVar8 + 0x88))(plVar8);
      }
    }
    FUN_141d14b00(param_1 + 0x28,afStack_88,0xc);
    if ((float)((int)afStack_88[0] + -0x780) <= 0.0) goto LAB_141679ca3;
    fVar11 = (float)func_0x000141f37f34((float)((int)afStack_88[0] + -0x780) / _DAT_1427aad24);
  }
  afStack_88[0] = (float)((int)fVar11 * -0xaa);
  afStack_88[1] = 0.0;
  (**(code **)(*param_1 + 0x1c8))(param_1,afStack_88);
LAB_141679ca3:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_a8);
  return;
}

