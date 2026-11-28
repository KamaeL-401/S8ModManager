
/* WARNING: Removing unreachable block (ram,0x00014145ac7f) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14145a6b0(undefined8 param_1,longlong param_2,longlong param_3)

{
  uint uVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined4 *puVar4;
  longlong lVar5;
  longlong lVar6;
  char cVar7;
  byte bVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  longlong lVar12;
  longlong lVar13;
  undefined8 uVar14;
  longlong *plVar15;
  longlong *plVar16;
  undefined4 uVar17;
  uint uVar18;
  uint uVar19;
  longlong *plVar20;
  uint *puVar21;
  uint *puVar22;
  longlong *plVar23;
  longlong *plVar24;
  undefined8 extraout_XMM0_Qa;
  undefined8 extraout_XMM0_Qa_00;
  undefined8 extraout_XMM0_Qa_01;
  undefined8 extraout_XMM0_Qa_02;
  undefined8 extraout_XMM0_Qa_03;
  float fVar25;
  float fVar26;
  undefined1 auStack_538 [32];
  undefined8 uStack_518;
  undefined8 uStack_510;
  undefined **ppuStack_508;
  undefined4 uStack_500;
  uint uStack_4f8;
  undefined *puStack_4e8;
  undefined4 *puStack_4e0;
  uint uStack_4d8;
  int iStack_4d4;
  undefined *puStack_4d0;
  longlong *plStack_4c8;
  longlong *plStack_4c0;
  undefined1 uStack_4b8;
  undefined1 uStack_4b7;
  undefined *puStack_4b0;
  uint *puStack_4a8;
  undefined *puStack_4a0;
  longlong *plStack_498;
  longlong *plStack_490;
  undefined1 uStack_488;
  undefined1 uStack_487;
  undefined8 uStack_478;
  undefined4 uStack_470;
  undefined4 uStack_46c;
  longlong *plStack_468;
  undefined4 uStack_460;
  undefined8 uStack_458;
  undefined4 uStack_450;
  undefined4 uStack_44c;
  longlong *plStack_448;
  undefined4 uStack_440;
  int iStack_438;
  longlong lStack_430;
  longlong lStack_428;
  longlong *plStack_420;
  undefined *puStack_418;
  longlong *plStack_408;
  undefined1 uStack_400;
  undefined1 uStack_3ff;
  undefined8 uStack_3f8;
  undefined8 uStack_3e8;
  longlong lStack_3e0;
  longlong lStack_3d0;
  undefined8 uStack_3c8;
  longlong lStack_3c0;
  undefined8 uStack_3b8;
  undefined8 uStack_3a8;
  longlong alStack_3a0 [4];
  longlong alStack_380 [86];
  undefined8 uStack_d0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  longlong lStack_a8;
  longlong lStack_a0;
  ulonglong uStack_68;
  
  uStack_3f8 = 0xfffffffffffffffe;
  uStack_68 = _DAT_142c03448 ^ (ulonglong)auStack_538;
  lStack_430 = param_2;
  lStack_428 = param_3;
  if (((param_3 == 0) ||
      (plStack_420 = (longlong *)FUN_141461ba0(*(undefined8 *)(param_2 + 0x98)),
      plStack_420 == (longlong *)0x0)) ||
     (cVar7 = (**(code **)(*plStack_420 + 0x48))(plStack_420), cVar7 == '\0')) goto LAB_14145a910;
  plVar24 = (longlong *)0x0;
  uVar19 = 0;
  plVar16 = plVar24;
  if ((*(longlong **)(param_2 + 0x90) != (longlong *)0x0) &&
     (cVar7 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(), cVar7 != '\0')) {
    plVar16 = *(longlong **)(*(longlong *)(param_2 + 0x90) + 0x10);
  }
  uStack_4d8 = 0;
  cVar7 = FUN_141339a40(4);
  if (cVar7 != '\0') {
    lVar12 = FUN_1413183b0(plVar16);
    lVar13 = FUN_1417121d0(param_3);
    uVar19 = (uint)(lVar13 == lVar12);
    uStack_4d8 = (uint)(lVar13 == lVar12);
  }
  iVar9 = FUN_141461cd0(plVar16,param_3);
  if ((iVar9 == 0) || ((*(ushort *)(param_3 + 0x120) & 0x800) != 0)) goto LAB_14145a910;
  lVar12 = FUN_1417121d0(param_3);
  if (lVar12 == 0) {
    uVar14 = FUN_14170fb20(param_2,&uStack_478,0);
    iVar9 = FUN_140123a00(uVar14);
    if (iVar9 < 2) goto LAB_14145a910;
  }
  plVar15 = (longlong *)FUN_1417b75a0();
  if ((plVar15 != plVar16) && ((*(byte *)(param_3 + 0x120) & 0x80) != 0)) goto LAB_14145a910;
  FUN_14170fb20(param_3,&uStack_478,0);
  plStack_498 = (longlong *)CONCAT44(uStack_46c,uStack_470);
  puStack_4a0 = &UNK_142595610;
  plVar16 = (longlong *)CONCAT44(uStack_44c,uStack_450);
  puStack_4d0 = &UNK_142595610;
  plStack_490 = plStack_468;
  uStack_488 = (undefined1)uStack_460;
  uStack_487 = uStack_460._1_1_;
  plStack_4c0 = plStack_448;
  uStack_4b8 = (undefined1)uStack_440;
  uStack_4b7 = uStack_440._1_1_;
  plStack_4c8 = plVar16;
joined_r0x00014145a860:
  if (plStack_498 != plVar16) {
    cVar7 = FUN_1417a4010(*plStack_498);
    if (cVar7 != '\0') goto LAB_14145a910;
    do {
      plStack_498 = (longlong *)plStack_498[1];
      if (plStack_498 == plStack_490) break;
      cVar7 = (**(code **)(puStack_4a0 + 8))(&puStack_4a0,plStack_498);
    } while (cVar7 == '\0');
    goto joined_r0x00014145a860;
  }
  bVar8 = FUN_141339a40(1);
  if ((uVar19 == 0) &&
     ((*(char *)(*(longlong *)(param_2 + 0x90) + 0x28) == '\x03' ||
      ((*(ushort *)(param_2 + 0x120) & 0x2000) != 0)))) goto LAB_14145a910;
  puStack_4b0 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_4a8 = (uint *)0x0;
  }
  else {
    puStack_4a8 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_1400ea4a0(&uStack_3e8);
  lStack_3e0 = param_3;
  iVar9 = FUN_141460a70(param_2,param_3);
  uStack_3c8 = 0;
  uStack_3b8 = 0;
  iStack_4d4 = iVar9;
  lStack_3d0 = param_2;
  lStack_3c0 = param_3;
  func_0x000141899d10(&lStack_3d0,1);
  uStack_3a8 = 0;
  FUN_141899e30(&lStack_3d0);
  FUN_14189b9d0(&lStack_3d0);
  puStack_4a0 = &UNK_1425af5d8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    plStack_498 = (longlong *)0x0;
  }
  else {
    plStack_498 = (longlong *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  uVar14 = FUN_1400e5620(&puStack_4e8,&puStack_4a0);
  cVar7 = FUN_141462cc0(uVar14,&lStack_3d0,0,0xffffffff);
  if (cVar7 == '\0') {
LAB_14145afbe:
    plVar24 = plStack_498;
    puVar21 = puStack_4a8;
    if ((plStack_498 != (longlong *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,(int)*plVar24);
      FUN_140015180(0x1434c8668,plVar24);
      puVar21 = puStack_4a8;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
        puVar21 = puStack_4a8;
      }
    }
    goto LAB_14145b022;
  }
  puStack_4e8 = &UNK_14258bfa8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_4e0 = (undefined4 *)0x0;
  }
  else {
    puStack_4e0 = (undefined4 *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  uStack_518 = FUN_1417121d0(param_3);
  uStack_4f8 = (uint)bVar8;
  uStack_500 = 1;
  ppuStack_508 = &puStack_4e8;
  uStack_510 = uStack_d0;
  FUN_14145dcc0(&puStack_4b0,param_2,0,param_3);
  puVar22 = puStack_4a8;
  plVar16 = plVar24;
  puVar4 = puStack_4e0;
  if ((puStack_4a8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_4a8 < _DAT_1434c8660)) {
      plVar16 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_4a8 * 8);
    }
  }
  for (; puStack_4e0 = puVar4, plVar16 != (longlong *)0x0; plVar16 = (longlong *)plVar16[1]) {
    lVar12 = *(longlong *)(*plVar16 + 0x18);
    if ((*(char *)(lVar12 + 0x1e0) == '\0') && ((*(byte *)(lVar12 + 0x288) & 4) == 0)) {
      FUN_1417a3cf0(*(undefined8 *)(*plVar16 + 0x20));
    }
    else {
      FUN_1417a3e10();
    }
    iVar9 = iStack_4d4;
    puVar4 = puStack_4e0;
  }
  if ((puVar4 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar4);
    FUN_140015180(0x1434c8668);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  if (uVar19 == 0) {
    iVar10 = FUN_14189d160(&lStack_3d0);
    iStack_438 = iVar10;
    lVar12 = FUN_140685840();
    lVar13 = FUN_140685840();
    uVar11 = *(int *)(lVar12 + 0x3a68) * iVar10;
    uVar18 = *(uint *)(lVar13 + 0x1a80);
    uVar1 = *(uint *)(param_2 + 0xc0);
    lVar12 = FUN_140685840(lVar13,(ulonglong)uVar11 % (ulonglong)uVar18);
    if (uVar1 < *(int *)(lVar12 + 0x3a74) + uVar11 / uVar18) goto LAB_14145afbe;
    plVar16 = (longlong *)FUN_1417121d0(param_3);
    puVar22 = puStack_4a8;
    if ((plVar16 != (longlong *)0x0) &&
       (cVar7 = (**(code **)(*plVar16 + 0x48))(plVar16), puVar22 = puStack_4a8, cVar7 != '\0')) {
      plVar16 = (longlong *)FUN_1417a5940(param_2,param_3,0);
      if ((plVar16 != (longlong *)0x0) &&
         (((cVar7 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar7 != '\0' &&
           (*(byte *)(plVar16 + 1) < 0x18)) &&
          (plVar15 = plVar24, (0xa01ba4U >> (*(byte *)(plVar16 + 1) & 0x1f) & 1) != 0)))) {
        do {
          if (((longlong *)alStack_380[(longlong)plVar15 * 9] == (longlong *)0x0) ||
             (cVar7 = (**(code **)(*(longlong *)alStack_380[(longlong)plVar15 * 9] + 0x48))(),
             cVar7 == '\0')) goto LAB_14145afbe;
          uVar18 = (int)plVar15 + 1;
          plVar15 = (longlong *)(ulonglong)uVar18;
        } while (uVar18 < 10);
      }
      puStack_4e8 = &UNK_142578a30;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_4e0 = (undefined4 *)0x0;
      }
      else {
        puStack_4e0 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      FUN_14170fb20(param_2,&uStack_478,0);
      plStack_4c8 = (longlong *)CONCAT44(uStack_46c,uStack_470);
      plStack_4c0 = plStack_468;
      puStack_4d0 = &UNK_142595610;
      uStack_4b8 = (undefined1)uStack_460;
      uStack_4b7 = uStack_460._1_1_;
      plStack_408 = plStack_448;
      puStack_418 = &UNK_142595610;
      uStack_400 = (undefined1)uStack_440;
      uStack_3ff = uStack_440._1_1_;
      if (plStack_4c8 != (longlong *)CONCAT44(uStack_44c,uStack_450)) {
        do {
          plVar16 = (longlong *)*plStack_4c8;
          if ((plVar16 != (longlong *)0x0) &&
             (cVar7 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar7 != '\0')) {
            plVar15 = alStack_3a0;
            plVar23 = plVar24;
            do {
              plVar20 = plVar24;
              plVar3 = plVar15;
              if ((((longlong *)*plVar15 != (longlong *)0x0) &&
                  (cVar7 = (**(code **)(*(longlong *)*plVar15 + 0x48))(), cVar7 != '\0')) &&
                 (*(short *)(*plVar15 + 8) == (short)plVar16[1])) {
LAB_14145ae0a:
                if ((int)plVar23 != -1) goto LAB_14145ae70;
                break;
              }
              do {
                plVar2 = (longlong *)plVar3[1];
                if (((plVar2 != (longlong *)0x0) &&
                    (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0')) &&
                   ((short)plVar2[1] == (short)plVar16[1])) goto LAB_14145ae0a;
                uVar19 = (int)plVar20 + 1;
                plVar20 = (longlong *)(ulonglong)uVar19;
                plVar3 = plVar3 + 1;
              } while (uVar19 < 2);
              uVar19 = (int)plVar23 + 1;
              plVar23 = (longlong *)(ulonglong)uVar19;
              plVar15 = plVar15 + 9;
            } while (uVar19 < 10);
          }
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puStack_4e0 == (undefined4 *)0x0) {
            uVar17 = 0x14000;
          }
          else {
            uVar17 = *puStack_4e0;
          }
          plVar15 = (longlong *)FUN_140011050(0x1434c8620,uVar17,1);
          if (plVar15 != (longlong *)0x0) {
            *plVar15 = (longlong)plVar16;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
LAB_14145ae70:
          do {
            plStack_4c8 = (longlong *)plStack_4c8[1];
            if (plStack_4c8 == plStack_4c0) break;
            cVar7 = (**(code **)(puStack_4d0 + 8))(&puStack_4d0,plStack_4c8);
          } while (cVar7 == '\0');
          param_2 = lStack_430;
          param_3 = lStack_428;
          iVar9 = iStack_4d4;
          uVar19 = uStack_4d8;
        } while (plStack_4c8 != (longlong *)CONCAT44(uStack_44c,uStack_450));
      }
      uVar18 = FUN_1417a5aa0(&puStack_4e8);
      lVar12 = FUN_140685840();
      iVar10 = *(int *)(lVar12 + 0x3a30);
      cVar7 = FUN_1417a55c0(param_2);
      if (cVar7 == '\0') {
        lVar12 = FUN_1417ea330();
        cVar7 = func_0x0001417ea420(lVar12 + 8,0x55);
        if (cVar7 == '\0') {
          lVar12 = FUN_140685840();
          iVar10 = *(int *)(lVar12 + 0x3a2c);
        }
        else if (cVar7 == '\x01') {
          lVar12 = FUN_140685840();
          iVar10 = *(int *)(lVar12 + 0x3a30);
        }
        else if (cVar7 == '\x02') {
          lVar12 = FUN_140685840();
          iVar10 = *(int *)(lVar12 + 0x3a34);
        }
        else if (cVar7 == '\x03') {
          lVar12 = FUN_140685840();
          iVar10 = *(int *)(lVar12 + 0x3a48);
        }
      }
      else {
        lVar12 = FUN_140685840();
        iVar10 = *(int *)(lVar12 + 0x3a44);
      }
      puVar4 = puStack_4e0;
      if (uVar18 <= (uint)(iVar10 * iVar9) / 100) {
        if ((puStack_4e0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar4);
          FUN_140015180(0x1434c8668,puVar4);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        goto LAB_14145afbe;
      }
      puVar22 = puStack_4a8;
      if ((puStack_4e0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar4);
        FUN_140015180(0x1434c8668,puVar4);
        puVar22 = puStack_4a8;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
          puVar22 = puStack_4a8;
        }
      }
    }
  }
  plVar16 = plStack_498;
  if ((plStack_498 != (longlong *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,(int)*plVar16);
    FUN_140015180(0x1434c8668,plVar16);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  if (uVar19 == 0) {
    plStack_448 = (longlong *)0x0;
    uStack_458 = 0;
    plStack_468 = (longlong *)0x0;
    uStack_478 = 0;
    uStack_440 = 0;
    uStack_450 = 0;
    uStack_460 = 0;
    uStack_470 = 0;
    iVar9 = FUN_14189bb50(&lStack_3d0);
    uVar14 = FUN_1417121d0(param_3);
    iVar10 = FUN_1417a4070(param_2,param_3,uVar14,&uStack_478);
    fVar26 = ((float)iVar9 / (float)iVar10) * _DAT_1427aace8;
    lVar12 = FUN_140685840();
    fVar25 = (float)(*(int *)(lVar12 + 0x3a38) + 100);
    lVar12 = FUN_1417121d0(param_2);
    lVar12 = *(longlong *)(lVar12 + 0x1d0);
    lVar13 = FUN_1417121d0(param_3);
    if (lVar12 == lVar13) {
      lVar12 = FUN_140685840();
      fVar25 = fVar25 - (float)*(int *)(lVar12 + 0x3a70);
    }
    cVar7 = FUN_14132dba0();
    if (cVar7 != '\0') {
      lVar12 = FUN_140685840();
      fVar25 = fVar25 - (float)*(int *)(lVar12 + 0x3a70);
    }
    if (fVar25 <= fVar26) goto LAB_14145b26b;
    lVar12 = FUN_140685840();
    puVar21 = puStack_4a8;
    if ((float)(*(int *)(lVar12 + 0x3a40) + 100) <= fVar26) {
      lVar12 = FUN_140685840();
      iVar9 = *(int *)(lVar12 + 0x3a3c);
      iVar10 = FUN_140125aa0(100,0,0);
      puVar21 = puStack_4a8;
      if (iVar10 < iVar9) goto LAB_14145b26b;
    }
  }
  else {
LAB_14145b26b:
    uStack_3e8 = FUN_14145c5a0();
    plVar16 = plVar24;
    plVar15 = plVar24;
    if ((puVar22 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar22 < _DAT_1434c8660)) {
        plVar16 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar22 * 8);
      }
    }
    for (; plVar16 != (longlong *)0x0; plVar16 = (longlong *)plVar16[1]) {
      lVar12 = *plVar16;
      lVar13 = *(longlong *)(lVar12 + 0x18);
      lVar5 = lStack_a8;
      lVar6 = lStack_a0;
      if ((int)plVar15 == 0) {
        lVar5 = lVar13;
        if ((*(char *)(lVar13 + 0x1e0) == (char)plVar15) && ((*(byte *)(lVar13 + 0x288) & 4) == 0))
        {
          uStack_b8 = *(undefined8 *)(lVar12 + 0x20);
          lVar5 = lStack_a8;
        }
      }
      else {
        lVar6 = lVar13;
        if ((*(char *)(lVar13 + 0x1e0) == '\0') && ((*(byte *)(lVar13 + 0x288) & 4) == 0)) {
          uStack_b0 = *(undefined8 *)(lVar12 + 0x20);
          lVar6 = lStack_a0;
        }
      }
      lStack_a0 = lVar6;
      lStack_a8 = lVar5;
      plVar15 = (longlong *)(ulonglong)((int)plVar15 + 1);
    }
    uVar14 = FUN_14194a050(&uStack_3e8);
    plVar16 = plVar24;
    if ((*(longlong **)(param_3 + 0x90) != (longlong *)0x0) &&
       (cVar7 = (**(code **)(**(longlong **)(param_3 + 0x90) + 0x48))(), uVar14 = extraout_XMM0_Qa,
       cVar7 != '\0')) {
      plVar16 = *(longlong **)(*(longlong *)(param_3 + 0x90) + 0x10);
    }
    plVar15 = plVar24;
    if ((*(longlong **)(param_2 + 0x90) != (longlong *)0x0) &&
       (cVar7 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(),
       uVar14 = extraout_XMM0_Qa_00, cVar7 != '\0')) {
      plVar15 = *(longlong **)(*(longlong *)(param_2 + 0x90) + 0x10);
    }
    puVar21 = puVar22;
    if (plVar16 == plVar15) {
      if (((*(longlong **)(param_2 + 0x90) != (longlong *)0x0) &&
          (cVar7 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(),
          uVar14 = extraout_XMM0_Qa_01, cVar7 != '\0')) &&
         (lVar12 = *(longlong *)(*(longlong *)(param_2 + 0x90) + 0x10), lVar12 != 0)) {
        uVar14 = FUN_1417110d0(lVar12,&puStack_4d0);
LAB_14145b3b0:
        if (plStack_4c8 != (longlong *)0x0) {
          lVar12 = *plStack_4c8;
          *(undefined4 *)(lVar12 + 0x290) = 5;
          *(undefined1 *)(lVar12 + 0x294) = 0;
          do {
            plStack_4c8 = (longlong *)plStack_4c8[1];
            if (plStack_4c8 == plStack_4c0) break;
            cVar7 = (**(code **)(puStack_4d0 + 8))(&puStack_4d0);
            uVar14 = extraout_XMM0_Qa_02;
          } while (cVar7 == '\0');
          goto LAB_14145b3b0;
        }
      }
      if ((*(longlong **)(param_2 + 0x90) != (longlong *)0x0) &&
         (cVar7 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(),
         uVar14 = extraout_XMM0_Qa_03, cVar7 != '\0')) {
        plVar24 = *(longlong **)(*(longlong *)(param_2 + 0x90) + 0x10);
      }
      FUN_141464c10(uVar14,plVar24,0);
    }
  }
LAB_14145b022:
  FUN_141228da4(alStack_3a0,0x48,10,&UNK_14189e780);
  if ((puVar21 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar21);
    FUN_140015180(0x1434c8668,puVar21);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
LAB_14145a910:
  FUN_1412286e0(uStack_68 ^ (ulonglong)auStack_538);
  return;
}

