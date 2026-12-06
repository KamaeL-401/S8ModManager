
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bb69a0(longlong param_1)

{
  ushort uVar1;
  code *pcVar2;
  longlong *plVar3;
  uint *puVar4;
  longlong lVar5;
  longlong lVar6;
  char cVar7;
  undefined1 uVar8;
  int iVar9;
  uint uVar10;
  longlong lVar11;
  undefined8 uVar12;
  undefined8 *puVar13;
  undefined4 *puVar14;
  ulonglong uVar15;
  undefined4 uVar16;
  undefined8 unaff_RBX;
  longlong *plVar17;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  longlong *plVar18;
  undefined4 uVar19;
  longlong alStackX_8 [2];
  undefined8 auStackX_18 [2];
  undefined1 auStack_2608 [8];
  longlong lStack_2600;
  undefined8 uStack_25f8;
  undefined1 uStack_25f0;
  undefined1 uStack_25ef;
  longlong lStack_25e0;
  undefined8 uStack_25c8;
  longlong lStack_25b8;
  longlong lStack_25b0;
  undefined8 uStack_25a0;
  undefined4 uStack_2598;
  undefined8 uStack_2594;
  undefined8 uStack_2588;
  longlong lStack_2580;
  undefined1 *puStack_2528;
  undefined4 uStack_2520;
  undefined4 uStack_250c;
  undefined1 uStack_2508;
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x141bb69bc;
  lVar11 = FUN_141229490();
  lVar11 = -lVar11;
  uStack_25c8 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002680 + lVar11) = unaff_RBX;
  *(undefined8 *)(&stack0x00002688 + lVar11) = unaff_RSI;
  *(undefined8 *)(&stack0x00002690 + lVar11) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar11);
  plVar18 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar18 == (longlong *)0x0) goto LAB_141bb7015;
  pcVar2 = *(code **)(*plVar18 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6a13;
  cVar7 = (*pcVar2)(plVar18);
  if ((cVar7 == '\0') || (plVar3 = (longlong *)plVar18[3], plVar3 == (longlong *)0x0))
  goto LAB_141bb7015;
  pcVar2 = *(code **)(*plVar3 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6a31;
  cVar7 = (*pcVar2)(plVar3);
  if (cVar7 == '\0') goto LAB_141bb7015;
  *(undefined **)((longlong)alStackX_8 + lVar11) = &UNK_142578a30;
  plVar17 = (longlong *)0x0;
  *(undefined8 *)((longlong)alStackX_8 + lVar11 + 8) = 0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_141bb6a63;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    *(undefined8 *)((longlong)alStackX_8 + lVar11 + 8) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6a86;
    uVar12 = FUN_140011170(0x1434c8668);
    *(undefined8 *)((longlong)alStackX_8 + lVar11 + 8) = uVar12;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6aa1;
    LeaveCriticalSection(0x142e9a720);
  }
  *(undefined **)(&stack0xfffffffffffffff8 + lVar11) = &UNK_142578a30;
  *(undefined8 *)((longlong)auStackX_18 + lVar11 + -0x18) = 0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_141bb6ac2;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    *(undefined8 *)((longlong)auStackX_18 + lVar11 + -0x18) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6ae5;
    uVar12 = FUN_140011170(0x1434c8668);
    *(undefined8 *)((longlong)auStackX_18 + lVar11 + -0x18) = uVar12;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6b00;
    LeaveCriticalSection(0x142e9a720);
  }
  *(undefined **)((longlong)auStackX_18 + lVar11) = &UNK_142578a30;
  *(undefined8 *)((longlong)auStackX_18 + lVar11 + 8) = 0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_141bb6b21;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    *(undefined8 *)((longlong)auStackX_18 + lVar11 + 8) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6b44;
    uVar12 = FUN_140011170(0x1434c8668);
    *(undefined8 *)((longlong)auStackX_18 + lVar11 + 8) = uVar12;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6b5f;
    LeaveCriticalSection(0x142e9a720);
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6b6c;
  FUN_14170ffd0(plVar3,auStack_2608);
  *(longlong *)(&stack0x00000030 + lVar11) = lStack_2600;
  *(undefined8 *)(&stack0x00000038 + lVar11) = uStack_25f8;
  *(undefined **)(&stack0x00000028 + lVar11) = &UNK_1425955f8;
  (&stack0x00000040)[lVar11] = uStack_25f0;
  (&stack0x00000041)[lVar11] = uStack_25ef;
  *(longlong *)(&stack0x00000050 + lVar11) = lStack_25e0;
  *(undefined **)(&stack0x00000048 + lVar11) = &UNK_1425955f8;
  uVar19 = 0x14000;
  while (lStack_2600 != lStack_25e0) {
    plVar3 = (longlong *)**(undefined8 **)(&stack0x00000030 + lVar11);
    if (plVar3 != (longlong *)0x0) {
      pcVar2 = *(code **)(*plVar3 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6bea;
      cVar7 = (*pcVar2)(plVar3);
      if (cVar7 != '\0') {
        if (*(int *)(param_1 + 8) != 0) {
          if (plVar18 != plVar3) goto LAB_141bb6c09;
          goto LAB_141bb6c49;
        }
        if (plVar3 == plVar18) goto LAB_141bb6cd0;
LAB_141bb6c09:
        pcVar2 = *(code **)(*plVar18 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6c12;
        cVar7 = (*pcVar2)(plVar18);
        if (cVar7 == '\0') {
LAB_141bb6c49:
          cVar7 = -100;
        }
        else {
          pcVar2 = *(code **)(*plVar3 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6c1f;
          cVar7 = (*pcVar2)(plVar3);
          if (cVar7 == '\0') goto LAB_141bb6c49;
          lVar5 = plVar3[1];
          lVar6 = plVar18[1];
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6c3f;
          uVar8 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)lVar6,(short)lVar5);
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6c47;
          cVar7 = FUN_1417b0ab0(uVar8);
        }
        if (*(char *)(param_1 + 0xc) <= cVar7) {
          uVar1 = *(ushort *)(_DAT_142e98bc8 + 0x72d0);
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6c67;
          iVar9 = FUN_1417b06e0(plVar3);
          if (((int)(iVar9 - (uint)uVar1) < 6) && (*(char *)((longlong)plVar3 + 0x309) == '\0')) {
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_141bb6c8d;
              EnterCriticalSection(0x142e9a720);
            }
            puVar14 = *(undefined4 **)((longlong)alStackX_8 + lVar11 + 8);
            if (puVar14 == (undefined4 *)0x0) {
              uVar16 = 0x14000;
            }
            else {
              uVar16 = *puVar14;
            }
            *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6cad;
            puVar13 = (undefined8 *)FUN_140011050(0x1434c8620,uVar16,1);
            if (puVar13 != (undefined8 *)0x0) {
              *puVar13 = plVar3;
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6ccb;
              LeaveCriticalSection(0x142e9a720);
            }
          }
        }
      }
    }
LAB_141bb6cd0:
    do {
      lVar5 = *(longlong *)(*(longlong *)(&stack0x00000030 + lVar11) + 8);
      *(longlong *)(&stack0x00000030 + lVar11) = lVar5;
      if (lVar5 == *(longlong *)(&stack0x00000038 + lVar11)) break;
      pcVar2 = *(code **)(*(longlong *)(&stack0x00000028 + lVar11) + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6cf2;
      cVar7 = (*pcVar2)(&stack0x00000028 + lVar11);
    } while (cVar7 == '\0');
    lStack_2600 = *(longlong *)(&stack0x00000030 + lVar11);
  }
  puVar4 = *(uint **)((longlong)alStackX_8 + lVar11 + 8);
  if (puVar4 == (uint *)0x0) {
    uVar15 = 0x14000;
  }
  else {
    uVar15 = (ulonglong)*puVar4;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar15 * 8) != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6d2d;
    FUN_14001b790(&lStack_25b8);
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6d33;
    lStack_25b0 = FUN_140186360();
    lStack_25b8 = (longlong)alStackX_8 + lVar11;
    lStack_2580 = (longlong)auStackX_18 + lVar11;
    lStack_25b0 = lStack_25b0 + 0x11a478;
    uStack_25a0 = 0x142c6f4b0;
    uStack_2598 = 1;
    uStack_2594 = 1;
    uStack_2588 = 0;
    puStack_2528 = &stack0xfffffffffffffff8 + lVar11;
    uStack_2520 = 0;
    uStack_250c = 1;
    uStack_2508 = 1;
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6d99;
    FUN_14002fdc0(&lStack_25b8,1);
    puVar4 = *(uint **)((longlong)auStackX_18 + lVar11 + -0x18);
    if (puVar4 == (uint *)0x0) {
      uVar10 = 0x14000;
    }
    else {
      uVar10 = *puVar4;
    }
    if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar10 * 8) != 0) {
      plVar18 = plVar17;
      if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar4 < _DAT_1434c8660)) {
          plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar4 * 8);
        }
      }
      plVar18 = (longlong *)*plVar18;
      if (plVar18 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar18 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6e01;
        cVar7 = (*pcVar2)(plVar18);
        if (cVar7 != '\0') {
          uVar1 = *(ushort *)(_DAT_142e9c960 + 0x3b0);
          if ((ushort)(uVar1 - 1) < 0x4b0) {
            if (0x4b0 < (ulonglong)uVar1) {
              *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb704a;
              FUN_140584f70();
              pcVar2 = (code *)swi(3);
              (*pcVar2)();
              return;
            }
            plVar3 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar1 * 8);
            if (plVar3 != (longlong *)0x0) {
              pcVar2 = *(code **)(*plVar3 + 0x48);
              *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6e53;
              cVar7 = (*pcVar2)(plVar3);
              if (cVar7 != '\0') {
                plVar17 = (longlong *)plVar3[2];
              }
            }
          }
          if (plVar17 != (longlong *)0x0) {
            pcVar2 = *(code **)(*plVar17 + 0x48);
            *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6e6e;
            cVar7 = (*pcVar2)(plVar17);
            if (cVar7 != '\0') {
              if (*(uint *)(param_1 + 4) < 5) {
                plVar17[(ulonglong)*(uint *)(param_1 + 4) + 0xf] = (longlong)plVar18;
              }
              goto LAB_141bb6ea3;
            }
          }
          if ((*(uint *)(param_1 + 4) < 10) && (_DAT_142ea65b8 != 0)) {
            *(short *)(_DAT_142ea65b8 + 0x110 + (ulonglong)*(uint *)(param_1 + 4) * 2) =
                 (short)plVar18[1];
          }
        }
      }
    }
