
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141458380(undefined8 param_1,longlong *param_2,longlong param_3,int *param_4)

{
  int iVar1;
  uint *puVar2;
  longlong lVar3;
  code *pcVar4;
  undefined8 *puVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  longlong lVar10;
  ulonglong uVar11;
  longlong *plVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  longlong *plVar15;
  longlong lVar16;
  undefined4 *puVar17;
  longlong *plVar18;
  byte bVar19;
  undefined8 unaff_RBX;
  uint uVar20;
  int iVar21;
  undefined4 uVar22;
  int aiStackX_8 [2];
  undefined8 auStackX_10 [2];
  int aiStackX_20 [2];
  int iStack_145a8;
  undefined1 auStack_14590 [8];
  int iStack_14588;
  undefined8 uStack_14580;
  undefined1 auStack_14578 [20800];
  undefined4 uStack_f438;
  uint uStack_f434;
  undefined1 auStack_f430 [20800];
  undefined4 uStack_a2f0;
  uint uStack_a2ec;
  undefined1 auStack_a2e8 [20800];
  undefined4 uStack_51a8;
  undefined4 uStack_51a4;
  undefined1 auStack_51a0 [20800];
  undefined8 uStack_60;
  longlong lStack_58;
  ulonglong uStack_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x14145839e;
  lVar10 = FUN_141229490();
  lVar10 = -lVar10;
  uStack_14580 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000145f8 + lVar10) = unaff_RBX;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar10);
  *(longlong *)(&stack0x00000038 + lVar10) = param_3;
  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414583db;
  cVar7 = FUN_141339a40(7);
  if (cVar7 == '\0') {
    *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414583eb;
    cVar7 = FUN_1417a55c0(param_2);
    lVar3 = _DAT_1434c8630;
    if ((cVar7 == '\0') &&
       (((*(char *)((longlong)param_2 + 0x109) != '\0' ||
         (*(char *)((longlong)param_2 + 0x10a) != '\0')) ||
        (*(char *)((longlong)param_2 + 0x10b) != '\0')))) {
      puVar2 = *(uint **)(param_3 + 8);
      if (puVar2 == (uint *)0x0) {
        uVar11 = 0x14000;
      }
      else {
        uVar11 = (ulonglong)*puVar2;
      }
      if (*(longlong *)(_DAT_1434c8630 + uVar11 * 8) != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145844b;
        FUN_14124e4c0(auStack_14578,0,0x5140);
        *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145845f;
        FUN_14124e4c0(auStack_f430,0,0x5140);
        *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458473;
        FUN_14124e4c0(auStack_a2e8,0,0x5140);
        *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458487;
        FUN_14124e4c0(auStack_51a0,0,0x5140);
        plVar12 = (longlong *)0x0;
        uStack_60 = 0;
        uStack_f434 = 1;
        uStack_f438 = 0;
        uStack_a2ec = 1;
        uStack_a2f0 = 0;
        uStack_51a4 = 1;
        uStack_51a8 = 1;
        lStack_58 = param_3;
        if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((lVar3 != 0) && (*puVar2 < _DAT_1434c8660)) {
            plVar12 = *(longlong **)(lVar3 + (ulonglong)*puVar2 * 8);
          }
        }
        for (; plVar12 != (longlong *)0x0; plVar12 = (longlong *)plVar12[1]) {
          lVar3 = *plVar12;
          if (*(longlong **)(lVar3 + 0xf0) == (longlong *)0x0) {
LAB_141458526:
            bVar19 = 0;
          }
          else {
            pcVar4 = *(code **)(**(longlong **)(lVar3 + 0xf0) + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458515;
            cVar7 = (*pcVar4)();
            if (cVar7 == '\0') goto LAB_141458526;
            bVar19 = *(byte *)(*(longlong *)(lVar3 + 0xf0) + 8);
          }
          *(uint *)(auStack_14578 + (ulonglong)*(ushort *)(lVar3 + 8) * 4 + -4) = (uint)bVar19;
          *(uint *)(auStack_f430 + (ulonglong)*(ushort *)(lVar3 + 8) * 4 + -4) =
               (uint)*(byte *)(*(longlong *)(lVar3 + 0x10) + 8);
          *(uint *)(auStack_a2e8 + (ulonglong)*(ushort *)(lVar3 + 8) * 4 + -4) =
               (uint)*(ushort *)(lVar3 + 8);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145856c;
        FUN_1400ea3b0(auStack_14578);
        lVar3 = param_2[0x13];
        *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145857e;
        plVar12 = (longlong *)FUN_141461060(param_3,lVar3,param_4);
        if (plVar12 != (longlong *)0x0) {
          pcVar4 = *(code **)(*plVar12 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458593;
          cVar7 = (*pcVar4)(plVar12);
          if (cVar7 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414585a8;
            iVar8 = FUN_1417a6430(param_2,&stack0x00000028 + lVar10);
            if (iVar8 != 0) {
              lVar3 = param_2[0x12];
              *(undefined **)((longlong)auStackX_10 + lVar10) = &UNK_14258bfe8;
              *(undefined8 *)((longlong)auStackX_10 + lVar10 + 8) = 0;
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_40 + lVar10) = &LAB_1414585e6;
                EnterCriticalSection(0x142e9a720);
              }
              if (_DAT_1434c86a0 == _DAT_1434c8698) {
                *(undefined8 *)((longlong)auStackX_10 + lVar10 + 8) = 0;
              }
              else {
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145860d;
                uVar13 = FUN_140011170(0x1434c8668);
                *(undefined8 *)((longlong)auStackX_10 + lVar10 + 8) = uVar13;
              }
              if (_DAT_142e9a6ec != 0) {
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458628;
                LeaveCriticalSection(0x142e9a720);
              }
              pcVar4 = *(code **)(*param_2 + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458632;
              cVar7 = (*pcVar4)(param_2);
              if ((cVar7 != '\0') && ((longlong *)param_2[0x12] != (longlong *)0x0)) {
                pcVar4 = *(code **)(*(longlong *)param_2[0x12] + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458650;
                cVar7 = (*pcVar4)();
                if ((cVar7 != '\0') && (*(longlong **)(param_2[0x12] + 0x10) != (longlong *)0x0)) {
                  pcVar4 = *(code **)(**(longlong **)(param_2[0x12] + 0x10) + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145866e;
                  cVar7 = (*pcVar4)();
                  if (cVar7 != '\0') {
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined1 **)((longlong)&uStack_40 + lVar10) = &LAB_141458688;
                      EnterCriticalSection(0x142e9a720);
                    }
                    puVar17 = *(undefined4 **)((longlong)auStackX_10 + lVar10 + 8);
                    if (puVar17 == (undefined4 *)0x0) {
                      uVar22 = 0x14000;
                    }
                    else {
                      uVar22 = *puVar17;
                    }
                    *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414586a8;
                    puVar14 = (undefined8 *)FUN_140011050(0x1434c8620,uVar22,1);
                    if (puVar14 != (undefined8 *)0x0) {
                      *puVar14 = param_2;
                    }
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined1 **)((longlong)&uStack_40 + lVar10) = &LAB_1414586c6;
                      LeaveCriticalSection(0x142e9a720);
                    }
                    *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414586d3;
                    FUN_14177d060(param_2,(longlong)auStackX_10 + lVar10);
                    *(undefined1 **)((longlong)&uStack_40 + lVar10) = &LAB_1414586dd;
                    FUN_1400b47f0((longlong)auStackX_10 + lVar10);
                  }
                }
              }
              iVar8 = *(int *)(&stack0x00000030 + lVar10);
              *(int *)((longlong)aiStackX_20 + lVar10) = iVar8;
              *(undefined4 *)((longlong)aiStackX_8 + lVar10) =
                   *(undefined4 *)(&stack0x0000002c + lVar10);
              do {
                uVar13 = *(undefined8 *)(lVar3 + 0x58);
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458701;
                plVar15 = (longlong *)FUN_141458a20(param_2,uVar13,(longlong)auStackX_10 + lVar10);
                if (plVar15 == (longlong *)0x0) {
LAB_141458716:
                  lVar16 = param_2[0x23];
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145872a;
                  plVar15 = (longlong *)FUN_141458a20(param_2,lVar16,(longlong)auStackX_10 + lVar10)
                  ;
                }
                else {
                  pcVar4 = *(code **)(*plVar15 + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458712;
                  cVar7 = (*pcVar4)(plVar15);
                  if (cVar7 == '\0') goto LAB_141458716;
                }
                if (plVar15 == (longlong *)0x0) {
LAB_14145873f:
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458751;
                  plVar15 = (longlong *)
                            FUN_141458b10(param_2,&stack0x00000028 + lVar10,
                                          (longlong)auStackX_10 + lVar10);
                }
                else {
                  pcVar4 = *(code **)(*plVar15 + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145873b;
                  cVar7 = (*pcVar4)(plVar15);
                  if (cVar7 == '\0') goto LAB_14145873f;
                }
                if (plVar15 == (longlong *)0x0) break;
                pcVar4 = *(code **)(*plVar15 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458766;
                cVar7 = (*pcVar4)(plVar15);
                if (cVar7 == '\0') break;
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145877b;
                iVar9 = FUN_1417a6190(plVar15,&stack0x00000040 + lVar10);
                if (iVar9 == 0) break;
                iVar9 = iStack_145a8;
                if (iVar8 < iStack_145a8) {
                  iVar9 = iVar8;
                }
                if ((*(longlong **)(lVar3 + 0x58) == plVar15) ||
                   ((longlong *)param_2[0x23] == plVar15)) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414587a9;
                  FUN_1417a6430(param_2,auStack_14590);
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414587ae;
                  lVar16 = FUN_140685840();
                  iVar9 = *(int *)(lVar16 + 0x3ab8) - *(int *)((longlong)plVar15 + 0xbc);
                  iVar8 = 0;
                  if (-1 < iVar9) {
                    iVar8 = iVar9;
                  }
                  iVar9 = iStack_14588;
                  if (iVar8 < iStack_14588) {
                    iVar9 = iVar8;
                  }
                }
                iVar6 = *(int *)(&stack0x00000040 + lVar10);
                if (*(int *)(&stack0x00000028 + lVar10) < *(int *)(&stack0x00000040 + lVar10)) {
                  iVar6 = *(int *)(&stack0x00000028 + lVar10);
                }
                iVar21 = *(int *)(&stack0x00000044 + lVar10);
                if (*(int *)((longlong)aiStackX_8 + lVar10) < *(int *)(&stack0x00000044 + lVar10)) {
                  iVar21 = *(int *)((longlong)aiStackX_8 + lVar10);
                }
                if (((iVar9 == 0) && (iVar6 == 0)) && (iVar21 == 0)) break;
                pcVar4 = *(code **)(*plVar12 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458809;
                cVar7 = (*pcVar4)(plVar12);
                plVar18 = plVar12;
                if ((cVar7 != '\0') && (plVar12 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
                  if ((byte)(*(char *)(plVar12[2] + 8) - 8U) < 2) {
                    plVar18 = *(longlong **)(plVar12[3] + 0xc0);
                  }
                  else {
                    plVar18 = *(longlong **)(plVar12[4] + 0x98);
                  }
                }
                (&stack0xfffffffffffffff8)[lVar10] = 0;
                *(int *)(&stack0xfffffffffffffff0 + lVar10) = iVar21;
                *(int *)(&stack0xffffffffffffffe8 + lVar10) = iVar6;
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458867;
                FUN_14194f880(plVar18,param_2,plVar15,iVar9);
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_40 + lVar10) = &LAB_14145887d;
                  EnterCriticalSection(0x142e9a720);
                }
                if (*(uint **)(*(longlong *)(&stack0x00000038 + lVar10) + 8) == (uint *)0x0) {
                  uVar20 = 0x14000;
                }
                else {
                  uVar20 = **(uint **)(*(longlong *)(&stack0x00000038 + lVar10) + 8);
                }
                if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar20)) {
                  puVar14 = (undefined8 *)0x0;
                }
                else {
                  puVar14 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar20 * 8);
                }
                while (puVar14 != (undefined8 *)0x0) {
                  if ((longlong *)*puVar14 == plVar12) {
                    puVar5 = (undefined8 *)puVar14[1];
                    *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414588d2;
                    FUN_140010dd0(0x1434c8620,puVar14,uVar20);
                    puVar14 = puVar5;
                  }
                  else {
                    puVar14 = (undefined8 *)puVar14[1];
                  }
                }
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_40 + lVar10) = &LAB_1414588f3;
                  LeaveCriticalSection(0x142e9a720);
                }
                *param_4 = *param_4 + 1;
                iVar1 = *(int *)(&stack0x00000028 + lVar10);
                *(int *)(&stack0x00000028 + lVar10) = iVar1 - iVar6;
                iVar8 = *(int *)((longlong)aiStackX_20 + lVar10) - iVar9;
                *(int *)((longlong)aiStackX_20 + lVar10) = iVar8;
                *(int *)(&stack0x00000030 + lVar10) = iVar8;
                iVar21 = *(int *)((longlong)aiStackX_8 + lVar10) - iVar21;
                *(int *)((longlong)aiStackX_8 + lVar10) = iVar21;
                *(int *)(&stack0x0000002c + lVar10) = iVar21;
                if (((iVar1 - iVar6 == 0) && (iVar8 == 0)) && (iVar21 == 0)) break;
                lVar16 = param_2[0x13];
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x141458949;
                plVar12 = (longlong *)
                          FUN_141461470(*(undefined8 *)(&stack0x00000038 + lVar10),lVar16,param_4,0)
                ;
                if (plVar12 == (longlong *)0x0) break;
                pcVar4 = *(code **)(*plVar12 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145895a;
                cVar7 = (*pcVar4)(plVar12);
              } while (cVar7 != '\0');
              *(undefined **)((longlong)auStackX_10 + lVar10) = &UNK_14258bfe8;
              puVar17 = *(undefined4 **)((longlong)auStackX_10 + lVar10 + 8);
              if ((puVar17 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                if (_DAT_142e9a6ec != 0) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x14145899c;
                  EnterCriticalSection(0x142e9a720);
                  puVar17 = *(undefined4 **)((longlong)auStackX_10 + lVar10 + 8);
                }
                if (puVar17 == (undefined4 *)0x0) {
                  uVar22 = 0x14000;
                }
                else {
                  uVar22 = *puVar17;
                }
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414589c0;
                FUN_140015010(0x1434c8620,uVar22);
                uVar13 = *(undefined8 *)((longlong)auStackX_10 + lVar10 + 8);
                *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414589d1;
                FUN_140015180(0x1434c8668,uVar13);
                if (_DAT_142e9a6ec != 0) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414589e7;
                  LeaveCriticalSection(0x142e9a720);
                }
              }
            }
          }
        }
      }
    }
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar10) = 0x1414589f7;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar10));
  return;
}

