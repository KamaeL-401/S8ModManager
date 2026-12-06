
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc27c0(longlong param_1)

{
  uint *puVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  uint uVar8;
  longlong *plVar9;
  longlong *plVar10;
  undefined8 uVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined1 uVar18;
  
  lVar3 = _DAT_142e98bc8;
  if ((*(int *)(param_1 + 8) != 4) && (*(int *)(param_1 + 0xc) == 1)) {
    return;
  }
  uVar6 = FUN_141b45c10(*(undefined4 *)(param_1 + 4),0);
  plVar10 = (longlong *)0x0;
  plVar9 = plVar10;
  if ((ushort)(uVar6 - 1) < 0x1450) {
    plVar9 = *(longlong **)(lVar3 + 0x21bdf0 + (ulonglong)uVar6 * 8);
  }
  switch(*(undefined4 *)(param_1 + 8)) {
  case 1:
    cVar4 = '\x01';
    break;
  case 2:
    cVar4 = '\x02';
    break;
  case 4:
code_r0x000141bc2888:
    cVar4 = '\x04';
    break;
  case 5:
    if ((plVar9 == (longlong *)0x0) ||
       (cVar4 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar4 == '\0')) goto code_r0x000141bc288d;
    cVar4 = (*(ushort *)((longlong)plVar9 + 0x106) < *(ushort *)((longlong)plVar9 + 0x104)) + '\x01'
    ;
    break;
  case 6:
    if ((plVar9 != (longlong *)0x0) &&
       (cVar4 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar4 != '\0')) goto code_r0x000141bc2888;
  case 0:
  case 3:
code_r0x000141bc288d:
    cVar4 = '\0';
    break;
  default:
    goto LAB_141bc2b5b;
  }
  iVar13 = -*(int *)(param_1 + 0x10);
  if (*(int *)(param_1 + 0xc) == 0) {
    iVar13 = *(int *)(param_1 + 0x10);
  }
  if (*(int *)(param_1 + 0x18) == 0) {
    if ((((plVar9 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) &&
        (plVar10 = (longlong *)plVar9[2], plVar10 != (longlong *)0x0)) &&
       ((cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 != '\0' &&
        (2 < (byte)((char)plVar10[1] - 0xcU))))) {
      if ((*(int *)(param_1 + 0x14) == 0) &&
         ((cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0' &&
          (plVar9 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
        uVar18 = 1;
      }
      else {
        uVar18 = 0;
      }
      uVar6 = func_0x0001417102a0(plVar9,cVar4);
      uVar17 = 0;
      uVar16 = 0;
      uVar15 = 0;
      uVar14 = 1;
      FUN_1417b2f20();
      uVar7 = func_0x0001417102a0(plVar9,cVar4);
      if ((uint)uVar7 != (uint)uVar6) {
        cVar4 = *(char *)(param_1 + 8);
        if (cVar4 == '\x01') {
          uVar11 = 1;
        }
        else if (cVar4 == '\x02') {
          uVar11 = 2;
        }
        else {
          if (cVar4 != '\x04') {
            return;
          }
          uVar11 = 4;
        }
        FUN_141b94aa0(_DAT_142ea65b8,plVar9,uVar11,0 < (int)((uint)uVar7 - (uint)uVar6),iVar13,
                      uVar14,uVar15,uVar16,uVar17,uVar18);
      }
    }
  }
  else {
    plVar9 = plVar10;
    if (_DAT_142ea65b8 != 0) {
      plVar9 = (longlong *)(_DAT_142ea65b8 + 0x110);
    }
    puVar1 = (uint *)plVar9[0x29c];
    if (puVar1 == (uint *)0x0) {
      uVar8 = 0x14000;
    }
    else {
      uVar8 = *puVar1;
    }
    if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar8 * 8) != 0) {
      if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar1 < _DAT_1434c8660)) {
          plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar1 * 8);
        }
      }
joined_r0x000141bc2920:
      if (plVar10 != (longlong *)0x0) {
        plVar9 = (longlong *)*plVar10;
        plVar10 = (longlong *)plVar10[1];
        if ((((plVar9 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) &&
            (plVar2 = (longlong *)plVar9[2], plVar2 != (longlong *)0x0)) &&
           ((cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0' &&
            (2 < (byte)((char)plVar2[1] - 0xcU))))) {
          if ((*(int *)(param_1 + 0x14) == 0) &&
             ((cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0' &&
              (plVar9 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
            uVar18 = 1;
          }
          else {
            uVar18 = 0;
          }
          uVar6 = func_0x0001417102a0(plVar9,cVar4);
          uVar17 = 0;
          uVar16 = 0;
          uVar15 = 0;
          uVar14 = 1;
          iVar12 = iVar13;
          FUN_1417b2f20();
          uVar7 = func_0x0001417102a0(plVar9,cVar4);
          cVar5 = *(char *)(param_1 + 8);
          if (cVar5 == '\x01') {
            uVar11 = 1;
          }
          else if (cVar5 == '\x02') {
            uVar11 = 2;
          }
          else {
            if (cVar5 != '\x04') goto joined_r0x000141bc2920;
            uVar11 = 4;
          }
          FUN_141b94aa0(_DAT_142ea65b8,plVar9,uVar11,0 < (int)((uint)uVar7 - (uint)uVar6),iVar12,
                        uVar14,uVar15,uVar16,uVar17,uVar18);
        }
        goto joined_r0x000141bc2920;
      }
    }
  }
LAB_141bc2b5b:
  return;
}

