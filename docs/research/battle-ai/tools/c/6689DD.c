
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong f_6689DD(uint *param_1,longlong param_2,longlong param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  uint *puVar3;
  char cVar4;
  int iVar5;
  longlong in_RAX;
  longlong lVar6;
  longlong *plVar7;
  longlong unaff_RBP;
  uint uVar8;
  int unaff_R12D;
  int unaff_R13D;
  int iVar9;
  longlong *unaff_R14;
  uint unaff_R15D;
  bool bVar10;
  int in_stack_00000070;
  
  lVar6 = _DAT_142e98bc8;
  iVar9 = (int)unaff_R14;
  if ((*(longlong **)(param_2 + in_RAX * 8) == unaff_R14) &&
     (*(char *)(param_3 + 600) == (char)unaff_R14)) {
    *(undefined1 *)(param_3 + 600) = 1;
    plVar7 = (longlong *)(lVar6 + 0x576c88);
    param_2 = _DAT_1434c8648;
    if (plVar7 != (longlong *)(lVar6 + 0x57a4d0)) {
      do {
        plVar1 = (longlong *)*plVar7;
        plVar7 = plVar7 + 1;
        if (((plVar1 != (longlong *)0x0) &&
            (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) &&
           ((plVar1 = (longlong *)plVar1[2], plVar1 == (longlong *)0x0 ||
            ((cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 == '\0' ||
             ((char)plVar1[1] != '\r')))))) {
          iVar5 = FUN_141b50500();
          if (unaff_R13D == 0) {
            if (iVar5 == unaff_R12D) goto LAB_140668a83;
          }
          else if (iVar5 != unaff_R12D) {
LAB_140668a83:
            FUN_14001a0c0();
          }
        }
        param_2 = _DAT_1434c8648;
      } while (plVar7 != (longlong *)(_DAT_142e98bc8 + 0x57a4d0));
    }
  }
  else {
    plVar7 = unaff_R14;
    if ((param_1 != (uint *)0x0) && (_DAT_1434c8628 != unaff_R14)) {
      if ((_DAT_1434c8630 != 0) && (*param_1 < _DAT_1434c8660)) {
        plVar7 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*param_1 * 8);
      }
    }
    do {
      do {
        plVar1 = plVar7;
        if (plVar1 == (longlong *)0x0) goto LAB_140668c0c;
        plVar2 = (longlong *)*plVar1;
        plVar7 = (longlong *)plVar1[1];
        param_2 = _DAT_1434c8648;
      } while ((plVar2 == (longlong *)0x0) ||
              (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), param_2 = _DAT_1434c8648,
              cVar4 == '\0'));
      cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2);
      uVar8 = unaff_R15D;
      if (unaff_R13D == 0) {
        iVar5 = iVar9;
        if (cVar4 != '\0') {
          iVar5 = (int)CONCAT71((int7)(((ulonglong)unaff_R14 & 0xffffffff) >> 8),
                                *(char *)((longlong)plVar2 + 0x309) !=
                                (char)((ulonglong)unaff_R14 & 0xffffffff));
        }
        if (iVar5 == unaff_R12D) goto LAB_140668b87;
        if (_DAT_142e9a6ec != iVar9) {
          EnterCriticalSection(0x142e9a720);
        }
        if (*(uint **)(unaff_RBP + 8) != (uint *)0x0) {
          uVar8 = **(uint **)(unaff_RBP + 8);
        }
LAB_140668bca:
        FUN_140010dd0(0x1434c8620,plVar1,uVar8);
        if (_DAT_142e9a6ec != iVar9) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      else {
        iVar5 = iVar9;
        if (cVar4 != '\0') {
          iVar5 = (int)CONCAT71((int7)(((ulonglong)unaff_R14 & 0xffffffff) >> 8),
                                *(char *)((longlong)plVar2 + 0x309) !=
                                (char)((ulonglong)unaff_R14 & 0xffffffff));
        }
        if (iVar5 == unaff_R12D) {
          if (_DAT_142e9a6ec != iVar9) {
            EnterCriticalSection(0x142e9a720);
          }
          if (*(uint **)(unaff_RBP + 8) != (uint *)0x0) {
            uVar8 = **(uint **)(unaff_RBP + 8);
          }
          goto LAB_140668bca;
        }
LAB_140668b87:
        plVar2 = (longlong *)plVar2[2];
        if (((plVar2 != (longlong *)0x0) &&
            (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) &&
           ((char)plVar2[1] == '\r')) {
          if (_DAT_142e9a6ec != iVar9) {
            EnterCriticalSection(0x142e9a720);
          }
          if (*(uint **)(unaff_RBP + 8) != (uint *)0x0) {
            uVar8 = **(uint **)(unaff_RBP + 8);
          }
          goto LAB_140668bca;
        }
      }
      lVar6 = func_0x00014001c520();
      param_2 = _DAT_1434c8648;
    } while (lVar6 != 0);
  }
LAB_140668c0c:
  puVar3 = *(uint **)(unaff_RBP + 8);
  if (in_stack_00000070 == iVar9) {
    if (puVar3 != (uint *)0x0) {
      unaff_R15D = *puVar3;
    }
    bVar10 = unaff_R14 < *(longlong **)(param_2 + (ulonglong)unaff_R15D * 8);
  }
  else {
    if (puVar3 != (uint *)0x0) {
      unaff_R15D = *puVar3;
    }
    bVar10 = *(longlong **)(param_2 + (ulonglong)unaff_R15D * 8) == unaff_R14;
  }
  return CONCAT71((int7)((ulonglong)unaff_R14 >> 8),bVar10) & 0xffffffff;
}

