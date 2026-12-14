
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141810750(void)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  longlong *plVar6;
  code *pcVar7;
  longlong *plVar8;
  bool bVar9;
  short *psVar10;
  char cVar11;
  undefined2 uVar12;
  int iVar13;
  uint uVar14;
  longlong lVar15;
  undefined8 uVar16;
  longlong lVar17;
  short *psVar18;
  ulonglong uVar19;
  uint uVar20;
  undefined8 unaff_RBX;
  undefined8 unaff_RBP;
  ulonglong uVar21;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  longlong lStackX_18;
  longlong lStackX_20;
  undefined8 uStack_10;
  
  uStack_10 = 0x14181075c;
  lVar15 = FUN_141229490();
  lVar15 = -lVar15;
  *(undefined8 *)(&stack0x00000040 + lVar15) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002118 + lVar15) = unaff_RBX;
  *(undefined8 *)(&stack0x00002120 + lVar15) = unaff_RBP;
  *(undefined8 *)(&stack0x00002128 + lVar15) = unaff_RSI;
  *(undefined8 *)(&stack0x00002130 + lVar15) = unaff_RDI;
  *(ulonglong *)(&stack0x00002100 + lVar15) =
       _DAT_142c03448 ^ (ulonglong)(&stack0xfffffffffffffff8 + lVar15);
  plVar6 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar6 == (longlong *)0x0) goto LAB_141810e5b;
  pcVar7 = *(code **)(*plVar6 + 0x48);
  *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x1418107ba;
  cVar11 = (*pcVar7)(plVar6);
  if (cVar11 == '\0') goto LAB_141810e5b;
  *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x1418107ce;
  FUN_141388c90(0x142edbb60);
  bVar1 = *(byte *)(_DAT_142e98bc8 + 0x1ebde0);
  pcVar7 = *(code **)(*plVar6 + 0x48);
  *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x1418107e5;
  cVar11 = (*pcVar7)(plVar6);
  if (cVar11 == '\0') {
LAB_141810863:
    iVar13 = 0;
  }
  else {
    *(undefined4 *)(&stack0x0000003c + lVar15) = 0;
    *(undefined4 *)(&stack0x00000038 + lVar15) = 0;
    plVar8 = *(longlong **)(_DAT_142e98bc8 + 0x546bd0);
    if (plVar8 == (longlong *)0x0) goto LAB_141810863;
    pcVar7 = *(code **)(*plVar8 + 0x48);
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x14181080f;
    cVar11 = (*pcVar7)(plVar8);
    if (cVar11 == '\0') goto LAB_141810863;
    bVar2 = *(byte *)((longlong)plVar8 + 0xe);
    uVar16 = *(undefined8 *)(_DAT_142e98bc8 + 0x546bd0);
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810837;
    FUN_1417482c0(plVar6,uVar16,&stack0x0000003c + lVar15,&stack0x00000038 + lVar15);
    iVar13 = (100 - *(int *)(&stack0x00000038 + lVar15)) - *(int *)(&stack0x0000003c + lVar15);
    if (iVar13 < 1) {
      iVar13 = 0;
    }
    iVar13 = (int)((uint)bVar2 * iVar13) / 100;
  }
  if (bVar1 < 100) {
    if (bVar1 == 0) {
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810988;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c65d70 = (uint)*(byte *)((longlong)plVar6 + 0xee);
      _DAT_142c65d74 = _DAT_142c65d70 - iVar13;
      _DAT_142c65d78 = 0;
      _DAT_142c65d80 = 0;
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x1418109c3;
      uVar16 = FUN_14171cec0(&DAT_142c64650,0x138fa);
      *(undefined1 *)((longlong)&lStackX_20 + lVar15) = 0;
      *(undefined4 *)((longlong)&lStackX_18 + lVar15) = 0x7fffffff;
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x1418109e4;
      iVar13 = FUN_140016710(uVar16,0x4d0,0x4ac,0);
      if (iVar13 == 0) goto LAB_141810e5b;
    }
    else {
      lVar17 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar17 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lVar17 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xca5 + lVar17)
                 + lVar17;
      }
      *(longlong *)(&stack0x000020e8 + lVar15) = lVar17;
      lVar17 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar17 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lVar17 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xca6 + lVar17)
                 + lVar17;
      }
      *(longlong *)(&stack0x000020f0 + lVar15) = lVar17;
      lVar17 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar17 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lVar17 = (ulonglong)*(uint *)(lVar17 + (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 10) +
                 lVar17;
      }
      *(longlong *)(&stack0x000020f8 + lVar15) = lVar17;
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810aad;
      FUN_140583360(&stack0x00000048 + lVar15);
      *(undefined4 *)(&stack0x00000050 + lVar15) = 3;
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810ac2;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c65d70 = (uint)*(byte *)((longlong)plVar6 + 0xee);
      _DAT_142c65d74 = _DAT_142c65d70 - iVar13;
      _DAT_142c65d78 = 0;
      _DAT_142c65d80 = 0;
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810afd;
      psVar18 = (short *)FUN_14171cec0(&DAT_142c64650,0x138fb);
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810b05;
      FUN_140014c70();
      uVar19 = 0;
      if (psVar18 != (short *)0x0) {
        sVar3 = *psVar18;
        psVar10 = psVar18;
        while (sVar3 != 0) {
          psVar10 = psVar10 + 1;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar3 = *psVar10;
        }
      }
      uVar21 = 0xfff;
      if (uVar19 < 0xfff) {
        uVar21 = uVar19;
      }
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810b3e;
      FUN_140014c70();
      uVar19 = 0;
      if (psVar18 != (short *)0x0) {
        sVar3 = *psVar18;
        psVar10 = psVar18;
        while (sVar3 != 0) {
          psVar10 = psVar10 + 1;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar3 = *psVar10;
        }
      }
      if (uVar19 + 1 <= uVar21) {
        uVar21 = uVar19 + 1;
      }
      uVar20 = 0;
      if (uVar21 != 0) {
        lVar17 = lVar15 - (longlong)psVar18;
        do {
          *(short *)(&stack0x00000060 + lVar17 + (longlong)psVar18) = *psVar18;
          psVar18 = psVar18 + 1;
          uVar20 = uVar20 + 1;
        } while (uVar20 < uVar21);
      }
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810ba6;
      iVar13 = FUN_140596db0(&stack0x000020e8 + lVar15,&stack0x00000048 + lVar15);
      if (iVar13 == 0) {
        bVar9 = true;
      }
      else {
        if (iVar13 != 1) {
          *(undefined1 **)((longlong)&uStack_10 + lVar15) = &LAB_141810e5b;
          FUN_140583420(&stack0x00002078 + lVar15);
          goto LAB_141810e5b;
        }
        bVar9 = false;
      }
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810bc6;
      FUN_140583420(&stack0x00002078 + lVar15);
      if (!bVar9) goto LAB_1418108df;
    }
    *(undefined4 *)((longlong)&lStackX_18 + lVar15) = 1;
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810bf4;
    FUN_141565f40(_DAT_142e99738 + 0x140,0x3d,0,0);
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810bf9;
    lVar17 = FUN_140685840();
    bVar1 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
    sVar3 = *(short *)(_DAT_142e98bc8 + 0x72d0);
    uVar4 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
    uVar5 = *(ushort *)(plVar6 + 1);
    plVar8 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    if (plVar8 == (longlong *)0x0) {
LAB_141810c5c:
      uVar20 = 0;
    }
    else {
      pcVar7 = *(code **)(*plVar8 + 0x48);
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810c51;
      cVar11 = (*pcVar7)(plVar8);
      if (cVar11 == '\0') goto LAB_141810c5c;
      uVar20 = (uint)*(ushort *)(plVar8 + 1);
    }
    uVar20 = (uint)(ushort)((bVar1 - 1) + sVar3 * 0xc) + (uint)uVar4 + (uint)uVar5 + uVar20;
    uVar14 = (uVar20 & 0xf) + 1;
    uVar19 = (ulonglong)uVar14;
    if (uVar14 != 0) {
      do {
        uVar20 = uVar20 * 0x693d4b5 + 0xd6faaf49;
        uVar20 = uVar20 * 0x10000 | uVar20 >> 0x10;
        uVar19 = uVar19 - 1;
      } while (uVar19 != 0);
    }
    uVar20 = uVar20 * 0x41c64e6d + 0x3039;
    iVar13 = (uVar20 * 0x10000 & 0x7fffffff | uVar20 >> 0x10) % 6 + *(int *)(lVar17 + 0xeb4);
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810cbf;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)plVar6[1];
    _DAT_142c6719c = 0;
    _DAT_142c671a0 = 0;
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810cf6;
    _DAT_142c6719a = _DAT_142c67198;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x530ba);
    (&stack0x00000030)[lVar15] = 0;
    *(longlong **)((longlong)&lStackX_20 + lVar15) = plVar6;
    *(longlong **)((longlong)&lStackX_18 + lVar15) = plVar6;
    lVar17 = plVar6[1];
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810d16;
    FUN_1400af530(0,(short)lVar17,uVar16,0x3c);
  }
  else {
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x14181087b;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c65d70 = (uint)*(byte *)((longlong)plVar6 + 0xee);
    _DAT_142c65d74 = _DAT_142c65d70 - iVar13;
    _DAT_142c65d78 = 0;
    _DAT_142c65d80 = 0;
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x1418108b6;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x138f9);
    *(undefined1 *)((longlong)&lStackX_20 + lVar15) = 0;
    *(undefined4 *)((longlong)&lStackX_18 + lVar15) = 0x7fffffff;
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x1418108d7;
    iVar13 = FUN_140016710(uVar16,0x4d0,0x4ac,0);
    if (iVar13 == 0) goto LAB_141810e5b;
