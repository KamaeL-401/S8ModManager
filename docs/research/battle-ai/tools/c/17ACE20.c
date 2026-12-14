
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417ace20(longlong *param_1,longlong *param_2,longlong *param_3,char param_4,
                  ulonglong param_5)

{
  undefined4 *puVar1;
  code *pcVar2;
  char cVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  uint uVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  longlong *plVar11;
  undefined1 uVar12;
  longlong lVar13;
  longlong lVar14;
  undefined8 *puVar15;
  longlong *plVar16;
  int iVar17;
  int iVar18;
  longlong *plVar19;
  longlong *plVar20;
  longlong *plVar21;
  longlong *plVar22;
  longlong *plStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  ulonglong uStack_80;
  undefined8 *puStack_78;
  undefined8 *puStack_70;
  undefined8 *puStack_68;
  undefined8 uStack_60;
  undefined1 auStack_58 [32];
  
  uStack_60 = 0xfffffffffffffffe;
  if (*param_1 == param_1[1]) {
    return;
  }
  if (param_2 == (longlong *)0x0) {
    return;
  }
  cVar3 = (**(code **)(*param_2 + 0x48))(param_2);
  if (cVar3 == '\0') {
    return;
  }
  puStack_78 = (undefined8 *)0x0;
  puStack_70 = (undefined8 *)0x0;
  plVar22 = (longlong *)0x0;
  puStack_68 = (undefined8 *)0x0;
  lVar14 = param_1[1];
  lVar13 = *param_1;
  uVar8 = lVar14 - lVar13 >> 3;
  if (uVar8 != 0) {
    if (0xaaaaaaaaaaaaaaa < uVar8) goto LAB_1417ad650;
    FUN_14059cc70(&puStack_78,uVar8);
    lVar14 = param_1[1];
    lVar13 = *param_1;
  }
  uVar8 = lVar14 - lVar13 >> 3;
  if ((ulonglong)(param_3[2] - *param_3 >> 2) < uVar8) {
    if (0x3fffffffffffffff < uVar8) {
      FUN_14001d610();
LAB_1417ad650:
      FUN_14001d610();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    FUN_14001d830(param_3,uVar8);
    lVar14 = param_1[1];
    lVar13 = *param_1;
  }
  iVar17 = 0;
  plVar19 = plVar22;
  if (lVar14 - lVar13 >> 3 != 0) {
    do {
      plVar21 = *(longlong **)(lVar13 + (longlong)plVar19);
      if ((((param_2 == plVar21) || (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 == '\0')
           ) || (plVar21 == (longlong *)0x0)) ||
         (cVar3 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar3 == '\0')) {
        cVar3 = '\0';
        cVar4 = -100;
      }
      else {
        cVar3 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)param_2[1],(short)plVar21[1]);
        cVar4 = FUN_1417b0ab0(cVar3);
      }
      uStack_88 = CONCAT44((int)cVar3,(undefined4)uStack_88);
      uStack_88 = CONCAT71(uStack_88._1_7_,cVar4);
      uStack_90 = plVar21;
      if (((cVar4 == '\x06') && (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 != '\0')) &&
         (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
        if (((ushort)(*(ushort *)(plVar21 + 1) - 1) < 0x1450) &&
           (iVar18 = *(int *)(_DAT_142e98bc8 + 0x226078 + (ulonglong)*(ushort *)(plVar21 + 1) * 4),
           iVar18 != -1)) {
          uVar12 = *(undefined1 *)((longlong)iVar18 + 0x6ad0 + _DAT_142e98bc8);
        }
        else {
          uVar12 = 0;
        }
        uStack_88 = (ulonglong)CONCAT14(uVar12,(undefined4)uStack_88);
      }
      uStack_80 = uStack_80 & 0xffffffff00000000;
      if (puStack_68 == puStack_70) {
        FUN_1405a1250(&puStack_78,puStack_70,&uStack_90);
      }
      else {
        *(undefined4 *)puStack_70 = (undefined4)uStack_90;
        *(undefined4 *)((longlong)puStack_70 + 4) = uStack_90._4_4_;
        *(undefined4 *)(puStack_70 + 1) = (undefined4)uStack_88;
        *(undefined4 *)((longlong)puStack_70 + 0xc) = uStack_88._4_4_;
        puStack_70[2] = uStack_80;
        puStack_70 = puStack_70 + 3;
      }
      plStack_98 = (longlong *)((ulonglong)plStack_98 & 0xffffffff00000000);
      puVar1 = (undefined4 *)param_3[1];
      if ((undefined4 *)param_3[2] == puVar1) {
        FUN_1400342b0(param_3,puVar1,&plStack_98);
      }
      else {
        *puVar1 = 0;
        param_3[1] = param_3[1] + 4;
      }
      iVar17 = iVar17 + 1;
      lVar13 = *param_1;
      plVar19 = plVar19 + 1;
    } while ((ulonglong)(longlong)iVar17 < (ulonglong)(param_1[1] - lVar13 >> 3));
  }
  FUN_14174fe10(param_1,param_2,param_3,&puStack_78);
  if (param_4 == '\0') {
    uVar9 = FUN_14059c3a0(auStack_58,&puStack_78);
    FUN_14174f080(uVar9,param_2,*(undefined1 *)((longlong)param_1 + 0x2b),
                  *(undefined1 *)((longlong)param_1 + 0x2d),
                  *(undefined1 *)((longlong)param_1 + 0x29),param_5);
    puVar10 = puStack_70;
    puVar15 = puStack_78;
    if (*(char *)((longlong)param_1 + 0x2a) != '\0') {
      for (; puVar15 != puVar10; puVar15 = puVar15 + 3) {
        uStack_90 = (longlong *)*puVar15;
        uStack_88 = puVar15[1];
        uStack_80 = puVar15[2];
        if ((char)uStack_88 == '\x06') {
          cVar3 = (**(code **)(*param_2 + 0x48))(param_2);
          if ((cVar3 != '\0') && (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
            if ((ushort)(*(ushort *)(uStack_90 + 1) - 1) < 0x1450) {
              iVar17 = *(int *)(_DAT_142e98bc8 + 0x226078 +
                               (ulonglong)*(ushort *)(uStack_90 + 1) * 4);
              lVar14 = (longlong)iVar17;
              if (iVar17 != -1) {
                if ((int)uStack_80 < 1) {
                  if (iVar17 == -1) {
                    bVar6 = 0;
                  }
                  else {
                    bVar6 = *(byte *)(lVar14 + 0x6ad0 + _DAT_142e98bc8);
                  }
                  iVar18 = (int)uStack_80;
                  if ((int)(uint)bVar6 < -(int)uStack_80) {
                    if (iVar17 == -1) {
                      uVar7 = 0;
                    }
                    else {
                      uVar7 = (uint)*(byte *)(lVar14 + 0x6ad0 + _DAT_142e98bc8);
                    }
                    iVar18 = -uVar7;
                  }
                  if (iVar17 == -1) {
                    cVar3 = '\0';
                  }
                  else {
                    cVar3 = *(char *)(lVar14 + 0x6ad0 + _DAT_142e98bc8);
                  }
                  bVar6 = cVar3 + (char)iVar18;
                  if (iVar17 != -1) {
                    if (100 < bVar6) {
                      bVar6 = 100;
                    }
                    *(byte *)(lVar14 + 0x6ad0 + _DAT_142e98bc8) = bVar6;
                  }
                }
                else {
                  if (iVar17 == -1) {
                    bVar6 = 0;
                  }
                  else {
                    bVar6 = *(byte *)(lVar14 + 0x6ad0 + _DAT_142e98bc8);
                  }
                  bVar5 = (byte)((uint)bVar6 + (int)uStack_80);
                  if (100 < (uint)bVar6 + (int)uStack_80) {
                    bVar5 = 100;
                  }
                  if (iVar17 != -1) {
                    if (100 < bVar5) {
                      bVar5 = 100;
                    }
                    *(byte *)(lVar14 + 0x6ad0 + _DAT_142e98bc8) = bVar5;
                  }
                }
              }
            }
          }
        }
        else {
          FUN_1416e91f0(_DAT_142e98bc8 + 0x72c8,(short)param_2[1],(short)uStack_90[1],
                        uStack_80 & 0xff);
        }
      }
    }
    plVar19 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    plStack_98 = plVar19;
    if ((param_2 == plVar19) || (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 == '\0')) {
      puVar15 = (undefined8 *)*param_1;
      if (puVar15 != (undefined8 *)param_1[1]) {
        do {
          param_5 = param_5 & 0xffffffffffffff00;
          FUN_141760c40(3,plVar19,*puVar15,0,0,param_5);
          puVar15 = puVar15 + 1;
        } while (puVar15 != (undefined8 *)param_1[1]);
      }
    }
    else {
      for (puVar15 = (undefined8 *)*param_1; puVar15 != (undefined8 *)param_1[1];
          puVar15 = puVar15 + 1) {
        if ((longlong *)*puVar15 == plVar19) {
          FUN_141760c40(CONCAT71((int7)((ulonglong)param_1[1] >> 8),3),param_2,plVar19,0,0,
                        param_5 & 0xffffffffffffff00);
          break;
        }
      }
    }
    plVar21 = (longlong *)(_DAT_142e98bc8 + 0x57ae38);
    plVar16 = (longlong *)
              ((ulonglong)((longlong)(_DAT_142e98bc8 + 0x580bf8U) + (7 - (longlong)plVar21)) >> 3);
    if ((longlong *)(_DAT_142e98bc8 + 0x580bf8U) < plVar21) {
      plVar16 = plVar22;
    }
    plVar20 = plVar22;
    if (plVar16 != (longlong *)0x0) {
      do {
        plVar19 = (longlong *)*plVar21;
        if ((((plVar19 != (longlong *)0x0) &&
             (cVar3 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar3 != '\0')) &&
            ((char)plVar19[1] == '\x04')) &&
           ((param_2 == (longlong *)plVar19[2] || (param_2 == (longlong *)plVar19[3])))) {
          lVar14 = FUN_141711720(plVar19,param_2);
          for (plVar19 = (longlong *)*param_1; plVar19 != (longlong *)param_1[1];
              plVar19 = plVar19 + 1) {
            if (*plVar19 == lVar14) {
              plVar19 = plVar22;
              if ((ushort)(*(ushort *)(param_2 + 1) - 1) < 0x1450) {
                plVar19 = *(longlong **)
                           (_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)*(ushort *)(param_2 + 1) * 8);
              }
              FUN_14174a6e0(plVar19,lVar14,1);
              break;
            }
          }
        }
        plVar21 = plVar21 + 1;
        plVar20 = (longlong *)((longlong)plVar20 + 1);
        plVar19 = plStack_98;
      } while (plVar20 != plVar16);
    }
    if ((plVar19 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar3 != '\0')) {
      cVar3 = (**(code **)(*param_2 + 0x48))(param_2);
      if ((cVar3 == '\0') || (param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
        puVar15 = (undefined8 *)param_1[1];
        puVar10 = (undefined8 *)*param_1;
        if (puVar10 == puVar15) goto LAB_1417ad613;
        do {
          if ((longlong *)*puVar10 == plVar19) break;
          puVar10 = puVar10 + 1;
        } while (puVar10 != puVar15);
        if (puVar10 == puVar15) goto LAB_1417ad613;
      }
      plVar21 = plVar22;
      if (((int)param_1[3] != 0) && (plVar21 = (longlong *)0x0, (int)param_1[3] == 1)) {
        plVar21 = (longlong *)0x4;
      }
      cVar3 = (**(code **)(*param_2 + 0x48))(param_2);
      if ((cVar3 == '\0') || (param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
        if ((ushort)(*(ushort *)(param_2 + 1) - 1) < 0x1450) {
          plVar22 = *(longlong **)
                     (_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)*(ushort *)(param_2 + 1) * 8);
        }
        FUN_141726df0(plVar22,plVar21);
        if ((*(uint *)(plVar22 + 100) & 0x10000) != 0) {
          if (((plVar19 != plVar22) &&
              (cVar3 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar3 != '\0')) &&
             (plVar21 = plVar22, cVar3 = (**(code **)(*plVar22 + 0x48))(plVar22),
             lVar14 = _DAT_142e98bc8, cVar3 != '\0')) {
            if ((((short)plVar19[1] == (short)plVar22[1]) ||
                (uVar7 = func_0x000141706e30(), (int)uVar7 < 0)) || (0x18bba3 < uVar7)) {
              uVar8 = (ulonglong)plVar21 & 0xffffffffffffff00;
            }
            else {
              uVar8 = (ulonglong)*(byte *)((longlong)(int)uVar7 + 0x73b8 + lVar14);
            }
            cVar3 = FUN_1417b0ab0(uVar8);
            if ('\x02' < cVar3) goto LAB_1417ad613;
          }
          *(uint *)(plVar22 + 100) = *(uint *)(plVar22 + 100) & 0xfffeffff;
        }
      }
      else {
        puVar15 = (undefined8 *)*param_1;
        plStack_98 = (longlong *)((ulonglong)(param_1[1] + (7 - (longlong)puVar15)) >> 3);
        if ((undefined8 *)param_1[1] < puVar15) {
          plStack_98 = plVar22;
        }
        plVar19 = plVar22;
        if (plStack_98 != (longlong *)0x0) {
          do {
            plVar16 = (longlong *)*puVar15;
            plVar20 = plVar22;
            if ((ushort)(*(ushort *)(plVar16 + 1) - 1) < 0x1450) {
              plVar20 = *(longlong **)
                         (_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)*(ushort *)(plVar16 + 1) * 8);
            }
            FUN_141726df0(plVar20,plVar21);
            if ((*(uint *)(plVar20 + 100) & 0x10000) != 0) {
              if (((plVar16 != param_2) &&
                  (cVar3 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar3 != '\0')) &&
                 (plVar11 = param_2, cVar3 = (**(code **)(*param_2 + 0x48))(param_2),
                 lVar14 = _DAT_142e98bc8, cVar3 != '\0')) {
                if ((((short)plVar16[1] == (short)param_2[1]) ||
                    (uVar7 = func_0x000141706e30(), (int)uVar7 < 0)) || (0x18bba3 < uVar7)) {
                  uVar8 = (ulonglong)plVar11 & 0xffffffffffffff00;
                }
                else {
                  uVar8 = (ulonglong)*(byte *)((longlong)(int)uVar7 + 0x73b8 + lVar14);
                }
                cVar3 = FUN_1417b0ab0(uVar8);
                if ('\x02' < cVar3) goto LAB_1417ad554;
              }
              *(uint *)(plVar20 + 100) = *(uint *)(plVar20 + 100) & 0xfffeffff;
            }
LAB_1417ad554:
            puVar15 = puVar15 + 1;
            plVar19 = (longlong *)((longlong)plVar19 + 1);
          } while (plVar19 != plStack_98);
        }
      }
    }
  }
LAB_1417ad613:
  puVar15 = puStack_78;
  if (puStack_78 != (undefined8 *)0x0) {
    lVar14 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar14 + 0x28) + 0x58))(*(longlong **)(lVar14 + 0x28),puVar15);
  }
  return;
}

