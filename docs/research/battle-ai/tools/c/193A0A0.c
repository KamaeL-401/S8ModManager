
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14193a0a0(longlong *param_1,longlong *param_2,longlong *param_3,longlong param_4,
                  undefined8 param_5,char param_6)

{
  code *pcVar1;
  longlong *plVar2;
  undefined4 *puVar3;
  byte bVar4;
  char cVar5;
  char cVar6;
  byte bVar7;
  undefined1 uVar8;
  byte bVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  longlong lVar15;
  longlong *plVar16;
  longlong lVar17;
  longlong lVar18;
  ulonglong uVar19;
  longlong *plVar20;
  undefined4 uVar21;
  uint unaff_EDI;
  short *psVar22;
  uint uVar23;
  bool bVar24;
  float fVar25;
  undefined8 extraout_XMM0_Qa;
  undefined8 extraout_XMM0_Qa_00;
  undefined8 extraout_XMM0_Qa_01;
  undefined8 extraout_XMM0_Qa_02;
  undefined8 extraout_XMM0_Qa_03;
  undefined8 extraout_XMM0_Qa_04;
  undefined8 extraout_XMM0_Qa_05;
  undefined8 extraout_XMM0_Qa_06;
  undefined8 extraout_XMM0_Qa_07;
  undefined8 extraout_XMM0_Qa_08;
  undefined8 uVar26;
  undefined8 extraout_XMM0_Qa_09;
  undefined8 extraout_XMM0_Qa_10;
  undefined1 auStackX_8 [8];
  undefined8 auStackX_10 [3];
  char cStack_11a8;
  char cStack_11a7;
  char cStack_11a6;
  longlong lStack_11a0;
  uint uStack_1198;
  uint uStack_1194;
  undefined4 uStack_1190;
  int iStack_118c;
  uint uStack_1188;
  uint uStack_1180;
  longlong *plStack_1178;
  longlong lStack_1170;
  undefined8 uStack_1168;
  short *psStack_1160;
  longlong *plStack_1158;
  longlong *plStack_1150;
  longlong *plStack_1148;
  longlong lStack_1140;
  undefined8 uStack_1138;
  undefined1 uStack_1130;
  uint uStack_112c;
  short **ppsStack_1128;
  byte bStack_1120;
  undefined1 auStack_1118 [8];
  longlong *plStack_1110;
  undefined8 uStack_1108;
  undefined *puStack_1100;
  undefined4 *puStack_10f8;
  undefined8 uStack_10f0;
  longlong *plStack_10e8;
  char cStack_10e0;
  int iStack_10dc;
  undefined2 uStack_10d8;
  char *pcStack_10d0;
  char *pcStack_10c8;
  undefined *puStack_10b8;
  undefined4 *puStack_10b0;
  undefined *puStack_10a8;
  longlong lStack_10a0;
  uint *puStack_1080;
  undefined **ppuStack_1070;
  undefined8 uStack_1068;
  short asStack_1058 [2048];
  ulonglong uStack_58;
  undefined8 uStack_48;
  
  uStack_48 = 0x14193a0bf;
  lVar15 = FUN_141229490();
  uVar26 = param_5;
  lVar15 = -lVar15;
  uStack_1068 = 0xfffffffffffffffe;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc0 + lVar15);
  uStack_1168 = param_5;
  lStack_11a0 = param_4;
  if (param_1[3] == param_2[3]) goto LAB_14193b12f;
  cStack_11a8 = '\0';
  cStack_11a7 = '\0';
  uVar12 = unaff_EDI & 0xffffff00;
  uStack_1180 = uVar12;
  if ((longlong *)param_3[2] != (longlong *)0x0) {
    pcVar1 = *(code **)(*(longlong *)param_3[2] + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a12a;
    cVar5 = (*pcVar1)();
    if (((cVar5 != '\0') && (*(char *)(param_3[2] + 8) == '\x02')) &&
       ((longlong *)param_1[2] != (longlong *)0x0)) {
      pcVar1 = *(code **)(*(longlong *)param_1[2] + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a147;
      cVar5 = (*pcVar1)();
      if ((cVar5 != '\0') && (*(char *)(param_1[2] + 8) == '\n')) {
        uVar12 = (uint)(param_6 != '\0');
        uStack_1180 = (uint)(param_6 != '\0');
      }
    }
  }
  auStack_1118[0] = 0;
  uVar10 = 0;
  plStack_1110 = (longlong *)0x0;
  uStack_1108 = 0;
  puStack_1100 = &UNK_142578a30;
  puStack_10f8 = (undefined4 *)0x0;
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a18e;
  FUN_140010d10(&puStack_1100);
  uStack_10f0 = 0;
  plStack_10e8 = (longlong *)0x0;
  cStack_10e0 = '\0';
  iStack_10dc = 0;
  pcStack_10d0 = &cStack_11a8;
  pcStack_10c8 = &cStack_11a7;
  plStack_1158 = (longlong *)0x0;
  plStack_1150 = (longlong *)0x0;
  plStack_1148 = (longlong *)0x0;
  lStack_1140 = 0;
  uStack_1130 = 0;
  uStack_1138 = 0;
  uStack_112c = 0;
  ppsStack_1128 = (short **)0x0;
  bStack_1120 = 0;
  uStack_10d8 = 0;
  uStack_1188 = 0;
  pcVar1 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a1e4;
  cVar5 = (*pcVar1)(param_1);
  if ((cVar5 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    pcVar1 = *(code **)(*param_2 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a201;
    cVar5 = (*pcVar1)(param_2);
    if ((cVar5 != '\0') &&
       ((param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0) && ((char)uVar12 == '\0'))))
    goto LAB_14193a21a;
  }
  else {
LAB_14193a21a:
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a228;
    uVar10 = FUN_1418cd3a0(param_1,param_2,param_4);
    uVar10 = uVar10 & 0xff;
    uStack_1188 = uVar10;
  }
  uStack_1198 = 0;
  if (((byte)(*(char *)(param_4 + 8) - 2U) < 0x16) && (0x16 < (byte)(*(char *)(param_4 + 8) - 1U)))
  {
LAB_14193b158:
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b15d;
    FUN_140584f70();
LAB_14193b15e:
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b163;
    FUN_140584f70();
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  (&stack0xfffffffffffffff8)[lVar15] = (char)uVar12;
  *(uint **)(&stack0xffffffffffffffe8 + lVar15) = &uStack_1198;
  *(undefined8 *)(&stack0xffffffffffffffe0 + lVar15) = uVar26;
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a28a;
  cStack_11a8 = FUN_141939f40(param_1,param_2);
  uStack_1194 = uStack_1194 & 0xffffff00;
  pcVar1 = *(code **)(*param_2 + 0x48);
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a29a;
  cVar5 = (*pcVar1)(param_2);
  uVar26 = extraout_XMM0_Qa;
  if (((cVar5 != '\0') && (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
     (((uStack_1198 < 9 && ((0x141U >> (uStack_1198 & 0x1f) & 1) != 0)) ||
      ((cStack_11a8 != '\0' && ((uStack_1198 == 2 || (uStack_1198 == 5)))))))) {
    auStack_1118[0] = 1;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a2f1;
    plStack_1110 = param_2;
    FUN_141740030(auStack_1118);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a2fa;
    iVar11 = FUN_14173ecc0(auStack_1118);
    uVar26 = extraout_XMM0_Qa_00;
    if (iVar11 != 0) {
      if (cStack_10e0 == '\x01') {
        if (((iStack_10dc == 7) && (uStack_1198 != 2)) && (2 < uStack_1198 - 5)) {
          uStack_1194 = CONCAT31(uStack_1194._1_3_,1);
          cStack_11a8 = '\x01';
        }
      }
      else if (cStack_10e0 == '\x06') {
        plVar20 = (longlong *)param_2[3];
        if (plVar20 == (longlong *)0x0) {
LAB_14193a362:
          lVar17 = 0;
        }
        else {
          pcVar1 = *(code **)(*plVar20 + 0x48);
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a353;
          cVar5 = (*pcVar1)(plVar20);
          if (cVar5 == '\0') goto LAB_14193a362;
          lVar17 = plVar20[0x18];
        }
        puStack_10b8 = &UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193a387;
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_10b0 = (undefined4 *)0x0;
        }
        else {
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a3a9;
          puStack_10b0 = (undefined4 *)FUN_140011170(0x1434c8668);
        }
        puVar3 = puStack_10b0;
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a3c6;
          LeaveCriticalSection(0x142e9a720);
        }
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a3d5;
        FUN_1417b8c00(lVar17,2,&puStack_10b8);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a3e4;
        iVar11 = FUN_14174bcd0(lVar17,param_2,&puStack_10b8);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a3ef;
        cVar5 = FUN_1417b0580(param_2);
        if (cVar5 == '\0') {
          iVar13 = 0;
          uVar26 = extraout_XMM0_Qa_01;
        }
        else {
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a3fb;
          iVar13 = FUN_14174bc20(param_1);
          uVar26 = extraout_XMM0_Qa_02;
        }
        if (cStack_11a8 != '\0') {
          uStack_1190 = 0x10101;
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a41e;
          cVar5 = FUN_1417b4570(param_1,plStack_10e8,&uStack_1190);
          uVar26 = extraout_XMM0_Qa_03;
          if ((cVar5 == '\0') && (uStack_1194 = uStack_1194 & 0xff, iVar13 + iVar11 < 100)) {
            uStack_1194 = 2;
          }
        }
        if ((puVar3 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193a45f;
            EnterCriticalSection(0x142e9a720);
          }
          uVar21 = *puVar3;
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a46d;
          FUN_140015010(0x1434c8620,uVar21);
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a47c;
          uVar26 = FUN_140015180(0x1434c8668,puVar3);
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a492;
            uVar26 = LeaveCriticalSection(0x142e9a720);
          }
        }
      }
    }
  }
  if ((char)uVar10 != '\0') {
    pcVar1 = *(code **)(*param_1 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a4a1;
    cVar5 = (*pcVar1)(param_1);
    uVar26 = extraout_XMM0_Qa_04;
    if ((cVar5 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      if (cStack_11a8 == '\0') {
        uStack_1188 = uStack_1188 & 0xffffff00;
      }
      else {
        uStack_1188 = uVar10;
        if (uStack_1198 != 0) {
          uStack_1188 = 0;
        }
      }
    }
  }
  plVar20 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar20 == (longlong *)0x0) {
LAB_14193a5f3:
    uVar12 = 0xffffffff;
    lVar17 = lStack_11a0;
  }
  else {
    pcVar1 = *(code **)(*plVar20 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a4f6;
    cVar5 = (*pcVar1)(plVar20);
    uVar26 = extraout_XMM0_Qa_05;
    if (cVar5 == '\0') goto LAB_14193a5f3;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a508;
    plVar16 = (longlong *)FUN_1419269e0(param_3,0);
    plVar2 = (longlong *)param_3[3];
    uVar26 = extraout_XMM0_Qa_06;
    if (plVar2 != (longlong *)0x0) {
      pcVar1 = *(code **)(*plVar2 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a51d;
      cVar5 = (*pcVar1)(plVar2);
      uVar26 = extraout_XMM0_Qa_07;
      if ((cVar5 != '\0') && (((char)plVar2[0x3c] != '\0' || ((*(byte *)(plVar2 + 0x51) & 4) != 0)))
         ) {
        plVar16 = *(longlong **)(param_3[3] + 0xc0);
      }
    }
    if ((((param_3 == plVar20) || (param_2 == plVar20)) || (plVar16 == plVar20)) ||
       ((param_3[4] != plVar20[4] || (param_3[3] != plVar20[3])))) goto LAB_14193a5f3;
    bVar9 = *(byte *)(_DAT_142e98bc8 + 0x63bb);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a584;
    lVar17 = FUN_140685840();
    uVar26 = extraout_XMM0_Qa_08;
    if ((*(int *)(lVar17 + 0x33c) < (int)(uint)bVar9) ||
       ((short)plVar20[0x15] == *(short *)(_DAT_142e98bc8 + 0x72d0))) goto LAB_14193a5f3;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a5b2;
    uVar26 = FUN_141746fd0(&uStack_1190,plVar16,plVar20);
    if (iStack_118c < 2) goto LAB_14193a5f3;
    uStack_1190 = 0x1010101;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a5ce;
    cVar5 = FUN_1417b4570(plVar16,plVar20,&uStack_1190);
    lVar17 = lStack_11a0;
    uVar26 = extraout_XMM0_Qa_09;
    if (cVar5 != '\0') goto LAB_14193a5f3;
    *(longlong *)(&stack0xffffffffffffffe0 + lVar15) = lStack_11a0;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a5e9;
    uVar12 = FUN_1418cc3b0(param_1,param_2,param_3);
    uVar12 = uVar12 & 0xff;
    uVar26 = extraout_XMM0_Qa_10;
  }
  plStack_1178 = (longlong *)0x0;
  lStack_1170 = 0;
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a60d;
  plStack_1178 = (longlong *)FUN_1400b4a00(uVar26,0,0);
  cVar5 = param_6;
  psStack_1160 = asStack_1058;
  psVar22 = asStack_1058;
  for (lVar18 = 0x1000; lVar18 != 0; lVar18 = lVar18 + -1) {
    *(undefined1 *)psVar22 = 0;
    psVar22 = (short *)((longlong)psVar22 + 1);
  }
  if ((param_6 == '\0') && (*(char *)(_DAT_142e98bc8 + 0x7280) == '\0')) {
    uVar8 = 0;
  }
  else {
    uVar8 = 1;
  }
  (&stack0xfffffffffffffff0)[lVar15] = uVar8;
  *(longlong ***)(&stack0xffffffffffffffe8 + lVar15) = &plStack_1178;
  *(undefined8 *)(&stack0xffffffffffffffe0 + lVar15) = uStack_1168;
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a675;
  cVar6 = FUN_1418cd5e0(param_1,param_2,param_3,lVar17);
  if (cVar6 == '\0') {
    if ((cVar5 == '\0') && (*(char *)(_DAT_142e98bc8 + 0x7280) == '\0')) {
      uVar26 = 0;
    }
    else {
      uVar26 = 1;
    }
    (&stack0x00000038)[lVar15] = 0;
    *(undefined8 *)(&param_6 + lVar15) = 0;
    *(undefined8 *)((longlong)&param_5 + lVar15) = 0;
    *(undefined8 *)((longlong)auStackX_10 + lVar15 + 0x10) = 0;
    *(longlong **)((longlong)auStackX_10 + lVar15 + 8) = param_1;
    *(undefined8 *)((longlong)auStackX_10 + lVar15) = 0;
    auStackX_8[lVar15] = 0;
    *(undefined1 *)((longlong)auStackX_10 + lVar15 + -0x10) = 0;
    (&stack0xfffffffffffffff8)[lVar15] = 0;
    (&stack0xfffffffffffffff0)[lVar15] = 0;
    (&stack0xffffffffffffffe8)[lVar15] = 0;
    *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a6ea;
    cVar6 = FUN_141929990(param_3,param_2,uVar26,&plStack_1178);
  }
  if (lStack_1170 != 0) {
    (&stack0xffffffffffffffe0)[lVar15] = 0;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a709;
    FUN_1400b3e80(&plStack_1178,0,1);
    plVar20 = (longlong *)*plStack_1178;
    *plStack_1178 = (longlong)plStack_1178;
    plStack_1178[1] = (longlong)plStack_1178;
    lStack_1170 = 0;
    if (plVar20 != plStack_1178) {
      do {
        plVar2 = (longlong *)*plVar20;
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a73f;
        FUN_1400b3de0(plVar20 + 0x40e);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a745;
        lVar17 = FUN_140014ed0();
        plVar16 = *(longlong **)(lVar17 + 0x28);
        pcVar1 = *(code **)(*plVar16 + 0x58);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a752;
        (*pcVar1)(plVar16,plVar20);
        plVar20 = plVar2;
      } while (plVar2 != plStack_1178);
    }
  }
  lStack_1140 = lStack_11a0;
  uStack_1130 = (undefined1)uStack_1188;
  uStack_1188 = uStack_1198;
  uStack_112c = uStack_1198;
  uStack_1138 = uStack_1168;
  ppsStack_1128 = &psStack_1160;
  uStack_10d8 = CONCAT11((char)uStack_1180,(char)uStack_1194);
  uStack_1180 = (uint)bStack_1120;
  if (uVar12 == 1) {
    uStack_1180 = 1;
  }
  bStack_1120 = (byte)uStack_1180;
  plStack_1158 = param_2;
  plStack_1150 = param_1;
  plStack_1148 = param_3;
  if (*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) {
    pcVar1 = *(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a7ce;
    cVar5 = (*pcVar1)();
    if (cVar5 != '\0') {
      if (param_2 == (longlong *)0x0) {
LAB_14193a7f8:
        pcVar1 = *(code **)(*param_1 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a801;
        cVar5 = (*pcVar1)(param_1);
        if ((cVar5 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
          lVar17 = param_2[3];
          plVar20 = (longlong *)param_2[4];
          lVar18 = 0;
          if ((*(char *)(lVar17 + 0x1e0) == '\0') && ((*(byte *)(lVar17 + 0x288) & 4) == 0)) {
            if (plVar20 != (longlong *)0x0) {
              pcVar1 = *(code **)(*plVar20 + 0x48);
              *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a83e;
              cVar5 = (*pcVar1)(plVar20);
              if (cVar5 != '\0') {
                lVar18 = plVar20[0x13];
              }
            }
          }
          else {
            lVar18 = *(longlong *)(lVar17 + 0xc0);
          }
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a85a;
          cVar5 = FUN_1417b0580(lVar18);
          if (cVar5 == '\0') {
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a866;
            cVar5 = FUN_1417b0580(param_3);
            if ((cVar5 == '\0') && ((char)uStack_1180 == '\0')) goto LAB_14193a8cc;
          }
        }
      }
      else {
        pcVar1 = *(code **)(*param_2 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a7e4;
        cVar5 = (*pcVar1)(param_2);
        if ((cVar5 == '\0') || (param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0)))
        goto LAB_14193a7f8;
      }
      if ((byte)(cVar6 - 2U) < 2) {
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a87c;
        lVar17 = FUN_14000f0b0();
        lVar17 = *(longlong *)(lVar17 + 0x48);
        if (lVar17 != 0) {
          puStack_10a8 = &UNK_14269fc80;
          ppuStack_1070 = &puStack_10a8;
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a8ad;
          lStack_10a0 = lVar17;
          uVar26 = FUN_14000f0b0();
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a8c0;
          FUN_1405f9480(uVar26);
          *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193a8c8;
          FUN_141be4fd0(lVar17);
        }
      }
    }
  }
LAB_14193a8cc:
  lVar17 = lStack_11a0;
  if (cStack_11a7 != '\0') {
    uVar19 = (ulonglong)(byte)(*(char *)(lStack_11a0 + 8) - 1);
    if ((byte)(*(char *)(lStack_11a0 + 8) - 2U) < 0x16) {
      if (0x16 < uVar19) goto LAB_14193b15e;
      lVar17 = *(longlong *)(_DAT_142e98bc8 + 0x546d60 + uVar19 * 8);
    }
    else {
      lVar17 = 0;
    }
  }
  cStack_11a6 = '\0';
  if (((byte)(cVar6 - 2U) < 2) && (cStack_11a8 != '\0')) {
    plVar20 = (longlong *)param_3[4];
    if (plVar20 == (longlong *)0x0) {
LAB_14193a940:
      plVar20 = (longlong *)0x0;
    }
    else {
      pcVar1 = *(code **)(*plVar20 + 0x48);
      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a933;
      cVar5 = (*pcVar1)(plVar20);
      if (cVar5 == '\0') goto LAB_14193a940;
      plVar20 = (longlong *)plVar20[0x13];
    }
    pcVar1 = *(code **)(*param_2 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a94d;
    cVar5 = (*pcVar1)(param_2);
    if ((cVar5 == '\0') || (param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      if (plVar20 != (longlong *)0x0) {
        pcVar1 = *(code **)(*plVar20 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a96f;
        cVar5 = (*pcVar1)(plVar20);
        if ((cVar5 != '\0') && (plVar20 == *(longlong **)(_DAT_142e98bc8 + 0xe0)))
        goto LAB_14193a983;
      }
    }
    else {
LAB_14193a983:
      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a98b;
      cVar5 = FUN_14009f020(param_1);
      if (cVar5 != '\0') {
        (&stack0xffffffffffffffe8)[lVar15] = 0;
        *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0xffffffff;
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a9ac;
        cStack_11a6 = FUN_141760c40(6,param_1,0,0);
      }
    }
  }
  if ((cVar6 == '\x01') || (uVar12 == 0)) {
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b0b1;
    FUN_14192a140(param_3,0,param_6,0);
  }
  else {
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a9d4;
    FUN_1418cf350(cStack_11a8,param_1,param_2,param_3);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193a9ea;
    FUN_14192a140(param_3,param_2,param_6,0);
    if ((uStack_1188 != 1) && ((byte)(cVar6 - 2U) < 2)) {
      *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193aa03;
      FUN_1417b5eb0(param_2,param_1);
    }
    if ((byte)(cVar6 - 2U) < 2) {
      if (cStack_11a8 != '\0') {
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193aa27;
        FUN_1405db600(&puStack_10a8);
        bVar9 = *(byte *)(lVar17 + 8);
        if ((byte)(bVar9 - 1) < 0x16) {
          if (0x16 < (ulonglong)bVar9) {
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b157;
            FUN_140584f70();
            goto LAB_14193b158;
          }
          uVar26 = *(undefined8 *)(_DAT_142e98bc8 + 0x546d60 + (ulonglong)bVar9 * 8);
        }
        else {
          uVar26 = 0;
        }
        *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = uStack_1168;
        *(undefined8 *)(&stack0xffffffffffffffe0 + lVar15) = uVar26;
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193aa78;
        FUN_141750ce0(param_1,param_2,0,&puStack_10a8);
        plVar20 = plStack_10e8;
        if (plStack_10e8 != (longlong *)0x0) {
          pcVar1 = *(code **)(*plStack_10e8 + 0x48);
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193aa8e;
          cVar5 = (*pcVar1)(plStack_10e8);
          if ((cVar5 != '\0') && ((char)uStack_1194 == '\x02')) {
            bVar9 = *(byte *)((longlong)plVar20 + 0x119);
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193aaad;
            lVar17 = FUN_140685840();
            bVar4 = (byte)iStack_10dc;
            if ((byte)((byte)iStack_10dc - 1) < 5) {
              bVar7 = *(byte *)((ulonglong)(byte)iStack_10dc + 0xa9 + (longlong)plVar20);
            }
            else {
              bVar7 = 0;
            }
            fVar25 = (float)bVar7 *
                     (_DAT_1427aace8 - (float)*(int *)(lVar17 + 0x2d90) * (float)bVar9) *
                     _DAT_1427aa48c;
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ab19;
            iVar11 = FUN_141795f20(plVar20,(byte)iStack_10dc,0,0);
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ab2c;
            uStack_1188 = FUN_14175c360(plStack_10e8,bVar4,0);
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ab3c;
            uStack_1180 = FUN_14175c6a0(plStack_10e8,bVar4);
            if (bVar4 == 1) {
              *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ab4e;
              iVar13 = FUN_14175c1b0(plStack_10e8);
            }
            else {
              iVar13 = 0;
            }
            iVar11 = (int)fVar25 + iVar13 + uStack_1180 + uStack_1188 + iVar11;
            if (iVar11 < 2) {
              iVar11 = 1;
            }
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ab6d;
            lVar17 = FUN_140685840();
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ab75;
            lVar18 = FUN_140685840();
            iVar11 = ((*(int *)(lVar18 + 0x348) * iVar11 + 100) * *(int *)(lVar17 + 0x344)) / 100;
            pcVar1 = *(code **)(*param_1 + 0x48);
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193aba4;
            cVar5 = (*pcVar1)(param_1);
            if (cVar5 != '\0') {
              if ((longlong *)param_1[2] != (longlong *)0x0) {
                pcVar1 = *(code **)(*(longlong *)param_1[2] + 0x48);
                *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193abbb;
                cVar5 = (*pcVar1)();
                if ((cVar5 != '\0') && (*(char *)(param_1[2] + 8) == '\x01')) goto LAB_14193ac99;
              }
              if ((longlong *)param_1[2] != (longlong *)0x0) {
                pcVar1 = *(code **)(*(longlong *)param_1[2] + 0x48);
                *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193abdc;
                cVar5 = (*pcVar1)();
                if ((cVar5 != '\0') && (*(char *)(param_1[2] + 8) == '\b')) goto LAB_14193ac99;
              }
              if ((longlong *)param_1[2] != (longlong *)0x0) {
                pcVar1 = *(code **)(*(longlong *)param_1[2] + 0x48);
                *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193abfd;
                cVar5 = (*pcVar1)();
                if ((cVar5 != '\0') && (*(char *)(param_1[2] + 8) == '\n')) goto LAB_14193ac99;
              }
              if ((longlong *)param_1[2] != (longlong *)0x0) {
                pcVar1 = *(code **)(*(longlong *)param_1[2] + 0x48);
                *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ac1e;
                cVar5 = (*pcVar1)();
                if ((cVar5 != '\0') && (*(char *)(param_1[2] + 8) == '\v')) goto LAB_14193ac99;
              }
              if ((longlong *)param_1[3] != (longlong *)0x0) {
                pcVar1 = *(code **)(*(longlong *)param_1[3] + 0x48);
                *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ac3b;
                cVar5 = (*pcVar1)();
                if (cVar5 != '\0') {
                  pcVar1 = *(code **)(*param_1 + 0x48);
                  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ac48;
                  cVar5 = (*pcVar1)(param_1);
                  if (((cVar5 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
                     (iVar11 != 0)) {
                    uVar26 = *(undefined8 *)(param_1[3] + 0xc0);
                    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ac76;
                    cVar5 = FUN_1417b6aa0(uVar26,param_1,0);
                    if ((1 < (byte)(cVar5 - 1U)) || (0 < iVar11)) {
                      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ac8a;
                      func_0x00014170fc10(param_1,iVar11);
                      if ((longlong *)param_1[3] != (longlong *)0x0) {
                        pcVar1 = *(code **)(*(longlong *)param_1[3] + 0x48);
                        *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193ac99;
                        (*pcVar1)();
                      }
                    }
                  }
                }
              }
            }
          }
        }
LAB_14193ac99:
        lVar17 = param_2[3];
        plVar20 = (longlong *)param_2[4];
        if ((*(char *)(lVar17 + 0x1e0) == '\0') && ((*(byte *)(lVar17 + 0x288) & 4) == 0)) {
          lVar17 = 0;
          if (plVar20 != (longlong *)0x0) {
            pcVar1 = *(code **)(*plVar20 + 0x48);
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193acc7;
            cVar5 = (*pcVar1)(plVar20);
            lVar17 = 0;
            if (cVar5 != '\0') {
              lVar17 = plVar20[0x13];
            }
          }
        }
        else {
          lVar17 = *(longlong *)(lVar17 + 0xc0);
        }
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193acea;
        FUN_141746fd0(&uStack_1168,lVar17,param_1);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193acef;
        lVar17 = FUN_140685840();
        uVar10 = 0x14000;
        if (puStack_1080 == (uint *)0x0) {
          uVar14 = 0x14000;
        }
        else {
          uVar14 = *puStack_1080;
        }
        uVar23 = (uint)(*(int *)(lVar17 + 0x340) <= uStack_1168._4_4_);
        if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar14 * 8) == 0) {
          if (uVar12 == 1) {
            *(undefined4 *)(&stack0xfffffffffffffff8 + lVar15) = 0;
            (&stack0xfffffffffffffff0)[lVar15] = 1;
            uVar21 = 0x59;
            plVar20 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
          }
          else {
            plVar20 = param_3;
            if ((short)param_2[1] == (short)param_3[1]) {
              *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193aea8;
              uVar8 = FUN_1417b0580(param_3);
              *(uint *)(&stack0xfffffffffffffff8 + lVar15) = uVar23;
              (&stack0xfffffffffffffff0)[lVar15] = uVar8;
              uVar21 = 8;
            }
            else {
              *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ae5b;
              uVar8 = FUN_1417b0580(param_2);
              *(uint *)(&stack0xfffffffffffffff8 + lVar15) = uVar23;
              (&stack0xfffffffffffffff0)[lVar15] = uVar8;
              *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
              *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0;
              *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ae87;
              FUN_141759ca0(param_2,9,0,1);
              *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ae8f;
              uVar8 = FUN_1417b0580(param_3);
              *(uint *)(&stack0xfffffffffffffff8 + lVar15) = uVar23;
              (&stack0xfffffffffffffff0)[lVar15] = uVar8;
              uVar21 = 7;
            }
          }
          *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0;
          *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193aed6;
          FUN_141759ca0(plVar20,uVar21,0,1);
        }
        else if ((short)param_2[1] == (short)param_3[1]) {
          if (puStack_1080 != (uint *)0x0) {
            uVar10 = *puStack_1080;
          }
          uVar19 = *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar10 * 8);
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193aded;
          uVar8 = FUN_1417b0580(param_3);
          *(uint *)(&stack0xfffffffffffffff8 + lVar15) = uVar23;
          (&stack0xfffffffffffffff0)[lVar15] = uVar8;
          *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0;
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ae16;
          FUN_141759ca0(param_3,0xb,0,uVar19 & 0xffffffff);
        }
        else {
          if (puStack_1080 == (uint *)0x0) {
            uVar12 = 0x14000;
          }
          else {
            uVar12 = *puStack_1080;
          }
          uVar19 = *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar12 * 8);
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ad56;
          uVar8 = FUN_1417b0580(param_2);
          *(uint *)(&stack0xfffffffffffffff8 + lVar15) = uVar23;
          (&stack0xfffffffffffffff0)[lVar15] = uVar8;
          *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0;
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ad7f;
          FUN_141759ca0(param_2,0xc,0,uVar19 & 0xffffffff);
          if (puStack_1080 != (uint *)0x0) {
            uVar10 = *puStack_1080;
          }
          uVar19 = *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar10 * 8);
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193ada2;
          uVar8 = FUN_1417b0580(param_3);
          *(uint *)(&stack0xfffffffffffffff8 + lVar15) = uVar23;
          (&stack0xfffffffffffffff0)[lVar15] = uVar8;
          *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0;
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193adc7;
          FUN_141759ca0(param_3,10,0,uVar19 & 0xffffffff);
        }
        pcVar1 = *(code **)(*param_2 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193aedf;
        cVar5 = (*pcVar1)(param_2);
        bVar24 = false;
        if (cVar5 != '\0') {
          bVar24 = param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
        }
        auStackX_8[lVar15] = bVar24;
        *(undefined8 *)((longlong)auStackX_10 + lVar15 + -0x10) = 0;
        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar15) = 0;
        *(undefined4 *)(&stack0xfffffffffffffff0 + lVar15) = 0;
        *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 1;
        *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0;
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193af21;
        FUN_1417b2f20(param_2,2,0x79);
        pcVar1 = *(code **)(*param_2 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193af2a;
        cVar5 = (*pcVar1)(param_2);
        if ((cVar5 != '\0') && (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193af43;
          lVar17 = FUN_140685840();
          *(undefined8 *)(&stack0xfffffffffffffff0 + lVar15) = 0;
          *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          (&stack0xffffffffffffffe0)[lVar15] = 1;
          uVar21 = *(undefined4 *)(lVar17 + 0x338);
          *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193af66;
          FUN_14179e360(param_2,9,uVar21,0);
        }
        plVar20 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
        if ((cStack_11a6 != '\0') && (plVar20 != (longlong *)0x0)) {
          pcVar1 = *(code **)(*plVar20 + 0x48);
          *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193af88;
          cVar5 = (*pcVar1)(plVar20);
          if (cVar5 != '\0') {
            *(uint *)(&stack0xfffffffffffffff8 + lVar15) = uVar23;
            (&stack0xfffffffffffffff0)[lVar15] = 1;
            *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
            *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 0;
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193afb2;
            FUN_141759ca0(plVar20,0x61,0,1);
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193afb7;
            lVar17 = FUN_140685840();
            *(undefined1 *)((longlong)auStackX_10 + lVar15 + -0x10) = 0;
            (&stack0xfffffffffffffff8)[lVar15] = 0;
            (&stack0xfffffffffffffff0)[lVar15] = 0;
            (&stack0xffffffffffffffe8)[lVar15] = 1;
            uVar21 = *(undefined4 *)(lVar17 + 0x2214);
            *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193afdf;
            FUN_1417afc10(plVar20,0,uVar21,0);
          }
        }
        *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193afec;
        FUN_1405db680(&puStack_10a8);
        goto LAB_14193afec;
      }
LAB_14193aff2:
      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193affa;
      cVar5 = FUN_1417b0580(param_1);
      if (cVar5 != '\0') {
        *(byte *)(param_2[3] + 0x288) = *(byte *)(param_2[3] + 0x288) | 1;
      }
    }
    else {
LAB_14193afec:
      if (cStack_11a8 == '\0') goto LAB_14193aff2;
    }
    if ((psStack_1160 != (short *)0x0) && (*psStack_1160 != 0)) {
      uVar26 = 0x43;
      if (cStack_11a8 != '\0') {
        uVar26 = 0x3e;
      }
      *(undefined4 *)(&stack0xffffffffffffffe0 + lVar15) = 1;
      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b04b;
      FUN_141565f40(_DAT_142e99738 + 0x140,uVar26,0,0);
      *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193b059;
      FUN_14000fd60(psStack_1160,0,1);
    }
    (&stack0xffffffffffffffe0)[lVar15] = 0;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b06f;
    FUN_141902dc0(param_3,param_2,0,0);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b077;
    cVar5 = FUN_1417b0580(param_1);
    if (cVar5 != '\0') {
      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b080;
      lVar17 = FUN_140685840();
      bVar9 = *(byte *)(lVar17 + 0x34c);
      if (0x24 < *(byte *)(lVar17 + 0x34c)) {
        bVar9 = 0x24;
      }
      *(byte *)((longlong)param_1 + 0x30a) = bVar9;
    }
  }
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b0bb;
  FUN_1400b4980(&plStack_1178);
  plVar2 = plStack_1178;
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b0c4;
  lVar17 = FUN_140014ed0();
  plVar20 = *(longlong **)(lVar17 + 0x28);
  pcVar1 = *(code **)(*plVar20 + 0x58);
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b0d1;
  (*pcVar1)(plVar20,plVar2);
  puVar3 = puStack_10f8;
  if ((puStack_10f8 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_48 + lVar15) = &LAB_14193b0fb;
      EnterCriticalSection(0x142e9a720);
    }
    uVar21 = *puVar3;
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b109;
    FUN_140015010(0x1434c8620,uVar21);
    *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b118;
    FUN_140015180(0x1434c8668,puVar3);
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b12e;
      LeaveCriticalSection(0x142e9a720);
    }
  }
LAB_14193b12f:
  *(undefined8 *)((longlong)&uStack_48 + lVar15) = 0x14193b13e;
  FUN_1412286e0(uStack_58 ^ (ulonglong)(&stack0xffffffffffffffc0 + lVar15));
  return;
}