LAB_141bb6ea3:
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6eac;
    FUN_1400179f0(&lStack_25b8);
  }
  *(undefined **)((longlong)auStackX_18 + lVar11) = &UNK_142578a30;
  puVar14 = *(undefined4 **)((longlong)auStackX_18 + lVar11 + 8);
  if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6ee3;
      EnterCriticalSection(0x142e9a720);
      puVar14 = *(undefined4 **)((longlong)auStackX_18 + lVar11 + 8);
    }
    if (puVar14 == (undefined4 *)0x0) {
      uVar16 = 0x14000;
    }
    else {
      uVar16 = *puVar14;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6f00;
    FUN_140015010(0x1434c8620,uVar16);
    uVar12 = *(undefined8 *)((longlong)auStackX_18 + lVar11 + 8);
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6f11;
    FUN_140015180(0x1434c8668,uVar12);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_141bb6f27;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  *(undefined8 *)((longlong)auStackX_18 + lVar11 + 8) = 0;
  *(undefined **)(&stack0xfffffffffffffff8 + lVar11) = &UNK_142578a30;
  puVar14 = *(undefined4 **)((longlong)auStackX_18 + lVar11 + -0x18);
  if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6f5b;
      EnterCriticalSection(0x142e9a720);
      puVar14 = *(undefined4 **)((longlong)auStackX_18 + lVar11 + -0x18);
    }
    if (puVar14 == (undefined4 *)0x0) {
      uVar16 = 0x14000;
    }
    else {
      uVar16 = *puVar14;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6f78;
    FUN_140015010(0x1434c8620,uVar16);
    uVar12 = *(undefined8 *)((longlong)auStackX_18 + lVar11 + -0x18);
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6f89;
    FUN_140015180(0x1434c8668,uVar12);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_141bb6f9f;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  *(undefined8 *)((longlong)auStackX_18 + lVar11 + -0x18) = 0;
  *(undefined **)((longlong)alStackX_8 + lVar11) = &UNK_142578a30;
  if ((*(longlong *)((longlong)alStackX_8 + lVar11 + 8) != 0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_141bb6fd1;
      EnterCriticalSection(0x142e9a720);
    }
    puVar14 = *(undefined4 **)((longlong)alStackX_8 + lVar11 + 8);
    if (puVar14 != (undefined4 *)0x0) {
      uVar19 = *puVar14;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6fed;
    FUN_140015010(0x1434c8620,uVar19);
    uVar12 = *(undefined8 *)((longlong)alStackX_8 + lVar11 + 8);
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb6ffe;
    FUN_140015180(0x1434c8668,uVar12);
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb7014;
      LeaveCriticalSection(0x142e9a720);
    }
  }
LAB_141bb7015:
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x141bb7024;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar11));
  return;
}

