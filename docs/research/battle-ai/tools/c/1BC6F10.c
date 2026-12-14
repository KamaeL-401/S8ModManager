
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc6f10(longlong param_1)

{
  longlong *plVar1;
  code *pcVar2;
  undefined8 *puVar3;
  uint *puVar4;
  char cVar5;
  byte bVar6;
  byte bVar7;
  ushort uVar8;
  uint uVar9;
  longlong lVar10;
  uint *puVar11;
  longlong *plVar12;
  longlong *plVar13;
  undefined8 uVar14;
  longlong lVar15;
  ulonglong uVar16;
  longlong *plVar17;
  undefined4 *puVar18;
  undefined4 uVar19;
  longlong lVar20;
  uint uVar21;
  undefined8 unaff_RBX;
  ulonglong uVar22;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  undefined4 uVar23;
  longlong alStackX_8 [4];
  undefined1 auStack_2478 [9280];
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x141bc6f2c;
  lVar10 = FUN_141229490();
  lVar20 = _DAT_142e98bc8;
  lVar10 = -lVar10;
  *(undefined8 *)(&stack0x00000030 + lVar10) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002600 + lVar10) = unaff_RBX;
  *(undefined8 *)(&stack0x00002608 + lVar10) = unaff_RSI;
  *(undefined8 *)(&stack0x00002610 + lVar10) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar10);
  *(longlong *)((longlong)alStackX_8 + lVar10 + 0x10) = param_1;
  uVar23 = *(undefined4 *)(param_1 + 4);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc6f77;
  uVar8 = FUN_141b45c10(uVar23,0);
  if ((0x144f < (ushort)(uVar8 - 1)) ||
     (plVar1 = *(longlong **)(lVar20 + 0x21bdf0 + (ulonglong)uVar8 * 8), plVar1 == (longlong *)0x0))
  goto LAB_141bc7573;
  pcVar2 = *(code **)(*plVar1 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc6fa5;
  cVar5 = (*pcVar2)(plVar1);
  if (cVar5 == '\0') goto LAB_141bc7573;
  *(undefined **)((longlong)alStackX_8 + lVar10 + 0x18) = &UNK_14258cb10;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc6fcf;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puVar11 = (uint *)0x0;
    *(undefined8 *)(&stack0x00000028 + lVar10) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc6ff4;
    puVar11 = (uint *)FUN_140011170(0x1434c8668);
    *(uint **)(&stack0x00000028 + lVar10) = puVar11;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7012;
    LeaveCriticalSection(0x142e9a720);
  }
  uVar22 = 0;
  uVar23 = 0x14000;
  do {
    plVar17 = (longlong *)plVar1[uVar22 + 0x11];
    if (plVar17 != (longlong *)0x0) {
      pcVar2 = *(code **)(*plVar17 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7036;
      cVar5 = (*pcVar2)(plVar17);
      if (cVar5 != '\0') {
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc7050;
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar11 == (uint *)0x0) {
          uVar21 = 0x14000;
        }
        else {
          uVar21 = *puVar11;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc706b;
        plVar12 = (longlong *)FUN_140011050(0x1434c8620,uVar21,1);
        if (plVar12 != (longlong *)0x0) {
          *plVar12 = (longlong)plVar17;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc7089;
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    uVar21 = (int)uVar22 + 1;
    uVar22 = (ulonglong)uVar21;
  } while (uVar21 < 3);
  if (puVar11 == (uint *)0x0) {
    uVar21 = 0x14000;
  }
  else {
    uVar21 = *puVar11;
  }
  uVar22 = *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar21 * 8);
  uVar9 = 0xffffffff;
  if (uVar22 < 2) {
LAB_141bc70c9:
    *(undefined **)((longlong)alStackX_8 + lVar10) = &UNK_14258cb10;
    *(undefined8 *)((longlong)alStackX_8 + lVar10 + 8) = 0;
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc70f1;
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      *(undefined8 *)((longlong)alStackX_8 + lVar10 + 8) = 0;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7114;
      uVar14 = FUN_140011170(0x1434c8668);
      *(undefined8 *)((longlong)alStackX_8 + lVar10 + 8) = uVar14;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc712e;
      LeaveCriticalSection(0x142e9a720);
    }
    plVar17 = (longlong *)(_DAT_142e98bc8 + 0x57a4d0);
    if (plVar17 != (longlong *)(_DAT_142e98bc8 + 0x57ae38)) {
      do {
        plVar12 = (longlong *)*plVar17;
        if (plVar12 != (longlong *)0x0) {
          pcVar2 = *(code **)(*plVar12 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7165;
          cVar5 = (*pcVar2)(plVar12);
          if (cVar5 != '\0') {
            if (puVar11 == (uint *)0x0) {
              uVar16 = 0x14000;
            }
            else {
              uVar16 = (ulonglong)*puVar11;
            }
            if ((_DAT_1434c8630 != 0) && ((uint)uVar16 < _DAT_1434c8660)) {
              for (puVar3 = *(undefined8 **)(_DAT_1434c8630 + uVar16 * 8);
                  puVar3 != (undefined8 *)0x0; puVar3 = (undefined8 *)puVar3[1]) {
                if ((longlong *)*puVar3 == plVar12) {
                  if (puVar3 != (undefined8 *)0x0) goto LAB_141bc71ff;
                  break;
                }
              }
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc71c1;
              EnterCriticalSection(0x142e9a720);
            }
            puVar18 = *(undefined4 **)((longlong)alStackX_8 + lVar10 + 8);
            if (puVar18 == (undefined4 *)0x0) {
              uVar19 = 0x14000;
            }
            else {
              uVar19 = *puVar18;
            }
            *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc71e1;
            plVar13 = (longlong *)FUN_140011050(0x1434c8620,uVar19,1);
            if (plVar13 != (longlong *)0x0) {
              *plVar13 = (longlong)plVar12;
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc71ff;
              LeaveCriticalSection(0x142e9a720);
            }
          }
        }
LAB_141bc71ff:
        plVar17 = plVar17 + 1;
      } while (plVar17 != (longlong *)(_DAT_142e98bc8 + 0x57ae38));
    }
    plVar17 = (longlong *)0x0;
    *(undefined **)(&stack0xfffffffffffffff8 + lVar10) = &UNK_14258cb10;
    *(undefined8 *)((longlong)alStackX_8 + lVar10 + -8) = 0;
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc7242;
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      *(undefined8 *)((longlong)alStackX_8 + lVar10 + -8) = 0;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7265;
      uVar14 = FUN_140011170(0x1434c8668);
      *(undefined8 *)((longlong)alStackX_8 + lVar10 + -8) = uVar14;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7280;
      LeaveCriticalSection(0x142e9a720);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc728b;
    FUN_14001a870(&stack0x00000038 + lVar10);
    lVar20 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar20 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar20 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xa8c + lVar20) +
               lVar20;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc72c9;
    lVar15 = FUN_140186360();
    *(longlong *)(&stack0x00000038 + lVar10) = (longlong)alStackX_8 + lVar10;
    *(longlong *)(&stack0x00000040 + lVar10) = lVar15 + 0x1117d8;
    *(undefined8 *)(&stack0x00000050 + lVar10) = 0x142c7b290;
    if (lVar20 != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7323;
      FUN_141720190(auStack_2478,lVar20);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7344;
    FUN_140030600(&stack0x00000038 + lVar10);
    puVar4 = *(uint **)((longlong)alStackX_8 + lVar10 + -8);
    if (puVar4 == (uint *)0x0) {
      uVar16 = 0x14000;
    }
    else {
      uVar16 = (ulonglong)*puVar4;
    }
    if (*(longlong *)(_DAT_1434c8630 + uVar16 * 8) != 0) {
      if (puVar4 == (uint *)0x0) {
        uVar16 = 0x14000;
      }
      else {
        uVar16 = (ulonglong)*puVar4;
      }
      plVar12 = plVar17;
      if ((_DAT_1434c8630 != 0) && ((uint)uVar16 < _DAT_1434c8660)) {
        plVar12 = *(longlong **)(_DAT_1434c8630 + uVar16 * 8);
      }
      if (uVar22 < 2) {
        do {
          uVar21 = (uint)plVar17;
          if (2 < uVar21) break;
          if (plVar1[(longlong)plVar17 + 0x11] == 0) {
            if (uVar21 < 3) {
              plVar1[(longlong)plVar17 + 0x11] = *plVar12;
              goto LAB_141bc73cf;
            }
            break;
          }
          plVar17 = (longlong *)(ulonglong)(uVar21 + 1);
        } while (uVar21 + 1 < 3);
      }
      else if (uVar9 < 3) {
        plVar1[(ulonglong)uVar9 + 0x11] = *plVar12;
LAB_141bc73cf:
        *(undefined4 *)((longlong)plVar1 + 0x374) = 0xffffffff;
      }
      bVar7 = *(byte *)((longlong)plVar1 + 0xee);
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc73ea;
      bVar6 = FUN_1416f6330(plVar1);
      if (bVar6 < bVar7) {
        *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc73f9;
        bVar7 = FUN_1416f6330(plVar1);
        if (bVar7 < bVar6) {
          bVar6 = bVar7;
        }
        *(byte *)((longlong)plVar1 + 0xee) = bVar6;
      }
      uVar14 = *(undefined8 *)((longlong)alStackX_8 + lVar10 + 0x10);
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7417;
      FUN_141bc6a00(uVar14);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7423;
    FUN_1400179f0(&stack0x00000038 + lVar10);
    *(undefined **)(&stack0xfffffffffffffff8 + lVar10) = &UNK_14258cb10;
    puVar18 = *(undefined4 **)((longlong)alStackX_8 + lVar10 + -8);
    if ((puVar18 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc745a;
        EnterCriticalSection(0x142e9a720);
        puVar18 = *(undefined4 **)((longlong)alStackX_8 + lVar10 + -8);
      }
      if (puVar18 == (undefined4 *)0x0) {
        uVar19 = 0x14000;
      }
      else {
        uVar19 = *puVar18;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7477;
      FUN_140015010(0x1434c8620,uVar19);
      uVar14 = *(undefined8 *)((longlong)alStackX_8 + lVar10 + -8);
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7488;
      FUN_140015180(0x1434c8668,uVar14);
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc749e;
        LeaveCriticalSection(0x142e9a720);
      }
    }
    *(undefined8 *)((longlong)alStackX_8 + lVar10 + -8) = 0;
    *(undefined **)((longlong)alStackX_8 + lVar10) = &UNK_14258cb10;
    puVar18 = *(undefined4 **)((longlong)alStackX_8 + lVar10 + 8);
    if ((puVar18 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc74d2;
        EnterCriticalSection(0x142e9a720);
        puVar18 = *(undefined4 **)((longlong)alStackX_8 + lVar10 + 8);
      }
      if (puVar18 != (undefined4 *)0x0) {
        uVar23 = *puVar18;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc74ee;
      FUN_140015010(0x1434c8620,uVar23);
      uVar14 = *(undefined8 *)((longlong)alStackX_8 + lVar10 + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc74ff;
      FUN_140015180(0x1434c8668,uVar14);
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc7515;
        LeaveCriticalSection(0x142e9a720);
      }
    }
    *(undefined8 *)((longlong)alStackX_8 + lVar10 + 8) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc70bd;
    uVar9 = FUN_141bc6b20((ulonglong)uVar21,plVar1);
    if (uVar9 < 2) goto LAB_141bc70c9;
  }
  if ((puVar11 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141bc753f;
      EnterCriticalSection(0x142e9a720);
    }
    uVar21 = *puVar11;
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc754d;
    FUN_140015010(0x1434c8620,uVar21);
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc755c;
    FUN_140015180(0x1434c8668,puVar11);
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7572;
      LeaveCriticalSection(0x142e9a720);
    }
  }
LAB_141bc7573:
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141bc7582;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar10));
  return;
}

