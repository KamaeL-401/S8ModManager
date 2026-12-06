
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc2e20(longlong param_1)

{
  uint uVar1;
  longlong *plVar2;
  char cVar3;
  char cVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  longlong lVar8;
  longlong *plVar9;
  int iVar10;
  undefined1 uVar11;
  short sVar12;
  longlong *plVar13;
  undefined8 uVar14;
  int iVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  
  lVar8 = _DAT_142e98bc8;
  if ((*(int *)(param_1 + 8) != 4) && (*(int *)(param_1 + 0xc) == 1)) {
    return;
  }
  uVar5 = FUN_141b45c10(*(undefined4 *)(param_1 + 4),0);
  plVar13 = (longlong *)0x0;
  plVar9 = plVar13;
  if ((ushort)(uVar5 - 1) < 0x1450) {
    plVar9 = *(longlong **)(lVar8 + 0x21bdf0 + (ulonglong)uVar5 * 8);
  }
  switch(*(undefined4 *)(param_1 + 8)) {
  case 1:
    cVar3 = '\x01';
    break;
  case 2:
    cVar3 = '\x02';
    break;
  case 4:
code_r0x000141bc2ee3:
    cVar3 = '\x04';
    break;
  case 5:
    if ((plVar9 == (longlong *)0x0) ||
       (cVar3 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar3 == '\0')) goto code_r0x000141bc2ee8;
    cVar3 = (*(ushort *)((longlong)plVar9 + 0x106) < *(ushort *)((longlong)plVar9 + 0x104)) + '\x01'
    ;
    break;
  case 6:
    if ((plVar9 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar3 != '\0')) goto code_r0x000141bc2ee3;
  case 0:
  case 3:
code_r0x000141bc2ee8:
    cVar3 = '\0';
    break;
  default:
    goto LAB_141bc325a;
  }
  iVar10 = *(int *)(param_1 + 0x10);
  if (iVar10 == 0) {
    iVar10 = 0;
  }
  else if (iVar10 == 1) {
    lVar8 = FUN_140685840();
    iVar10 = *(int *)(lVar8 + 0x2370);
  }
  else if (iVar10 == 2) {
    lVar8 = FUN_140685840();
    iVar10 = *(int *)(lVar8 + 0x2374);
  }
  else if (iVar10 == 3) {
    lVar8 = FUN_140685840();
    iVar10 = *(int *)(lVar8 + 0x2378);
  }
  else {
    if (iVar10 != 4) {
      return;
    }
    lVar8 = FUN_140685840();
    iVar10 = *(int *)(lVar8 + 0x237c);
  }
  iVar15 = -iVar10;
  if (*(int *)(param_1 + 0xc) == 0) {
    iVar15 = iVar10;
  }
  if (*(int *)(param_1 + 0x18) == 0) {
    if ((((plVar9 != (longlong *)0x0) &&
         (cVar4 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar4 != '\0')) &&
        (plVar13 = (longlong *)plVar9[2], plVar13 != (longlong *)0x0)) &&
       ((cVar4 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar4 != '\0' &&
        (2 < (byte)((char)plVar13[1] - 0xcU))))) {
      if ((*(int *)(param_1 + 0x14) == 0) &&
         ((cVar4 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar4 != '\0' &&
          (plVar9 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
        uVar11 = 1;
      }
      else {
        uVar11 = 0;
      }
      uVar5 = func_0x0001417102a0(plVar9,cVar3);
      uVar19 = 0;
      uVar18 = 0;
      uVar17 = 0;
      uVar16 = 1;
      FUN_1417b2f20();
      uVar7 = func_0x0001417102a0(plVar9,cVar3);
      if ((uint)uVar7 != (uint)uVar5) {
        cVar3 = *(char *)(param_1 + 8);
        if (cVar3 == '\x01') {
          uVar14 = 1;
        }
        else if (cVar3 == '\x02') {
          uVar14 = 2;
        }
        else {
          if (cVar3 != '\x04') {
            return;
          }
          uVar14 = 4;
        }
        FUN_141b94aa0(_DAT_142ea65b8,plVar9,uVar14,0 < (int)((uint)uVar7 - (uint)uVar5),iVar15,
                      uVar16,uVar17,uVar18,uVar19,uVar11);
      }
    }
  }
  else {
    plVar9 = plVar13;
    if (_DAT_142ea65b8 != 0) {
      plVar9 = (longlong *)(_DAT_142ea65b8 + 0x110);
    }
    plVar9 = plVar9 + 0x29b;
    lVar8 = func_0x00014001c520(plVar9);
    if (lVar8 != 0) {
      if (((uint *)plVar9[1] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar1 = *(uint *)plVar9[1];
        if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
          plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
        }
      }
      while (plVar13 != (longlong *)0x0) {
        plVar9 = (longlong *)*plVar13;
        plVar13 = (longlong *)plVar13[1];
        if (((plVar9 == (longlong *)0x0) ||
            (cVar4 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar4 == '\0')) ||
           ((plVar2 = (longlong *)plVar9[2], plVar2 != (longlong *)0x0 &&
            ((cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0' &&
             (2 < (byte)((char)plVar2[1] - 0xcU))))))) {
          if ((*(int *)(param_1 + 0x14) == 0) &&
             (((plVar9 != (longlong *)0x0 &&
               (cVar4 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar4 != '\0')) &&
              (plVar9 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
            uVar11 = 1;
          }
          else {
            uVar11 = 0;
          }
          sVar12 = 0;
          if (cVar3 == '\x01') {
            sVar6 = *(short *)((longlong)plVar9 + 0x106);
          }
          else if (cVar3 == '\x02') {
            sVar6 = *(short *)((longlong)plVar9 + 0x104);
          }
          else {
            sVar6 = sVar12;
            if (cVar3 == '\x04') {
              sVar6 = (short)plVar9[0x21];
            }
          }
          FUN_1417b2f20(plVar9,cVar3,0,0,iVar15,1,0,0,0,uVar11);
          if (cVar3 == '\x01') {
            sVar12 = *(short *)((longlong)plVar9 + 0x106);
          }
          else if (cVar3 == '\x02') {
            sVar12 = *(short *)((longlong)plVar9 + 0x104);
          }
          else if (cVar3 == '\x04') {
            sVar12 = (short)plVar9[0x21];
          }
          if ((sVar12 != sVar6) &&
             (((cVar4 = *(char *)(param_1 + 8), cVar4 == '\x01' || (cVar4 == '\x02')) ||
              (cVar4 == '\x04')))) {
            FUN_141b94aa0(_DAT_142ea65b8);
          }
        }
      }
    }
  }
LAB_141bc325a:
  return;
}

