
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141e90d90(longlong param_1,longlong param_2,char param_3)

{
  undefined2 uVar1;
  uint *puVar2;
  code *pcVar3;
  longlong *plVar4;
  int *piVar5;
  bool bVar6;
  char cVar7;
  uint uVar8;
  longlong lVar9;
  ulonglong uVar10;
  undefined8 uVar11;
  longlong *plVar12;
  undefined8 *puVar13;
  longlong lVar14;
  longlong *plVar15;
  longlong *plVar16;
  longlong lVar17;
  longlong *plVar18;
  ulonglong uVar19;
  int iVar20;
  uint uVar21;
  int aiStackX_8 [4];
  undefined4 auStackX_20 [2];
  undefined8 uStack_40;
  
  uStack_40 = 0x141e90daa;
  lVar9 = FUN_141229490();
  lVar9 = -lVar9;
  *(ulonglong *)(&stack0x00002028 + lVar9) =
       _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar9);
  uVar19 = 0;
  (&stack0xfffffffffffffff8)[lVar9] = param_3;
  *(longlong *)((longlong)auStackX_20 + lVar9 + -0x20) = param_2;
  *(undefined4 *)((longlong)aiStackX_8 + lVar9) = 9;
  plVar16 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  puVar2 = *(uint **)(param_2 + 8);
  *(undefined4 *)((longlong)aiStackX_8 + lVar9 + 4) = 0xc;
  *(undefined4 *)((longlong)aiStackX_8 + lVar9 + 8) = 0xf;
  *(undefined4 *)(&stack0x00000018 + lVar9) = 10;
  *(undefined4 *)(&stack0x0000001c + lVar9) = 0xd;
  *(undefined4 *)((longlong)auStackX_20 + lVar9) = 0x10;
  if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141e90e3f:
    plVar18 = (longlong *)0x0;
  }
  else {
    uVar21 = *puVar2;
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar21)) goto LAB_141e90e3f;
    plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
  }
  if (plVar18 == (longlong *)0x0) {
LAB_141e910b2:
    do {
      uVar10 = uVar19;
      if (param_3 == '\0') {
        uVar10 = 0;
        if ((uint)uVar19 < 3) {
          uVar10 = uVar19;
        }
        iVar20 = *(int *)((longlong)aiStackX_8 + uVar10 * 4 + lVar9);
        lVar17 = (longlong)iVar20;
        if ((-1 < iVar20) && (iVar20 < *(int *)(param_1 + 0x150))) {
          *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e911d8;
          plVar16 = (longlong *)FUN_141d15440(param_1 + 0x140);
          if (plVar16 == (longlong *)0x0) {
            if (*(longlong *)(param_1 + 0x180) != 0) {
              puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
              if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141e91217:
                puVar13 = (undefined8 *)0x0;
              }
              else {
                uVar21 = *puVar2;
                if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar21)) goto LAB_141e91217;
                puVar13 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
              }
              for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
                piVar5 = (int *)*puVar13;
                if ((piVar5 != (int *)0x0) && (*piVar5 == (int)lVar17)) {
                  plVar16 = *(longlong **)(piVar5 + 2);
                  goto LAB_141e9123b;
                }
              }
            }
            plVar16 = (longlong *)0x0;
          }
LAB_141e9123b:
          plVar18 = *(longlong **)(*(longlong *)(param_1 + 0x148) + lVar17 * 8);
          if (plVar18 != (longlong *)0x0) {
            pcVar3 = *(code **)(*plVar18 + 0x88);
            *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91259;
            puVar13 = (undefined8 *)(*pcVar3)(plVar18,0,0);
            if (*(char *)((longlong)plVar18 + 0x112) == '\x01') {
              pcVar3 = *(code **)*puVar13;
              *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9126a;
              lVar17 = (*pcVar3)(puVar13);
              if (lVar17 == 0) goto LAB_141e91276;
            }
            *(uint *)((longlong)plVar18 + 0x104) = *(uint *)((longlong)plVar18 + 0x104) | 0x40;
          }
