
/* WARNING: Removing unreachable block (ram,0x000141b8f108) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b8e720(ushort param_1,undefined1 param_2)

{
  byte bVar1;
  ushort uVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  ulonglong uVar6;
  code *pcVar7;
  int iVar8;
  bool bVar9;
  longlong lVar10;
  char cVar11;
  int iVar12;
  int iVar13;
  ulonglong uVar14;
  undefined8 uVar15;
  longlong *plVar16;
  longlong *plVar17;
  undefined8 *puVar18;
  undefined2 uVar19;
  longlong lVar20;
  longlong lVar21;
  longlong lVar22;
  ulonglong uVar23;
  short sVar24;
  uint uVar25;
  ushort *puVar26;
  undefined1 *puVar27;
  ulonglong uVar28;
  ulonglong uVar29;
  int iVar30;
  longlong *plVar31;
  longlong lVar32;
  uint in_stack_ffffffffffffff98;
  
  if ((ushort)(param_1 - 1) < 0x4b0) {
    if (0x4b0 < (ulonglong)param_1) {
      FUN_140584f70();
      pcVar7 = (code *)swi(3);
      (*pcVar7)();
      return;
    }
    plVar31 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)param_1 * 8);
  }
  else {
    plVar31 = (longlong *)0x0;
  }
  iVar30 = param_1 - 0x1f5;
  if (plVar31 == (longlong *)0x0) {
    return;
  }
  cVar11 = (**(code **)(*plVar31 + 0x48))(plVar31);
  lVar10 = _DAT_142e98bc8;
  if (cVar11 == '\0') {
    return;
  }
  uVar14 = 0;
  lVar32 = _DAT_142e98bc8 + 0x1ed4e0;
  *(undefined8 *)(_DAT_142e98bc8 + 0x1ed580) = 0;
  *(undefined2 *)(lVar10 + 0x1ed588) = 0;
  *(undefined8 *)(lVar10 + 0x1ed560) = 0;
  *(undefined2 *)(lVar10 + 0x1ed568) = 0;
  do {
    *(undefined1 *)(uVar14 + 0x99e + lVar32) = 0;
    iVar12 = (int)uVar14;
    if (iVar12 + 1U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 1U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 2U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 2U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 3U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 3U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 4U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 4U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 5U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 5U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 6U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 6U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 7U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 7U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 8U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 8U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 9U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 9U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 10U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 10U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0xbU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0xbU) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0xcU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0xcU) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0xdU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0xdU) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0xeU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0xeU) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0xfU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0xfU) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0x10U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0x10U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0x11U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0x11U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0x12U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0x12U) + 0x99e + lVar32) = 0;
    }
    if (iVar12 + 0x13U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar12 + 0x13U) + 0x99e + lVar32) = 0;
    }
    uVar14 = (ulonglong)(iVar12 + 0x14U);
  } while (iVar12 + 0x14U < 0x14);
  bVar9 = false;
  if (plVar31[2] == 0) goto LAB_141b8ef82;
  cVar11 = FUN_141bcbaa0(_DAT_142ea65b8,iVar30,0x2ee,1);
  if ((cVar11 != '\0') || (cVar11 = FUN_141bcbaa0(_DAT_142ea65b8,iVar30,0x2f3,1), cVar11 != '\0')) {
    uVar15 = FUN_14171cec0(&DAT_142c64650,0x30e9d);
    in_stack_ffffffffffffff98 = 0x7fffffff;
    iVar12 = FUN_140016710(uVar15,0x4d0,0x4ac,0,0x7fffffff,0);
    if (iVar12 == 0) {
      return;
    }
    bVar9 = true;
  }
  cVar11 = FUN_141bcbaa0(_DAT_142ea65b8,iVar30,0x29e,1);
  if ((cVar11 != '\0') || (cVar11 = FUN_141bcbaa0(_DAT_142ea65b8,iVar30,0x3ac,1), cVar11 != '\0')) {
    uVar15 = FUN_14171cec0(&DAT_142c64650,0x30e9e);
    in_stack_ffffffffffffff98 = 0x7fffffff;
    iVar12 = FUN_140016710(uVar15,0x4d0,0x4ac,0,0x7fffffff,0);
    if (iVar12 == 0) {
      return;
    }
  }
  cVar11 = FUN_141bcbaa0(_DAT_142ea65b8,iVar30,5);
  if (cVar11 != '\0') {
    iVar12 = 0;
    do {
      iVar13 = FUN_141bcbc50(_DAT_142ea65b8,iVar30,iVar12 == 0);
      if (0 < iVar13) {
        iVar8 = (iVar13 / 10) * 10;
        if (iVar13 != iVar8) {
          iVar13 = iVar8 + 10;
        }
        FUN_141720240(&DAT_142c64650);
        lVar22 = _DAT_142c643a0;
        lVar32 = _DAT_142c0a268;
        lVar20 = _DAT_142c0a268;
        if (iVar12 == 0) {
          if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
             (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
            lVar20 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x8c2;
LAB_141b8eb01:
            lVar20 = (ulonglong)
                     *(uint *)(lVar20 + _DAT_142c643a0 + (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)
                              ) + _DAT_142c643a0 + (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
          }
        }
        else if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
                (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar20 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x8c3;
          goto LAB_141b8eb01;
        }
        puVar27 = (undefined1 *)0x142c65d98;
        for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
          *puVar27 = 0;
          puVar27 = puVar27 + 1;
        }
        if (lVar20 != 0) {
          FUN_140014c70();
          FUN_140014c70();
          FUN_140014510();
          lVar32 = _DAT_142c0a268;
          lVar22 = _DAT_142c643a0;
        }
        if (iVar12 == 0) {
          if (((*(char *)(lVar22 + 0xc) == '\x01') && (lVar22 != 0)) &&
             (*(char *)(lVar22 + 0x14) == '\0')) {
            lVar32 = (ulonglong)*(ushort *)(lVar22 + 10) * 0x7e8;
LAB_141b8eb9b:
            lVar32 = (ulonglong)*(uint *)(lVar32 + lVar22 + (ulonglong)*(uint *)(lVar22 + 0x10)) +
                     lVar22 + (ulonglong)*(uint *)(lVar22 + 0x10);
          }
        }
        else if (((*(char *)(lVar22 + 0xc) == '\x01') && (lVar22 != 0)) &&
                (*(char *)(lVar22 + 0x14) == '\0')) {
          lVar32 = (ulonglong)*(ushort *)(lVar22 + 10) * 0x7e9;
          goto LAB_141b8eb9b;
        }
        puVar27 = (undefined1 *)0x142c65f98;
        for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
          *puVar27 = 0;
          puVar27 = puVar27 + 1;
        }
        if (lVar32 != 0) {
          FUN_140014c70();
          FUN_140014c70();
          FUN_140014510();
        }
        _DAT_142c65d70 = iVar13;
        uVar15 = FUN_14171cec0(&DAT_142c64650,0x30ecc);
        in_stack_ffffffffffffff98 = 0x7fffffff;
        iVar13 = FUN_140016710(uVar15,0x4d0,0x4ac,0,0x7fffffff,0);
        if (iVar13 == 0) {
          return;
        }
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 < 2);
  }
  if (!bVar9) {
    if ((int)plVar31[0x14] == 0) {
      if (((*(int *)((longlong)plVar31 + 0xa4) == 0) && ((int)plVar31[0x15] == 0)) &&
         (*(int *)((longlong)plVar31 + 0xac) == 0)) {
        if (((((int)plVar31[0x16] == 0) && (*(int *)((longlong)plVar31 + 0xb4) == 0)) &&
            (((int)plVar31[0x17] == 0 &&
             ((((*(int *)((longlong)plVar31 + 0xbc) == 0 && ((int)plVar31[0x18] == 0)) &&
               (*(int *)((longlong)plVar31 + 0xc4) == 0)) &&
              (((int)plVar31[0x19] == 0 && (*(int *)((longlong)plVar31 + 0xcc) == 0)))))))) &&
           ((int)plVar31[0x1a] == 0)) goto LAB_141b8ed06;
        uVar15 = 0x30ed0;
      }
      else {
        uVar15 = 0x30ed2;
      }
    }
    else {
      uVar15 = 0x30ed1;
    }
    uVar15 = FUN_14171cec0(&DAT_142c64650,uVar15);
    in_stack_ffffffffffffff98 = 0x7fffffff;
    iVar30 = FUN_140016710(uVar15,0x4d0,0x4ac,0,0x7fffffff,0);
    if (iVar30 == 0) {
      return;
    }
  }
LAB_141b8ed06:
  plVar3 = (longlong *)plVar31[2];
  if ((plVar3 == (longlong *)0x0) ||
     (cVar11 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar11 == '\0')) {
    sVar24 = 0;
  }
  else {
    sVar24 = (short)plVar3[1];
  }
  lVar32 = plVar31[2];
  uVar25 = 0;
  bVar9 = true;
  bVar1 = *(byte *)(lVar32 + 0x58);
  if ((ulonglong)bVar1 != 0) {
    lVar22 = 0;
    puVar26 = (ushort *)(lVar32 + 0x4a);
    do {
      if (*(char *)(lVar32 + 0xc) != '\0') {
        if (*(short *)(lVar32 + 0x4a) == 0) {
          FUN_1416f2a80(lVar32);
        }
        if ((uVar25 < 7) && (uVar2 = *puVar26, (ushort)(uVar2 - 1) < 0x4b0)) {
          if (0x4b0 < (ulonglong)uVar2) {
            FUN_140584f70();
            pcVar7 = (code *)swi(3);
            (*pcVar7)();
            return;
          }
          plVar3 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar2 * 8);
          if ((((plVar3 != (longlong *)0x0) &&
               (cVar11 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar11 != '\0')) &&
              (plVar3 = (longlong *)plVar3[4], plVar3 != (longlong *)0x0)) &&
             ((cVar11 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar11 != '\0' && (plVar31 == plVar3)
              ))) {
            bVar9 = false;
            goto LAB_141b8ede8;
          }
        }
      }
      uVar25 = uVar25 + 1;
      lVar22 = lVar22 + 1;
      puVar26 = puVar26 + 1;
    } while (lVar22 < (longlong)(ulonglong)bVar1);
    bVar9 = true;
  }
LAB_141b8ede8:
  puVar18 = *(undefined8 **)(_DAT_142e9a920 + 0x10);
  if (puVar18 != (undefined8 *)0x0) {
    puVar4 = (undefined8 *)puVar18[1];
    for (puVar18 = (undefined8 *)*puVar18; puVar18 != puVar4; puVar18 = puVar18 + 1) {
      plVar3 = *(longlong **)*puVar18;
      if (((plVar3 != (longlong *)0x0) &&
          (cVar11 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar11 != '\0')) &&
         (((char)plVar3[9] != '\0' && (*(char *)((longlong)plVar3 + 0x61) == '\0')))) {
        bVar1 = *(byte *)(plVar3 + 0xb);
        uVar25 = 0;
        if ((ulonglong)bVar1 != 0) {
          puVar26 = (ushort *)((longlong)plVar3 + 0x4a);
          lVar32 = 0;
          do {
            if (*(char *)((longlong)plVar3 + 0xc) != '\0') {
              if (*(short *)((longlong)plVar3 + 0x4a) == 0) {
                FUN_1416f2a80(plVar3);
              }
              if ((uVar25 < 7) && (uVar2 = *puVar26, (ushort)(uVar2 - 1) < 0x4b0)) {
                if (0x4b0 < (ulonglong)uVar2) {
                  FUN_140584f70();
                  pcVar7 = (code *)swi(3);
                  (*pcVar7)();
                  return;
                }
                plVar5 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar2 * 8);
                if ((plVar5 != (longlong *)0x0) &&
                   (cVar11 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar11 != '\0')) {
                  plVar17 = (longlong *)plVar5[0x1b];
                  plVar16 = (longlong *)*plVar17;
                  if (plVar16 != plVar17) {
                    do {
                      if (*(ushort *)(plVar16 + 2) == param_1) break;
                      plVar16 = (longlong *)*plVar16;
                    } while (plVar16 != plVar17);
                    if (plVar16 == plVar17) goto LAB_141b8ef07;
LAB_141b8efdb:
                    uVar15 = FUN_14171cec0(&DAT_142c64650,0x30ece);
                    in_stack_ffffffffffffff98 = 0x7fffffff;
                    iVar30 = FUN_140016710(uVar15,0x4d0,0x4ac,0,0x7fffffff,0);
                    if (iVar30 == 0) {
                      return;
                    }
                    goto LAB_141b8ef6a;
                  }
LAB_141b8ef07:
                  if (bVar9) {
                    plVar5 = (longlong *)plVar5[0x1d];
                    plVar17 = (longlong *)*plVar5;
                    if (plVar17 != plVar5) {
                      do {
                        if ((short)plVar17[2] == sVar24) break;
                        plVar17 = (longlong *)*plVar17;
                      } while (plVar17 != plVar5);
                      if (plVar17 != plVar5) goto LAB_141b8efdb;
                    }
                  }
                }
              }
            }
            uVar25 = uVar25 + 1;
            lVar32 = lVar32 + 1;
            puVar26 = puVar26 + 1;
          } while (lVar32 < (longlong)(ulonglong)bVar1);
        }
      }
    }
  }
LAB_141b8ef6a:
  if (*(char *)(plVar31[2] + 0x60) == '\0') {
    *(undefined1 *)(plVar31[2] + 0x60) = 1;
  }
LAB_141b8ef82:
  if ((char)plVar31[0x1f] == '\0') {
    *(undefined1 *)(plVar31 + 0x1f) = 1;
  }
  lVar32 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
  if ((((lVar32 == 0) || (*(longlong **)(lVar32 + 0x10) == (longlong *)0x0)) ||
      (cVar11 = (**(code **)(**(longlong **)(lVar32 + 0x10) + 0x48))(), cVar11 == '\0')) ||
     (*(char *)(*(longlong *)(lVar32 + 0x10) + 8) != '\x03')) {
    iVar30 = 0;
  }
  else {
    iVar30 = 1;
  }
  uVar14 = 0;
  cVar11 = (**(code **)(*plVar31 + 0x48))(plVar31);
  uVar19 = 0;
  if (cVar11 != '\0') {
    uVar19 = (undefined2)plVar31[1];
  }
  FUN_141b8aad0(uVar19,param_2);
  if ((*(char *)(lVar10 + 0x1ed581) == '\0') && (*(short *)(_DAT_142e9a920 + 0x8c) == 0)) {
    cVar11 = *(char *)((longlong)plVar31 + 0xd);
    if (cVar11 == '\x01') {
      uVar15 = 1;
    }
    else if (cVar11 == '\x02') {
      uVar15 = 2;
    }
    else if (cVar11 == '\x04') {
      uVar15 = 3;
    }
    else {
      uVar15 = 0;
    }
    FUN_141b8ba10(plVar31,uVar15,0);
  }
  puVar27 = (undefined1 *)(_DAT_142e9c960 + 0x3d0);
  for (lVar22 = 0xa0; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  *(undefined2 *)(lVar10 + 0x1ed580) = 0;
  if (*(byte *)(lVar10 + 0x1ede7c) != 0) {
    FUN_141762270(*(byte *)(lVar10 + 0x1ede7c) - 1,0);
    *(undefined1 *)(lVar10 + 0x1ede7c) = 0;
  }
  if (*(byte *)(lVar10 + 0x1ede7d) != 0) {
    FUN_141761b90(*(byte *)(lVar10 + 0x1ede7d) - 1,1);
    *(undefined1 *)(lVar10 + 0x1ede7d) = 0;
  }
  uVar28 = uVar14;
  if (*(char *)(lVar10 + 0x1ede52) != '\0') {
    do {
      uVar6 = *(ulonglong *)(lVar10 + 0x1ede54 + uVar28 * 8);
      sVar24 = (short)(uVar6 >> 0x10);
      if ((sVar24 != 0) && ((short)uVar6 != 0)) {
        uVar29 = uVar14;
        if ((ushort)((short)uVar6 - 1U) < 0x1450) {
          uVar29 = *(ulonglong *)(_DAT_142e98bc8 + 0x21bdf0 + (uVar6 & 0xffff) * 8);
        }
        uVar23 = uVar14;
        if ((ushort)(sVar24 - 1U) < 400) {
          uVar23 = uVar6 >> 0x10 & 0xffff;
          if (400 < uVar23) {
            FUN_140584f70();
            pcVar7 = (code *)swi(3);
            (*pcVar7)();
            return;
          }
          uVar23 = *(ulonglong *)(_DAT_142e98bc8 + 0x574290 + uVar23 * 8);
        }
        in_stack_ffffffffffffff98 = in_stack_ffffffffffffff98 & 0xffffff00;
        FUN_1417b8fa0(uVar29,uVar23,(int)(uVar6 >> 0x20) != 0,uVar29,in_stack_ffffffffffffff98,0);
      }
      uVar25 = (int)uVar28 + 1;
      uVar28 = (ulonglong)uVar25;
    } while (uVar25 < 5);
  }
  if ((((lVar32 == 0) || (*(longlong **)(lVar32 + 0x10) == (longlong *)0x0)) ||
      (cVar11 = (**(code **)(**(longlong **)(lVar32 + 0x10) + 0x48))(), cVar11 == '\0')) ||
     (bVar9 = true, *(char *)(*(longlong *)(lVar32 + 0x10) + 8) != '\x03')) {
    bVar9 = false;
  }
  if (((lVar32 != 0) && (iVar30 == 0)) &&
     ((bVar9 && ((plVar31 = *(longlong **)(lVar32 + 0x20), plVar31 != (longlong *)0x0 &&
                 (cVar11 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar11 != '\0')))))) {
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = *(undefined2 *)(plVar31[0x13] + 8);
    _DAT_142c6719a = 0;
    DAT_142c671c0 = (undefined1)plVar31[1];
    _DAT_142c671c1 = iVar30;
    uVar15 = FUN_14171cec0(&DAT_142c64650,0x3aaa4);
    FUN_14000fd60(uVar15,0,0);
  }
  puVar18 = (undefined8 *)(lVar10 + 0x1ede58);
  do {
    *(undefined4 *)((longlong)puVar18 + -4) = 0;
    uVar25 = (int)uVar14 + 5;
    uVar14 = (ulonglong)uVar25;
    *puVar18 = 1;
    puVar18[1] = 1;
    puVar18[2] = 1;
    puVar18[3] = 1;
    *(undefined4 *)(puVar18 + 4) = 1;
    puVar18 = puVar18 + 5;
  } while (uVar25 < 5);
  *(undefined1 *)(lVar10 + 0x1ede52) = 0;
  return;
}

