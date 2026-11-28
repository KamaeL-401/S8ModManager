
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b74210(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint *puVar3;
  uint *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  char cVar7;
  ushort uVar8;
  int iVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  longlong *plVar12;
  longlong lVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 *puVar16;
  uint uVar17;
  longlong lVar18;
  undefined8 *puVar19;
  uint uVar20;
  longlong *plVar21;
  uint *puVar22;
  undefined1 *puVar23;
  longlong *plVar24;
  uint uVar25;
  longlong *plVar26;
  undefined4 uVar27;
  undefined1 auStack_518 [32];
  longlong lStack_4f8;
  undefined *puStack_4f0;
  uint *puStack_4e8;
  undefined *puStack_4e0;
  uint *puStack_4d8;
  undefined *puStack_4d0;
  uint *puStack_4c8;
  undefined8 uStack_4c0;
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_4c0 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_518;
  uStack_278 = 100000;
  plVar26 = (longlong *)0x0;
  auStack_274[0] = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  uStack_44 = 0;
  lStack_4f8 = param_1;
  uVar8 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar8 - 1) < 0x1450) {
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar8 * 8);
    if ((((plVar24 != (longlong *)0x0) &&
         (cVar7 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar7 != '\0')) &&
        (plVar12 = (longlong *)plVar24[3], plVar12 != (longlong *)0x0)) &&
       (cVar7 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar7 != '\0')) {
      puStack_4f0 = &UNK_1425c0078;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_4e8 = (uint *)0x0;
      }
      else {
        puStack_4e8 = (uint *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      uVar11 = CONCAT71((int7)((ulonglong)param_4 >> 8),1);
      FUN_1418c5360(plVar12[0x18],&puStack_4f0);
      puVar22 = puStack_4e8;
      uVar25 = 0x14000;
      if (puStack_4e8 == (uint *)0x0) {
        uVar10 = 0x14000;
      }
      else {
        uVar10 = (ulonglong)*puStack_4e8;
      }
      if (*(longlong *)(_DAT_1434c8630 + uVar10 * 8) != 0) {
        plVar12 = plVar26;
        if ((puStack_4e8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puStack_4e8 < _DAT_1434c8660)) {
            plVar12 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_4e8 * 8);
          }
        }
        plVar21 = plVar26;
        if (plVar12 != (longlong *)0x0) {
          do {
            if (*plVar12 != 0) {
              cVar7 = *(char *)(*plVar12 + 8);
              uVar17 = (uint)plVar21 + 1;
              if (cVar7 != -0x6e) {
                uVar17 = (uint)plVar21;
              }
              uVar20 = uVar17 + 1;
              if (cVar7 != -0x6d) {
                uVar20 = uVar17;
              }
              uVar17 = uVar20 + 1;
              if (cVar7 != -0x6c) {
                uVar17 = uVar20;
              }
              uVar20 = uVar17 + 1;
              if (cVar7 != -0x6b) {
                uVar20 = uVar17;
              }
              plVar21 = (longlong *)(ulonglong)uVar20;
              if (cVar7 == -0x6a) {
                plVar21 = (longlong *)(ulonglong)(uVar20 + 1);
              }
            }
            plVar12 = (longlong *)plVar12[1];
          } while (plVar12 != (longlong *)0x0);
          if ((int)plVar21 == 5) {
            puStack_4d0 = &UNK_142578a30;
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (_DAT_1434c86a0 == _DAT_1434c8698) {
              puStack_4c8 = (uint *)0x0;
            }
            else {
              puStack_4c8 = (uint *)FUN_140011170(0x1434c8668);
            }
            puVar4 = puStack_4c8;
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
            puStack_4e0 = &UNK_142578a30;
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (_DAT_1434c86a0 == _DAT_1434c8698) {
              puStack_4d8 = (uint *)0x0;
            }
            else {
              puStack_4d8 = (uint *)FUN_140011170(0x1434c8668);
            }
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
            plVar12 = (longlong *)plVar24[2];
            if ((plVar12 == (longlong *)0x0) ||
               (cVar7 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar7 == '\0')) {
              uVar11 = uVar11 & 0xffffffffffffff00;
            }
            else {
              uVar11 = (ulonglong)*(byte *)(plVar12 + 1);
            }
            FUN_14175b800(&puStack_4e0,plVar24,1,uVar11);
            puVar3 = puStack_4d8;
            if (puStack_4d8 == (uint *)0x0) {
              uVar11 = 0x14000;
            }
            else {
              uVar11 = (ulonglong)*puStack_4d8;
            }
            if (*(longlong *)(_DAT_1434c8630 + uVar11 * 8) != 0) {
              if ((puStack_4d8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                if ((_DAT_1434c8630 != 0) && (*puStack_4d8 < _DAT_1434c8660)) {
                  plVar26 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_4d8 * 8);
                }
              }
              for (; plVar26 != (longlong *)0x0; plVar26 = (longlong *)plVar26[1]) {
                lVar13 = *plVar26;
                iVar9 = FUN_1418c5540(lVar13);
                if (iVar9 != 0) {
                  if (_DAT_142e9a6ec != 0) {
                    EnterCriticalSection(0x142e9a720);
                  }
                  if (puVar4 == (uint *)0x0) {
                    uVar17 = 0x14000;
                  }
                  else {
                    uVar17 = *puVar4;
                  }
                  plVar12 = (longlong *)FUN_140011050(0x1434c8620,uVar17,1);
                  if (plVar12 != (longlong *)0x0) {
                    *plVar12 = lVar13;
                  }
                  if (_DAT_142e9a6ec != 0) {
                    LeaveCriticalSection(0x142e9a720);
                  }
                }
                if ((*(longlong *)(lVar13 + 0x330) != 0) &&
                   ((byte)(*(char *)(*(longlong *)(lVar13 + 0x330) + 8) + 0x6eU) < 5)) {
                  FUN_140010a20(&puStack_4d0);
                }
                puVar22 = puStack_4e8;
              }
            }
            if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              FUN_140015010(0x1434c8620,*puVar3);
              FUN_140015180(0x1434c8668,puVar3);
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
            if (puVar4 != (uint *)0x0) {
              uVar25 = *puVar4;
            }
            uStack_44 = (uint)(4 < *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar25 * 8));
            param_1 = lStack_4f8;
            if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              FUN_140015010(0x1434c8620,*puVar4);
              FUN_140015180(0x1434c8668,puVar4);
              param_1 = lStack_4f8;
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
                param_1 = lStack_4f8;
              }
            }
          }
        }
      }
      if ((puVar22 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar22);
        FUN_140015180(0x1434c8668,puVar22);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
  }
  else {
    plVar24 = (longlong *)0x0;
  }
  FUN_141720240(&DAT_142c64650);
  lVar13 = FUN_141b44550(plVar24);
  puVar23 = (undefined1 *)0x142c65d98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar13 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar13);
  }
  lVar13 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c64390 + 0xc) == '\x01') && (_DAT_142c64390 != 0)) &&
     (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
    lVar13 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * 0x525d +
                       (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
             (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
  }
  puVar23 = (undefined1 *)0x142c65f98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar13 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar13);
  }
  uVar14 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30edc);
  uVar15 = FUN_140014c70();
  FUN_140014c50(uVar15,auStack_274,0x2000,uVar14);
  lVar13 = 4;
  puVar5 = auStack_4b8;
  puVar6 = (undefined8 *)&uStack_278;
  do {
    puVar19 = puVar6;
    puVar16 = puVar5;
    uVar14 = puVar19[1];
    *puVar16 = *puVar19;
    puVar16[1] = uVar14;
    uVar14 = puVar19[3];
    puVar16[2] = puVar19[2];
    puVar16[3] = uVar14;
    uVar14 = puVar19[5];
    puVar16[4] = puVar19[4];
    puVar16[5] = uVar14;
    uVar14 = puVar19[7];
    puVar16[6] = puVar19[6];
    puVar16[7] = uVar14;
    uVar14 = puVar19[9];
    puVar16[8] = puVar19[8];
    puVar16[9] = uVar14;
    uVar14 = puVar19[0xb];
    puVar16[10] = puVar19[10];
    puVar16[0xb] = uVar14;
    uVar14 = puVar19[0xd];
    puVar16[0xc] = puVar19[0xc];
    puVar16[0xd] = uVar14;
    uVar14 = puVar19[0xf];
    puVar16[0xe] = puVar19[0xe];
    puVar16[0xf] = uVar14;
    lVar13 = lVar13 + -1;
    puVar5 = puVar16 + 0x10;
    puVar6 = puVar19 + 0x10;
  } while (lVar13 != 0);
  uVar14 = puVar19[0x11];
  puVar16[0x10] = puVar19[0x10];
  puVar16[0x11] = uVar14;
  uVar14 = puVar19[0x13];
  puVar16[0x12] = puVar19[0x12];
  puVar16[0x13] = uVar14;
  uVar27 = *(undefined4 *)((longlong)puVar19 + 0xa4);
  uVar1 = *(undefined4 *)(puVar19 + 0x15);
  uVar2 = *(undefined4 *)((longlong)puVar19 + 0xac);
  *(undefined4 *)(puVar16 + 0x14) = *(undefined4 *)(puVar19 + 0x14);
  *(undefined4 *)((longlong)puVar16 + 0xa4) = uVar27;
  *(undefined4 *)(puVar16 + 0x15) = uVar1;
  *(undefined4 *)((longlong)puVar16 + 0xac) = uVar2;
  uVar27 = *(undefined4 *)((longlong)puVar19 + 0xb4);
  uVar1 = *(undefined4 *)(puVar19 + 0x17);
  uVar2 = *(undefined4 *)((longlong)puVar19 + 0xbc);
  *(undefined4 *)(puVar16 + 0x16) = *(undefined4 *)(puVar19 + 0x16);
  *(undefined4 *)((longlong)puVar16 + 0xb4) = uVar27;
  *(undefined4 *)(puVar16 + 0x17) = uVar1;
  *(undefined4 *)((longlong)puVar16 + 0xbc) = uVar2;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,*(int *)(param_1 + 4) != 0);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_518);
  return;
}

