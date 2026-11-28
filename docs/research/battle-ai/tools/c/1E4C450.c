
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141e4c450(longlong param_1)

{
  int iVar1;
  int iVar2;
  longlong *plVar3;
  code *pcVar4;
  bool bVar5;
  char cVar6;
  char cVar7;
  undefined1 uVar8;
  ushort uVar9;
  undefined2 uVar10;
  int iVar11;
  uint uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  int iVar15;
  longlong lVar16;
  longlong *plVar17;
  ulonglong uVar18;
  longlong lVar19;
  longlong *plVar20;
  longlong lVar21;
  undefined8 uVar22;
  undefined8 *puVar23;
  longlong lVar24;
  undefined8 uVar25;
  longlong lVar26;
  undefined8 uVar27;
  undefined8 unaff_RBX;
  longlong *plVar28;
  byte bVar29;
  int iVar30;
  undefined8 unaff_RSI;
  byte *pbVar31;
  byte *pbVar32;
  byte bVar33;
  undefined8 unaff_RDI;
  longlong lVar34;
  uint uVar35;
  longlong lVar36;
  longlong *plVar37;
  char cVar38;
  bool bVar39;
  undefined4 unaff_XMM6_Da;
  float fVar40;
  undefined4 unaff_XMM6_Db;
  undefined4 unaff_XMM6_Dc;
  undefined4 unaff_XMM6_Dd;
  undefined8 unaff_XMM7_Qa;
  undefined8 unaff_XMM7_Qb;
  float fVar41;
  undefined8 unaff_XMM8_Qa;
  undefined8 unaff_XMM8_Qb;
  float fVar42;
  undefined8 unaff_XMM9_Qa;
  undefined8 unaff_XMM9_Qb;
  undefined1 auStackX_8 [8];
  undefined1 auStackX_10 [8];
  undefined1 auStackX_18 [16];
  longlong *aplStack_2358 [2];
  longlong *aplStack_2348 [2];
  char cStack_2338;
  longlong *aplStack_2330 [2];
  longlong lStack_2320;
  longlong lStack_2318;
  byte *pbStack_2310;
  longlong alStack_2308 [2];
  longlong alStack_22f8 [2];
  undefined1 auStack_22e8 [8];
  longlong *plStack_22e0;
  longlong lStack_22c8;
  longlong lStack_22c0;
  longlong *plStack_22b8;
  longlong *plStack_22b0;
  longlong alStack_2298 [2];
  undefined4 uStack_2288;
  undefined4 uStack_2284;
  undefined4 uStack_2280;
  undefined *puStack_2278;
  undefined8 uStack_2270;
  undefined *puStack_2268;
  undefined4 *puStack_2260;
  undefined1 auStack_2258 [8];
  longlong *plStack_2250;
  undefined1 auStack_2238 [32];
  undefined2 auStack_2218 [4];
  undefined8 uStack_2210;
  undefined8 uStack_2208;
  undefined8 uStack_2200;
  undefined1 uStack_21f8;
  undefined4 uStack_21f4;
  undefined8 uStack_21f0;
  undefined1 auStack_21e8 [64];
  undefined1 auStack_21a8 [8248];
  undefined1 auStack_170 [40];
  undefined1 auStack_148 [208];
  ulonglong uStack_78;
  undefined8 uStack_30;
  
  uStack_30 = 0x141e4c46c;
  lVar16 = FUN_141229490();
  lVar34 = _DAT_142e98bc8;
  lVar16 = -lVar16;
  uStack_21f0 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000023c0 + lVar16) = unaff_RBX;
  *(undefined8 *)(&stack0x000023c8 + lVar16) = unaff_RSI;
  *(undefined8 *)(&stack0x000023d0 + lVar16) = unaff_RDI;
  *(undefined4 *)(&stack0x00002378 + lVar16) = unaff_XMM6_Da;
  *(undefined4 *)(&stack0x0000237c + lVar16) = unaff_XMM6_Db;
  *(undefined4 *)(&stack0x00002380 + lVar16) = unaff_XMM6_Dc;
  *(undefined4 *)(&stack0x00002384 + lVar16) = unaff_XMM6_Dd;
  *(undefined8 *)(&stack0x00002368 + lVar16) = unaff_XMM7_Qa;
  *(undefined8 *)(&stack0x00002370 + lVar16) = unaff_XMM7_Qb;
  *(undefined8 *)(&stack0x00002358 + lVar16) = unaff_XMM8_Qa;
  *(undefined8 *)(&stack0x00002360 + lVar16) = unaff_XMM8_Qb;
  *(undefined8 *)(&stack0x00002348 + lVar16) = unaff_XMM9_Qa;
  *(undefined8 *)(&stack0x00002350 + lVar16) = unaff_XMM9_Qb;
  uStack_78 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar16);
  lStack_2320 = _DAT_142e98bc8 + 0x1edea0;
  pbStack_2310 = (byte *)(_DAT_142e98bc8 + 0x1ee030);
  bVar29 = *pbStack_2310;
  (&stack0x00000028)[lVar16] = bVar29;
  cVar38 = bVar29 == 0;
  (&stack0x00000029)[lVar16] = cVar38;
  plVar20 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  lStack_22c0 = *(longlong *)((ulonglong)bVar29 * 0xa8 + 0x70 + lStack_2320);
  plVar37 = *(longlong **)((ulonglong)(byte)cVar38 * 0xa8 + 0x70 + lStack_2320);
  lVar19 = 0;
  if ((plVar37 == (longlong *)0x0) ||
     ((lVar19 = plVar37[0x18], (char)plVar37[0x3c] == '\0' && ((*(byte *)(plVar37 + 0x51) & 4) == 0)
      ))) {
    (&stack0x0000002b)[lVar16] = 0;
  }
  else {
    (&stack0x0000002b)[lVar16] = 1;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c56d;
  aplStack_2358[0] = plVar37;
  aplStack_2330[0] = plVar20;
  lStack_2318 = param_1;
  alStack_2308[0] = param_1;
  lStack_22c8 = func_0x000141d602a0(_DAT_142e98bc8 + 0x1edeb8 + (ulonglong)bVar29 * 0xa8);
  lVar21 = *(longlong *)(lVar34 + 0x1edfb0);
  plVar17 = *(longlong **)(lVar34 + 0x1edfb8);
  plVar3 = *(longlong **)(lVar34 + 0x1edf10);
  alStack_22f8[0] = lVar21;
  if (plVar17 == (longlong *)0x0) {
LAB_141e4c5b2:
    (&stack0x0000002d)[lVar16] = 0;
  }
  else {
    pcVar4 = *(code **)(*plVar17 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c595;
    cVar6 = (*pcVar4)(plVar17);
    if ((cVar6 == '\0') || (((char)plVar17[0x3c] == '\0' && ((*(byte *)(plVar17 + 0x51) & 4) == 0)))
       ) goto LAB_141e4c5b2;
    (&stack0x0000002d)[lVar16] = 1;
  }
  if (plVar3 == (longlong *)0x0) {
LAB_141e4c5d7:
    (&stack0x00000040)[lVar16] = 0;
  }
  else {
    pcVar4 = *(code **)(*plVar3 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c5c5;
    cVar6 = (*pcVar4)(plVar3);
    if ((cVar6 == '\0') ||
       (bVar29 = *(byte *)(plVar3 + 0x51), (&stack0x00000040)[lVar16] = 1, (bVar29 & 4) == 0))
    goto LAB_141e4c5d7;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c5e1;
  FUN_141e5f5c0();
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c5ed;
  func_0x0001400b3be0(auStack_170);
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c5f9;
  FUN_1400b3c00(auStack_148);
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c606;
  FUN_1400b3d40(auStack_21a8);
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c613;
  func_0x0001400b3be0(auStack_2218);
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c61f;
  FUN_1400b3d40(auStack_21a8);
  auStack_2218[0] = 0;
  uStack_2210 = 0;
  uStack_2208 = 0;
  uStack_2200 = 0;
  uStack_21f8 = 0;
  uStack_21f4 = 0xffffffff;
  uStack_2288 = *(undefined4 *)(lVar21 + 0xc4);
  uStack_2280 = *(undefined4 *)(lVar21 + 0xc0);
  uStack_2284 = *(undefined4 *)(lVar21 + 0xbc);
  (&stack0x0000002c)[lVar16] = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c67e;
  iVar11 = func_0x000141d5f5b0(_DAT_142e98bc8 + 0x1edf60);
  if (iVar11 == 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c68a;
    plVar17 = (longlong *)FUN_1417121d0(lVar21);
    if (plVar17 != (longlong *)0x0) {
      pcVar4 = *(code **)(*plVar17 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c698;
      cVar6 = (*pcVar4)(plVar17);
      if (cVar6 != '\0') {
        (&stack0x0000002c)[lVar16] = 1;
        *(undefined4 *)(lVar21 + 0xc4) = 0;
      }
    }
  }
  alStack_2298[0] = 0;
  if (plVar20 != (longlong *)0x0) {
    pcVar4 = *(code **)(*plVar20 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c6be;
    cVar6 = (*pcVar4)(plVar20);
    if (cVar6 != '\0') {
      bVar39 = false;
      for (bVar29 = 0; uVar18 = 0, lVar21 = alStack_22f8[0], plVar37 = aplStack_2358[0], bVar29 < 2;
          bVar29 = bVar29 + 1) {
        *(undefined4 *)(&stack0x00000048 + lVar16) = 0;
        *(undefined4 *)(&stack0x0000004c + lVar16) = 3;
        uVar12 = (uint)((ulonglong)*(undefined8 *)(&stack0x00000048 + lVar16) >> 0x20);
        if (uVar12 != 0) {
          lVar34 = (ulonglong)bVar29 * 0xa8 + _DAT_142e98bc8;
          do {
            lVar26 = (uVar18 & 0xff) + 0x14948;
            for (lVar36 = *(longlong *)(lVar34 + lVar26 * 0x18);
                lVar36 != *(longlong *)(lVar34 + 8 + lVar26 * 0x18); lVar36 = lVar36 + 0x70) {
              if (*(longlong **)(lVar36 + 8) == plVar20) {
                bVar39 = true;
              }
              uVar35 = 0;
              do {
                plVar17 = (longlong *)0x0;
                if (uVar35 < 2) {
                  plVar17 = *(longlong **)(lVar36 + 8 + (ulonglong)(uVar35 + 1) * 8);
                }
                if (plVar17 == plVar20) goto LAB_141e4c78d;
                uVar35 = uVar35 + 1;
              } while (uVar35 != 2);
              if (bVar39) {
LAB_141e4c78d:
                bVar33 = (&stack0x00000028)[lVar16];
                if (bVar29 == bVar33) {
                  *(char *)(_DAT_142e98bc8 + 0xe8) = *(char *)(_DAT_142e98bc8 + 0xe8) + '\x01';
                }
                else {
                  *(char *)(_DAT_142e98bc8 + 0xe9) = *(char *)(_DAT_142e98bc8 + 0xe9) + '\x01';
                }
                goto LAB_141e4c7c2;
              }
            }
            uVar35 = (int)uVar18 + 1;
            uVar18 = (ulonglong)uVar35;
          } while (uVar35 != uVar12);
        }
      }
    }
  }
  bVar33 = (&stack0x00000028)[lVar16];
LAB_141e4c7c2:
  puStack_2278 = &UNK_142578a30;
  uStack_2270 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c7de;
  FUN_140010d10(&puStack_2278);
  lVar34 = alStack_2308[0];
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c7eb;
  cVar6 = FUN_141e596e0(alStack_2308[0]);
  if ((((cVar6 != '\0') && (bVar33 == 0)) && (lVar21 == *(longlong *)(lVar19 + 0x20))) &&
     (((char)plVar37[0x3c] == '\0' && ((*(byte *)(plVar37 + 0x51) & 4) == 0)))) {
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c821;
    FUN_141710a40(plVar37,auStack_22e8);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c831;
    FUN_1417109c0(plVar37,auStack_2258);
    if (plStack_22e0 != plStack_2250) {
      do {
        plStack_22b8 = (longlong *)*plStack_22e0;
        if (plStack_22b8 != (longlong *)0x0) {
          pcVar4 = *(code **)(*plStack_22b8 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c852;
          cVar6 = (*pcVar4)();
          if (cVar6 != '\0') {
            *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4c863;
            FUN_14001a0c0(&puStack_2278,&plStack_22b8);
          }
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c86c;
        FUN_1400afe20(auStack_22e8);
      } while (plStack_22e0 != plStack_2250);
    }
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c881;
  cVar6 = FUN_141e596e0(lVar34);
  if (cVar6 != '\0') {
    if ((bVar33 == 0) && (lVar21 == *(longlong *)(lVar19 + 0x20))) {
      if ((*(byte *)(plVar37 + 0x51) & 4) == 0) {
        (&stack0xfffffffffffffff8)[lVar16] = 0;
        if ((char)plVar37[0x3c] == '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c8c5;
          FUN_141775840(plVar37,3,lStack_22c0);
        }
        else {
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c8ba;
          FUN_141775840(plVar37,3,0);
        }
      }
    }
    else {
      lStack_2318 = *(longlong *)(lVar19 + 0x20);
      alStack_2298[0] = lStack_2318;
    }
  }
  puStack_2268 = &UNK_142578a30;
  puStack_2260 = (undefined4 *)0x0;
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c8e8;
  FUN_140010d10(&puStack_2268);
  if (plVar37 != (longlong *)0x0) {
    pcVar4 = *(code **)(*plVar37 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c8fb;
    cVar6 = (*pcVar4)(plVar37);
    if ((cVar6 != '\0') && ((*(byte *)(plVar37 + 0x51) & 4) == 0)) {
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c916;
      lVar19 = FUN_140685840();
      iVar11 = *(int *)(lVar19 + 0x1754);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c922;
      lVar19 = FUN_140685840();
      iVar1 = *(int *)(lVar19 + 0x1714);
      lVar34 = lStack_2320 + 0x18;
      *(longlong *)(&stack0x00000048 + lVar16) = lVar34;
      lVar19 = lStack_2320 + 0x168;
      *(longlong *)(&stack0x00000030 + lVar16) = lVar19;
      if (lVar34 != lVar19) {
        do {
          plVar20 = *(longlong **)(lVar34 + 0x10);
          plVar37 = *(longlong **)(lVar34 + 8);
          plStack_22b8 = plVar20;
          if (plVar37 != plVar20) {
            plVar17 = plVar37 + 4;
            cVar38 = (&stack0x00000029)[lVar16];
            do {
              plVar3 = aplStack_2358[0];
              if (*(char *)(plVar17[2] + 0x1c) == '\0') {
                bVar39 = (char)plVar17[1] == cVar38;
              }
              else {
                bVar39 = (char)plVar17[1] != cVar38;
              }
              if ((bVar39) && (plVar28 = plVar17 + -3, plVar28 != plVar17)) {
                do {
                  aplStack_2348[0] = (longlong *)*plVar28;
                  if (aplStack_2348[0] != (longlong *)0x0) {
                    pcVar4 = *(code **)(*aplStack_2348[0] + 0x48);
                    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c9c6;
                    cVar38 = (*pcVar4)();
                    if (cVar38 != '\0') {
                      lVar19 = aplStack_2348[0][2];
                      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c9db;
                      cVar38 = FUN_141792670(lVar19);
                      if ((cVar38 != '\0') && ((longlong *)aplStack_2348[0][3] == plVar3)) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4c9f6;
                        FUN_14001a0c0(&puStack_2268,aplStack_2348);
                        plVar20 = (longlong *)aplStack_2348[0][0x62];
                        if (plVar20 != (longlong *)0x0) {
                          pcVar4 = *(code **)(*plVar20 + 0x48);
                          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ca0f;
                          cVar38 = (*pcVar4)(plVar20);
                          if (cVar38 != '\0') goto LAB_141e4ca52;
                        }
                        plVar20 = aplStack_2348[0];
                        uVar12 = *(byte *)((longlong)aplStack_2348[0] + 0x5e) & 0xf;
                        if ((int)uVar12 < iVar11) {
                          uVar27 = 0xd;
                        }
                        else {
                          if (iVar1 <= (int)uVar12) goto LAB_141e4ca52;
                          uVar27 = 0x11;
                        }
                        auStackX_10[lVar16] = 0;
                        auStackX_8[lVar16] = 0;
                        *(undefined8 *)(auStackX_18 + lVar16 + -0x18) = 0;
                        *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) = 0;
                        *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4ca52;
                        FUN_1417b28c0(plVar20,uVar27,0,0);
                      }
                    }
                  }
LAB_141e4ca52:
                  plVar28 = plVar28 + 1;
                } while (plVar28 != plVar17);
                cVar38 = (&stack0x00000029)[lVar16];
                plVar20 = plStack_22b8;
              }
              plVar37 = plVar37 + 0xe;
              plVar17 = plVar17 + 0xe;
            } while (plVar37 != plVar20);
            lVar34 = *(longlong *)(&stack0x00000048 + lVar16);
            lVar19 = *(longlong *)(&stack0x00000030 + lVar16);
          }
          lVar34 = lVar34 + 0xa8;
          *(longlong *)(&stack0x00000048 + lVar16) = lVar34;
          plVar37 = aplStack_2358[0];
        } while (lVar34 != lVar19);
      }
      cVar38 = (&stack0x00000029)[lVar16];
    }
  }
  lVar19 = lStack_2320;
  plVar20 = *(longlong **)(lStack_2320 + 0x68);
  cVar6 = (&stack0x00000028)[lVar16];
  if (cVar6 == '\0') {
    lVar34 = alStack_22f8[0];
    if (plVar37 != (longlong *)0x0) {
      pcVar4 = *(code **)(*plVar37 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd88;
      cVar7 = (*pcVar4)(plVar37);
      lVar34 = alStack_22f8[0];
      if (cVar7 != '\0') {
        *(undefined **)(&stack0x00000030 + lVar16) = &UNK_142578a30;
        *(undefined8 *)(&stack0x00000038 + lVar16) = 0;
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cdaf;
        FUN_140010d10(&stack0x00000030 + lVar16);
        lVar34 = alStack_22f8[0];
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cdc1;
        FUN_14170da70(alStack_22f8[0],&stack0x00000030 + lVar16);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cdcf;
        func_0x000140010ab0(&stack0x00000030 + lVar16,aplStack_2358);
        if (aplStack_2358[0] != (longlong *)0x0) {
          do {
            lVar21 = *aplStack_2358[0];
            if (*(longlong **)(lVar21 + 0x310) == (longlong *)0x0) {
LAB_141e4ce01:
              if (*(longlong **)(lVar21 + 0x18) == plVar37) {
                bVar29 = *(byte *)(lVar21 + 0x5e);
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ce17;
                lVar36 = FUN_140685840();
                if ((int)(uint)(bVar29 & 0xf) < *(int *)(lVar36 + 0x1754)) {
                  auStackX_10[lVar16] = 0;
                  auStackX_8[lVar16] = 0;
                  *(undefined8 *)(auStackX_18 + lVar16 + -0x18) = 0;
                  *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) = 0;
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ce48;
                  FUN_1417b28c0(lVar21,0x12,0);
                }
                else {
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ce52;
                  lVar36 = FUN_140685840();
                  bVar29 = *(byte *)(lVar21 + 0x5e);
                  if (*(int *)(lVar36 + 0x1754) <= (int)(bVar29 & 0xf)) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ce6b;
                    lVar36 = FUN_140685840();
                    if ((int)(uint)(bVar29 & 0xf) < *(int *)(lVar36 + 0x1754)) {
                      auStackX_10[lVar16] = 0;
                      auStackX_8[lVar16] = 0;
                      *(undefined8 *)(auStackX_18 + lVar16 + -0x18) = 0;
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) = 0;
                      *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4ce9c;
                      FUN_1417b28c0(lVar21,0x13,0);
                    }
                  }
                }
              }
            }
            else {
              pcVar4 = *(code **)(**(longlong **)(lVar21 + 0x310) + 0x48);
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cdf9;
              cVar6 = (*pcVar4)();
              if (cVar6 == '\0') goto LAB_141e4ce01;
            }
            aplStack_2358[0] = (longlong *)aplStack_2358[0][1];
          } while (aplStack_2358[0] != (longlong *)0x0);
          cVar6 = (&stack0x00000028)[lVar16];
          aplStack_2358[0] = (longlong *)0x0;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cec1;
        FUN_1400152f0(&stack0x00000030 + lVar16);
      }
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cecf;
    cVar7 = FUN_1416e7940(plVar37);
    lVar21 = lStack_2318;
    if (cVar7 != '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cee1;
      FUN_140010af0(&stack0x00000030 + lVar16);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ceec;
      FUN_140010a20(&stack0x00000030 + lVar16);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cefe;
      FUN_14170fb20(lVar34,auStack_21e8,4);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf0f;
      func_0x0001400b4710(auStack_21e8,auStack_22e8);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf23;
      func_0x0001400b46d0(auStack_21e8,auStack_2258);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf34;
      cVar7 = func_0x0001400afe10(auStack_22e8,auStack_2258);
      while (cVar7 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf49;
        aplStack_2358[0] = (longlong *)func_0x0001400afe60(auStack_22e8);
        aplStack_2358[0] = (longlong *)*aplStack_2358[0];
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf55;
        cVar7 = FUN_1416e7940();
        if (cVar7 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf66;
          cVar7 = FUN_1400b5a50(aplStack_2358[0]);
          if (cVar7 == '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf76;
            cVar7 = FUN_1416e7940(plVar37);
            if (cVar7 != '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf83;
              plVar20 = (longlong *)func_0x000141712a60(aplStack_2358[0]);
              if (plVar20 != plVar37) goto LAB_141e4d065;
            }
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cf98;
            uVar27 = func_0x000141d60370(lVar19,cVar38);
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cfa2;
            uVar27 = func_0x000141d60400(uVar27,0);
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cfad;
            lVar34 = func_0x00014000b8f0(uVar27);
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cfb8;
            lVar21 = func_0x0001400afe60(uVar27);
            for (; lVar34 != lVar21; lVar34 = lVar34 + 0x70) {
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cfd1;
              func_0x000141d60470(lVar34,&stack0x00000048 + lVar16);
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cfdf;
              func_0x000140010a00(&stack0x00000048 + lVar16,&plStack_22b8);
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cfed;
              func_0x0001400109e0(&stack0x00000048 + lVar16,aplStack_2348);
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cffa;
              cVar7 = func_0x0001400109c0(&plStack_22b8,aplStack_2348);
              while (cVar7 != '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d009;
                puVar23 = (undefined8 *)func_0x00014000b8f0(&plStack_22b8);
                if ((longlong *)*puVar23 == aplStack_2358[0]) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d03d;
                  uVar27 = func_0x000141d60460(lVar34);
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d045;
                  cVar7 = func_0x000141d5ba00(uVar27);
                  if (cVar7 == '\0') goto LAB_141e4d065;
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d052;
                  plVar20 = (longlong *)func_0x000141712a60(aplStack_2358[0]);
                  if (plVar20 == plVar37) goto LAB_141e4d057;
                  goto LAB_141e4d065;
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d01b;
                func_0x0001400109d0(&plStack_22b8);
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d028;
                cVar7 = func_0x0001400109c0(&plStack_22b8,aplStack_2348);
              }
            }
LAB_141e4d057:
            *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d065;
            FUN_14001a0c0(&stack0x00000030 + lVar16,aplStack_2358);
          }
        }
LAB_141e4d065:
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d06e;
        FUN_1400afe20(auStack_22e8);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d07e;
        cVar7 = func_0x0001400afe10(auStack_22e8,auStack_2258);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d092;
      func_0x0001400b1220(auStack_2258);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d09c;
      func_0x0001400b1220(auStack_22e8);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d0a9;
      func_0x0001400af750(auStack_21e8);
      lVar21 = lStack_2318;
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d0b5;
      cVar7 = FUN_1416e7940(lStack_2318);
      if (cVar7 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d0c7;
        cVar7 = func_0x00014001ad90(&stack0x00000030 + lVar16);
        if (cVar7 == '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d0dd;
          func_0x000140010ab0(&stack0x00000030 + lVar16,aplStack_2358);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d0ec;
          func_0x000140010aa0(&stack0x00000030 + lVar16,&stack0x00000048 + lVar16);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d0fa;
          cVar7 = func_0x0001400109c0(aplStack_2358,&stack0x00000048 + lVar16);
          while (cVar7 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d109;
            puVar23 = (undefined8 *)func_0x00014000b8f0(aplStack_2358);
            uVar27 = *puVar23;
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d114;
            uVar22 = func_0x000141712a60(uVar27);
            auStackX_18[lVar16] = 0;
            auStackX_10[lVar16] = 0;
            auStackX_8[lVar16] = 1;
            auStackX_18[lVar16 + -0x18] = 1;
            (&stack0xfffffffffffffff8)[lVar16] = 0;
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d13e;
            FUN_1417b0ba0(uVar27,lVar21,uVar22,0);
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d147;
            func_0x000140014480(aplStack_2358);
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d155;
            cVar7 = func_0x0001400109c0(aplStack_2358,&stack0x00000048 + lVar16);
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d163;
      FUN_1400152f0(&stack0x00000030 + lVar16);
    }
  }
  else {
    lVar21 = lStack_2318;
    if (plVar37 != (longlong *)0x0) {
      pcVar4 = *(code **)(*plVar37 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cacc;
      cVar7 = (*pcVar4)(plVar37);
      lVar21 = lStack_2318;
      if ((cVar7 != '\0') && (plVar20 != (longlong *)0x0)) {
        pcVar4 = *(code **)(*plVar20 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cae6;
        cVar7 = (*pcVar4)(plVar20);
        lVar21 = lStack_2318;
        if (cVar7 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4caf3;
          lVar19 = FUN_140685840();
          iVar11 = *(int *)(lVar19 + 0x1754);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cafe;
          lVar19 = FUN_140685840();
          iVar1 = *(int *)(lVar19 + 0x1714);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cb16;
          FUN_14170fb20(plVar20,auStack_2258,0);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cb27;
          func_0x0001400afe70(auStack_22e8,auStack_2258);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cb38;
          func_0x0001400afe70(&plStack_22b8,auStack_2238);
          if (plStack_22e0 != plStack_22b0) {
            do {
              plVar20 = (longlong *)*plStack_22e0;
              if (plVar20 != (longlong *)0x0) {
                pcVar4 = *(code **)(*plVar20 + 0x48);
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cb65;
                cVar6 = (*pcVar4)(plVar20);
                if (cVar6 != '\0') {
                  lVar19 = plVar20[2];
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cb72;
                  cVar6 = FUN_141792670(lVar19);
                  if ((cVar6 != '\0') && ((longlong *)plVar20[3] == plVar37)) {
                    *(longlong **)(&stack0x00000030 + lVar16) = plVar20;
                    if (puStack_2260 == (undefined4 *)0x0) {
                      uVar14 = 0x14000;
                    }
                    else {
                      uVar14 = *puStack_2260;
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cba6;
                    lVar19 = func_0x000140010d90(0x1434c8620,&stack0x00000030 + lVar16,uVar14);
                    if (lVar19 == 0) {
                      uVar12 = *(byte *)((longlong)plVar20 + 0x5e) & 0xf;
                      if ((int)uVar12 < iVar11) {
                        uVar27 = 0x14;
                      }
                      else {
                        if (iVar1 <= (int)uVar12) goto LAB_141e4cbe8;
                        uVar27 = 0x15;
                      }
                      auStackX_10[lVar16] = 0;
                      auStackX_8[lVar16] = 0;
                      *(undefined8 *)(auStackX_18 + lVar16 + -0x18) = 0;
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) = 0;
                      *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4cbe8;
                      FUN_1417b28c0(plVar20,uVar27,0,0);
                    }
                  }
                }
              }
LAB_141e4cbe8:
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cbf1;
              FUN_1400afe20(auStack_22e8);
            } while (plStack_22e0 != plStack_22b0);
            cVar6 = (&stack0x00000028)[lVar16];
          }
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc0e;
          func_0x0001400b1220(&plStack_22b8);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc18;
          func_0x0001400b1220(auStack_22e8);
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc25;
          func_0x0001400b1220(auStack_2238);
          *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4cc31;
          func_0x0001400b1220(auStack_2258);
          lVar21 = lStack_2318;
        }
      }
    }
  }
  (&stack0x0000002a)[lVar16] = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc41;
  cVar7 = func_0x0001400e38d0(0);
  if (cVar7 != '\0') {
    do {
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc55;
      plStack_22b8 = (longlong *)func_0x0001400d1bb0();
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc66;
      func_0x0001400d1b70(&plStack_22b8,aplStack_2348);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc73;
      func_0x0001400d1b60(&plStack_22b8,aplStack_2358);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc80;
      cVar6 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
      while (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cc99;
        cVar6 = func_0x0001400d1ba0(aplStack_2348);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cca4;
        cStack_2338 = cVar6;
        uVar27 = func_0x0001400160b0();
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ccac;
        uVar27 = func_0x0001416e62c0(uVar27);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ccb9;
        uVar27 = func_0x000141d60370(uVar27,(&stack0x0000002a)[lVar16]);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ccc5;
        uVar27 = func_0x000141d60400(uVar27,cVar6);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ccd0;
        lVar34 = func_0x00014000b8f0(uVar27);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ccdb;
        lVar19 = func_0x0001400afe60(uVar27);
        *(longlong *)(&stack0x00000048 + lVar16) = lVar19;
        if (lVar34 != lVar19) {
          do {
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4ccf8;
            uVar27 = func_0x000141d60460(lVar34);
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd00;
            lVar36 = func_0x000141d5bc00(uVar27);
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd0b;
            cVar7 = FUN_1416e7940(lVar36);
            if (cVar7 == '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd1f;
              cVar7 = func_0x000141e4b370(lVar34,cVar38);
              if (cVar7 != '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd2f;
                uVar27 = func_0x000141d60450(lVar34);
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd37;
                cVar7 = FUN_1416e7940(uVar27);
                if (cVar7 != '\0') {
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd47;
                  uVar27 = func_0x000141d60450(lVar34);
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd4f;
                  uVar27 = func_0x00014170e200(uVar27);
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd57;
                  cVar7 = FUN_1416e7940(uVar27);
                  lVar21 = alStack_2298[0];
                  if (cVar7 == '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4cd6b;
                    cVar7 = FUN_1416e7940(alStack_2298[0]);
                    if (cVar7 != '\0') {
                      lVar36 = lVar21;
                    }
                  }
                }
              }
            }
            else if ((((cVar38 == (&stack0x0000002a)[lVar16]) &&
                      ((&stack0x00000028)[lVar16] == '\0')) && (lVar36 == alStack_22f8[0])) &&
                    (lVar21 != 0)) {
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d189;
              lVar26 = func_0x000141d60450(lVar34);
              if (lVar26 != 0) {
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d196;
                uVar27 = func_0x000141d60450(lVar34);
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d19e;
                cVar7 = func_0x0001400b5ec0(uVar27);
                if ((cVar7 != '\0') && (cVar6 != '\0')) goto LAB_141e4d1aa;
              }
              lVar36 = lVar21;
            }
LAB_141e4d1aa:
            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d1b2;
            cVar7 = FUN_1416e7940(lVar36);
            if (cVar7 != '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d1c2;
              uVar27 = func_0x000141d60450(lVar34);
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d1cd;
              cVar6 = FUN_1416e7940(uVar27);
              if (cVar6 != '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d1e1;
                cVar6 = func_0x000141e4b370(lVar34,cVar38);
                if (cVar6 != '\0') {
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d1f1;
                  cVar6 = func_0x000141d601f0(lVar34);
                  if (cVar6 == '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d201;
                    lVar21 = func_0x000141712a70(uVar27);
                    if (lVar36 == lVar21) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d212;
                      lVar21 = func_0x000141712a60(uVar27);
                      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d21d;
                      lVar26 = FUN_1417121d0(lVar36);
                      if (lVar26 == lVar21) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d22a;
                        lVar19 = func_0x000141d60460(lVar34);
                        if (lVar19 != 0) {
                          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d237;
                          lVar21 = FUN_140685840();
                          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d23f;
                          lVar26 = FUN_140685840();
                          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d24a;
                          uVar13 = func_0x000141d60280(lVar34);
                          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) =
                               *(undefined4 *)(lVar21 + 6000);
                          uVar14 = *(undefined4 *)(lVar26 + 0x1774);
                          *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d269;
                          FUN_141d5bb40(lVar19,lVar36,uVar13,uVar14);
                        }
                        lVar19 = *(longlong *)(&stack0x00000048 + lVar16);
                      }
                      else {
                        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d278;
                        cVar6 = func_0x0001400b5ec0(uVar27);
                        if (cVar6 != '\0') {
                          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d284;
                          uVar22 = func_0x000141712a60(uVar27);
                          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d28f;
                          lVar21 = FUN_14170ff80(uVar22);
                          if (lVar21 == lVar36) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d29c;
                            lVar19 = func_0x000141d60460(lVar34);
                            if (lVar19 != 0) {
                              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d2a9;
                              lVar21 = FUN_140685840();
                              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d2b1;
                              lVar26 = FUN_140685840();
                              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d2bc;
                              uVar13 = func_0x000141d60280(lVar34);
                              *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) =
                                   *(undefined4 *)(lVar21 + 6000);
                              uVar14 = *(undefined4 *)(lVar26 + 0x1774);
                              *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d2db;
                              FUN_141d5ba80(lVar19,uVar22,uVar13,uVar14);
                            }
                            lVar19 = *(longlong *)(&stack0x00000048 + lVar16);
                          }
                          cVar38 = (&stack0x00000029)[lVar16];
                        }
                      }
                    }
                  }
                }
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d2ee;
              cVar6 = FUN_1416e7940(uVar27);
              if (cVar6 != '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d2fe;
                cVar6 = FUN_1400b5a50(uVar27);
                if (cVar6 == '\0') {
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d30e;
                  cVar6 = func_0x000141d601f0(lVar34);
                  if (cVar6 == '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d31e;
                    lVar21 = func_0x000141712a70(uVar27);
                    if (lVar36 != lVar21) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d32f;
                      lVar21 = func_0x000141712a60(uVar27);
                      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d33a;
                      lVar26 = FUN_1417121d0(lVar36);
                      if (lVar26 == lVar21) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d34b;
                        uVar22 = func_0x000141712a60(uVar27);
                        auStackX_18[lVar16] = 0;
                        auStackX_10[lVar16] = 0;
                        auStackX_8[lVar16] = 1;
                        auStackX_18[lVar16 + -0x18] = 1;
                        (&stack0xfffffffffffffff8)[lVar16] = 0;
                        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d375;
                        FUN_1417b0ba0(uVar27,lVar36,uVar22,0);
                        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d37d;
                        lVar21 = func_0x000141d60460(lVar34);
                        if (lVar21 != 0) {
                          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d391;
                          cVar6 = func_0x000141e4b370(lVar34,cVar38);
                          if ((cVar6 != '\0') && ((&stack0x0000002c)[lVar16] == '\0')) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d3a1;
                            lVar26 = FUN_140685840();
                            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d3a9;
                            FUN_140685840();
                            *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d3b4;
                            uVar14 = func_0x000141d60280(lVar34);
                            *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) =
                                 *(undefined4 *)(lVar26 + 6000);
                            *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d3d3;
                            FUN_141d5bb40(lVar21,lVar36,uVar14);
                          }
                        }
                      }
                    }
                  }
                }
              }
              iVar11 = 0;
              do {
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d3eb;
                uVar27 = func_0x000141d60430(lVar34,iVar11);
                *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d3f6;
                cVar6 = FUN_1416e7940(uVar27);
                if (cVar6 != '\0') {
                  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d402;
                  cVar6 = FUN_1400b5a50(uVar27);
                  if (cVar6 == '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d40e;
                    lVar21 = func_0x000141712a70(uVar27);
                    if (lVar36 != lVar21) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d41b;
                      lVar21 = func_0x000141712a60(uVar27);
                      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d426;
                      lVar26 = FUN_1417121d0(lVar36);
                      if (lVar26 == lVar21) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d433;
                        uVar22 = func_0x000141712a60(uVar27);
                        auStackX_18[lVar16] = 0;
                        auStackX_10[lVar16] = 0;
                        auStackX_8[lVar16] = 1;
                        auStackX_18[lVar16 + -0x18] = 1;
                        (&stack0xfffffffffffffff8)[lVar16] = 0;
                        *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d45d;
                        FUN_1417b0ba0(uVar27,lVar36,uVar22,0);
                      }
                    }
                  }
                }
                iVar11 = iVar11 + 1;
                cVar6 = cStack_2338;
              } while (iVar11 != 2);
            }
            lVar34 = lVar34 + 0x70;
            lVar21 = lStack_2318;
          } while (lVar34 != lVar19);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d488;
        func_0x0001400d1b90(aplStack_2348);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d495;
        cVar6 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
        lVar21 = lStack_2318;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d4ab;
      uVar8 = func_0x0001400e3ce0(&stack0x0000002a + lVar16);
      (&stack0x0000002a)[lVar16] = uVar8;
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d4b7;
      cVar6 = func_0x0001400e38d0(uVar8);
      lVar21 = lStack_2318;
    } while (cVar6 != '\0');
    cVar6 = (&stack0x00000028)[lVar16];
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d4d7;
  func_0x000140010ab0(&puStack_2278,&stack0x00000048 + lVar16);
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d4e5;
  uVar27 = func_0x000140010aa0(&puStack_2278,&stack0x00000030 + lVar16);
  *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d4f2;
  cVar38 = func_0x0001400109c0(&stack0x00000048 + lVar16,uVar27);
  lVar19 = alStack_2308[0];
  lVar34 = alStack_22f8[0];
  while (alStack_2308[0] = lVar19, alStack_22f8[0] = lVar34, cVar38 != '\0') {
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d50a;
    puVar23 = (undefined8 *)func_0x00014000b8f0(&stack0x00000048 + lVar16);
    uVar27 = *puVar23;
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d515;
    cVar38 = FUN_1416e7940(uVar27);
    if (cVar38 != '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d521;
      lVar19 = func_0x000141712a60(uVar27);
      if (lVar19 == 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d52e;
        lVar19 = FUN_141e5f130(uVar27);
        if (lVar19 != 0) {
          auStackX_18[lVar16] = 0;
          auStackX_10[lVar16] = 0;
          auStackX_8[lVar16] = 1;
          auStackX_18[lVar16 + -0x18] = 0;
          (&stack0xfffffffffffffff8)[lVar16] = 0;
          *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d55d;
          FUN_1417b0ba0(uVar27,lVar19,0,0);
        }
      }
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d56e;
    func_0x0001400ecbb0(&stack0x00000048 + lVar16,alStack_2298);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d57c;
    uVar27 = func_0x000140010aa0(&puStack_2278,&stack0x00000030 + lVar16);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d589;
    cVar38 = func_0x0001400109c0(&stack0x00000048 + lVar16,uVar27);
    lVar19 = alStack_2308[0];
    lVar34 = alStack_22f8[0];
  }
  cVar38 = (&stack0x0000002b)[lVar16];
  if ((((&stack0x0000002c)[lVar16] != '\0') && (lVar19 != 0)) && (cVar38 == '\0')) {
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d5b7;
    func_0x000141710fc0(lVar19,uStack_2288);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d5c2;
    func_0x000141710f60(lVar19,uStack_2280);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d5cd;
    func_0x000141710f00(lVar19,uStack_2284);
    lVar34 = alStack_22f8[0];
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d5db;
    func_0x000141712740(alStack_22f8[0],0);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d5e5;
    func_0x000141712720(lVar34,0);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d5ef;
    func_0x000141712700(lVar34,0);
  }
  pbVar31 = pbStack_2310;
  if ((&stack0x0000002d)[lVar16] == '\0') {
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d605;
    lVar19 = FUN_140685840();
    iVar11 = *(int *)(lVar19 + 0x1768);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d611;
    lVar19 = FUN_140685840();
    iVar1 = *(int *)(lVar19 + 0x176c);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d61c;
    lVar19 = FUN_140685840();
    iVar2 = *(int *)(lVar19 + 0x1794);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d62b;
    iVar15 = func_0x000141d5bec0(pbStack_2310);
    iVar30 = 0;
    if (iVar2 <= iVar15) {
      iVar30 = iVar15 - iVar2;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d63e;
    uVar9 = func_0x000141712220(lVar34);
    fVar40 = _DAT_1427aace8;
    uVar12 = (uint)uVar9;
    fVar41 = (float)iVar11;
    fVar42 = (float)iVar1;
    if (0 < iVar1) {
      uVar12 = (uint)(((_DAT_1427aace8 - (float)iVar30) * (float)uVar9 * fVar41) / fVar42);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d691;
    func_0x000141712270(lVar34,uVar12 & 0xffff);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d699;
    uVar9 = func_0x000141712240(lVar34);
    uVar12 = (uint)uVar9;
    fVar40 = fVar40 - (float)iVar30;
    if (0 < iVar1) {
      uVar12 = (uint)(((float)uVar9 * fVar40 * fVar41) / fVar42);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d6c8;
    func_0x000141712290(lVar34,uVar12 & 0xffff);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d6d0;
    bVar29 = func_0x000141712340(lVar34);
    uVar12 = (uint)bVar29;
    if (0 < iVar1) {
      uVar12 = (uint)(((float)bVar29 * fVar40 * fVar41) / fVar42);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d6fb;
    func_0x0001417128d0(lVar34,uVar12 & 0xff);
    pbVar31 = pbStack_2310;
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d707;
    fVar40 = (float)func_0x000141d5beb0(pbStack_2310);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d70f;
    lVar19 = FUN_140685840();
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d71a;
    uVar9 = func_0x000141712260(lVar34);
    uVar14 = *(undefined4 *)(lVar19 + 0x178c);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d737;
    uVar10 = func_0x00014001dcb0((int)((float)uVar9 * fVar40),uVar14);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d742;
    func_0x0001417122b0(lVar34,uVar10);
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d752;
    FUN_141782130(lVar34,0,0,0);
  }
  if ((&stack0x00000040)[lVar16] != '\0') {
    *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d767;
    FUN_141e46a10(lVar34);
  }
  lVar19 = lStack_22c0;
  lVar21 = lStack_2320;
  if (cVar6 == '\0') {
    *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d77c;
    cVar6 = func_0x000141713ee0(lStack_22c0);
    if ((cVar6 == '\0') && (cVar38 == '\0')) {
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d792;
      lVar21 = FUN_140685840();
      uVar14 = *(undefined4 *)(lVar21 + 0x1778);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7a0;
      func_0x000141710f00(lVar34,uVar14);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7a5;
      alStack_2308[0] = func_0x0001400e2150();
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7b6;
      func_0x0001400d1b70(alStack_2308,aplStack_2348);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7c3;
      func_0x0001400d1b60(alStack_2308,aplStack_2358);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7d0;
      cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
      lVar21 = lStack_2320;
      while (lStack_2320 = lVar21, cVar38 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7dd;
        uVar8 = func_0x0001400d1ba0(aplStack_2348);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7e8;
        uVar27 = func_0x000141d5f770(pbVar31,uVar8);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7f0;
        uVar14 = func_0x000141d5c260(uVar27);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d7fa;
        func_0x000141710f60(lVar34,uVar14);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d803;
        func_0x0001400d1b90(aplStack_2348);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d810;
        cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
        lVar21 = lStack_2320;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d824;
      func_0x000141d5fca0(lVar21,alStack_2308);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d832;
      func_0x0001400e33a0(alStack_2308,&stack0x00000030 + lVar16);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d840;
      func_0x0001400e3380(alStack_2308,&stack0x00000048 + lVar16);
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d84f;
      cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16,&stack0x00000048 + lVar16);
      while (cVar38 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d85d;
        uVar27 = func_0x00014000b8f0(&stack0x00000030 + lVar16);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d867;
        uVar27 = func_0x000141d60400(uVar27,0);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d872;
        lVar21 = func_0x00014000b8f0(uVar27);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d87d;
        lVar36 = func_0x0001400afe60(uVar27);
        for (; lVar21 != lVar36; lVar21 = lVar21 + 0x70) {
          *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d88f;
          cVar38 = func_0x000141e4b370(lVar21,0);
          if (cVar38 != '\0') {
            *(undefined1 **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d89e;
            FUN_141e4e5b0(lVar21);
          }
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d8b1;
        func_0x0001400e3340(&stack0x00000030 + lVar16);
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d8c0;
        cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16);
        lVar21 = lStack_2320;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d8d0;
      lVar36 = FUN_1417121d0(lVar34);
      if (lVar19 != lVar36) {
        *(undefined8 *)((longlong)&uStack_30 + lVar16) = 0x141e4d8de;
        uVar27 = FUN_1417100c0(lStack_22c8);
        auStackX_10[lVar16] = 1;
        auStackX_8[lVar16] = 0;
        *(undefined4 *)(auStackX_18 + lVar16 + -0x18) = 0;
        (&stack0xfffffffffffffff8)[lVar16] = 1;
        *(undefined **)((longlong)&uStack_30 + lVar16) = &LAB_141e4d906;
        FUN_1417b49e0(lVar34,lVar19,uVar27,0);
      }
      plVar20 = aplStack_2330[0];
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d912;
      cVar38 = FUN_1416e7940(aplStack_2330[0]);
      if (cVar38 == '\0') {
code_r0x000141e4d927:
        bVar39 = false;
      }
      else {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d91e;
        cVar38 = FUN_1417116d0(plVar20);
        if (cVar38 != '\x03') goto code_r0x000141e4d927;
        bVar39 = true;
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d933;
      FUN_14001c860(alStack_2298);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d93d;
      FUN_140010af0(&plStack_22b8);
      bVar5 = false;
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d94d;
      func_0x000141d5fca0(lVar21,alStack_22f8);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d95a;
      func_0x0001400e33a0(alStack_22f8,alStack_2308);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d967;
      func_0x0001400e3380(alStack_22f8,auStack_22e8);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d974;
      cVar38 = func_0x0001400109c0(alStack_2308,auStack_22e8);
      lVar21 = lStack_2320;
      if (cVar38 != '\0') {
        do {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d989;
          uVar27 = func_0x00014000b8f0(alStack_2308);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d993;
          uVar27 = func_0x000141d60400(uVar27,0);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d99e;
          lVar36 = func_0x00014000b8f0(uVar27);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d9a9;
          lVar26 = func_0x0001400afe60(uVar27);
          for (; lVar36 != lVar26; lVar36 = lVar36 + 0x70) {
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d9bf;
            cVar38 = func_0x000141e4b370(lVar36,0);
            if (cVar38 == '\0') goto code_r0x000141e4dab2;
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d9cf;
            lVar24 = func_0x000141d60460(lVar36);
            if (lVar24 == 0) {
code_r0x000141e4da02:
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da0e;
              func_0x000141d60470(lVar36,aplStack_2358);
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da1c;
              func_0x000140010a00(aplStack_2358,&stack0x00000030 + lVar16);
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da29;
              func_0x0001400109e0(aplStack_2358,aplStack_2348);
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da37;
              cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16);
              while (cVar38 != '\0') {
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da4a;
                puVar23 = (undefined8 *)func_0x00014000b8f0(&stack0x00000030 + lVar16);
                *(undefined8 *)(&stack0x00000048 + lVar16) = *puVar23;
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da57;
                cVar38 = FUN_1416e7940();
                if (cVar38 != '\0') {
                  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da65;
                  cVar38 = FUN_1400b5a50(*(undefined8 *)(&stack0x00000048 + lVar16));
                  if (cVar38 == '\0') {
                    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da73;
                    lVar24 = func_0x000141712a60(*(undefined8 *)(&stack0x00000048 + lVar16));
                    if (lVar24 == lVar19) {
                      if (lStack_22c8 == *(longlong *)(&stack0x00000048 + lVar16)) {
                        bVar5 = true;
                      }
                      else {
                        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4da96;
                        FUN_14001a0c0(&plStack_22b8,&stack0x00000048 + lVar16);
                      }
                    }
                  }
                }
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4daa0;
                func_0x0001400109d0(&stack0x00000030 + lVar16);
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4daae;
                cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16);
              }
            }
            else {
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d9dc;
              cVar38 = func_0x000141d5bbf0(lVar24);
              if ((cVar38 == '\x01') || (cVar38 == '\x02')) goto code_r0x000141e4da02;
              if (cVar38 == '\x06') {
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4d9fa;
                cVar38 = func_0x000141d60290(lVar21);
                if (cVar38 != '\0') goto code_r0x000141e4da02;
              }
            }
code_r0x000141e4dab2:
          }
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dac8;
          func_0x0001400e3340(alStack_2308);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dad5;
          cVar38 = func_0x0001400109c0(alStack_2308);
          plVar20 = aplStack_2330[0];
        } while (cVar38 != '\0');
        if (bVar5) {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4daf3;
          FUN_14001c660(&plStack_22b8,&lStack_22c8);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4daff;
          FUN_141e4c040(lStack_22c8,lVar34);
        }
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db0d;
      func_0x000140010ab0(&plStack_22b8,&stack0x00000048 + lVar16);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db1a;
      func_0x000140010aa0(&plStack_22b8,aplStack_2330);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db28;
      cVar38 = func_0x0001400109c0(&stack0x00000048 + lVar16,aplStack_2330);
      pbVar32 = pbStack_2310;
      while (cVar38 != '\0') {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db4a;
        puVar23 = (undefined8 *)func_0x00014000b8f0(&stack0x00000048 + lVar16);
        uVar27 = *puVar23;
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db55;
        cVar38 = FUN_140015460(uVar27);
        if (cVar38 == '\0') {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db61;
          cVar38 = FUN_140015420(uVar27);
          if (cVar38 != '\0') goto code_r0x000141e4db71;
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db6d;
          cVar38 = FUN_1400153e0(uVar27);
          if (cVar38 != '\0') goto code_r0x000141e4db71;
        }
        else {
code_r0x000141e4db71:
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db79;
          uVar22 = func_0x000141712a70(uVar27);
          *(undefined8 *)(&stack0x00000030 + lVar16) = uVar22;
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db8c;
          lVar19 = func_0x00014001c550(alStack_2298,&stack0x00000030 + lVar16);
          if (lVar19 == 0) {
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4db99;
            cVar38 = func_0x00014075d8f0(pbVar32);
            if (cVar38 != '\0') {
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dba5;
              lVar19 = func_0x000141712a70(uVar27);
              if (lVar19 == lVar34) goto code_r0x000141e4dbc3;
            }
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dbb2;
            alStack_2308[0] = func_0x000141712a70(uVar27);
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dbc3;
            FUN_14001a0c0(alStack_2298,alStack_2308);
          }
        }
code_r0x000141e4dbc3:
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dbcb;
        cVar38 = FUN_1417b0580(uVar27);
        if (cVar38 != '\0') {
          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) = 1;
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dbef;
          func_0x000141568ae0(_DAT_142e99738,0x38,0,0);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dbfb;
          FUN_141720240(&DAT_142c64650);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dc03;
          uVar8 = func_0x000141710250(lVar34);
          auStackX_18[lVar16 + -0x18] = 0;
          (&stack0xfffffffffffffff8)[lVar16] = 0;
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dc22;
          func_0x00014171f480(&DAT_142c64650,uVar8,0,0);
          pcVar4 = *(code **)(_DAT_142c64650 + 8);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dc38;
          uVar22 = (*pcVar4)(&DAT_142c64650,0x1d523);
          auStackX_18[lVar16 + -0x18] = 0;
          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) = 0;
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dc56;
          FUN_14000fd60(uVar22,0,0);
        }
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dc5e;
        func_0x000141712a60(uVar27);
        auStackX_18[lVar16] = 0;
        auStackX_10[lVar16] = 0;
        auStackX_8[lVar16] = 1;
        auStackX_18[lVar16 + -0x18] = 1;
        (&stack0xfffffffffffffff8)[lVar16] = 0;
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dc88;
        FUN_1417b0ba0(uVar27,lVar34);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dc92;
        func_0x000140014480(&stack0x00000048 + lVar16);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dca0;
        cVar38 = func_0x0001400109c0(&stack0x00000048 + lVar16,aplStack_2330);
        lVar19 = lStack_22c0;
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dcb5;
      cVar38 = func_0x00014001ad90(alStack_2298);
      if (cVar38 == '\0') {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dcc7;
        func_0x000140010ab0(alStack_2298,&stack0x00000048 + lVar16);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dcd4;
        func_0x000140010aa0(alStack_2298,aplStack_2330);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dce2;
        cVar38 = func_0x0001400109c0(&stack0x00000048 + lVar16,aplStack_2330);
        while (cVar38 != '\0') {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dcf0;
          puVar23 = (undefined8 *)func_0x00014000b8f0(&stack0x00000048 + lVar16);
          auStackX_18[lVar16 + -0x18] = 0;
          (&stack0xfffffffffffffff8)[lVar16] = 0;
          uVar27 = *puVar23;
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd0b;
          FUN_1417b1eb0(uVar27,0,1);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd15;
          func_0x000140014480(&stack0x00000048 + lVar16);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd23;
          cVar38 = func_0x0001400109c0(&stack0x00000048 + lVar16);
        }
      }
      if (!bVar39) {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd38;
        cVar38 = FUN_1416e7940(plVar20);
        if (cVar38 != '\0') {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd48;
          cVar38 = FUN_1417116d0(plVar20);
          if (cVar38 == '\x03') {
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd58;
            lVar21 = func_0x000141712a60(plVar20);
            if (lVar21 == lVar19) {
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd69;
              lVar19 = func_0x000141712a70(plVar20);
              if (lVar19 != lVar34) {
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd7e;
                FUN_141720240(&DAT_142c64650);
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dd86;
                uVar10 = func_0x000141711640(plVar20);
                *(undefined2 *)(auStackX_18 + lVar16 + -0x18) = 0;
                *(undefined2 *)(&stack0xfffffffffffffff8 + lVar16) = 0;
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dda9;
                func_0x00014171fe20(&DAT_142c64650,uVar10,0,0);
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4ddb1;
                uVar27 = func_0x000141712a70(plVar20);
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4ddb9;
                uVar8 = func_0x000141710250(uVar27);
                auStackX_18[lVar16 + -0x18] = 0;
                (&stack0xfffffffffffffff8)[lVar16] = 0;
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4ddd6;
                func_0x00014171f480(&DAT_142c64650,uVar8,0,0);
                pcVar4 = *(code **)(_DAT_142c64650 + 8);
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4ddec;
                uVar27 = (*pcVar4)(&DAT_142c64650,0x3aaa4);
                auStackX_18[lVar16 + -0x18] = 0;
                *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) = 0;
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de04;
                FUN_14000fd60(uVar27,0,0,1);
              }
            }
          }
        }
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de0e;
      FUN_1400152f0(&plStack_22b8);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de18;
      FUN_14009f3c0(alStack_2298);
      cVar6 = (&stack0x00000028)[lVar16];
      lVar21 = lStack_2320;
      goto code_r0x000141e4e2a2;
    }
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de2b;
    cVar6 = func_0x000141713ee0(lVar19);
    lVar21 = lStack_2320;
    if ((cVar6 == '\0') && (cVar38 != '\0')) {
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de4c;
      func_0x000141d5fca0(lStack_2320,auStack_22e8);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de5a;
      func_0x0001400e33a0(auStack_22e8,&stack0x00000030 + lVar16);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de67;
      func_0x0001400e3380(auStack_22e8,aplStack_2330);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de75;
      cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16,aplStack_2330);
      while (cVar38 != '\0') {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de8a;
        uVar27 = func_0x00014000b8f0(&stack0x00000030 + lVar16);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de94;
        uVar27 = func_0x000141d60400(uVar27,0);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4de9f;
        lVar19 = func_0x00014000b8f0(uVar27);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4deaa;
        lVar36 = func_0x0001400afe60(uVar27);
        for (; lVar19 != lVar36; lVar19 = lVar19 + 0x70) {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4debc;
          cVar38 = func_0x000141e4b370(lVar19,0);
          if (cVar38 != '\0') {
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4decb;
            FUN_141e4e5b0(lVar19);
          }
        }
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dede;
        func_0x0001400e3340(&stack0x00000030 + lVar16);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4deec;
        cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16);
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4defa;
      uVar27 = func_0x000141d60370(lVar21,0);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df02;
      uVar27 = func_0x000141d60360(uVar27);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df0d;
      cVar38 = FUN_1416e7940(uVar27);
      if (cVar38 != '\0') {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df16;
        aplStack_2330[0] = (longlong *)func_0x0001400e2150();
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df27;
        func_0x0001400d1b70(aplStack_2330,aplStack_2348);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df34;
        func_0x0001400d1b60(aplStack_2330,aplStack_2358);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df41;
        cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
        while (cVar38 != '\0') {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df4e;
          uVar8 = func_0x0001400d1ba0(aplStack_2348);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df59;
          uVar22 = func_0x000141d5f770(pbVar31,uVar8);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df61;
          uVar14 = func_0x000141d5c260(uVar22);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df6b;
          func_0x000141710f60(uVar27,uVar14);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df74;
          func_0x0001400d1b90(aplStack_2348);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df81;
          cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
        }
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4df91;
      FUN_141e4c040(lStack_22c8,lVar34);
    }
    else {
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dfa8;
      cVar38 = func_0x000141713ee0(lVar19);
      lVar21 = lStack_2320;
      if (cVar38 != '\0') {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dfbc;
        func_0x000141d5fca0(lStack_2320,auStack_22e8);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dfca;
        func_0x0001400e33a0(auStack_22e8,&stack0x00000030 + lVar16);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dfd7;
        func_0x0001400e3380(auStack_22e8,aplStack_2330);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dfe5;
        cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16,aplStack_2330);
        while (cVar38 != '\0') {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4dffa;
          uVar27 = func_0x00014000b8f0(&stack0x00000030 + lVar16);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e004;
          uVar27 = func_0x000141d60400(uVar27,0);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e00f;
          lVar21 = func_0x00014000b8f0(uVar27);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e01a;
          lVar36 = func_0x0001400afe60(uVar27);
          for (; lVar21 != lVar36; lVar21 = lVar21 + 0x70) {
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e02c;
            cVar38 = func_0x000141e4b370(lVar21,0);
            if (cVar38 != '\0') {
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e038;
              lVar26 = func_0x000141d60460(lVar21);
              if (lVar26 != 0) {
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e045;
                lVar24 = FUN_140685840();
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e050;
                uVar14 = func_0x000141d60280(lVar21);
                *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) =
                     *(undefined4 *)(lVar24 + 0x1764);
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e06e;
                FUN_141d5ba80(lVar26,lVar19,uVar14,100);
              }
            }
          }
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e081;
          func_0x0001400e3340(&stack0x00000030 + lVar16);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e08f;
          cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16);
          lVar21 = lStack_2320;
        }
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e0a0;
        aplStack_2330[0] = (longlong *)func_0x0001400e2150();
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e0b1;
        func_0x0001400d1b70(aplStack_2330,aplStack_2348);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e0be;
        func_0x0001400d1b60(aplStack_2330,aplStack_2358);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e0cb;
        cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
        pbVar32 = pbStack_2310;
        while (cVar38 != '\0') {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e0dc;
          uVar8 = func_0x0001400d1ba0(aplStack_2348);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e0e7;
          uVar27 = func_0x000141d5f770(pbVar32,uVar8);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e0ef;
          uVar14 = func_0x000141d5c260(uVar27);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e0f9;
          func_0x0001416fce40(lVar19,uVar14);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e102;
          func_0x0001400d1b90(aplStack_2348);
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e10f;
          cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
        }
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e11f;
        FUN_141e4c040(lStack_22c8,lVar34);
        cVar6 = (&stack0x00000028)[lVar16];
        goto code_r0x000141e4e2a2;
      }
    }
  }
  else {
    pbVar32 = pbStack_2310;
    if (cVar6 != '\x01') goto code_r0x000141e4e2a2;
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e144;
    func_0x000141d5fca0(lStack_2320,auStack_22e8);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e152;
    func_0x0001400e33a0(auStack_22e8,&stack0x00000030 + lVar16);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e15f;
    func_0x0001400e3380(auStack_22e8,aplStack_2330);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e16d;
    cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16,aplStack_2330);
    lVar19 = lStack_22c0;
    while (lStack_22c0 = lVar19, cVar38 != '\0') {
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e17b;
      uVar27 = func_0x00014000b8f0(&stack0x00000030 + lVar16);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e185;
      uVar27 = func_0x000141d60400(uVar27,0);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e190;
      lVar19 = func_0x00014000b8f0(uVar27);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e19b;
      lVar36 = func_0x0001400afe60(uVar27);
      for (; lVar19 != lVar36; lVar19 = lVar19 + 0x70) {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e1ad;
        cVar38 = func_0x000141e4b370(lVar19,1);
        if (cVar38 != '\0') {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e1bc;
          FUN_141e4e5b0(lVar19,lVar34);
        }
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e1cf;
      func_0x0001400e3340(&stack0x00000030 + lVar16);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e1dd;
      cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16);
      lVar19 = lStack_22c0;
    }
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e1ed;
    cVar38 = FUN_1416e7940(lVar19);
    if (cVar38 == '\0') {
code_r0x000141e4e201:
      bVar39 = false;
    }
    else {
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e1f9;
      cVar38 = func_0x000141713ee0(lVar19);
      if (cVar38 == '\0') goto code_r0x000141e4e201;
      bVar39 = true;
    }
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e208;
    aplStack_2330[0] = (longlong *)func_0x0001400e2150();
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e219;
    func_0x0001400d1b70(aplStack_2330,aplStack_2348);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e226;
    func_0x0001400d1b60(aplStack_2330,aplStack_2358);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e233;
    cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
    if (cVar38 != '\0') {
      do {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e249;
        uVar8 = func_0x0001400d1ba0(aplStack_2348);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e254;
        uVar27 = func_0x000141d5f770(pbVar31,uVar8);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e25c;
        uVar14 = func_0x000141d5c260(uVar27);
        if (bVar39) {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e26a;
          func_0x0001416fce40(lVar19);
        }
        else {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e274;
          func_0x000141710f60(lVar34,uVar14);
        }
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e27d;
        func_0x0001400d1b90(aplStack_2348);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e28a;
        cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
      } while (cVar38 != '\0');
      cVar6 = (&stack0x00000028)[lVar16];
      pbVar32 = pbStack_2310;
      goto code_r0x000141e4e2a2;
    }
  }
  cVar6 = (&stack0x00000028)[lVar16];
  pbVar32 = pbStack_2310;
code_r0x000141e4e2a2:
  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e2aa;
  uVar27 = func_0x000141d5bdf0(pbVar32);
  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e2ba;
  func_0x000140010ab0(uVar27,&stack0x00000048 + lVar16);
  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e2c7;
  uVar22 = func_0x000140010aa0(uVar27,&stack0x00000030 + lVar16);
  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e2d4;
  cVar38 = func_0x0001400109c0(&stack0x00000048 + lVar16,uVar22);
  lVar19 = lStack_2318;
  while (cVar38 != '\0') {
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e2ea;
    puVar23 = (undefined8 *)func_0x00014000b8f0(&stack0x00000048 + lVar16);
    uVar22 = *puVar23;
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e2f5;
    cVar38 = FUN_1416e7940(uVar22);
    if (cVar38 != '\0') {
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e301;
      cVar38 = FUN_1400b5a50(uVar22);
      if (cVar38 == '\0') {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e314;
        FUN_141e595a0(uVar22,cVar6,lVar19);
      }
    }
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e325;
    func_0x0001400ecbb0(&stack0x00000048 + lVar16,aplStack_2330,0);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e332;
    uVar22 = func_0x000140010aa0(uVar27,&stack0x00000030 + lVar16);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e33f;
    cVar38 = func_0x0001400109c0(&stack0x00000048 + lVar16,uVar22);
  }
  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e34f;
  func_0x000141d5fca0(lVar21,auStack_22e8);
  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e35d;
  func_0x0001400e33a0(auStack_22e8,&stack0x00000030 + lVar16);
  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e36a;
  func_0x0001400e3380(auStack_22e8,alStack_2308);
  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e378;
  cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16,alStack_2308);
  do {
    if (cVar38 == '\0') {
      if (((&stack0x00000028)[lVar16] == '\0') && ((&stack0x0000002d)[lVar16] == '\0')) {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e523;
        cVar38 = func_0x000141713ee0(lStack_22c0);
        if (cVar38 == '\0') {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e52f;
          FUN_14131ab40(lVar21);
        }
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e538;
      FUN_1417463e0(0,0);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e542;
      FUN_1400152f0(&puStack_2268);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e54c;
      FUN_1400152f0(&puStack_2278);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e559;
      func_0x0001400b4030(auStack_21a8);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e568;
      FUN_1412286e0(uStack_78 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar16));
      return;
    }
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e38a;
    uVar27 = func_0x00014000b8f0(&stack0x00000030 + lVar16);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e392;
    aplStack_2330[0] = (longlong *)func_0x0001400d1bb0();
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e3a3;
    func_0x0001400d1b70(aplStack_2330,aplStack_2348);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e3b0;
    func_0x0001400d1b60(aplStack_2330,aplStack_2358);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e3bd;
    cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
    while (cVar38 != '\0') {
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e3ce;
      cVar38 = func_0x0001400d1ba0(aplStack_2348);
      if (cVar38 != '\0') {
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e3e1;
        uVar22 = func_0x000141d60390(uVar27,cVar38);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e3ec;
        lVar19 = func_0x00014000b8f0(uVar22);
        *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e3f7;
        lVar34 = func_0x0001400afe60(uVar22);
        for (; lVar19 != lVar34; lVar19 = lVar19 + 0x70) {
          *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e40b;
          lVar21 = func_0x000141d60460(lVar19);
          if (lVar21 != 0) {
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e41f;
            uVar22 = func_0x000141d60450(lVar19);
            *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e42a;
            cVar38 = FUN_1416e7940(uVar22);
            if (cVar38 != '\0') {
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e43a;
              uVar25 = func_0x000141712a60(uVar22);
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e445;
              cVar38 = FUN_1416e7940(uVar25);
              if (cVar38 != '\0') {
                *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e451;
                cVar38 = func_0x000141713ee0(uVar25);
                if (cVar38 != '\0') {
                  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e45a;
                  lVar36 = FUN_140685840();
                  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e465;
                  uVar14 = func_0x000141d60280(lVar19);
                  *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) =
                       *(undefined4 *)(lVar36 + 0x1764);
                  *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e483;
                  FUN_141d5ba80(lVar21,uVar25,uVar14,100);
                  goto code_r0x000141e4e4bd;
                }
              }
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e48a;
              lVar36 = FUN_140685840();
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e495;
              uVar14 = func_0x000141d60280(lVar19);
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e49f;
              uVar22 = func_0x000141712a70(uVar22);
              *(undefined4 *)(&stack0xfffffffffffffff8 + lVar16) = *(undefined4 *)(lVar36 + 0x1764);
              *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e4bd;
              FUN_141d5bb40(lVar21,uVar22,uVar14,100);
            }
          }
code_r0x000141e4e4bd:
        }
      }
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e4d3;
      func_0x0001400d1b90(aplStack_2348);
      *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e4e0;
      cVar38 = func_0x0001400d1b80(aplStack_2348,aplStack_2358);
    }
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e4f2;
    func_0x0001400e3340(&stack0x00000030 + lVar16);
    *(undefined **)((longlong)&uStack_30 + lVar16) = &UNK_141e4e500;
    cVar38 = func_0x0001400109c0(&stack0x00000030 + lVar16,alStack_2308);
    lVar21 = lStack_2320;
  } while( true );
}

