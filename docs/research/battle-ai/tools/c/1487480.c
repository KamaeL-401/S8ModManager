
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141487480(longlong *param_1)

{
  longlong lVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  int iVar7;
  int *piVar8;
  undefined8 *puVar9;
  int iVar10;
  ulonglong uVar11;
  uint uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  longlong lVar15;
  ulonglong uVar16;
  uint uVar17;
  ulonglong uVar18;
  bool bVar19;
  undefined8 uStackX_20;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  ulonglong uStack_c8;
  uint uStack_c0;
  uint uStack_bc;
  int iStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined8 uStack_a8;
  uint uStack_a0;
  uint uStack_9c;
  int iStack_98;
  int iStack_94;
  undefined8 uStack_90;
  undefined1 auStack_88 [24];
  int iStack_70;
  int iStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined1 auStack_60 [8];
  undefined1 auStack_58 [24];
  
  uVar13 = 0;
  lVar15 = *(longlong *)(*param_1 + 8);
  lVar1 = *(longlong *)(lVar15 + 8);
  plVar2 = *(longlong **)(lVar1 + 0x10);
  lVar1 = *(longlong *)(lVar1 + 0x40);
  lVar3 = *(longlong *)(*(longlong *)(*(longlong *)(*plVar2 + 0x50) + 0x108) + 0x58);
  uVar14 = lVar3 + 0x20;
  if (lVar3 == 0) {
    uVar14 = uVar13;
  }
  if ((((uVar14 == 0) || (cVar4 = FUN_141e25fe0(uVar14), cVar4 == '\0')) || (lVar1 == 0)) ||
     (*(char *)(lVar1 + 0x38) == '\0')) {
    return _DAT_141ff84d8;
  }
  cVar4 = '\0';
  uStack_a8 = _DAT_141ff84d8;
  iVar7 = FUN_141e25d80(uVar14);
  lVar15 = *(longlong *)(lVar15 + 8);
  iVar10 = *(int *)(lVar15 + 0x48);
  uStackX_20 = CONCAT44(*(int *)(lVar15 + 0x4c) - (iVar10 + 1) / 2,iVar10);
  uStack_90 = uStackX_20;
  if (iVar7 != 0) {
    iStack_b8 = iVar7 + 1;
  }
  else {
    iStack_b8 = 0;
  }
  uStack_b4 = 0;
  uStack_c8 = (ulonglong)(iVar7 != 0);
  uStack_d0 = CONCAT44(uStack_bc,uStack_c0);
  uVar17 = 6;
  uStack_d8 = uStack_c8;
  uVar11 = uStack_d8;
  uStack_d8._4_4_ = 0;
  iStack_70 = iStack_b8;
  iStack_6c = 0;
  uStack_68 = uStack_b0;
  uStack_64 = uStack_ac;
  uVar16 = uVar13;
  uVar18 = uVar13;
  iVar10 = uStack_d8._4_4_;
  uStack_d8 = uVar11;
  do {
    uVar11 = uStack_d8 & 0xffffffff;
LAB_141487599:
    if (((int)uVar11 == iStack_70) && (iVar10 == iStack_6c)) {
      return uStack_a8;
    }
    FUN_141d78070(&uStack_d8,auStack_88);
    uVar12 = (int)uVar13 + 1;
    uVar13 = (ulonglong)uVar12;
    if (uVar17 < uVar12) {
      if ((char)uVar18 == '\0') {
        return uStack_a8;
      }
      uVar17 = uVar17 + 6;
      uVar13 = 1;
      uVar18 = 0;
    }
    piVar8 = (int *)func_0x0001400d1a80(auStack_88,auStack_60,&uStack_90);
    iStack_98 = *piVar8;
    iStack_94 = (iStack_98 + 1) / 2 + piVar8[1];
    uStackX_20 = CONCAT44(iStack_94,iStack_98);
    lVar15 = *(longlong *)(*(longlong *)(*plVar2 + 0x50) + 0x18);
    if (((((-1 < iStack_98) && (iStack_98 < *(int *)(lVar15 + 0x14))) &&
         ((-1 < iStack_94 &&
          (((iStack_94 < *(int *)(lVar15 + 0x18) &&
            (uVar12 = iStack_98 * *(int *)(lVar15 + 0x18) + iStack_94,
            uVar12 < *(uint *)(lVar15 + 0x198))) &&
           (lVar15 = (ulonglong)uVar12 * 0x40 + *(longlong *)(lVar15 + 0x1a0), lVar15 != 0)))))) &&
        ((cVar5 = func_0x000141d77790(uVar14 + 0x20,&uStackX_20,iVar7), cVar5 != '\0' ||
         (cVar6 = func_0x000141d76be0(uVar14 + 0x20,&uStackX_20), cVar6 != '\0')))) &&
       ((uVar18 = 1, cVar5 != '\0' && (*(char *)(lVar15 + 0x38) == '\0')))) {
      uStack_c8 = _DAT_141ff84d8;
      uStack_c0 = 0;
      uStack_bc = uStack_bc & 0xffffff00;
      FUN_141487980(&uStack_c8,param_1,&uStackX_20);
      if (((int)uStack_a8 != -0x80000000) && (uStack_a8._4_4_ != -0x80000000)) {
        bVar19 = (uint)uVar16 < uStack_c0;
        if ((uint)uVar16 == uStack_c0) {
          if (cVar4 == (char)uStack_bc) goto LAB_141487708;
          bVar19 = cVar4 == '\0';
        }
        if (bVar19) goto LAB_141487708;
      }
      uStack_a8 = uStack_c8;
      uStack_a0 = uStack_c0;
      uStack_9c = uStack_bc;
      uVar16 = (ulonglong)uStack_c0;
      cVar4 = (char)uStack_bc;
    }
LAB_141487708:
    if ((int)uStack_d8 == 0) {
      uVar11 = 1;
      iVar10 = 0;
      uStack_d8 = 1;
      goto LAB_141487599;
    }
    if ((uint)((int)uStack_d8 * 6) <= uStack_d8._4_4_ + 1U) {
      uVar11 = (ulonglong)((int)uStack_d8 + 1U);
      iVar10 = 0;
      uStack_d8 = (ulonglong)((int)uStack_d8 + 1U);
      goto LAB_141487599;
    }
    puVar9 = (undefined8 *)FUN_141d78070(&uStack_d8,auStack_58);
    uStack_d0 = *puVar9;
    iVar10 = uStack_d8._4_4_ + 1;
    uStack_d8 = CONCAT44(iVar10,(int)uStack_d8);
  } while( true );
}

