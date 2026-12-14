
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141397210(longlong param_1,longlong param_2)

{
  short *psVar1;
  short sVar2;
  undefined2 **ppuVar3;
  undefined8 *puVar4;
  bool bVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  short *psVar11;
  longlong lVar12;
  ulonglong *puVar13;
  uint uVar14;
  undefined2 *puVar15;
  undefined2 *puVar16;
  int iVar17;
  undefined1 *puVar18;
  longlong lVar19;
  undefined2 *puVar20;
  undefined1 auStack_e8 [32];
  undefined *puStack_c8;
  undefined8 uStack_b8;
  undefined2 *puStack_a8;
  undefined2 *puStack_a0;
  undefined2 *puStack_98;
  undefined8 uStack_90;
  longlong lStack_88;
  longlong *plStack_80;
  undefined8 uStack_78;
  ulonglong auStack_70 [7];
  
  uStack_78 = 0xfffffffffffffffe;
  auStack_70[6] = _DAT_142c03448 ^ (ulonglong)auStack_e8;
  plStack_80 = *(longlong **)(*(longlong *)(param_1 + 8) + 0x10);
  for (puStack_a0 = (undefined2 *)(*plStack_80 + 0x7c20);
      puStack_a0 != (undefined2 *)(*plStack_80 + 0x18020); puStack_a0 = puStack_a0 + 0x104) {
    if (*(longlong *)(puStack_a0 + 0x100) == 0) {
      *puStack_a0 = 0;
      puVar4 = *(undefined8 **)(puStack_a0 + 0x100);
      if ((puVar4 != (undefined8 *)0x0) && (puStack_a0 == (undefined2 *)*puVar4)) {
        *puVar4 = 0;
      }
      *(undefined2 ***)(puStack_a0 + 0x100) = &puStack_a0;
      goto LAB_14139728f;
    }
  }
  puStack_a0 = (undefined2 *)0x0;
LAB_14139728f:
  puVar20 = (undefined2 *)0x0;
  if ((puStack_a0 == (undefined2 *)0x0) || (*(undefined2 ***)(puStack_a0 + 0x100) != &puStack_a0)) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  puVar15 = puStack_a0;
  if (!bVar5) {
    puVar15 = puVar20;
  }
  puStack_98 = puVar15;
  lStack_88 = param_1;
  FUN_141720240(&DAT_142c64650);
  _DAT_142c67198 = *(undefined2 *)(param_2 + 8);
  _DAT_142c65d70 = FUN_1400e2640(param_2);
  uVar9 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x1d500);
  FUN_1417204c0(puVar15,uVar9,0x100);
  auStack_70[0] = 0;
  auStack_70[1] = 0;
  auStack_70[2] = 0;
  puStack_c8 = &UNK_1400e1e50;
  FUN_141228d34(auStack_70 + 3,8,3,&UNK_1400e1e80);
  lVar12 = lStack_88;
  puStack_a8 = (undefined2 *)0x300000000;
  puVar15 = puVar20;
  do {
    FUN_141720240(&DAT_142c64650);
    iVar17 = (int)puVar15;
    if (iVar17 == 0) {
      uVar9 = 0x1d5b7;
      _DAT_142c671e0 = lVar12;
      _DAT_142c671e8 = 0;
      _DAT_142c671f0 = 0;
      uRam0000000142c671f8 = 0;
      _DAT_142c67200 = 0;
      uRam0000000142c67208 = 0;
      _DAT_142c67210 = 0;
      uRam0000000142c67218 = 0;
      _DAT_142c67220 = 0;
      uRam0000000142c67228 = 0;
LAB_141397469:
      lVar19 = (longlong)iVar17 * 8;
      puVar13 = auStack_70 + (longlong)iVar17 + 3;
      for (puStack_a8 = (undefined2 *)(*plStack_80 + 0x7c20);
          puStack_a8 != (undefined2 *)(*plStack_80 + 0x18020); puStack_a8 = puStack_a8 + 0x104) {
        if (*(longlong *)(puStack_a8 + 0x100) == 0) {
          *puStack_a8 = 0;
          puVar4 = *(undefined8 **)(puStack_a8 + 0x100);
          if ((puVar4 != (undefined8 *)0x0) && (puStack_a8 == (undefined2 *)*puVar4)) {
            *puVar4 = 0;
          }
          *(undefined2 ***)(puStack_a8 + 0x100) = &puStack_a8;
          goto LAB_1413974ad;
        }
      }
      puStack_a8 = (undefined2 *)0x0;
LAB_1413974ad:
      func_0x0001400e1f70(puVar13,&puStack_a8);
      if ((((puStack_a8 != (undefined2 *)0x0) &&
           (ppuVar3 = *(undefined2 ***)(puStack_a8 + 0x100), ppuVar3 == &puStack_a8)) &&
          (ppuVar3 != (undefined2 **)0x0)) && (ppuVar3 == &puStack_a8)) {
        if (puStack_a8 == *ppuVar3) {
          *ppuVar3 = (undefined2 *)0x0;
        }
        *(undefined8 *)(puStack_a8 + 0x100) = 0;
      }
      puVar15 = (undefined2 *)*puVar13;
      if ((puVar15 == (undefined2 *)0x0) || (*(ulonglong **)(puVar15 + 0x100) != puVar13)) {
        bVar5 = false;
      }
      else {
        bVar5 = true;
      }
      if (!bVar5) {
        puVar15 = puVar20;
      }
      *(undefined2 **)((longlong)auStack_70 + lVar19) = puVar15;
      psVar11 = (short *)(**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar9);
      FUN_140014c70();
      uVar14 = 0;
      if (psVar11 != (short *)0x0) {
        sVar2 = *psVar11;
        psVar1 = psVar11;
        puVar16 = puVar20;
        while (sVar2 != 0) {
          psVar1 = psVar1 + 1;
          uVar14 = (int)puVar16 + 1;
          puVar16 = (undefined2 *)(ulonglong)uVar14;
          sVar2 = *psVar1;
        }
      }
      puVar16 = (undefined2 *)((ulonglong)uVar14 + 1);
      if (puVar16 < (undefined2 *)0x101) {
        if (puVar16 == (undefined2 *)0x0) goto LAB_1413975b5;
      }
      else {
        puVar16 = (undefined2 *)0x100;
      }
      lVar19 = (longlong)puVar15 - (longlong)psVar11;
      puVar15 = puVar20;
      do {
        *(short *)(lVar19 + (longlong)psVar11) = *psVar11;
        psVar11 = psVar11 + 1;
        puVar15 = (undefined2 *)(ulonglong)((int)puVar15 + 1);
      } while (puVar15 < puVar16);
    }
    else {
      if (iVar17 == 1) {
        uVar9 = 0x1d5ba;
        if (*(longlong *)(_DAT_142e98bc8 + 0x57a5e0) != 0) {
          uVar10 = func_0x00014170e2d0();
          FUN_14171fea0(&DAT_142c64650,uVar10,0);
          puVar18 = (undefined1 *)0x142c65f98;
          for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
            *puVar18 = 0;
            puVar18 = puVar18 + 1;
          }
          puVar18 = (undefined1 *)0x142c66198;
          for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
            *puVar18 = 0;
            puVar18 = puVar18 + 1;
          }
          puVar18 = (undefined1 *)0x142c66398;
          for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
            *puVar18 = 0;
            puVar18 = puVar18 + 1;
          }
          puVar18 = (undefined1 *)0x142c66598;
          for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
            *puVar18 = 0;
            puVar18 = puVar18 + 1;
          }
        }
        goto LAB_141397469;
      }
      if (iVar17 == 2) {
        uVar9 = 0x1d5ae;
        goto LAB_141397469;
      }
    }
