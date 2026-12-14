
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141762270(ulonglong param_1,undefined1 param_2)

{
  code *pcVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  char cVar5;
  undefined2 uVar6;
  int iVar7;
  uint uVar8;
  longlong lVar9;
  longlong lVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  longlong lVar13;
  longlong *plVar14;
  undefined8 uVar15;
  undefined8 unaff_RBX;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  longlong *plVar16;
  undefined1 *puVar17;
  ulonglong uVar18;
  longlong *plVar19;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar20;
  undefined4 auStackX_8 [2];
  undefined8 uStackX_10;
  undefined8 uStackX_18;
  undefined1 auStackX_20 [8];
  longlong lStack_2248;
  undefined4 auStack_2240 [2];
  undefined8 uStack_2238;
  undefined8 uStack_2230;
  undefined1 auStack_2228 [88];
  undefined8 uStack_21d0;
  undefined8 uStack_21c8;
  undefined8 uStack_21c0;
  undefined8 uStack_21b8;
  undefined8 uStack_2178;
  undefined1 auStack_2168 [8216];
  longlong *plStack_150;
  longlong *plStack_148;
  longlong *plStack_140;
  longlong *plStack_138;
  undefined1 auStack_108 [208];
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  if (9 < (uint)param_1) {
    return;
  }
  uStack_30 = 0x141762294;
  lVar9 = FUN_141229490();
  lVar13 = _DAT_142e98bc8;
  lVar9 = -lVar9;
  uStack_2230 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000022b0 + lVar9) = unaff_RBX;
  *(undefined8 *)(&stack0x000022b8 + lVar9) = unaff_RSI;
  *(undefined8 *)(&stack0x000022c0 + lVar9) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar9);
  (&stack0x00000038)[lVar9] = param_2;
  uVar18 = param_1 & 0xffffffff;
  *(int *)(&stack0x00000050 + lVar9) = (int)param_1;
  plVar19 = (longlong *)(_DAT_142e98bc8 + 0xd8);
  pcVar1 = *(code **)(*plVar19 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417622eb;
  cVar5 = (*pcVar1)(plVar19);
  if ((cVar5 == '\0') ||
     (plVar2 = (longlong *)plVar19[uVar18 * 6 + 0xb11], plVar2 == (longlong *)0x0))
  goto LAB_141762a74;
  pcVar1 = *(code **)(*plVar2 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762317;
  cVar5 = (*pcVar1)(plVar2);
  if (cVar5 == '\0') goto LAB_141762a74;
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762324;
  lVar10 = FUN_14000f0b0();
  plVar16 = *(longlong **)(lVar10 + 0x20);
  plVar14 = plVar16 + *(longlong *)(lVar10 + 0x10);
  for (; plVar16 != plVar14; plVar16 = plVar16 + 1) {
    lVar10 = *plVar16;
    *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762353;
    iVar7 = FUN_141f3ae00(lVar10 + 0x71,&UNK_142082b98);
    if (iVar7 == 0) goto LAB_141762368;
  }
  lVar10 = 0;
LAB_141762368:
  plVar14 = (longlong *)0x0;
  lStack_2248 = 0;
  if ((lVar10 != 0) &&
     (lStack_2248 = *(longlong *)
                     (*(longlong *)(*(longlong *)(*(longlong *)(lVar10 + 0x478) + 0x138) + 0x60) +
                     0x10), lStack_2248 != 0)) {
    *(undefined1 **)((longlong)&uStack_30 + lVar9) = &LAB_141762398;
    FUN_141575310(lStack_2248);
  }
  plVar16 = (longlong *)plVar2[10];
  if (plVar16 == (longlong *)0x0) {
LAB_1417624aa:
    if ((char)plVar2[3] == '\b') {
      plVar16 = *(longlong **)(lVar13 + 0xe0);
      if (plVar16 != (longlong *)0x0) {
        pcVar1 = *(code **)(*plVar16 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417624c7;
        cVar5 = (*pcVar1)(plVar16);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417624d3;
          plVar11 = (longlong *)FUN_1417100c0(plVar16);
          if (plVar11 != (longlong *)0x0) {
            pcVar1 = *(code **)(*plVar11 + 0x48);
            *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417624e4;
            cVar5 = (*pcVar1)(plVar11);
            if (cVar5 != '\0') {
              plVar14 = (longlong *)plVar11[4];
            }
          }
        }
      }
      plVar19 = (longlong *)plVar19[uVar18 * 6 + 0xb14];
      if (plVar14 != (longlong *)0x0) {
        pcVar1 = *(code **)(*plVar14 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176250c;
        cVar5 = (*pcVar1)(plVar14);
        if ((cVar5 != '\0') && (plVar19 != (longlong *)0x0)) {
          pcVar1 = *(code **)(*plVar19 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762527;
          cVar5 = (*pcVar1)(plVar19);
          if (cVar5 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762537;
            cVar5 = FUN_140015460(plVar16);
            if (cVar5 != '\0') {
              *(undefined8 *)(&stack0x00000040 + lVar9) = 0;
              *(undefined8 *)(&stack0x00000048 + lVar9) = 0;
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762553;
              puVar12 = (undefined8 *)FUN_1400b4a00(extraout_XMM0_Da,0,0);
              *(undefined8 **)(&stack0x00000040 + lVar9) = puVar12;
              puVar3 = (undefined8 *)*puVar12;
              *puVar12 = puVar12;
              puVar12[1] = puVar12;
              *(undefined8 *)(&stack0x00000048 + lVar9) = 0;
              while (puVar3 != puVar12) {
                puVar4 = (undefined8 *)*puVar3;
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176257f;
                FUN_1400b3de0(puVar3 + 0x40e);
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762585;
                lVar13 = FUN_140014ed0();
                plVar11 = *(longlong **)(lVar13 + 0x28);
                pcVar1 = *(code **)(*plVar11 + 0x58);
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762592;
                (*pcVar1)(plVar11,puVar3);
                puVar3 = puVar4;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417625a6;
              FUN_1400b3cd0(auStack_2168);
              uStack_21d0 = 0;
              uStack_21c8 = 0;
              uStack_21c0 = 0;
              uStack_21b8 = 0;
              uStack_2178 = 0;
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417625c4;
              FUN_1400b3c30(auStack_2228);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417625ce;
              FUN_1400b3d40(auStack_2168);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417625da;
              FUN_141720240(&DAT_142c64650);
              _DAT_142c6719a = (undefined2)plVar16[1];
              _DAT_142c67198 = (undefined2)plVar14[1];
              _DAT_142c6719c = 0;
              _DAT_142c671a0 = 0;
              DAT_142c671c0 = (undefined1)plVar19[1];
              _DAT_142c671c1 = 0;
              pcVar1 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176264a;
              plStack_150 = plVar16;
              plStack_148 = plVar14;
              plStack_140 = plVar14;
              plStack_138 = plVar14;
              uVar15 = (*pcVar1)(&DAT_142c64650,0x493f8);
              puVar17 = auStack_2168;
              for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                *puVar17 = 0;
                puVar17 = puVar17 + 1;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762669;
              uVar20 = FUN_1417204c0(auStack_2168,uVar15,0xfff);
              puVar3 = (undefined8 *)puVar12[1];
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176267c;
              uVar15 = FUN_1400d41e0(uVar20,puVar12,puVar3,auStack_2168);
              if (*(longlong *)(&stack0x00000048 + lVar9) == 0x7b4dc992aa063) {
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762abd;
                FUN_141227b78(&UNK_142575aa0);
                pcVar1 = (code *)swi(3);
                (*pcVar1)();
                return;
              }
              *(longlong *)(&stack0x00000048 + lVar9) = *(longlong *)(&stack0x00000048 + lVar9) + 1;
              puVar12[1] = uVar15;
              *puVar3 = uVar15;
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417626b3;
              FUN_1400b3d40(auStack_2168);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417626bf;
              FUN_141720240(&DAT_142c64650);
              _DAT_142c6719a = (undefined2)plVar14[1];
              _DAT_142c67198 = (undefined2)plVar16[1];
              _DAT_142c6719c = 0;
              _DAT_142c671a0 = 0;
              DAT_142c671c0 = (undefined1)plVar19[1];
              _DAT_142c671c1 = 0;
              pcVar1 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176272d;
              plStack_150 = plVar16;
              plStack_148 = plVar14;
              plStack_140 = plVar16;
              plStack_138 = plVar16;
              uVar15 = (*pcVar1)(&DAT_142c64650,0x493f9);
              puVar17 = auStack_2168;
              for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                *puVar17 = 0;
                puVar17 = puVar17 + 1;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176274c;
              uVar20 = FUN_1417204c0(auStack_2168,uVar15,0xfff);
              lVar13 = *(longlong *)(&stack0x00000040 + lVar9);
              puVar3 = *(undefined8 **)(lVar13 + 8);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762764;
              uVar15 = FUN_1400d41e0(uVar20,lVar13,puVar3,auStack_2168);
              if (*(longlong *)(&stack0x00000048 + lVar9) == 0x7b4dc992aa063) {
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762aca;
                FUN_141227b78(&UNK_142575aa0);
                pcVar1 = (code *)swi(3);
                (*pcVar1)();
                return;
              }
              *(longlong *)(&stack0x00000048 + lVar9) = *(longlong *)(&stack0x00000048 + lVar9) + 1;
              *(undefined8 *)(lVar13 + 8) = uVar15;
              *puVar3 = uVar15;
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762791;
              FUN_1400b3d40(auStack_2168);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176279d;
              FUN_141720240(&DAT_142c64650);
              _DAT_142c6719a = (undefined2)plVar16[1];
              _DAT_142c67198 = (undefined2)plVar14[1];
              _DAT_142c6719c = 0;
              _DAT_142c671a0 = 0;
              DAT_142c671ac = *(undefined1 *)(plVar14[3] + 8);
              _DAT_142c671ad = 0;
              pcVar1 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176280f;
              plStack_150 = plVar16;
              plStack_148 = plVar14;
              plStack_140 = plVar14;
              plStack_138 = plVar14;
              uVar15 = (*pcVar1)(&DAT_142c64650,0x493fa);
              puVar17 = auStack_2168;
              for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
                *puVar17 = 0;
                puVar17 = puVar17 + 1;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176282e;
              uVar20 = FUN_1417204c0(auStack_2168,uVar15,0xfff);
              lVar13 = *(longlong *)(&stack0x00000040 + lVar9);
              puVar3 = *(undefined8 **)(lVar13 + 8);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762846;
              uVar15 = FUN_1400d41e0(uVar20,lVar13,puVar3,auStack_2168);
              if (*(longlong *)(&stack0x00000048 + lVar9) == 0x7b4dc992aa063) {
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762ab0;
                FUN_141227b78(&UNK_142575aa0);
                pcVar1 = (code *)swi(3);
                (*pcVar1)();
                return;
              }
              *(longlong *)(&stack0x00000048 + lVar9) = *(longlong *)(&stack0x00000048 + lVar9) + 1;
              *(undefined8 *)(lVar13 + 8) = uVar15;
              *puVar3 = uVar15;
              (&stack0xfffffffffffffff8)[lVar9] = 0;
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762886;
              FUN_1400b3e80(&stack0x00000040 + lVar9,0,1);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762890;
              FUN_1400b3de0(auStack_2228);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176289d;
              FUN_1400b3de0(auStack_108);
              puVar3 = *(undefined8 **)(&stack0x00000040 + lVar9);
              puVar12 = (undefined8 *)*puVar3;
              *puVar3 = puVar3;
              puVar3[1] = puVar3;
              while (puVar12 != puVar3) {
                puVar4 = (undefined8 *)*puVar12;
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417628cf;
                FUN_1400b3de0(puVar12 + 0x40e);
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417628d5;
                lVar13 = FUN_140014ed0();
                plVar19 = *(longlong **)(lVar13 + 0x28);
                pcVar1 = *(code **)(*plVar19 + 0x58);
                *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417628e2;
                (*pcVar1)(plVar19,puVar12);
                puVar12 = puVar4;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417628f0;
              lVar13 = FUN_140014ed0();
              plVar19 = *(longlong **)(lVar13 + 0x28);
              pcVar1 = *(code **)(*plVar19 + 0x58);
              *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417628fd;
              (*pcVar1)(plVar19,puVar3);
            }
          }
        }
      }
      if (plVar16 != (longlong *)0x0) {
        pcVar1 = *(code **)(*plVar16 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762912;
        cVar5 = (*pcVar1)(plVar16);
        if (cVar5 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176291f;
          lVar13 = FUN_140685840();
          *(undefined1 *)((longlong)&uStackX_18 + lVar9) = 0;
          *(undefined1 *)((longlong)&uStackX_10 + lVar9) = 0;
          *(undefined1 *)((longlong)auStackX_8 + lVar9) = 0;
          auStackX_20[lVar9 + -0x20] = 1;
          uVar20 = *(undefined4 *)(lVar13 + 0xc0);
          *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762947;
          FUN_1417afc10(plVar16,0,uVar20,0);
          *(undefined4 *)((longlong)&uStackX_10 + lVar9) = 0;
          *(undefined1 *)((longlong)auStackX_8 + lVar9) = 1;
          *(undefined8 *)(auStackX_20 + lVar9 + -0x20) = 0;
          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar9) = 0;
          *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176296e;
          FUN_141759ca0(plVar16,0x58,0);
          auStackX_20[lVar9] = 1;
          *(undefined8 *)((longlong)&uStackX_18 + lVar9) = 0;
          *(undefined8 *)((longlong)&uStackX_10 + lVar9) = 0;
          *(undefined4 *)((longlong)auStackX_8 + lVar9) = 0;
          *(undefined4 *)(auStackX_20 + lVar9 + -0x20) = 1;
          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar9) = 0;
          *(undefined1 **)((longlong)&uStack_30 + lVar9) = &LAB_14176299e;
          FUN_1417b2f20(plVar16,2,0x7b);
        }
      }
      uVar18 = (ulonglong)*(uint *)(&stack0x00000050 + lVar9);
    }
  }
  else {
    pcVar1 = *(code **)(*plVar16 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417623ae;
    cVar5 = (*pcVar1)(plVar16);
    lVar10 = _DAT_142e98bc8;
    if (cVar5 == '\0') goto LAB_1417624aa;
    *(undefined1 *)(_DAT_142e98bc8 + 0x1ed59f) = (&stack0x00000038)[lVar9];
    if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
      *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417623e5;
      FUN_141bcc0a0();
    }
    plVar14 = (longlong *)plVar19[uVar18 * 6 + 0xb15];
    lVar13 = _DAT_142ea65b8;
    if (plVar14 != (longlong *)0x0) {
      pcVar1 = *(code **)(*plVar14 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762401;
      cVar5 = (*pcVar1)(plVar14);
      lVar13 = _DAT_142ea65b8;
      if ((cVar5 != '\0') && (_DAT_142ea65b8 != 0)) {
        *(short *)(_DAT_142ea65b8 + 0x110) = (short)plVar14[1];
      }
    }
    plVar19 = (longlong *)plVar19[uVar18 * 6 + 0xb14];
    if (plVar19 != (longlong *)0x0) {
      pcVar1 = *(code **)(*plVar19 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762431;
      cVar5 = (*pcVar1)(plVar19);
      lVar13 = _DAT_142ea65b8;
      if ((cVar5 != '\0') && (_DAT_142ea65b8 != 0)) {
        *(char *)(_DAT_142ea65b8 + 0x124) = (char)plVar19[1];
      }
    }
    if ((*(char *)((longlong)plVar2 + 0x39) == '\x04') && (lVar13 != 0)) {
      *(undefined2 *)(lVar13 + 0x15d4) = *(undefined2 *)((longlong)plVar2 + 0x3a);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176246b;
    uVar6 = FUN_14170a1c0(plVar16);
    *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762475;
    FUN_141b8aad0(uVar6,0);
    *(undefined1 *)(lVar10 + 0x1ed59f) = 0;
    if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
      *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x14176249e;
      FUN_141bcc0a0();
    }
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417629a8;
  lVar13 = FUN_140014ed0();
  plVar19 = *(longlong **)(lVar13 + 0x28);
  auStack_2240[0] = 0x37;
  plVar14 = (longlong *)0x0;
  uStack_2238 = 0;
  pcVar1 = *(code **)(*plVar19 + 0x28);
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417629c6;
  lVar13 = (*pcVar1)(plVar19,0x38,auStack_2240);
  *(longlong *)(&stack0x00000040 + lVar9) = lVar13;
  if (lVar13 != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417629d8;
    plVar14 = (longlong *)FUN_14138dd80(lVar13);
  }
  *(undefined8 *)(&stack0x00000050 + lVar9) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417629ed;
  uVar15 = FUN_14175fc40(plVar2);
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x1417629f5;
  uVar15 = FUN_14171fd20(uVar15);
  *(undefined8 *)(&stack0x00000050 + lVar9) = uVar15;
  pcVar1 = *(code **)(*plVar14 + 0x28);
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762a08;
  (*pcVar1)(plVar14,&stack0x00000050 + lVar9);
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762a0d;
  uVar15 = FUN_140166af0();
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762a18;
  FUN_141b0f4a0(uVar15,plVar14);
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762a1d;
  FUN_141b0f620();
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762a25;
  func_0x00014175f660(plVar2);
  if (((ushort)(*(ushort *)(plVar2 + 1) - 0x191) < 0x32) &&
     (uVar8 = *(ushort *)(plVar2 + 1) - 0x15f, uVar8 < 100)) {
    *(undefined1 *)((ulonglong)uVar8 + 0x1ed580 + _DAT_142e98bc8) = 1;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762a63;
  FUN_141761b90(uVar18,0);
  if (lStack_2248 != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar9) = &LAB_141762a74;
    FUN_1415751d0(lStack_2248);
  }
LAB_141762a74:
  *(undefined8 *)((longlong)&uStack_30 + lVar9) = 0x141762a83;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar9));
  return;
}

