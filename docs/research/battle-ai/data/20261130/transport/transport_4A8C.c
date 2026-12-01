
longlong f_transport_4A8C(longlong param_1,longlong param_2,longlong param_3)

{
  longlong lVar1;
  longlong lVar2;
  longlong *plVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  longlong lVar13;
  uint uVar14;
  undefined4 uVar15;
  longlong lVar16;
  longlong lVar17;
  uint uVar18;
  longlong unaff_GS_OFFSET;
  undefined4 auStackX_20 [2];
  
  lVar13 = *(longlong *)(param_3 + 0x40);
  lVar1 = *(longlong *)(param_3 + 0x70);
  bVar6 = true;
  func_0x0001800f02e0();
  iVar11 = *(int *)(lVar13 + 0x290);
  iVar9 = iVar11;
  iVar8 = func_0x0001800f4080(param_2);
  if ((lVar13 == 0) || (*(longlong *)(lVar13 + 0x90) == 0)) {
    lVar16 = 0;
  }
  else {
    lVar16 = *(longlong *)(*(longlong *)(lVar13 + 0x90) + 0x10);
  }
  lVar2 = *(longlong *)(param_2 + 0x2e98bc8);
  if ((((lVar16 == 0) || (*(longlong *)(lVar1 + 0x18) != lVar16)) ||
      (*(longlong *)(lVar1 + 0x20) != lVar13)) || ((*(byte *)(lVar1 + 800) & 1) != 0)) {
    uVar14 = 2;
  }
  else if ((iVar9 == 0) || (iVar9 == 3 || iVar9 == 4)) {
    lVar17 = lVar2;
    cVar7 = func_0x0001800f40d8(param_2);
    if ((cVar7 == '\0') && (*(longlong *)(lVar17 + 0xe0) != lVar1)) {
      if ((*(longlong *)(lVar17 + 0x1edf08) == lVar13) ||
         (*(longlong *)(lVar17 + 0x1edfb0) == lVar13)) {
LAB_1800f4bc8:
        uVar14 = 5;
      }
      else {
        uVar14 = 0;
        iVar9 = 0;
        do {
          plVar3 = *(longlong **)(lVar13 + 0x20 + (longlong)(iVar9 * 8));
          if ((plVar3 != (longlong *)0x0) &&
             ((((*plVar3 != param_2 + 0x2689638 || (0x32 < (byte)((char)plVar3[1] - 1U))) ||
               (plVar3[0x12] == 0)) || (*(longlong *)(plVar3[0x12] + 0x10) != lVar16))))
          goto LAB_1800f4bc8;
          iVar9 = iVar9 + 1;
        } while (iVar9 < 6);
      }
    }
    else {
      uVar14 = 4;
    }
  }
  else {
    uVar14 = 3;
  }
  if (((*(char *)(lVar13 + 0x10a) != '\x03') ||
      (*(int *)(lVar13 + 0xc0) <= *(int *)(param_1 + 0x119c))) &&
     ((*(char *)(lVar13 + 0x10b) != '\x03' ||
      (*(int *)(lVar13 + 0xc4) <= *(int *)(param_1 + 0x11a0))))) {
    if (*(char *)(lVar13 + 0x109) == '\x03') {
      iVar9 = 0;
      if (0 < *(int *)(param_1 + 0x1164)) {
        iVar9 = *(int *)(param_1 + 0x1164);
      }
      iVar10 = 0;
      if (0 < *(int *)(param_1 + 0x1160)) {
        iVar10 = *(int *)(param_1 + 0x1160);
      }
      if (iVar9 + iVar10 < *(int *)(lVar13 + 0xbc)) goto LAB_1800f4c3d;
    }
    bVar6 = false;
  }
LAB_1800f4c3d:
  uVar18 = 0xffffffff;
  auStackX_20[0] = 0xffffffff;
  iVar9 = func_0x0001800f3e88(param_1,param_2,lVar13,auStackX_20);
  if (iVar9 == 0) {
    iVar9 = func_0x0001800f0b38(param_1,param_2,lVar13);
  }
  lVar16 = *(longlong *)(param_3 + 8);
  iVar10 = func_0x0001800f4080(param_2);
  if (((iVar10 == 1) &&
      (plVar3 = *(longlong **)
                 ((longlong)(**(int **)(lVar16 + 8) << 3) + *(longlong *)(param_2 + 0x34c8630)),
      plVar3 != (longlong *)0x0)) && ((*plVar3 == lVar1 && (plVar3[1] == 0)))) {
    bVar5 = true;
  }
  else {
    bVar5 = false;
  }
  if ((((uVar14 != 0 || bVar6) || (iVar9 == 0)) || (iVar8 != 1)) || (!bVar5)) {
    uVar15 = 0;
    if (uVar14 == 0) {
      bVar4 = false;
      uVar15 = 0;
      uVar12 = 0;
      if (!bVar6) goto LAB_1800f4cfc;
      goto LAB_1800f4d14;
    }
  }
  else {
    bVar4 = true;
    uVar15 = 1;
LAB_1800f4cfc:
    if (((*(uint *)(param_1 + 0x11b8) & 0x400) == 0) || (uVar12 = uVar15, !bVar4)) {
      uVar14 = 6;
    }
    else {
LAB_1800f4d14:
      uVar15 = uVar12;
      uVar14 = 0;
      if (iVar8 != 1) {
        uVar14 = (iVar8 >> 0x1f) + 8;
      }
      if (uVar14 == 0) {
        uVar14 = ~-(uint)bVar5 & 9;
      }
    }
  }
  lVar16 = (ulonglong)*(byte *)(lVar13 + 8) * 0x400 + param_1;
  if (((*(int *)(lVar16 + 0x91000) != 0x1ed) || (*(longlong *)(lVar16 + 0x91008) != lVar13)) ||
     (*(longlong *)(lVar16 + 0x91010) != lVar2)) goto LAB_1800f4e8b;
  *(undefined4 *)(lVar16 + 0x91054) = *(undefined4 *)(unaff_GS_OFFSET + 0x48);
  *(undefined4 *)(lVar16 + 0x91058) = 2;
  *(uint *)(lVar16 + 0x91060) = (uint)(uVar14 == 0);
  if (lVar1 != 0) {
    uVar18 = (uint)*(ushort *)(lVar1 + 8);
  }
  *(uint *)(lVar16 + 0x91064) = uVar18;
  *(int *)(lVar16 + 0x91068) = iVar8;
  *(uint *)(lVar16 + 0x9106c) = uVar14;
  *(undefined4 *)(lVar16 + 0x91070) = *(undefined4 *)(lVar13 + 0xc0);
  *(undefined4 *)(lVar16 + 0x91074) = *(undefined4 *)(lVar13 + 0xc4);
  *(undefined4 *)(lVar16 + 0x91078) = *(undefined4 *)(lVar13 + 0xbc);
  *(int *)(lVar16 + 0x9107c) = iVar11;
  if ((*(uint *)(param_1 + 0x11b8) & 0x80000) == 0) {
LAB_1800f4e09:
    uVar12 = 0x1009;
  }
  else {
    iVar11 = func_0x0001800f3e88(param_1,param_2,lVar13,0);
    uVar12 = 0x19d;
    if (iVar11 != 0) goto LAB_1800f4e09;
  }
  *(undefined4 *)(lVar16 + 0x910d8) = uVar12;
  *(undefined4 *)(lVar16 + 0x910e4) = uVar15;
  *(uint *)(lVar16 + 0x910dc) = (uint)(iVar9 != 0);
  *(undefined4 *)(lVar16 + 0x910e0) = auStackX_20[0];
  param_1 = (ulonglong)*(byte *)(lVar13 + 8) * 0x80 + param_1;
  iVar11 = 0;
  do {
    if (iVar9 == 0) {
      uVar15 = 0;
    }
    else {
      uVar15 = *(undefined4 *)(param_1 + 0xf8038 + (longlong)iVar11);
    }
    lVar13 = (longlong)iVar11;
    *(undefined4 *)(lVar16 + 0x910e8 + lVar13) = uVar15;
    if (iVar9 == 0) {
      uVar15 = 0;
    }
    else {
      uVar15 = *(undefined4 *)(param_1 + 0xf8044 + lVar13);
    }
    iVar11 = iVar11 + 4;
    *(undefined4 *)(lVar16 + 0x910f4 + lVar13) = uVar15;
  } while (iVar11 != 0xc);
LAB_1800f4e8b:
  return (-(ulonglong)(uVar14 != 0) & 0xffffffffffffff6b) + param_2 + 0x14595a9;
}

