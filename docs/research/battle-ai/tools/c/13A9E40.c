
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1413a9e40(char param_1)

{
  longlong lVar1;
  longlong lVar2;
  int *piVar3;
  undefined1 uVar4;
  char cVar5;
  byte bVar6;
  undefined4 uVar7;
  int iVar8;
  longlong lVar9;
  ulonglong uVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  ulonglong uVar14;
  longlong *plVar15;
  int *piVar16;
  uint uVar17;
  longlong *plVar18;
  undefined1 auStack_718 [32];
  undefined8 uStack_6f8;
  longlong *plStack_6e8;
  undefined8 *puStack_6e0;
  longlong lStack_6d8;
  undefined8 uStack_6d0;
  undefined1 auStack_6c8 [384];
  undefined1 auStack_548 [1144];
  undefined1 auStack_d0 [152];
  longlong lStack_38;
  ulonglong uStack_28;
  
  lVar1 = _DAT_142e98bc8;
  uStack_6d0 = 0xfffffffffffffffe;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_718;
  puVar13 = (undefined8 *)(_DAT_142e98bc8 + 0x1edea0);
  FUN_141d5f440(puVar13,1,0);
  uVar14 = 0;
  plVar15 = (longlong *)(lVar1 + 0x1edf68);
  uVar10 = uVar14;
  if (plVar15 != (longlong *)(lVar1 + 0x1edfb0)) {
    do {
      uVar17 = (int)uVar10 + (int)((plVar15[1] - *plVar15) / 0x70);
      plVar15 = plVar15 + 3;
      uVar10 = (ulonglong)uVar17;
    } while (plVar15 != (longlong *)(lVar1 + 0x1edfb0));
    if (uVar17 != 0) {
      uVar4 = FUN_141d5d460(puVar13);
      *(undefined1 *)(lVar1 + 0x1ee008) = uVar4;
      if (*(char *)(lVar1 + 0x2169d0) == '\0') {
        uVar4 = FUN_1413a5050(lVar1 + 0x1ee2c0);
        *(undefined1 *)(lVar1 + 0x2169d0) = uVar4;
      }
      puStack_6e0 = puVar13;
      cVar5 = FUN_1413a2180(&puStack_6e0);
      if (cVar5 != '\0') {
        if (((param_1 == '\0') || (*(char *)(lVar1 + 0x2169d8) == '\0')) ||
           (1 < *(byte *)(lVar1 + 0x1ee008))) {
          FUN_1413aa400(&plStack_6e8,puVar13);
          lVar1 = *plStack_6e8;
          lVar2 = *(longlong *)(**(longlong **)(lVar1 + 0x10) + 8);
          lVar9 = FUN_141d5cf40(lVar2,*(undefined8 *)(lVar2 + 8));
          *(longlong *)(lVar1 + 0x18) = lVar9;
          if (lVar9 != 0) {
            bVar6 = *(byte *)(lVar2 + 0x168);
            if (1 < bVar6) {
              bVar6 = 1;
            }
            *(byte *)(lVar1 + 0x20) = bVar6;
          }
          lVar2 = *(longlong *)(**(longlong **)(lVar1 + 0x58) + 8);
          *(undefined4 *)(lVar1 + 0x60) = 1;
          *(undefined4 *)(lVar1 + 100) = *(undefined4 *)(lVar2 + 0x14);
          *(undefined1 *)(lVar1 + 0x68) = 0;
          FUN_1413a6d90(lVar1 + 0x70);
          puStack_6e0 = (undefined8 *)0x200000000;
          uVar10 = uVar14;
          do {
            lVar2 = *(longlong *)(lVar1 + 0x48 + (uVar10 & 0xff) * 8);
            *(char *)(lVar2 + 0x18) = (char)uVar10;
            lVar9 = *(longlong *)(**(longlong **)(lVar2 + 8) + 8) + 0x18 + (uVar10 & 0xff) * 0xa8;
            *(longlong *)(lVar2 + 0x10) = lVar9;
            *(undefined4 *)(lVar2 + 0x38) = *(undefined4 *)(lVar9 + 0x60);
            uVar17 = (int)uVar10 + 1;
            uVar10 = (ulonglong)uVar17;
          } while (uVar17 != 2);
          FUN_14139dfd0(*(undefined8 *)(lVar1 + 0x260));
          puVar13 = (undefined8 *)(lVar1 + 0x48);
          if (puVar13 <= (undefined8 *)(lVar1 + 0x58U)) {
            do {
              FUN_1413a5fb0(*puVar13);
              puVar13 = puVar13 + 1;
              uVar14 = uVar14 + 1;
            } while (uVar14 != 2);
          }
          plVar15 = *(longlong **)(*(longlong *)(*plStack_6e8 + 0x260) + 0x10);
          plVar18 = plVar15 + (ulonglong)*(uint *)(*(longlong *)(*plStack_6e8 + 0x260) + 0x18) * 2;
          for (; plVar15 != plVar18; plVar15 = plVar15 + 2) {
            (**(code **)(*plVar15 + 0x20))(plVar15,&puStack_6e0);
            puVar13 = puStack_6e0 + lStack_6d8;
            for (puVar12 = puStack_6e0; puVar12 != puVar13; puVar12 = puVar12 + 1) {
              FUN_141d8eb20(*puVar12);
            }
          }
          iVar8 = FUN_1413a9640(plStack_6e8,param_1);
          lVar1 = _DAT_142e98bc8;
          if (iVar8 != 0) {
            if (iVar8 == 1) {
              if (param_1 != '\0') {
                FUN_141720240(&DAT_142c64650);
                uVar11 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x1d53b);
                FUN_14000fd60(uVar11,0,0);
              }
              FUN_1413a95c0();
              if (plStack_6e8 != (longlong *)0x0) {
                FUN_1400e34d0(plStack_6e8);
                func_0x000141228704(plStack_6e8,8);
              }
              goto LAB_1413aa37f;
            }
            if (iVar8 == 2) {
              FUN_1413a2010(_DAT_142e98bc8 + 0x1edea0);
              FUN_141d5cfc0(lVar1 + 0x1edea0);
              *(undefined1 *)(lVar1 + 0x1ee2b0) = 1;
              FUN_1413a04f0(*plStack_6e8,*(undefined8 *)(lVar1 + 0x1ee2b8));
              if (plStack_6e8 != (longlong *)0x0) {
                FUN_1400e34d0(plStack_6e8);
                func_0x000141228704(plStack_6e8,8);
              }
              goto LAB_1413aa37f;
            }
          }
          if (plStack_6e8 != (longlong *)0x0) {
            FUN_1400e34d0(plStack_6e8);
            func_0x000141228704(plStack_6e8,8);
          }
        }
        else {
          FUN_141d76f30(auStack_6c8);
          uVar7 = FUN_141d5f680(puVar13);
          FUN_141d770f0(auStack_6c8,uVar7);
          puStack_6e0 = (undefined8 *)0x200000000;
          do {
            uStack_6f8 = 0;
            FUN_141e40c50(auStack_548,uVar14 & 0xff,puVar13,auStack_6c8);
            FUN_141e40ee0(auStack_548,0,0);
            lVar2 = lStack_38;
            if (lStack_38 != 0) {
              lVar9 = FUN_140014ed0();
              (**(code **)(**(longlong **)(lVar9 + 0x28) + 0x58))
                        (*(longlong **)(lVar9 + 0x28),lVar2);
            }
            FUN_141228da4(auStack_d0,0x18,2,FUN_140010740);
            uVar17 = (int)uVar14 + 1;
            uVar14 = (ulonglong)uVar17;
          } while (uVar17 != 2);
          FUN_141d5cfc0(puVar13);
          *(undefined1 *)(lVar1 + 0x1ee2b0) = 1;
          FUN_141d77040(auStack_6c8);
        }
      }
      goto LAB_1413aa37f;
    }
  }
  if ((1 < *(byte *)(lVar1 + 0x1ee030)) && (3 < (byte)(*(char *)(lVar1 + 0x1ee031) - 1U))) {
    *(undefined2 *)(lVar1 + 0x1ee030) = 0x100;
    uVar10 = uVar14;
    do {
      *(bool *)(puVar13 + ((uVar10 & 0xff) + 1) * 0xc + 0x32) = (char)uVar10 == '\0';
      uVar17 = (int)uVar10 + 1;
      uVar10 = (ulonglong)uVar17;
    } while (uVar17 != 2);
  }
  *(undefined4 *)(lVar1 + 0x1ee0fc) = 0x3f800000;
  *(undefined4 *)(lVar1 + 0x1ee0f8) = 0;
  *(undefined4 *)(lVar1 + 0x1ee094) = *(undefined4 *)(lVar1 + 0x1edf18);
  puStack_6e0 = (undefined8 *)0x300000000;
  do {
    piVar3 = *(int **)(lVar1 + 0x1edec8 + (uVar14 & 0xff) * 0x18);
    for (piVar16 = *(int **)(lVar1 + 0x1edec0 + (uVar14 & 0xff) * 0x18); piVar16 != piVar3;
        piVar16 = piVar16 + 0x1c) {
      lVar2 = *(longlong *)(piVar16 + 0xc);
      if (lVar2 != 0) {
        iVar8 = 0;
        if (-1 < *piVar16) {
          iVar8 = *piVar16;
        }
        *(int *)(lVar2 + 8) = iVar8;
        *(undefined4 *)(lVar2 + 0x10) = 0;
        *(undefined1 *)(lVar2 + 0x14) = *(undefined1 *)((longlong)piVar16 + 0x2a);
      }
    }
    uVar17 = (int)uVar14 + 1;
    uVar14 = (ulonglong)uVar17;
  } while (uVar17 != 3);
  FUN_1413a95c0();
LAB_1413aa37f:
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_718);
  return;
}

