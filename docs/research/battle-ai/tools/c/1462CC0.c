
/* WARNING: Removing unreachable block (ram,0x00014146445e) */
/* WARNING: Removing unreachable block (ram,0x0001414640a4) */
/* WARNING: Removing unreachable block (ram,0x0001414647f5) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141462cc0(undefined8 *param_1,longlong *param_2,longlong param_3,int param_4)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  code *pcVar4;
  undefined8 *puVar5;
  longlong lVar6;
  undefined8 *puVar7;
  longlong lVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  longlong lVar13;
  longlong lVar14;
  float fVar15;
  float fVar16;
  char cVar17;
  byte bVar18;
  byte bVar19;
  undefined4 uVar20;
  int iVar21;
  int iVar22;
  uint uVar23;
  int iVar24;
  int iVar25;
  uint uVar26;
  longlong lVar27;
  uint *puVar28;
  longlong lVar29;
  longlong *plVar30;
  undefined8 uVar31;
  longlong lVar32;
  ulonglong uVar33;
  longlong *plVar34;
  longlong *plVar35;
  undefined4 *puVar36;
  undefined4 uVar37;
  undefined8 unaff_RBX;
  undefined1 *puVar38;
  uint uVar39;
  ulonglong uVar40;
  undefined1 *puVar41;
  uint uVar42;
  byte bVar44;
  longlong *plVar45;
  undefined1 *puVar46;
  double dVar47;
  undefined8 unaff_XMM6_Qa;
  undefined8 unaff_XMM6_Qb;
  undefined4 unaff_XMM7_Da;
  undefined4 unaff_XMM7_Db;
  undefined4 unaff_XMM7_Dc;
  undefined4 unaff_XMM7_Dd;
  longlong alStackX_8 [2];
  uint auStackX_18 [2];
  longlong lStackX_20;
  undefined1 *puStack_51f8;
  undefined8 uStack_51f0;
  undefined8 uStack_51e8;
  longlong *plStack_51e0;
  undefined8 uStack_51b8;
  undefined8 uStack_51b0;
  undefined1 auStack_51a8 [20800];
  ulonglong uStack_68;
  undefined8 uStack_40;
  longlong *plVar43;
  
  uStack_40 = 0x141462cde;
  lVar27 = FUN_141229490();
  lVar27 = -lVar27;
  uStack_51b8 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00005258 + lVar27) = unaff_RBX;
  *(undefined8 *)(&stack0x000051f8 + lVar27) = unaff_XMM6_Qa;
  *(undefined8 *)(&stack0x00005200 + lVar27) = unaff_XMM6_Qb;
  *(undefined4 *)(&stack0x000051e8 + lVar27) = unaff_XMM7_Da;
  *(undefined4 *)(&stack0x000051ec + lVar27) = unaff_XMM7_Db;
  *(undefined4 *)(&stack0x000051f0 + lVar27) = unaff_XMM7_Dc;
  *(undefined4 *)(&stack0x000051f4 + lVar27) = unaff_XMM7_Dd;
  uStack_68 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar27);
  *(int *)(&stack0xfffffffffffffff8 + lVar27) = param_4;
  *(longlong **)(&stack0x00000038 + lVar27) = param_2;
  *(undefined8 **)(&stack0x00000030 + lVar27) = param_1;
  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462d39;
  uStack_51b0 = param_1;
  cVar17 = FUN_14189b9d0(param_2);
  if (cVar17 == '\0') {
    *param_1 = &UNK_1425af5d8;
    puVar36 = (undefined4 *)param_1[1];
    if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462d76;
        EnterCriticalSection(0x142e9a720);
        puVar36 = (undefined4 *)param_1[1];
      }
      if (puVar36 == (undefined4 *)0x0) {
        uVar20 = 0x14000;
      }
      else {
        uVar20 = *puVar36;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462d97;
      FUN_140015010(0x1434c8620,uVar20);
      uVar31 = param_1[1];
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462da8;
      FUN_140015180(0x1434c8668,uVar31);
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141462dbe;
        LeaveCriticalSection(0x142e9a720);
      }
    }
    param_1[1] = 0;
    goto LAB_141464a73;
  }
  if ((longlong *)param_2[1] == (longlong *)0x0) {
LAB_141462e93:
    plVar35 = (longlong *)param_2[1];
  }
  else {
    pcVar4 = *(code **)(*(longlong *)param_2[1] + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462de1;
    cVar17 = (*pcVar4)();
    if (cVar17 == '\0') goto LAB_141462e93;
    plVar35 = (longlong *)param_2[1];
    if ((*(byte *)(plVar35 + 0x51) & 4) != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462e02;
      FUN_14145ebd0(param_2);
      *param_1 = &UNK_1425af5d8;
      puVar36 = (undefined4 *)param_1[1];
      if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462e3a;
          EnterCriticalSection(0x142e9a720);
          puVar36 = (undefined4 *)param_1[1];
        }
        if (puVar36 == (undefined4 *)0x0) {
          uVar20 = 0x14000;
        }
        else {
          uVar20 = *puVar36;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462e5b;
        FUN_140015010(0x1434c8620,uVar20);
        uVar31 = param_1[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462e6c;
        FUN_140015180(0x1434c8668,uVar31);
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141462e82;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      param_1[1] = 0;
      goto LAB_141464a73;
    }
  }
  if (plVar35 == (longlong *)0x0) {
LAB_141462eb3:
    plVar35 = *(longlong **)(*param_2 + 0x98);
  }
  else {
    pcVar4 = *(code **)(*plVar35 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462ea2;
    cVar17 = (*pcVar4)();
    if (cVar17 == '\0') goto LAB_141462eb3;
    plVar35 = *(longlong **)(param_2[1] + 0xc0);
  }
  if (plVar35 != (longlong *)0x0) {
    pcVar4 = *(code **)(*plVar35 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462ecf;
    cVar17 = (*pcVar4)(plVar35);
    if (cVar17 != '\0') {
      plVar30 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      *(longlong **)((longlong)&lStackX_20 + lVar27) = plVar30;
      plVar45 = (longlong *)0x0;
      uVar39 = 0;
      *(undefined4 *)((longlong)auStackX_18 + lVar27) = 0;
      *(undefined4 *)(&stack0x00000028 + lVar27) = 0;
      puVar28 = *(uint **)(*(longlong *)(&stack0x00000030 + lVar27) + 8);
      plVar34 = plVar45;
      if ((puVar28 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar28 < _DAT_1434c8660)) {
          plVar34 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar28 * 8);
        }
      }
      plVar43 = plVar45;
      if (plVar34 != (longlong *)0x0) {
        do {
          if (*(int *)(*plVar34 + 0x20) - 1U < 2) {
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462f52;
            iVar21 = FUN_14189d160();
            uVar42 = *(int *)((longlong)auStackX_18 + lVar27) + iVar21;
            *(uint *)((longlong)auStackX_18 + lVar27) = uVar42;
          }
          else {
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462f66;
            iVar21 = FUN_14189d160();
            *(int *)(&stack0x00000028 + lVar27) = *(int *)(&stack0x00000028 + lVar27) + iVar21;
            uVar42 = *(uint *)((longlong)auStackX_18 + lVar27);
          }
          plVar43 = (longlong *)(ulonglong)uVar42;
          plVar34 = (longlong *)plVar34[1];
        } while (plVar34 != (longlong *)0x0);
        puVar28 = *(uint **)(*(longlong *)(&stack0x00000030 + lVar27) + 8);
      }
      iVar21 = (int)plVar43;
      if (puVar28 == (uint *)0x0) {
        uVar40 = 0x14000;
      }
      else {
        uVar40 = (ulonglong)*puVar28;
      }
      if (*(longlong *)(_DAT_1434c8630 + uVar40 * 8) == 0) {
        if (iVar21 == 0) {
          iVar21 = 1000000;
        }
        *(int *)((longlong)auStackX_18 + lVar27) = iVar21;
      }
      if (param_4 < 0) {
        if (((int)param_2[4] - 1U & 0xfffffffd) == 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462fd2;
          lVar29 = FUN_140685840();
          uVar20 = *(undefined4 *)(lVar29 + 0x3184);
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141462fc5;
          lVar29 = FUN_140685840();
          uVar20 = *(undefined4 *)(lVar29 + 0x318c);
        }
        *(undefined4 *)(&stack0xfffffffffffffff8 + lVar27) = uVar20;
      }
      *(undefined **)((longlong)alStackX_8 + lVar27) = &UNK_142578a30;
      *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8) = 0;
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463003;
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8) = 0;
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463026;
        uVar31 = FUN_140011170(0x1434c8668);
        *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8) = uVar31;
      }
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463041;
        LeaveCriticalSection(0x142e9a720);
      }
      plVar34 = (longlong *)plVar35[2];
      if (plVar34 == (longlong *)0x0) {
LAB_14146306e:
        cVar17 = '\0';
      }
      else {
        pcVar4 = *(code **)(*plVar34 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463054;
        cVar17 = (*pcVar4)(plVar34);
        if (cVar17 == '\0') goto LAB_14146306e;
        cVar17 = (char)plVar34[1];
        if ((byte)((char)plVar34[1] - 1U) < 2) {
          cVar17 = '\x03';
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463084;
      FUN_14175b800((longlong)alStackX_8 + lVar27,plVar35,0,cVar17);
      if ((int)param_2[4] == 1) {
        puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
        plVar35 = plVar45;
        if ((puVar28 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar42 = *puVar28;
          if ((_DAT_1434c8630 != 0) && (uVar42 < _DAT_1434c8660)) {
            plVar35 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar42 * 8);
          }
        }
        if (plVar35 != (longlong *)0x0) {
          do {
            plVar34 = (longlong *)*plVar35;
            plVar30 = (longlong *)plVar35[1];
            if (plVar34 == (longlong *)0x0) {
LAB_14146310e:
              if ((*(byte *)(plVar34 + 100) & 1) != 0) {
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_14146312d;
                  EnterCriticalSection(0x142e9a720);
                }
                puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
                if (puVar36 == (undefined4 *)0x0) {
                  uVar20 = 0x14000;
                }
                else {
                  uVar20 = *puVar36;
                }
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146314e;
                FUN_140010dd0(0x1434c8620,plVar35,uVar20);
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463164;
                  LeaveCriticalSection(0x142e9a720);
                }
              }
            }
            else {
              pcVar4 = *(code **)(*plVar34 + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414630e9;
              cVar17 = (*pcVar4)(plVar34);
              if (cVar17 == '\0') goto LAB_14146310e;
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414630f2;
              lVar29 = FUN_1417ea330();
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463100;
              iVar21 = func_0x0001417ea420(lVar29 + 8,0x25);
              if ((iVar21 == 1) || (*(char *)((longlong)plVar34 + 0x319) == '\0'))
              goto LAB_14146310e;
            }
            plVar35 = plVar30;
          } while (plVar30 != (longlong *)0x0);
          plVar30 = *(longlong **)((longlong)&lStackX_20 + lVar27);
        }
      }
      if (param_3 != 0) {
        puVar28 = *(uint **)(param_3 + 8);
        if (puVar28 == (uint *)0x0) {
          uVar40 = 0x14000;
        }
        else {
          uVar40 = (ulonglong)*puVar28;
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar40 * 8) != 0) {
          plVar35 = plVar45;
          if ((puVar28 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            if ((_DAT_1434c8630 != 0) && (*puVar28 < _DAT_1434c8660)) {
              plVar35 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar28 * 8);
            }
          }
          lVar29 = _DAT_1434c8630;
          if (plVar35 != (longlong *)0x0) {
            do {
              lVar32 = *plVar35;
              if (_DAT_142e9a6ec != 0) {
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414631f9;
                EnterCriticalSection(0x142e9a720);
                lVar29 = _DAT_1434c8630;
              }
              puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
              if (puVar28 == (uint *)0x0) {
                uVar42 = 0x14000;
              }
              else {
                uVar42 = *puVar28;
              }
              plVar34 = plVar45;
              if ((lVar29 != 0) && (uVar42 < _DAT_1434c8660)) {
                plVar34 = *(longlong **)(lVar29 + (ulonglong)uVar42 * 8);
              }
              while (plVar34 != (longlong *)0x0) {
                if (*plVar34 == lVar32) {
                  plVar30 = (longlong *)plVar34[1];
                  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146324b;
                  FUN_140010dd0(0x1434c8620,plVar34,uVar42);
                  lVar29 = _DAT_1434c8630;
                  plVar34 = plVar30;
                }
                else {
                  plVar34 = (longlong *)plVar34[1];
                  lVar29 = _DAT_1434c8630;
                }
              }
              if (_DAT_142e9a6ec != 0) {
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463273;
                LeaveCriticalSection(0x142e9a720);
                lVar29 = _DAT_1434c8630;
              }
              plVar35 = (longlong *)plVar35[1];
            } while (plVar35 != (longlong *)0x0);
            plVar30 = *(longlong **)((longlong)&lStackX_20 + lVar27);
          }
        }
      }
      puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
      uVar20 = 0x14000;
      if (puVar28 == (uint *)0x0) {
        uVar40 = 0x14000;
      }
      else {
        uVar40 = (ulonglong)*puVar28;
      }
      if (*(longlong *)(_DAT_1434c8648 + uVar40 * 8) == 0) {
        *(undefined **)((longlong)alStackX_8 + lVar27) = &UNK_142578a30;
        if ((*(longlong *)((longlong)alStackX_8 + lVar27 + 8) != 0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_1414632e7;
            EnterCriticalSection(0x142e9a720);
          }
          puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
          if (puVar36 == (undefined4 *)0x0) {
            uVar37 = 0x14000;
          }
          else {
            uVar37 = *puVar36;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463303;
          FUN_140015010(0x1434c8620,uVar37);
          uVar31 = *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463314;
          FUN_140015180(0x1434c8668,uVar31);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_14146332a;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8) = 0;
        puVar5 = *(undefined8 **)(&stack0x00000030 + lVar27);
        *puVar5 = &UNK_1425af5d8;
        puVar36 = (undefined4 *)puVar5[1];
        if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463367;
            EnterCriticalSection(0x142e9a720);
            puVar36 = (undefined4 *)puVar5[1];
          }
          if (puVar36 != (undefined4 *)0x0) {
            uVar20 = *puVar36;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463380;
          FUN_140015010(0x1434c8620,uVar20);
          uVar31 = puVar5[1];
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463390;
          FUN_140015180(0x1434c8668,uVar31);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_1414633a6;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        puVar5[1] = 0;
        goto LAB_141464a73;
      }
      if ((longlong *)*param_2 == (longlong *)0x0) {
LAB_1414633ce:
        if ((longlong *)param_2[1] != (longlong *)0x0) {
          pcVar4 = *(code **)(*(longlong *)param_2[1] + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414633dd;
          cVar17 = (*pcVar4)();
          if (cVar17 != '\0') {
            uVar39 = *(uint *)(param_2[1] + 0x1fc);
          }
        }
      }
      else {
        pcVar4 = *(code **)(*(longlong *)*param_2 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414633bf;
        cVar17 = (*pcVar4)();
        if (cVar17 == '\0') goto LAB_1414633ce;
        uVar39 = *(uint *)(*param_2 + 0xc4);
      }
      *(uint *)(&stack0x00000000 + lVar27) = uVar39;
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414633f9;
      lVar29 = FUN_140685840();
      if (uVar39 < *(uint *)(lVar29 + 0x468)) {
        *(undefined **)((longlong)alStackX_8 + lVar27) = &UNK_142578a30;
        puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
        if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146343b;
            EnterCriticalSection(0x142e9a720);
            puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
          }
          if (puVar36 == (undefined4 *)0x0) {
            uVar37 = 0x14000;
          }
          else {
            uVar37 = *puVar36;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463457;
          FUN_140015010(0x1434c8620,uVar37);
          uVar31 = *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463468;
          FUN_140015180(0x1434c8668,uVar31);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_14146347e;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8) = 0;
        puVar5 = *(undefined8 **)(&stack0x00000030 + lVar27);
        *puVar5 = &UNK_1425af5d8;
        puVar36 = (undefined4 *)puVar5[1];
        if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414634bb;
            EnterCriticalSection(0x142e9a720);
            puVar36 = (undefined4 *)puVar5[1];
          }
          if (puVar36 != (undefined4 *)0x0) {
            uVar20 = *puVar36;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414634d4;
          FUN_140015010(0x1434c8620,uVar20);
          uVar31 = puVar5[1];
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414634e4;
          FUN_140015180(0x1434c8668,uVar31);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_1414634fa;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        puVar5[1] = 0;
        goto LAB_141464a73;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146350d;
      cVar17 = FUN_14145e600(param_2);
      if (cVar17 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146351a;
        lVar29 = FUN_140685840();
        uVar39 = uVar39 - *(int *)(lVar29 + 0x468);
        *(uint *)(&stack0x00000000 + lVar27) = uVar39;
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463529;
        lVar29 = FUN_140685840();
        if (uVar39 < *(uint *)(lVar29 + 0x468)) {
          *(undefined **)((longlong)alStackX_8 + lVar27) = &UNK_142578a30;
          puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
          if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146356b;
              EnterCriticalSection(0x142e9a720);
              puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
            }
            if (puVar36 == (undefined4 *)0x0) {
              uVar37 = 0x14000;
            }
            else {
              uVar37 = *puVar36;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463587;
            FUN_140015010(0x1434c8620,uVar37);
            uVar31 = *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463598;
            FUN_140015180(0x1434c8668,uVar31);
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_1414635ae;
              LeaveCriticalSection(0x142e9a720);
            }
          }
          *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8) = 0;
          puVar5 = *(undefined8 **)(&stack0x00000030 + lVar27);
          *puVar5 = &UNK_1425af5d8;
          puVar36 = (undefined4 *)puVar5[1];
          if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414635eb;
              EnterCriticalSection(0x142e9a720);
              puVar36 = (undefined4 *)puVar5[1];
            }
            if (puVar36 != (undefined4 *)0x0) {
              uVar20 = *puVar36;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463604;
            FUN_140015010(0x1434c8620,uVar20);
            uVar31 = puVar5[1];
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463614;
            FUN_140015180(0x1434c8668,uVar31);
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_14146362a;
              LeaveCriticalSection(0x142e9a720);
            }
          }
          puVar5[1] = 0;
          goto LAB_141464a73;
        }
      }
      iVar21 = 0x4c1f4b;
      lVar29 = param_2[2];
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463644;
      bVar18 = FUN_1417abb60(lVar29);
      uVar42 = (uint)bVar18;
      *(uint *)(&stack0xfffffffffffffffc + lVar27) = (uint)bVar18;
      puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
      if ((puVar28 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_14146367b:
        plVar35 = (longlong *)0x0;
      }
      else {
        uVar23 = *puVar28;
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar23)) goto LAB_14146367b;
        plVar35 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar23 * 8);
      }
      if (plVar35 != (longlong *)0x0) {
        do {
          plVar34 = (longlong *)*plVar35;
          if ((int)param_2[4] == 3) {
            if ((longlong *)plVar34[2] == (longlong *)0x0) {
LAB_1414636bb:
              if ((longlong *)plVar34[2] != (longlong *)0x0) {
                pcVar4 = *(code **)(*(longlong *)plVar34[2] + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414636ca;
                cVar17 = (*pcVar4)();
                if ((cVar17 != '\0') && (*(char *)(plVar34[2] + 8) == '\x02')) goto LAB_141463712;
              }
              if ((longlong *)plVar34[2] != (longlong *)0x0) {
                pcVar4 = *(code **)(*(longlong *)plVar34[2] + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414636e7;
                cVar17 = (*pcVar4)();
                if ((cVar17 != '\0') && (*(char *)(plVar34[2] + 8) == '\x03')) goto LAB_141463712;
              }
              if ((longlong *)plVar34[2] != (longlong *)0x0) {
                pcVar4 = *(code **)(*(longlong *)plVar34[2] + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463704;
                cVar17 = (*pcVar4)();
                if ((cVar17 != '\0') && (*(char *)(plVar34[2] + 8) == '\b')) goto LAB_141463712;
              }
              uVar42 = *(uint *)(&stack0xfffffffffffffffc + lVar27);
              goto LAB_141463720;
            }
            pcVar4 = *(code **)(*(longlong *)plVar34[2] + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414636ad;
            cVar17 = (*pcVar4)();
            if ((cVar17 == '\0') || (*(char *)(plVar34[2] + 8) != '\x01')) goto LAB_1414636bb;
LAB_141463712:
            iVar25 = -1;
          }
          else {
LAB_141463720:
            if (plVar34 == plVar30) {
              iVar25 = -2;
            }
            else {
              if ((uVar42 != 0) && (plVar34 != (longlong *)0x0)) {
                pcVar4 = *(code **)(*plVar34 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463741;
                cVar17 = (*pcVar4)(plVar34);
                if ((cVar17 != '\0') && (plVar30 != (longlong *)0x0)) {
                  pcVar4 = *(code **)(*plVar30 + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463754;
                  cVar17 = (*pcVar4)(plVar30);
                  if (cVar17 != '\0') {
                    *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146376a;
                    plVar30 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar34,plVar30);
                    if (plVar30 != (longlong *)0x0) {
                      pcVar4 = *(code **)(*plVar30 + 0x48);
                      *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463778;
                      (*pcVar4)(plVar30);
                    }
                  }
                }
              }
              iVar25 = *(int *)((longlong)plVar34 + 0x36c);
              if (iVar25 == -0x80000000) {
                iVar22 = (int)plVar34[0x6d];
                if (iVar22 == -0x80000000) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463797;
                  FUN_1416f4cc0(plVar34);
                  iVar22 = (int)plVar34[0x6d];
                }
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414637a5;
                iVar25 = FUN_1417a6a60(plVar34);
                iVar25 = iVar25 * iVar22;
                *(int *)((longlong)plVar34 + 0x36c) = iVar25;
              }
              bVar18 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
              sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
              uVar2 = *(ushort *)(plVar34 + 1);
              uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
              plVar30 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
              if (plVar30 == (longlong *)0x0) {
LAB_141463814:
                uVar39 = 0;
              }
              else {
                pcVar4 = *(code **)(*plVar30 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463809;
                cVar17 = (*pcVar4)(plVar30);
                if (cVar17 == '\0') goto LAB_141463814;
                uVar39 = (uint)*(ushort *)(plVar30 + 1);
              }
              uVar39 = (uint)uVar3 +
                       (uint)uVar2 + iVar21 + (uint)(ushort)((bVar18 - 1) + sVar1 * 0xc) + uVar39;
              uVar42 = (uVar39 & 0xf) + 1;
              uVar40 = (ulonglong)uVar42;
              if (uVar42 != 0) {
                do {
                  uVar39 = uVar39 * 0x693d4b5 + 0xd6faaf49;
                  uVar39 = uVar39 * 0x10000 | uVar39 >> 0x10;
                  uVar40 = uVar40 - 1;
                } while (uVar40 != 0);
              }
              uVar39 = uVar39 * 0x41c64e6d + 0x3039;
              iVar25 = iVar25 * 10 + (uVar39 * 0x10000 & 0x7fffffff | uVar39 >> 0x10) % 10;
              iVar21 = iVar21 + 1;
              plVar30 = *(longlong **)((longlong)&lStackX_20 + lVar27);
            }
          }
          *(int *)(auStack_51a8 + (ulonglong)*(ushort *)(plVar34 + 1) * 4 + -4) = iVar25;
          plVar35 = (longlong *)plVar35[1];
          uVar42 = *(uint *)(&stack0xfffffffffffffffc + lVar27);
        } while (plVar35 != (longlong *)0x0);
        uVar39 = *(uint *)(&stack0x00000000 + lVar27);
      }
      puStack_51f8 = auStack_51a8;
      uVar42 = 0;
      uStack_51f0 = (undefined1 *)((ulonglong)uStack_51f0._4_4_ << 0x20);
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414638b4;
      FUN_1400b4c50((longlong)alStackX_8 + lVar27,&puStack_51f8);
      if ((int)param_2[4] == 1) {
        if ((longlong *)param_2[1] != (longlong *)0x0) {
          pcVar4 = *(code **)(*(longlong *)param_2[1] + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414638ca;
          cVar17 = (*pcVar4)();
          if (cVar17 != '\0') goto LAB_14146391a;
        }
        lVar29 = *param_2;
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414638dd;
        uVar31 = FUN_14170fb20(lVar29,&puStack_51f8,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414638e6;
        iVar21 = FUN_140123a00(uVar31);
        puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
        if (puVar28 == (uint *)0x0) {
          uVar40 = 0x14000;
        }
        else {
          uVar40 = (ulonglong)*puVar28;
        }
        if ((*(longlong *)(_DAT_1434c8648 + uVar40 * 8) == (longlong)iVar21) && (1 < iVar21)) {
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_14146391a;
          FUN_1400b4750((longlong)alStackX_8 + lVar27);
          goto LAB_14146391a;
        }
      }
      else {
LAB_14146391a:
        puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
      }
      if ((char)param_2[0x62] == '\0') {
        lVar29 = param_2[3];
        lVar32 = param_2[2];
        lVar6 = *param_2;
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146393d;
        iVar21 = FUN_1417a4070(lVar6,lVar32,lVar29,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463944;
        lVar29 = FUN_140685840();
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146394c;
        lVar32 = FUN_140685840();
        uVar42 = (uint)(*(int *)(lVar29 + 0x494) * iVar21) / *(uint *)(lVar32 + 0x498);
        puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
      }
      plVar35 = (longlong *)0x0;
      puStack_51f8 = (undefined1 *)((longlong)alStackX_8 + lVar27);
      uStack_51f0 = (undefined1 *)
                    CONCAT44(uVar39,*(undefined4 *)(&stack0xfffffffffffffff8 + lVar27));
      uStack_51e8 = CONCAT44(uStack_51e8._4_4_,uVar42);
      if (puVar28 == (uint *)0x0) {
        uVar40 = 0x14000;
      }
      else {
        uVar40 = (ulonglong)*puVar28;
      }
      plVar34 = plVar35;
      if ((_DAT_1434c8630 != 0) && ((uint)uVar40 < _DAT_1434c8660)) {
        plVar34 = *(longlong **)(_DAT_1434c8630 + uVar40 * 8);
      }
      if ((longlong *)*plVar34 == plVar30) {
        plVar35 = plVar30;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414639c0;
      plStack_51e0 = plVar35;
      FUN_14145f480(param_2);
      plVar34 = (longlong *)param_2[0x60];
      if ((plVar35 != (longlong *)0x0) && (plVar35 != plVar34)) {
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414639e1;
        plStack_51e0 = plVar34;
        FUN_14145f480(param_2);
        plVar34 = (longlong *)param_2[0x60];
      }
      uVar40 = 0;
      uVar39 = 0;
      do {
        plVar35 = param_2;
        if (uVar39 < 10) {
          plVar35 = param_2 + uVar40 * 9;
        }
        plVar30 = (longlong *)plVar35[6];
        if (plVar30 == (longlong *)0x0) break;
        pcVar4 = *(code **)(*plVar30 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463a14;
        cVar17 = (*pcVar4)(plVar30);
        if (cVar17 == '\0') break;
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463a32;
          EnterCriticalSection(0x142e9a720);
        }
        puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
        if (puVar28 == (uint *)0x0) {
          uVar33 = 0x14000;
        }
        else {
          uVar33 = (ulonglong)*puVar28;
        }
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= (uint)uVar33)) {
          puVar5 = (undefined8 *)0x0;
        }
        else {
          puVar5 = *(undefined8 **)(_DAT_1434c8630 + uVar33 * 8);
        }
        while (puVar5 != (undefined8 *)0x0) {
          if ((longlong *)*puVar5 == plVar30) {
            puVar7 = (undefined8 *)puVar5[1];
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463a83;
            FUN_140010dd0(0x1434c8620,puVar5,uVar33);
            puVar5 = puVar7;
          }
          else {
            puVar5 = (undefined8 *)puVar5[1];
          }
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463aa4;
          LeaveCriticalSection(0x142e9a720);
        }
        *(int *)(&stack0x00000000 + lVar27) =
             *(int *)(&stack0x00000000 + lVar27) - (int)plVar35[0xb];
        uVar39 = (int)uVar40 + 1;
        uVar40 = (ulonglong)uVar39;
      } while ((int)uVar39 < 10);
      uVar33 = 0;
      if (0 < (int)uVar40) {
        do {
          uVar39 = (uint)uVar33;
          plVar35 = param_2;
          if (uVar39 < 10) {
            plVar35 = param_2 + uVar33 * 9;
          }
          if ((longlong *)plVar35[6] == plVar34) {
            if (uVar39 != 0) {
              lVar32 = plVar35[6];
              lVar6 = plVar35[7];
              lVar8 = plVar35[8];
              lVar9 = plVar35[9];
              lVar10 = plVar35[10];
              lVar11 = plVar35[0xb];
              lVar12 = plVar35[0xc];
              lVar13 = plVar35[0xd];
              lVar29 = plVar35[0xe];
              while (0 < (int)uVar39) {
                uVar39 = (uint)uVar33;
                plVar35 = param_2;
                if (uVar39 - 1 < 10) {
                  plVar35 = param_2 + (ulonglong)(uVar39 - 1) * 9;
                }
                plVar34 = param_2;
                if (uVar39 < 10) {
                  plVar34 = param_2 + uVar33 * 9;
                }
                lVar14 = plVar35[7];
                plVar34[6] = plVar35[6];
                plVar34[7] = lVar14;
                lVar14 = plVar35[9];
                plVar34[8] = plVar35[8];
                plVar34[9] = lVar14;
                lVar14 = plVar35[0xb];
                plVar34[10] = plVar35[10];
                plVar34[0xb] = lVar14;
                lVar14 = plVar35[0xd];
                plVar34[0xc] = plVar35[0xc];
                plVar34[0xd] = lVar14;
                plVar34[0xe] = plVar35[0xe];
                uVar39 = uVar39 - 1;
                uVar33 = (ulonglong)uVar39;
              }
              param_2[6] = lVar32;
              param_2[7] = lVar6;
              param_2[8] = lVar8;
              param_2[9] = lVar9;
              param_2[10] = lVar10;
              param_2[0xb] = lVar11;
              param_2[0xc] = lVar12;
              param_2[0xd] = lVar13;
              param_2[0xe] = lVar29;
            }
            break;
          }
          uVar33 = (ulonglong)(uVar39 + 1);
        } while ((int)(uVar39 + 1) < (int)uVar40);
      }
      puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
      if ((puVar28 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141463bb6:
        plVar35 = (longlong *)0x0;
      }
      else {
        uVar39 = *puVar28;
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar39)) goto LAB_141463bb6;
        plVar35 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar39 * 8);
      }
      if (plVar35 != (longlong *)0x0) {
        lVar29 = *(longlong *)((longlong)&lStackX_20 + lVar27);
        do {
          lVar32 = *plVar35;
          plVar34 = (longlong *)plVar35[1];
          if (lVar32 == lVar29) {
LAB_141463c53:
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463c69;
              EnterCriticalSection(0x142e9a720);
            }
            puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
            if (puVar36 == (undefined4 *)0x0) {
              uVar20 = 0x14000;
            }
            else {
              uVar20 = *puVar36;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463c8a;
            FUN_140010dd0(0x1434c8620,plVar35,uVar20);
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463ca0;
              LeaveCriticalSection(0x142e9a720);
            }
          }
          else {
            if (*(longlong **)(lVar32 + 0x10) != (longlong *)0x0) {
              pcVar4 = *(code **)(**(longlong **)(lVar32 + 0x10) + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463bee;
              cVar17 = (*pcVar4)();
              if ((cVar17 != '\0') && (*(char *)(*(longlong *)(lVar32 + 0x10) + 8) == '\x01'))
              goto LAB_141463c53;
            }
            if (*(longlong **)(lVar32 + 0x10) != (longlong *)0x0) {
              pcVar4 = *(code **)(**(longlong **)(lVar32 + 0x10) + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463c0b;
              cVar17 = (*pcVar4)();
              if ((cVar17 != '\0') && (*(char *)(*(longlong *)(lVar32 + 0x10) + 8) == '\x02'))
              goto LAB_141463c53;
            }
            if (*(longlong **)(lVar32 + 0x10) != (longlong *)0x0) {
              pcVar4 = *(code **)(**(longlong **)(lVar32 + 0x10) + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463c28;
              cVar17 = (*pcVar4)();
              if ((cVar17 != '\0') && (*(char *)(*(longlong *)(lVar32 + 0x10) + 8) == '\x03'))
              goto LAB_141463c53;
            }
            if (*(longlong **)(lVar32 + 0x10) != (longlong *)0x0) {
              pcVar4 = *(code **)(**(longlong **)(lVar32 + 0x10) + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463c45;
              cVar17 = (*pcVar4)();
              if ((cVar17 != '\0') && (*(char *)(*(longlong *)(lVar32 + 0x10) + 8) == '\b'))
              goto LAB_141463c53;
            }
          }
          plVar35 = plVar34;
        } while (plVar34 != (longlong *)0x0);
        param_2 = *(longlong **)(&stack0x00000038 + lVar27);
      }
      uVar40 = 0;
      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar27) = 0;
      while( true ) {
        puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
        if (puVar28 == (uint *)0x0) {
          uVar33 = 0x14000;
        }
        else {
          uVar33 = (ulonglong)*puVar28;
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar33 * 8) == 0) break;
        plVar35 = param_2;
        if ((uint)uVar40 < 10) {
          plVar35 = param_2 + uVar40 * 9;
        }
        if ((longlong *)plVar35[6] == (longlong *)0x0) break;
        pcVar4 = *(code **)(*(longlong *)plVar35[6] + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463cfe;
        cVar17 = (*pcVar4)();
        if ((cVar17 == '\0') || ((longlong *)plVar35[9] == (longlong *)0x0)) break;
        pcVar4 = *(code **)(*(longlong *)plVar35[9] + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463d19;
        cVar17 = (*pcVar4)();
        if ((cVar17 == '\0') || ((int)plVar35[0xb] < 1)) break;
        bVar44 = *(char *)(plVar35[9] + 0x10) + 0xc;
        bVar18 = *(char *)(plVar35[9] + 0x10) + 0xb;
        (&stack0xfffffffffffffffc)[lVar27] = bVar18;
        if (bVar18 < 0x96) {
          if (0x96 < (ulonglong)bVar44) {
LAB_141464aad:
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464ab2;
            FUN_140584f70();
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
          uVar31 = *(undefined8 *)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)bVar44 * 8);
        }
        else {
          uVar31 = 0;
        }
        lVar29 = plVar35[6];
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463d78;
        bVar18 = FUN_141790db0(lVar29,uVar31,0,0);
        lVar29 = 0;
        puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
        if ((puVar28 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141463dad:
          plVar34 = (longlong *)0x0;
        }
        else {
          uVar39 = *puVar28;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar39)) goto LAB_141463dad;
          plVar34 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar39 * 8);
        }
        if (plVar34 != (longlong *)0x0) {
          do {
            lVar32 = *plVar34;
            if ((byte)(&stack0xfffffffffffffffc)[lVar27] < 0x96) {
              if (0x96 < (ulonglong)bVar44) {
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464ab8;
                FUN_140584f70();
                pcVar4 = (code *)swi(3);
                (*pcVar4)();
                return;
              }
              uVar31 = *(undefined8 *)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)bVar44 * 8);
            }
            else {
              uVar31 = 0;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463dfb;
            bVar19 = FUN_141790db0(lVar32,uVar31,0,0);
            if (bVar19 <= bVar18) {
              lVar32 = lVar29;
            }
            lVar29 = lVar32;
            plVar34 = (longlong *)plVar34[1];
            if (bVar19 <= bVar18) {
              bVar19 = bVar18;
            }
            bVar18 = bVar19;
          } while (plVar34 != (longlong *)0x0);
          if (lVar29 != 0) {
            if (plVar35[7] == 0) {
              plVar35[7] = lVar29;
            }
            else {
              plVar35[8] = lVar29;
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463e47;
              EnterCriticalSection(0x142e9a720);
            }
            puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
            if (puVar28 == (uint *)0x0) {
              uVar40 = 0x14000;
            }
            else {
              uVar40 = (ulonglong)*puVar28;
            }
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= (uint)uVar40)) {
              plVar35 = (longlong *)0x0;
            }
            else {
              plVar35 = *(longlong **)(_DAT_1434c8630 + uVar40 * 8);
            }
            while (plVar35 != (longlong *)0x0) {
              if (*plVar35 == lVar29) {
                plVar34 = (longlong *)plVar35[1];
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463e9b;
                FUN_140010dd0(0x1434c8620,plVar35);
                plVar35 = plVar34;
              }
              else {
                plVar35 = (longlong *)plVar35[1];
              }
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463ebc;
              LeaveCriticalSection(0x142e9a720);
            }
          }
        }
        uVar39 = *(int *)(&stack0xfffffffffffffff8 + lVar27) + 1;
        uVar40 = (ulonglong)uVar39;
        *(uint *)(&stack0xfffffffffffffff8 + lVar27) = uVar39;
        if (9 < uVar39) break;
      }
      *(undefined8 *)((longlong)&lStackX_20 + lVar27) = 2;
      do {
        uVar40 = 0;
        while( true ) {
          puVar28 = *(uint **)((longlong)alStackX_8 + lVar27 + 8);
          if (puVar28 == (uint *)0x0) {
            uVar33 = 0x14000;
          }
          else {
            uVar33 = (ulonglong)*puVar28;
          }
          if (*(longlong *)(_DAT_1434c8630 + uVar33 * 8) == 0) break;
          plVar35 = param_2;
          if ((uint)uVar40 < 10) {
            plVar35 = param_2 + uVar40 * 9;
          }
          if ((longlong *)plVar35[6] == (longlong *)0x0) break;
          pcVar4 = *(code **)(*(longlong *)plVar35[6] + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463f2f;
          cVar17 = (*pcVar4)();
          if ((cVar17 == '\0') || ((longlong *)plVar35[9] == (longlong *)0x0)) break;
          pcVar4 = *(code **)(*(longlong *)plVar35[9] + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463f42;
          cVar17 = (*pcVar4)();
          if ((cVar17 == '\0') || ((int)plVar35[0xb] < 1)) break;
          if (plVar35[8] == 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141463f61;
            FUN_14145fb10(plVar35 + 6,(longlong)alStackX_8 + lVar27);
          }
          uVar39 = (uint)uVar40 + 1;
          uVar40 = (ulonglong)uVar39;
          if (9 < uVar39) break;
        }
        plVar35 = (longlong *)((longlong)&lStackX_20 + lVar27);
        *plVar35 = *plVar35 + -1;
      } while (*plVar35 != 0);
      uVar40 = 0;
      iVar21 = *(int *)(&stack0x00000000 + lVar27);
      while (iVar21 != 0) {
        plVar35 = param_2;
        if ((uint)uVar40 < 10) {
          plVar35 = param_2 + uVar40 * 9;
        }
        plVar34 = plVar35 + 6;
        if ((longlong *)*plVar34 == (longlong *)0x0) break;
        pcVar4 = *(code **)(*(longlong *)*plVar34 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463fb3;
        cVar17 = (*pcVar4)();
        if ((cVar17 == '\0') || ((longlong *)plVar35[9] == (longlong *)0x0)) break;
        pcVar4 = *(code **)(*(longlong *)plVar35[9] + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463fce;
        cVar17 = (*pcVar4)();
        if ((cVar17 == '\0') || (iVar25 = (int)plVar35[0xb], iVar25 < 1)) break;
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141463feb;
        iVar22 = FUN_14189dfc0(plVar34);
        if (iVar25 < iVar22) {
          if (iVar21 < 1) {
            iVar22 = (int)plVar35[0xb];
            iVar24 = iVar21;
            if (iVar22 < -iVar21) {
              iVar24 = -iVar22;
            }
            uVar23 = iVar24 + iVar22;
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464040;
            lVar29 = FUN_140685840();
            uVar39 = *(uint *)(lVar29 + 0x468);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146404e;
            uVar42 = FUN_14189dfc0(plVar34);
            if (((int)uVar39 <= (int)uVar23) && (uVar39 = uVar23, (int)uVar42 < (int)uVar23)) {
              uVar39 = uVar42;
            }
          }
          else {
            uVar42 = (int)plVar35[0xb] + iVar21;
            if (999999 < uVar42) {
              uVar42 = 999999;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146400d;
            lVar29 = FUN_140685840();
            uVar39 = *(uint *)(lVar29 + 0x468);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146401b;
            uVar23 = FUN_14189dfc0(plVar34);
            if (((int)uVar39 <= (int)uVar42) && (uVar39 = uVar42, (int)uVar23 < (int)uVar42)) {
              uVar39 = uVar23;
            }
          }
          *(uint *)(plVar35 + 0xb) = uVar39;
          iVar21 = iVar21 - (uVar39 - iVar25);
        }
        uVar39 = (uint)uVar40 + 1;
        uVar40 = (ulonglong)uVar39;
        if (9 < uVar39) break;
      }
      fVar16 = _DAT_1427aace8;
      fVar15 = _DAT_1427aa48c;
      plVar34 = (longlong *)0x0;
      *(undefined8 *)((longlong)&lStackX_20 + lVar27) = 0;
      *(undefined4 *)(&stack0x00000000 + lVar27) = 0;
      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar27) = 0x687c2d;
      *(undefined4 *)(&stack0xfffffffffffffffc + lVar27) = 0;
      plVar35 = plVar34;
      while( true ) {
        uVar40 = 0;
        if ((longlong *)param_2[(longlong)plVar34 * 9 + 6] == (longlong *)0x0) break;
        pcVar4 = *(code **)(*(longlong *)param_2[(longlong)plVar34 * 9 + 6] + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414640c4;
        cVar17 = (*pcVar4)();
        if ((cVar17 == '\0') || ((longlong *)param_2[(longlong)plVar34 * 9 + 9] == (longlong *)0x0))
        break;
        pcVar4 = *(code **)(*(longlong *)param_2[(longlong)plVar34 * 9 + 9] + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414640df;
        cVar17 = (*pcVar4)();
        if ((cVar17 == '\0') || ((int)param_2[(longlong)plVar34 * 9 + 0xb] < 1)) break;
        do {
          if ((uint)uVar40 < 2) {
            plVar30 = (longlong *)param_2[(longlong)plVar34 * 9 + uVar40 + 7];
          }
          else {
            plVar30 = (longlong *)param_2[(longlong)plVar34 * 9 + 6];
          }
          if (plVar30 != (longlong *)0x0) {
            pcVar4 = *(code **)(*plVar30 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146411b;
            cVar17 = (*pcVar4)(plVar30);
            if ((cVar17 != '\0') && (plVar30 != (longlong *)param_2[0x60])) {
              plVar35 = (longlong *)plVar30[2];
              if (plVar35 == (longlong *)0x0) {
LAB_14146415a:
                bVar18 = *(byte *)((longlong)plVar30 + 0x119);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464167;
                lVar29 = FUN_140685840();
                iVar21 = *(int *)(lVar29 + 0x2d90);
                bVar44 = *(byte *)((longlong)plVar30 + 0xac);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414641af;
                iVar25 = FUN_141795f20(plVar30,3,0,0);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414641be;
                iVar22 = FUN_14175c360(plVar30,3,0);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414641ca;
                iVar24 = FUN_14175c6a0(plVar30,3);
                iVar21 = iVar24 + iVar22 + iVar25 +
                         (int)((float)bVar44 * (fVar16 - (float)iVar21 * (float)bVar18) * fVar15);
                if (iVar21 < 2) {
                  iVar21 = 1;
                }
                if ((longlong *)plVar30[0x1e] == (longlong *)0x0) {
LAB_141464204:
                  bVar18 = 0;
                }
                else {
                  pcVar4 = *(code **)(*(longlong *)plVar30[0x1e] + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414641f3;
                  cVar17 = (*pcVar4)();
                  if (cVar17 == '\0') goto LAB_141464204;
                  bVar18 = *(byte *)(plVar30[0x1e] + 8);
                }
                bVar44 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
                sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
                uVar2 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
                iVar25 = *(int *)(&stack0xfffffffffffffff8 + lVar27);
                uVar3 = *(ushort *)(plVar30 + 1);
                plVar35 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
                if (plVar35 == (longlong *)0x0) {
LAB_141464271:
                  uVar39 = 0;
                }
                else {
                  pcVar4 = *(code **)(*plVar35 + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464265;
                  cVar17 = (*pcVar4)(plVar35);
                  if (cVar17 == '\0') goto LAB_141464271;
                  uVar39 = (uint)*(ushort *)(plVar35 + 1);
                }
                uVar39 = (uint)uVar3 +
                         (uint)uVar2 + iVar25 + (uint)(ushort)((bVar44 - 1) + sVar1 * 0xc) + uVar39;
                uVar42 = (uVar39 & 0xf) + 1;
                uVar33 = (ulonglong)uVar42;
                if (uVar42 != 0) {
                  do {
                    uVar39 = uVar39 * 0x693d4b5 + 0xd6faaf49;
                    uVar39 = uVar39 * 0x10000 | uVar39 >> 0x10;
                    uVar33 = uVar33 - 1;
                  } while (uVar33 != 0);
                }
                uVar39 = uVar39 * 0x41c64e6d + 0x3039;
                uVar39 = iVar21 * 10000 + (uint)bVar18 * 100 +
                         (uVar39 * 0x10000 & 0x7fffffff | uVar39 >> 0x10) % 100;
                *(int *)(&stack0xfffffffffffffff8 + lVar27) =
                     *(int *)(&stack0xfffffffffffffff8 + lVar27) + 1;
              }
              else {
                pcVar4 = *(code **)(*plVar35 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464142;
                cVar17 = (*pcVar4)(plVar35);
                if ((cVar17 == '\0') || (2 < (byte)((char)plVar35[1] - 4U))) goto LAB_14146415a;
                uVar39 = 0xffffffff;
              }
              if (*(uint *)(&stack0x00000000 + lVar27) < uVar39) {
                *(uint *)(&stack0x00000000 + lVar27) = uVar39;
                *(longlong **)((longlong)&lStackX_20 + lVar27) = plVar30;
                plVar35 = plVar30;
              }
              else {
                plVar35 = *(longlong **)((longlong)&lStackX_20 + lVar27);
              }
            }
          }
          uVar39 = (uint)uVar40 + 1;
          uVar40 = (ulonglong)uVar39;
        } while (uVar39 < 3);
        uVar39 = *(int *)(&stack0xfffffffffffffffc + lVar27) + 1;
        plVar34 = (longlong *)(ulonglong)uVar39;
        *(uint *)(&stack0xfffffffffffffffc + lVar27) = uVar39;
        if (9 < uVar39) break;
      }
      uVar40 = 0;
      if ((longlong *)param_2[0x60] != (longlong *)0x0) {
        pcVar4 = *(code **)(*(longlong *)param_2[0x60] + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464309;
        cVar17 = (*pcVar4)();
        if ((cVar17 != '\0') && (plVar35 == (longlong *)param_2[0x60])) {
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141464320;
          FUN_14189d6e0(param_2,0);
        }
      }
      param_2[0x61] = (longlong)plVar35;
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146432f;
      uVar39 = FUN_14189deb0(param_2);
      if ((longlong *)param_2[1] == (longlong *)0x0) {
LAB_141464345:
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146434d;
        lVar29 = FUN_14189de40(param_2);
        iVar21 = 0;
        if (lVar29 != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_14146435e;
          iVar21 = FUN_14194cce0(lVar29);
        }
        if (iVar21 <= (int)uVar39) {
          uVar39 = uVar39 - iVar21;
        }
        uVar42 = uVar39 - iVar21;
        if ((int)uVar39 < iVar21) {
          uVar42 = uVar39;
        }
      }
      else {
        pcVar4 = *(code **)(*(longlong *)param_2[1] + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464341;
        cVar17 = (*pcVar4)();
        uVar42 = uVar39;
        if (cVar17 == '\0') goto LAB_141464345;
      }
      iVar21 = (int)param_2[4];
      if (iVar21 == 1) {
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146438b;
        plVar35 = (longlong *)FUN_14189bab0(param_2);
        if (plVar35 != (longlong *)0x0) {
          pcVar4 = *(code **)(*plVar35 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146439d;
          cVar17 = (*pcVar4)(plVar35);
          if (cVar17 != '\0') {
            iVar21 = (int)param_2[4];
            goto LAB_1414643a9;
          }
        }
      }
      else {
LAB_1414643a9:
        if (1 < iVar21 - 1U) {
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414643b5;
          lVar29 = FUN_140685840();
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414643bd;
          lVar32 = FUN_140685840();
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414643c8;
          iVar21 = FUN_14189d160(param_2);
          if (*(int *)((longlong)auStackX_18 + lVar27) <
              (iVar21 * *(int *)(lVar29 + 0x48c)) / *(int *)(lVar32 + 0x490) +
              *(int *)(&stack0x00000028 + lVar27)) goto LAB_1414645ee;
        }
        *(undefined4 *)(&stack0x00000000 + lVar27) = 0;
        if ((longlong *)param_2[1] == (longlong *)0x0) {
LAB_141464406:
          lVar29 = *param_2;
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141464410;
          iVar21 = FUN_1417a4360(lVar29,0);
        }
        else {
          pcVar4 = *(code **)(*(longlong *)param_2[1] + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414643f7;
          cVar17 = (*pcVar4)();
          if (cVar17 == '\0') goto LAB_141464406;
          lVar29 = param_2[1];
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464404;
          iVar21 = FUN_1417a44d0(lVar29);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464417;
        lVar29 = FUN_140685840();
        iVar21 = *(int *)(lVar29 + 0x49c) * iVar21;
        iVar25 = 0;
        if (iVar21 < 1) {
          iVar25 = iVar21;
        }
        *(int *)((longlong)&lStackX_20 + lVar27) = iVar25;
        puStack_51f8 = (undefined1 *)0x0;
        uStack_51f0 = (undefined1 *)0x0;
        uStack_51e8 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146443f;
        uVar31 = FUN_14189de40(param_2);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146444b;
        FUN_141465870(&puStack_51f8,uVar31);
        *(undefined4 *)(&stack0xfffffffffffffff8 + lVar27) = 0;
        puVar38 = uStack_51f0;
        puVar46 = puStack_51f8;
        while ((longlong *)param_2[uVar40 * 9 + 6] != (longlong *)0x0) {
          pcVar4 = *(code **)(*(longlong *)param_2[uVar40 * 9 + 6] + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146447e;
          cVar17 = (*pcVar4)();
          if ((cVar17 == '\0') || ((longlong *)param_2[uVar40 * 9 + 9] == (longlong *)0x0)) break;
          pcVar4 = *(code **)(*(longlong *)param_2[uVar40 * 9 + 9] + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464499;
          cVar17 = (*pcVar4)();
          if ((cVar17 == '\0') || ((int)param_2[uVar40 * 9 + 0xb] < 1)) break;
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414644ba;
          cVar17 = FUN_1414601f0(param_2 + uVar40 * 9 + 6,(longlong)&stack0x00000000 + lVar27);
          (&stack0xfffffffffffffffc)[lVar27] = cVar17;
          puVar41 = puVar38;
          if (puVar38 != puVar46) {
            do {
              iVar21 = 0;
              plVar35 = *(longlong **)(puVar38 + -8);
              if ((char)plVar35[2] == cVar17) {
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414644e6;
                uVar31 = FUN_14189de40(param_2);
                pcVar4 = *(code **)(*plVar35 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414644f2;
                cVar17 = (*pcVar4)(plVar35);
                if (cVar17 != '\0') {
                  bVar18 = *(byte *)((longlong)plVar35 + 0x11);
                  *(undefined4 *)(&stack0x00000038 + lVar27) = 0;
                  *(uint *)(&stack0x0000003c + lVar27) = (uint)*(byte *)(plVar35 + 2);
                  *(undefined4 *)(&stack0x00000040 + lVar27) = 1;
                  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464525;
                  iVar25 = FUN_141772510(uVar31);
                  if (-1 < 100 - iVar25) {
                    iVar21 = 100 - iVar25;
                  }
                  iVar21 = (int)(longlong)(((float)iVar21 / fVar16) * (float)bVar18);
                }
                lVar29 = param_2[uVar40 * 9 + 0xb];
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146454e;
                lVar32 = FUN_140685840();
                iVar25 = *(int *)(lVar32 + 0x520);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464567;
                dVar47 = (double)func_0x000141261a10((double)((int)lVar29 / iVar25),
                                                     (longlong)(int)lVar29 % (longlong)iVar25 &
                                                     0xffffffff);
                iVar21 = iVar21 * (int)(longlong)dVar47;
                iVar25 = *(int *)((longlong)&lStackX_20 + lVar27) + uVar42;
                if ((((-1 < iVar25) || (iVar21 == 0)) && ((iVar21 == 0 || (iVar21 < iVar25)))) &&
                   (iVar21 * 100 + (uint)*(byte *)(plVar35 + 1) < 0x80000000)) {
                  param_2[uVar40 * 9 + 9] = (longlong)plVar35;
                  uVar42 = uVar42 - iVar21;
                  puVar41 = uStack_51f0;
                  puVar46 = puStack_51f8;
                  break;
                }
                cVar17 = (&stack0xfffffffffffffffc)[lVar27];
              }
              puVar38 = puVar38 + -8;
              puVar41 = uStack_51f0;
              puVar46 = puStack_51f8;
            } while (puVar38 != puStack_51f8);
          }
          uVar39 = *(int *)(&stack0xfffffffffffffff8 + lVar27) + 1;
          uVar40 = (ulonglong)uVar39;
          *(uint *)(&stack0xfffffffffffffff8 + lVar27) = uVar39;
          puVar38 = puVar41;
          if (9 < uVar39) break;
        }
        if (puVar46 != (undefined1 *)0x0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414645e0;
          lVar29 = FUN_140014ed0();
          plVar35 = *(longlong **)(lVar29 + 0x28);
          pcVar4 = *(code **)(*plVar35 + 0x58);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414645ed;
          (*pcVar4)(plVar35,puVar46);
        }
      }
LAB_1414645ee:
      uVar40 = 0;
      if ((int)param_2[4] == 1) {
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414645fd;
        plVar35 = (longlong *)FUN_14189bab0(param_2);
        if (plVar35 != (longlong *)0x0) {
          pcVar4 = *(code **)(*plVar35 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146460f;
          cVar17 = (*pcVar4)(plVar35);
          if (cVar17 != '\0') goto LAB_141464617;
        }
      }
      else {
LAB_141464617:
        if ((int)param_2[4] - 1U < 2) {
          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar27) = 0;
          while( true ) {
            uVar39 = 0;
            plVar35 = param_2;
            if ((uint)uVar40 < 10) {
              plVar35 = param_2 + uVar40 * 9;
            }
            if ((longlong *)plVar35[6] == (longlong *)0x0) break;
            pcVar4 = *(code **)(*(longlong *)plVar35[6] + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464655;
            cVar17 = (*pcVar4)();
            if ((cVar17 == '\0') || ((longlong *)plVar35[9] == (longlong *)0x0)) break;
            pcVar4 = *(code **)(*(longlong *)plVar35[9] + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464670;
            cVar17 = (*pcVar4)();
            if ((cVar17 == '\0') || ((int)plVar35[0xb] < 1)) break;
            plVar34 = (longlong *)0x0;
            uVar23 = 0x14;
            do {
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464698;
              lVar29 = FUN_14189de40(param_2);
              if ((((byte)((char)uVar23 - 1U) < 0x14) && ((ulonglong)(uVar23 & 0xff) - 1 < 0x20)) &&
                 ((*(ushort *)(lVar29 + 0x1e8) & 1 << ((char)uVar23 - 1U & 0x1f)) != 0)) {
                if (0x14 < (ulonglong)(uVar23 & 0xff)) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464aac;
                  FUN_140584f70();
                  goto LAB_141464aad;
                }
                plVar30 = *(longlong **)(_DAT_142e98bc8 + 0x588e48 + (ulonglong)(uVar23 & 0xff) * 8)
                ;
                if (plVar30 != (longlong *)0x0) {
                  pcVar4 = *(code **)(*plVar30 + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414646ee;
                  cVar17 = (*pcVar4)(plVar30);
                  if (cVar17 != '\0') {
                    *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414646fa;
                    uVar31 = FUN_14189de40(param_2);
                    *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146470a;
                    uVar26 = FUN_1417bb7d0(uVar31,0,plVar30,0);
                    if ((uVar26 <= uVar42) && (uVar39 <= uVar26)) {
                      plVar34 = plVar30;
                      uVar39 = uVar26;
                    }
                  }
                }
              }
              uVar23 = uVar23 - 1;
            } while (uVar23 != 0);
            if (plVar34 == (longlong *)0x0) break;
            pcVar4 = *(code **)(*plVar34 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464731;
            cVar17 = (*pcVar4)(plVar34);
            if (cVar17 == '\0') break;
            plVar35[10] = (longlong)plVar34;
            uVar42 = uVar42 - uVar39;
            uVar39 = *(int *)(&stack0xfffffffffffffff8 + lVar27) + 1;
            uVar40 = (ulonglong)uVar39;
            *(uint *)(&stack0xfffffffffffffff8 + lVar27) = uVar39;
            if (9 < uVar39) break;
          }
        }
      }
      if ((int)param_2[4] == 1) {
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464761;
        plVar35 = (longlong *)FUN_14189bab0(param_2);
        if (plVar35 != (longlong *)0x0) {
          pcVar4 = *(code **)(*plVar35 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464773;
          cVar17 = (*pcVar4)(plVar35);
          if (cVar17 != '\0') goto LAB_14146477b;
        }
      }
      else {
LAB_14146477b:
        if (1 < (int)param_2[4] - 1U) {
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146478b;
          lVar29 = FUN_140685840();
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464793;
          lVar32 = FUN_140685840();
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146479e;
          iVar21 = FUN_14189d160(param_2);
          if (*(int *)((longlong)auStackX_18 + lVar27) <
              (iVar21 * *(int *)(lVar29 + 0x48c)) / *(int *)(lVar32 + 0x490) +
              *(int *)(&stack0x00000028 + lVar27)) goto LAB_1414648d2;
        }
        lVar29 = _DAT_142e98bc8;
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414647c9;
        uVar31 = FUN_14189c840(param_2);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414647d8;
        lVar29 = FUN_141d5cf40(lVar29 + 0x1edea0,uVar31);
        if ((lVar29 != 0) && (*(short *)(lVar29 + 0x20) != 0)) {
          uVar40 = 0;
          while ((longlong *)param_2[uVar40 * 9 + 6] != (longlong *)0x0) {
            pcVar4 = *(code **)(*(longlong *)param_2[uVar40 * 9 + 6] + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464815;
            cVar17 = (*pcVar4)();
            if ((cVar17 == '\0') || ((longlong *)param_2[uVar40 * 9 + 9] == (longlong *)0x0)) break;
            pcVar4 = *(code **)(*(longlong *)param_2[uVar40 * 9 + 9] + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464830;
            cVar17 = (*pcVar4)();
            if ((cVar17 == '\0') || ((int)param_2[uVar40 * 9 + 0xb] < 1)) break;
            uVar39 = 7;
            do {
              *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x14146484f;
              lVar29 = FUN_14189de40(param_2);
              if ((((byte)((char)uVar39 - 1U) < 7) && ((ulonglong)(uVar39 & 0xff) - 1 < 0x20)) &&
                 ((*(ushort *)(lVar29 + 0x1f0) & 1 << ((char)uVar39 - 1U & 0x1f)) != 0)) {
                lVar29 = *(longlong *)(_DAT_142e98bc8 + 0x583cc0 + (ulonglong)(uVar39 & 0xff) * 8);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464895;
                uVar31 = FUN_14189de40(param_2);
                *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414648a5;
                uVar23 = FUN_1417bb7d0(uVar31,0,0,lVar29);
                if (uVar23 < uVar42) {
                  param_2[uVar40 * 9 + 0xc] = lVar29;
                  uVar42 = uVar42 - uVar23;
                  goto LAB_1414648b5;
                }
              }
              uVar39 = uVar39 - 1;
            } while (uVar39 != 0);
            lVar29 = param_2[uVar40 * 9 + 0xc];
LAB_1414648b5:
            if ((lVar29 == *(longlong *)(_DAT_142e98bc8 + 0x583cc8)) ||
               (uVar39 = (int)uVar40 + 1, uVar40 = (ulonglong)uVar39, 9 < uVar39)) break;
          }
        }
      }
LAB_1414648d2:
      *(undefined **)((longlong)alStackX_8 + lVar27) = &UNK_142578a30;
      puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
      if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464908;
          EnterCriticalSection(0x142e9a720);
          puVar36 = *(undefined4 **)((longlong)alStackX_8 + lVar27 + 8);
        }
        if (puVar36 == (undefined4 *)0x0) {
          uVar20 = 0x14000;
        }
        else {
          uVar20 = *puVar36;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464930;
        FUN_140015010(0x1434c8620,uVar20);
        uVar31 = *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464941;
        FUN_140015180(0x1434c8668,uVar31);
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141464957;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      *(undefined8 *)((longlong)alStackX_8 + lVar27 + 8) = 0;
      puVar5 = *(undefined8 **)(&stack0x00000030 + lVar27);
      *puVar5 = &UNK_1425af5d8;
      puVar36 = (undefined4 *)puVar5[1];
      if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464998;
          EnterCriticalSection(0x142e9a720);
          puVar36 = (undefined4 *)puVar5[1];
        }
        if (puVar36 == (undefined4 *)0x0) {
          uVar20 = 0x14000;
        }
        else {
          uVar20 = *puVar36;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414649b8;
        FUN_140015010(0x1434c8620,uVar20);
        uVar31 = puVar5[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x1414649c8;
        FUN_140015180(0x1434c8668,uVar31);
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_1414649de;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puVar5[1] = 0;
      goto LAB_141464a73;
    }
  }
  *param_1 = &UNK_1425af5d8;
  puVar36 = (undefined4 *)param_1[1];
  if ((puVar36 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464a20;
      EnterCriticalSection(0x142e9a720);
      puVar36 = (undefined4 *)param_1[1];
    }
    if (puVar36 == (undefined4 *)0x0) {
      uVar20 = 0x14000;
    }
    else {
      uVar20 = *puVar36;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464a41;
    FUN_140015010(0x1434c8620,uVar20);
    uVar31 = param_1[1];
    *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464a52;
    FUN_140015180(0x1434c8668,uVar31);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar27) = &LAB_141464a68;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  param_1[1] = 0;
LAB_141464a73:
  *(undefined8 *)((longlong)&uStack_40 + lVar27) = 0x141464a82;
  FUN_1412286e0(uStack_68 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar27));
  return;
}

