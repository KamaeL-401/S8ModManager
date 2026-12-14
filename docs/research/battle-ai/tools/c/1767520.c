
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141767520(byte param_1,longlong *param_2,longlong param_3,undefined8 param_4,
                  longlong *param_5,undefined4 param_6,int param_7)

{
  char *pcVar1;
  code *pcVar2;
  float fVar3;
  uint *puVar4;
  char cVar5;
  byte bVar6;
  undefined2 uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  longlong lVar14;
  longlong *plVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  longlong *plVar18;
  undefined4 *puVar19;
  undefined8 *puVar20;
  longlong lVar21;
  ulonglong uVar22;
  undefined4 uVar23;
  longlong lVar24;
  uint *puVar25;
  byte bVar26;
  int iVar27;
  undefined8 unaff_RBX;
  longlong *plVar28;
  uint uVar29;
  undefined ***pppuVar30;
  longlong *plVar31;
  bool bVar32;
  undefined4 unaff_XMM6_Da;
  undefined4 unaff_XMM6_Db;
  undefined4 unaff_XMM6_Dc;
  undefined4 unaff_XMM6_Dd;
  undefined1 auStackX_8 [16];
  byte abStackX_18 [8];
  longlong lStackX_20;
  longlong *plStack_2758;
  undefined *puStack_2748;
  uint *puStack_2740;
  int iStack_2738;
  longlong *plStack_2730;
  undefined1 auStack_2728 [8];
  longlong *plStack_2720;
  undefined8 uStack_2718;
  undefined *puStack_2710;
  uint *puStack_2708;
  undefined8 uStack_2700;
  longlong *plStack_26f8;
  undefined1 uStack_26f0;
  int iStack_26ec;
  undefined *puStack_26e8;
  uint *puStack_26e0;
  longlong *plStack_26d8;
  longlong *plStack_26d0;
  longlong *plStack_26c8;
  longlong *plStack_26b8;
  longlong *plStack_26b0;
  longlong *plStack_26a8;
  undefined8 uStack_26a0;
  uint uStack_2698;
  undefined4 uStack_2694;
  uint *puStack_2688;
  uint *puStack_2680;
  undefined8 uStack_2678;
  undefined8 uStack_2670;
  undefined8 uStack_2668;
  undefined8 uStack_2660;
  undefined8 uStack_2658;
  undefined4 uStack_2650;
  undefined2 uStack_264c;
  undefined1 uStack_264a;
  undefined4 uStack_2648;
  undefined1 uStack_2644;
  longlong *plStack_2640;
  undefined8 uStack_2638;
  longlong *plStack_2630;
  longlong lStack_2628;
  uint *puStack_2620;
  ushort uStack_2600;
  undefined **ppuStack_25d8;
  longlong lStack_25d0;
  undefined8 uStack_25c0;
  undefined4 uStack_25b8;
  undefined4 uStack_25b4;
  undefined4 uStack_25b0;
  undefined8 uStack_25a0;
  longlong lStack_2548;
  undefined4 uStack_2540;
  undefined4 uStack_24c0;
  undefined1 *puStack_24a8;
  undefined1 auStack_2498 [7880];
  longlong *plStack_5d0;
  longlong *plStack_5b0;
  longlong *plStack_5a0;
  longlong *plStack_598;
  longlong *plStack_590;
  undefined8 uStack_588;
  undefined8 uStack_580;
  undefined1 auStack_578 [1312];
  ulonglong uStack_58;
  undefined8 uStack_40;
  
  uStack_40 = 0x14176753e;
  lVar14 = FUN_141229490();
  lVar14 = -lVar14;
  uStack_2638 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000027c0 + lVar14) = unaff_RBX;
  *(undefined4 *)(&stack0x00002758 + lVar14) = unaff_XMM6_Da;
  *(undefined4 *)(&stack0x0000275c + lVar14) = unaff_XMM6_Db;
  *(undefined4 *)(&stack0x00002760 + lVar14) = unaff_XMM6_Dc;
  *(undefined4 *)(&stack0x00002764 + lVar14) = unaff_XMM6_Dd;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar14);
  *(longlong **)(&stack0x00000040 + lVar14) = param_2;
  abStackX_18[lVar14] = param_1;
  plVar28 = param_5;
  plStack_2640 = param_5;
  plStack_2630 = param_5;
  if (((byte)(param_1 - 1) < 5) && (param_2 != (longlong *)0x0)) {
    pcVar2 = *(code **)(*param_2 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417675ad;
    cVar5 = (*pcVar2)(param_2);
    if (cVar5 != '\0') {
      if (param_7 == 3) {
        plVar31 = (longlong *)plVar28[7];
        if (plVar31 != (longlong *)0x0) {
          pcVar2 = *(code **)(*plVar31 + 0x20);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417675d6;
          (*pcVar2)(plVar31,CONCAT71((int7)((ulonglong)param_2 >> 8),plVar31 == plVar28) ^ 1);
          plVar28[7] = 0;
        }
        goto LAB_141768e18;
      }
      plVar28 = (longlong *)0x0;
      iVar13 = 0;
      plStack_2758 = (longlong *)0x0;
      plStack_2730 = (longlong *)0x0;
      auStack_2728[0] = 0;
      plStack_2720 = (longlong *)0x0;
      uStack_2718 = 0;
      puStack_2710 = &UNK_142578a30;
      puStack_2708 = (uint *)0x0;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767612;
      FUN_140010d10(&puStack_2710);
      uStack_2700 = 0;
      plStack_26f8 = (longlong *)0x0;
      uStack_26f0 = 0;
      iStack_26ec = 0;
      puStack_2748 = &UNK_142578a30;
      puStack_2740 = (uint *)0x0;
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_14176763e;
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_2740 = (uint *)0x0;
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767660;
        puStack_2740 = (uint *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176767a;
        LeaveCriticalSection(0x142e9a720);
      }
      *(undefined4 *)((longlong)&param_6 + lVar14) = 1;
      *(undefined4 *)(&stack0x00000034 + lVar14) = 0x1f5;
      uVar22 = 1;
      uVar9 = (uint)((ulonglong)*(undefined8 *)((longlong)&param_6 + lVar14) >> 0x20);
      plVar31 = plVar28;
      if (uVar9 == 1) {
LAB_1417679c1:
        *(undefined8 *)((longlong)&param_6 + lVar14) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417679d3;
        uVar16 = func_0x000140010ab0(param_3,(longlong)&param_7 + lVar14);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417679e4;
        FUN_140030340(&puStack_2748,uVar16,(longlong)&param_6 + lVar14);
        plVar31 = *(longlong **)(&stack0x00000040 + lVar14);
      }
      else {
        do {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417676ae;
          iVar8 = FUN_1417abbf0(uVar22 & 0xffff);
          if (iVar8 != 0) {
            plVar18 = plVar28;
            if ((ushort)((short)uVar22 - 1U) < 500) {
              if (500 < (uVar22 & 0xffff)) goto LAB_141768e57;
              plVar18 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar22 & 0xffff) * 8);
            }
            pcVar2 = *(code **)(*plVar18 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417676ec;
            cVar5 = (*pcVar2)(plVar18);
            if (cVar5 != '\0') {
              if (*(char *)((longlong)plVar18 + 0xe) == '9') {
                plVar31 = (longlong *)
                          (ulonglong)((int)plVar31 + (uint)*(ushort *)((longlong)plVar18 + 0x12));
              }
              if (*(char *)((longlong)plVar18 + 0x14) == '9') {
                plVar31 = (longlong *)(ulonglong)((int)plVar31 + (uint)*(ushort *)(plVar18 + 3));
              }
              if (*(char *)((longlong)plVar18 + 0x1a) == '9') {
                plVar31 = (longlong *)
                          (ulonglong)((int)plVar31 + (uint)*(ushort *)((longlong)plVar18 + 0x1e));
              }
            }
          }
          uVar29 = (int)uVar22 + 1;
          uVar22 = (ulonglong)uVar29;
        } while (uVar29 != uVar9);
        if ((int)plVar31 < 1) goto LAB_1417679c1;
        plVar18 = plVar28;
        if ((*(uint **)(param_3 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar9 = **(uint **)(param_3 + 8);
          if ((_DAT_1434c8630 != 0) && (uVar9 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
          }
        }
        plVar31 = *(longlong **)(&stack0x00000040 + lVar14);
        if (plVar18 != (longlong *)0x0) {
          *(undefined8 *)((longlong)&param_6 + lVar14) = 0;
          puStack_26e8 = &UNK_142578a30;
          do {
            lVar24 = *plVar18;
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767799;
              EnterCriticalSection(0x142e9a720);
            }
            if (_DAT_1434c86a0 == _DAT_1434c8698) {
              puStack_26e0 = (uint *)0x0;
            }
            else {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417677be;
              puStack_26e0 = (uint *)FUN_140011170(0x1434c8668);
            }
            puVar25 = puStack_26e0;
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417677db;
              LeaveCriticalSection(0x142e9a720);
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_1417677f2;
              EnterCriticalSection(0x142e9a720);
            }
            if (puVar25 == (uint *)0x0) {
              uVar9 = 0x14000;
            }
            else {
              uVar9 = *puVar25;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176780d;
            plVar15 = (longlong *)FUN_140011050(0x1434c8620,uVar9,1);
            if (plVar15 != (longlong *)0x0) {
              *plVar15 = lVar24;
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_14176782b;
              LeaveCriticalSection(0x142e9a720);
            }
            auStack_2728[0] = 0x1d;
            plStack_2720 = plVar31;
            if ((puStack_2708 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_14176785a;
                EnterCriticalSection(0x142e9a720);
              }
              if (_DAT_1434c86a0 == _DAT_1434c8698) {
                puStack_2708 = (uint *)0x0;
              }
              else {
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176787c;
                puStack_2708 = (uint *)FUN_140011170(0x1434c8668);
              }
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767896;
                LeaveCriticalSection(0x142e9a720);
              }
            }
            plVar15 = plVar28;
            if ((puVar25 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              if ((_DAT_1434c8630 != 0) && (*puVar25 < _DAT_1434c8660)) {
                plVar15 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar25 * 8);
              }
            }
            *(longlong **)((longlong)&param_7 + lVar14) = plVar15;
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417678dc;
            FUN_140030340(&puStack_2710,(longlong)&param_7 + lVar14,(longlong)&param_6 + lVar14);
            uStack_2700 = CONCAT44(uStack_2700._4_4_,1);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417678ec;
            FUN_14173ecc0(auStack_2728);
            if (plStack_26f8 != (longlong *)0x0) {
              pcVar2 = *(code **)(*plStack_26f8 + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417678fb;
              cVar5 = (*pcVar2)();
              if (cVar5 != '\0') {
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767915;
                  EnterCriticalSection(0x142e9a720);
                }
                if (puStack_2740 == (uint *)0x0) {
                  uVar9 = 0x14000;
                }
                else {
                  uVar9 = *puStack_2740;
                }
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767934;
                plVar15 = (longlong *)FUN_140011050(0x1434c8620,uVar9,1);
                if (plVar15 != (longlong *)0x0) {
                  *plVar15 = lVar24;
                }
                if (_DAT_142e9a6ec != 0) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767952;
                  LeaveCriticalSection(0x142e9a720);
                }
              }
            }
            if ((puVar25 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767978;
                EnterCriticalSection(0x142e9a720);
              }
              uVar9 = *puVar25;
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767986;
              FUN_140015010(0x1434c8620,uVar9);
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767995;
              FUN_140015180(0x1434c8668,puVar25);
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_1417679ab;
                LeaveCriticalSection(0x142e9a720);
              }
            }
            puStack_26e0 = (undefined4 *)0x0;
            plVar18 = (longlong *)plVar18[1];
          } while (plVar18 != (longlong *)0x0);
        }
      }
      if (puStack_2740 == (uint *)0x0) {
        uVar22 = 0x14000;
      }
      else {
        uVar22 = (ulonglong)*puStack_2740;
      }
      if (*(longlong *)(_DAT_1434c8630 + uVar22 * 8) == 0) {
LAB_141768059:
        auStack_2728[0] = 0x1d;
        if ((puStack_2708 == (uint *)0x0) || (plStack_2720 = plVar31, _DAT_1434c8628 == 0)) {
          plStack_2720 = plVar31;
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141768088;
            EnterCriticalSection(0x142e9a720);
          }
          if (_DAT_1434c86a0 == _DAT_1434c8698) {
            puStack_2708 = (uint *)0x0;
          }
          else {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417680aa;
            puStack_2708 = (uint *)FUN_140011170(0x1434c8668);
          }
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_1417680c4;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        *(undefined8 *)((longlong)&param_6 + lVar14) = 0;
        plVar18 = plVar28;
        if ((puStack_2740 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puStack_2740 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_2740 * 8);
          }
        }
        *(longlong **)((longlong)&param_7 + lVar14) = plVar18;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768113;
        FUN_140030340(&puStack_2710,(longlong)&param_7 + lVar14,(longlong)&param_6 + lVar14);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176811c;
        FUN_14173ecc0(auStack_2728);
        if (plStack_26f8 != (longlong *)0x0) {
          pcVar2 = *(code **)(*plStack_26f8 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176812b;
          cVar5 = (*pcVar2)();
          plStack_2758 = plVar28;
          plStack_2730 = plVar28;
          if (cVar5 != '\0') {
            plStack_2758 = plStack_26f8;
            plStack_2730 = plStack_26f8;
          }
        }
      }
      else {
        *(undefined4 *)((longlong)&param_6 + lVar14) = 1;
        *(undefined4 *)(&stack0x00000034 + lVar14) = 0x1f5;
        uVar22 = 1;
        uVar9 = (uint)((ulonglong)*(undefined8 *)((longlong)&param_6 + lVar14) >> 0x20);
        plVar18 = plVar28;
        if (uVar9 == 1) goto LAB_141768059;
        do {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767a40;
          iVar8 = FUN_1417abbf0(uVar22 & 0xffff);
          if (iVar8 != 0) {
            plVar15 = plVar28;
            if ((ushort)((short)uVar22 - 1U) < 500) {
              if (500 < (uVar22 & 0xffff)) {
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768e62;
                FUN_140584f70();
                goto LAB_141768e63;
              }
              plVar15 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar22 & 0xffff) * 8);
            }
            pcVar2 = *(code **)(*plVar15 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767a7e;
            cVar5 = (*pcVar2)(plVar15);
            if (cVar5 != '\0') {
              if (*(char *)((longlong)plVar15 + 0xe) == '9') {
                plVar18 = (longlong *)
                          (ulonglong)((int)plVar18 + (uint)*(ushort *)((longlong)plVar15 + 0x12));
              }
              if (*(char *)((longlong)plVar15 + 0x14) == '9') {
                plVar18 = (longlong *)(ulonglong)((int)plVar18 + (uint)*(ushort *)(plVar15 + 3));
              }
              if (*(char *)((longlong)plVar15 + 0x1a) == '9') {
                plVar18 = (longlong *)
                          (ulonglong)((int)plVar18 + (uint)*(ushort *)((longlong)plVar15 + 0x1e));
              }
            }
          }
          uVar29 = (int)uVar22 + 1;
          uVar22 = (ulonglong)uVar29;
        } while (uVar29 != uVar9);
        if ((int)plVar18 < 1) goto LAB_141768059;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767ac2;
        uVar16 = func_0x0001400160e0(0);
LAB_141767ad0:
        *(undefined **)((longlong)&lStackX_20 + lVar14) = &UNK_142578a30;
        *(undefined8 *)((longlong)&param_5 + lVar14) = 0;
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767af7;
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          *(undefined8 *)((longlong)&param_5 + lVar14) = 0;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767b1a;
          uVar17 = FUN_140011170(0x1434c8668);
          *(undefined8 *)((longlong)&param_5 + lVar14) = uVar17;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767b35;
          LeaveCriticalSection(0x142e9a720);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767b42;
        FUN_14001b790(&ppuStack_25d8);
        lVar24 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar24 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          lVar24 = (ulonglong)
                   *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd41 + lVar24) + lVar24;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767b80;
        lStack_25d0 = FUN_140186360();
        ppuStack_25d8 = &puStack_2748;
        uStack_25a0 = 0;
        lStack_25d0 = lStack_25d0 + 0x1255a8;
        uStack_25b8 = 1;
        uStack_25b4 = 1;
        uStack_25b0 = 1;
        lStack_2548 = (longlong)&lStackX_20 + lVar14;
        uStack_2540 = 1;
        uStack_25c0 = uVar16;
        if (lVar24 == 0) {
          puStack_24a8 = (undefined1 *)0x0;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767be2;
          FUN_141720190(auStack_2498,lVar24);
          puStack_24a8 = auStack_2498;
        }
        uStack_24c0 = 0x55f;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767c12;
        FUN_14002fdc0(&ppuStack_25d8,1);
        puVar25 = *(uint **)((longlong)&param_5 + lVar14);
        uVar9 = 0x14000;
        if (puVar25 != (uint *)0x0) {
          uVar9 = *puVar25;
        }
        if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar9 * 8) != 0) {
          puStack_2688 = (uint *)&UNK_142578a30;
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767dbc;
            EnterCriticalSection(0x142e9a720);
            puVar25 = *(uint **)((longlong)&param_5 + lVar14);
          }
          if (_DAT_1434c86a0 == _DAT_1434c8698) {
            puStack_2680 = (uint *)0x0;
          }
          else {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767de6;
            puStack_2680 = (uint *)FUN_140011170(0x1434c8668);
            puVar25 = *(uint **)((longlong)&param_5 + lVar14);
          }
          puVar4 = puStack_2680;
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767e08;
            LeaveCriticalSection(0x142e9a720);
            puVar25 = *(uint **)((longlong)&param_5 + lVar14);
          }
          plStack_2758 = plVar28;
          if ((puVar25 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            if ((_DAT_1434c8630 != 0) && (*puVar25 < _DAT_1434c8660)) {
              plStack_2758 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar25 * 8);
            }
          }
          plStack_2758 = (longlong *)*plStack_2758;
          plStack_2730 = plStack_2758;
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767e5c;
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar4 == (uint *)0x0) {
            uVar9 = 0x14000;
          }
          else {
            uVar9 = *puVar4;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767e77;
          plVar18 = (longlong *)FUN_140011050(0x1434c8620,uVar9,1);
          if (plVar18 != (longlong *)0x0) {
            *plVar18 = (longlong)plStack_2758;
          }
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767e95;
            LeaveCriticalSection(0x142e9a720);
          }
          auStack_2728[0] = 0x1d;
          if ((puStack_2708 == (uint *)0x0) || (plStack_2720 = plVar31, _DAT_1434c8628 == 0)) {
            plStack_2720 = plVar31;
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767ec4;
              EnterCriticalSection(0x142e9a720);
            }
            if (_DAT_1434c86a0 == _DAT_1434c8698) {
              puStack_2708 = (uint *)0x0;
            }
            else {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767ee6;
              puStack_2708 = (uint *)FUN_140011170(0x1434c8668);
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767f00;
              LeaveCriticalSection(0x142e9a720);
            }
          }
          *(undefined8 *)((longlong)&param_6 + lVar14) = 0;
          plVar18 = plVar28;
          if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            if ((_DAT_1434c8630 != 0) && (*puVar4 < _DAT_1434c8660)) {
              plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar4 * 8);
            }
          }
          *(longlong **)((longlong)&param_7 + lVar14) = plVar18;
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767f4b;
          FUN_140030340(&puStack_2710,(longlong)&param_7 + lVar14,(longlong)&param_6 + lVar14);
          uStack_2700 = CONCAT44(uStack_2700._4_4_,1);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767f58;
          FUN_14173ecc0(auStack_2728);
          if (plStack_26f8 == (longlong *)0x0) {
LAB_141767f6b:
            plStack_2758 = (longlong *)0x0;
            plStack_2730 = (longlong *)0x0;
          }
          else {
            pcVar2 = *(code **)(*plStack_26f8 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767f67;
            cVar5 = (*pcVar2)();
            if (cVar5 == '\0') goto LAB_141767f6b;
          }
          if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767f9b;
              EnterCriticalSection(0x142e9a720);
            }
            uVar9 = *puVar4;
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767fa9;
            FUN_140015010(0x1434c8620,uVar9);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767fb8;
            FUN_140015180(0x1434c8668,puVar4);
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767fce;
              LeaveCriticalSection(0x142e9a720);
            }
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767fdb;
          FUN_1400179f0(&ppuStack_25d8);
          *(undefined **)((longlong)&lStackX_20 + lVar14) = &UNK_142578a30;
          puVar19 = *(undefined4 **)((longlong)&param_5 + lVar14);
          if ((puVar19 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176800b;
              EnterCriticalSection(0x142e9a720);
              puVar19 = *(undefined4 **)((longlong)&param_5 + lVar14);
            }
            if (puVar19 == (undefined4 *)0x0) {
              uVar23 = 0x14000;
            }
            else {
              uVar23 = *puVar19;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768028;
            FUN_140015010(0x1434c8620,uVar23);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768039;
            FUN_140015180(0x1434c8668,*(undefined8 *)((longlong)&param_5 + lVar14));
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_14176804f;
              LeaveCriticalSection(0x142e9a720);
            }
          }
          *(undefined8 *)((longlong)&param_5 + lVar14) = 0;
          goto LAB_14176813a;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767c49;
        FUN_141720240(&DAT_142c64650);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767c5a;
        uVar17 = FUN_14171cec0(&DAT_142c64650,0x445dc);
        (&stack0xfffffffffffffff0)[lVar14] = 0;
        *(undefined4 *)(&stack0xffffffffffffffe8 + lVar14) = 0x7fffffff;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767c7b;
        iVar8 = FUN_140016710(uVar17,0x4d0,0x4ac,0);
        if (iVar8 == 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767c90;
          FUN_1400179f0(&ppuStack_25d8);
          *(undefined **)((longlong)&lStackX_20 + lVar14) = &UNK_142578a30;
          puVar19 = *(undefined4 **)((longlong)&param_5 + lVar14);
          if ((puVar19 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767cc7;
              EnterCriticalSection(0x142e9a720);
              puVar19 = *(undefined4 **)((longlong)&param_5 + lVar14);
            }
            if (puVar19 == (undefined4 *)0x0) {
              uVar23 = 0x14000;
            }
            else {
              uVar23 = *puVar19;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767ce4;
            FUN_140015010(0x1434c8620,uVar23);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767cf5;
            FUN_140015180(0x1434c8668,*(undefined8 *)((longlong)&param_5 + lVar14));
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767d0b;
              LeaveCriticalSection(0x142e9a720);
            }
          }
          goto LAB_141767ad0;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767d16;
        FUN_1400179f0(&ppuStack_25d8);
        *(undefined **)((longlong)&lStackX_20 + lVar14) = &UNK_142578a30;
        puVar19 = *(undefined4 **)((longlong)&param_5 + lVar14);
        if ((puVar19 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767d4d;
            EnterCriticalSection(0x142e9a720);
            puVar19 = *(undefined4 **)((longlong)&param_5 + lVar14);
          }
          if (puVar19 == (undefined4 *)0x0) {
            uVar23 = 0x14000;
          }
          else {
            uVar23 = *puVar19;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767d6a;
          FUN_140015010(0x1434c8620,uVar23);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141767d7b;
          FUN_140015180(0x1434c8668,*(undefined8 *)((longlong)&param_5 + lVar14));
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141767d91;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        *(undefined8 *)((longlong)&param_5 + lVar14) = 0;
      }
LAB_14176813a:
      bVar32 = false;
      *(undefined4 *)((longlong)&param_7 + lVar14) = 0;
      pcVar2 = *(code **)(*plVar31 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176814b;
      cVar5 = (*pcVar2)(plVar31);
      if ((cVar5 == '\0') || (plVar31 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
        bVar6 = abStackX_18[lVar14];
      }
      else {
        if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768184;
          FUN_141bcc0a0();
        }
        lVar24 = _DAT_142ea65b8;
        *(undefined8 *)(_DAT_142ea65b8 + 0x163c) = 0;
        bVar6 = abStackX_18[lVar14];
        *(byte *)(lVar24 + 0x1638) = bVar6;
        if (plStack_2758 != (longlong *)0x0) {
          pcVar2 = *(code **)(*plStack_2758 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417681ae;
          cVar5 = (*pcVar2)(plStack_2758);
          if (cVar5 != '\0') {
            if (_DAT_142ea65b8 != 0) {
              *(short *)(_DAT_142ea65b8 + 0x110) = (short)plStack_2758[1];
            }
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417681d6;
        iVar8 = FUN_141b8b120(4,0x47,0);
        lVar24 = _DAT_142ea65b8;
        bVar32 = iVar8 != 0;
        *(undefined4 *)((longlong)&param_7 + lVar14) = *(undefined4 *)(_DAT_142ea65b8 + 0x163c);
        *(undefined1 *)(_DAT_142ea65b8 + 0x1638) = 0;
        if (lVar24 != -0x110) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768205;
          FUN_141bcc0a0();
          lVar24 = _DAT_142ea65b8;
        }
        *(undefined8 *)(lVar24 + 0x163c) = 0;
      }
      puStack_2688 = (uint *)0x0;
      puStack_2680 = (uint *)0x0;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176822d;
      puStack_2688 = (uint *)FUN_14059ce40();
      *(undefined8 *)((longlong)&lStackX_20 + lVar14) = 0;
      *(undefined8 *)((longlong)&param_5 + lVar14) = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768244;
      lVar24 = FUN_1400b4a00();
      *(longlong *)((longlong)&lStackX_20 + lVar14) = lVar24;
      iVar8 = param_7;
      if ((param_7 == 0) && (!bVar32)) {
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176826f;
        FUN_141720240(&DAT_142c64650);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768277;
        cVar5 = FUN_1417b0580(plVar31);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768287;
          cVar5 = FUN_1416e7940(plStack_2758);
          if (cVar5 != '\0') {
            _DAT_142c6719a = (undefined2)plVar31[1];
            _DAT_142c67198 = (undefined2)plStack_2758[1];
            _DAT_142c6719c = 0;
            _DAT_142c671a0 = 0;
            pcVar2 = *(code **)(_DAT_142c64650 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417682cb;
            uVar16 = (*pcVar2)(&DAT_142c64650,0xc832e);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417682da;
            FUN_1400b3cd0(&ppuStack_25d8);
            pppuVar30 = &ppuStack_25d8;
            for (lVar21 = 0x2000; lVar21 != 0; lVar21 = lVar21 + -1) {
              *(undefined1 *)pppuVar30 = 0;
              pppuVar30 = (undefined ***)((longlong)pppuVar30 + 1);
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176830e;
            plStack_5d0 = plStack_2758;
            plStack_5b0 = plStack_2758;
            FUN_1417204c0(&ppuStack_25d8,uVar16,0xfff);
            uStack_2698 = uStack_2698 & 0xffffff00;
            uStack_2694 = 0xffffffff;
            plStack_26b8 = (longlong *)CONCAT62(plStack_26b8._2_6_,0x97);
            uStack_26a0 = 0;
            plStack_5a0 = plStack_26b8;
            uStack_588 = 0;
            uStack_580 = CONCAT44(0xffffffff,uStack_2698);
            puVar20 = *(undefined8 **)(lVar24 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768367;
            plStack_26b0 = plStack_2758;
            plStack_26a8 = plVar31;
            plStack_598 = plStack_2758;
            plStack_590 = plVar31;
            uVar16 = FUN_1400d41e0(uStack_580,lVar24,puVar20,&ppuStack_25d8);
            if (*(longlong *)((longlong)&param_5 + lVar14) == 0x7b4dc992aa063) {
LAB_141768e63:
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768e6f;
              FUN_141227b78(&UNK_142575aa0);
              pcVar2 = (code *)swi(3);
              (*pcVar2)();
              return;
            }
            *(longlong *)((longlong)&param_5 + lVar14) =
                 *(longlong *)((longlong)&param_5 + lVar14) + 1;
            *(undefined8 *)(lVar24 + 8) = uVar16;
            *puVar20 = uVar16;
            (&stack0xffffffffffffffe8)[lVar14] = 0;
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417683ac;
            FUN_1400b3e80((longlong)&lStackX_20 + lVar14,0,1);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417683b6;
            FUN_1400b4980((longlong)&lStackX_20 + lVar14);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417683c3;
            FUN_1400b3de0(auStack_578);
            iVar8 = param_7;
            goto LAB_1417684fe;
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417683d6;
        cVar5 = FUN_1417b0580(plVar31);
        if (cVar5 != '\0') {
          _DAT_142c67198 = (undefined2)plVar31[1];
          pcVar2 = *(code **)(_DAT_142c64650 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768401;
          uVar16 = (*pcVar2)(&DAT_142c64650,0xc832f);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768410;
          FUN_1400b3cd0(&ppuStack_25d8);
          pppuVar30 = &ppuStack_25d8;
          for (lVar21 = 0x2000; lVar21 != 0; lVar21 = lVar21 + -1) {
            *(undefined1 *)pppuVar30 = 0;
            pppuVar30 = (undefined ***)((longlong)pppuVar30 + 1);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768444;
          plStack_5d0 = plVar31;
          plStack_5b0 = plVar31;
          FUN_1417204c0(&ppuStack_25d8,uVar16,0xfff);
          uStack_2698 = uStack_2698 & 0xffffff00;
          uStack_2694 = 0xffffffff;
          plStack_26b8 = (longlong *)CONCAT62(plStack_26b8._2_6_,0x44);
          plStack_5a0 = plStack_26b8;
          plStack_590 = (longlong *)0x0;
          uStack_588 = 0;
          uStack_580 = CONCAT44(0xffffffff,uStack_2698);
          puVar20 = *(undefined8 **)(lVar24 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768494;
          plStack_26b0 = plVar31;
          plStack_598 = plVar31;
          uVar16 = FUN_1400d41e0(uStack_580,lVar24,puVar20,&ppuStack_25d8);
          if (*(longlong *)((longlong)&param_5 + lVar14) == 0x7b4dc992aa063) {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768e56;
            FUN_141227b78(&UNK_142575aa0);
LAB_141768e57:
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768e5c;
            FUN_140584f70();
            pcVar2 = (code *)swi(3);
            (*pcVar2)();
            return;
          }
          *(longlong *)((longlong)&param_5 + lVar14) =
               *(longlong *)((longlong)&param_5 + lVar14) + 1;
          *(undefined8 *)(lVar24 + 8) = uVar16;
          *puVar20 = uVar16;
          (&stack0xffffffffffffffe8)[lVar14] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417684d9;
          FUN_1400b3e80((longlong)&lStackX_20 + lVar14,0,1);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417684e3;
          FUN_1400b4980((longlong)&lStackX_20 + lVar14);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417684f0;
          FUN_1400b3de0(auStack_578);
          iVar8 = param_7;
        }
      }
LAB_1417684fe:
      puStack_26e8 = &UNK_142578a30;
      puStack_26e0 = (undefined4 *)0x0;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768516;
      FUN_140010d10(&puStack_26e8);
      if (plStack_2758 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plStack_2758 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768526;
        cVar5 = (*pcVar2)(plStack_2758);
        if (cVar5 != '\0') {
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141768540;
            EnterCriticalSection(0x142e9a720);
          }
          if (puStack_26e0 == (undefined4 *)0x0) {
            uVar23 = 0x14000;
          }
          else {
            uVar23 = *puStack_26e0;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768561;
          puVar20 = (undefined8 *)FUN_140011050(0x1434c8620,uVar23,1);
          if (puVar20 != (undefined8 *)0x0) {
            *puVar20 = plStack_2758;
          }
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_14176857f;
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768595;
      FUN_141798960(&lStack_2628,plVar31,&puStack_26e8,0x15);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176859e;
      cVar5 = FUN_1417b0580(plVar31);
      if ((cVar5 != '\0') && (iVar8 == 0)) {
        if (puStack_2620 == (uint *)0x0) {
          uVar22 = 0x14000;
        }
        else {
          uVar22 = (ulonglong)*puStack_2620;
        }
        cVar5 = '\0';
        if ((*(int *)(_DAT_1434c8648 + uVar22 * 8) != 0) && (cVar5 = '\0', uStack_2600 != 0)) {
          cVar5 = '\x01';
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417685f1;
        FUN_141763b50(plVar31,&lStack_2628,cVar5,0x15);
        if (cVar5 != '\0') {
          uVar9 = *(ushort *)(_DAT_142e98bc8 + 0x5bbe) + 1;
          uVar7 = (undefined2)uVar9;
          if (0xffff < uVar9) {
            uVar7 = 0xffff;
          }
          *(undefined2 *)(_DAT_142e98bc8 + 0x5bbe) = uVar7;
        }
      }
      fVar3 = _DAT_1427aace8;
      if (plStack_2758 == (longlong *)0x0) {
LAB_141768713:
        iStack_2738 = 0;
      }
      else {
        pcVar2 = *(code **)(*plStack_2758 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768637;
        cVar5 = (*pcVar2)(plStack_2758);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768643;
          cVar5 = FUN_1417b0580(plVar31);
          if (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768653;
            FUN_141720240(&DAT_142c64650);
            _DAT_142c6719a = (undefined2)plVar31[1];
            _DAT_142c67198 = (undefined2)plStack_2758[1];
            _DAT_142c6719c = 0;
            _DAT_142c671a0 = 0;
            pcVar2 = *(code **)(_DAT_142c64650 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176868f;
            uVar16 = (*pcVar2)(&DAT_142c64650,0xc832d);
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_14176869e;
            FUN_14173f7d0(auStack_2728,uVar16,0x3c);
          }
        }
        pcVar2 = *(code **)(*plStack_2758 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417686a8;
        cVar5 = (*pcVar2)(plStack_2758);
        if (cVar5 == '\0') goto LAB_141768713;
        uVar16 = 0;
        if (bVar6 == 1) {
          uVar16 = 1;
        }
        else if (bVar6 == 2) {
          uVar16 = 2;
        }
        else if (bVar6 == 3) {
          uVar16 = 3;
        }
        else if (bVar6 == 4) {
          uVar16 = 4;
        }
        else if (bVar6 == 5) {
          uVar16 = 5;
        }
        auStackX_8[lVar14] = 0;
        (&stack0x00000000)[lVar14] = 0;
        (&stack0xfffffffffffffff8)[lVar14] = 0;
        (&stack0xfffffffffffffff0)[lVar14] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417686fb;
        iVar8 = FUN_141790b20(plStack_2758,uVar16);
        iStack_2738 = (int)((float)(iVar8 * iStack_26ec) / fVar3);
      }
      *(undefined4 *)((longlong)&param_6 + lVar14) = 1;
      iVar8 = 1;
      if (plStack_2758 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plStack_2758 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768739;
        cVar5 = (*pcVar2)(plStack_2758);
        iVar8 = 1;
        if (cVar5 != '\0') {
          cVar5 = '\0';
          if (bVar6 == 1) {
            plVar18 = (longlong *)0x1;
LAB_141768781:
            cVar5 = (char)plVar18;
            bVar6 = *(byte *)((longlong)plVar18 + 0xa9 + (longlong)plVar31);
            bVar26 = *(byte *)((longlong)plVar18 + 0xa9 + (longlong)plStack_2758);
          }
          else {
            if (bVar6 == 2) {
              plVar18 = (longlong *)0x2;
              goto LAB_141768781;
            }
            if (bVar6 == 3) {
              plVar18 = (longlong *)0x3;
              goto LAB_141768781;
            }
            if (bVar6 == 4) {
              plVar18 = (longlong *)0x4;
              goto LAB_141768781;
            }
            if (bVar6 == 5) {
              plVar18 = (longlong *)0x5;
              goto LAB_141768781;
            }
            bVar6 = 0;
            bVar26 = 0;
            plVar18 = plVar28;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417687a7;
          lVar24 = FUN_140685840();
          uVar9 = (int)((uint)bVar6 - (uint)bVar26) >> 0x1f;
          if (*(int *)(lVar24 + 0x33ac) <= (int)(((uint)bVar6 - (uint)bVar26 ^ uVar9) - uVar9)) {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417687d3;
            iVar8 = FUN_1417aef70(0x3a,0xffffffff);
            if (0 < iVar8) {
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417687e0;
              lVar24 = FUN_140685840();
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417687f2;
              iVar10 = FUN_1417aef70(0x3b,0xffffffff);
              iVar8 = *(int *)(lVar24 + 0x33b4);
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768800;
              lVar24 = FUN_140685840();
              iVar10 = (iVar10 * iVar8 + *(int *)(lVar24 + 0x33b0)) / 100;
              iVar8 = 1;
              if (1 < iVar10) {
                iVar8 = iVar10;
              }
              if (cVar5 == '\0') {
                bVar6 = 0;
              }
              else {
                bVar6 = *(byte *)((longlong)plVar18 +
                                 *(longlong *)(&stack0x00000040 + lVar14) + 0xa9);
              }
              if ((cVar5 == '\0') ||
                 (*(byte *)((longlong)plVar18 + 0xa9 + (longlong)plStack_2758) <= bVar6)) {
                *(int *)((longlong)&param_6 + lVar14) = iVar8;
                plStack_26d8 = (longlong *)CONCAT62(plStack_26d8._2_6_,0x3c);
                plVar31 = *(longlong **)(&stack0x00000040 + lVar14);
                plStack_26c8 = plStack_2758;
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417688de;
                plStack_26d0 = plVar31;
                FUN_141720240(&DAT_142c64650);
                _DAT_142c6719a = (undefined2)plStack_2758[1];
                plVar18 = plVar31 + 1;
                _DAT_142c67198 = (undefined2)*plVar18;
                _DAT_142c6719c = 0;
                _DAT_142c671a0 = 0;
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768917;
                uVar16 = FUN_14171cec0(&DAT_142c64650,0x6690c);
                iVar8 = 1;
              }
              else {
                plStack_26d8 = (longlong *)CONCAT62(plStack_26d8._2_6_,0x3c);
                plStack_26d0 = plStack_2758;
                plVar31 = *(longlong **)(&stack0x00000040 + lVar14);
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176887d;
                plStack_26c8 = plVar31;
                FUN_141720240(&DAT_142c64650);
                _DAT_142c6719a = (undefined2)plVar31[1];
                plVar18 = plStack_2758 + 1;
                _DAT_142c67198 = (undefined2)*plVar18;
                _DAT_142c6719c = 0;
                _DAT_142c671a0 = 0;
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417688b6;
                uVar16 = FUN_14171cec0(&DAT_142c64650,0x6690d);
              }
              plStack_26b8 = plStack_26d8;
              plStack_26b0 = plStack_26d0;
              plStack_26a8 = plStack_26c8;
              lVar24 = *plVar18;
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x14176893c;
              FUN_1405960a0((short)lVar24,uVar16,&plStack_26b8);
              goto LAB_14176894b;
            }
          }
          plVar31 = *(longlong **)(&stack0x00000040 + lVar14);
          iVar8 = 1;
        }
      }
LAB_14176894b:
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768956;
      iVar11 = FUN_141785e90(param_6);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768965;
      iVar12 = FUN_14179dc80(abStackX_18[lVar14],plVar31);
      iVar27 = (int)((float)(int)((iStack_2738 + (uint)uStack_2600 + iVar11) * iVar12) / fVar3);
      iVar10 = iVar27;
      if (iVar27 == iVar12) {
        iVar10 = iVar27 + 1;
      }
      if (plStack_2758 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plStack_2758 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417689a7;
        cVar5 = (*pcVar2)(plStack_2758);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417689b8;
          iVar13 = FUN_141766e90(plVar31,abStackX_18[lVar14]);
          iVar13 = (int)((float)(int)(((uint)uStack_2600 + iVar11) * iVar13) / fVar3);
        }
      }
      iVar11 = *(int *)((longlong)&param_7 + lVar14);
      bVar32 = iVar11 == 0;
      iVar12 = iVar27 + iVar11;
      if (bVar32) {
        iVar12 = iVar27;
      }
      iVar27 = iVar10 * iVar8 + iVar11;
      if (bVar32) {
        iVar27 = iVar10 * iVar8;
      }
      iVar8 = iVar13 + iVar11;
      if (bVar32) {
        iVar8 = iVar13;
      }
      iVar13 = *(int *)((longlong)&param_6 + lVar14);
      plVar31 = *(longlong **)(&stack0x00000040 + lVar14);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x1417689fd;
      bVar6 = FUN_1417b0580(plVar31);
      plVar18 = (longlong *)(ulonglong)bVar6;
      if (param_7 != 0) {
        plVar18 = plVar28;
      }
      if (plStack_2758 == (longlong *)0x0) {
LAB_141768bb2:
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768bba;
        cVar5 = FUN_1417b0580(plVar31);
        (&stack0x00000000)[lVar14] = 1;
        (&stack0xfffffffffffffff8)[lVar14] = 0;
        (&stack0xfffffffffffffff0)[lVar14] = cVar5 != '\0';
        *(undefined8 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
        *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141768be6;
        FUN_14179e1b0(plVar31,abStackX_18[lVar14],iVar12,plVar18);
      }
      else {
        pcVar2 = *(code **)(*plStack_2758 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768a1d;
        cVar5 = (*pcVar2)(plStack_2758);
        if (cVar5 == '\0') goto LAB_141768bb2;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768a2d;
        cVar5 = FUN_1417b0580(plVar31);
        (&stack0x00000000)[lVar14] = 1;
        (&stack0xfffffffffffffff8)[lVar14] = 0;
        (&stack0xfffffffffffffff0)[lVar14] = cVar5 != '\0';
        *(undefined8 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768a59;
        FUN_14179e1b0(plVar31,abStackX_18[lVar14],iVar27,plVar18);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768a61;
        cVar5 = FUN_1417b0580(plStack_2758);
        (&stack0x00000000)[lVar14] = 1;
        (&stack0xfffffffffffffff8)[lVar14] = 0;
        (&stack0xfffffffffffffff0)[lVar14] = cVar5 != '\0';
        *(undefined8 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768a8c;
        FUN_14179e1b0(plStack_2758,abStackX_18[lVar14],iVar8 * iVar13,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768a94;
        cVar5 = FUN_1417b0580(plVar31);
        if (cVar5 == '\0') {
          pcVar2 = *(code **)(*plVar31 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768aa1;
          cVar5 = (*pcVar2)(plVar31);
          if (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768ab1;
            cVar5 = FUN_1417b0580(plStack_2758);
            if (cVar5 != '\0') goto LAB_141768ab9;
          }
        }
        else {
LAB_141768ab9:
          uStack_2678 = 0;
          uStack_2668 = 0;
          uStack_2670 = 0;
          uStack_2660 = _DAT_1427b2810;
          uStack_2658 = _UNK_1427b2818;
          uStack_2650 = 0x10000;
          uStack_264c = 0;
          uStack_264a = 0;
          uStack_2648 = 0;
          uStack_2644 = 0;
          plStack_26b8 = (longlong *)0x0;
          plStack_26b0 = (longlong *)0x0;
          plStack_26a8 = (longlong *)0x0;
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768b14;
          FUN_140033f50(&plStack_26b8,0,&plStack_2730);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768b21;
          lVar24 = FUN_1400b5b30(&uStack_2678,&plStack_26b8);
          *(undefined4 *)(lVar24 + 0x18) = 0;
          *(undefined8 *)(lVar24 + 0x1c) = 1;
          *(undefined4 *)(lVar24 + 0x24) = 1;
          *(undefined2 *)(lVar24 + 0x28) = 1;
          *(undefined1 *)(lVar24 + 0x2d) = 1;
          *(undefined1 *)(lVar24 + 0x2a) = 1;
          plStack_26d8 = (longlong *)0x0;
          plStack_26d0 = (longlong *)0x0;
          plStack_26c8 = (longlong *)0x0;
          *(undefined8 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768b5e;
          FUN_1417ace20(&uStack_2678,plVar31,&plStack_26d8,0);
          plVar28 = plStack_26d8;
          if (plStack_26d8 != (longlong *)0x0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768b6d;
            lVar24 = FUN_140014ed0();
            plVar18 = *(longlong **)(lVar24 + 0x28);
            pcVar2 = *(code **)(*plVar18 + 0x58);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768b7a;
            (*pcVar2)(plVar18,plVar28);
            plStack_26d8 = (longlong *)0x0;
            plStack_26d0 = (longlong *)0x0;
            plStack_26c8 = (longlong *)0x0;
          }
          plVar28 = plStack_26b8;
          if (plStack_26b8 != (longlong *)0x0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768b95;
            lVar24 = FUN_140014ed0();
            plVar18 = *(longlong **)(lVar24 + 0x28);
            pcVar2 = *(code **)(*plVar18 + 0x58);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768ba2;
            (*pcVar2)(plVar18,plVar28);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768bac;
          FUN_14001d6f0(&uStack_2678);
          plStack_2758 = plStack_2730;
        }
      }
      lVar24 = _DAT_142e98bc8;
      *(char *)(_DAT_142e98bc8 + 0x1ed56c) = *(char *)(_DAT_142e98bc8 + 0x1ed56c) + '\x01';
      if (*(char *)(*(longlong *)(lVar24 + 0x556990) + 0xf9) != '\0') {
        pcVar1 = (char *)(lVar24 + 0x1ed56d);
        *pcVar1 = *pcVar1 + '\x01';
      }
      if (param_7 != 2) {
        if (plStack_2758 == (longlong *)0x0) {
          bVar32 = false;
        }
        else {
          pcVar2 = *(code **)(*plStack_2758 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768c26;
          cVar5 = (*pcVar2)(plStack_2758);
          bVar32 = cVar5 != '\0';
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768c39;
        FUN_14175bac0(plVar31,0x47,bVar32,0);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768c46;
      FUN_140129a20(&lStack_2628);
      puVar25 = puStack_26e0;
      if ((puStack_26e0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141768c70;
          EnterCriticalSection(0x142e9a720);
        }
        uVar23 = *puVar25;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768c7e;
        FUN_140015010(0x1434c8620,uVar23);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768c8d;
        FUN_140015180(0x1434c8668,puVar25);
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768ca3;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768cae;
      FUN_1400b4980((longlong)&lStackX_20 + lVar14);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768cb4;
      lVar24 = FUN_140014ed0();
      plVar28 = *(longlong **)(lVar24 + 0x28);
      pcVar2 = *(code **)(*plVar28 + 0x58);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768cc3;
      (*pcVar2)(plVar28,*(undefined8 *)((longlong)&lStackX_20 + lVar14));
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768ccd;
      FUN_140010c50(&puStack_2688);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768cd3;
      lVar24 = FUN_140014ed0();
      plVar28 = *(longlong **)(lVar24 + 0x28);
      pcVar2 = *(code **)(*plVar28 + 0x58);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768ce1;
      puVar25 = puStack_2688;
      (*pcVar2)(plVar28,puStack_2688);
      puStack_2748 = &UNK_142578a30;
      if ((puStack_2740 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768d16;
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_2740 == (uint *)0x0) {
          uVar9 = 0x14000;
        }
        else {
          uVar9 = *puStack_2740;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768d34;
        FUN_140015010(0x1434c8620,uVar9);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768d44;
        puVar25 = puStack_2740;
        FUN_140015180(0x1434c8668,puStack_2740);
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141768d5a;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puStack_2740 = (uint *)0x0;
      puStack_2710 = &UNK_142578a30;
      if ((puStack_2708 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768d8b;
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_2708 == (uint *)0x0) {
          uVar9 = 0x14000;
        }
        else {
          uVar9 = *puStack_2708;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768dab;
        FUN_140015010(0x1434c8620,uVar9);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768dbb;
        puVar25 = puStack_2708;
        FUN_140015180(0x1434c8668,puStack_2708);
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141768dd1;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      plVar31 = plStack_2640;
      puStack_2708 = (uint *)0x0;
      plVar28 = (longlong *)plStack_2640[7];
      if (plVar28 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar28 + 0x20);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768df4;
        (*pcVar2)(plVar28,CONCAT71((int7)((ulonglong)puVar25 >> 8),plVar28 == plStack_2640) ^ 1);
        plVar31[7] = 0;
      }
      goto LAB_141768e18;
    }
  }
  plVar31 = (longlong *)plVar28[7];
  if (plVar31 != (longlong *)0x0) {
    pcVar2 = *(code **)(*plVar31 + 0x20);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768e12;
    (*pcVar2)(plVar31,CONCAT71((int7)((ulonglong)param_2 >> 8),plVar31 == plVar28) ^ 1);
    plVar28[7] = 0;
  }
LAB_141768e18:
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141768e27;
  FUN_1412286e0(uStack_58 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar14));
  return;
}