LAB_1418108df:
    *(undefined4 *)((longlong)&lStackX_18 + lVar15) = 1;
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810905;
    FUN_141565f40(_DAT_142e99738 + 0x140,0x42,0,0);
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x14181090a;
    lVar17 = FUN_140685840();
    bVar1 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
    sVar3 = *(short *)(_DAT_142e98bc8 + 0x72d0);
    uVar4 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
    uVar5 = *(ushort *)(plVar6 + 1);
    plVar8 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    if (plVar8 == (longlong *)0x0) {
LAB_141810d1b:
      uVar20 = 0;
    }
    else {
      pcVar7 = *(code **)(*plVar8 + 0x48);
      *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810966;
      cVar11 = (*pcVar7)(plVar8);
      if (cVar11 == '\0') goto LAB_141810d1b;
      uVar20 = (uint)*(ushort *)(plVar8 + 1);
    }
    uVar20 = (uint)(ushort)((bVar1 - 1) + sVar3 * 0xc) + (uint)uVar4 + (uint)uVar5 + 1 + uVar20;
    uVar14 = (uVar20 & 0xf) + 1;
    uVar19 = (ulonglong)uVar14;
    if (uVar14 != 0) {
      do {
        uVar20 = uVar20 * 0x693d4b5 + 0xd6faaf49;
        uVar20 = uVar20 * 0x10000 | uVar20 >> 0x10;
        uVar19 = uVar19 - 1;
      } while (uVar19 != 0);
    }
    uVar20 = uVar20 * 0x41c64e6d + 0x3039;
    iVar13 = *(int *)(lVar17 + 0xeb8);
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810d80;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)plVar6[1];
    _DAT_142c6719c = 0;
    _DAT_142c671a0 = 0;
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810db7;
    _DAT_142c6719a = _DAT_142c67198;
    uVar16 = FUN_14171cec0(&DAT_142c64650,0x530bb);
    (&stack0x00000030)[lVar15] = 0;
    *(longlong **)((longlong)&lStackX_20 + lVar15) = plVar6;
    *(longlong **)((longlong)&lStackX_18 + lVar15) = plVar6;
    lVar17 = plVar6[1];
    *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810dd7;
    FUN_1400af530(0,(short)lVar17,uVar16,0x43);
    iVar13 = -((uVar20 * 0x10000 & 0x7fffffff | uVar20 >> 0x10) % 6 + iVar13);
  }
  *(undefined4 *)(&stack0x00000030 + lVar15) = 0;
  *(undefined4 *)(&stack0x00000028 + lVar15) = 0;
  *(undefined4 *)((longlong)&lStackX_20 + lVar15) = 0;
  *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810df6;
  FUN_14132d840(plVar6,0,iVar13,1);
  *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810e06;
  FUN_14175bac0(plVar6,0x3e,0,0);
  pcVar7 = *(code **)(*plVar6 + 0x48);
  *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810e0f;
  cVar11 = (*pcVar7)(plVar6);
  if ((cVar11 != '\0') && (plVar6 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    uVar20 = *(ushort *)(_DAT_142e98bc8 + 0x5bd8) + 1;
    uVar12 = (undefined2)uVar20;
    if (0xffff < uVar20) {
      uVar12 = 0xffff;
    }
    *(undefined2 *)(_DAT_142e98bc8 + 0x5bd8) = uVar12;
  }
  *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810e4c;
  FUN_141389340(0x142edbb60);
LAB_141810e5b:
  *(undefined8 *)((longlong)&uStack_10 + lVar15) = 0x141810e6b;
  FUN_1412286e0(*(ulonglong *)(&stack0x00002100 + lVar15) ^
                (ulonglong)(&stack0xfffffffffffffff8 + lVar15));
  return;
}

