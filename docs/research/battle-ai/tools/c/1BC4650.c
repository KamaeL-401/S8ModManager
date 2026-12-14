
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc4650(longlong param_1)

{
  int iVar1;
  uint *puVar2;
  longlong *plVar3;
  longlong lVar4;
  char cVar5;
  undefined1 uVar6;
  ushort uVar7;
  uint uVar8;
  longlong *plVar9;
  longlong *plVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  
  lVar4 = _DAT_142e98bc8;
  if (*(int *)(param_1 + 0xc) != 0) {
    uVar7 = FUN_141b45c10(*(undefined4 *)(param_1 + 4),0);
    plVar10 = (longlong *)0x0;
    plVar9 = plVar10;
    if ((ushort)(uVar7 - 1) < 0x1450) {
      plVar9 = *(longlong **)(lVar4 + 0x21bdf0 + (ulonglong)uVar7 * 8);
    }
    iVar1 = *(int *)(param_1 + 0xc);
    if (iVar1 == 1) {
      uVar11 = 3;
    }
    else if (iVar1 == 2) {
      uVar11 = 4;
    }
    else {
      if (iVar1 != 3) {
        return;
      }
      uVar11 = 5;
    }
    uVar12 = 0xffffffff;
    if (*(int *)(param_1 + 8) == 0) {
      uVar12 = 1;
    }
    if (*(int *)(param_1 + 0x14) == 0) {
      if (((((plVar9 != (longlong *)0x0) &&
            (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) &&
           (plVar10 = (longlong *)plVar9[2], plVar10 != (longlong *)0x0)) &&
          ((cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 != '\0' &&
           (2 < (byte)((char)plVar10[1] - 0xcU))))) &&
         ((cVar5 = FUN_14009f150(plVar9), cVar5 == '\0' &&
          ((cVar5 = FUN_14009f020(plVar9), cVar5 == '\0' &&
           (cVar5 = FUN_14009fd10(plVar9), cVar5 == '\0')))))) {
        FUN_141759ca0(plVar9,uVar11,0,uVar12,0,0,*(int *)(param_1 + 0x10) == 0,0);
      }
    }
    else {
      plVar9 = plVar10;
      if (_DAT_142ea65b8 != 0) {
        plVar9 = (longlong *)(_DAT_142ea65b8 + 0x110);
      }
      puVar2 = (uint *)plVar9[0x29c];
      if (puVar2 == (uint *)0x0) {
        uVar8 = 0x14000;
      }
      else {
        uVar8 = *puVar2;
      }
      if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar8 * 8) != 0) {
        if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar2 < _DAT_1434c8660)) {
            plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar2 * 8);
          }
        }
        while (plVar10 != (longlong *)0x0) {
          plVar9 = (longlong *)*plVar10;
          plVar10 = (longlong *)plVar10[1];
          if ((((plVar9 != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) &&
              (plVar3 = (longlong *)plVar9[2], plVar3 != (longlong *)0x0)) &&
             (((cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0' &&
               (2 < (byte)((char)plVar3[1] - 0xcU))) &&
              ((cVar5 = FUN_14009f150(plVar9), cVar5 == '\0' &&
               ((cVar5 = FUN_14009f020(plVar9), cVar5 == '\0' &&
                (cVar5 = FUN_14009fd10(plVar9), cVar5 == '\0')))))))) {
            if ((*(int *)(param_1 + 0x10) == 0) &&
               ((cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0' &&
                (plVar9 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
              uVar6 = 1;
            }
            else {
              uVar6 = 0;
            }
            FUN_141759ca0(plVar9,uVar11,0,uVar12,0,0,uVar6,0);
          }
        }
      }
    }
  }
  return;
}

