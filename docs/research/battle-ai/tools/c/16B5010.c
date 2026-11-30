
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * FUN_1416b5010(undefined1 *param_1)

{
  undefined1 auVar1 [16];
  longlong *plVar2;
  code *pcVar3;
  short sVar4;
  longlong lVar5;
  longlong *plVar6;
  char cVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  int iVar11;
  undefined1 (*pauVar12) [16];
  undefined8 uVar13;
  longlong lVar14;
  undefined1 *puVar15;
  longlong lVar16;
  longlong *plVar17;
  ulonglong uVar18;
  undefined4 uVar19;
  ushort uVar20;
  longlong *plVar21;
  longlong *plVar22;
  longlong *plStackX_10;
  undefined1 auStackX_18 [8];
  longlong *plStackX_20;
  undefined1 auStack_90 [32];
  undefined4 uStack_70;
  
  plVar17 = (longlong *)0x0;
  uVar19 = 0;
  *(undefined8 *)(param_1 + 0x1c0) = 0;
  *(undefined8 *)(param_1 + 0x1c8) = 0xf;
  uVar9 = 0;
  param_1[0x1b0] = 0;
  lVar14 = _DAT_142e98bc8;
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plVar2 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 == '\0'))
  {
    plStackX_10 = (longlong *)0x0;
  }
  else {
    plStackX_10 = (longlong *)plVar2[3];
  }
  plVar21 = plVar17;
  if ((plVar2 != (longlong *)0x0) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    plVar21 = (longlong *)plVar2[0x1e];
  }
  plVar22 = plVar17;
  if ((plVar2 != (longlong *)0x0) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    plVar22 = (longlong *)plVar2[2];
  }
  plStackX_20 = (longlong *)FUN_14179b430();
  FUN_14125cef4(auStackX_18);
  pauVar12 = (undefined1 (*) [16])FUN_14125d250(auStackX_18);
  auVar1 = *pauVar12;
  sVar4 = *(short *)pauVar12[1];
  uStack_70 = *(undefined4 *)pauVar12[2];
  *(short *)(param_1 + 0x14c) = *(short *)(pauVar12[1] + 4) + 0x76c;
  *(short *)(param_1 + 0x14e) = sVar4 + 1;
  *(short *)(param_1 + 0x152) = auVar1._12_2_;
  *(short *)(param_1 + 0x154) = auVar1._8_2_;
  *(short *)(param_1 + 0x156) = auVar1._4_2_;
  *(short *)(param_1 + 0x158) = auVar1._0_2_;
  puVar15 = param_1 + 0x34;
  for (lVar16 = 0x8a; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar15 = 0;
    puVar15 = puVar15 + 1;
  }
  puVar15 = param_1;
  for (lVar16 = 0x34; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar15 = 0;
    puVar15 = puVar15 + 1;
  }
  puVar15 = param_1 + 0x11a;
  for (lVar16 = 0x14; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar15 = 0;
    puVar15 = puVar15 + 1;
  }
  puVar15 = param_1 + 0x12e;
  for (lVar16 = 0x1e; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar15 = 0;
    puVar15 = puVar15 + 1;
  }
  uVar13 = FUN_14170ba10(lVar14 + 0x72d8);
  FUN_1417204c0(param_1 + 0x34,uVar13,0x45);
  if ((plVar2 != (longlong *)0x0) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    uVar13 = FUN_141713db0(plVar2);
    FUN_1417204c0(param_1,uVar13,0x1a);
  }
  plVar6 = plStackX_20;
  if ((plStackX_20 != (longlong *)0x0) &&
     (cVar7 = (**(code **)(*plStackX_20 + 0x48))(plStackX_20), cVar7 != '\0')) {
    uVar20 = *(short *)((longlong)plVar6 + 10) + 0x2342;
    lVar16 = _DAT_142c0a268;
    if ((uVar20 < 0x5824) &&
       (((*(char *)(_DAT_142c64390 + 0xc) == '\x01' && (_DAT_142c64390 != 0)) &&
        (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
      lVar16 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar20 + lVar16) +
               lVar16;
    }
    FUN_1417204c0(param_1 + 0x11a,lVar16,10);
  }
  if ((plVar22 != (longlong *)0x0) &&
     (cVar7 = (**(code **)(*plVar22 + 0x48))(plVar22), cVar7 != '\0')) {
    uVar20 = *(short *)((longlong)plVar22 + 10) + 0x4bc7;
    lVar16 = _DAT_142c0a268;
    if (((uVar20 < 0x5824) && ((*(char *)(_DAT_142c64390 + 0xc) == '\x01' && (_DAT_142c64390 != 0)))
        ) && (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
      lVar16 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar20 + lVar16) +
               lVar16;
    }
    FUN_1417204c0(param_1 + 0x12e,lVar16,0xf);
  }
  *(undefined2 *)(param_1 + 0x15c) = *(undefined2 *)(lVar14 + 0x72e6);
  param_1[0x15e] = *(undefined1 *)(lVar14 + 0x72e8);
  *(undefined2 *)(param_1 + 0x1aa) = *(undefined2 *)(lVar14 + 0x72f4);
  lVar16 = FUN_1417ea330();
  uVar8 = func_0x0001417ea420(lVar16 + 8,5);
  param_1[0x15f] = uVar8;
  param_1[0x160] = 0xbb;
  param_1[0x1d0] = *(undefined1 *)(lVar14 + 0x72f0);
  param_1[0x168] = 1;
  lVar16 = FUN_1417ea330();
  uVar8 = func_0x0001417ea420(lVar16 + 8,6);
  param_1[0x169] = uVar8;
  lVar16 = FUN_1417ea330();
  cVar7 = func_0x0001417ea420(lVar16 + 8,7);
  param_1[0x16a] = cVar7 == '\0';
  uVar20 = func_0x0001417b0a40();
  *(ushort *)(param_1 + 0x16c) = uVar20 / 0xc;
  param_1[0x16b] = *(undefined1 *)(_DAT_142e99c98 + 0x188);
  puVar15 = param_1 + 0xbe;
  for (lVar16 = 0x3e; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar15 = 0;
    puVar15 = puVar15 + 1;
  }
  uVar13 = FUN_141b073d0(plStackX_10);
  FUN_1417204c0(param_1 + 0xbe,uVar13,0x1f);
  puVar15 = param_1 + 0xfc;
  for (lVar16 = 0x1e; lVar16 != 0; lVar16 = lVar16 + -1) {
    *puVar15 = 0;
    puVar15 = puVar15 + 1;
  }
  if (((plVar21 == (longlong *)0x0) ||
      (cVar7 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar7 == '\0')) ||
     (8 < (byte)((char)plVar21[1] - 1U))) {
    lVar16 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar16 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar16 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 + lVar16) +
               lVar16;
    }
  }
  else {
    uVar20 = *(short *)((longlong)plVar21 + 10) + 0x3b55;
    lVar16 = _DAT_142c0a268;
    if (((uVar20 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
       ((_DAT_142c64390 != 0 && (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
      lVar16 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar20 + lVar16) +
               lVar16;
    }
  }
  FUN_1417204c0(param_1 + 0xfc,lVar16,0xf);
  if ((plVar2 == (longlong *)0x0) || (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 == '\0'))
  {
    uVar10 = 0xffff;
  }
  else {
    uVar10 = *(undefined2 *)((longlong)plVar2 + 0x2e);
  }
  *(undefined2 *)(param_1 + 0x16e) = uVar10;
  *(undefined2 *)(param_1 + 0x170) = *(undefined2 *)(lVar14 + 0x72d0);
  param_1[0x172] = *(undefined1 *)(lVar14 + 0x72d2);
  if ((plStackX_10 != (longlong *)0x0) &&
     (cVar7 = (**(code **)(*plStackX_10 + 0x48))(plStackX_10), cVar7 != '\0')) {
    uVar13 = FUN_14170f940(plStackX_10,auStack_90);
    uVar9 = FUN_140123910(uVar13);
  }
  param_1[0x173] = uVar9;
  lVar16 = FUN_1417ea330();
  uVar9 = func_0x0001417ea420(lVar16 + 8,0x10);
  param_1[0x174] = uVar9;
  plVar21 = plVar17;
  do {
    iVar11 = (int)plVar21;
    if ((byte)plVar21 < 0x33) {
      uVar18 = (ulonglong)(iVar11 + 1U & 0xff);
      if (0x33 < uVar18) {
        FUN_140584f70();
        pcVar3 = (code *)swi(3);
        puVar15 = (undefined1 *)(*pcVar3)();
        return puVar15;
      }
      plVar21 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + uVar18 * 8);
      if (((((plVar21 == (longlong *)0x0) ||
            (cVar7 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar7 == '\0')) ||
           ((longlong *)plVar21[0x12] == (longlong *)0x0)) ||
          ((cVar7 = (**(code **)(*(longlong *)plVar21[0x12] + 0x48))(), cVar7 == '\0' ||
           (plVar21 = *(longlong **)(plVar21[0x12] + 0x10), plVar21 == (longlong *)0x0)))) ||
         (cVar7 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar7 == '\0')) goto LAB_1416b559a;
      param_1[(longlong)iVar11 + 0x175] = *(undefined1 *)((longlong)plVar21 + 9);
    }
    else {
LAB_1416b559a:
      param_1[(longlong)iVar11 + 0x175] = 0;
    }
    lVar16 = _DAT_142e98bc8;
    plVar21 = (longlong *)(ulonglong)(iVar11 + 1U);
  } while (iVar11 + 1U < 0x33);
  if (((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
      (cVar7 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(),
      lVar5 = _DAT_142e98bc8, cVar7 != '\0')) &&
     (plVar21 = *(longlong **)(*(longlong *)(lVar16 + 0xe0) + 0x18), plVar21 != (longlong *)0x0)) {
    if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
       (cVar7 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar7 != '\0')) {
      plVar17 = *(longlong **)(*(longlong *)(lVar5 + 0xe0) + 0x18);
    }
    if (plVar21 == plVar17) {
      param_1[0x1a8] = *(undefined1 *)((longlong)plVar21 + 9);
      goto LAB_1416b5622;
    }
  }
  param_1[0x1a8] = 0;
LAB_1416b5622:
  param_1[0x1d4] = 0;
  if (*(longlong *)(lVar14 + 0x1ee2b8) == 0) {
    if (*(char *)(lVar14 + 0x1ee2a0) == '\0') {
      FUN_14000f0b0();
      iVar11 = FUN_14058d050();
      if (iVar11 == 0) {
        FUN_14000f0b0();
        iVar11 = FUN_14058d0d0();
        param_1[0x1a9] = iVar11 != 0;
      }
      else {
        param_1[0x1a9] = 0;
      }
    }
    else {
      param_1[0x1a9] = 3;
    }
  }
  else {
    param_1[0x1a9] = 2;
    if (*(longlong **)(lVar14 + 0x1ee2b8) != (longlong *)0x0) {
      param_1[0x1d4] = (char)*(undefined4 *)(**(longlong **)(lVar14 + 0x1ee2b8) + 0x28);
    }
  }
  if ((plVar2 != (longlong *)0x0) && (cVar7 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar7 != '\0'))
  {
    uVar19 = (undefined4)plVar2[0x60];
  }
  *(undefined4 *)(param_1 + 0x1ac) = uVar19;
  lVar14 = FUN_1417ea330();
  uVar9 = func_0x0001417ea420(lVar14 + 8,0x16);
  param_1[0x1d1] = uVar9;
  lVar14 = FUN_1417ea330();
  uVar9 = func_0x0001417ea420(lVar14 + 8,0x1d);
  param_1[0x1d2] = uVar9;
  lVar14 = FUN_1417ea330();
  uVar9 = func_0x0001417ea420(lVar14 + 8,0x41);
  param_1[0x1d3] = uVar9;
  return param_1;
}

