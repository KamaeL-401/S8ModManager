
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c3e380(void)

{
  byte *pbVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  longlong *plVar6;
  bool bVar7;
  code *pcVar8;
  undefined8 *puVar9;
  char cVar10;
  char cVar11;
  byte bVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  longlong lVar16;
  undefined8 uVar17;
  longlong *plVar18;
  int *piVar19;
  undefined8 *puVar20;
  longlong *plVar21;
  longlong lVar22;
  longlong *plVar23;
  short *psVar24;
  byte bVar25;
  uint uVar26;
  int iVar27;
  longlong *plVar28;
  ulonglong uVar29;
  int iVar30;
  uint *puVar31;
  longlong *plVar32;
  ulonglong uVar33;
  undefined1 uVar34;
  uint *puVar35;
  ulonglong uVar36;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar37;
  undefined1 auStack_1b8 [32];
  uint uStack_198;
  longlong *plStack_188;
  longlong *plStack_180;
  uint *puStack_178;
  uint auStack_170 [2];
  longlong *plStack_168;
  ulonglong uStack_160;
  undefined *puStack_158;
  uint *puStack_150;
  longlong *plStack_148;
  longlong *plStack_140;
  longlong *plStack_138;
  longlong *plStack_130;
  longlong *plStack_120;
  longlong lStack_118;
  undefined8 *puStack_110;
  undefined8 *puStack_108;
  undefined8 uStack_f8;
  undefined1 auStack_e8 [176];
  ulonglong uStack_38;
  
  uStack_f8 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_1b8;
  FUN_141389140(0x142edbb60);
  lVar16 = FUN_1400b1bc0();
  plVar18 = (longlong *)0x0;
  *(undefined4 *)(lVar16 + 8) = 0;
  uVar17 = FUN_141ebe480();
  FUN_141ebe1b0(uVar17);
  lVar16 = _DAT_142e98bc8;
  *(uint *)(_DAT_142e98bc8 + 0x1ed318) = *(uint *)(_DAT_142e98bc8 + 0x1ed318) | 4;
  if (*(char *)(lVar16 + 0x1ebdd1) != '\0') {
    plStack_148 = (longlong *)0x0;
    puVar35 = *(uint **)(lVar16 + 0x40);
    if ((puVar35 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar13 = *puVar35;
      if ((_DAT_1434c8630 != 0) && (uVar13 < _DAT_1434c8660)) {
        plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar13 * 8);
      }
    }
    plStack_188 = plVar18;
    func_0x00014002fda0(&plStack_180,&plStack_188,&plStack_148);
    for (plVar18 = plStack_180; (uint *)plVar18 != puStack_178; plVar18 = (longlong *)plVar18[1]) {
      plVar21 = (longlong *)*plVar18;
      if ((((plVar21 != (longlong *)0x0) &&
           (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0')) &&
          (plVar23 = (longlong *)plVar21[2], plVar23 != (longlong *)0x0)) &&
         ((cVar10 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar10 != '\0' &&
          (2 < (byte)((char)plVar23[1] - 0xcU))))) {
        *(uint *)(plVar21 + 100) = *(uint *)(plVar21 + 100) & 0xfffffffc;
      }
    }
  }
  plVar18 = (longlong *)0x0;
  lVar16 = FUN_140014ed0();
  plStack_180 = (longlong *)CONCAT44(plStack_180._4_4_,0x37);
  puStack_178 = (uint *)0x0;
  lVar16 = (**(code **)(**(longlong **)(lVar16 + 0x28) + 0x28))
                     (*(longlong **)(lVar16 + 0x28),0x471c0,&plStack_180);
  plVar21 = plVar18;
  if (lVar16 != 0) {
    plVar21 = (longlong *)func_0x0001417b7510(lVar16);
  }
  *(undefined4 *)(plVar21 + 0x8e37) = 1;
  *(longlong **)(_DAT_142e98bc8 + 0x1ed4c0) = plVar21;
  iVar15 = 0;
  auStack_170[0] = 0;
  puStack_158 = &UNK_14258bfe8;
  plStack_148 = plVar21;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_150 = (uint *)0x0;
  }
  else {
    puStack_150 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar35 = puStack_150;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  plVar21 = plVar18;
  plVar23 = plVar18;
  plVar32 = plVar18;
  plVar28 = plVar18;
  if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar13 = **(uint **)(_DAT_142e98bc8 + 0x10);
    if ((_DAT_1434c8630 != 0) && (uVar13 < _DAT_1434c8660)) {
      plVar21 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar13 * 8);
    }
  }
  for (; plVar21 != (longlong *)0x0; plVar21 = (longlong *)plVar21[1]) {
    plVar6 = (longlong *)*plVar21;
    if ((((plVar6 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar10 != '\0')) &&
        ((longlong *)plVar6[0x12] != (longlong *)0x0)) &&
       (cVar10 = (**(code **)(*(longlong *)plVar6[0x12] + 0x48))(), cVar10 != '\0')) {
      plVar18 = *(longlong **)(plVar6[0x12] + 0x10);
      if ((plVar18 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar10 != '\0')) {
        if (((longlong *)plVar6[0x12] == (longlong *)0x0) ||
           (cVar10 = (**(code **)(*(longlong *)plVar6[0x12] + 0x48))(), cVar10 == '\0')) {
          lVar16 = 0;
        }
        else {
          lVar16 = *(longlong *)(plVar6[0x12] + 0x10);
        }
        if ((*(longlong **)(lVar16 + 0xc0) != (longlong *)0x0) &&
           (cVar10 = (**(code **)(**(longlong **)(lVar16 + 0xc0) + 0x48))(), cVar10 != '\0')) {
          cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18);
          if ((cVar10 == '\0') || (*(byte *)(plVar18 + 1) < 0x65)) {
            plVar23 = (longlong *)
                      (ulonglong)(uint)((int)plVar23 + *(int *)((longlong)plVar6 + 0xbc));
            plVar32 = (longlong *)(ulonglong)(uint)((int)plVar32 + (int)plVar6[0x18]);
            auStack_170[0] = auStack_170[0] + *(int *)((longlong)plVar6 + 0xc4);
            plVar18 = (longlong *)(ulonglong)auStack_170[0];
            plVar28 = (longlong *)(ulonglong)((int)plVar28 + 1);
            goto LAB_141c3e6cd;
          }
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar35 == (uint *)0x0) {
            uVar13 = 0x14000;
          }
          else {
            uVar13 = *puVar35;
          }
          plVar18 = (longlong *)FUN_140011050(0x1434c8620,uVar13,1);
          if (plVar18 != (longlong *)0x0) {
            *plVar18 = (longlong)plVar6;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
      plVar18 = (longlong *)(ulonglong)auStack_170[0];
    }
LAB_141c3e6cd:
    iVar15 = (int)plVar28;
  }
  plVar21 = (longlong *)0x0;
  if (iVar15 == 0) {
    iVar15 = 1;
  }
  if ((puVar35 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar35 < _DAT_1434c8660)) {
      plVar21 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar35 * 8);
    }
  }
  for (; plVar21 != (longlong *)0x0; plVar21 = (longlong *)plVar21[1]) {
    lVar16 = *plVar21;
    uVar13 = FUN_14176b3e0(lVar16,plVar23,iVar15);
    if (999999 < uVar13) {
      uVar13 = 999999;
    }
    *(uint *)(lVar16 + 0xbc) = uVar13;
    uVar13 = FUN_14176b160(lVar16,plVar32,iVar15);
    if (999999 < uVar13) {
      uVar13 = 999999;
    }
    *(uint *)(lVar16 + 0xc0) = uVar13;
    uVar13 = FUN_14176aee0(lVar16,plVar18,iVar15);
    if (999999 < uVar13) {
      uVar13 = 999999;
    }
    *(uint *)(lVar16 + 0xc4) = uVar13;
    puVar35 = puStack_150;
  }
  if ((puVar35 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar35);
    FUN_140015180(0x1434c8668,puVar35);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  plVar18 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  cVar10 = *(char *)(_DAT_142e98bc8 + 0x72f0);
  iVar30 = 0;
  iVar15 = 0;
  plStack_120 = plVar18;
  if ((((plVar18 == (longlong *)0x0) || (cVar11 = (**(code **)(*plVar18 + 0x48))(), cVar11 == '\0'))
      || ((char)plVar18[6] == '\0')) ||
     ((cVar11 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar11 != '\0' &&
      (((cVar11 = (**(code **)(*plVar18 + 0x48))(), cVar11 == '\0' || ((short)plVar18[1] == 0x17f))
       || (*(char *)((longlong)plVar18 + 0x81) != '\x02')))))) {
    bVar7 = false;
  }
  else {
    bVar7 = true;
  }
  if ((((byte)(cVar10 - 2U) < 2) || (bVar7)) || (*(char *)(_DAT_142e98bc8 + 0x1ebdd2) != '\0')) {
    lVar16 = FUN_1417ea330();
    func_0x0001417e4f00(auStack_e8,lVar16 + 8);
    FUN_1417e7660(auStack_e8,0,0,0x38);
    lVar16 = FUN_1417ea330();
    func_0x0001417e4f00(lVar16 + 8,auStack_e8);
  }
  lVar16 = FUN_1417ea330();
  cVar10 = func_0x0001417ea420(lVar16 + 8,0x1d);
  if (cVar10 == '\x01') {
    plStack_188 = (longlong *)0x600000000;
    do {
      if (iVar30 != 4) {
        FUN_141c3c120(iVar30);
      }
      iVar30 = iVar30 + 1;
    } while (iVar30 != 6);
  }
  if (((((longlong *)plVar18[2] == (longlong *)0x0) ||
       (cVar10 = (**(code **)(*(longlong *)plVar18[2] + 0x48))(), cVar10 == '\0')) ||
      (*(char *)(plVar18[2] + 8) != '\x01')) &&
     ((((longlong *)plVar18[2] == (longlong *)0x0 ||
       (cVar10 = (**(code **)(*(longlong *)plVar18[2] + 0x48))(), cVar10 == '\0')) ||
      (*(char *)(plVar18[2] + 8) != '\b')))) {
    if ((((longlong *)plVar18[2] == (longlong *)0x0) ||
        (cVar10 = (**(code **)(*(longlong *)plVar18[2] + 0x48))(), cVar10 == '\0')) ||
       (*(char *)(plVar18[2] + 8) != '\n')) {
      plVar21 = (longlong *)plVar18[0x1e];
      if ((plVar21 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0')) {
        uVar2 = *(ushort *)((longlong)plVar21 + 0xe);
        lVar16 = FUN_140685840();
        iVar15 = *(int *)(lVar16 + 0x3298) * (uint)uVar2;
      }
    }
    else {
      lVar16 = FUN_140685840();
      iVar15 = *(int *)(lVar16 + 0x3294);
    }
  }
  else {
    lVar16 = FUN_140685840();
    iVar15 = *(int *)(lVar16 + 0x3290);
  }
  lVar16 = _DAT_142e98bc8;
  uVar13 = 1;
  plStack_188 = (longlong *)0x1f500000001;
  uVar33 = 1;
  do {
    if ((ushort)((short)uVar33 - 1U) < 500) {
      if (500 < (uVar33 & 0xffff)) {
        FUN_140584f70();
        pcVar8 = (code *)swi(3);
        (*pcVar8)();
        return;
      }
      plVar21 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar33 & 0xffff) * 8);
      if (((((plVar21 != (longlong *)0x0) &&
            (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0')) &&
           (2 < (byte)(*(char *)((longlong)plVar21 + 0xc) - 9U))) &&
          ((cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0' && (plVar21[5] == 0))))
         && (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0')) {
        uVar2 = *(ushort *)(plVar21 + 1);
        if ((ushort)(uVar2 - 1) < 500) {
          pbVar1 = (byte *)((ulonglong)(uVar2 >> 3) + 0x71e8 + lVar16);
          *pbVar1 = *pbVar1 | '\x01' << ((byte)uVar2 & 7);
          FUN_1416c4980(_DAT_142e98bc8);
          if (500 < (ulonglong)uVar2) {
            FUN_140584f70();
            pcVar8 = (code *)swi(3);
            (*pcVar8)();
            return;
          }
          plVar21 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (ulonglong)uVar2 * 8);
          if (((((byte)(*(char *)((longlong)plVar21 + 0xc) - 9U) < 3) ||
               (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 == '\0')) ||
              (plVar21[5] != 0)) &&
             (lVar22 = _DAT_142e9a710, *(int *)(_DAT_142e98bc8 + 0x1ed4ac) == 0)) {
            if ((DAT_142c6726b & 0x40) == 0) {
              _DAT_142c67380 = 1;
              DAT_142c6726b = DAT_142c6726b | 0x40;
            }
            if ((_DAT_142e9a710 != 0) && (*(longlong *)(_DAT_142e9a710 + 8) != 0)) {
              uVar36 = 0;
              uVar26 = 0;
              iVar30 = *(int *)(_DAT_142e9a710 + 0x10);
              uVar33 = uVar36;
              if (0 < iVar30) {
                piVar19 = (int *)(*(longlong *)(_DAT_142e9a710 + 8) + 8);
                do {
                  uVar26 = (uint)uVar36;
                  if (*piVar19 == 0x1e) break;
                  uVar26 = uVar26 + 1;
                  uVar36 = (ulonglong)uVar26;
                  uVar33 = uVar33 + 1;
                  piVar19 = piVar19 + 0x66;
                } while ((longlong)uVar33 < (longlong)iVar30);
              }
              if (((int)uVar26 < iVar30) && (*(char *)(_DAT_142e9a710 + 0x14) != '\0')) {
                puVar20 = (undefined8 *)SteamInternal_ContextInit(0x142c7ecc0);
                (**(code **)(*(longlong *)*puVar20 + 0x38))
                          ((longlong *)*puVar20,
                           *(undefined8 *)(uVar33 * 0x198 + *(longlong *)(lVar22 + 8)));
                puVar20 = (undefined8 *)SteamInternal_ContextInit(0x142c7ecc0);
                (**(code **)(*(longlong *)*puVar20 + 0x50))();
              }
            }
            uVar26 = 1;
            do {
              if (0x25 < uVar26) goto LAB_141c3ec0d;
              bVar25 = (byte)uVar26 & 7;
              uVar14 = uVar26;
              if ((int)uVar26 < 0) {
                uVar14 = uVar26 + 7;
                bVar25 = bVar25 - 8;
              }
              if (((byte)(1 << (bVar25 & 0x1f)) & (&DAT_142c67268)[(int)uVar14 >> 3]) == 0)
              goto LAB_141c3ec0d;
              bVar7 = (int)uVar26 < 0x19;
              uVar26 = uVar26 + 1;
            } while (bVar7);
            FUN_1417ea190(0x142c67260,0);
          }
        }
      }
    }
LAB_141c3ec0d:
    uVar13 = uVar13 + 1;
    uVar33 = (ulonglong)uVar13;
  } while (uVar13 != 0x1f5);
  lVar16 = FUN_1417ea330();
  iVar30 = func_0x0001417ea420(lVar16 + 8,10);
  if (iVar30 != 0) {
    *(ulonglong *)(_DAT_142e98bc8 + 0x192f70) = *(ulonglong *)(_DAT_142e98bc8 + 0x192f70) | 6;
  }
  if (iVar15 < 1) {
    iVar30 = (int)plVar18[0x60];
    iVar27 = -iVar30;
    if (-iVar15 <= iVar30) {
      iVar27 = iVar15;
    }
    *(int *)(plVar18 + 0x60) = iVar27 + iVar30;
  }
  else {
    uVar13 = (int)plVar18[0x60] + iVar15;
    if (99999 < uVar13) {
      uVar13 = 99999;
    }
    *(uint *)(plVar18 + 0x60) = uVar13;
  }
  uVar13 = 0;
  puStack_158 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_150 = (undefined4 *)0x0;
  }
  else {
    puStack_150 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar35 = puStack_150;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (puVar35 == (undefined4 *)0x0) {
    uVar37 = 0x14000;
  }
  else {
    uVar37 = *puVar35;
  }
  plVar21 = (longlong *)FUN_140011050(0x1434c8620,uVar37,1);
  if (plVar21 != (longlong *)0x0) {
    *plVar21 = (longlong)plVar18;
  }
  uVar37 = extraout_XMM0_Da;
  if (_DAT_142e9a6ec != 0) {
    uVar37 = LeaveCriticalSection(0x142e9a720);
  }
  plStack_180 = (longlong *)0x0;
  puStack_178 = (uint *)0x0;
  plStack_180 = (longlong *)FUN_14015d890(uVar37,0,0);
  FUN_14175af40(&puStack_158,&plStack_180,0x57);
  plVar32 = plStack_180;
  plVar21 = (longlong *)*plStack_180;
  plVar23 = plVar21;
  uVar26 = uVar13;
  if (plVar21 != plStack_180) {
    do {
      uVar26 = *(uint *)(plVar23 + 4);
      if (*(uint *)(plVar23 + 4) <= uVar13) {
        uVar26 = uVar13;
      }
      plVar23 = (longlong *)*plVar23;
      uVar13 = uVar26;
    } while (plVar23 != plStack_180);
    if (100 < uVar26) {
      uVar26 = 100;
    }
  }
  *plStack_180 = (longlong)plStack_180;
  plStack_180[1] = (longlong)plStack_180;
  while (plVar21 != plVar32) {
    plVar23 = (longlong *)*plVar21;
    lVar16 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar16 + 0x28) + 0x58))(*(longlong **)(lVar16 + 0x28),plVar21);
    plVar21 = plVar23;
  }
  lVar16 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar16 + 0x28) + 0x58))(*(longlong **)(lVar16 + 0x28),plVar32);
  puVar35 = puStack_150;
  if ((puStack_150 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar35);
    FUN_140015180(0x1434c8668,puVar35);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  lVar16 = _DAT_142e98bc8;
  for (uVar13 = 1; (byte)((char)uVar13 - 1U) < 0x33; uVar13 = (uint)(byte)((char)uVar13 + 1)) {
    for (uVar14 = 1; (byte)((char)uVar14 - 1U) < 10; uVar14 = (uint)(byte)((char)uVar14 + 1)) {
      if ((uVar13 - 1 < 0x34) && (uVar14 - 1 < 0xb)) {
        bVar25 = (byte)uVar26;
        if (100 < bVar25) {
          bVar25 = 100;
        }
        *(byte *)((ulonglong)(uVar14 - 1) + 0x148 + (ulonglong)(uVar13 - 1) * 0xb + lVar16) = bVar25
        ;
      }
    }
  }
  plStack_188 = (longlong *)0x0;
  func_0x000140010ab0(lVar16 + 0x38,auStack_170);
  func_0x00014002fda0(&plStack_180,auStack_170,&plStack_188);
  puVar35 = puStack_178;
  plVar21 = plStack_180;
  while ((uint *)plVar21 != puVar35) {
    plVar23 = (longlong *)*plVar21;
    if (((plVar23 == (longlong *)0x0) ||
        (cVar10 = (**(code **)(*plVar23 + 0x48))(plVar23), lVar16 = _DAT_142e98bc8, cVar10 == '\0'))
       || (cVar10 = FUN_1417b6aa0(plVar18,plVar23,0), lVar16 = _DAT_142e98bc8, cVar10 != '\x02')) {
      plVar21 = (longlong *)plVar21[1];
    }
    else {
      uVar13 = FUN_14178ed50();
      lVar16 = _DAT_142e98bc8;
      if (2 < uVar13) break;
      *(longlong **)(_DAT_142e98bc8 + 0x5b40 + (ulonglong)uVar13 * 0x28) = plVar23;
      lVar22 = FUN_140685840();
      lVar16 = _DAT_142e98bc8;
      *(undefined1 *)(_DAT_142e98bc8 + 0x5b48 + (ulonglong)uVar13 * 0x28) =
           *(undefined1 *)(lVar22 + 0x3650);
      plVar21 = (longlong *)plVar21[1];
    }
  }
  plStack_188 = (longlong *)0x0;
  func_0x000140010ab0(lVar16 + 8,auStack_170);
  func_0x00014002fda0(&plStack_180,auStack_170,&plStack_188);
  puVar35 = puStack_178;
  for (plVar21 = plStack_180; (uint *)plVar21 != puVar35; plVar21 = (longlong *)plVar21[1]) {
    plVar23 = (longlong *)*plVar21;
    if ((plVar23 != (longlong *)0x0) &&
       (cVar10 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar10 != '\0')) {
      FUN_141792560(plVar23);
    }
  }
  FUN_1417600e0();
  lVar16 = _DAT_142e98bc8;
  plStack_188 = (longlong *)0x0;
  func_0x000140010ab0(_DAT_142e98bc8 + 0x18,auStack_170);
  func_0x00014002fda0(&plStack_180,auStack_170,&plStack_188);
  puVar35 = puStack_178;
  for (plVar21 = plStack_180; (uint *)plVar21 != puVar35; plVar21 = (longlong *)plVar21[1]) {
    plVar23 = (longlong *)*plVar21;
    if (((plVar23 != (longlong *)0x0) &&
        (cVar10 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar10 != '\0')) &&
       (3 < *(byte *)(plVar23 + 5))) {
      *(undefined1 *)(plVar23 + 5) = 0;
    }
    lVar16 = _DAT_142e98bc8;
  }
  plStack_188 = (longlong *)0x0;
  func_0x000140010ab0(lVar16 + 0x28,auStack_170);
  func_0x00014002fda0(&plStack_180,auStack_170,&plStack_188);
  puVar35 = puStack_178;
  for (plVar21 = plStack_180; (uint *)plVar21 != puVar35; plVar21 = (longlong *)plVar21[1]) {
    plVar23 = (longlong *)*plVar21;
    if (((plVar23 != (longlong *)0x0) &&
        (cVar10 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar10 != '\0')) &&
       (((char)plVar23[0x3c] != '\0' || ((*(byte *)(plVar23 + 0x51) & 4) != 0)))) {
      FUN_141769650(plVar23);
    }
    lVar16 = _DAT_142e98bc8;
  }
  if ((((*(longlong **)(lVar16 + 0xe0) != (longlong *)0x0) &&
       (cVar10 = (**(code **)(**(longlong **)(lVar16 + 0xe0) + 0x48))(), cVar10 != '\0')) &&
      (plVar21 = *(longlong **)(*(longlong *)(lVar16 + 0xe0) + 0x18), plVar21 != (longlong *)0x0))
     && (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0')) {
    uVar13 = 1;
    plStack_188 = (longlong *)0x600000001;
    uVar33 = 1;
    do {
      if ((uVar33 & 0xff) - 1 < 5) {
        bVar25 = *(byte *)((uVar33 & 0xff) + 10 + (longlong)plVar21);
      }
      else {
        bVar25 = 0;
      }
      iVar15 = FUN_1417a83f0(plVar21,uVar33,bVar25 + 1);
      if (iVar15 != 0) {
        *(uint *)(_DAT_142e98bc8 + 0x71e4) = *(uint *)(_DAT_142e98bc8 + 0x71e4) | 0x40;
        break;
      }
      uVar13 = uVar13 + 1;
      uVar33 = (ulonglong)uVar13;
    } while (uVar13 != 6);
  }
  lVar16 = FUN_1417ea330();
  cVar10 = func_0x0001417ea420(lVar16 + 8,0x1d);
  if (cVar10 == '\0') {
    puStack_158 = &UNK_142578a30;
    puStack_150 = (undefined4 *)0x0;
    FUN_140010d10(&puStack_158);
    uVar13 = (uint)*(ushort *)(_DAT_142e98bc8 + 0x72e6);
    auStack_170[0] = (uint)*(ushort *)(_DAT_142e98bc8 + 0x72e6);
    plStack_188 = (longlong *)0x0;
    func_0x000140010ab0(_DAT_142e98bc8 + 0x38,&lStack_118);
    func_0x00014002fda0(&plStack_180,&lStack_118,&plStack_188);
    puVar31 = puStack_178;
    plVar18 = plStack_180;
    puVar35 = puStack_150;
    if ((uint *)plStack_180 != puStack_178) {
      do {
        plVar21 = (longlong *)*plVar18;
        if ((plVar21 != (longlong *)0x0) &&
           (plStack_188 = plVar18, cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0')
           ) {
          uVar17 = 999;
          if ((ushort)((short)plVar21[1] - 1U) < 1000) {
            lStack_118 = 0;
            func_0x000140010ab0(_DAT_142e98bc8 + 0x38,&uStack_160);
            func_0x00014002fda0(&puStack_110,&uStack_160,&lStack_118);
            puVar9 = puStack_108;
            puVar31 = puStack_178;
            for (puVar20 = puStack_110; puStack_178 = puVar31, puVar20 != puVar9;
                puVar20 = (undefined8 *)puVar20[1]) {
              plVar18 = (longlong *)*puVar20;
              if ((plVar18 != (longlong *)0x0) && (plVar18 != plVar21)) {
                if ((ushort)uVar17 < (ushort)((short)plVar18[1] - 1U)) {
                  cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18);
                  if (((((cVar10 != '\0') && ((ushort)((short)plVar18[1] - 0xbb9U) < 300)) ||
                       ((ushort)((short)plVar18[1] + 0xec13U) < 100)) &&
                      ((plVar23 = (longlong *)plVar18[3], plVar23 == (longlong *)plVar21[3] &&
                       (plVar23 != (longlong *)0x0)))) &&
                     (cVar10 = (**(code **)(*plVar23 + 0x48))(), cVar10 != '\0'))
                  goto LAB_141c3f2f6;
                }
                else {
                  iVar15 = FUN_1416c18f0(_DAT_142e98bc8,plVar21,plVar18);
                  if ((iVar15 != 0) && (iVar15 <= (int)uVar13)) {
LAB_141c3f2f6:
                    FUN_1417b5eb0(plVar21,plVar18);
                  }
                }
                uVar17 = 999;
              }
              plVar18 = plStack_188;
              puVar35 = puStack_150;
              puVar31 = puStack_178;
            }
          }
          else {
            cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21);
            if (((cVar10 != '\0') && ((ushort)((short)plVar21[1] - 0xbb9U) < 300)) ||
               ((ushort)((short)plVar21[1] + 0xec13U) < 100)) {
              lStack_118 = 0;
              func_0x000140010ab0(_DAT_142e98bc8 + 0x38,&plStack_168);
              func_0x00014002fda0(&plStack_140,&plStack_168,&lStack_118);
              plVar32 = plStack_138;
              puVar31 = puStack_178;
              for (plVar23 = plStack_140; puStack_178 = puVar31, plVar23 != plVar32;
                  plVar23 = (longlong *)plVar23[1]) {
                plVar18 = (longlong *)*plVar23;
                if ((((plVar18 != (longlong *)0x0) && (plVar18 != plVar21)) &&
                    ((((ushort)((short)plVar18[1] - 1U) < 1000 ||
                      (((cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar10 != '\0' &&
                        ((ushort)((short)plVar18[1] - 0xbb9U) < 300)) ||
                       ((ushort)((short)plVar18[1] + 0xec13U) < 100)))) &&
                     ((plVar28 = (longlong *)plVar18[3], plVar28 == (longlong *)plVar21[3] &&
                      (plVar28 != (longlong *)0x0)))))) &&
                   (cVar10 = (**(code **)(*plVar28 + 0x48))(), cVar10 != '\0')) {
                  FUN_1417b5eb0(plVar21,plVar18);
                }
                plVar18 = plStack_188;
                puVar35 = puStack_150;
                uVar13 = auStack_170[0];
                puVar31 = puStack_178;
              }
            }
          }
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar35 == (undefined4 *)0x0) {
            uVar37 = 0x14000;
          }
          else {
            uVar37 = *puVar35;
          }
          plVar23 = (longlong *)FUN_140011050(0x1434c8620,uVar37,1);
          if (plVar23 != (longlong *)0x0) {
            *plVar23 = (longlong)plVar21;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        plVar21 = plVar18 + 1;
        plVar18 = (longlong *)*plVar21;
      } while ((uint *)*plVar21 != puVar31);
    }
    uVar13 = 0x1389;
    plStack_188 = (longlong *)0x13ed00001389;
    do {
      if (((((ushort)((short)uVar13 - 1U) < 0x1450) &&
           (plVar18 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)(uVar13 & 0xffff) * 8),
           plVar18 != (longlong *)0x0)) &&
          (cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar10 != '\0')) &&
         (*(char *)((longlong)plVar18 + 0x81) == '\b')) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar35 == (undefined4 *)0x0) {
          uVar37 = 0x14000;
        }
        else {
          uVar37 = *puVar35;
        }
        plVar21 = (longlong *)FUN_140011050(0x1434c8620,uVar37,1);
        if (plVar21 != (longlong *)0x0) {
          *plVar21 = (longlong)plVar18;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      uVar13 = uVar13 + 1;
    } while (uVar13 != 0x13ed);
    FUN_14174af70(&puStack_158,1);
    puVar35 = puStack_150;
    plVar18 = plStack_120;
    if ((puStack_150 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar35);
      FUN_140015180(0x1434c8668,puVar35);
      plVar18 = plStack_120;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
        plVar18 = plStack_120;
      }
    }
  }
  else {
    lVar16 = FUN_1417ea330();
    cVar10 = func_0x0001417ea420(lVar16 + 8,0x1d);
    if (cVar10 == '\x01') {
      FUN_141c3c120(4);
    }
  }
  uVar33 = 0;
  uStack_160 = uVar33;
  if ((*(uint **)(_DAT_142e98bc8 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar13 = **(uint **)(_DAT_142e98bc8 + 0x40);
    if ((_DAT_1434c8630 != 0) && (uVar13 < _DAT_1434c8660)) {
      uStack_160 = *(ulonglong *)(_DAT_1434c8630 + (ulonglong)uVar13 * 8);
    }
  }
  plStack_168 = (longlong *)0x0;
  func_0x00014002fda0(&plStack_140,&uStack_160,&plStack_168);
  plVar23 = plStack_138;
  for (plVar21 = plStack_140; plVar21 != plVar23; plVar21 = (longlong *)plVar21[1]) {
    plVar32 = (longlong *)*plVar21;
    if ((((plVar32 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar32 + 0x48))(plVar32), cVar10 != '\0')) && (plVar18 != plVar32)
        ) && ((cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar10 != '\0' &&
              (plVar28 = plVar32, cVar10 = (**(code **)(*plVar32 + 0x48))(plVar32),
              lVar16 = _DAT_142e98bc8, cVar10 != '\0')))) {
      if (((short)plVar18[1] == (short)plVar32[1]) ||
         ((uVar13 = func_0x000141706e30(), (int)uVar13 < 0 || (0x18bba3 < uVar13)))) {
        uVar36 = (ulonglong)plVar28 & 0xffffffffffffff00;
      }
      else {
        uVar36 = (ulonglong)*(byte *)((longlong)(int)uVar13 + 0x73b8 + lVar16);
      }
      cVar10 = FUN_1417b0ab0(uVar36);
      if (cVar10 == '\x05') {
        iVar15 = FUN_1417b82d0(4);
        iVar30 = FUN_1417b82d0(3);
        FUN_141706f60(_DAT_142e98bc8 + 0x72c8,plVar18,plVar32,(iVar30 + iVar15) / 2 & 0xff);
      }
    }
  }
  plVar18 = (longlong *)(_DAT_142e98bc8 + 0x547aa0);
  uVar36 = (ulonglong)((longlong)(_DAT_142e98bc8 + 0x5545c0U) + (7 - (longlong)plVar18)) >> 3;
  if ((longlong *)(_DAT_142e98bc8 + 0x5545c0U) < plVar18) {
    uVar36 = 0;
  }
  if (uVar36 != 0) {
    do {
      plVar21 = (longlong *)*plVar18;
      if ((plVar21 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0')) {
        plVar23 = (longlong *)plVar21[1];
        plVar32 = (longlong *)plVar21[2];
        if ((plVar23 == plVar32) ||
           ((((plVar23 == (longlong *)0x0 ||
              (cVar10 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar10 == '\0')) ||
             (plVar32 == (longlong *)0x0)) ||
            (plVar28 = plVar32, cVar10 = (**(code **)(*plVar32 + 0x48))(plVar32), cVar10 == '\0'))))
        {
LAB_141c3f7f7:
          if ((((((((longlong *)plVar23[2] == (longlong *)0x0) ||
                  (cVar10 = (**(code **)(*(longlong *)plVar23[2] + 0x48))(), cVar10 == '\0')) ||
                 (*(char *)(plVar23[2] + 8) != '\v')) &&
                ((((longlong *)plVar23[2] == (longlong *)0x0 ||
                  (cVar10 = (**(code **)(*(longlong *)plVar23[2] + 0x48))(), cVar10 == '\0')) ||
                 (*(char *)(plVar23[2] + 8) != '\r')))) &&
               ((((longlong *)plVar23[2] == (longlong *)0x0 ||
                 (cVar10 = (**(code **)(*(longlong *)plVar23[2] + 0x48))(), cVar10 == '\0')) ||
                (*(char *)(plVar23[2] + 8) != '\f')))) &&
              (((((longlong *)plVar32[2] == (longlong *)0x0 ||
                 (cVar10 = (**(code **)(*(longlong *)plVar32[2] + 0x48))(), cVar10 == '\0')) ||
                (*(char *)(plVar32[2] + 8) != '\v')) &&
               ((((longlong *)plVar32[2] == (longlong *)0x0 ||
                 (cVar10 = (**(code **)(*(longlong *)plVar32[2] + 0x48))(), cVar10 == '\0')) ||
                (*(char *)(plVar32[2] + 8) != '\r')))))) &&
             ((((longlong *)plVar32[2] == (longlong *)0x0 ||
               (cVar10 = (**(code **)(*(longlong *)plVar32[2] + 0x48))(), cVar10 == '\0')) ||
              (*(char *)(plVar32[2] + 8) != '\f')))) goto LAB_141c3f8b6;
        }
        else {
          lVar16 = _DAT_142e98bc8 + 0x73b8;
          if ((((short)plVar23[1] == (short)plVar32[1]) ||
              (uVar13 = func_0x000141706e30(), (int)uVar13 < 0)) || (0x18bba3 < uVar13)) {
            uVar29 = (ulonglong)plVar28 & 0xffffffffffffff00;
          }
          else {
            uVar29 = (ulonglong)*(byte *)((int)uVar13 + lVar16);
          }
          cVar10 = FUN_1417b0ab0(uVar29);
          if (cVar10 != '\x02') goto LAB_141c3f7f7;
        }
        *(byte *)((longlong)plVar21 + 0x19) = *(byte *)((longlong)plVar21 + 0x19) | 1;
      }
LAB_141c3f8b6:
      plVar18 = plVar18 + 1;
      uVar33 = uVar33 + 1;
    } while (uVar33 != uVar36);
  }
  (**(code **)(*(longlong *)(_DAT_142e98bc8 + 0x1ed4e0) + 0x50))();
  plVar18 = (longlong *)(_DAT_142e98bc8 + 0x5839a0);
  plVar21 = (longlong *)(_DAT_142e98bc8 + 0x583038);
  if (plVar21 != plVar18) {
    do {
      lVar16 = *plVar21;
      psVar24 = (short *)&UNK_14268d538;
      do {
        if (*(short *)(lVar16 + 8) == *psVar24) {
          uVar17 = 1;
          break;
        }
        psVar24 = psVar24 + 1;
        uVar17 = 0;
      } while ((longlong)psVar24 < 0x14268d546);
      cVar10 = FUN_141b8dea0(lVar16,1,uVar17);
      if (cVar10 != '\0') {
        plStack_140 = (longlong *)0x0;
        plStack_138 = (longlong *)0x0;
        plStack_130 = (longlong *)0x0;
        uVar17 = FUN_140168930(&puStack_110,&plStack_140);
        uStack_198 = 1;
        FUN_141b8e100(lVar16,uVar17,1,0);
        plVar23 = plStack_140;
        if (plStack_140 != (longlong *)0x0) {
          lVar16 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar16 + 0x28) + 0x58))
                    (*(longlong **)(lVar16 + 0x28),plVar23);
        }
      }
      plVar21 = plVar21 + 1;
    } while (plVar21 != plVar18);
  }
  lVar16 = _DAT_142e98bc8;
  *(undefined1 *)(_DAT_142e98bc8 + 0x1ed599) = 0;
  *(undefined1 *)(lVar16 + 0x1ed56b) = 0;
  *(undefined1 *)(lVar16 + 0x1ed570) = 0;
  uVar13 = *(uint *)(lVar16 + 0x72e0);
  lVar22 = lVar16;
  if (uVar13 < 1000000) {
    if (((*(short *)(lVar16 + 0x72ec) != 0) && ((byte)(*(char *)(lVar16 + 0x72ea) - 1U) < 9)) &&
       (*(char *)(lVar16 + 0x72e4) == '\a')) {
      FUN_141b8ba10(*(undefined8 *)(lVar16 + 0x555fa0),0,0);
      uVar13 = *(uint *)(lVar16 + 0x72e0);
      lVar22 = _DAT_142e98bc8;
    }
    if (uVar13 < 1000000) {
      if (((*(short *)(lVar16 + 0x72ec) != 0) && ((byte)(*(char *)(lVar16 + 0x72ea) - 1U) < 9)) &&
         (*(char *)(lVar16 + 0x72e4) == '\'')) {
        FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556ac0),0,0);
        uVar13 = *(uint *)(lVar16 + 0x72e0);
        lVar22 = _DAT_142e98bc8;
      }
      if (uVar13 < 1000000) {
        if (((*(short *)(lVar16 + 0x72ec) != 0) && ((byte)(*(char *)(lVar16 + 0x72ea) - 1U) < 9)) &&
           (*(char *)(lVar16 + 0x72e4) == '-')) {
          FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556348),0,0);
          FUN_141b8ba10(*(undefined8 *)(_DAT_142e98bc8 + 0x556350),0,0);
          uVar13 = *(uint *)(lVar16 + 0x72e0);
          lVar22 = _DAT_142e98bc8;
        }
        if (((uVar13 < 1000000) && (*(short *)(lVar16 + 0x72ec) != 0)) &&
           (((byte)(*(char *)(lVar16 + 0x72ea) - 1U) < 9 &&
            ((byte)(*(char *)(lVar16 + 0x72e4) - 0x31U) < 3)))) {
          FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556ae8),0,0);
          lVar22 = _DAT_142e98bc8;
        }
      }
    }
  }
  plVar18 = *(longlong **)(lVar22 + 0x21d090);
  if ((plVar18 != (longlong *)0x0) &&
     (cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18), lVar22 = _DAT_142e98bc8, cVar10 != '\0')) {
    if (((longlong *)plVar18[3] == (longlong *)0x0) ||
       (cVar10 = (**(code **)(*(longlong *)plVar18[3] + 0x48))(), lVar22 = _DAT_142e98bc8,
       cVar10 == '\0')) {
      lVar22 = _DAT_142e98bc8;
      *(undefined1 *)(_DAT_142e98bc8 + 0x1ed5ab) = 1;
    }
    else if (*(longlong *)(plVar18[3] + 0xc0) != *(longlong *)(_DAT_142e98bc8 + 0x21dbb0)) {
      *(undefined1 *)(_DAT_142e98bc8 + 0x1ed5ab) = 1;
    }
  }
  plVar18 = plStack_120;
  uVar2 = *(ushort *)((longlong)plStack_120 + 0x106);
  uVar3 = *(ushort *)((longlong)plStack_120 + 0x104);
  uVar4 = *(ushort *)(plStack_120 + 0x21);
  if (uVar2 < 1000) {
    if ((999 < uVar3) || (999 < uVar4)) goto LAB_141c3fb87;
  }
  else {
    FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x5569f0),0,1);
    lVar22 = _DAT_142e98bc8;