LAB_141e91276:
          if (plVar16 != (longlong *)0x0) {
            pcVar3 = *(code **)(*plVar16 + 0x108);
            *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e91289;
            (*pcVar3)(plVar16,0);
          }
        }
        param_3 = (&stack0xfffffffffffffff8)[lVar9];
      }
      else {
        iVar20 = (uint)uVar19 + 0x18;
        if ((-1 < iVar20) && (iVar20 < *(int *)(param_1 + 0x150))) {
          *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e910e8;
          plVar16 = (longlong *)FUN_141d15440(param_1 + 0x140);
          if (plVar16 == (longlong *)0x0) {
            if (*(longlong *)(param_1 + 0x180) != 0) {
              puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
              if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141e91127:
                puVar13 = (undefined8 *)0x0;
              }
              else {
                uVar21 = *puVar2;
                if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar21)) goto LAB_141e91127;
                puVar13 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
              }
              for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
                piVar5 = (int *)*puVar13;
                if ((piVar5 != (int *)0x0) && (*piVar5 == iVar20)) {
                  plVar16 = *(longlong **)(piVar5 + 2);
                  goto LAB_141e91147;
                }
              }
            }
            plVar16 = (longlong *)0x0;
          }
LAB_141e91147:
          plVar18 = *(longlong **)(*(longlong *)(param_1 + 0x148) + (longlong)iVar20 * 8);
          if (plVar18 != (longlong *)0x0) {
            pcVar3 = *(code **)(*plVar18 + 0x88);
            *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91168;
            puVar13 = (undefined8 *)(*pcVar3)(plVar18,0);
            if (*(char *)((longlong)plVar18 + 0x112) == '\x01') {
              pcVar3 = *(code **)*puVar13;
              *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91179;
              lVar17 = (*pcVar3)(puVar13);
              if (lVar17 == 0) goto LAB_141e91185;
            }
            *(uint *)((longlong)plVar18 + 0x104) = *(uint *)((longlong)plVar18 + 0x104) | 0x40;
          }
LAB_141e91185:
          if (plVar16 != (longlong *)0x0) {
            pcVar3 = *(code **)(*plVar16 + 0x108);
            *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9119c;
            (*pcVar3)(plVar16,0);
          }
        }
      }
      if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
        *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e912aa;
        cVar7 = FUN_1416ac280();
      }
      if (cVar7 == '\x01') {
        plVar16 = *(longlong **)(param_1 + 0x1d8 + uVar10 * 8);
      }
      else {
        plVar16 = *(longlong **)(param_1 + 0x1c0 + uVar10 * 8);
      }
      if (plVar16 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plVar16 + 600);
        *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e912df;
        (*pcVar3)(plVar16,0x896);
      }
      if (param_3 == '\0') {
        iVar20 = *(int *)(&stack0x00000018 + uVar10 * 4 + lVar9);
        lVar17 = (longlong)iVar20;
        if ((iVar20 < 0) || (*(int *)(param_1 + 0x150) <= iVar20)) goto LAB_141e9145e;
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e913a9;
        plVar16 = (longlong *)FUN_141d15440(param_1 + 0x140);
        if (plVar16 == (longlong *)0x0) {
          if (*(longlong *)(param_1 + 0x180) != 0) {
            puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
            if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141e913e8:
              puVar13 = (undefined8 *)0x0;
            }
            else {
              uVar21 = *puVar2;
              if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar21)) goto LAB_141e913e8;
              puVar13 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
            }
            for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
              piVar5 = (int *)*puVar13;
              if ((piVar5 != (int *)0x0) && (*piVar5 == (int)lVar17)) {
                plVar16 = *(longlong **)(piVar5 + 2);
                goto LAB_141e9140b;
              }
            }
          }
          plVar16 = (longlong *)0x0;
        }
