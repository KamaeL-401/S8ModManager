
void FUN_141d86520(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined1 uVar4;
  char cVar5;
  byte bVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  ulonglong uVar12;
  longlong lVar13;
  longlong *plVar14;
  longlong *plVar15;
  longlong lVar16;
  longlong *plVar17;
  undefined8 uVar18;
  longlong **pplVar19;
  uint uVar20;
  longlong *plVar21;
  longlong lVar22;
  undefined8 *puVar23;
  ulonglong uVar24;
  longlong *plStack_40;
  longlong lStack_38;
  longlong *plStack_30;
  
  if ((*(int *)(param_1 + 0xa0) != 2) && (*(int *)(param_1 + 0xa0) != 3)) {
    FUN_141d60dc0(param_1 + 0x28);
    if ((*(longlong *)(param_1 + 0x28) != 0) &&
       (*(longlong *)(*(longlong *)(param_1 + 0x28) + 0x6808) != 0)) {
      *(undefined2 *)(param_1 + 0x30) = 0x101;
      return;
    }
  }
  plVar14 = *(longlong **)(param_1 + 0x18);
  switch(*(undefined4 *)(param_1 + 0x20)) {
  case 1:
    lVar16 = *(longlong *)(*plVar14 + 0x50);
    FUN_141e4aae0(*(undefined8 *)(lVar16 + 0x100));
    FUN_141d2b420(**(longlong **)(*(longlong *)(lVar16 + 0x100) + 8) + 0x77a8);
    FUN_141e660c0(*(longlong *)(*plVar14 + 0x50) + 0x270);
    break;
  case 2:
    lVar16 = *plVar14;
    if ((*(uint *)(lVar16 + 0x28) <= *(uint *)(lVar16 + 0x2c)) &&
       (uVar20 = *(uint *)(lVar16 + 0x28) + 1, *(uint *)(lVar16 + 0x28) = uVar20,
       uVar20 <= *(uint *)(lVar16 + 0x2c))) {
      if (*(char *)(param_1 + 0xb8) != '\0') {
        return;
      }
      cVar7 = FUN_141e64f40(*(longlong *)(*plVar14 + 0x50) + 0xe0);
      FUN_141e654b0(*(longlong *)(*plVar14 + 0x50) + 0xf0);
      if (cVar7 == '\0') {
        return;
      }
      FUN_141d61170(*(undefined8 *)(param_1 + 0x18),
                    *(undefined1 *)(*(longlong *)(*plVar14 + 0x50) + 0xe8));
      uVar12 = 0;
      plStack_40 = (longlong *)0x0;
      lStack_38 = 0;
      plVar21 = (longlong *)0x0;
      do {
        plVar15 = plVar21;
        if ((byte)uVar12 < 2) {
          plVar15 = (longlong *)(*plVar14 + (uVar12 & 0xff) * 8 + 0x10);
        }
        plVar17 = plVar21;
        if (plVar15 != (longlong *)0x0) {
          plVar17 = (longlong *)(*plVar15 + 0x30);
        }
        (&plStack_40)[uVar12 & 0xff] = plVar17;
        uVar20 = (int)uVar12 + 1;
        uVar12 = (ulonglong)uVar20;
      } while (uVar20 != 2);
      pplVar19 = &plStack_40;
      plVar14 = (longlong *)0x2;
      if (&plStack_30 < &plStack_40) {
        plVar14 = plVar21;
      }
      do {
        FUN_141d75fd0(*pplVar19);
        pplVar19 = pplVar19 + 1;
        plVar21 = (longlong *)((longlong)plVar21 + 1);
      } while (plVar21 != plVar14);
      return;
    }
    iVar10 = *(int *)(param_1 + 0x20);
    if (iVar10 == 0xf) {
      return;
    }
    if (iVar10 == 0xe) {
      return;
    }
    if (iVar10 == 0xf) {
      return;
    }
    if (iVar10 == 0x10) {
      return;
    }
    *(undefined4 *)(param_1 + 0x20) = 0xf;
    goto code_r0x000141d8662e;
  case 3:
    lVar16 = *plVar14;
    FUN_141e0ae60(*(longlong *)(lVar16 + 0x6ff8) + 0x20,0,0);
    lVar2 = *(longlong *)(lVar16 + 0x6ff8);
    lVar1 = **(longlong **)(**(longlong **)(lVar2 + 0x168) + 8);
    lVar16 = lVar2 + 0x170;
    lVar2 = lVar2 + 0x670;
    lVar22 = lVar16;
    if (lVar16 != lVar2) {
      do {
        if (*(longlong **)(lVar22 + 0x10) == (longlong *)0x0) {
          uVar4 = 0;
        }
        else {
          uVar4 = (**(code **)(**(longlong **)(lVar22 + 0x10) + 8))();
        }
        lVar13 = func_0x000141d34920(lVar1 + 0x7b20,uVar4);
        if ((lVar13 != 0) && (plVar14 = *(longlong **)(lVar13 + 0xd0), plVar14 != (longlong *)0x0))
        {
          cVar7 = (**(code **)(*plVar14 + 0x100))(plVar14);
          cVar5 = (**(code **)(*plVar14 + 0x70))(plVar14);
          if (cVar5 != '\0') {
            lVar13 = *(longlong *)(**(longlong **)(plVar14[1] + 0x10) + 0x6ff8);
            bVar6 = (**(code **)(*plVar14 + 8))(plVar14);
            if ((byte)(bVar6 - 1) < 0x28) {
              plVar14 = (longlong *)(lVar13 + 0x178 + (ulonglong)(bVar6 - 1) * 0x20);
            }
            else {
              plVar14 = (longlong *)0x8;
            }
            lVar13 = *plVar14;
            if ((lVar13 != 0) &&
               (plVar14 = *(longlong **)(lVar13 + 0x1c8), plVar14 != (longlong *)0x0)) {
              *(char *)(lVar13 + 0x1d0) = cVar7;
              if ((*(char *)(lVar13 + 0x1d1) == '\0') && (cVar7 != '\0')) {
                uVar18 = 1;
              }
              else {
                uVar18 = 0;
              }
              (**(code **)(*plVar14 + 0x108))(plVar14,uVar18);
            }
          }
        }
        lVar22 = lVar22 + 0x20;
      } while (lVar22 != lVar2);
      for (; lVar16 != lVar2; lVar16 = lVar16 + 0x20) {
        FUN_141df2b40(lVar16);
      }
    }
    if (*(char *)(param_1 + 0xb8) == '\0') {
      *(undefined1 *)(param_1 + 0xb9) = 0;
      lVar16 = **(longlong **)(param_1 + 0x18);
      if (*(char *)(lVar16 + 0x180d8) == '\0') {
        FUN_141e09ab0(param_1 + 0xa8,*(longlong **)(param_1 + 0x18),*(undefined4 *)(lVar16 + 0x28));
      }
      else {
        *(undefined1 *)(param_1 + 0xb9) = 1;
      }
    }
    break;
  case 4:
    if (*(char *)(param_1 + 0xb8) != '\0') {
      return;
    }
    if (*(char *)(param_1 + 0xb9) != '\0') {
      return;
    }
    if (((*(int *)(param_1 + 0xac) == 3) || (2 < *(int *)(param_1 + 0xac) - 1U)) ||
       (func_0x000141e09b80(param_1 + 0xa8), *(int *)(param_1 + 0xac) == 3)) {
      *(undefined1 *)(param_1 + 0x31) = 0;
      return;
    }
code_r0x000141d8662e:
    *(undefined1 *)(param_1 + 0x31) = 1;
    break;
  case 5:
    plVar14 = (longlong *)0x0;
    do {
      plVar21 = (longlong *)0x0;
      if ((byte)plVar14 < 2) {
        plVar21 = (longlong *)
                  (**(longlong **)(param_1 + 0x18) + 0x10 + ((ulonglong)plVar14 & 0xff) * 8);
      }
      lVar16 = *plVar21;
      if (*(int *)(lVar16 + 0x28) < 1) {
        FUN_141e61cf0();
      }
      else {
        iVar8 = FUN_141e62340(lVar16);
        iVar10 = *(int *)(lVar16 + 0x28);
        iVar8 = iVar10 - iVar8;
        iVar9 = 0;
        if (0 < iVar8) {
          iVar9 = iVar8;
        }
        *(int *)(lVar16 + 0x28) = iVar9;
        if ((iVar9 < 1) && (0 < iVar10)) {
          FUN_141e61ec0(lVar16);
        }
      }
      uVar20 = (int)plVar14 + 1;
      plVar14 = (longlong *)(ulonglong)uVar20;
    } while (uVar20 != 2);
    break;
  case 6:
    FUN_141e3d620(plVar14);
    break;
  case 7:
    plVar21 = (longlong *)0x0;
    plVar14 = plVar21;
    do {
      plVar15 = plVar21;
      if ((byte)plVar14 < 2) {
        plVar15 = (longlong *)
                  (**(longlong **)(param_1 + 0x18) + (((ulonglong)plVar14 & 0xff) + 2) * 8);
      }
      lVar16 = *plVar15;
      if (*(int *)(lVar16 + 0x154) != 10000) {
        plVar15 = plVar21;
        if (*(byte *)(lVar16 + 0xf8) < 2) {
          plVar15 = (longlong *)
                    (**(longlong **)(lVar16 + 0xf0) + ((ulonglong)*(byte *)(lVar16 + 0xf8) + 2) * 8)
          ;
        }
        if ((plVar15 != (longlong *)0x0) && ((longlong *)(*plVar15 + 0x20) != (longlong *)0x0)) {
          lVar2 = *(longlong *)(*plVar15 + 0x20);
          puVar3 = *(undefined8 **)(lVar2 + 0x68);
          for (puVar23 = *(undefined8 **)(lVar2 + 0x60); puVar23 != puVar3; puVar23 = puVar23 + 1) {
            plVar15 = (longlong *)*puVar23;
            cVar7 = (**(code **)(*plVar15 + 0x90))(plVar15);
            if ((cVar7 != '\0') && (cVar7 = (**(code **)(*plVar15 + 0x70))(plVar15), cVar7 != '\0'))
            {
              iVar10 = FUN_141d90130((undefined8 *)(lVar16 + 0xf0));
              uVar20 = iVar10 + *(uint *)(lVar16 + 0x154);
              if (uVar20 != *(uint *)(lVar16 + 0x154)) {
                uVar11 = 10000;
                if (uVar20 < 0x2711) {
                  uVar11 = uVar20;
                }
                *(uint *)(lVar16 + 0x154) = uVar11;
              }
              break;
            }
          }
        }
      }
      uVar20 = (int)plVar14 + 1;
      plVar14 = (longlong *)(ulonglong)uVar20;
    } while (uVar20 != 2);
    lVar16 = **(longlong **)(param_1 + 0x18);
    if (*(char *)(lVar16 + 0x180d8) == '\0') {
      cVar7 = *(char *)(param_1 + 0xb9);
    }
    else {
      *(undefined1 *)(param_1 + 0xb9) = 1;
      cVar7 = '\x01';
      lVar16 = **(longlong **)(param_1 + 0x18);
    }
    FUN_141e0ae60(*(longlong *)(lVar16 + 0x6ff8) + 0x20,0,cVar7 == '\0');
    break;
  case 9:
    lVar16 = FUN_140685840();
    iVar10 = *(int *)(lVar16 + 0x1a94);
    lVar16 = *(longlong *)(*(longlong *)(**(longlong **)(param_1 + 0x18) + 0x50) + 0x108);
    plVar14 = *(longlong **)(lVar16 + 0x20);
    uVar24 = 0;
    uVar12 = (*(longlong *)(lVar16 + 0x28) - (longlong)plVar14) + 7U >> 3;
    if (*(longlong **)(lVar16 + 0x28) < plVar14) {
      uVar12 = uVar24;
    }
    if (uVar12 != 0) {
      do {
        plVar21 = (longlong *)*plVar14;
        if ((plVar21 != (longlong *)0x0) &&
           (cVar7 = (**(code **)(*plVar21 + 0x70))(plVar21), cVar7 != '\0')) {
          (**(code **)(*plVar21 + 0x20))(plVar21,&plStack_40);
          plVar21 = plStack_40 + lStack_38;
          for (plVar15 = plStack_40; plVar15 != plVar21; plVar15 = plVar15 + 1) {
            plVar17 = (longlong *)*plVar15;
            if ((plVar17 != (longlong *)0x0) &&
               (cVar7 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar7 != '\0')) {
              cVar7 = (**(code **)(*plVar17 + 0x48))(plVar17);
              if (cVar7 == '\0') {
                uVar20 = 0;
                bVar6 = *(byte *)((longlong)plVar17 + 0x119);
              }
              else {
                lVar16 = FUN_140685840();
                bVar6 = *(byte *)((longlong)plVar17 + 0x119);
                uVar20 = (*(int *)(lVar16 + 0x1a90) - (uint)bVar6) * 10;
              }
              uVar11 = (uint)*(byte *)(plVar17 + 99) + (uint)bVar6 * -2 + iVar10;
              if (uVar11 < uVar20) {
                uVar20 = uVar11;
              }
              if (uVar20 != *(byte *)(plVar17 + 99)) {
                bVar6 = (byte)uVar20;
                if (100 < bVar6) {
                  bVar6 = 100;
                }
                *(byte *)(plVar17 + 99) = bVar6;
              }
            }
          }
        }
        plVar14 = plVar14 + 1;
        uVar24 = uVar24 + 1;
      } while (uVar24 != uVar12);
    }
    break;
  case 10:
    FUN_141d85e90(param_1);
    break;
  case 0xb:
    FUN_1413961a0(plVar14);
    break;
  case 0xc:
    lVar16 = *(longlong *)(*(longlong *)(*plVar14 + 0x50) + 0x108);
    plVar21 = *(longlong **)(lVar16 + 0x28);
    for (plVar14 = *(longlong **)(lVar16 + 0x20); plVar14 != plVar21; plVar14 = plVar14 + 1) {
      *(uint *)(*(longlong *)(*plVar14 + 8) + 0x6c0) =
           *(uint *)(*(longlong *)(*plVar14 + 8) + 0x6c0) & 0xfffffffd;
    }
    FUN_141e416b0();
    break;
  case 0xd:
    FUN_141e3d2d0(plVar14,0);
    break;
  case 0xe:
    FUN_141d4f080(*plVar14 + 0x68d0);
    uVar18 = 6;
    goto code_r0x000141d86d04;
  case 0xf:
    lVar16 = *(longlong *)(*plVar14 + 8);
    if (((3 < (byte)(*(char *)(lVar16 + 0x191) - 1U)) && (1 < *(byte *)(lVar16 + 400))) &&
       (3 < (byte)(*(char *)(lVar16 + 0x191) - 1U))) {
      *(undefined2 *)(lVar16 + 400) = 0x301;
      uVar20 = 0;
      do {
        *(bool *)(((ulonglong)(uVar20 & 0xff) + 1) * 0x60 + 400 + lVar16) = (char)uVar20 == '\x01';
        uVar20 = uVar20 + 1;
      } while (uVar20 != 2);
    }
    uVar18 = 0x13;
code_r0x000141d86d04:
    FUN_140749100(*(undefined8 *)(param_1 + 0x10),uVar18);
  }
  return;
}

