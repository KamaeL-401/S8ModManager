
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419bad50(longlong param_1)

{
  float fVar1;
  undefined2 uVar2;
  short sVar3;
  code *pcVar4;
  uint *puVar5;
  longlong lVar6;
  bool bVar7;
  short *psVar8;
  undefined **ppuVar9;
  undefined ***pppuVar10;
  char cVar11;
  int iVar12;
  undefined4 uVar13;
  longlong lVar14;
  longlong *plVar15;
  undefined4 *puVar16;
  undefined8 *puVar17;
  longlong *plVar18;
  longlong *plVar19;
  longlong lVar20;
  undefined8 uVar21;
  undefined **ppuVar22;
  undefined8 uVar23;
  short *psVar24;
  undefined4 *puVar25;
  longlong *plVar26;
  int iVar27;
  uint uVar28;
  undefined4 uVar29;
  longlong lVar30;
  undefined8 unaff_RBX;
  undefined8 unaff_RSI;
  undefined4 *puVar31;
  undefined8 unaff_RDI;
  ulonglong uVar32;
  longlong *plVar33;
  ulonglong uVar34;
  longlong *plVar35;
  longlong lVar36;
  longlong unaff_GS_OFFSET;
  float fVar37;
  float fVar38;
  int aiStackX_8 [2];
  float afStackX_10 [2];
  longlong lStackX_18;
  longlong lStackX_20;
  undefined4 *puStack_21f8;
  undefined8 uStack_21e0;
  undefined4 uStack_21d8;
  undefined4 uStack_21d4;
  undefined8 uStack_21d0;
  undefined4 uStack_21c8;
  undefined4 uStack_21c4;
  undefined8 uStack_21c0;
  longlong *plStack_21b8;
  longlong lStack_21b0;
  undefined8 uStack_21a8;
  undefined1 auStack_2198 [8];
  int iStack_2190;
  short asStack_2180 [4108];
  undefined1 auStack_168 [24];
  undefined **appuStack_150 [7];
  undefined ***pppuStack_118;
  longlong lStack_110;
  longlong lStack_108;
  undefined **ppuStack_f8;
  undefined **ppuStack_f0;
  undefined **ppuStack_e8;
  undefined1 uStack_e0;
  undefined1 uStack_df;
  undefined ***pppuStack_c0;
  undefined **ppuStack_b8;
  undefined **ppuStack_b0;
  undefined **ppuStack_a8;
  undefined **ppuStack_90;
  undefined **ppuStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined **ppuStack_40;
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x1419bad6c;
  lVar14 = FUN_141229490();
  lVar14 = -lVar14;
  uStack_21a8 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002260 + lVar14) = unaff_RBX;
  *(undefined8 *)(&stack0x00002268 + lVar14) = unaff_RSI;
  *(undefined8 *)(&stack0x00002270 + lVar14) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar14);
  lStack_21b0 = param_1;
  if (*(longlong *)(param_1 + 0x478) == 0) {
    *(undefined4 *)(param_1 + 0x530) = 8;
    goto LAB_1419bc4f3;
  }
  plVar35 = *(longlong **)(param_1 + 0x498);
  if (plVar35 != (longlong *)0x0) {
    pcVar4 = *(code **)(*plVar35 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419badda;
    cVar11 = (*pcVar4)();
    if (cVar11 != '\0') {
      plVar35 = (longlong *)(param_1 + 0x4a0);
      if ((longlong *)*plVar35 != (longlong *)0x0) {
        pcVar4 = *(code **)(*(longlong *)*plVar35 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419badfb;
        cVar11 = (*pcVar4)();
        if ((cVar11 != '\0') &&
           (plVar18 = *(longlong **)(*(longlong *)(param_1 + 0x498) + 0x18), plStack_21b8 = plVar18,
           plVar18 != (longlong *)0x0)) {
          pcVar4 = *(code **)(*plVar18 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bae21;
          cVar11 = (*pcVar4)(plVar18);
          if ((cVar11 != '\0') &&
             (plVar26 = (longlong *)plVar18[0x18], uStack_21c0 = plVar26, plVar26 != (longlong *)0x0
             )) {
            pcVar4 = *(code **)(*plVar26 + 0x48);
            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bae47;
            cVar11 = (*pcVar4)(plVar26);
            if ((cVar11 != '\0') && (*(longlong **)(param_1 + 0x4b0) != (longlong *)0x0)) {
              pcVar4 = *(code **)(**(longlong **)(param_1 + 0x4b0) + 0x48);
              *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bae65;
              cVar11 = (*pcVar4)();
              if (cVar11 != '\0') {
                cVar11 = *(char *)(*(longlong *)(param_1 + 0x4b0) + 8);
                *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bae86;
                plVar15 = (longlong *)FUN_1416e7310(_DAT_142e98bc8,cVar11 + -1);
                *(longlong **)((longlong)&lStackX_18 + lVar14) = plVar15;
                plVar19 = (longlong *)*plVar35;
                lVar36 = param_1;
                uStack_70 = (undefined **)CONCAT44(uStack_70._4_4_,(undefined4)uStack_70);
                uStack_68 = (undefined1 *)CONCAT44(uStack_68._4_4_,(undefined4)uStack_68);
                if (plVar19 != (longlong *)0x0) {
                  pcVar4 = *(code **)(*plVar19 + 0x48);
                  *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419baea3;
                  cVar11 = (*pcVar4)(plVar19);
                  uStack_70 = (undefined **)CONCAT44(uStack_70._4_4_,(undefined4)uStack_70);
                  uStack_68 = (undefined1 *)CONCAT44(uStack_68._4_4_,(undefined4)uStack_68);
                  if ((cVar11 != '\0') &&
                     (uStack_70 = (undefined **)CONCAT44(uStack_70._4_4_,(undefined4)uStack_70),
                     uStack_68 = (undefined1 *)CONCAT44(uStack_68._4_4_,(undefined4)uStack_68),
                     plVar19 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
                    if (((char)plVar18[0x3c] == '\0') && ((*(byte *)(plVar18 + 0x51) & 4) == 0)) {
                      lVar20 = *plVar35;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419baed9;
                      FUN_14009f020(lVar20);
                    }
                    else {
                      lVar20 = *plVar35;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419baeec;
                      FUN_14009f020(lVar20);
                    }
                    *(undefined4 *)((longlong)aiStackX_8 + lVar14) = 0xffffffff;
                    iVar27 = 1;
                    *(undefined4 *)((longlong)aiStackX_8 + lVar14 + 4) = 1;
                    if ((*(char *)(param_1 + 0x4c0) != '\0') && (plVar15 != (longlong *)0x0)) {
                      pcVar4 = *(code **)(*plVar15 + 0x48);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419baf21;
                      cVar11 = (*pcVar4)(plVar15);
                      if (cVar11 != '\0') {
                        *(undefined4 *)((longlong)aiStackX_8 + lVar14) = 1;
                        iVar27 = 2;
                        *(undefined4 *)((longlong)aiStackX_8 + lVar14 + 4) = 2;
                      }
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419baf3d;
                    FUN_140583360(auStack_2198);
                    lVar20 = _DAT_142e98bc8;
                    uStack_21d0 = (undefined **)_DAT_142e98bc8;
                    puVar25 = (undefined4 *)0x0;
                    *(undefined8 *)(&stack0x00000048 + lVar14) = 0;
                    *(undefined8 *)(&stack0x00000050 + lVar14) = 0;
                    *(undefined8 *)(&stack0x00000058 + lVar14) = 0;
                    uStack_21e0 = _DAT_142c0a268;
                    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
                       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
                      lVar30 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
                      uStack_21e0 = (undefined **)
                                    ((ulonglong)
                                     *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x4a +
                                              lVar30) + lVar30);
                    }
                    uStack_21d8 = 0;
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bafaa;
                    iStack_2190 = iVar27 + 1;
                    FUN_140033dd0(&stack0x00000048 + lVar14,0,&uStack_21e0);
                    uStack_21e0 = _DAT_142c0a268;
                    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
                       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
                      lVar30 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
                      uStack_21e0 = (undefined **)
                                    ((ulonglong)
                                     *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x52 +
                                              lVar30) + lVar30);
                    }
                    uStack_21d8 = 0;
                    puVar31 = *(undefined4 **)(&stack0x00000050 + lVar14);
                    if (puStack_21f8 == puVar31) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb018;
                      FUN_140033dd0(&stack0x00000048 + lVar14,puVar31,&uStack_21e0);
                      puVar31 = *(undefined4 **)(&stack0x00000050 + lVar14);
                    }
                    else {
                      uStack_21e0._4_4_ = (undefined4)((ulonglong)uStack_21e0 >> 0x20);
                      *puVar31 = (undefined4)uStack_21e0;
                      puVar31[1] = uStack_21e0._4_4_;
                      puVar31[2] = 0;
                      puVar31[3] = uStack_21d4;
                      puVar31 = puVar31 + 4;
                      *(undefined4 **)(&stack0x00000050 + lVar14) = puVar31;
                    }
                    *(undefined **)(&stack0x00000038 + lVar14) = &UNK_14258bfa8;
                    *(undefined8 *)(&stack0x00000040 + lVar14) = 0;
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb048;
                      EnterCriticalSection(0x142e9a720);
                    }
                    if (_DAT_1434c86a0 == _DAT_1434c8698) {
                      *(undefined8 *)(&stack0x00000040 + lVar14) = 0;
                      puVar16 = puVar25;
                    }
                    else {
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb06e;
                      puVar16 = (undefined4 *)FUN_140011170(0x1434c8668);
                      *(undefined4 **)(&stack0x00000040 + lVar14) = puVar16;
                    }
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb08c;
                      LeaveCriticalSection(0x142e9a720);
                      puVar16 = *(undefined4 **)(&stack0x00000040 + lVar14);
                    }
                    uVar21 = *(undefined8 *)(*(longlong *)(param_1 + 0x498) + 0x18);
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb0b2;
                      EnterCriticalSection(0x142e9a720);
                      puVar16 = *(undefined4 **)(&stack0x00000040 + lVar14);
                    }
                    if (puVar16 == (undefined4 *)0x0) {
                      uVar13 = 0x14000;
                    }
                    else {
                      uVar13 = *puVar16;
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb0d4;
                    puVar17 = (undefined8 *)FUN_140011050(0x1434c8620,uVar13,1);
                    if (puVar17 != (undefined8 *)0x0) {
                      *puVar17 = uVar21;
                    }
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb0f2;
                      LeaveCriticalSection(0x142e9a720);
                    }
                    *(undefined8 *)((longlong)&lStackX_20 + lVar14) = 0;
                    puVar5 = *(uint **)(lVar20 + 0x30);
                    if ((puVar5 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                      uVar28 = *puVar5;
                      if ((_DAT_1434c8630 != 0) && (uVar28 < _DAT_1434c8660)) {
                        puVar25 = *(undefined4 **)(_DAT_1434c8630 + (ulonglong)uVar28 * 8);
                      }
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb142;
                    uStack_21e0 = (undefined **)puVar25;
                    func_0x00014002fda0(&ppuStack_f8,&uStack_21e0,(longlong)&lStackX_20 + lVar14);
                    ppuVar9 = ppuStack_f0;
                    for (ppuVar22 = ppuStack_f8; ppuVar22 != ppuVar9;
                        ppuVar22 = (undefined **)ppuVar22[1]) {
                      plVar35 = (longlong *)*ppuVar22;
                      if (plVar35 != (longlong *)0x0) {
                        pcVar4 = *(code **)(*plVar35 + 0x48);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb171;
                        cVar11 = (*pcVar4)(plVar35);
                        if ((cVar11 != '\0') &&
                           (plVar35 != *(longlong **)(*(longlong *)(param_1 + 0x498) + 0x18))) {
                          if (_DAT_142e9a6ec != 0) {
                            *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb198;
                            EnterCriticalSection(0x142e9a720);
                          }
                          if (*(undefined4 **)(&stack0x00000040 + lVar14) == (undefined4 *)0x0) {
                            uVar13 = 0x14000;
                          }
                          else {
                            uVar13 = **(undefined4 **)(&stack0x00000040 + lVar14);
                          }
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb1b8;
                          plVar18 = (longlong *)FUN_140011050(0x1434c8620,uVar13,1);
                          if (plVar18 != (longlong *)0x0) {
                            *plVar18 = (longlong)plVar35;
                          }
                          if (_DAT_142e9a6ec != 0) {
                            *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb1d6;
                            LeaveCriticalSection(0x142e9a720);
                          }
                        }
                      }
                      lVar20 = (longlong)uStack_21d0;
                    }
                    plVar35 = (longlong *)(param_1 + 0x4a0);
                    uStack_21d0 = _DAT_142c0a268;
                    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
                       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
                      lVar30 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
                      uStack_21d0 = (undefined **)
                                    ((ulonglong)
                                     *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x4c +
                                              lVar30) + lVar30);
                    }
                    uStack_21c8 = 0;
                    if (puStack_21f8 == puVar31) {
                      *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb252;
                      FUN_140033dd0(&stack0x00000048 + lVar14,puVar31,&uStack_21d0);
                    }
                    else {
                      uStack_21d0._4_4_ = (undefined4)((ulonglong)uStack_21d0 >> 0x20);
                      *puVar31 = (undefined4)uStack_21d0;
                      puVar31[1] = uStack_21d0._4_4_;
                      puVar31[2] = 0;
                      puVar31[3] = uStack_21c4;
                      *(undefined4 **)(&stack0x00000050 + lVar14) = puVar31 + 4;
                    }
                    *(undefined **)(&stack0x00000028 + lVar14) = &UNK_142578a30;
                    uVar21 = 0;
                    *(undefined8 *)(&stack0x00000030 + lVar14) = 0;
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb27a;
                      EnterCriticalSection(0x142e9a720);
                    }
                    if (_DAT_1434c86a0 == _DAT_1434c8698) {
                      *(undefined8 *)(&stack0x00000030 + lVar14) = 0;
                    }
                    else {
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb29d;
                      uVar23 = FUN_140011170(0x1434c8668);
                      *(undefined8 *)(&stack0x00000030 + lVar14) = uVar23;
                    }
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb2b7;
                      LeaveCriticalSection(0x142e9a720);
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb2c5;
                    FUN_14001a0c0(&stack0x00000028 + lVar14,plVar35);
                    plVar18 = (longlong *)(param_1 + 0x498);
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb2d9;
                    FUN_14001a0c0(&stack0x00000028 + lVar14,plVar18);
                    uStack_21d0 = (undefined **)0x0;
                    if ((*(uint **)(lVar20 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                      uVar28 = **(uint **)(lVar20 + 0x40);
                      if ((_DAT_1434c8630 != 0) && (uVar28 < _DAT_1434c8660)) {
                        uVar21 = *(undefined8 *)(_DAT_1434c8630 + (ulonglong)uVar28 * 8);
                      }
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb327;
                    uStack_21e0 = (undefined **)uVar21;
                    func_0x00014002fda0(&ppuStack_f8,&uStack_21e0,&uStack_21d0);
                    for (ppuVar22 = ppuStack_f8; ppuVar22 != ppuStack_f0;
                        ppuVar22 = (undefined **)ppuVar22[1]) {
                      plVar26 = (longlong *)*ppuVar22;
                      if (plVar26 != (longlong *)0x0) {
                        pcVar4 = *(code **)(*plVar26 + 0x48);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb359;
                        cVar11 = (*pcVar4)(plVar26);
                        if (((cVar11 != '\0') && (plVar26 != (longlong *)*plVar18)) &&
                           (plVar26 != (longlong *)*plVar35)) {
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb37c;
                          cVar11 = FUN_1417116d0(plVar26);
                          if ((cVar11 != '\v') &&
                             (plVar19 = (longlong *)plVar26[2], plVar19 != (longlong *)0x0)) {
                            pcVar4 = *(code **)(*plVar19 + 0x48);
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb392;
                            cVar11 = (*pcVar4)(plVar19);
                            if ((cVar11 != '\0') && (2 < (byte)((char)plVar19[1] - 0xcU))) {
                              if (_DAT_142e9a6ec != 0) {
                                *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb3b6;
                                EnterCriticalSection(0x142e9a720);
                              }
                              if (*(undefined4 **)(&stack0x00000030 + lVar14) == (undefined4 *)0x0)
                              {
                                uVar13 = 0x14000;
                              }
                              else {
                                uVar13 = **(undefined4 **)(&stack0x00000030 + lVar14);
                              }
                              *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb3d6;
                              plVar19 = (longlong *)FUN_140011050(0x1434c8620,uVar13,1);
                              if (plVar19 != (longlong *)0x0) {
                                *plVar19 = (longlong)plVar26;
                              }
                              if (_DAT_142e9a6ec != 0) {
                                *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb3f4;
                                LeaveCriticalSection(0x142e9a720);
                              }
                            }
                          }
                        }
                      }
                      lVar36 = lStack_21b0;
                    }
                    iVar27 = 0;
                    ppuStack_f8 = (undefined **)(&stack0x00000038 + lVar14);
                    ppuStack_f0 = (undefined **)(&stack0x00000028 + lVar14);
                    puStack_78 = &UNK_1426a84e0;
                    ppuStack_40 = &puStack_78;
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb45a;
                    uStack_70 = ppuStack_f8;
                    uStack_68 = (undefined1 *)ppuStack_f0;
                    FUN_1400e7200(auStack_168,&stack0x00000048 + lVar14);
                    ppuStack_f8 = (undefined **)&UNK_1426a84a8;
                    ppuStack_f0 = &puStack_78;
                    pppuStack_c0 = &ppuStack_f8;
                    uStack_80 = (undefined ***)0x0;
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb49f;
                    uStack_80 = (undefined ***)(*_DAT_1426a84b0)(&ppuStack_f8,&ppuStack_b8);
                    if (pppuStack_c0 != (undefined ***)0x0) {
                      pcVar4 = (code *)(*pppuStack_c0)[4];
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb4cb;
                      (*pcVar4)(pppuStack_c0,pppuStack_c0 != &ppuStack_f8);
                      pppuStack_c0 = (undefined ***)0x0;
                    }
                    if (pppuStack_118 != (undefined ***)0x0) {
                      if (pppuStack_118 == appuStack_150) {
                        pcVar4 = (code *)(*pppuStack_118)[1];
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb504;
                        pppuStack_c0 = (undefined ***)(*pcVar4)(pppuStack_118,&ppuStack_f8);
                        if (pppuStack_118 != (undefined ***)0x0) {
                          pcVar4 = (code *)(*pppuStack_118)[4];
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb52d;
                          (*pcVar4)(pppuStack_118,
                                    CONCAT71((int7)((ulonglong)appuStack_150 >> 8),
                                             pppuStack_118 != appuStack_150));
                          pppuStack_118 = (undefined ***)0x0;
                        }
                      }
                      else {
                        pppuStack_c0 = pppuStack_118;
                        pppuStack_118 = (undefined ***)0x0;
                      }
                    }
                    pppuVar10 = uStack_80;
                    if (uStack_80 != (undefined ***)0x0) {
                      if (uStack_80 == &ppuStack_b8) {
                        pcVar4 = (code *)(*uStack_80)[1];
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb573;
                        pppuStack_118 = (undefined ***)(*pcVar4)(uStack_80,appuStack_150);
                        if (uStack_80 != (undefined ***)0x0) {
                          pcVar4 = (code *)(*uStack_80)[4];
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb599;
                          (*pcVar4)(uStack_80,
                                    CONCAT71((int7)((ulonglong)&ppuStack_b8 >> 8),
                                             uStack_80 != &ppuStack_b8));
                          uStack_80 = (undefined ***)0x0;
                        }
                      }
                      else {
                        uStack_80 = (undefined ***)0x0;
                        pppuStack_118 = pppuVar10;
                      }
                    }
                    if (uStack_80 != (undefined ***)0x0) {
                      pcVar4 = (code *)(*uStack_80)[4];
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb5d5;
                      (*pcVar4)(uStack_80,
                                CONCAT71((int7)((ulonglong)&ppuStack_b8 >> 8),
                                         uStack_80 != &ppuStack_b8));
                    }
                    if (pppuStack_c0 != (undefined ***)0x0) {
                      pcVar4 = (code *)(*pppuStack_c0)[4];
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb5f7;
                      (*pcVar4)(pppuStack_c0,pppuStack_c0 != &ppuStack_f8);
                    }
                    lStack_110 = *(longlong *)(lVar36 + 0x478);
                    *(undefined8 *)((longlong)afStackX_10 + lVar14) = 0;
                    if ((*(longlong *)(lStack_110 + 0x1d8) != 0) &&
                       (lVar20 = *(longlong *)(*(longlong *)(lStack_110 + 0x1d8) + 0x1b0),
                       lVar20 != 0)) {
                      fVar37 = 0.0;
                      *(undefined4 *)((longlong)afStackX_10 + lVar14) = 0;
                      fVar38 = 0.0;
                      *(undefined4 *)((longlong)afStackX_10 + lVar14 + 4) = 0;
                      do {
                        if (0x1d < iVar27) break;
                        fVar1 = *(float *)(lVar20 + 0x24);
                        fVar37 = fVar37 + *(float *)(lVar20 + 0x20);
                        *(float *)((longlong)afStackX_10 + lVar14) = fVar37;
                        fVar38 = fVar38 + fVar1;
                        *(float *)((longlong)afStackX_10 + lVar14 + 4) = fVar38;
                        lVar20 = *(longlong *)(lVar20 + 8);
                        iVar27 = iVar27 + 1;
                      } while (lVar20 != 0);
                    }
                    lStack_108 = (longlong)afStackX_10 + lVar14;
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb682;
                    func_0x000141388c20(0x142edbb60);
                    lVar20 = *plVar35;
                    plVar26 = *(longlong **)(lVar20 + 0x10);
                    if (plVar26 == (longlong *)0x0) {
LAB_1419bb6a7:
                      bVar7 = false;
                    }
                    else {
                      pcVar4 = *(code **)(*plVar26 + 0x48);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb694;
                      cVar11 = (*pcVar4)();
                      if ((cVar11 == '\0') || (*(char *)(*(longlong *)(lVar20 + 0x10) + 8) != '\n'))
                      goto LAB_1419bb6a7;
                      bVar7 = true;
                    }
                    lVar20 = **(longlong **)(unaff_GS_OFFSET + 0x58);
                    *(longlong *)((longlong)&lStackX_20 + lVar14) = lVar20;
                    plVar26 = *(longlong **)((longlong)&lStackX_18 + lVar14);
LAB_1419bb6c0:
                    do {
                      ppuStack_f8 = _DAT_142c0a268;
                      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
                         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
                        lVar30 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
                        ppuStack_f8 = (undefined **)
                                      ((ulonglong)
                                       *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd8
                                                + lVar30) + lVar30);
                      }
                      ppuStack_e8 = _DAT_142c0a268;
                      if ((*(int *)((longlong)aiStackX_8 + lVar14 + 4) + 1U < 3) ||
                         (plVar26 = *(longlong **)((longlong)&lStackX_18 + lVar14),
                         plVar26 == (longlong *)0x0)) {
LAB_1419bb7b8:
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb7c9;
                        ppuStack_f0 = (undefined **)FUN_1417daf60(0x142c64398,0xda);
                      }
                      else {
                        pcVar4 = *(code **)(*plVar26 + 0x48);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb72f;
                        cVar11 = (*pcVar4)(plVar26);
                        if (cVar11 == '\0') goto LAB_1419bb7b8;
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb73c;
                        uVar21 = FUN_1417f4470();
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb744;
                        ppuVar22 = (undefined **)FUN_140014490(uVar21);
                        uVar2 = *(undefined2 *)((longlong)plVar26 + 10);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb755;
                        uVar21 = func_0x000141720370(0x3b55,uVar2);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb769;
                        FUN_1417daf60(0x142c64398,0xd9);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb771;
                        uVar23 = FUN_140014c70();
                        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar14) = uVar21;
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb78a;
                        FUN_140014c50(uVar23,ppuVar22,0x2000);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb7a2;
                        ppuStack_f0 = ppuVar22;
                        ppuStack_e8 = (undefined **)FUN_1417daf60(0x142c64398,0xda);
                        lVar20 = *(longlong *)((longlong)&lStackX_20 + lVar14);
                        plVar26 = *(longlong **)((longlong)&lStackX_18 + lVar14);
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb7dc;
                      FUN_141720240(&DAT_142c64650);
                      _DAT_142c67198 = *(undefined2 *)(*plVar35 + 8);
                      _DAT_142c6719a = CONCAT62(_DAT_142c6719c,*(undefined2 *)(*plVar18 + 8));
                      if (*(longlong **)(lVar36 + 0x4b8) != (longlong *)0x0) {
                        pcVar4 = *(code **)(**(longlong **)(lVar36 + 0x4b8) + 0x48);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb80c;
                        cVar11 = (*pcVar4)();
                        if (cVar11 != '\0') {
                          _DAT_142c671d4 = *(undefined2 *)(*(longlong *)(lVar36 + 0x4b8) + 8);
                        }
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb82b;
                      cVar11 = func_0x000141713ee0(plStack_21b8);
                      if (cVar11 == '\0') {
                        uVar2 = *(undefined2 *)(*(longlong *)(lVar36 + 0x4b0) + 10);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb844;
                        uVar21 = func_0x000141720370(0x3b55,uVar2);
                        *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb856;
                        FUN_14171fea0(&DAT_142c64650,uVar21,0);
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb865;
                      psVar24 = (short *)FUN_14171cec0(&DAT_142c64650);
                      if (*(int *)(lVar20 + 4) < _DAT_142e99204) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb884;
                        FUN_141228924(&DAT_142e99204);
                        if (_DAT_142e99204 == -1) {
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb899;
                          FUN_141228cf0(&UNK_141fa7bf0);
                          *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bb8a5;
                          FUN_1412288c4(&DAT_142e99204);
                        }
                      }
                      uVar34 = 0;
                      if (psVar24 != (short *)0x0) {
                        sVar3 = *psVar24;
                        uVar34 = 0;
                        psVar8 = psVar24;
                        while (sVar3 != 0) {
                          psVar8 = psVar8 + 1;
                          uVar34 = (ulonglong)((int)uVar34 + 1);
                          sVar3 = *psVar8;
                        }
                      }
                      uVar32 = 0xfff;
                      if (uVar34 < 0xfff) {
                        uVar32 = uVar34;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb8dd;
                      FUN_140014c70();
                      uVar28 = 0;
                      if (psVar24 != (short *)0x0) {
                        sVar3 = *psVar24;
                        psVar8 = psVar24;
                        while (sVar3 != 0) {
                          psVar8 = psVar8 + 1;
                          uVar28 = uVar28 + 1;
                          sVar3 = *psVar8;
                        }
                      }
                      if ((ulonglong)uVar28 + 1 <= uVar32) {
                        uVar32 = (ulonglong)uVar28 + 1;
                      }
                      uVar28 = 0;
                      if (uVar32 != 0) {
                        lVar20 = (longlong)asStack_2180 - (longlong)psVar24;
                        do {
                          *(short *)((longlong)psVar24 + lVar20) = *psVar24;
                          psVar24 = psVar24 + 1;
                          uVar28 = uVar28 + 1;
                        } while (uVar28 < uVar32);
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb944;
                      iVar27 = FUN_140596db0(&ppuStack_f8,auStack_2198);
                      if ((iVar27 != 0) && (iVar27 != *(int *)((longlong)aiStackX_8 + lVar14))) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb95c;
                        FUN_141720240(&DAT_142c64650);
                        _DAT_142c67198 = *(undefined2 *)(*plVar18 + 8);
                        _DAT_142c6719a = 0;
                        uVar21 = 0xebbd;
LAB_1419bb9e7:
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb9f3;
                        uVar21 = FUN_14171cec0(&DAT_142c64650,uVar21);
                        (&stack0x00000000)[lVar14] = 0;
                        *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0x7fffffff;
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bba14;
                        iVar12 = FUN_140016710(uVar21,0x4d0,0x4ac);
                        if (iVar12 != 0) break;
                        lVar20 = *(longlong *)((longlong)&lStackX_20 + lVar14);
                        goto LAB_1419bb6c0;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb988;
                      FUN_141720240(&DAT_142c64650);
                      if (bVar7) {
                        _DAT_142c67198 = *(undefined2 *)(*plVar18 + 8);
                        _DAT_142c6719a = 0;
                        if (iVar27 == 0) {
                          uVar2 = *(undefined2 *)(*(longlong *)(lVar36 + 0x4b0) + 10);
                        }
                        else {
                          uVar2 = *(undefined2 *)((longlong)plVar26 + 10);
                        }
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb9c8;
                        uVar21 = func_0x000141720370(0x3b55,uVar2);
                        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar14) = 0;
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bb9e2;
                        FUN_14171ff10(&DAT_142c64650,uVar21,0);
                        uVar21 = 0xebbb;
                        goto LAB_1419bb9e7;
                      }
                      _DAT_142c67198 = *(undefined2 *)(*plVar35 + 8);
                      uVar21 = 0;
                      _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar18 + 8);
                      if (iVar27 == 0) {
                        uVar2 = *(undefined2 *)(*(longlong *)(lVar36 + 0x4b0) + 10);
                      }
                      else {
                        uVar2 = *(undefined2 *)((longlong)plVar26 + 10);
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bba70;
                      uVar23 = func_0x000141720370(0x3b55,uVar2);
                      *(undefined8 *)(&stack0xfffffffffffffff8 + lVar14) = uVar21;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bba87;
                      FUN_14171ff10(&DAT_142c64650,uVar23,0);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bba98;
                      uVar21 = FUN_14171cec0(&DAT_142c64650,0xebbc);
                      (&stack0x00000000)[lVar14] = 0;
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0x7fffffff;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbab9;
                      iVar12 = FUN_140016710(uVar21,0x4d0,0x4ac);
                      lVar20 = *(longlong *)((longlong)&lStackX_20 + lVar14);
                    } while (iVar12 == 0);
                    if (iVar27 == 0) {
                      if (*(undefined1 **)(lVar36 + 0x520) != (undefined1 *)0x0) {
                        **(undefined1 **)(lVar36 + 0x520) = 1;
                      }
LAB_1419bbb18:
                      *(undefined1 *)(lVar36 + 0x4c0) = 0;
                    }
                    else if (iVar27 == *(int *)((longlong)aiStackX_8 + lVar14)) {
                      if (*(undefined1 **)(lVar36 + 0x520) != (undefined1 *)0x0) {
                        **(undefined1 **)(lVar36 + 0x520) = 1;
                      }
                      if (*(undefined1 **)(lVar36 + 0x528) != (undefined1 *)0x0) {
                        **(undefined1 **)(lVar36 + 0x528) = 1;
                      }
                    }
                    else if (iVar27 == *(int *)((longlong)aiStackX_8 + lVar14 + 4)) {
                      if (*(undefined1 **)(lVar36 + 0x520) != (undefined1 *)0x0) {
                        **(undefined1 **)(lVar36 + 0x520) = 0;
                      }
                      goto LAB_1419bbb18;
                    }
                    if (ppuStack_40 != (undefined **)0x0) {
                      pcVar4 = *(code **)(*ppuStack_40 + 0x20);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbb3f;
                      (*pcVar4)(ppuStack_40,
                                CONCAT71((int7)((ulonglong)&puStack_78 >> 8),
                                         ppuStack_40 != &puStack_78));
                      ppuStack_40 = (undefined **)0x0;
                    }
                    *(undefined **)(&stack0x00000028 + lVar14) = &UNK_142578a30;
                    puVar25 = *(undefined4 **)(&stack0x00000030 + lVar14);
                    if ((puVar25 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                      if (_DAT_142e9a6ec != 0) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbb7c;
                        EnterCriticalSection(0x142e9a720);
                        puVar25 = *(undefined4 **)(&stack0x00000030 + lVar14);
                      }
                      if (puVar25 == (undefined4 *)0x0) {
                        uVar13 = 0x14000;
                      }
                      else {
                        uVar13 = *puVar25;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbb9b;
                      FUN_140015010(0x1434c8620,uVar13);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbbac;
                      FUN_140015180(0x1434c8668,*(undefined8 *)(&stack0x00000030 + lVar14));
                      if (_DAT_142e9a6ec != 0) {
                        *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bbbc2;
                        LeaveCriticalSection(0x142e9a720);
                      }
                    }
                    *(undefined8 *)(&stack0x00000030 + lVar14) = 0;
                    *(undefined **)(&stack0x00000038 + lVar14) = &UNK_14258bfa8;
                    puVar25 = *(undefined4 **)(&stack0x00000040 + lVar14);
                    if ((puVar25 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                      if (_DAT_142e9a6ec != 0) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbbfd;
                        EnterCriticalSection(0x142e9a720);
                        puVar25 = *(undefined4 **)(&stack0x00000040 + lVar14);
                      }
                      if (puVar25 == (undefined4 *)0x0) {
                        uVar13 = 0x14000;
                      }
                      else {
                        uVar13 = *puVar25;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbc1e;
                      FUN_140015010(0x1434c8620,uVar13);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbc2f;
                      FUN_140015180(0x1434c8668,*(undefined8 *)(&stack0x00000040 + lVar14));
                      if (_DAT_142e9a6ec != 0) {
                        *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bbc45;
                        LeaveCriticalSection(0x142e9a720);
                      }
                    }
                    *(undefined8 *)(&stack0x00000040 + lVar14) = 0;
                    lVar20 = *(longlong *)(&stack0x00000048 + lVar14);
                    if (lVar20 != 0) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbc59;
                      lVar30 = FUN_140014ed0();
                      plVar35 = *(longlong **)(lVar30 + 0x28);
                      pcVar4 = *(code **)(*plVar35 + 0x58);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbc66;
                      (*pcVar4)(plVar35,lVar20);
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbc73;
                    FUN_140583420(auStack_168);
                    plVar15 = *(longlong **)((longlong)&lStackX_18 + lVar14);
                    plVar18 = plStack_21b8;
                    plVar26 = uStack_21c0;
                  }
                }
                plVar35 = (longlong *)(param_1 + 0x498);
                plVar19 = (longlong *)(param_1 + 0x4a0);
                if (*(char *)(lVar36 + 0x4c0) == '\0') {
LAB_1419bbd24:
                  if ((*(char **)(lVar36 + 0x520) == (char *)0x0) ||
                     (**(char **)(lVar36 + 0x520) == '\0')) {
                    lVar20 = *plVar35;
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbfba;
                    cVar11 = FUN_1417b0580(lVar20);
                    if (cVar11 != '\0') {
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 1;
                      *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bbfe4;
                      FUN_141565f40(_DAT_142e99738 + 0x140,0x43,0,0);
                    }
                    lVar20 = *plVar35;
                    lVar30 = *plVar19;
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbff0;
                    iVar27 = FUN_1417a8270(lVar30,lVar20);
                    lVar20 = *plVar19;
                    if (iVar27 == 0) {
                      plVar15 = (longlong *)0x0;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc110;
                      iVar27 = FUN_1417a8270(lVar20,plVar26);
                      plVar33 = plVar26;
                      if (iVar27 == 0) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc12b;
                        FUN_14170ffd0(plVar18,&ppuStack_b8);
                        *(undefined ***)(&stack0x00000050 + lVar14) = ppuStack_b0;
                        *(undefined **)(&stack0x00000048 + lVar14) = &UNK_1425955f8;
                        ppuStack_f8 = (undefined **)&UNK_1425955f8;
                        ppuStack_f0 = ppuStack_90;
                        ppuStack_e8 = ppuStack_88;
                        uStack_e0 = (undefined1)uStack_80;
                        uStack_df = uStack_80._1_1_;
joined_r0x0001419bc1a3:
                        if (ppuStack_b0 != ppuStack_90) {
                          plVar18 = (longlong *)*ppuStack_b0;
                          lVar20 = *plVar19;
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc1be;
                          iVar27 = FUN_1417a8270(lVar20,plVar18);
                          if (iVar27 != 0) {
                            plVar15 = plVar18;
                          }
                          do {
                            ppuStack_b0 = *(undefined ***)
                                           (*(longlong *)(&stack0x00000050 + lVar14) + 8);
                            *(undefined ***)(&stack0x00000050 + lVar14) = ppuStack_b0;
                            if (ppuStack_b0 == ppuStack_a8) goto joined_r0x0001419bc1a3;
                            pcVar4 = *(code **)(*(longlong *)(&stack0x00000048 + lVar14) + 8);
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc1f4;
                            cVar11 = (*pcVar4)(&stack0x00000048 + lVar14,ppuStack_b0);
                          } while (cVar11 == '\0');
                          ppuStack_b0 = *(undefined ***)(&stack0x00000050 + lVar14);
                          goto joined_r0x0001419bc1a3;
                        }
                        *(undefined **)(&stack0x00000048 + lVar14) = &UNK_142595628;
                        plVar33 = plVar15;
                      }
                      if (plVar33 != (longlong *)0x0) {
                        pcVar4 = *(code **)(*plVar33 + 0x48);
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc220;
                        cVar11 = (*pcVar4)(plVar33);
                        if (cVar11 != '\0') {
                          lVar20 = *plVar19;
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc236;
                          plVar26 = (longlong *)FUN_141795d90(lVar20,plVar33,0);
                          plVar18 = (longlong *)0x0;
                          if (plVar26 != (longlong *)0x0) {
                            pcVar4 = *(code **)(*plVar26 + 0x48);
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc24d;
                            cVar11 = (*pcVar4)(plVar26);
                            plVar18 = (longlong *)0x0;
                            if (cVar11 != '\0') {
                              plVar18 = (longlong *)plVar26[4];
                            }
                          }
                          (&stack0x00000000)[lVar14] = 0;
                          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0xffffffff;
                          lVar20 = *plVar35;
                          lVar30 = *plVar19;
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc27a;
                          uVar13 = FUN_1415689c0(_DAT_142e99738,0x41,lVar30,lVar20);
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc288;
                          FUN_141720240(&DAT_142c64650);
                          _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                          _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                          if (plVar18 != (longlong *)0x0) {
                            pcVar4 = *(code **)(*plVar18 + 0x48);
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc2c4;
                            cVar11 = (*pcVar4)(plVar18);
                            if (cVar11 != '\0') {
                              _DAT_142c6719a = CONCAT22((short)plVar18[1],_DAT_142c6719a);
                            }
                          }
                          _DAT_142c6719a = CONCAT24((short)plVar33[1],_DAT_142c6719a);
                          lVar20 = *plVar19;
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc2f2;
                          FUN_141ca1280(lVar36,lVar20,0x4e214,uVar13);
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc2fe;
                          FUN_141720240(&DAT_142c64650);
                          _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                          _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                          if (plVar18 != (longlong *)0x0) {
                            pcVar4 = *(code **)(*plVar18 + 0x48);
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc339;
                            cVar11 = (*pcVar4)(plVar18);
                            if (cVar11 != '\0') {
                              _DAT_142c6719a = CONCAT22((short)plVar18[1],_DAT_142c6719a);
                            }
                          }
                          _DAT_142c6719a = CONCAT24((short)plVar33[1],_DAT_142c6719a);
                          uVar34 = 0;
                          uVar13 = 0x4e215;
                          goto LAB_1419bc4d0;
                        }
                      }
                      (&stack0xfffffffffffffff8)[lVar14] = 0;
                      lVar20 = *plVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc377;
                      cVar11 = FUN_1417b05c0(plVar26,lVar20,1,0);
                      (&stack0x00000000)[lVar14] = 0;
                      lVar20 = *plVar35;
                      lVar30 = *plVar19;
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0xffffffff;
                      if (cVar11 == '\0') {
                        if (*(longlong *)(lVar36 + 0x538) == 0) {
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc464;
                          uVar28 = FUN_1415689c0(_DAT_142e99738,0x98,lVar30,lVar20);
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc472;
                          FUN_141720240(&DAT_142c64650);
                          _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                          _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                          lVar20 = *plVar19;
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc4a8;
                          cVar11 = FUN_14009f020(lVar20);
                          if (cVar11 == '\0') {
                            lVar20 = *plVar19;
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc4bc;
                            cVar11 = FUN_1400153a0(lVar20);
                            uVar29 = 0x6690a;
                            uVar13 = 0x4e216;
                            goto LAB_1419bc4c7;
                          }
                          uVar13 = 0x668c6;
LAB_1419bc4cd:
                          uVar34 = (ulonglong)uVar28;
                        }
                        else {
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc408;
                          uVar28 = FUN_1415689c0(_DAT_142e99738,0x98,lVar30,lVar20);
                          uVar34 = (ulonglong)uVar28;
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc417;
                          FUN_141720240(&DAT_142c64650);
                          _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                          _DAT_142c6719a =
                               CONCAT22(*(undefined2 *)(*(longlong *)(lVar36 + 0x538) + 8),
                                        *(undefined2 *)(*plVar35 + 8));
                          _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
                          uVar34 = uVar34 & 0xffffffff;
                          uVar13 = 0x4e211;
                        }
                      }
                      else {
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc3a0;
                        uVar28 = FUN_1415689c0(_DAT_142e99738,0x41,lVar30,lVar20);
                        uVar34 = (ulonglong)uVar28;
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc3af;
                        FUN_141720240(&DAT_142c64650);
                        _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                        _DAT_142c6719a = CONCAT22((short)plVar26[1],*(undefined2 *)(*plVar35 + 8));
                        _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
                        uVar34 = uVar34 & 0xffffffff;
                        uVar13 = 0x4288cf;
                      }
                    }
                    else {
                      lVar30 = *plVar35;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc007;
                      lVar30 = FUN_141795d90(lVar20,lVar30,0);
                      lVar20 = 0;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc016;
                      cVar11 = FUN_1416e7940(lVar30);
                      if (cVar11 != '\0') {
                        lVar20 = *(longlong *)(lVar30 + 0x20);
                      }
                      (&stack0x00000000)[lVar14] = 0;
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0xffffffff;
                      lVar30 = *plVar35;
                      lVar6 = *plVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc043;
                      uVar13 = FUN_1415689c0(_DAT_142e99738,0x42,lVar6,lVar30);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc051;
                      FUN_141720240(&DAT_142c64650);
                      _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                      _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc085;
                      cVar11 = FUN_1416e7940(lVar20);
                      if (cVar11 != '\0') {
                        _DAT_142c6719a = CONCAT22(*(undefined2 *)(lVar20 + 8),_DAT_142c6719a);
                      }
                      lVar30 = *plVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc0a8;
                      FUN_141ca1280(lVar36,lVar30,0x4e212,uVar13);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc0b4;
                      FUN_141720240(&DAT_142c64650);
                      _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                      _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc0e7;
                      cVar11 = FUN_1416e7940(lVar20);
                      if (cVar11 != '\0') {
                        _DAT_142c6719a = CONCAT22(*(undefined2 *)(lVar20 + 8),_DAT_142c6719a);
                      }
                      uVar34 = 0;
                      uVar13 = 0x4e213;
                    }
                  }
                  else {
                    lVar20 = *plVar35;
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbd46;
                    cVar11 = FUN_1417b0580(lVar20);
                    if (cVar11 != '\0') {
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 1;
                      *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bbd70;
                      FUN_141565f40(_DAT_142e99738 + 0x140,0x3e,0,0);
                    }
                    if (*(char *)(lVar36 + 0x548) == '\0') {
                      if (*(longlong *)(lVar36 + 0x540) == 0) {
                        lVar20 = *plVar35;
                        lVar30 = *plVar19;
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbe81;
                        FUN_141746fd0(&uStack_21c0,lVar30,lVar20);
                        iVar27 = uStack_21c0._4_4_;
                        (&stack0x00000000)[lVar14] = 0;
                        lVar20 = *plVar35;
                        lVar30 = *plVar19;
                        *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0xffffffff;
                        if (iVar27 < 4) {
                          if (iVar27 < 2) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbf53;
                            uVar28 = FUN_1415689c0(_DAT_142e99738,0x97,lVar30,lVar20);
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbf61;
                            FUN_141720240(&DAT_142c64650);
                            _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                            _DAT_142c6719a =
                                 CONCAT22((short)plVar26[1],*(undefined2 *)(*plVar35 + 8));
                            _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
                            lVar20 = *plVar35;
                            *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbfa1;
                            cVar11 = FUN_14009f150(lVar20);
                            uVar29 = 0x428833;
                            uVar13 = 0x4e210;
LAB_1419bc4c7:
                            if (cVar11 != '\0') {
                              uVar13 = uVar29;
                            }
                            goto LAB_1419bc4cd;
                          }
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbf03;
                          uVar28 = FUN_1415689c0(_DAT_142e99738,0x97,lVar30,lVar20);
                          uVar34 = (ulonglong)uVar28;
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbf12;
                          FUN_141720240(&DAT_142c64650);
                          _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                          _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                          uVar34 = uVar34 & 0xffffffff;
                          uVar13 = 0x42887a;
                        }
                        else {
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbeae;
                          uVar28 = FUN_1415689c0(_DAT_142e99738,0x97,lVar30,lVar20);
                          uVar34 = (ulonglong)uVar28;
                          *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbebd;
                          FUN_141720240(&DAT_142c64650);
                          _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                          _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                          uVar34 = uVar34 & 0xffffffff;
                          uVar13 = 0x428879;
                        }
                      }
                      else {
                        (&stack0x00000000)[lVar14] = 0;
                        *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0xffffffff;
                        lVar20 = *plVar35;
                        lVar30 = *plVar19;
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbe19;
                        uVar28 = FUN_1415689c0(_DAT_142e99738,0x97,lVar30,lVar20);
                        uVar34 = (ulonglong)uVar28;
                        *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbe28;
                        FUN_141720240(&DAT_142c64650);
                        _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                        _DAT_142c6719a =
                             CONCAT22(*(undefined2 *)(*(longlong *)(lVar36 + 0x540) + 8),
                                      *(undefined2 *)(*plVar35 + 8));
                        _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
                        uVar34 = uVar34 & 0xffffffff;
                        uVar13 = 0x4e20f;
                      }
                    }
                    else {
                      (&stack0x00000000)[lVar14] = 0;
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0xffffffff;
                      lVar20 = *plVar35;
                      lVar30 = *plVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbd9f;
                      uVar28 = FUN_1415689c0(_DAT_142e99738,0x97,lVar30,lVar20);
                      uVar34 = (ulonglong)uVar28;
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbdae;
                      FUN_141720240(&DAT_142c64650);
                      _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                      _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                      uVar34 = uVar34 & 0xffffffff;
                      uVar13 = 0x428834;
                    }
                  }
                }
                else {
                  if ((*(char **)(lVar36 + 0x520) == (char *)0x0) ||
                     (**(char **)(lVar36 + 0x520) == '\0')) {
                    lVar20 = *plVar19;
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbca7;
                    cVar11 = FUN_1417b0580(lVar20);
                    if (cVar11 != '\0') goto LAB_1419bbd24;
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbcb7;
                  FUN_141720240(&DAT_142c64650);
                  _DAT_142c67198 = *(undefined2 *)(*plVar19 + 8);
                  _DAT_142c6719a = (ulonglong)*(ushort *)(*plVar35 + 8);
                  if (plVar15 != (longlong *)0x0) {
                    pcVar4 = *(code **)(*plVar15 + 0x48);
                    *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbcf2;
                    cVar11 = (*pcVar4)(plVar15);
                    if (cVar11 != '\0') {
                      uVar2 = *(undefined2 *)((longlong)plVar15 + 10);
                      *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bbd04;
                      uVar21 = func_0x000141720370(0x3b55,uVar2);
                      *(undefined1 **)((longlong)&uStack_30 + lVar14) = &LAB_1419bbd16;
                      FUN_14171fea0(&DAT_142c64650,uVar21,0);
                    }
                  }
                  uVar34 = 0;
                  uVar13 = 0x4e20e;
                }
LAB_1419bc4d0:
                lVar20 = *plVar19;
                *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc4db;
                FUN_141ca1280(lVar36,lVar20,uVar13,uVar34);
                *(undefined4 *)(lVar36 + 0x530) = 6;
                goto LAB_1419bc4f3;
              }
            }
          }
        }
      }
    }
  }
  *(undefined4 *)(param_1 + 0x530) = 8;
LAB_1419bc4f3:
  *(undefined8 *)((longlong)&uStack_30 + lVar14) = 0x1419bc502;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar14));
  return;
}