LAB_141c3fb87:
    if (1999 < uVar2) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x5569f8),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (2999 < uVar2) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a00),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (4999 < uVar2) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a08),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (999 < uVar3) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a10),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (1999 < uVar3) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a18),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (2999 < uVar3) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a20),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (4999 < uVar3) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a28),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (999 < uVar4) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a30),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (1999 < uVar4) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a38),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (2999 < uVar4) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a40),0,1);
      lVar22 = _DAT_142e98bc8;
    }
    if (4999 < uVar4) {
      FUN_141b8ba10(*(undefined8 *)(lVar22 + 0x556a48),0,1);
    }
  }
  FUN_141791670(0);
  FUN_14177f250();
  plVar23 = (longlong *)0x0;
  plStack_168 = (longlong *)0x0;
  func_0x000140010ab0(_DAT_142e98bc8 + 0x38,&uStack_160);
  func_0x00014002fda0(&plStack_140,&uStack_160,&plStack_168);
  plVar32 = plStack_138;
  for (plVar21 = plStack_140; plVar21 != plVar32; plVar21 = (longlong *)plVar21[1]) {
    plVar28 = (longlong *)*plVar21;
    if (((plVar28 != (longlong *)0x0) &&
        (cVar10 = (**(code **)(*plVar28 + 0x48))(plVar28), cVar10 != '\0')) &&
       ((((plVar6 = (longlong *)plVar28[2], plVar6 != (longlong *)0x0 &&
          ((cVar10 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar10 != '\0' &&
           (2 < (byte)((char)plVar6[1] - 0xcU))))) || ((longlong *)plVar28[2] == (longlong *)0x0))
        || ((cVar10 = (**(code **)(*(longlong *)plVar28[2] + 0x48))(), cVar10 == '\0' ||
            (*(char *)(plVar28[2] + 8) != '\v')))))) {
      bVar12 = FUN_1416f6330(plVar28);
      bVar25 = 200;
      if (bVar12 < 200) {
        bVar25 = bVar12;
      }
      *(byte *)((longlong)plVar28 + 0xee) = bVar25;
    }
  }
  FUN_1417259d0();
  plStack_180 = (longlong *)&UNK_14258c038;
  puStack_178 = (uint *)0x0;
  FUN_140010d10(&plStack_180);
  FUN_1417b6b40(plVar18,&plStack_180,0);
  puVar35 = puStack_178;
  plVar21 = plVar23;
  if ((puStack_178 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_178 < _DAT_1434c8660)) {
      plVar21 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_178 * 8);
    }
  }
  for (; plVar21 != (longlong *)0x0; plVar21 = (longlong *)plVar21[1]) {
    plVar32 = (longlong *)*plVar21;
    if ((plVar32 != (longlong *)0x0) &&
       (cVar10 = (**(code **)(*plVar32 + 0x48))(plVar32), cVar10 != '\0')) {
      *(undefined1 *)((longlong)plVar32 + 0x39) = 1;
    }
  }
  if ((puVar35 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar35);
    FUN_140015180(0x1434c8668,puVar35);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  uVar13 = 1;
  plStack_188 = (longlong *)0x19100000001;
  uVar33 = 1;
  do {
    if ((ushort)((short)uVar33 - 1U) < 400) {
      if (400 < (uVar33 & 0xffff)) {
        FUN_140584f70();
        pcVar8 = (code *)swi(3);
        (*pcVar8)();
        return;
      }
      plVar21 = *(longlong **)(_DAT_142e98bc8 + 0x574290 + (uVar33 & 0xffff) * 8);
      if (((plVar21 != (longlong *)0x0) &&
          (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 != '\0')) &&
         (*(char *)((longlong)plVar21 + 0x3a) == '\0')) {
        (**(code **)(*plVar21 + 0x50))(plVar21);
      }
    }
    uVar13 = uVar13 + 1;
    uVar33 = (ulonglong)uVar13;
  } while (uVar13 != 0x191);
  FUN_141c3a820();
  lVar16 = FUN_1417ea330();
  cVar10 = func_0x0001417ea420(lVar16 + 8,0x25);
  if (cVar10 == '\0') {
    FUN_141c3dcf0();
  }
  FUN_141c3cdb0();
  FUN_141c3cad0();
  plVar21 = (longlong *)(_DAT_142e98bc8 + 0x557758);
  for (plVar32 = (longlong *)(_DAT_142e98bc8 + 0x557390); plVar32 != plVar21; plVar32 = plVar32 + 1)
  {
    plVar28 = (longlong *)*plVar32;
    if (((plVar28 != (longlong *)0x0) &&
        (cVar10 = (**(code **)(*plVar28 + 0x48))(plVar28), cVar10 != '\0')) &&
       (((*(byte *)(plVar28 + 0x51) & 2) == 0 &&
        (((char)plVar28[0x3c] != '\0' || ((*(byte *)(plVar28 + 0x51) & 4) != 0)))))) {
      bVar7 = false;
      FUN_141710a40(plVar28,&plStack_140);
LAB_141c3ffc0:
      if (plStack_138 != (longlong *)0x0) {
        plVar6 = (longlong *)*plStack_138;
        if ((((plVar6 != (longlong *)0x0) &&
             (cVar10 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar10 != '\0')) &&
            (((longlong *)plVar6[2] == (longlong *)0x0 ||
             ((cVar10 = (**(code **)(*(longlong *)plVar6[2] + 0x48))(), cVar10 == '\0' ||
              (*(char *)(plVar6[2] + 8) != '\b')))))) &&
           (cVar10 = FUN_1417b7ca0(plVar6), cVar10 == '\0')) {
          bVar7 = true;
          goto LAB_141c40038;
        }
        do {
          plStack_138 = (longlong *)plStack_138[1];
          if (plStack_138 == plStack_130) break;
          cVar10 = (*(code *)plStack_140[1])(&plStack_140);
        } while (cVar10 == '\0');
        goto LAB_141c3ffc0;
      }
LAB_141c40038:
      if (!bVar7) {
        uStack_198 = uStack_198 & 0xffffff00;
        FUN_141775840(plVar28,4,0,1);
      }
    }
  }
  plStack_180 = (longlong *)&UNK_142578a30;
  puStack_178 = (uint *)0x0;
  FUN_140010d10(&plStack_180);
  FUN_1417b8c00(plVar18,2,&plStack_180);
  puVar35 = puStack_178;
  lVar16 = _DAT_142e98bc8;
  if ((puStack_178 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_178 < _DAT_1434c8660)) {
      plVar23 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_178 * 8);
    }
  }
  for (; plVar23 != (longlong *)0x0; plVar23 = (longlong *)plVar23[1]) {
    if (((ushort)(*(ushort *)(*plVar23 + 8) - 1) < 0x1450) &&
       (iVar15 = *(int *)(lVar16 + 0x226078 + (ulonglong)*(ushort *)(*plVar23 + 8) * 4),
       iVar15 != -1)) {
      *(undefined1 *)((longlong)iVar15 + 0x5cb2 + lVar16) = 4;
    }
  }
  if ((puStack_178 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar35);
    FUN_140015180(0x1434c8668,puVar35);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  lVar16 = FUN_1417ea330();
  cVar10 = func_0x0001417ea420(lVar16 + 8,0x16);
  if (cVar10 == '\x01') {
    plStack_168 = (longlong *)0x0;
    func_0x000140010ab0(_DAT_142e98bc8 + 0x28,&uStack_160);
    func_0x00014002fda0(&plStack_140,&uStack_160,&plStack_168);
    plVar23 = plStack_138;
    for (plVar21 = plStack_140; plVar21 != plVar23; plVar21 = (longlong *)plVar21[1]) {
      plVar18 = (longlong *)*plVar21;
      if ((plVar18 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar18 + 0x48))(), cVar10 != '\0')) {
        plVar18[0x3a] = 0;
        plVar18[0x39] = 0;
        *(undefined1 *)((longlong)plVar18 + 0x1c2) = 0;
        uVar13 = 1;
        plStack_188 = (longlong *)0x7900000001;
        do {
          bVar25 = (byte)uVar13;
          if ((*(byte *)(plVar18 + 1) != bVar25) && (bVar25 < 0x79)) {
            *(undefined1 *)((ulonglong)(uVar13 & 0xff) + 0x149 + (longlong)plVar18) = 0;
          }
          lVar16 = FUN_140685840();
          cVar10 = *(char *)(lVar16 + 0x32b0);
          if ((*(byte *)(plVar18 + 1) != bVar25) && (bVar25 < 0x79)) {
            if (cVar10 < '\0') {
              cVar10 = '\0';
            }
            else if ('d' < cVar10) {
              cVar10 = 'd';
            }
            *(char *)((ulonglong)(uVar13 & 0xff) + 0xd0 + (longlong)plVar18) = cVar10;
          }
          uVar13 = uVar13 + 1;
        } while (uVar13 != 0x79);
      }
      plVar18 = plStack_120;
    }
  }
  lVar16 = _DAT_142e98bc8;
  plVar21 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  lVar22 = FUN_1417ea330();
  cVar10 = func_0x0001417ea420(lVar22 + 8,0x28);
  plVar23 = (longlong *)plVar21[2];
  if ((((plVar23 == (longlong *)0x0) ||
       (cVar11 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar11 == '\0')) ||
      (2 < (byte)((char)plVar23[1] - 4U))) &&
     ((cVar11 = FUN_14009f060(plVar21), cVar11 == '\0' &&
      (cVar11 = FUN_140015420(plVar21), cVar11 == '\0')))) {
    bVar7 = false;
  }
  else {
    bVar7 = true;
  }
  bVar25 = DAT_142c67268 & 0x10;
  cVar11 = (**(code **)(*plVar21 + 0x48))(plVar21);
  if (((cVar11 != '\0') && (cVar10 == '\0')) && ((bVar7 && (bVar25 != 0)))) {
    lVar22 = FUN_140685840();
    func_0x0001416edaf0(lVar16 + 0xd8,*(undefined4 *)(lVar22 + 0x32f0));
  }
  cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18);
  if (cVar10 != '\0') {
    FUN_141779d20(plVar18,1);
  }
  if ((*(uint **)(_DAT_142e98bc8 + 0x10) == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141c4037e:
    plVar21 = (longlong *)0x0;
  }
  else {
    uVar13 = **(uint **)(_DAT_142e98bc8 + 0x10);
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar13)) goto LAB_141c4037e;
    plVar21 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar13 * 8);
  }
  uVar33 = 0;
  for (; plVar21 != (longlong *)0x0; plVar21 = (longlong *)plVar21[1]) {
    plVar23 = (longlong *)*plVar21;
    if ((plVar23 != (longlong *)0x0) &&
       (cVar10 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar10 != '\0')) {
      FUN_14177da50(plVar23);
    }
  }
  FUN_141c3bc10();
  if ((*(uint **)(_DAT_142e98bc8 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar13 = **(uint **)(_DAT_142e98bc8 + 0x40);
    if ((_DAT_1434c8630 != 0) && (uVar13 < _DAT_1434c8660)) {
      uVar33 = *(ulonglong *)(_DAT_1434c8630 + (ulonglong)uVar13 * 8);
    }
  }
  plStack_168 = (longlong *)0x0;
  uStack_160 = uVar33;
  func_0x00014002fda0(&plStack_140,&uStack_160,&plStack_168);
  plVar23 = plStack_138;
  for (plVar21 = plStack_140; plVar21 != plVar23; plVar21 = (longlong *)plVar21[1]) {
    plVar18 = (longlong *)*plVar21;
    if ((((((plVar18 != (longlong *)0x0) &&
           (cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar10 != '\0')) &&
          (plVar32 = (longlong *)plVar18[4], plVar32 != (longlong *)0x0)) &&
         (cVar10 = (**(code **)(*plVar32 + 0x48))(plVar32), cVar10 != '\0')) &&
        ((((longlong *)plVar32[0x12] == (longlong *)0x0 ||
          (cVar10 = (**(code **)(*(longlong *)plVar32[0x12] + 0x48))(), cVar10 == '\0')) ||
         ((*(longlong **)(plVar32[0x12] + 0x10) == (longlong *)0x0 ||
          (cVar10 = (**(code **)(**(longlong **)(plVar32[0x12] + 0x10) + 0x48))(), cVar10 == '\0')))
         ))) && ((((cVar10 = FUN_1400153e0(plVar18), cVar10 != '\0' ||
                   (cVar10 = FUN_140015420(plVar18), cVar10 != '\0')) ||
                  ((cVar10 = FUN_140015460(plVar18), cVar10 != '\0' ||
                   (((plVar32 = (longlong *)plVar18[2], plVar32 != (longlong *)0x0 &&
                     (cVar10 = (**(code **)(*plVar32 + 0x48))(plVar32), cVar10 != '\0')) &&
                    ((byte)((char)plVar32[1] - 4U) < 3)))))) ||
                 (cVar10 = FUN_14009f060(plVar18), cVar10 != '\0')))) {
      uStack_198 = 1;
      FUN_141758b30(plVar18,*(undefined8 *)(_DAT_142e98bc8 + 0x585630),0,0);
    }
    plVar18 = plStack_120;
  }
  FUN_141c3b7e0();
  FUN_141c3aa40();
  plVar21 = (longlong *)(_DAT_142e98bc8 + 0x576c88);
  plVar23 = (longlong *)(_DAT_142e98bc8 + 0x57a4d0);
  plStack_168 = plVar23;
  if (plVar21 != plVar23) {
    do {
      uVar13 = 0;
      plVar18 = (longlong *)*plVar21;
      if ((plVar18 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar10 != '\0')) {
        plVar32 = plVar18 + 0x11;
        do {
          plVar23 = (longlong *)*plVar32;
          if ((((plVar23 != (longlong *)0x0) &&
               (cVar10 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar10 != '\0')) &&
              (sVar5 = (short)plVar23[1], (ushort)(sVar5 - 0xc9U) < 100)) &&
             (((iVar15 = FUN_1400d8e50(8,sVar5), iVar15 == 0 ||
               (iVar15 = FUN_1400d8e50(9,sVar5), iVar15 == 0)) ||
              (((longlong *)plVar18[2] != (longlong *)0x0 &&
               ((cVar10 = (**(code **)(*(longlong *)plVar18[2] + 0x48))(), cVar10 != '\0' &&
                (*(char *)(plVar18[2] + 8) == '\r')))))))) {
            *plVar32 = 0;
            *(undefined4 *)((longlong)plVar18 + 0x374) = 0xffffffff;
          }
          uVar13 = uVar13 + 1;
          plVar32 = plVar32 + 1;
          plVar23 = plStack_168;
        } while (uVar13 < 3);
      }
      plVar21 = plVar21 + 1;
      plVar18 = plStack_120;
    } while (plVar21 != plVar23);
  }
  lVar16 = _DAT_142e98bc8;
  uVar34 = 100;
  cVar10 = FUN_141721310(plVar18);
  if ((byte)(cVar10 - 1U) < 0xb) {
    *(char *)(lVar16 + 0x5c48) = cVar10;
  }
  FUN_141c3ae10();
  lVar16 = _DAT_142e98bc8;
  plVar18 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plVar18 != (longlong *)0x0) &&
     (cVar10 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar10 != '\0')) {
    plStack_180 = (longlong *)&UNK_142578a30;
    puStack_178 = (uint *)0x0;
    FUN_140010d10(&plStack_180);
    iVar15 = FUN_1417b8c00(plVar18,2,&plStack_180);
    if (0 < iVar15) {
      *(undefined1 *)(_DAT_142e98bc8 + 0x1ecfa9) = 1;
    }
    FUN_1400152f0(&plStack_180);
  }
  *(uint *)(lVar16 + 0x71e4) = *(uint *)(lVar16 + 0x71e4) & 0xffff7aff;
  lVar16 = _DAT_142e98bc8;
  lVar22 = FUN_1417ea330();
  cVar10 = func_0x0001417ea420(lVar22 + 8,0x3b);
  iVar15 = 0;
  if (cVar10 != '\0') {
    lVar22 = FUN_140685840();
    iVar15 = *(int *)(lVar22 + 0x1230);
    if (99 < iVar15) goto LAB_141c406f4;
  }
  uVar34 = (undefined1)iVar15;
  if (iVar15 < 1) {
    uVar34 = 0;
  }
LAB_141c406f4:
  *(undefined1 *)(lVar16 + 0x1ebde0) = uVar34;
  FUN_141b8d720(1);
  *(undefined8 *)(_DAT_142e98bc8 + 0x1ed4c0) = 0;
  *(undefined4 *)(plStack_148 + 0x8e37) = 0;
  func_0x000141228704(plStack_148,0x471c0);
  uVar17 = FUN_14000f740();
  FUN_141d14e50(uVar17);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_1b8);
  return;
}

