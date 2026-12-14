
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14179efc0(longlong *param_1,undefined1 param_2,byte param_3,undefined1 param_4,
                  undefined8 param_5,char param_6,longlong param_7,int param_8,longlong *param_9,
                  char param_10,byte param_11)

{
  ushort uVar1;
  code *pcVar2;
  longlong *plVar3;
  longlong lVar4;
  char cVar5;
  char cVar6;
  byte bVar7;
  undefined1 uVar8;
  byte bVar9;
  undefined2 uVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  longlong *plVar14;
  undefined8 uVar15;
  longlong *plVar16;
  undefined8 *puVar17;
  longlong *plVar18;
  undefined1 *puVar19;
  longlong *plVar20;
  undefined8 uVar21;
  longlong *plVar22;
  undefined **ppuVar23;
  uint uVar24;
  undefined8 unaff_RBX;
  undefined8 uVar25;
  short sVar26;
  longlong *plVar27;
  ushort uVar28;
  undefined4 uVar29;
  uint uVar30;
  bool bVar31;
  bool bVar32;
  undefined1 auStackX_8 [16];
  byte abStackX_18 [8];
  longlong lStackX_20;
  longlong *plStack_26f8;
  undefined *puStack_26f0;
  uint *puStack_26e8;
  undefined1 uStack_26e0;
  undefined1 uStack_26df;
  undefined2 uStack_26de;
  undefined *puStack_26d8;
  uint *puStack_26d0;
  undefined1 uStack_26c8;
  undefined1 uStack_26c7;
  undefined1 *puStack_26c0;
  undefined8 uStack_26b8;
  undefined *puStack_26b0;
  uint *puStack_26a8;
  longlong *plStack_2690;
  undefined1 auStack_2688 [16];
  longlong *plStack_2678;
  uint *puStack_2670;
  undefined1 auStack_2658 [8];
  undefined *apuStack_2650 [2];
  longlong lStack_2640;
  undefined1 auStack_2638 [8];
  undefined1 auStack_2630 [16];
  undefined8 uStack_2620;
  undefined1 auStack_2618 [32];
  longlong alStack_25f8 [4];
  undefined8 uStack_25d8;
  undefined8 uStack_25c8;
  longlong lStack_25c0;
  undefined8 uStack_25b0;
  undefined4 uStack_25a8;
  undefined4 uStack_25a4;
  undefined4 uStack_25a0;
  undefined8 uStack_2598;
  undefined8 uStack_2590;
  undefined1 auStack_253c [4];
  longlong **pplStack_2538;
  undefined4 uStack_2530;
  undefined4 uStack_24b0;
  undefined1 *puStack_2498;
  undefined1 auStack_2488 [9280];
  ulonglong uStack_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x14179efde;
  lVar12 = FUN_141229490();
  lVar12 = -lVar12;
  uStack_25d8 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002768 + lVar12) = unaff_RBX;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar12);
  *(undefined1 *)((longlong)&param_7 + lVar12 + 5) = param_4;
  abStackX_18[lVar12] = param_3;
  *(undefined1 *)((longlong)&param_7 + lVar12 + 6) = param_2;
  lStack_2640 = param_7;
  plStack_26f8 = param_9;
  plStack_2690 = param_1;
  if (param_1 == (longlong *)0x0) goto LAB_1417a0e8a;
  pcVar2 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f03f;
  cVar5 = (*pcVar2)();
  if (cVar5 == '\0') goto LAB_1417a0e8a;
  lVar13 = param_1[2];
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f051;
  cVar5 = FUN_141792670(lVar13);
  if (cVar5 == '\0') {
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f05d;
    cVar5 = FUN_1417b7ca0(param_1);
    if (cVar5 == '\0') goto LAB_1417a0e8a;
  }
  plVar20 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  plVar16 = (longlong *)0x0;
  plVar27 = plVar16;
  plStack_2678 = plVar20;
  if (plVar20 != (longlong *)0x0) {
    pcVar2 = *(code **)(*plVar20 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f088;
    cVar5 = (*pcVar2)(plVar20);
    if (cVar5 != '\0') {
      plVar27 = (longlong *)plVar20[3];
    }
  }
  *(longlong **)(&param_6 + lVar12) = plVar27;
  plVar14 = plVar16;
  if (plVar20 != (longlong *)0x0) {
    pcVar2 = *(code **)(*plVar20 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f0a8;
    cVar5 = (*pcVar2)(plVar20);
    if (cVar5 != '\0') {
      plVar14 = (longlong *)plVar20[4];
    }
  }
  if (plVar27 == (longlong *)0x0) {
LAB_14179f0de:
    bVar32 = false;
  }
  else {
    pcVar2 = *(code **)(*plVar27 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f0c3;
    cVar5 = (*pcVar2)(plVar27);
    if (((cVar5 == '\0') || ((char)plVar27[0x3c] != '\0')) || ((*(byte *)(plVar27 + 0x51) & 4) != 0)
       ) goto LAB_14179f0de;
    bVar32 = true;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f0e9;
  cVar5 = FUN_1417b0580(param_1);
  *(char *)((longlong)&param_7 + lVar12 + 4) = cVar5;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f0f8;
  cVar6 = FUN_1417b7ca0(param_1);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f104;
  bVar7 = FUN_1417116d0(param_1);
  abStackX_18[lVar12 + 1] = bVar7;
  plVar27 = (longlong *)param_1[3];
  plVar3 = (longlong *)param_1[4];
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f130;
  FUN_1417b9e00((longlong)&param_7 + lVar12,param_1,plVar20,0xfffffc17);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f13e;
  uVar8 = FUN_1417b6aa0(param_1,plVar20,0);
  (&stack0x00000044)[lVar12] = uVar8;
  *(undefined2 *)((longlong)&param_8 + lVar12) = 0;
  *(undefined1 *)((longlong)&param_8 + lVar12 + 2) = 0;
  (&stack0xffffffffffffffe8)[lVar12] = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f165;
  FUN_1417b05c0(param_1,plVar20,0,(longlong)&param_8 + lVar12);
  puStack_26f0 = &UNK_14258c038;
  puStack_26e8 = (uint *)0x0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f17d;
  FUN_140010d10(&puStack_26f0);
  *(undefined1 *)((longlong)&param_5 + lVar12) = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f192;
  func_0x000140595bb0(&puStack_26d8,plVar20,param_1);
  uStack_26c8 = 1;
  puStack_26c0 = (undefined1 *)((longlong)&param_5 + lVar12);
  uStack_26b8 = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f1ac;
  FUN_14178f7d0(&puStack_26d8);
  *(undefined8 *)((longlong)&lStackX_20 + lVar12) = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f1c2;
  func_0x000140010ab0(param_1 + 0x6b,&uStack_26e0);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f1d4;
  FUN_140030340(&puStack_26f0,&uStack_26e0,(longlong)&lStackX_20 + lVar12);
  if (*(char *)((longlong)&param_7 + lVar12 + 6) != '\0') goto LAB_1417a0062;
  if (param_10 != '\0') goto LAB_14179f850;
  if (((cVar5 == '\0') && (bVar7 = abStackX_18[lVar12 + 1], bVar7 != 1)) && (bVar7 != 8)) {
    if ((byte)(bVar7 - 2) < 2) {
LAB_14179f222:
      plVar22 = *(longlong **)(&param_6 + lVar12);
      if ((bVar32) && (plVar22 == plVar27)) goto LAB_14179f2de;
    }
    else {
      bVar7 = *(byte *)((longlong)param_1 + 0x62);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f21a;
      lVar13 = FUN_140685840();
      if (*(int *)(lVar13 + 0x2cc4) <= (int)(uint)bVar7) goto LAB_14179f222;
      plVar22 = *(longlong **)(&param_6 + lVar12);
    }
    if (((3 < (byte)(abStackX_18[lVar12 + 1] - 4)) || (plVar14 != plVar3)) || (!bVar32)) {
      if (plVar22 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar22 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f269;
        cVar5 = (*pcVar2)();
        if (((cVar5 != '\0') && (!bVar32)) && ((plVar14 == plVar3 && (cVar6 == '\0'))))
        goto LAB_14179f2de;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f282;
      lVar13 = FUN_140685840();
      if ((((int)*(char *)((longlong)&param_7 + lVar12 + 1) < *(int *)(lVar13 + 0x2cbc)) ||
          (cVar6 != '\0')) &&
         ((((&stack0x00000044)[lVar12] == '\0' || (cVar6 != '\0')) &&
          (*(char *)((longlong)&param_8 + lVar12 + 2) == '\0')))) {
        if (1 < *(byte *)((longlong)&param_5 + lVar12)) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f2b3;
          lVar13 = FUN_140685840();
          if ((*(int *)(lVar13 + 0x2cc0) <= (int)*(char *)((longlong)&param_7 + lVar12 + 1)) &&
             (cVar6 == '\0')) goto LAB_14179f2de;
        }
        if ((*(uint *)(param_1 + 100) >> 0x12 & 1) == 0) goto LAB_14179f850;
      }
    }
  }
LAB_14179f2de:
  cVar5 = param_6;
  if (param_6 == '\0') {
    if (*(char *)((longlong)&param_7 + lVar12 + 4) == '\0') {
      if (plVar20 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar20 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f304;
        cVar6 = (*pcVar2)(plVar20);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f310;
          cVar6 = FUN_14009f150(plVar20);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f31c;
            cVar6 = FUN_1417b95b0(plVar27);
            if (cVar6 != '\0') {
              *(undefined4 *)(&stack0x00000044 + lVar12) = 0x1000101;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f338;
              cVar6 = FUN_1417b4570(param_1,plVar20,&stack0x00000044 + lVar12);
              if (cVar6 == '\0') goto LAB_14179f372;
            }
          }
        }
      }
      if (1 < *(byte *)((longlong)&param_5 + lVar12)) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f348;
        lVar13 = FUN_140685840();
        if (*(int *)(lVar13 + 0x2cc0) <= (int)*(char *)((longlong)&param_7 + lVar12 + 1))
        goto LAB_14179f372;
      }
      if (*(char *)((longlong)&param_8 + lVar12 + 2) != '\x02') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f361;
        lVar13 = FUN_140685840();
        if ((int)*(char *)((longlong)&param_7 + lVar12 + 1) < *(int *)(lVar13 + 0x2cbc))
        goto LAB_14179f4d2;
      }
    }
LAB_14179f372:
    if (*(char *)((longlong)&param_7 + lVar12 + 5) == '\0') {
      uVar29 = 0xffffffff;
      sVar26 = abStackX_18[lVar12] + 0x90;
      plVar14 = param_1;
      if (plVar27 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar27 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f3a2;
        cVar5 = (*pcVar2)(plVar27);
        if (cVar5 != '\0') {
          plVar14 = (longlong *)plVar27[0x18];
        }
      }
      if (plVar14 == (longlong *)0x0) {
        bVar32 = false;
      }
      else {
        pcVar2 = *(code **)(*plVar14 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f3c4;
        cVar5 = (*pcVar2)(plVar14);
        bVar32 = cVar5 != '\0';
      }
      plVar22 = param_1;
      if (bVar32) {
        plVar22 = plVar14;
      }
      if (((short)param_1[1] == 0x3b8) && ((int)param_1[0xd] == 0x17)) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f3fb;
        plVar14 = (longlong *)FUN_1416e5fd0(_DAT_142e98bc8,0x209);
        if (plVar14 == (longlong *)0x0) {
LAB_14179f41d:
          bVar32 = false;
        }
        else {
          pcVar2 = *(code **)(*plVar14 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f40c;
          cVar5 = (*pcVar2)();
          if ((cVar5 == '\0') || (*(char *)((longlong)plVar14 + 0xf9) == '\0')) goto LAB_14179f41d;
          bVar32 = true;
        }
        bVar31 = false;
        if (*(char *)(_DAT_142e98bc8 + 0x72f0) != '\x03') {
          bVar31 = *(int *)(_DAT_142e98bc8 + 0x72e0) != 0x2cec1;
        }
        if ((bVar32) || (bVar31)) {
LAB_14179f4ac:
          uVar29 = 1;
          sVar26 = 0x33;
        }
      }
      else if (((short)param_1[1] == 0x227) && ((int)param_1[0xd] == 6)) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f47a;
        cVar5 = FUN_14009f150(param_1);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f48a;
          plVar14 = (longlong *)FUN_141775380(plVar27);
          if (plVar14 == (longlong *)0x0) goto LAB_14179f4b1;
          pcVar2 = *(code **)(*plVar14 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f49d;
          cVar5 = (*pcVar2)(plVar14);
          if (cVar5 == '\0') goto LAB_14179f4b1;
          goto LAB_14179f4ac;
        }
      }
LAB_14179f4b1:
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = uVar29;
      lVar13 = param_1[1];
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f4ca;
      FUN_140160fc0((short)lVar13,sVar26,param_1,plVar22);
      cVar5 = param_6;
    }
  }