LAB_141e9140b:
        plVar18 = *(longlong **)(*(longlong *)(param_1 + 0x148) + lVar17 * 8);
        if (plVar18 != (longlong *)0x0) goto LAB_141e91418;
LAB_141e9144b:
        if (plVar16 != (longlong *)0x0) {
          pcVar3 = *(code **)(*plVar16 + 0x108);
          *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e9145e;
          (*pcVar3)(plVar16,0);
        }
      }
      else {
        iVar20 = (int)uVar10 + 0x15;
        if ((-1 < iVar20) && (iVar20 < *(int *)(param_1 + 0x150))) {
          *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91306;
          plVar16 = (longlong *)FUN_141d15440(param_1 + 0x140);
          if (plVar16 == (longlong *)0x0) {
            if (*(longlong *)(param_1 + 0x180) != 0) {
              puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
              if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141e91345:
                puVar13 = (undefined8 *)0x0;
              }
              else {
                uVar21 = *puVar2;
                if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar21)) goto LAB_141e91345;
                puVar13 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
              }
              for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
                piVar5 = (int *)*puVar13;
                if ((piVar5 != (int *)0x0) && (*piVar5 == iVar20)) {
                  plVar16 = *(longlong **)(piVar5 + 2);
                  plVar18 = *(longlong **)(*(longlong *)(param_1 + 0x148) + (longlong)iVar20 * 8);
                  goto LAB_141e91418;
                }
              }
            }
            plVar16 = (longlong *)0x0;
          }
          plVar18 = *(longlong **)(*(longlong *)(param_1 + 0x148) + (longlong)iVar20 * 8);
LAB_141e91418:
          if (plVar18 != (longlong *)0x0) {
            pcVar3 = *(code **)(*plVar18 + 0x88);
            *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9142e;
            puVar13 = (undefined8 *)(*pcVar3)(plVar18,0);
            if (*(char *)((longlong)plVar18 + 0x112) == '\x01') {
              pcVar3 = *(code **)*puVar13;
              *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9143f;
              lVar17 = (*pcVar3)(puVar13);
              if (lVar17 == 0) goto LAB_141e9144b;
            }
            *(uint *)((longlong)plVar18 + 0x104) = *(uint *)((longlong)plVar18 + 0x104) | 0x40;
          }
          goto LAB_141e9144b;
        }
      }
