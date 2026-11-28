
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b8e100(longlong param_1,longlong *param_2,undefined4 param_3,char param_4,uint param_5)

{
  byte bVar1;
  ushort uVar2;
  longlong *plVar3;
  undefined2 *puVar4;
  char cVar5;
  short sVar6;
  longlong lVar7;
  longlong lVar8;
  longlong *plVar9;
  undefined8 uVar10;
  int iVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  uint uVar14;
  ulonglong uVar15;
  uint uVar16;
  ulonglong uVar17;
  short *psVar18;
  
  uVar14 = param_5;
  lVar8 = _DAT_142e98bc8;
  if (param_5 != 0) {
    sVar6 = *(short *)(param_1 + 8);
    if (sVar6 == 0xf) {
      *(undefined1 *)(_DAT_142e98bc8 + 0x1ed5a0) = 0;
      sVar6 = *(short *)(param_1 + 8);
    }
    if (sVar6 == 0x10) {
      *(undefined1 *)(lVar8 + 0x1ed5a1) = 0;
      sVar6 = *(short *)(param_1 + 8);
    }
    if (sVar6 == 0x11) {
      *(undefined1 *)(lVar8 + 0x1ed5a2) = 0;
      sVar6 = *(short *)(param_1 + 8);
    }
    if (sVar6 == 0x12) {
      *(undefined1 *)(lVar8 + 0x1ed5a3) = 0;
      sVar6 = *(short *)(param_1 + 8);
    }
    if (sVar6 == 0x13) {
      *(undefined1 *)(lVar8 + 0x1ed5a4) = 0;
      sVar6 = *(short *)(param_1 + 8);
    }
    if (sVar6 == 0x14) {
      *(undefined1 *)(lVar8 + 0x1ed5a5) = 0;
      sVar6 = *(short *)(param_1 + 8);
    }
    if (sVar6 == 0x15) {
      *(undefined1 *)(lVar8 + 0x1ed5a6) = 0;
    }
  }
  cVar5 = FUN_141b8dea0(param_1,param_3,param_5,param_4,0xfffffffffffffffe);
  if (cVar5 == '\0') {
    lVar8 = *param_2;
    if (lVar8 == 0) {
      return;
    }
    lVar7 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))(*(longlong **)(lVar7 + 0x28),lVar8);
  }
  else {
    lVar8 = FUN_1416f2b40(param_1);
    if ((*(char *)(param_1 + 0x65) == '\0') || (*(char *)(lVar8 + 0xe) != '\0')) {
      if ((*(char *)(param_1 + 0x48) == '\0') ||
         ((*(char *)(param_1 + 0x61) != '\0' && (*(char *)(lVar8 + 0xe) != '\0')))) {
        uVar15 = 0;
        param_5 = param_5 & 0xff000000;
        *(undefined1 *)(param_1 + 0x48) = 1;
        *(undefined1 *)(param_1 + 99) = 0;
        *(bool *)(param_1 + 99) = *(char *)(param_1 + 0x62) == '\x02';
        lVar8 = _DAT_142e98bc8;
        *(undefined2 *)(param_1 + 0x66) = *(undefined2 *)(_DAT_142e98bc8 + 0x72d0);
        *(undefined1 *)(param_1 + 0x68) = *(undefined1 *)(lVar8 + 0x72d2);
        if (((byte)(*(byte *)(param_1 + 0x6c) - 1) < 0xc) &&
           ((ushort)(*(short *)(param_1 + 0x6a) * 0xc + (*(byte *)(param_1 + 0x6c) - 1)) <
            (ushort)((*(byte *)(lVar8 + 0x72d2) - 1) + *(short *)(lVar8 + 0x72d0) * 0xc))) {
          *(undefined2 *)(param_1 + 0x6a) = 0;
          *(undefined1 *)(param_1 + 0x6c) = 0;
        }
        *(undefined1 *)(param_1 + 0x61) = 0;
        *(undefined2 *)(param_1 + 0x6e) = 0;
        *(undefined1 *)(param_1 + 0x70) = 0;
        *(undefined1 *)(param_1 + 0x65) = 0;
        if ((*(char *)(param_1 + 0xc) != '\x01') &&
           (bVar1 = *(byte *)(param_1 + 0x58), uVar17 = uVar15, bVar1 != 0)) {
          do {
            plVar9 = (longlong *)FUN_14170d750(param_1,uVar17);
            if ((plVar9 != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) {
              *(undefined1 *)((longlong)plVar9 + 0xfb) = 0;
              *(undefined1 *)((longlong)plVar9 + 0xf9) = 0;
              *(undefined2 *)(plVar9 + 0x20) = 0;
              *(undefined1 *)((longlong)plVar9 + 0x102) = 0;
              *(undefined2 *)((longlong)plVar9 + 0xfd) = 0;
              uVar12 = uVar15;
              do {
                iVar11 = (int)uVar12;
                *(undefined8 *)(param_1 + 0x78 + uVar12 * 8) = 0;
                if (iVar11 + 1U < 5) {
                  *(undefined8 *)(param_1 + 0x78 + (ulonglong)(iVar11 + 1U) * 8) = 0;
                }
                if (iVar11 + 2U < 5) {
                  *(undefined8 *)(param_1 + 0x78 + (ulonglong)(iVar11 + 2U) * 8) = 0;
                }
                if (iVar11 + 3U < 5) {
                  *(undefined8 *)(param_1 + 0x78 + (ulonglong)(iVar11 + 3U) * 8) = 0;
                }
                if (iVar11 + 4U < 5) {
                  *(undefined8 *)(param_1 + 0x78 + (ulonglong)(iVar11 + 4U) * 8) = 0;
                }
                uVar12 = (ulonglong)(iVar11 + 5U);
                uVar13 = uVar15;
              } while (iVar11 + 5U < 5);
              do {
                iVar11 = (int)uVar13;
                *(undefined8 *)(param_1 + 0xa0 + uVar13 * 8) = 0;
                if (iVar11 + 1U < 5) {
                  *(undefined8 *)(param_1 + 0xa0 + (ulonglong)(iVar11 + 1U) * 8) = 0;
                }
                if (iVar11 + 2U < 5) {
                  *(undefined8 *)(param_1 + 0xa0 + (ulonglong)(iVar11 + 2U) * 8) = 0;
                }
                if (iVar11 + 3U < 5) {
                  *(undefined8 *)(param_1 + 0xa0 + (ulonglong)(iVar11 + 3U) * 8) = 0;
                }
                if (iVar11 + 4U < 5) {
                  *(undefined8 *)(param_1 + 0xa0 + (ulonglong)(iVar11 + 4U) * 8) = 0;
                }
                uVar13 = (ulonglong)(iVar11 + 5U);
              } while (iVar11 + 5U < 5);
            }
            uVar16 = (int)uVar17 + 1;
            uVar17 = (ulonglong)uVar16;
          } while ((int)uVar16 < (int)(uint)bVar1);
        }
        plVar9 = (longlong *)(param_1 + 0x78);
        uVar17 = uVar15;
        do {
          uVar16 = (uint)uVar15;
          if (param_2[1] - *param_2 >> 1 == (longlong)(int)uVar16) break;
          uVar2 = *(ushort *)(*param_2 + uVar17);
          if (((((ushort)(uVar2 - 1) < 0x1450) &&
               (plVar3 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar2 * 8),
               plVar3 != (longlong *)0x0)) &&
              (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) && (uVar16 < 5)) {
            *plVar9 = (longlong)plVar3;
          }
          uVar15 = (ulonglong)(uVar16 + 1);
          plVar9 = plVar9 + 1;
          uVar17 = uVar17 + 2;
        } while ((int)(uVar16 + 1) < 5);
        lVar8 = _DAT_142e98bc8;
        if (uVar14 != 0) {
          uVar10 = FUN_1416f2b40(param_1);
          uVar14 = 0x20;
          psVar18 = (short *)&UNK_14268d538;
          do {
            if (((*(short *)(param_1 + 8) == *psVar18) &&
                (cVar5 = FUN_141b41930(uVar10), cVar5 != '\0')) &&
               (*(undefined1 *)(param_1 + 0x48) = 0, uVar14 < 100)) {
              *(undefined1 *)((ulonglong)uVar14 + 0x1ed580 + lVar8) = 1;
            }
            uVar14 = uVar14 + 1;
            psVar18 = psVar18 + 1;
          } while ((longlong)psVar18 < 0x14268d546);
        }
        lVar8 = _DAT_142e9a920;
        if ((param_4 != '\0') && (*(char *)(param_1 + 0x62) != '\x02')) {
          param_5 = CONCAT22(param_5._2_2_,*(undefined2 *)(param_1 + 8));
          puVar4 = *(undefined2 **)(_DAT_142e9a920 + 0x58);
          if (*(undefined2 **)(_DAT_142e9a920 + 0x60) == puVar4) {
            FUN_140648bd0(_DAT_142e9a920 + 0x50,puVar4,&param_5);
          }
          else {
            *puVar4 = *(undefined2 *)(param_1 + 8);
            *(longlong *)(lVar8 + 0x58) = *(longlong *)(lVar8 + 0x58) + 2;
          }
        }
        lVar8 = *param_2;
        if (lVar8 == 0) {
          return;
        }
        lVar7 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))(*(longlong **)(lVar7 + 0x28),lVar8);
      }
      else {
        lVar8 = *param_2;
        if (lVar8 == 0) {
          return;
        }
        lVar7 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))(*(longlong **)(lVar7 + 0x28),lVar8);
      }
    }
    else {
      lVar8 = *param_2;
      if (lVar8 == 0) {
        return;
      }
      lVar7 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))(*(longlong **)(lVar7 + 0x28),lVar8);
    }
  }
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  return;
}

