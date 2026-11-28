
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417b6070(longlong param_1,longlong *param_2,longlong *param_3,longlong *param_4,
                  char param_5)

{
  char cVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined1 *puVar6;
  longlong *plVar7;
  longlong *plVar8;
  undefined4 uVar9;
  ulonglong uVar10;
  longlong *plVar11;
  uint uVar12;
  uint uVar13;
  undefined1 *puVar14;
  uint uVar15;
  longlong *plVar16;
  longlong *plVar17;
  uint *puVar18;
  undefined4 auStack_80 [2];
  undefined8 uStack_78;
  undefined *puStack_60;
  uint *puStack_58;
  undefined1 auStack_50 [40];
  
  plVar16 = (longlong *)0x0;
  puStack_60 = &UNK_14258bfe8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection();
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_58 = (uint *)0x0;
  }
  else {
    puStack_58 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar18 = puStack_58;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_140010a20(param_1);
  if ((puVar18 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c8628 != 0) {
      FUN_140015010(0x1434c8620,*puVar18);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  uVar12 = 0x14000;
  if ((param_2 == (longlong *)0x0) ||
     (cVar1 = (**(code **)(*param_2 + 0x48))(param_2), cVar1 == '\0')) {
    if ((param_3 == (longlong *)0x0) ||
       (cVar1 = (**(code **)(*param_3 + 0x48))(param_3), cVar1 == '\0')) {
      if ((param_4 != (longlong *)0x0) &&
         (cVar1 = (**(code **)(*param_4 + 0x48))(param_4), cVar1 != '\0')) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar18 == (uint *)0x0) {
          uVar13 = 0x14000;
        }
        else {
          uVar13 = *puVar18;
        }
        puVar4 = (undefined8 *)FUN_140011050(0x1434c8620,uVar13,1);
        if (puVar4 != (undefined8 *)0x0) {
          *puVar4 = param_4;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        plVar16 = (longlong *)FUN_1417121d0(param_4);
      }
    }
    else {
      uVar2 = FUN_14170c200(param_3,auStack_50);
      uVar3 = FUN_14170c130(param_3,auStack_80);
      FUN_1400b0b80(&puStack_60,uVar3,uVar2);
      plVar16 = (longlong *)param_3[2];
    }
  }
  else {
    uVar2 = FUN_141711050(param_2,auStack_80);
    uVar3 = FUN_1417110d0(param_2,auStack_50);
    FUN_1400b0b80(&puStack_60,uVar3,uVar2);
    plVar16 = param_2;
  }
  if (puVar18 == (uint *)0x0) {
    uVar10 = 0x14000;
  }
  else {
    uVar10 = (ulonglong)*puVar18;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar10 * 8) != 0) {
    lVar5 = FUN_140014ed0();
    auStack_80[0] = 0x37;
    plVar11 = (longlong *)0x0;
    uStack_78 = 0;
    puVar6 = (undefined1 *)
             (**(code **)(**(longlong **)(lVar5 + 0x28) + 0x28))
                       (*(longlong **)(lVar5 + 0x28),8,auStack_80);
    if (puVar6 != (undefined1 *)0x0) {
      puVar14 = puVar6;
      for (lVar5 = 8; lVar5 != 0; lVar5 = lVar5 + -1) {
        *puVar14 = 0;
        puVar14 = puVar14 + 1;
      }
      if ((puVar18 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar18 < _DAT_1434c8660)) {
          plVar11 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar18 * 8);
        }
      }
      for (; plVar11 != (longlong *)0x0; plVar11 = (longlong *)plVar11[1]) {
        uVar13 = 0;
        plVar17 = (longlong *)(*plVar11 + 0x20);
        do {
          plVar8 = (longlong *)*plVar17;
          if ((plVar8 != (longlong *)0x0) &&
             (cVar1 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar1 != '\0')) {
            uVar15 = 1 << ((byte)(*(byte *)(plVar8 + 1) - 1) & 0x1f);
            uVar10 = (ulonglong)(*(byte *)(plVar8 + 1) - 1 >> 5);
            if ((*(uint *)(puVar6 + uVar10 * 4) & uVar15) == 0) {
              *(uint *)(puVar6 + uVar10 * 4) = uVar15 | *(uint *)(puVar6 + uVar10 * 4);
              if (param_5 != '\0') {
                if (((longlong *)plVar8[0x12] == (longlong *)0x0) ||
                   (cVar1 = (**(code **)(*(longlong *)plVar8[0x12] + 0x48))(), cVar1 == '\0')) {
                  plVar7 = (longlong *)0x0;
                }
                else {
                  plVar7 = *(longlong **)(plVar8[0x12] + 0x10);
                }
                if (plVar16 == plVar7) goto LAB_1417b6417;
              }
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              if (*(undefined4 **)(param_1 + 8) == (undefined4 *)0x0) {
                uVar9 = 0x14000;
              }
              else {
                uVar9 = **(undefined4 **)(param_1 + 8);
              }
              plVar7 = (longlong *)FUN_140011050(0x1434c8620,uVar9,1);
              if (plVar7 != (longlong *)0x0) {
                *plVar7 = (longlong)plVar8;
              }
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
          }
LAB_1417b6417:
          uVar13 = uVar13 + 1;
          plVar17 = plVar17 + 1;
        } while (uVar13 < 6);
        puVar18 = puStack_58;
      }
      if ((*(longlong *)(param_1 + 8) != 0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_142e9a6ec != 0) && (EnterCriticalSection(0x142e9a720), _DAT_142e9a6ec != 0)) {
          LeaveCriticalSection(0x142e9a720);
        }
        if (*(uint **)(param_1 + 8) != (uint *)0x0) {
          uVar12 = **(uint **)(param_1 + 8);
        }
        lVar5 = (ulonglong)uVar12 * 8;
        if (*(longlong *)(lVar5 + _DAT_1434c8630) != 0) {
          plVar16 = *(longlong **)(*(longlong *)(lVar5 + _DAT_1434c8630) + 8);
          while (plVar11 = plVar16, plVar11 != (longlong *)0x0) {
            plVar17 = (longlong *)plVar11[2];
            plVar16 = (longlong *)plVar11[1];
            if (*(byte *)(*plVar11 + 8) < *(byte *)(*plVar17 + 8)) {
              plVar8 = plVar17;
              plVar7 = plVar16;
              if (plVar11 == *(longlong **)(_DAT_1434c8638 + lVar5)) {
                *(longlong **)(_DAT_1434c8638 + lVar5) = plVar17;
                plVar8 = (longlong *)plVar11[2];
                plVar7 = (longlong *)plVar11[1];
              }
              if (plVar8 != (longlong *)0x0) {
                plVar8[1] = (longlong)plVar7;
                plVar7 = (longlong *)plVar11[1];
              }
              if (plVar7 != (longlong *)0x0) {
                plVar7[2] = plVar11[2];
              }
              plVar11[1] = 0;
              plVar11[2] = 0;
              if ((longlong *)plVar17[2] != (longlong *)0x0) {
                plVar8 = (longlong *)plVar17[2];
                plVar7 = plVar17;
                do {
                  plVar17 = plVar8;
                  if (*(byte *)(*plVar17 + 8) <= *(byte *)(*plVar11 + 8)) {
                    plVar17[1] = (longlong)plVar11;
                    plVar11[2] = (longlong)plVar17;
                    plVar17 = plVar7;
                    break;
                  }
                  plVar8 = (longlong *)plVar17[2];
                  plVar7 = plVar17;
                } while ((longlong *)plVar17[2] != (longlong *)0x0);
              }
              plVar17[2] = (longlong)plVar11;
              plVar11[1] = (longlong)plVar17;
              if (plVar17 == *(longlong **)(lVar5 + _DAT_1434c8630)) {
                *(longlong **)(lVar5 + _DAT_1434c8630) = plVar11;
              }
            }
          }
        }
      }
      lVar5 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar5 + 0x28) + 0x58))(*(longlong **)(lVar5 + 0x28),puVar6);
    }
  }
  if ((puVar18 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar18);
    FUN_140015180(0x1434c8668,puVar18);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

