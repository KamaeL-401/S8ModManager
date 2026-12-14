
/* WARNING: Removing unreachable block (ram,0x000141b82ea9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b82b70(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  int iVar5;
  ulonglong uVar6;
  int iVar7;
  uint uVar8;
  longlong lVar9;
  int iVar10;
  longlong lVar11;
  uint uVar12;
  longlong lVar13;
  longlong lVar14;
  undefined2 *puVar15;
  short *psVar16;
  undefined1 *puVar17;
  longlong unaff_GS_OFFSET;
  
  FUN_141720240(&DAT_142c64650);
  plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plVar1 == (longlong *)0x0) || (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 == '\0'))
  {
    uVar8 = 0;
  }
  else {
    uVar8 = (uint)*(byte *)((longlong)plVar1 + 0xee);
  }
  if (_DAT_142ea65b8 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)(_DAT_142ea65b8 + 0x15d0);
    if (iVar5 != 0) {
      _DAT_142c65d74 = uVar8 - iVar5;
      _DAT_142c65d70 = uVar8;
    }
  }
  uVar12 = 0;
  puVar15 = (undefined2 *)&DAT_142c67198;
  do {
    uVar4 = FUN_141b45c10((int)*(short *)(param_2 + -0x142c6716e + (longlong)puVar15),
                          *(undefined2 *)(*(longlong *)(param_1 + 0x140) + 0x504));
    if (uVar12 < 10) {
      *puVar15 = uVar4;
    }
    uVar12 = uVar12 + 1;
    puVar15 = puVar15 + 1;
  } while (uVar12 < 4);
  psVar16 = (short *)(param_2 + 0x3e);
  lVar13 = 6;
  do {
    iVar10 = (int)psVar16[-6];
    switch(iVar10) {
    case 1:
      _DAT_142c671a0 =
           FUN_141b45c10((int)*psVar16,*(undefined2 *)(*(longlong *)(param_1 + 0x140) + 0x504));
      break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
      uVar3 = FUN_141b45980((int)*psVar16);
      if ((int)psVar16[-6] - 6U < 10) {
        (&DAT_142c671ac)[(int)psVar16[-6] - 6U] = uVar3;
      }
      break;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
      uVar3 = FUN_141b4bef0((int)*psVar16);
      if ((int)psVar16[-6] - 0xbU < 10) {
        (&DAT_142c671c0)[(int)psVar16[-6] - 0xbU] = uVar3;
      }
      break;
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
      if (iVar10 - 0x10U < 5) {
        *(short *)(&DAT_142c671d4 + (ulonglong)(iVar10 - 0x10U) * 2) = *psVar16;
      }
      break;
    case 0x15:
      if (iVar10 - 0x15U < 10) {
        *(uint *)(&DAT_142c65d70 + (ulonglong)(iVar10 - 0x15U) * 4) = uVar8;
      }
      break;
    case 0x16:
      if (iVar10 - 0x15U < 10) {
        iVar7 = uVar8 - iVar5;
code_r0x000141b82d16:
        *(int *)(&DAT_142c65d70 + (ulonglong)(iVar10 - 0x15) * 4) = iVar7;
      }
      break;
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
      iVar7 = (int)*psVar16;
      if (iVar10 - 0x15U < 10) goto code_r0x000141b82d16;
    }
    lVar11 = _DAT_142ea65b8;
    psVar16 = psVar16 + 1;
    lVar13 = lVar13 + -1;
    if (lVar13 == 0) {
      uVar6 = 0;
      do {
        if ((lVar11 != 0) && (iVar5 = *(int *)(lVar11 + 0x180 + uVar6 * 4), iVar5 != -1)) {
          *(int *)(&DAT_142c65d70 + uVar6 * 4) = iVar5;
        }
        iVar5 = (int)uVar6;
        uVar8 = iVar5 + 1;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar8 = iVar5 + 2;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar8 = iVar5 + 3;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar8 = iVar5 + 4;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar8 = iVar5 + 5;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar8 = iVar5 + 6;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar8 = iVar5 + 7;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar8 = iVar5 + 8;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar8 = iVar5 + 9;
        if (((uVar8 < 10) && (lVar11 != 0)) &&
           (iVar10 = *(int *)(lVar11 + 0x180 + (ulonglong)uVar8 * 4), iVar10 != -1)) {
          *(int *)(&DAT_142c65d70 + (ulonglong)uVar8 * 4) = iVar10;
        }
        uVar6 = (ulonglong)(iVar5 + 10U);
      } while (iVar5 + 10U < 10);
      uVar8 = 0;
      lVar13 = **(longlong **)(unaff_GS_OFFSET + 0x58);
      do {
        if (lVar11 == 0) {
          psVar16 = (short *)0x0;
        }
        else {
          psVar16 = (short *)(lVar11 + 0x1a8 + (ulonglong)uVar8 * 0x200);
        }
        if ((*(int *)(lVar13 + 4) < _DAT_142e99204) &&
           (FUN_141228924(&DAT_142e99204), lVar11 = _DAT_142ea65b8, _DAT_142e99204 == -1)) {
          FUN_141228cf0(&UNK_141fa7bf0);
          FUN_1412288c4(&DAT_142e99204);
          lVar11 = _DAT_142ea65b8;
        }
        iVar5 = 0;
        if ((psVar16 != (short *)0x0) && (*psVar16 != 0)) {
          do {
            psVar16 = psVar16 + 1;
            iVar5 = iVar5 + 1;
          } while (*psVar16 != 0);
          if (iVar5 != 0) {
            if (uVar8 < 10) {
              if (lVar11 == 0) {
                lVar14 = 0;
              }
              else {
                lVar14 = lVar11 + 0x1a8 + (ulonglong)uVar8 * 0x200;
              }
            }
            else {
              lVar14 = 0;
            }
            if (uVar8 < 10) {
              puVar17 = (undefined1 *)((ulonglong)uVar8 * 0x200 + 0x142c65d98);
              for (lVar9 = 0x200; lVar9 != 0; lVar9 = lVar9 + -1) {
                *puVar17 = 0;
                puVar17 = puVar17 + 1;
              }
              if (lVar14 != 0) {
                FUN_140014c70();
                FUN_140014c70();
                FUN_140014510();
                lVar11 = _DAT_142ea65b8;
              }
            }
          }
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < 10);
      return;
    }
  } while( true );
}

