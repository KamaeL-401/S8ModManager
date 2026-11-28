
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd96a0(longlong param_1)

{
  uint *puVar1;
  undefined8 *puVar2;
  byte bVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  char cVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  longlong lVar10;
  longlong *plVar11;
  longlong *plVar12;
  longlong lVar13;
  longlong *plVar14;
  ulonglong uVar15;
  longlong *plVar16;
  undefined *puStack_40;
  undefined4 *puStack_38;
  undefined *puStack_30;
  undefined4 *puStack_28;
  undefined8 uStack_20;
  undefined8 in_stack_ffffffffffffffe8;
  
  puStack_40 = (undefined *)0x141bd96ae;
  lVar13 = FUN_14000f0b0();
  if ((*(longlong *)(lVar13 + 0x10) != 0) &&
     (*(longlong *)(*(longlong *)(lVar13 + 0x20) + -8 + *(longlong *)(lVar13 + 0x10) * 8) == param_1
     )) {
    uVar9 = *(int *)(param_1 + 0x478) - 1;
    if (uVar9 < 8) {
      switch(*(int *)(param_1 + 0x478)) {
      case 1:
        puStack_40 = &UNK_14258bfe8;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        plVar11 = (longlong *)0x0;
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_38 = (undefined4 *)0x0;
        }
        else {
          puStack_38 = (undefined4 *)FUN_140011170(0x1434c8668);
        }
        puVar4 = puStack_38;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        if ((puVar4 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (_DAT_1434c8628 != 0) {
            FUN_140015010(0x1434c8620,*puVar4);
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        plVar14 = plVar11;
        if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar9 = **(uint **)(_DAT_142e98bc8 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar9 < _DAT_1434c8660)) {
            plVar14 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
          }
        }
        for (; plVar14 != (longlong *)0x0; plVar14 = (longlong *)plVar14[1]) {
          plVar16 = (longlong *)*plVar14;
          if ((plVar16 != (longlong *)0x0) &&
             (cVar6 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar6 != '\0')) {
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (puVar4 == (undefined4 *)0x0) {
              uVar8 = 0x14000;
            }
            else {
              uVar8 = *puVar4;
            }
            plVar12 = (longlong *)FUN_140011050(0x1434c8620,uVar8,1);
            if (plVar12 != (longlong *)0x0) {
              *plVar12 = (longlong)plVar16;
            }
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
            plVar12 = plVar11;
            if ((byte)(*(byte *)(plVar16 + 1) - 1) < 0x33) {
              plVar12 = *(longlong **)
                         (*(longlong *)(*(longlong *)(param_1 + 0x488) + 0x1a8) + 0x2f0 +
                         (ulonglong)*(byte *)(plVar16 + 1) * 8);
            }
            *(uint *)(plVar12 + 8) = *(uint *)(plVar12 + 8) | 8;
          }
        }
        FUN_14164f990(*(undefined8 *)(*(longlong *)(param_1 + 0x488) + 0x1a8),&puStack_40);
        puStack_30 = &UNK_14258bfe8;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_28 = (undefined4 *)0x0;
        }
        else {
          puStack_28 = (undefined4 *)FUN_140011170(0x1434c8668);
        }
        puVar5 = puStack_28;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        if ((puVar5 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (_DAT_1434c8628 != 0) {
            FUN_140015010(0x1434c8620,*puVar5);
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        FUN_141692cb0(*(undefined8 *)(*(longlong *)(param_1 + 0x488) + 0x1a8),&puStack_40);
        *(undefined4 *)(param_1 + 0x478) = 2;
        if ((puVar5 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar5);
          FUN_140015180(0x1434c8668,puVar5);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        if ((puVar4 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar4);
          FUN_140015180(0x1434c8668,puVar4);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        return;
      case 2:
        puStack_40 = &UNK_141bd9709;
        cVar6 = FUN_1416482e0(*(undefined8 *)(param_1 + 0x488));
        if (cVar6 == '\0') {
          *(undefined4 *)(param_1 + 0x478) = 3;
          return;
        }
        break;
      case 3:
        plVar14 = (longlong *)0x0;
        plVar16 = (longlong *)(*(longlong *)(param_1 + 0x480) * 0x60 + _DAT_1434c8748);
        plVar11 = plVar14;
        if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar9 = **(uint **)(_DAT_142e98bc8 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar9 < _DAT_1434c8660)) {
            plVar11 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
          }
        }
        for (; plVar11 != (longlong *)0x0; plVar11 = (longlong *)plVar11[1]) {
          plVar12 = (longlong *)*plVar11;
          if (plVar12 != (longlong *)0x0) {
            puStack_40 = &UNK_141bd91a8;
            cVar6 = (**(code **)(*plVar12 + 0x48))(plVar12);
            if (cVar6 != '\0') {
              bVar3 = *(byte *)(plVar12 + 1);
              lVar13 = *(longlong *)(*(longlong *)(param_1 + 0x488) + 0x1a8);
              if (plVar12 == (longlong *)plVar16[4]) {
                if ((byte)(bVar3 - 1) < 0x33) {
                  puVar1 = (uint *)(*(longlong *)(lVar13 + 0x2f0 + (ulonglong)bVar3 * 8) + 0x40);
                  *puVar1 = *puVar1 | 0x80;
                }
                else {
                  uRam0000000000000040 = uRam0000000000000040 | 0x80;
                }
              }
              else {
                plVar12 = plVar14;
                if ((byte)(bVar3 - 1) < 0x33) {
                  plVar12 = *(longlong **)(lVar13 + 0x2f0 + (ulonglong)bVar3 * 8);
                }
                *(uint *)(plVar12 + 8) = *(uint *)(plVar12 + 8) & 0xffffff7f;
              }
            }
          }
        }
        lVar13 = *(longlong *)(param_1 + 0x488);
        if (((((plVar16 != (longlong *)0x0) && (*plVar16 != 0)) &&
             ((plVar16[1] != 0 || (plVar16[2] != 0)))) && (plVar16[4] != 0)) &&
           ((plVar16[3] != 0 || ((int)plVar16[6] != 0)))) {
          puStack_40 = &UNK_141bd925c;
          lVar10 = FUN_140014ed0();
          puStack_40 = &UNK_141bd927d;
          plVar11 = (longlong *)
                    (**(code **)(**(longlong **)(lVar10 + 0x28) + 0x28))
                              (*(longlong **)(lVar10 + 0x28),0x60,&stack0xffffffffffffffe8);
          if (plVar11 != (longlong *)0x0) {
            lVar10 = plVar16[1];
            *plVar11 = *plVar16;
            plVar11[1] = lVar10;
            lVar10 = plVar16[3];
            plVar11[2] = plVar16[2];
            plVar11[3] = lVar10;
            lVar10 = plVar16[5];
            plVar11[4] = plVar16[4];
            plVar11[5] = lVar10;
            lVar10 = plVar16[7];
            plVar11[6] = plVar16[6];
            plVar11[7] = lVar10;
            lVar10 = plVar16[9];
            plVar11[8] = plVar16[8];
            plVar11[9] = lVar10;
            lVar10 = plVar16[0xb];
            plVar11[10] = plVar16[10];
            plVar11[0xb] = lVar10;
            plVar14 = plVar11;
          }
          *(longlong **)(lVar13 + 0x368) = plVar14;
          if (plVar14[1] == 0) {
            uVar8 = 0xc;
            if (plVar14[3] != 0) {
              uVar8 = 6;
            }
            *(undefined4 *)(lVar13 + 0x364) = uVar8;
          }
          else {
            *(undefined4 *)(lVar13 + 0x364) = 2;
          }
        }
        *(undefined4 *)(param_1 + 0x478) = 4;
        return;
      case 4:
        if (0xc < *(int *)(*(longlong *)(param_1 + 0x488) + 0x364) - 2U) {
          *(uint *)(param_1 + 0x478) =
               (*(int *)(*(longlong *)(param_1 + 0x480) * 0x60 + 0x34 + _DAT_1434c8748) != 0) + 5;
          return;
        }
        break;
      case 5:
        puStack_40 = &UNK_141bd977d;
        FUN_141e670b0(CONCAT71((int7)((ulonglong)
                                      (IMAGE_DOS_HEADER_140000000.e_magic +
                                      *(uint *)(&UNK_141bd9890 + (longlong)(int)uVar9 * 4)) >> 8),1)
                     );
        *(undefined4 *)(param_1 + 0x478) = 6;
        return;
      case 6:
        *(longlong *)(param_1 + 0x480) = *(longlong *)(param_1 + 0x480) + 1;
        uVar15 = (_DAT_1434c8750 - _DAT_1434c8748) / 0x60;
        if (*(ulonglong *)(param_1 + 0x480) < uVar15) {
          puStack_40 = &UNK_141bd97db;
          FUN_141691eb0(*(undefined8 *)(*(longlong *)(param_1 + 0x488) + 0x1a8),
                        CONCAT71((int7)(uVar15 >> 8),4));
          *(undefined4 *)(param_1 + 0x478) = 3;
          return;
        }
        lVar13 = *(longlong *)(*(longlong *)(param_1 + 0x488) + 0x1a0);
        if ((lVar13 != 0) && (*(int *)(lVar13 + 0x1c8) != 0)) {
          puStack_40 = &UNK_141bd9808;
          FUN_141697d10(lVar13,0);
        }
        puStack_40 = &UNK_141bd982e;
        FUN_141565f40(_DAT_142e99738 + 0x140,0x72,0,0);
        *(undefined4 *)(param_1 + 0x478) = 7;
        return;
      case 7:
        puStack_40 = &UNK_141bd984b;
        cVar6 = FUN_1416482e0(*(undefined8 *)(param_1 + 0x488));
        if (cVar6 == '\0') {
          *(undefined4 *)(param_1 + 0x478) = 8;
          return;
        }
        break;
      case 8:
        *(undefined4 *)(param_1 + 0x478) = 0;
        _DAT_1434c8750 = _DAT_1434c8748;
        puStack_40 = &UNK_141bd987a;
        lVar13 = FUN_14000f0b0();
        iVar7 = (*(int *)(lVar13 + 0x30) - *(int *)(lVar13 + 0x38)) + 1;
        if (iVar7 < 1) {
          lVar10 = *(longlong *)(lVar13 + 0x40);
        }
        else {
          uStack_20 = 0;
          puStack_28 = (undefined4 *)CONCAT44(puStack_28._4_4_,0x35);
          uVar15 = (longlong)iVar7 + 0x3fU & 0xffffffffffffffc0;
          lVar10 = (**(code **)(**(longlong **)(lVar13 + 0x28) + 0x48))
                             (*(longlong **)(lVar13 + 0x28),*(undefined8 *)(lVar13 + 0x40),
                              (*(longlong *)(lVar13 + 0x38) + uVar15) * 0x10,&puStack_28);
          *(longlong *)(lVar13 + 0x38) = *(longlong *)(lVar13 + 0x38) + uVar15;
          *(longlong *)(lVar13 + 0x40) = lVar10;
        }
        puVar2 = (undefined8 *)(lVar10 + *(longlong *)(lVar13 + 0x30) * 0x10);
        *puVar2 = CONCAT44((int)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20),1);
        puVar2[1] = 0;
        *(longlong *)(lVar13 + 0x30) = *(longlong *)(lVar13 + 0x30) + 1;
        return;
      }
    }
  }
  return;
}