LAB_1413975b5:
    uVar8 = auStack_70[2];
    uVar7 = auStack_70[1];
    uVar6 = auStack_70[0];
    puVar16 = puStack_98;
    puVar15 = (undefined2 *)(ulonglong)(iVar17 + 1U);
    if (iVar17 + 1U == 3) {
      lVar12 = FUN_140014ed0();
      puStack_98 = (undefined2 *)CONCAT44(puStack_98._4_4_,0x37);
      uStack_90 = 0;
      puVar13 = (ulonglong *)
                (**(code **)(**(longlong **)(lVar12 + 0x28) + 0x28))
                          (*(longlong **)(lVar12 + 0x28),0x18,&puStack_98);
      *puVar13 = uVar6;
      puVar13[1] = uVar7;
      puVar13[2] = uVar8;
      uStack_b8 = 0;
      puStack_c8 = (undefined *)0x0;
      FUN_1417d8a00(puVar13,3,puVar16);
      lVar12 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar12 + 0x28) + 0x58))(*(longlong **)(lVar12 + 0x28),puVar13);
      FUN_141228da4(auStack_70 + 3,8,3,&UNK_1400e1e50);
      if (((puStack_a0 != (undefined2 *)0x0) &&
          (ppuVar3 = *(undefined2 ***)(puStack_a0 + 0x100), ppuVar3 == &puStack_a0)) &&
         ((ppuVar3 != (undefined2 **)0x0 && (ppuVar3 == &puStack_a0)))) {
        if (puStack_a0 == *ppuVar3) {
          *ppuVar3 = (undefined2 *)0x0;
        }
        *(undefined8 *)(puStack_a0 + 0x100) = 0;
      }
      FUN_1412286e0(auStack_70[6] ^ (ulonglong)auStack_e8);
      return;
    }
  } while( true );
}

