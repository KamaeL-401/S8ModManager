
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141692cb0(longlong param_1,longlong param_2)

{
  undefined8 *puVar1;
  longlong lVar2;
  char cVar3;
  undefined4 uVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong *plVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  longlong *plVar10;
  longlong *plVar11;
  uint uVar12;
  longlong *plVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  longlong *plVar16;
  ulonglong uVar17;
  bool bVar18;
  longlong *plVar19;
  
  FUN_140010a20(param_1 + 0x1e0);
  uVar14 = 0;
  uVar12 = 0x14000;
  plVar11 = (longlong *)(_DAT_142e98bc8 + 0x546808);
  uVar17 = (ulonglong)(_DAT_142e98bc8 + 0x5469a8 + (7 - (longlong)plVar11)) >> 3;
  if ((longlong *)(_DAT_142e98bc8 + 0x5469a8) < plVar11) {
    uVar17 = uVar14;
  }
  uVar15 = uVar14;
  if (uVar17 != 0) {
    do {
      plVar10 = (longlong *)*plVar11;
      if ((plVar10 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar3 != '\0')) {
        if (*(uint **)(param_2 + 8) == (uint *)0x0) {
          uVar8 = 0x14000;
        }
        else {
          uVar8 = (ulonglong)**(uint **)(param_2 + 8);
        }
        if ((_DAT_1434c8630 != 0) && ((uint)uVar8 < _DAT_1434c8660)) {
          for (puVar1 = *(undefined8 **)(_DAT_1434c8630 + uVar8 * 8); puVar1 != (undefined8 *)0x0;
              puVar1 = (undefined8 *)puVar1[1]) {
            if ((longlong *)*puVar1 == plVar10) {
              if (puVar1 != (undefined8 *)0x0) {
                if (_DAT_142e9a6ec != 0) {
                  EnterCriticalSection(0x142e9a720);
                }
                if (*(undefined4 **)(param_1 + 0x1e8) == (undefined4 *)0x0) {
                  uVar4 = 0x14000;
                }
                else {
                  uVar4 = **(undefined4 **)(param_1 + 0x1e8);
                }
                plVar13 = (longlong *)FUN_140011050(0x1434c8620,uVar4,1);
                if (plVar13 != (longlong *)0x0) {
                  *plVar13 = (longlong)plVar10;
                }
                if (_DAT_142e9a6ec != 0) {
                  LeaveCriticalSection(0x142e9a720);
                }
                plVar10 = *(longlong **)(param_1 + 0x2f0 + (ulonglong)*(byte *)(plVar10 + 1) * 8);
                if (plVar10 == (longlong *)0x0) goto LAB_141692d90;
                uVar9 = 1;
                goto LAB_141692d87;
              }
              break;
            }
          }
        }
        plVar10 = *(longlong **)(param_1 + 0x2f0 + (ulonglong)*(byte *)(plVar10 + 1) * 8);
        if (plVar10 != (longlong *)0x0) {
          uVar9 = 0;
LAB_141692d87:
          (**(code **)(*plVar10 + 0x110))(plVar10,uVar9);
        }
      }
LAB_141692d90:
      plVar11 = plVar11 + 1;
      uVar15 = uVar15 + 1;
    } while (uVar15 != uVar17);
  }
  if (*(uint **)(param_1 + 0x1e8) != (uint *)0x0) {
    uVar12 = **(uint **)(param_1 + 0x1e8);
  }
  plVar11 = (longlong *)(param_1 + 0x2f8);
  uVar17 = *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar12 * 8);
  if (plVar11 <= (longlong *)(param_1 + 0x490U)) {
    do {
      lVar2 = *plVar11;
      if (lVar2 != 0) {
        plVar10 = *(longlong **)(lVar2 + 0x1b0);
        *(bool *)(lVar2 + 499) = uVar17 < 0x33;
        if (plVar10 != (longlong *)0x0) {
          if (*(int *)(lVar2 + 0x1a0) == 0) {
            (**(code **)(*plVar10 + 0x28))();
          }
          else if (*(int *)(lVar2 + 0x1a0) == 2) {
            (**(code **)(*plVar10 + 0x38))();
          }
        }
      }
      plVar11 = plVar11 + 1;
      uVar14 = uVar14 + 1;
    } while (uVar14 != 0x33);
  }
  if (*(char *)(param_1 + 0x2f3) == '\0') {
    plVar13 = (longlong *)0x0;
    plVar11 = (longlong *)(_DAT_142e98bc8 + 0x5469a8);
    for (plVar10 = (longlong *)(_DAT_142e98bc8 + 0x546808); plVar10 != plVar11;
        plVar10 = plVar10 + 1) {
      plVar16 = (longlong *)*plVar10;
      if ((plVar16 == (longlong *)0x0) ||
         (cVar3 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar3 == '\0'))
      goto code_r0x0001416511c8;
      uVar12 = 0;
      plVar6 = plVar13;
      switch(*(undefined1 *)(param_1 + 0x219)) {
      case 0:
        bVar18 = plVar16 == *(longlong **)(param_1 + 0x1d0);
        uVar12 = (uint)bVar18;
        plVar6 = (longlong *)(ulonglong)bVar18;
        break;
      case 1:
        plVar6 = (longlong *)FUN_141654d50(param_1);
        if ((plVar6 == (longlong *)0x0) ||
           (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 == '\0'))
        goto code_r0x000141650fd3;
        plVar5 = (longlong *)FUN_1417121d0(plVar16);
        bVar18 = plVar6 == plVar5;
code_r0x000141650fcb:
        plVar6 = (longlong *)0x1;
        if (!bVar18) goto code_r0x000141650fd3;
        goto code_r0x000141650fd6;
      case 2:
        plVar6 = (longlong *)FUN_141654d00(param_1);
        if ((plVar6 != (longlong *)0x0) &&
           (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 != '\0')) {
          bVar18 = plVar6 == (longlong *)plVar16[0x12];
          goto code_r0x000141650fcb;
        }
        goto code_r0x000141650fd3;
      case 3:
        plVar6 = (longlong *)FUN_141654cc0(param_1);
        if ((plVar6 != (longlong *)0x0) &&
           (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 != '\0')) {
          bVar18 = plVar6 == (longlong *)plVar16[3];
          goto code_r0x000141650fcb;
        }
        goto code_r0x000141650fd3;
      case 4:
        plVar6 = (longlong *)FUN_141654d50(param_1);
        plVar5 = plVar13;
        if ((plVar6 != (longlong *)0x0) &&
           (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 != '\0')) {
          plVar5 = (longlong *)plVar6[0x39];
        }
        plVar7 = (longlong *)FUN_1417121d0(plVar16);
        if ((plVar7 == (longlong *)0x0) ||
           (cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 == '\0')) {
          plVar19 = (longlong *)0x0;
        }
        else {
          plVar19 = (longlong *)plVar7[0x39];
        }
        if (((plVar6 == (longlong *)0x0) ||
            (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 == '\0')) ||
           (uVar12 = 1, plVar6 != plVar7)) {
          uVar12 = 0;
        }
        if (((plVar5 == (longlong *)0x0) ||
            (cVar3 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar3 == '\0')) ||
           (plVar6 = (longlong *)0x1, plVar5 != plVar19)) {
          plVar6 = plVar13;
        }
        break;
      case 5:
        if ((((*(longlong **)(param_1 + 0x1d0) != (longlong *)0x0) &&
             (cVar3 = (**(code **)(**(longlong **)(param_1 + 0x1d0) + 0x48))(), cVar3 != '\0')) &&
            (plVar6 = *(longlong **)(*(longlong *)(param_1 + 0x1d0) + 0x18),
            plVar6 != (longlong *)0x0)) &&
           (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 != '\0')) {
          bVar18 = *(char *)((longlong)plVar6 + 0x11) == *(char *)(plVar16[3] + 0x11);
          goto code_r0x000141650fcb;
        }
code_r0x000141650fd3:
        plVar6 = plVar13;
code_r0x000141650fd6:
        uVar12 = (uint)plVar6;
      }
      cVar3 = (**(code **)(*plVar16 + 0x48))(plVar16);
      if (((cVar3 != '\0') && (*(char *)(param_1 + 0x2f3) == '\0')) &&
         (lVar2 = *(longlong *)(param_1 + 0x2f0 + (ulonglong)*(byte *)(plVar16 + 1) * 8), lVar2 != 0
         )) {
        *(uint *)(lVar2 + 0x40) = *(uint *)(lVar2 + 0x40) & 0xffffff7f;
        *(uint *)(lVar2 + 0x40) = *(uint *)(lVar2 + 0x40) | -(uint)(uVar12 != 0) & 0x80;
      }
      uVar4 = FUN_1416541f0();
      FUN_141d174b0(param_1 + 0x140,uVar4,plVar6);
      if (*(int *)(param_1 + 0x2f4) == 0) {
        plVar16 = *(longlong **)(param_1 + 0x1d0);
        plVar6 = plVar13;
        if (((plVar16 != (longlong *)0x0) &&
            (cVar3 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar3 != '\0')) &&
           ((byte)(*(byte *)(plVar16 + 1) - 1) < 0x33)) {
          plVar6 = *(longlong **)(param_1 + 0x2f0 + (ulonglong)*(byte *)(plVar16 + 1) * 8);
        }
        FUN_1416513b0(param_1,plVar6);
      }
      else {
        plVar16 = *(longlong **)(param_1 + 0x4f8);
        if (plVar16 != (longlong *)0x0) {
          (**(code **)(*plVar16 + 0x108))(plVar16,0);
        }
      }
code_r0x0001416511c8:
    }
    plVar11 = (longlong *)(param_1 + 0x2f8);
    plVar16 = plVar13;
    plVar6 = plVar11;
    plVar10 = plVar13;
    if (plVar11 <= (longlong *)(param_1 + 0x490U)) {
      do {
        plVar10 = (longlong *)*plVar6;
        if (plVar10 != (longlong *)0x0) {
          lVar2 = *plVar10;
          uVar4 = FUN_141627e90(plVar10);
          (**(code **)(lVar2 + 0x280))(plVar10,uVar4);
        }
        plVar6 = plVar6 + 1;
        plVar16 = (longlong *)((longlong)plVar16 + 1);
        plVar10 = (longlong *)0x33;
      } while (plVar16 != (longlong *)0x33);
    }
    if (*(char *)(param_1 + 0x21a) == '\0') {
      if ((*(longlong **)(param_1 + 0x4c8) == (longlong *)0x0) ||
         (cVar3 = (**(code **)(**(longlong **)(param_1 + 0x4c8) + 0x48))(), cVar3 == '\0')) {
        plVar16 = plVar13;
        if ((*(longlong **)(param_1 + 0x1d0) != (longlong *)0x0) &&
           (cVar3 = (**(code **)(**(longlong **)(param_1 + 0x1d0) + 0x48))(),
           plVar16 = (longlong *)0x0, cVar3 != '\0')) {
          lVar2 = *(longlong *)(param_1 + 0x1d0);
          plVar16 = *(longlong **)(lVar2 + 0x90);
          if ((plVar16 == (longlong *)0x0) ||
             (cVar3 = (**(code **)(*plVar16 + 0x48))(), cVar3 == '\0')) {
            plVar16 = (longlong *)0x0;
          }
          else {
            plVar16 = *(longlong **)(*(longlong *)(lVar2 + 0x90) + 0x10);
          }
        }
      }
      else {
        plVar16 = *(longlong **)(param_1 + 0x4c8);
      }
      if (*(longlong **)(param_1 + 0x4c8) == (longlong *)0x0) {
        bVar18 = false;
      }
      else {
        cVar3 = (**(code **)(**(longlong **)(param_1 + 0x4c8) + 0x48))();
        bVar18 = cVar3 != '\0';
      }
      if (plVar11 <= (longlong *)(param_1 + 0x490)) {
        do {
          if (*plVar11 != 0) {
            FUN_1415360d0(*plVar11,plVar16,bVar18);
          }
          plVar11 = plVar11 + 1;
          plVar13 = (longlong *)((longlong)plVar13 + 1);
        } while (plVar13 != plVar10);
      }
    }
  }
  return;
}

