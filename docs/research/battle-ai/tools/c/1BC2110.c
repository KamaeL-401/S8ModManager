
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc2110(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  longlong lVar6;
  longlong *plVar7;
  int iVar8;
  uint uVar9;
  longlong *plVar10;
  undefined8 uVar11;
  bool bVar12;
  int iVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined1 uVar18;
  
  lVar6 = _DAT_142e98bc8;
  if (*(int *)(param_1 + 0xc) != 1) {
    uVar4 = FUN_141b45c10(*(undefined4 *)(param_1 + 4),0);
    plVar10 = (longlong *)0x0;
    plVar7 = plVar10;
    if ((ushort)(uVar4 - 1) < 0x1450) {
      plVar7 = *(longlong **)(lVar6 + 0x21bdf0 + (ulonglong)uVar4 * 8);
    }
    if (*(uint *)(param_1 + 8) < 7) {
      cVar2 = FUN_141bc1c00(0x144f,*(uint *)(param_1 + 8),plVar7);
      if (cVar2 == '\x01') {
        uVar4 = *(ushort *)((longlong)plVar7 + 0x106);
      }
      else if (cVar2 == '\x02') {
        uVar4 = *(ushort *)((longlong)plVar7 + 0x104);
      }
      else if (cVar2 == '\x04') {
        uVar4 = *(ushort *)(plVar7 + 0x21);
      }
      else {
        uVar4 = 0;
      }
      iVar8 = *(int *)(param_1 + 0x18);
      uVar9 = (uint)uVar4;
      if (iVar8 == 0) {
        bVar12 = (int)uVar9 < *(int *)(param_1 + 0x14);
      }
      else if (iVar8 == 1) {
        bVar12 = (int)uVar9 <= *(int *)(param_1 + 0x14);
      }
      else if (iVar8 == 2) {
        bVar12 = uVar9 == *(uint *)(param_1 + 0x14);
      }
      else if (iVar8 == 3) {
        bVar12 = *(int *)(param_1 + 0x14) <= (int)uVar9;
      }
      else {
        if (iVar8 != 4) {
          return;
        }
        bVar12 = *(int *)(param_1 + 0x14) < (int)uVar9;
      }
      if (bVar12) {
        iVar8 = *(int *)(param_1 + 0x10);
        if (iVar8 == 0) {
          iVar8 = 0;
        }
        else if (iVar8 == 1) {
          lVar6 = FUN_140685840();
          iVar8 = *(int *)(lVar6 + 0x2370);
        }
        else if (iVar8 == 2) {
          lVar6 = FUN_140685840();
          iVar8 = *(int *)(lVar6 + 0x2374);
        }
        else if (iVar8 == 3) {
          lVar6 = FUN_140685840();
          iVar8 = *(int *)(lVar6 + 0x2378);
        }
        else {
          if (iVar8 != 4) {
            return;
          }
          lVar6 = FUN_140685840();
          iVar8 = *(int *)(lVar6 + 0x237c);
        }
        iVar13 = -iVar8;
        if (*(int *)(param_1 + 0xc) == 0) {
          iVar13 = iVar8;
        }
        if (*(int *)(param_1 + 0x20) == 0) {
          if ((((plVar7 != (longlong *)0x0) &&
               (cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 != '\0')) &&
              (plVar10 = (longlong *)plVar7[2], plVar10 != (longlong *)0x0)) &&
             ((cVar3 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar3 != '\0' &&
              (2 < (byte)((char)plVar10[1] - 0xcU))))) {
            if ((*(int *)(param_1 + 0x1c) == 0) &&
               ((cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 != '\0' &&
                (plVar7 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
              uVar18 = 1;
            }
            else {
              uVar18 = 0;
            }
            uVar4 = func_0x0001417102a0(plVar7,cVar2);
            uVar17 = 0;
            uVar16 = 0;
            uVar15 = 0;
            uVar14 = 1;
            FUN_1417b2f20();
            uVar5 = func_0x0001417102a0(plVar7,cVar2);
            if ((uint)uVar5 != (uint)uVar4) {
              cVar2 = *(char *)(param_1 + 8);
              if (cVar2 == '\x01') {
                uVar11 = 1;
              }
              else if (cVar2 == '\x02') {
                uVar11 = 2;
              }
              else {
                if (cVar2 != '\x04') {
                  return;
                }
                uVar11 = 4;
              }
              FUN_141b94aa0(_DAT_142ea65b8,plVar7,uVar11,0 < (int)((uint)uVar5 - (uint)uVar4),iVar13
                            ,uVar14,uVar15,uVar16,uVar17,uVar18);
            }
          }
        }
        else {
          plVar7 = plVar10;
          if (_DAT_142ea65b8 != 0) {
            plVar7 = (longlong *)(_DAT_142ea65b8 + 0x110);
          }
          plVar7 = plVar7 + 0x29b;
          lVar6 = func_0x00014001c520(plVar7);
          if (lVar6 != 0) {
            if (((uint *)plVar7[1] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              uVar9 = *(uint *)plVar7[1];
              if ((_DAT_1434c8630 != 0) && (uVar9 < _DAT_1434c8660)) {
                plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
              }
            }
joined_r0x000141bc22e0:
            if (plVar10 != (longlong *)0x0) {
              plVar7 = (longlong *)*plVar10;
              plVar10 = (longlong *)plVar10[1];
              if ((((plVar7 != (longlong *)0x0) &&
                   (cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 != '\0')) &&
                  (plVar1 = (longlong *)plVar7[2], plVar1 != (longlong *)0x0)) &&
                 ((cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0' &&
                  (2 < (byte)((char)plVar1[1] - 0xcU))))) {
                if ((*(int *)(param_1 + 0x1c) == 0) &&
                   ((cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 != '\0' &&
                    (plVar7 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
                  uVar18 = 1;
                }
                else {
                  uVar18 = 0;
                }
                uVar4 = func_0x0001417102a0(plVar7,cVar2);
                uVar17 = 0;
                uVar16 = 0;
                uVar15 = 0;
                uVar14 = 1;
                iVar8 = iVar13;
                FUN_1417b2f20();
                uVar5 = func_0x0001417102a0(plVar7,cVar2);
                if ((uint)uVar5 != (uint)uVar4) {
                  cVar3 = *(char *)(param_1 + 8);
                  if (cVar3 == '\x01') {
                    uVar11 = 1;
                  }
                  else if (cVar3 == '\x02') {
                    uVar11 = 2;
                  }
                  else {
                    if (cVar3 != '\x04') goto joined_r0x000141bc22e0;
                    uVar11 = 4;
                  }
                  FUN_141b94aa0(_DAT_142ea65b8,plVar7,uVar11,0 < (int)((uint)uVar5 - (uint)uVar4),
                                iVar8,uVar14,uVar15,uVar16,uVar17,uVar18);
                }
              }
              goto joined_r0x000141bc22e0;
            }
          }
        }
      }
    }
  }
  return;
}