LAB_141e9145e:
      uVar21 = (int)uVar10 + 1;
      uVar19 = (ulonglong)uVar21;
    } while (uVar21 < 3);
  }
  else {
    do {
      plVar15 = (longlong *)*plVar18;
      if (plVar15 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plVar15 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90e65;
        cVar7 = (*pcVar3)(plVar15);
        if (cVar7 != '\0') {
          pcVar3 = *(code **)(*plVar15 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90e76;
          cVar7 = (*pcVar3)(plVar15);
          if ((cVar7 == '\0') || (plVar15 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
LAB_141e90ebc:
            if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
              *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e90ed8;
              cVar7 = FUN_1416ac280();
            }
            if (cVar7 == '\x01') {
              plVar12 = *(longlong **)(param_1 + 0x1d8 + uVar19 * 8);
            }
            else {
              plVar12 = *(longlong **)(param_1 + 0x1c0 + uVar19 * 8);
            }
            if (plVar12 != (longlong *)0x0) {
              uVar1 = *(undefined2 *)((longlong)plVar15 + 0x2e);
              pcVar3 = *(code **)(*plVar12 + 600);
              *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e90f00;
              (*pcVar3)(plVar12,uVar1);
            }
            if (param_3 == '\0') {
              uVar10 = 0;
              if ((uint)uVar19 < 3) {
                uVar10 = uVar19;
              }
              iVar20 = *(int *)((longlong)aiStackX_8 + uVar10 * 4 + lVar9);
            }
            else {
              iVar20 = (uint)uVar19 + 0x18;
              uVar10 = uVar19;
            }
            lVar17 = param_1 + 0x140;
            *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90f2c;
            uVar11 = FUN_141713db0(plVar15);
            *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90f3f;
            FUN_141d17190(lVar17,iVar20,uVar11,1);
            if ((-1 < iVar20) && (iVar20 < *(int *)(param_1 + 0x150))) {
              *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90f52;
              plVar12 = (longlong *)FUN_141d15440(lVar17,iVar20);
              if (plVar12 == (longlong *)0x0) {
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90f62;
                plVar12 = (longlong *)func_0x000141d15980(lVar17);
              }
              plVar4 = *(longlong **)(*(longlong *)(param_1 + 0x148) + (longlong)iVar20 * 8);
              if (plVar4 != (longlong *)0x0) {
                pcVar3 = *(code **)(*plVar4 + 0x88);
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90f87;
                puVar13 = (undefined8 *)(*pcVar3)(plVar4,0,0);
                if (*(char *)((longlong)plVar4 + 0x112) == '\x01') {
                  pcVar3 = *(code **)*puVar13;
                  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90f98;
                  lVar14 = (*pcVar3)(puVar13);
                  if (lVar14 == 0) goto LAB_141e90fa4;
                }
                *(uint *)((longlong)plVar4 + 0x104) =
                     *(uint *)((longlong)plVar4 + 0x104) & 0xffffffbf;
              }
LAB_141e90fa4:
              if (plVar12 != (longlong *)0x0) {
                pcVar3 = *(code **)(*plVar12 + 0x108);
                *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e90fba;
                (*pcVar3)(plVar12,1);
              }
            }
            param_3 = (&stack0xfffffffffffffff8)[lVar9];
            if (param_3 == '\0') {
              if (plVar16 == (longlong *)0x0) {
LAB_141e9107e:
                uVar11 = 0;
              }
              else {
                pcVar3 = *(code **)(*plVar16 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91034;
                cVar7 = (*pcVar3)(plVar16);
                if (cVar7 == '\0') goto LAB_141e9107e;
                pcVar3 = *(code **)(*plVar15 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91041;
                cVar7 = (*pcVar3)(plVar15);
                if (cVar7 == '\0') goto LAB_141e9107e;
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91057;
                plVar15 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar16,plVar15);
                if (plVar15 == (longlong *)0x0) goto LAB_141e9107e;
                pcVar3 = *(code **)(*plVar15 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91068;
                cVar7 = (*pcVar3)(plVar15);
                if (((cVar7 == '\0') || ((char)plVar15[3] != '\x02')) ||
                   (uVar11 = 1, (*(byte *)((longlong)plVar15 + 0x19) & 1) != 0)) goto LAB_141e9107e;
              }
              iVar20 = *(int *)(&stack0x00000018 + uVar10 * 4 + lVar9);
            }
            else {
              if (plVar16 == (longlong *)0x0) {
LAB_141e9101c:
                uVar11 = 0;
              }
              else {
                pcVar3 = *(code **)(*plVar16 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90fd2;
                cVar7 = (*pcVar3)(plVar16);
                if (cVar7 == '\0') goto LAB_141e9101c;
                pcVar3 = *(code **)(*plVar15 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90fdf;
                cVar7 = (*pcVar3)(plVar15);
                if (cVar7 == '\0') goto LAB_141e9101c;
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90ff5;
                plVar15 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar16,plVar15);
                if (plVar15 == (longlong *)0x0) goto LAB_141e9101c;
                pcVar3 = *(code **)(*plVar15 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91006;
                cVar7 = (*pcVar3)(plVar15);
                if (((cVar7 == '\0') || ((char)plVar15[3] != '\x02')) ||
                   (uVar11 = 1, (*(byte *)((longlong)plVar15 + 0x19) & 1) != 0)) goto LAB_141e9101c;
              }
              iVar20 = (int)uVar10 + 0x15;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9108e;
            FUN_141d174b0(lVar17,iVar20,uVar11);
            uVar21 = (int)uVar10 + 1;
            uVar19 = (ulonglong)uVar21;
            if (2 < uVar21) goto LAB_141e9146b;
          }
          else if (*(longlong **)(param_1 + 0x228) != (longlong *)0x0) {
            pcVar3 = *(code **)(**(longlong **)(param_1 + 0x228) + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e90ea0;
            cVar7 = (*pcVar3)();
            if ((cVar7 != '\0') &&
               (*(longlong **)(*(longlong *)(param_1 + 0x228) + 0x98) == plVar15))
            goto LAB_141e90ebc;
          }
        }
      }
      plVar18 = (longlong *)plVar18[1];
    } while (plVar18 != (longlong *)0x0);
    if ((uint)uVar19 < 3) goto LAB_141e910b2;
  }
LAB_141e9146b:
  lVar17 = *(longlong *)((longlong)auStackX_20 + lVar9 + -0x20);
  uVar21 = 0x14000;
  puVar2 = *(uint **)(lVar17 + 8);
  if (puVar2 == (uint *)0x0) {
    uVar19 = 0x14000;
  }
  else {
    uVar19 = (ulonglong)*puVar2;
  }
  plVar16 = (longlong *)(param_1 + 0x140);
  bVar6 = 3 < *(ulonglong *)(_DAT_1434c8648 + uVar19 * 8);
  if (param_3 == '\0') {
    if (*(int *)(param_1 + 0x150) < 0x12) goto LAB_141e91637;
    iVar20 = 0x11;
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9159a;
    plVar18 = (longlong *)FUN_141d15440(plVar16);
    if (plVar18 == (longlong *)0x0) {
      if (*(longlong *)(param_1 + 0x180) != 0) {
        puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
        if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141e915d9:
          puVar13 = (undefined8 *)0x0;
        }
        else {
          uVar8 = *puVar2;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar8)) goto LAB_141e915d9;
          puVar13 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
        }
        for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
          piVar5 = (int *)*puVar13;
          if ((piVar5 != (int *)0x0) && (*piVar5 == iVar20)) {
            plVar18 = *(longlong **)(piVar5 + 2);
            plVar15 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0x88);
            goto LAB_141e91532;
          }
        }
      }
      plVar18 = (longlong *)0x0;
    }
    plVar15 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0x88);
LAB_141e91532:
    if (plVar15 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar15 + 0x88);
      *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9154c;
      puVar13 = (undefined8 *)(*pcVar3)(plVar15,0,0);
      if (*(char *)((longlong)plVar15 + 0x112) == '\x01') {
        pcVar3 = *(code **)*puVar13;
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9155d;
        lVar14 = (*pcVar3)(puVar13);
        if (lVar14 == 0) goto LAB_141e91624;
      }
      if (bVar6) {
        uVar8 = *(uint *)((longlong)plVar15 + 0x104) & 0xffffffbf;
      }
      else {
        uVar8 = *(uint *)((longlong)plVar15 + 0x104) | 0x40;
      }
      *(uint *)((longlong)plVar15 + 0x104) = uVar8;
    }
LAB_141e91624:
    if (plVar18 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar18 + 0x108);
      *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e91637;
      (*pcVar3)(plVar18,bVar6);
    }
  }
  else if (0x1b < *(int *)(param_1 + 0x150)) {
    iVar20 = 0x1b;
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e914c5;
    plVar18 = (longlong *)FUN_141d15440(plVar16);
    if (plVar18 == (longlong *)0x0) {
      if (*(longlong *)(param_1 + 0x180) != 0) {
        puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
        if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141e91504:
          puVar13 = (undefined8 *)0x0;
        }
        else {
          uVar8 = *puVar2;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar8)) goto LAB_141e91504;
          puVar13 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
        }
        for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
          piVar5 = (int *)*puVar13;
          if ((piVar5 != (int *)0x0) && (*piVar5 == iVar20)) {
            plVar18 = *(longlong **)(piVar5 + 2);
            goto LAB_141e91527;
          }
        }
      }
      plVar18 = (longlong *)0x0;
    }
