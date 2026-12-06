
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_16F745F(void)

{
  uint *puVar1;
  ushort uVar2;
  code *pcVar3;
  byte bVar4;
  undefined1 uVar5;
  int iVar6;
  uint uVar7;
  uint unaff_EBX;
  longlong unaff_RBP;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong *puVar10;
  longlong unaff_RDI;
  uint uVar11;
  uint uVar12;
  longlong unaff_R14;
  char cVar13;
  undefined2 uVar14;
  int iVar15;
  ulonglong unaff_R15;
  
  FUN_140015510();
  cVar13 = (char)unaff_R15;
  if (*(char *)(unaff_RDI + 0x8c) != cVar13) goto LAB_1416f85be;
  if (*(int *)(unaff_RDI + 0x88) < 0x43) {
    iVar15 = *(int *)(unaff_RDI + 0x20);
    *(char *)(unaff_RBP + -0x58) = cVar13;
    FUN_140015510();
    if ((((iVar15 != 0) && (bVar4 = *(byte *)(unaff_RBP + -0x58), bVar4 != 0)) &&
        ((byte)(bVar4 - 1) < 0x14)) && (0x14 < bVar4)) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
  }
  uVar14 = (undefined2)unaff_R15;
  *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
  iVar15 = (int)unaff_R15;
  if (*(int *)(unaff_RDI + 0x20) == iVar15) {
    if (*(longlong *)(unaff_R14 + 0x110) != 0) {
      *(undefined2 *)(unaff_RBP + -0x54) = *(undefined2 *)(*(longlong *)(unaff_R14 + 0x110) + 8);
    }
    FUN_140015510();
  }
  else {
    FUN_140015510();
    uVar2 = *(ushort *)(unaff_RBP + -0x54);
    if (uVar2 == 0) {
      *(ulonglong *)(unaff_R14 + 0x110) = unaff_R15;
    }
    else if ((ushort)(uVar2 - 1) < 0x1450) {
      *(undefined8 *)(unaff_R14 + 0x110) =
           *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar2 * 8);
    }
    else {
      *(ulonglong *)(unaff_R14 + 0x110) = unaff_R15;
    }
  }
  FUN_140015510();
  iVar6 = *(int *)(unaff_RDI + 0x88);
  if (iVar6 < 0x1a) {
    *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
  }
  if (iVar6 < 0x43) {
    *(char *)(unaff_RBP + -0x54) = cVar13;
    FUN_140015510();
  }
  FUN_140015510();
  FUN_140015510();
  *(char *)(unaff_RBP + -0x58) = cVar13;
  if (*(int *)(unaff_RDI + 0x20) == iVar15) {
    if (*(longlong *)(unaff_R14 + 0x120) != 0) {
      *(undefined1 *)(unaff_RBP + -0x58) = *(undefined1 *)(*(longlong *)(unaff_R14 + 0x120) + 8);
    }
    FUN_140015510();
  }
  else {
    FUN_140015510();
    bVar4 = *(byte *)(unaff_RBP + -0x58);
    if (bVar4 == 0) {
      *(ulonglong *)(unaff_R14 + 0x120) = unaff_R15;
    }
    else if ((byte)(bVar4 - 1) < 0x78) {
      if (0x78 < (ulonglong)bVar4) {
        FUN_140584f70();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      *(undefined8 *)(unaff_R14 + 0x120) =
           *(undefined8 *)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar4 * 8);
    }
    else {
      *(ulonglong *)(unaff_R14 + 0x120) = unaff_R15;
    }
  }
  FUN_140015510();
  *(char *)(unaff_RBP + -0x58) = cVar13;
  uVar8 = unaff_R15;
  if (*(int *)(unaff_RDI + 0x20) == iVar15) {
    if (*(longlong *)(unaff_R14 + 0x130) != 0) {
      *(undefined1 *)(unaff_RBP + -0x58) = *(undefined1 *)(*(longlong *)(unaff_R14 + 0x130) + 8);
    }
    FUN_140015510();
  }
  else {
    FUN_140015510();
    bVar4 = *(byte *)(unaff_RBP + -0x58);
    if (bVar4 == 0) {
      *(ulonglong *)(unaff_R14 + 0x130) = unaff_R15;
    }
    else if ((byte)(bVar4 - 1) < 0x78) {
      if (0x78 < (ulonglong)bVar4) {
        FUN_140584f70();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      *(undefined8 *)(unaff_R14 + 0x130) =
           *(undefined8 *)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar4 * 8);
    }
    else {
      *(ulonglong *)(unaff_R14 + 0x130) = unaff_R15;
    }
  }
  do {
    FUN_140015510();
    uVar8 = uVar8 + 1;
    uVar9 = unaff_R15;
  } while (uVar8 < 0x97);
  do {
    FUN_140015510();
    uVar9 = uVar9 + 1;
    uVar8 = unaff_R15;
  } while (uVar9 < 0x97);
  do {
    FUN_140015510();
    uVar8 = uVar8 + 1;
  } while (uVar8 < 0x97);
  iVar6 = *(int *)(unaff_RDI + 0x88);
  if (iVar6 < 0x43) {
    iVar6 = *(int *)(unaff_RDI + 0x20);
    *(char *)(unaff_RBP + -0x58) = cVar13;
    FUN_140015510();
    if (((iVar6 != 0) && (bVar4 = *(byte *)(unaff_RBP + -0x58), bVar4 != 0)) &&
       (((byte)(bVar4 - 1) < 10 && (10 < bVar4)))) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    *(char *)(unaff_RBP + -0x54) = cVar13;
    FUN_140015510();
    *(char *)(unaff_RBP + -0x54) = cVar13;
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
  }
  if (iVar6 < 0x8e) {
    FUN_140015510();
    *(uint *)(unaff_R14 + 0x300) = (uint)*(ushort *)(unaff_RBP + -0x54);
  }
  else {
    FUN_140015510();
  }
  uVar8 = unaff_R15;
  if (*(int *)(unaff_RDI + 0x88) < 0x29) {
    *(char *)(unaff_RBP + -0x58) = cVar13;
    FUN_140015510();
    uVar5 = *(undefined1 *)(unaff_RBP + -0x58);
    *(undefined1 *)(unaff_R14 + 0x304) = uVar5;
    *(undefined1 *)(unaff_R14 + 0x305) = uVar5;
    *(undefined1 *)(unaff_R14 + 0x306) = uVar5;
    *(undefined1 *)(unaff_R14 + 0x307) = uVar5;
    *(undefined1 *)(unaff_R14 + 0x308) = uVar5;
  }
  else {
    do {
      FUN_140015510();
      uVar8 = uVar8 + 1;
    } while (uVar8 < 5);
  }
  if (*(int *)(unaff_RDI + 0x88) < 0x5c) {
    *(char *)(unaff_RBP + -0x58) = cVar13;
    *(char *)(unaff_RBP + -0x50) = cVar13;
    *(char *)(unaff_RBP + -0x54) = cVar13;
    FUN_140015510();
    FUN_140015510();
    FUN_140015510();
    uVar12 = *(uint *)(unaff_R14 + 800) & 0xfffffbff;
    if (*(char *)(unaff_RBP + -0x58) != cVar13) {
      uVar12 = *(uint *)(unaff_R14 + 800) | 0x400;
    }
    uVar7 = uVar12 & 0xfffff7ff;
    if (*(char *)(unaff_RBP + -0x50) != cVar13) {
      uVar7 = uVar12 | 0x800;
    }
    if (*(char *)(unaff_RBP + -0x54) == cVar13) {
      uVar7 = uVar7 & 0xffffefff;
    }
    else {
      uVar7 = uVar7 | 0x1000;
    }
    *(uint *)(unaff_R14 + 800) = uVar7;
  }
  FUN_140015510();
  FUN_140015510();
  puVar1 = (uint *)(unaff_R14 + 800);
  if (*(int *)(unaff_RDI + 0x88) < 0x80) {
    if (*(int *)(unaff_RDI + 0x88) < 0x5c) {
      *(char *)(unaff_RBP + -0x54) = cVar13;
      FUN_140015510();
      bVar4 = *(byte *)(unaff_RBP + -0x54);
      uVar12 = *puVar1 | 1;
      if ((bVar4 & 1) == 0) {
        uVar12 = *puVar1 & 0xfffffffe;
      }
      uVar7 = uVar12 | unaff_EBX;
      if ((bVar4 & (byte)unaff_EBX) == 0) {
        uVar7 = uVar12 & 0xfffffffd;
      }
      uVar12 = uVar7 | 4;
      if ((bVar4 & 4) == 0) {
        uVar12 = uVar7 & 0xfffffffb;
      }
      uVar7 = uVar12 | 8;
      if ((bVar4 & 8) == 0) {
        uVar7 = uVar12 & 0xfffffff7;
      }
      uVar12 = uVar7 | 0x10;
      if ((bVar4 & 0x10) == 0) {
        uVar12 = uVar7 & 0xffffffef;
      }
      uVar7 = uVar12 | 0x20;
      if ((bVar4 & 0x20) == 0) {
        uVar7 = uVar12 & 0xffffffdf;
      }
      uVar12 = uVar7 | 0x40;
      if ((bVar4 & 0x40) == 0) {
        uVar12 = uVar7 & 0xffffffbf;
      }
      if ((char)bVar4 < '\0') {
        uVar12 = uVar12 | 0x80;
      }
      else {
        uVar12 = uVar12 & 0xffffff7f;
      }
      *puVar1 = uVar12;
    }
    else {
      FUN_140015510();
      uVar2 = *(ushort *)(unaff_RBP + -0x54);
      bVar4 = (byte)uVar2;
      uVar12 = *puVar1 | 1;
      if ((uVar2 & 1) == 0) {
        uVar12 = *puVar1 & 0xfffffffe;
      }
      uVar7 = uVar12 | unaff_EBX;
      if ((bVar4 >> 1 & 1) == 0) {
        uVar7 = uVar12 & 0xfffffffd;
      }
      uVar12 = uVar7 | 4;
      if ((bVar4 >> 2 & 1) == 0) {
        uVar12 = uVar7 & 0xfffffffb;
      }
      uVar7 = uVar12 | 8;
      if ((bVar4 >> 3 & 1) == 0) {
        uVar7 = uVar12 & 0xfffffff7;
      }
      uVar12 = uVar7 | 0x10;
      if ((bVar4 >> 4 & 1) == 0) {
        uVar12 = uVar7 & 0xffffffef;
      }
      uVar7 = uVar12 | 0x20;
      if ((bVar4 >> 5 & 1) == 0) {
        uVar7 = uVar12 & 0xffffffdf;
      }
      uVar12 = uVar7 | 0x40;
      if ((bVar4 >> 6 & 1) == 0) {
        uVar12 = uVar7 & 0xffffffbf;
      }
      uVar7 = uVar12 | 0x80;
      if (-1 < (char)bVar4) {
        uVar7 = uVar12 & 0xffffff7f;
      }
      uVar12 = uVar7 | 0x100;
      if ((uVar2 >> 8 & 1) == 0) {
        uVar12 = uVar7 & 0xfffffeff;
      }
      uVar7 = uVar12 | 0x200;
      if ((uVar2 >> 9 & 1) == 0) {
        uVar7 = uVar12 & 0xfffffdff;
      }
      uVar12 = uVar7 | 0x400;
      if ((uVar2 >> 10 & 1) == 0) {
        uVar12 = uVar7 & 0xfffffbff;
      }
      uVar7 = uVar12 | 0x800;
      if ((uVar2 >> 0xb & 1) == 0) {
        uVar7 = uVar12 & 0xfffff7ff;
      }
      uVar12 = uVar7;
      if ((uVar2 >> 0xc & 1) == 0) {
        uVar12 = uVar7 & 0xffffefff;
      }
      uVar11 = uVar7 | 0x1000;
      if ((uVar2 >> 0xc & 1) == 0) {
        uVar11 = uVar7 & 0xffffefff;
      }
      uVar11 = (uVar12 ^ uVar2) & 0x6000 ^ uVar11;
      uVar12 = uVar11 | 0x8000;
      if ((uVar2 & 0x8000) == 0) {
        uVar12 = uVar11 & 0xffff7fff;
      }
      *puVar1 = uVar12;
    }
  }
  else {
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
    if (iVar6 < 0x9c) {
      *(uint *)(unaff_R14 + 800) = *(uint *)(unaff_R14 + 800) & 0xfffbffff;
      iVar6 = *(int *)(unaff_RDI + 0x88);
    }
    if (iVar6 < 0xa6) {
      *(uint *)(unaff_R14 + 800) = *(uint *)(unaff_R14 + 800) & 0xfe0fffff;
      iVar6 = *(int *)(unaff_RDI + 0x88);
    }
    if (iVar6 < 0xb1) {
      *(uint *)(unaff_R14 + 800) = *(uint *)(unaff_R14 + 800) & 0xfdffffff;
      iVar6 = *(int *)(unaff_RDI + 0x88);
    }
    if (iVar6 < 0xb7) {
      *(uint *)(unaff_R14 + 800) = *(uint *)(unaff_R14 + 800) & 0xfbffffff;
    }
  }
  iVar6 = *(int *)(unaff_RDI + 0x88);
  if (10 < iVar6) {
    FUN_140015510();
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
  }
  if (0xf < iVar6) {
    *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
    if (*(int *)(unaff_RDI + 0x20) == iVar15) {
      if (*(longlong *)(unaff_R14 + 0x310) != 0) {
        *(undefined2 *)(unaff_RBP + -0x54) = *(undefined2 *)(*(longlong *)(unaff_R14 + 0x310) + 8);
      }
      FUN_140015510();
    }
    else {
      FUN_140015510();
      uVar2 = *(ushort *)(unaff_RBP + -0x54);
      if (uVar2 == 0) {
        *(ulonglong *)(unaff_R14 + 0x310) = unaff_R15;
      }
      else if ((ushort)(uVar2 - 1) < 0x1450) {
        *(undefined8 *)(unaff_R14 + 0x310) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar2 * 8);
      }
      else {
        *(ulonglong *)(unaff_R14 + 0x310) = unaff_R15;
      }
    }
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
  }
  if (0x33 < iVar6) {
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
  }
  if (0x11 < iVar6) {
    FUN_140015510();
    FUN_140015510();
    FUN_140015510();
    FUN_140015510();
    FUN_140015510();
    FUN_140015510();
    if (*(int *)(unaff_RDI + 0x88) < 0x14) {
      FUN_140015510();
      FUN_140015510();
      *(ushort *)(unaff_R14 + 0x34) = (ushort)*(byte *)(unaff_RBP + -0x54);
      *(ushort *)(unaff_R14 + 0x36) = (ushort)*(byte *)(unaff_RBP + -0x50);
    }
    else {
      FUN_140015510();
      FUN_140015510();
    }
    FUN_140015510();
    uVar8 = unaff_R15;
    do {
      FUN_140015510();
      uVar8 = uVar8 + 1;
    } while (uVar8 < 5);
    *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
    if (*(int *)(unaff_RDI + 0x20) == iVar15) {
      if (*(longlong *)(unaff_R14 + 0x40) != 0) {
        *(undefined2 *)(unaff_RBP + -0x54) = *(undefined2 *)(*(longlong *)(unaff_R14 + 0x40) + 8);
      }
      FUN_140015510();
    }
    else {
      FUN_140015510();
      uVar2 = *(ushort *)(unaff_RBP + -0x54);
      if (uVar2 == 0) {
        *(ulonglong *)(unaff_R14 + 0x40) = unaff_R15;
      }
      else if ((ushort)(uVar2 - 1) < 0x1450) {
        *(undefined8 *)(unaff_R14 + 0x40) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar2 * 8);
      }
      else {
        *(ulonglong *)(unaff_R14 + 0x40) = unaff_R15;
      }
    }
    *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
    if (*(int *)(unaff_RDI + 0x20) == iVar15) {
      if (*(longlong *)(unaff_R14 + 0x48) != 0) {
        *(undefined2 *)(unaff_RBP + -0x54) = *(undefined2 *)(*(longlong *)(unaff_R14 + 0x48) + 8);
      }
      FUN_140015510();
    }
    else {
      FUN_140015510();
      uVar2 = *(ushort *)(unaff_RBP + -0x54);
      if (uVar2 == 0) {
        *(ulonglong *)(unaff_R14 + 0x48) = unaff_R15;
      }
      else if ((ushort)(uVar2 - 1) < 0x1450) {
        *(undefined8 *)(unaff_R14 + 0x48) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar2 * 8);
      }
      else {
        *(ulonglong *)(unaff_R14 + 0x48) = unaff_R15;
      }
    }
    *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
    if (*(int *)(unaff_RDI + 0x20) == iVar15) {
      if (*(longlong *)(unaff_R14 + 0x50) != 0) {
        *(undefined2 *)(unaff_RBP + -0x54) = *(undefined2 *)(*(longlong *)(unaff_R14 + 0x50) + 8);
      }
      FUN_140015510();
    }
    else {
      FUN_140015510();
      uVar2 = *(ushort *)(unaff_RBP + -0x54);
      if (uVar2 == 0) {
        *(ulonglong *)(unaff_R14 + 0x50) = unaff_R15;
      }
      else if ((ushort)(uVar2 - 1) < 0x1450) {
        *(undefined8 *)(unaff_R14 + 0x50) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar2 * 8);
      }
      else {
        *(ulonglong *)(unaff_R14 + 0x50) = unaff_R15;
      }
    }
    if (0x72 < *(int *)(unaff_RDI + 0x88)) {
      FUN_140015510();
      FUN_140015510();
    }
    FUN_140015510();
    if (*(int *)(unaff_RDI + 0x88) < 0x43) {
      *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
      FUN_140015510();
      *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
      FUN_140015510();
    }
    FUN_140015510();
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
    if (iVar6 < 0x43) {
      *(char *)(unaff_RBP + -0x54) = cVar13;
      FUN_140015510();
      *(char *)(unaff_RBP + -0x54) = cVar13;
      FUN_140015510();
      iVar6 = *(int *)(unaff_RDI + 0x88);
    }
    if (iVar6 < 0x6b) {
      uVar5 = FUN_1405937f0();
      *(undefined1 *)(unaff_R14 + 0x60) = uVar5;
    }
    else {
      FUN_140015510();
    }
    if (*(int *)(unaff_RDI + 0x88) < 0x4a) {
      *(char *)(unaff_RBP + -0x54) = cVar13;
      FUN_140015510();
    }
    FUN_140015510();
    FUN_140015510();
    if (*(int *)(unaff_RDI + 0x88) < 0x4a) {
      *(char *)(unaff_RBP + -0x54) = cVar13;
      FUN_140015510();
      *(char *)(unaff_RBP + -0x54) = cVar13;
      FUN_140015510();
    }
    FUN_140015510();
    FUN_140015510();
    if (999 < (ushort)(*(short *)(unaff_R14 + 8) - 1U)) {
      *(undefined4 *)(unaff_R14 + 0x6c) = *(undefined4 *)(unaff_R14 + 0x68);
    }
    *(char *)(unaff_RBP + -0x58) = cVar13;
    if (*(int *)(unaff_RDI + 0x20) == iVar15) {
      if (*(longlong *)(unaff_R14 + 0x78) != 0) {
        *(undefined1 *)(unaff_RBP + -0x58) = *(undefined1 *)(*(longlong *)(unaff_R14 + 0x78) + 8);
      }
      FUN_140015510();
    }
    else {
      FUN_140015510();
      bVar4 = *(byte *)(unaff_RBP + -0x58);
      if (bVar4 == 0) {
        *(ulonglong *)(unaff_R14 + 0x78) = unaff_R15;
      }
      else if ((byte)(bVar4 - 1) < 0x28) {
        if (0x28 < (ulonglong)bVar4) {
          FUN_140584f70();
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        *(undefined8 *)(unaff_R14 + 0x78) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x574148 + (ulonglong)bVar4 * 8);
      }
      else {
        *(ulonglong *)(unaff_R14 + 0x78) = unaff_R15;
      }
    }
    FUN_140015510();
    FUN_140015510();
    FUN_140015510();
    FUN_140015510();
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
    if (iVar6 < 0x43) {
      FUN_140015510();
      iVar6 = *(int *)(unaff_RDI + 0x88);
    }
  }
  if (0x1f < iVar6) {
    *(undefined1 *)(unaff_RBP + -0x58) = 1;
    if (*(int *)(unaff_RDI + 0x20) == iVar15) {
      *(undefined1 *)(unaff_RBP + -0x54) = *(undefined1 *)(unaff_R14 + 0x324);
      FUN_140015510();
      FUN_140015510();
    }
    else {
      *(char *)(unaff_RBP + -0x54) = cVar13;
      FUN_140015510();
      if (*(char *)(unaff_RBP + -0x58) == '\x01') {
        FUN_140015510();
        uVar5 = *(undefined1 *)(unaff_RBP + -0x54);
      }
      else {
        *(ulonglong *)(unaff_RBP + -0x48) = unaff_R15;
        FUN_140015510();
        uVar5 = *(undefined1 *)(unaff_RBP + -0x48);
      }
      *(undefined1 *)(unaff_R14 + 0x324) = uVar5;
    }
  }
  iVar6 = *(int *)(unaff_RDI + 0x88);
  if (0x23 < iVar6) {
    uVar8 = unaff_R15 & 0xffffffff;
    puVar10 = (ulonglong *)(unaff_R14 + 0x88);
    do {
      *(undefined2 *)(unaff_RBP + -0x54) = uVar14;
      if (*(int *)(unaff_RDI + 0x20) == iVar15) {
        if (*puVar10 != 0) {
          *(undefined2 *)(unaff_RBP + -0x54) = *(undefined2 *)(*puVar10 + 8);
        }
        FUN_140015510();
      }
      else {
        FUN_140015510();
        uVar2 = *(ushort *)(unaff_RBP + -0x54);
        if (uVar2 == 0) {
          *puVar10 = unaff_R15;
        }
        else if ((ushort)(uVar2 - 1) < 300) {
          if (300 < (ulonglong)uVar2) {
            FUN_140584f70();
            pcVar3 = (code *)swi(3);
            (*pcVar3)();
            return;
          }
          *puVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x57a4d0 + (ulonglong)uVar2 * 8);
        }
        else {
          *puVar10 = unaff_R15;
        }
      }
      uVar12 = (int)uVar8 + 1;
      uVar8 = (ulonglong)uVar12;
      puVar10 = puVar10 + 1;
    } while (uVar12 < 3);
    iVar6 = *(int *)(unaff_RDI + 0x88);
  }
  if (0x4c < iVar6) {
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
  }
  if (0x4d < iVar6) {
    FUN_140015510();
    uVar8 = unaff_R15;
    if (*(int *)(unaff_RDI + 0x88) < 0x71) {
      *(char *)(unaff_RBP + -0x54) = cVar13;
      FUN_140015510();
      *(uint *)(unaff_RBP + -0x48) = unaff_EBX;
      *(undefined4 *)(unaff_RBP + -0x44) = 10;
      uVar12 = (uint)((ulonglong)*(undefined8 *)(unaff_RBP + -0x48) >> 0x20);
      if (uVar12 != unaff_EBX) {
        do {
          if ((*(byte *)(unaff_RBP + -0x54) & '\x01' << ((char)unaff_EBX - 2U & 0x1f)) != 0) {
            if (9 < (byte)((char)unaff_EBX - 1U)) goto LAB_1416f8497;
            uVar8 = (ulonglong)(unaff_EBX & 0xff);
            if (10 < uVar8) {
              FUN_140584f70();
              pcVar3 = (code *)swi(3);
              (*pcVar3)();
              return;
            }
            goto LAB_1416f8483;
          }
          unaff_EBX = unaff_EBX + 1;
        } while (unaff_EBX != uVar12);
      }
    }
    else {
      *(char *)(unaff_RBP + -0x58) = cVar13;
      if (*(int *)(unaff_RDI + 0x20) == iVar15) {
        if (*(longlong *)(unaff_R14 + 0x328) != 0) {
          *(undefined1 *)(unaff_RBP + -0x58) = *(undefined1 *)(*(longlong *)(unaff_R14 + 0x328) + 8)
          ;
        }
        FUN_140015510();
      }
      else {
        FUN_140015510();
        bVar4 = *(byte *)(unaff_RBP + -0x58);
        if (bVar4 == 0) {
          *(ulonglong *)(unaff_R14 + 0x328) = unaff_R15;
        }
        else {
          if ((byte)(bVar4 - 1) < 10) {
            uVar8 = (ulonglong)bVar4;
            if (10 < uVar8) {
              FUN_140584f70();
              pcVar3 = (code *)swi(3);
              (*pcVar3)();
              return;
            }
LAB_1416f8483:
            uVar8 = *(ulonglong *)(_DAT_142e98bc8 + 0x546d08 + uVar8 * 8);
          }
LAB_1416f8497:
          *(ulonglong *)(unaff_R14 + 0x328) = uVar8;
        }
      }
    }
  }
  iVar6 = *(int *)(unaff_RDI + 0x88);
  if (0x4e < iVar6) {
    FUN_140015510();
    FUN_140015510();
    iVar6 = *(int *)(unaff_RDI + 0x88);
    if (iVar6 < 0xab) {
      *(undefined2 *)(unaff_R14 + 0xa5) = 0x23;
      iVar6 = *(int *)(unaff_RDI + 0x88);
    }
  }
  if (iVar6 < 0x85) {
LAB_1416f8581:
    *(ulonglong *)(unaff_R14 + 0x330) = unaff_R15;
  }
  else {
    *(char *)(unaff_RBP + -0x58) = cVar13;
    if (*(int *)(unaff_RDI + 0x20) == iVar15) {
      if (*(longlong *)(unaff_R14 + 0x330) != 0) {
        *(undefined1 *)(unaff_RBP + -0x58) = *(undefined1 *)(*(longlong *)(unaff_R14 + 0x330) + 8);
      }
      FUN_140015510();
    }
    else {
      FUN_140015510();
      bVar4 = *(byte *)(unaff_RBP + -0x58);
      if (bVar4 == 0) goto LAB_1416f8581;
      if ((byte)(bVar4 - 1) < 0xfa) {
        if (0xfa < (ulonglong)bVar4) {
          FUN_140584f70();
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        *(undefined8 *)(unaff_R14 + 0x330) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x589e98 + (ulonglong)bVar4 * 8);
      }
      else {
        *(ulonglong *)(unaff_R14 + 0x330) = unaff_R15;
      }
    }
  }
  if (*(int *)(unaff_RDI + 0x88) - 0x88U < 5) {
    do {
      FUN_140015510();
      unaff_R15 = unaff_R15 + 1;
    } while (unaff_R15 < 0x1a);
  }
LAB_1416f85be:
  *(undefined4 *)(unaff_R14 + 0x374) = 0xffffffff;
  FUN_1412286e0(*(ulonglong *)(unaff_RBP + -0x20) ^ (ulonglong)&stack0x00000000);
  return;
}