LAB_14179f4d2:
  lVar13 = param_1[2];
  iVar11 = -1;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f4e8;
  FUN_141720240(&DAT_142c64650);
  bVar7 = abStackX_18[lVar12 + 1];
  switch(bVar7) {
  case 1:
    iVar11 = 0x3a99e;
    goto code_r0x00014179f511;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
    iVar11 = 0x3a99f;
    goto code_r0x00014179f511;
  case 7:
  case 9:
    iVar11 = 0x3a9a0;
    _DAT_142c67198 = (undefined2)param_1[1];
    DAT_142c671c0 = (undefined1)plVar3[1];
    break;
  case 8:
    iVar11 = 0x3a9a1;
code_r0x00014179f511:
    _DAT_142c67198 = (undefined2)param_1[1];
    DAT_142c671c0 = (undefined1)plVar3[1];
    sVar26 = *(short *)(lVar13 + 10);
    *(undefined **)((longlong)&uStack_40 + lVar12) = &UNK_14179f544;
    uVar25 = func_0x0001417165d0(0x142c64340,sVar26 + 0x4bc7);
    *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14179f556;
    FUN_14171fea0(&DAT_142c64650,uVar25,0);
    break;
  case 10:
    iVar11 = 0x3a9a2;
    _DAT_142c67198 = (undefined2)param_1[1];
    DAT_142c671c0 = (undefined1)plVar3[1];
  }
  if (abStackX_18[lVar12] == 0) {
    if (-1 < iVar11) goto LAB_14179f5d8;
  }
  else {
    iVar11 = 0x3a9a2;
    _DAT_142c67198 = (undefined2)param_1[1];
    DAT_142c671c0 = (undefined1)plVar3[1];
LAB_14179f5d8:
    if (cVar5 == '\0') {
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 1;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f603;
      FUN_141565f40(_DAT_142e99738 + 0x140,0x43,0,0);
      uVar25 = 4;
      if (bVar7 == 1) {
        uVar25 = 6;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f622;
      uVar15 = FUN_14171cec0(&DAT_142c64650,iVar11);
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14179f637;
      FUN_140596770(uVar15,0x34,uVar25);
    }
  }
  if (cVar5 == '\0') {
    if (*(byte *)((longlong)&param_5 + lVar12) < 2) {
LAB_14179f658:
      if (*(char *)((longlong)&param_8 + lVar12 + 2) != '\x02') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f664;
        lVar13 = FUN_140685840();
        if ((int)*(char *)((longlong)&param_7 + lVar12 + 1) < *(int *)(lVar13 + 0x2cbc))
        goto LAB_14179f68a;
      }
    }
    else {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f64b;
      lVar13 = FUN_140685840();
      if ((int)*(char *)((longlong)&param_7 + lVar12 + 1) < *(int *)(lVar13 + 0x2cc0))
      goto LAB_14179f658;
    }
    plVar16 = plVar20;
    if (plVar20 == (longlong *)0x0) goto LAB_14179f68a;
    pcVar2 = *(code **)(*plVar20 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f682;
    cVar5 = (*pcVar2)(plVar20);
    if (cVar5 == '\0') goto LAB_14179f68a;
  }
  else {
LAB_14179f68a:
    if (plVar27 != (longlong *)0x0) {
      pcVar2 = *(code **)(*plVar27 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f6a0;
      cVar5 = (*pcVar2)(plVar27);
      if (cVar5 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f6b0;
        cVar5 = FUN_1417b95b0(plVar27);
        if (cVar5 != '\0') {
          bVar7 = *(byte *)((longlong)param_1 + 0x62);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f6c3;
          lVar13 = FUN_140685840();
          if (*(uint *)(lVar13 + 0x2cc8) <= (uint)bVar7) {
            uVar28 = 9999;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f6e1;
            FUN_14170ffd0(plVar27,auStack_2618);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f6ef;
            func_0x0001400b1d60(&puStack_26d8,auStack_2618);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f700;
            func_0x0001400b1d60(&puStack_26b0,alStack_25f8);
            if (puStack_26d0 != puStack_26a8) {
              bVar7 = 0;
              do {
                plVar20 = *(longlong **)puStack_26d0;
                if (plVar20 != (longlong *)0x0) {
                  pcVar2 = *(code **)(*plVar20 + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f723;
                  cVar5 = (*pcVar2)(plVar20);
                  if ((cVar5 != '\0') && (plVar20 != param_1)) {
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f73a;
                    bVar9 = FUN_1417b6aa0(param_1,plVar20,0);
                    if ((byte)(bVar9 - 1) < 2) {
                      uVar1 = *(ushort *)((longlong)plVar20 + 0x34);
                      if (plVar16 == (longlong *)0x0) {
LAB_14179f77d:
                        abStackX_18[lVar12] = bVar9;
                      }
                      else {
                        pcVar2 = *(code **)(*plVar16 + 0x48);
                        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f759;
                        cVar5 = (*pcVar2)(plVar16);
                        if (cVar5 == '\0') goto LAB_14179f77d;
                        if (bVar7 == bVar9) {
                          bVar31 = uVar28 < uVar1;
                          bVar32 = false;
                          if (uVar28 == uVar1) {
                            bVar31 = *(ushort *)(plVar16 + 1) < *(ushort *)(plVar20 + 1);
                            bVar32 = *(ushort *)(plVar16 + 1) == *(ushort *)(plVar20 + 1);
                          }
                          if (!bVar31 && !bVar32) goto LAB_14179f77d;
                          goto LAB_14179f78c;
                        }
                        if (bVar9 != 1) goto LAB_14179f78c;
                      }
                      plVar16 = plVar20;
                      bVar7 = bVar9;
                      uVar28 = uVar1;
                    }
                  }
                }
LAB_14179f78c:
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f795;
                FUN_1400afe20(&puStack_26d8);
                plVar20 = plStack_2678;
              } while (puStack_26d0 != puStack_26a8);
            }
            puStack_26b0 = &UNK_142595628;
            puStack_26d8 = &UNK_142595628;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f7c5;
            func_0x0001400b1220(alStack_25f8);
            *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14179f7ce;
            func_0x0001400b1220(auStack_2618);
          }
        }
      }
    }
  }
  if (plVar16 != (longlong *)0x0) {
    pcVar2 = *(code **)(*plVar16 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f7dc;
    cVar5 = (*pcVar2)(plVar16);
    if ((cVar5 != '\0') && (plStack_26f8 != plVar16)) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f7f2;
      FUN_141720240(&DAT_142c64650);
      lVar13 = plVar16[1];
      *(undefined2 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
      *(undefined2 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
      lVar4 = param_1[1];
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f818;
      func_0x00014171fe20(&DAT_142c64650,(short)lVar13,(short)lVar13,(short)lVar4);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f829;
      uVar25 = FUN_14171cec0(&DAT_142c64650,0x493ec);
      (&stack0x00000000)[lVar12] = 0;
      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar12) = 0xffffffff;
      *(undefined8 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
      *(undefined8 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
      lVar13 = plVar16[1];
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14179f850;
      FUN_1400af530(0,(short)lVar13,uVar25,0);
    }
  }
LAB_14179f850:
  if (*(longlong **)(&param_6 + lVar12) == plVar27) {
    if (abStackX_18[lVar12 + 1] != 2) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f86e;
      iVar11 = FUN_1417af950(param_1);
      if (iVar11 != 3) goto LAB_14179f908;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f883;
    FUN_1400cd7d0(&uStack_25c8);
    uStack_25c8._0_6_ = CONCAT24((short)param_1[1],1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f8a6;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    pcVar2 = *(code **)(_DAT_142c64650 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f8c9;
    uVar25 = (*pcVar2)(&DAT_142c64650,0x4630c5);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f8d1;
    uVar15 = FUN_140014c70();
    *(undefined8 *)(&stack0xffffffffffffffe8 + lVar12) = uVar25;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f8f2;
    FUN_140014c50(uVar15,auStack_253c,0x208,&UNK_142082c6c);
    *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14179f908;
    FUN_141389590(0x142edbb60,&uStack_25c8,1);
  }
LAB_14179f908:
  cVar5 = param_10;
  if (*(char *)((longlong)&param_7 + lVar12 + 4) == '\0') {
LAB_1417a0062:
    plVar16 = (longlong *)0x0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a006a;
    FUN_141336610(param_1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a006f;
    uVar25 = func_0x0001400160b0();
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0077;
    uVar25 = func_0x0001416e7740(uVar25);
    plVar20 = plVar16;
    do {
      uVar30 = (uint)plVar20;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a008b;
      plVar14 = (longlong *)func_0x0001416ed220(uVar25,plVar20);
      if (plVar14 == param_1) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a009d;
        func_0x0001400cfc90(&uStack_26e0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a00a6;
        func_0x0001400cfc80(&uStack_26e0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a00b3;
        func_0x0001416ed240(uVar25,0,plVar20);
        if (uVar30 < 3) {
          *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a00c8;
          func_0x0001416ecf30(uVar25,&uStack_26e0,plVar20);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a00d5;
        func_0x0001416ed1b0(uVar25,0,plVar20);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a00e2;
        func_0x0001416ed160(uVar25,0,plVar20);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a00ed;
        uVar15 = func_0x00014170ea20(uVar25,plVar20);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a00f5;
        cVar5 = FUN_1416e7940(uVar15);
        if (cVar5 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0106;
          FUN_140010af0(&puStack_26d8);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a010f;
          uVar15 = func_0x00014170f8d0(uVar25);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0120;
          FUN_1417b88d0(uVar15,2,&puStack_26d8,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a012e;
          func_0x000140010ab0(&puStack_26d8,(longlong)&lStackX_20 + lVar12);
          *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a013c;
          func_0x000140010aa0(&puStack_26d8,&param_6 + lVar12);
          while( true ) {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a014b;
            cVar5 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&param_6 + lVar12);
            if (cVar5 == '\0') break;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a015d;
            puVar17 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_20 + lVar12);
            plVar14 = (longlong *)*puVar17;
            plVar22 = plVar16;
            if (plVar14 != param_1) {
              while( true ) {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a017a;
                plVar18 = (longlong *)func_0x0001416ed220(uVar25,plVar22);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0185;
                cVar5 = FUN_1416e7940(plVar18);
                if ((cVar5 != '\0') && (plVar14 == plVar18)) break;
                uVar24 = (int)plVar22 + 1;
                plVar22 = (longlong *)(ulonglong)uVar24;
                if (2 < (int)uVar24) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a01a7;
                  func_0x0001416ed240(uVar25,plVar14,plVar20);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a01ac;
                  uVar15 = func_0x0001400160b0();
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a01b4;
                  uVar15 = func_0x0001416e7750(uVar15);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a01bc;
                  uVar15 = func_0x000141710390(uVar15);
                  if (uVar30 < 3) {
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a01d0;
                    func_0x0001416ecf30(uVar25,uVar15,plVar20);
                  }
                  goto LAB_1417a01d1;
                }
              }
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0261;
            func_0x000140014480((longlong)&lStackX_20 + lVar12);
          }
LAB_1417a01d1:
          *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a01da;
          FUN_1400152f0(&puStack_26d8);
        }
      }
      plVar20 = (longlong *)(ulonglong)(uVar30 + 1);
    } while (uVar30 + 1 < 3);
    bVar7 = abStackX_18[lVar12 + 1];
    if (*(char *)((longlong)&param_7 + lVar12 + 5) == '\0') {
      if ((bVar7 == 1) || (bVar7 == 8)) {
        (&stack0xfffffffffffffff8)[lVar12] = 0;
        *(undefined8 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
        (&stack0xffffffffffffffe8)[lVar12] = param_10;
        uVar8 = *(undefined1 *)((longlong)&param_7 + lVar12 + 6);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0485;
        FUN_141773a70(plVar27,1,0,uVar8);
      }
      else if (bVar7 == 2) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a021e;
        uVar25 = FUN_1417100c0(param_1);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a022d;
        cVar6 = FUN_1416e7940(plVar27);
        cVar5 = param_10;
        if ((cVar6 == '\0') || (param_10 != '\0')) {
          bVar32 = true;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0245;
          uVar15 = func_0x000141713cf0(plVar27);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a024d;
          cVar6 = FUN_1417b8470(uVar15);
          bVar32 = cVar6 == '\0';
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a027c;
        FUN_141779170(uVar25,0,1,bVar32);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0284;
        uVar15 = func_0x000141712a70(param_1);
        (&stack0xfffffffffffffff0)[lVar12] = 0;
        (&stack0xffffffffffffffe8)[lVar12] = cVar5;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a029f;
        FUN_1417b1eb0(uVar15,0,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a02a7;
        cVar5 = FUN_1416e7940(uVar25);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a02b7;
          uVar15 = func_0x00014170ff00(uVar25);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a02bf;
          cVar5 = FUN_1417b8470(uVar15);
          if (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a02d3;
            FUN_141720240(&DAT_142c64650);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a02db;
            uVar25 = func_0x00014170ff00(uVar25);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a02e3;
            uVar10 = func_0x000141711640(uVar25);
            *(undefined2 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
            *(undefined2 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0306;
            func_0x00014171fe20(&DAT_142c64650,uVar10,0,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0317;
            uVar25 = func_0x000141720360(&DAT_142c64650,0x3aaa5);
            (&stack0xfffffffffffffff0)[lVar12] = 0;
            *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0331;
            FUN_14000fd60(uVar25,0,0,1);
          }
        }
      }
      else {
        if (bVar7 != 3) goto LAB_1417a048a;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a034c;
        cVar6 = FUN_1416e7940(plVar27);
        cVar5 = param_10;
        if ((cVar6 == '\0') || (param_10 != '\0')) {
          bVar32 = true;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0364;
          uVar25 = FUN_1417100c0(param_1);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a036c;
          uVar25 = func_0x00014170ff00(uVar25);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0374;
          cVar6 = FUN_1417b8470(uVar25);
          bVar32 = cVar6 == '\0';
        }
        (&stack0xfffffffffffffff0)[lVar12] = 0;
        (&stack0xffffffffffffffe8)[lVar12] = bVar32;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a03a0;
        FUN_1417b1eb0(plVar3,0,1,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a03a8;
        uVar25 = func_0x000141713f00(plVar3);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a03b0;
        cVar6 = FUN_1417b8470(uVar25);
        if ((cVar6 != '\0') && (cVar5 == '\0')) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a03cd;
          FUN_141720240(&DAT_142c64650);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a03d5;
          uVar25 = func_0x000141713f00(plVar3);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a03dd;
          uVar10 = func_0x000141711640(uVar25);
          *(undefined2 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
          *(undefined2 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0400;
          func_0x00014171fe20(&DAT_142c64650,uVar10,0,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0408;
          uVar8 = func_0x000141710250(plVar3);
          (&stack0xfffffffffffffff0)[lVar12] = 0;
          (&stack0xffffffffffffffe8)[lVar12] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0427;
          func_0x00014171f480(&DAT_142c64650,uVar8,0,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0438;
          uVar25 = func_0x000141720360(&DAT_142c64650,0x3aaa4);
          (&stack0xfffffffffffffff0)[lVar12] = 0;
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0452;
          FUN_14000fd60(uVar25,0,0,1);
        }
      }
    }
    else {
LAB_1417a048a:
      if (bVar7 == 9) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a049d;
        FUN_140010af0(&puStack_26d8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a04aa;
        cVar5 = FUN_1416e7940(plVar27);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a04be;
          FUN_14170ffd0(plVar27,auStack_2618);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a04cc;
          func_0x0001400b1cf0(auStack_2618,&puStack_26b0);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a04da;
          func_0x0001400b1cb0(auStack_2618,&plStack_2678);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a04e8;
          cVar5 = func_0x0001400afe10(&puStack_26b0,&plStack_2678);
          while (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a04f9;
            puVar17 = (undefined8 *)func_0x0001400afe60(&puStack_26b0);
            *(undefined8 *)((longlong)&lStackX_20 + lVar12) = *puVar17;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0506;
            cVar5 = FUN_1416e7940();
            if (cVar5 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0514;
              cVar5 = FUN_141711670(*(undefined8 *)((longlong)&lStackX_20 + lVar12));
              if ((cVar5 != '\0') && (param_1 != *(longlong **)((longlong)&lStackX_20 + lVar12))) {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0527;
                lVar13 = func_0x000141713cf0(plVar27);
                if (lVar13 != *(longlong *)((longlong)&lStackX_20 + lVar12)) {
                  *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a053c;
                  FUN_14001a0c0(&puStack_26d8,(longlong)&lStackX_20 + lVar12);
                }
              }
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0545;
            FUN_1400afe20(&puStack_26b0);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0552;
            cVar5 = func_0x0001400afe10(&puStack_26b0,&plStack_2678);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a055f;
          func_0x0001400b1220(&plStack_2678);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0569;
          func_0x0001400b1220(&puStack_26b0);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0573;
          func_0x0001400af750(auStack_2618);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a057c;
          lVar13 = func_0x00014001c520(&puStack_26d8);
          if (lVar13 == 0) {
LAB_1417a05aa:
            (&stack0xffffffffffffffe8)[lVar12] = param_10;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a05c7;
            FUN_141775840(plVar27,4,0);
          }
          else {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a058a;
            lVar13 = func_0x00014001c520(&puStack_26d8);
            if (lVar13 == 1) {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a059d;
              uVar25 = func_0x000140010ab0(&puStack_26d8,auStack_2658);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a05a5;
              puVar17 = (undefined8 *)func_0x00014000b8f0(uVar25);
              if ((longlong *)*puVar17 == param_1) goto LAB_1417a05aa;
            }
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a05d1;
        FUN_1400152f0(&puStack_26d8);
      }
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a05df;
    FUN_141335150(param_1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a05e8;
    FUN_140010af0(apuStack_2650);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a05f2;
    FUN_140010af0(auStack_2688);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a05ff;
    func_0x0001417b75f0(param_1,apuStack_2650);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0610;
    FUN_1417b88d0(param_1,2,auStack_2688,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0619;
    cVar5 = func_0x00014001ad90(auStack_2688);
    if (cVar5 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0629;
      puVar19 = (undefined1 *)func_0x0001400d3100(&stack0x00000044 + lVar12,0);
      uVar8 = *puVar19;
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0635;
      FUN_1400d3da0(auStack_2688,uVar8);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a063a;
    uVar25 = FUN_1417ea330();
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0642;
    uVar25 = func_0x0001417eaca0(uVar25);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a064f;
    cVar5 = func_0x0001417ea420(uVar25,0x38);
    if (cVar5 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a065f;
      cVar5 = func_0x00014170e4f0(param_1);
      if (cVar5 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0675;
        func_0x000140010ab0(auStack_2688,(longlong)&lStackX_20 + lVar12);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0683;
        func_0x000140010aa0(auStack_2688,&param_6 + lVar12);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0692;
        cVar5 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&param_6 + lVar12);
        while (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a06a0;
          puVar17 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_20 + lVar12);
          uVar25 = *puVar17;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a06ab;
          cVar5 = FUN_1417b7ca0(uVar25);
          if (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a06b7;
            cVar5 = FUN_1416e7940(uVar25);
            if (cVar5 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a06c3;
              cVar5 = func_0x000140125a90(uVar25);
              if (cVar5 == '\0') {
                *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a06d1;
                FUN_141745e20(uVar25,1);
              }
            }
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a06db;
          func_0x000140014480((longlong)&lStackX_20 + lVar12);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a06ea;
          cVar5 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&param_6 + lVar12);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a06f3;
        uVar25 = func_0x0001400160b0();
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a06ff;
        uVar25 = func_0x000140010aa0(uVar25,auStack_2658);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0707;
        uVar15 = func_0x0001400160b0();
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0713;
        uVar15 = func_0x000140016070(uVar15,auStack_2638);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0722;
        func_0x00014002fda0(&puStack_26b0,uVar15,uVar25);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0730;
        func_0x000140010cc0(&puStack_26b0,(longlong)&lStackX_20 + lVar12);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a073e;
        func_0x00014001af30(&puStack_26b0,&param_6 + lVar12);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a074d;
        cVar5 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&param_6 + lVar12);
        while (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a075f;
          puVar17 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_20 + lVar12);
          uVar25 = *puVar17;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a076a;
          cVar5 = FUN_1416e7940(uVar25);
          if (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a077a;
            cVar5 = func_0x000140125a90(uVar25);
            if (cVar5 == '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a078b;
              FUN_140010af0(&puStack_26d8);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a079d;
              iVar11 = FUN_1417b88d0(uVar25,2,&puStack_26d8,0);
              if (iVar11 < 1) {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a07ad;
                plVar20 = (longlong *)FUN_14175ed80(uVar25);
                if (param_1 == plVar20) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a07c1;
                  cVar5 = func_0x00014170e4f0(param_1);
                  plVar20 = plVar16;
                  if (cVar5 != '\0') {
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a07cd;
                    plVar20 = (longlong *)func_0x00014170e410(uVar25);
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a07d8;
                    cVar5 = FUN_1416e7940(plVar20);
                    if (cVar5 != '\0') {
                      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a07e4;
                      cVar5 = FUN_1400b5a50(plVar20);
                      if (cVar5 == '\0') goto LAB_1417a07eb;
                    }
                    plVar20 = plVar16;
                  }
LAB_1417a07eb:
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a07f3;
                  cVar5 = FUN_1416e7940(plVar20);
                  if (cVar5 == '\0') {
                    *(undefined4 *)(&stack0x00000000 + lVar12) = 0;
                    (&stack0xfffffffffffffff8)[lVar12] = 0;
                    *(undefined4 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
                    (&stack0xffffffffffffffe8)[lVar12] = 0;
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a085a;
                    FUN_1417551d0(uVar25,0,0);
                  }
                  else {
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a07ff;
                    uVar15 = func_0x000141712a60(plVar20);
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a080a;
                    uVar21 = func_0x000141712a70(plVar20);
                    auStackX_8[lVar12] = 1;
                    (&stack0x00000000)[lVar12] = 1;
                    (&stack0xfffffffffffffff8)[lVar12] = 0;
                    (&stack0xfffffffffffffff0)[lVar12] = 0;
                    (&stack0xffffffffffffffe8)[lVar12] = 0;
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0834;
                    FUN_1417b0ba0(uVar25,uVar21,uVar15);
                  }
                }
              }
              *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0864;
              FUN_1400152f0(&puStack_26d8);
            }
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a086e;
          func_0x000140014480((longlong)&lStackX_20 + lVar12);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a087d;
          cVar5 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&param_6 + lVar12);
        }
      }
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a088e;
    FUN_14001c430(auStack_2630);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a089e;
    FUN_1417b81b0(param_1,auStack_2630,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a08ac;
    func_0x000140010ab0(auStack_2630,(longlong)&lStackX_20 + lVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a08ba;
    func_0x000140010aa0(auStack_2630,&param_6 + lVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a08c9;
    cVar6 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&param_6 + lVar12);
    cVar5 = param_10;
    while (param_10 = cVar5, cVar6 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a08db;
      puVar17 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_20 + lVar12);
      uVar25 = *puVar17;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a08e6;
      cVar5 = FUN_1416e7940(uVar25);
      if (cVar5 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a08f2;
        cVar5 = func_0x000141711710(uVar25);
        if (cVar5 != '\x02') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a08fe;
          cVar5 = func_0x000141711710(uVar25);
          if (cVar5 != '\x01') goto LAB_1417a093a;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a090a;
        uVar8 = func_0x000141711710(uVar25);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0915;
        uVar15 = func_0x00014170b770(uVar25);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0920;
        uVar25 = func_0x00014170b780(uVar25);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0928;
        uVar21 = func_0x0001400160b0();
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a093a;
        FUN_1416c4e80(uVar21,uVar25,uVar15,uVar8);
      }
LAB_1417a093a:
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0944;
      func_0x000140014480((longlong)&lStackX_20 + lVar12);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0953;
      cVar6 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&param_6 + lVar12);
      cVar5 = param_10;
    }
    bVar9 = param_11 ^ 1;
    (&stack0xfffffffffffffff8)[lVar12] = 0;
    (&stack0xfffffffffffffff0)[lVar12] = cVar5;
    (&stack0xffffffffffffffe8)[lVar12] = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a098e;
    FUN_141743a10(param_1,2,bVar9);
    (&stack0xffffffffffffffe8)[lVar12] = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a09a5;
    FUN_14177be30(param_1,bVar9,0,cVar5);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a09ae;
    cVar5 = func_0x00014001ad90(&puStack_26f0);
    plVar20 = plStack_26f8;
    if (cVar5 == '\0') {
      if (param_8 == 2) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a09cd;
        cVar5 = FUN_1416e7940(plStack_26f8);
        if (cVar5 == '\0') goto LAB_1417a0dc4;
LAB_1417a0da2:
        uVar8 = 0;
LAB_1417a0da5:
        uVar25 = 0;
LAB_1417a0da8:
        (&stack0xfffffffffffffff0)[lVar12] = 0;
        (&stack0xffffffffffffffe8)[lVar12] = 1;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0dbb;
        FUN_1417b6c60(plVar20,&puStack_26f0,uVar8,uVar25);
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0dc4;
        FUN_140010a20(&puStack_26f0);
      }
      else if (param_8 == 1) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a09ee;
        cVar5 = FUN_1416e7940(plStack_26f8);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a09fe;
          uVar8 = FUN_1417b8470(plVar20);
          goto LAB_1417a0da5;
        }
      }
      else if (param_8 == 0) {
        if ((bVar7 == 1) || (bVar7 == 8)) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a2a;
          cVar5 = FUN_1416e7940(plVar27);
          if (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a3a;
            uVar25 = func_0x000141713cf0(plVar27);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a42;
            cVar5 = FUN_1416e7940(uVar25);
            if (cVar5 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a52;
              cVar5 = func_0x00014170ce70(plVar27);
              if (cVar5 == '\0') {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a62;
                uVar25 = func_0x000141713cf0(plVar27);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a71;
                func_0x000140595bb0(&puStack_26d8,param_1,uVar25);
                uStack_26c7 = 1;
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a7d;
                plStack_2690 = (longlong *)func_0x000141713cf0(plVar27);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a8e;
                lVar13 = func_0x00014001c550(apuStack_2650,&plStack_2690);
                if (lVar13 == 0) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0a9c;
                  cVar5 = FUN_14178f7d0(&puStack_26d8);
                  if (cVar5 == '\0') goto LAB_1417a0ae1;
                }
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0aa8;
                uVar25 = func_0x000141713cf0(plVar27);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0ab0;
                uVar8 = FUN_1417b8470(uVar25);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0abb;
                uVar25 = func_0x000141713cf0(plVar27);
                (&stack0xfffffffffffffff0)[lVar12] = 0;
                (&stack0xffffffffffffffe8)[lVar12] = 1;
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0ad8;
                FUN_1417b6c60(uVar25,&puStack_26f0,uVar8,1);
                *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0ae1;
                FUN_140010a20(&puStack_26f0);
              }
            }
          }
        }
LAB_1417a0ae1:
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0aea;
        cVar5 = func_0x00014001ad90(&puStack_26f0);
        if (cVar5 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0afd;
          uVar25 = func_0x0001400160b0();
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b09;
          uVar25 = func_0x000140010aa0(uVar25,auStack_2658);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b11;
          uVar15 = func_0x0001400160b0();
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b1d;
          uVar15 = func_0x000140016030(uVar15,auStack_2638);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b2c;
          func_0x00014002fda0(&puStack_26d8,uVar15,uVar25);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b3a;
          func_0x000140010cc0(&puStack_26d8,(longlong)&lStackX_20 + lVar12);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b47;
          func_0x00014001af30(&puStack_26d8,&plStack_26f8);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b55;
          cVar5 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&plStack_26f8);
          plVar20 = plVar16;
          plVar27 = plVar16;
          while (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b6a;
            puVar17 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_20 + lVar12);
            plVar14 = (longlong *)*puVar17;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b75;
            cVar5 = FUN_1416e7940(plVar14);
            if (cVar5 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b8a;
              cVar5 = FUN_1417b6610(plVar14,param_1,0,0);
              if (cVar5 != '\0') {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0b96;
                bVar7 = func_0x000141712cf0(plVar14);
                if ((uint)plVar27 < (uint)bVar7) {
LAB_1417a0bc0:
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0bcb;
                  bVar7 = func_0x000141712cf0(plVar14);
                  plVar27 = (longlong *)(ulonglong)bVar7;
                  plVar20 = plVar14;
                }
                else {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0ba5;
                  bVar7 = func_0x000141712cf0(plVar14);
                  if ((uint)plVar27 == (uint)bVar7) {
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0bb4;
                    uVar10 = func_0x000141711640(plVar14);
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0bbc;
                    cVar5 = func_0x0001417b5d00(uVar10);
                    if (cVar5 != '\0') goto LAB_1417a0bc0;
                  }
                }
              }
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0bd8;
            func_0x000140014480((longlong)&lStackX_20 + lVar12);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0be6;
            cVar5 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&plStack_26f8);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0bf6;
          cVar5 = FUN_1416e7940(plVar20);
          if (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c02;
            uVar8 = FUN_1417b8470(plVar20);
            (&stack0xfffffffffffffff0)[lVar12] = 0;
            (&stack0xffffffffffffffe8)[lVar12] = 1;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c1f;
            FUN_1417b6c60(plVar20,&puStack_26f0,uVar8,1);
            *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0c28;
            FUN_140010a20(&puStack_26f0);
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c31;
        cVar5 = func_0x00014001ad90(&puStack_26f0);
        if (cVar5 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c42;
          cVar5 = func_0x00014001ad90(auStack_2688);
          if (cVar5 == '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c5b;
            func_0x000140010ab0(auStack_2688,(longlong)&lStackX_20 + lVar12);
            *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0c68;
            func_0x000140010aa0(auStack_2688,&plStack_26f8);
            while( true ) {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c76;
              cVar5 = func_0x0001400109c0((longlong)&lStackX_20 + lVar12,&plStack_26f8);
              plVar20 = plVar16;
              if (cVar5 == '\0') break;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c84;
              puVar17 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_20 + lVar12);
              plVar20 = (longlong *)*puVar17;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c8f;
              cVar5 = FUN_1416e7940(plVar20);
              if (cVar5 != '\0') {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0c9b;
                cVar5 = FUN_1417b7ca0(plVar20);
                if (cVar5 == '\0') break;
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0ca9;
              func_0x000140014480((longlong)&lStackX_20 + lVar12);
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0cb6;
            cVar5 = FUN_1416e7940(plVar20);
            if (cVar5 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0cc2;
              uVar8 = FUN_1417b8470(plVar20);
              (&stack0xfffffffffffffff0)[lVar12] = 0;
              (&stack0xffffffffffffffe8)[lVar12] = 1;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0cdf;
              FUN_1417b6c60(plVar20,&puStack_26f0,uVar8,1);
              *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0ce8;
              FUN_140010a20(&puStack_26f0);
            }
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0cf1;
        cVar5 = func_0x00014001ad90(&puStack_26f0);
        if (cVar5 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d02;
          cVar5 = func_0x00014001ad90(apuStack_2650);
          if (cVar5 == '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d17;
            func_0x000140010ab0(apuStack_2650,&plStack_26f8);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d20;
            puVar17 = (undefined8 *)func_0x00014000b8f0(&plStack_26f8);
            plVar20 = (longlong *)*puVar17;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d2c;
            lVar13 = func_0x00014001c520(apuStack_2650);
            if (lVar13 == 1) {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d3a;
              uVar8 = FUN_1417b8470(plVar20);
              uVar25 = 1;
            }
            else {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d4f;
              func_0x000140014480(&plStack_26f8);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d58;
              puVar17 = (undefined8 *)func_0x00014000b8f0(&plStack_26f8);
              uVar25 = *puVar17;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d66;
              uVar25 = FUN_141795d90(plVar20,uVar25,0);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d71;
              cVar5 = FUN_1416e7940(uVar25);
              plVar20 = plVar16;
              if (cVar5 != '\0') {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d7d;
                plVar20 = (longlong *)func_0x0001416f44d0(uVar25);
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d88;
              cVar5 = FUN_1416e7940(plVar20);
              if (cVar5 == '\0') {
                plVar20 = (longlong *)0x0;
                goto LAB_1417a0da2;
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0d94;
              uVar8 = FUN_1417b8470(plVar20);
              uVar25 = 1;
            }
            goto LAB_1417a0da8;
          }
        }
      }
LAB_1417a0dc4:
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0dcd;
      cVar5 = func_0x00014001ad90(&puStack_26f0);
      if (cVar5 == '\0') {
        (&stack0xfffffffffffffff0)[lVar12] = 0;
        (&stack0xffffffffffffffe8)[lVar12] = 1;
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0deb;
        FUN_1417b6c60(0,&puStack_26f0,0,0);
      }
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0df0;
    uVar25 = func_0x0001400160b0();
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0df8;
    uVar25 = func_0x0001416e7750(uVar25);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e03;
    func_0x0001416e7d80(uVar25,param_1);
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 1;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e1c;
    FUN_1417b4990(param_1,0xd,0,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e26;
    FUN_141761d20(10);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e2b;
    uVar25 = FUN_14000f0b0();
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e3a;
    lVar13 = FUN_141be4e80(uVar25,&UNK_142082c88);
    if (lVar13 != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e47;
      uVar25 = func_0x000141be4b80(lVar13);
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0e52;
      FUN_141809ac0(uVar25,param_1);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e57;
    uVar25 = func_0x0001400160b0();
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e62;
    FUN_1416c75d0(uVar25,param_1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e6c;
    FUN_14009fc60(auStack_2630);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e76;
    FUN_1400152f0(auStack_2688);
    ppuVar23 = apuStack_2650;
  }
  else {
    if (param_10 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f930;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)plVar20[1];
      _DAT_142c65d70 = (uint)*(ushort *)(_DAT_142e98bc8 + 0x72d0);
      bVar7 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f96a;
      uVar25 = func_0x000141716570(0x142c64340,bVar7 + 0x444);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f97c;
      FUN_14171fea0(&DAT_142c64650,uVar25,0);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f98d;
      uVar25 = FUN_14171cec0(&DAT_142c64650,0x3aaa3);
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14179f9a4;
      FUN_140596770(uVar25,0x34,0x37,0xe1);
    }
    puStack_26b0 = &UNK_142578a30;
    puStack_26a8 = (uint *)0x0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f9bc;
    FUN_140010d10(&puStack_26b0);
    plVar20 = (longlong *)param_1[9];
    uStack_26e0 = 0;
    uStack_26de = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f9d5;
    FUN_140010a20(&puStack_26b0);
    uStack_26df = 1;
    puStack_26d8 = &UNK_142578a30;
    puStack_26d0 = (uint *)0x0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f9ea;
    FUN_140010d10(&puStack_26d8);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179f9f9;
    FUN_1417b8c00(param_1,2,&puStack_26d8);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fa0e;
    func_0x000140010ab0(_DAT_142e98bc8 + 0x38,(longlong)&lStackX_20 + lVar12);
    uVar30 = 0x14000;
    plVar16 = *(longlong **)((longlong)&lStackX_20 + lVar12);
    while (plVar16 != (longlong *)0x0) {
      plVar14 = (longlong *)*plVar16;
      *(longlong **)(&param_6 + lVar12) = plVar14;
      if (plVar14 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar14 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fa47;
        cVar6 = (*pcVar2)();
        if ((cVar6 != '\0') && (*(longlong **)(&param_6 + lVar12) != param_1)) {
          lVar13 = (*(longlong **)(&param_6 + lVar12))[2];
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fa66;
          cVar6 = FUN_141792670(lVar13);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fa78;
            cVar6 = FUN_14009fd10(*(undefined8 *)(&param_6 + lVar12));
            if (cVar6 == '\0') {
              bVar31 = false;
              bVar32 = false;
              if (plVar20 == (longlong *)0x0) {
LAB_14179fae9:
                bVar32 = bVar31;
                plVar16 = *(longlong **)(&param_6 + lVar12);
              }
              else {
                pcVar2 = *(code **)(*plVar20 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fa90;
                cVar6 = (*pcVar2)(plVar20);
                if (cVar6 == '\0') goto LAB_14179fae9;
                plVar16 = *(longlong **)(&param_6 + lVar12);
                if ((longlong *)plVar16[9] == plVar20) {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fab5;
                  lVar13 = FUN_1417b9e00(&stack0x00000044 + lVar12,param_1,plVar16,0xfffffc17);
                  if ('\x02' < *(char *)(lVar13 + 1)) {
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179facc;
                    cVar6 = FUN_1417b4570(param_1,*(undefined8 *)(&param_6 + lVar12),&uStack_26e0);
                    if (cVar6 == '\0') {
                      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fae0;
                      cVar6 = FUN_1417b6aa0(param_1,*(undefined8 *)(&param_6 + lVar12),0);
                      bVar31 = false;
                      if (cVar6 != '\x03') {
                        bVar31 = true;
                      }
                    }
                  }
                  goto LAB_14179fae9;
                }
              }
              if (puStack_26d0 == (uint *)0x0) {
                uVar24 = 0x14000;
              }
              else {
                uVar24 = *puStack_26d0;
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fb13;
              plStack_2678 = plVar16;
              lVar13 = func_0x000140010d90(0x1434c8620,&plStack_2678,uVar24);
              if (lVar13 != 0) {
                bVar32 = true;
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fb2d;
              cVar6 = FUN_1417b6aa0(param_1,*(undefined8 *)(&param_6 + lVar12),0);
              if ((((bVar32) || (cVar6 == '\x01' || cVar6 == '\x02')) ||
                  (*(longlong **)(*(longlong *)(&param_6 + lVar12) + 0x48) == param_1)) ||
                 (*(longlong **)(*(longlong *)(&param_6 + lVar12) + 0x50) == param_1)) {
                if (lStack_2640 != 0) {
                  uStack_2620 = 0;
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fb62;
                  uVar25 = func_0x000140010ab0(lStack_2640,auStack_2638);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fb77;
                  plVar16 = (longlong *)
                            func_0x00014005bf70(auStack_2658,uVar25,&uStack_2620,&param_6 + lVar12);
                  if (*plVar16 != 0) goto LAB_14179fb8b;
                }
                *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14179fb8b;
                FUN_14001a0c0(&puStack_26b0,&param_6 + lVar12);
              }
            }
          }
        }
LAB_14179fb8b:
        plVar16 = *(longlong **)((longlong)&lStackX_20 + lVar12);
      }
      plVar16 = (longlong *)plVar16[1];
      *(longlong **)((longlong)&lStackX_20 + lVar12) = plVar16;
    }
    if (puStack_26a8 == (uint *)0x0) {
      uVar24 = 0x14000;
    }
    else {
      uVar24 = *puStack_26a8;
    }
    if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar24 * 8) != 0) {
      if (puStack_26a8 == (uint *)0x0) {
        uVar24 = 0x14000;
      }
      else {
        uVar24 = *puStack_26a8;
      }
      if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar24 * 8) == 1) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fbf8;
        puVar17 = (undefined8 *)func_0x000140010ab0(&puStack_26b0,&plStack_2690);
        plVar20 = *(longlong **)*puVar17;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fc0a;
        FUN_141720240(&DAT_142c64650);
        *(undefined2 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
        *(undefined2 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
        lVar13 = plVar20[1];
        lVar4 = param_1[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fc30;
        func_0x00014171fe20(&DAT_142c64650,(short)lVar4,(short)lVar13,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fc41;
        uVar25 = FUN_14171cec0(&DAT_142c64650,0x3aa4b);
        (&stack0xfffffffffffffff0)[lVar12] = 0;
        *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0x7fffffff;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fc62;
        iVar11 = FUN_140016710(uVar25,0x4d0,0x4ac,0);
        if (iVar11 == 0) goto LAB_14179fc6a;
      }
      else {
        do {
          do {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fd2c;
            FUN_141720240(&DAT_142c64650);
            *(undefined2 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
            *(undefined2 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
            lVar13 = param_1[1];
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fd50;
            func_0x00014171fe20(&DAT_142c64650,(short)lVar13,0,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fd61;
            uVar25 = FUN_14171cec0(&DAT_142c64650,0x3a9a3);
            (&stack0xfffffffffffffff0)[lVar12] = 0;
            *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0x7fffffff;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fd82;
            iVar11 = FUN_140016710(uVar25);
            if (iVar11 == 0) goto LAB_14179fc6a;
            do {
              plStack_2678 = (longlong *)&UNK_142578a30;
              puStack_2670 = (uint *)0x0;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fdb1;
              FUN_140010d10(&plStack_2678);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fdbe;
              FUN_14001b790(&uStack_25c8);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fdd0;
              lVar13 = FUN_14171cec0(&DAT_142c64650,0x3a9a4);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fdd8;
              lStack_25c0 = FUN_140186360();
              uStack_25c8 = &puStack_26b0;
              uStack_2590 = 0;
              lStack_25c0 = lStack_25c0 + 0x11a478;
              uStack_25b0 = 0x142c6f4b0;
              uStack_25a8 = 1;
              uStack_25a4 = 1;
              uStack_25a0 = 1;
              uStack_2598 = 0;
              pplStack_2538 = &plStack_2678;
              uStack_2530 = 1;
              if (lVar13 == 0) {
                puStack_2498 = (undefined1 *)0x0;
              }
              else {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fe41;
                FUN_141720190(auStack_2488,lVar13);
                puStack_2498 = auStack_2488;
              }
              uStack_24b0 = 0x529;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fe71;
              FUN_14002fdc0(&uStack_25c8,1);
              bVar32 = true;
              if (puStack_2670 == (uint *)0x0) {
                uVar24 = 0x14000;
              }
              else {
                uVar24 = *puStack_2670;
              }
              plVar20 = (longlong *)0x0;
              if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar24 * 8) != 0) {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fea7;
                puVar17 = (undefined8 *)func_0x000140010ab0(&plStack_2678,&lStack_2640);
                plVar20 = *(longlong **)*puVar17;
                if (plVar20 != (longlong *)0x0) {
                  pcVar2 = *(code **)(*plVar20 + 0x48);
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179febb;
                  cVar5 = (*pcVar2)(plVar20);
                  if (cVar5 != '\0') {
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fecb;
                    FUN_141720240(&DAT_142c64650);
                    *(undefined2 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
                    *(undefined2 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
                    lVar13 = plVar20[1];
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179feed;
                    func_0x00014171fe20(&DAT_142c64650,(short)lVar13,0,0);
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fefe;
                    uVar25 = FUN_14171cec0(&DAT_142c64650,0x3a9a5);
                    (&stack0xfffffffffffffff0)[lVar12] = 0;
                    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0x7fffffff;
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179ff1f;
                    iVar11 = FUN_140016710(uVar25);
                    bVar32 = true;
                    if (iVar11 == 0) {
                      bVar32 = false;
                    }
                  }
                }
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179ff35;
              FUN_1400179f0(&uStack_25c8);
              plStack_2678 = (longlong *)&UNK_142578a30;
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179ff43;
              FUN_140015250(&plStack_2678);
              param_1 = plStack_2690;
              cVar5 = param_10;
            } while (!bVar32);
          } while (plVar20 == (longlong *)0x0);
          pcVar2 = *(code **)(*plVar20 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179ff6b;
          cVar6 = (*pcVar2)(plVar20);
        } while (cVar6 == '\0');
      }
      pcVar2 = *(code **)(*plVar20 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179ff7c;
      cVar6 = (*pcVar2)(plVar20);
      if (cVar6 != '\0') {
        if (cVar5 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179ff95;
          FUN_141720240(&DAT_142c64650);
          *(undefined2 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
          *(undefined2 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
          lVar13 = param_1[1];
          lVar4 = plVar20[1];
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179ffba;
          func_0x00014171fe20(&DAT_142c64650,(short)lVar4,(short)lVar13,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179ffcb;
          uVar25 = FUN_14171cec0(&DAT_142c64650,0xbe6e1);
          (&stack0x00000000)[lVar12] = 0;
          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar12) = 0xffffffff;
          *(longlong **)(&stack0xfffffffffffffff0 + lVar12) = param_1;
          *(longlong **)(&stack0xffffffffffffffe8 + lVar12) = plVar20;
          lVar13 = plVar20[1];
          *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14179fff3;
          FUN_1400af530(0,(short)lVar13,uVar25,0x43);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0004;
        FUN_141748ec0(plVar20,param_1,1);
        if (param_8 == 0) {
          if (puStack_26e8 != (uint *)0x0) {
            uVar30 = *puStack_26e8;
          }
          if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar30 * 8) != 0) {
            (&stack0xfffffffffffffff0)[lVar12] = 0;
            (&stack0xffffffffffffffe8)[lVar12] = 1;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0045;
            FUN_1417b6c60(plVar20,&puStack_26f0,1);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a004e;
            FUN_140010a20(&puStack_26f0);
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0058;
        FUN_1400152f0(&puStack_26d8);
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0062;
        FUN_1400152f0(&puStack_26b0);
        goto LAB_1417a0062;
      }
    }
LAB_14179fc6a:
    (&stack0xfffffffffffffff8)[lVar12] = 0;
    *(undefined4 *)(&stack0xfffffffffffffff0 + lVar12) = 1;
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = _DAT_1427aade4;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fc98;
    func_0x0001415687e0(_DAT_142e99738,0x1b,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fca4;
    FUN_141720240(&DAT_142c64650);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fcac;
    uVar10 = func_0x000141711640(param_1);
    *(undefined2 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
    *(undefined2 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fccf;
    func_0x00014171fe20(&DAT_142c64650,uVar10,0,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fce0;
    uVar25 = func_0x000141720360(&DAT_142c64650,0x3a9d4);
    (&stack0xfffffffffffffff0)[lVar12] = 0;
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fcfb;
    FUN_14000fd60(uVar25,0,0,1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fd02;
    FUN_141c67570(1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14179fd0c;
    FUN_1400152f0(&puStack_26d8);
    ppuVar23 = &puStack_26b0;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e80;
  FUN_1400152f0(ppuVar23);
  *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1417a0e8a;
  FUN_14009f6a0(&puStack_26f0);
LAB_1417a0e8a:
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1417a0e99;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar12));
  return;
}