LAB_141e91527:
    plVar15 = *(longlong **)(*(longlong *)(param_1 + 0x148) + 0xd8);
    goto LAB_141e91532;
  }
LAB_141e91637:
  puVar2 = *(uint **)(lVar17 + 8);
  if (puVar2 == (uint *)0x0) {
    uVar8 = 0x14000;
  }
  else {
    uVar8 = *puVar2;
  }
  if (*(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar8 * 8) < 4) goto LAB_141e917e2;
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9166d;
  FUN_14124e4c0(&stack0x00000028 + lVar9,0,0x2000);
  if (puVar2 != (uint *)0x0) {
    uVar21 = *puVar2;
  }
  lVar17 = *(longlong *)(_DAT_1434c8648 + (ulonglong)uVar21 * 8);
  lVar14 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar14 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x217 + _DAT_142c643a0 +
                      (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e916cb;
  uVar11 = FUN_140014c70();
  *(longlong *)(&stack0xffffffffffffffe8 + lVar9) = lVar17 + -3;
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e916e6;
  FUN_140014c50(uVar11,&stack0x00000028 + lVar9,0x2000,lVar14);
  if ((&stack0xfffffffffffffff8)[lVar9] == '\0') {
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91749;
    plVar18 = (longlong *)FUN_141d15440(plVar16,0x11);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e91759;
    uVar11 = FUN_141d0de10(plVar16);
    if ((0x11 < *(int *)(param_1 + 0x150)) &&
       (lVar17 = *(longlong *)(*(longlong *)(param_1 + 0x148) + 0x88), lVar17 != 0)) {
      *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e9177a;
      FUN_141d154e0(lVar17,uVar11);
    }
    if (plVar18 == (longlong *)0x0) goto LAB_141e917e2;
    iVar20 = *(int *)(*plVar16 + 0x660);
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e916fa;
    plVar18 = (longlong *)FUN_141d15440(plVar16,0x1b);
    *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e9170a;
    uVar11 = FUN_141d0de10(plVar16);
    if ((0x1b < *(int *)(param_1 + 0x150)) &&
       (lVar17 = *(longlong *)(*(longlong *)(param_1 + 0x148) + 0xd8), lVar17 != 0)) {
      *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e9172b;
      FUN_141d154e0(lVar17,uVar11);
    }
    if (plVar18 == (longlong *)0x0) goto LAB_141e917e2;
    iVar20 = *(int *)(*plVar16 + 0xa20);
  }
  if (iVar20 != 10) {
    if (iVar20 < 0x11) goto LAB_141e917e2;
    if (0x13 < iVar20) {
      if (iVar20 == 0x15) {
        lVar17 = plVar18[0x28];
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e917c0;
        FUN_141d154e0(lVar17,uVar11);
        if (*(int *)((longlong)plVar18 + 0x14c) != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e917d1;
          FUN_141ec2de0(plVar18);
        }
      }
      else if (iVar20 == 0x1a) {
        *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e917af;
        FUN_1416179b0(plVar18,uVar11,0);
      }
      goto LAB_141e917e2;
    }
  }
  pcVar3 = *(code **)(*plVar18 + 0x298);
  *(undefined1 **)((longlong)&uStack_40 + lVar9) = &LAB_141e917e2;
  (*pcVar3)(plVar18,uVar11);
LAB_141e917e2:
  *(undefined8 *)((longlong)&uStack_40 + lVar9) = 0x141e917f2;
  FUN_1412286e0(*(ulonglong *)(&stack0x00002028 + lVar9) ^
                (ulonglong)(&stack0xffffffffffffffc8 + lVar9));
  return;
}

