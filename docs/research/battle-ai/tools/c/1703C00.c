
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_141703c00(longlong param_1,longlong param_2)

{
  ulonglong *puVar1;
  code *pcVar2;
  char cVar3;
  undefined1 uVar4;
  uint uVar5;
  int iVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong *puVar9;
  undefined8 *puVar10;
  longlong *plVar11;
  longlong lVar12;
  longlong lVar13;
  uint auStackX_10 [2];
  ushort auStackX_18 [8];
  
  if (*(char *)(param_2 + 0x8c) == '\0') {
    uVar7 = 0;
    auStackX_10[0] = CONCAT31(auStackX_10[0]._1_3_,0xff);
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*(longlong *)(param_1 + 0x90) != 0) {
        auStackX_10[0] =
             CONCAT31(auStackX_10[0]._1_3_,
                      (char)((*(longlong *)(param_1 + 0x90) -
                             *(longlong *)(_DAT_142e98bc8 + 0x554be0)) / 0x60));
      }
      FUN_140015510(param_2,auStackX_10,1);
    }
    else {
      FUN_140015510(param_2,auStackX_10,1);
      if ((byte)auStackX_10[0] == -1) {
        *(undefined8 *)(param_1 + 0x90) = 0;
      }
      else {
        uVar5 = auStackX_10[0] & 0xff;
        if (uVar5 < 0x3c) {
          if (0x3b < (ulonglong)uVar5) {
            FUN_140584f70();
            pcVar2 = (code *)swi(3);
            uVar4 = (*pcVar2)();
            return (bool)uVar4;
          }
          *(undefined8 *)(param_1 + 0x90) =
               *(undefined8 *)(_DAT_142e98bc8 + 0x554be0 + (ulonglong)uVar5 * 8);
        }
        else {
          *(undefined8 *)(param_1 + 0x90) = 0;
        }
      }
    }
    uVar5 = auStackX_10[0] >> 0x10;
    auStackX_10[0] = auStackX_10[0] & 0xffff0000;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*(longlong *)(param_1 + 0x98) != 0) {
        auStackX_10[0] = CONCAT22((short)uVar5,*(undefined2 *)(*(longlong *)(param_1 + 0x98) + 8));
      }
      FUN_140015510(param_2,auStackX_10,2);
    }
    else {
      FUN_140015510(param_2,auStackX_10,2);
      if ((ushort)auStackX_10[0] == 0) {
        *(undefined8 *)(param_1 + 0x98) = 0;
      }
      else if ((ushort)((ushort)auStackX_10[0] - 1) < 0x1450) {
        *(undefined8 *)(param_1 + 0x98) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)(ushort)auStackX_10[0] * 8);
      }
      else {
        *(undefined8 *)(param_1 + 0x98) = 0;
      }
    }
    FUN_140015510(param_2,param_1 + 0xa0,1);
    if (0x3a < *(int *)(param_2 + 0x88)) {
      FUN_140015510(param_2,param_1 + 0xa1,1);
    }
    FUN_140015510(param_2,param_1 + 0xa2,1);
    uVar5 = auStackX_10[0] >> 8;
    auStackX_10[0] = auStackX_10[0] & 0xffffff00;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*(longlong *)(param_1 + 0xa8) != 0) {
        auStackX_10[0] = CONCAT31((int3)uVar5,*(undefined1 *)(*(longlong *)(param_1 + 0xa8) + 8));
      }
      FUN_140015510(param_2,auStackX_10,1);
    }
    else {
      FUN_140015510(param_2,auStackX_10,1);
      if ((byte)auStackX_10[0] == 0) {
        *(undefined8 *)(param_1 + 0xa8) = 0;
      }
      else if ((byte)((byte)auStackX_10[0] - 1) < 0x33) {
        if (0x33 < (ulonglong)(byte)auStackX_10[0]) {
          FUN_140584f70();
          pcVar2 = (code *)swi(3);
          uVar4 = (*pcVar2)();
          return (bool)uVar4;
        }
        *(undefined8 *)(param_1 + 0xa8) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x546808 + (ulonglong)(byte)auStackX_10[0] * 8);
      }
      else {
        *(undefined8 *)(param_1 + 0xa8) = 0;
      }
    }
    if (0x3b < *(int *)(param_2 + 0x88)) {
      uVar5 = auStackX_10[0] >> 8;
      auStackX_10[0] = auStackX_10[0] & 0xffffff00;
      if (*(int *)(param_2 + 0x20) == 0) {
        if (*(longlong *)(param_1 + 0xb0) != 0) {
          auStackX_10[0] = CONCAT31((int3)uVar5,*(undefined1 *)(*(longlong *)(param_1 + 0xb0) + 8));
        }
        FUN_140015510(param_2,auStackX_10,1);
      }
      else {
        FUN_140015510(param_2,auStackX_10,1);
        if ((byte)auStackX_10[0] == 0) {
          *(undefined8 *)(param_1 + 0xb0) = 0;
        }
        else if ((byte)((byte)auStackX_10[0] - 1) < 0x33) {
          if (0x33 < (ulonglong)(byte)auStackX_10[0]) {
            FUN_140584f70();
            pcVar2 = (code *)swi(3);
            uVar4 = (*pcVar2)();
            return (bool)uVar4;
          }
          *(undefined8 *)(param_1 + 0xb0) =
               *(undefined8 *)(_DAT_142e98bc8 + 0x546808 + (ulonglong)(byte)auStackX_10[0] * 8);
        }
        else {
          *(undefined8 *)(param_1 + 0xb0) = 0;
        }
      }
    }
    FUN_140015510(param_2,param_1 + 0xb8,1);
    auStackX_10[0] = auStackX_10[0] & 0xffff0000;
    FUN_140015510(param_2,auStackX_10,2);
    FUN_140015510(param_2,auStackX_10,2);
    FUN_140015510(param_2,auStackX_10,2);
    FUN_140015510(param_2,auStackX_10,2);
    if (0x3c < *(int *)(param_2 + 0x88)) {
      FUN_140015510(param_2,auStackX_10,2);
      FUN_140015510(param_2,auStackX_10,2);
      FUN_140015510(param_2,auStackX_10,2);
      FUN_140015510(param_2,auStackX_10,2);
    }
    auStackX_10[0] = 0;
    FUN_140015510(param_2,auStackX_10,4);
    FUN_140015510(param_2,auStackX_10,4);
    iVar6 = *(int *)(param_2 + 0x88);
    if (9 < iVar6) {
      FUN_140015510(param_2,auStackX_10,4);
      FUN_140015510(param_2,auStackX_10,4);
      FUN_140015510(param_2,auStackX_10,4);
      FUN_140015510(param_2,auStackX_10,4);
      iVar6 = *(int *)(param_2 + 0x88);
    }
    if (0x3c < iVar6) {
      FUN_140015510(param_2,auStackX_10,4);
      FUN_140015510(param_2,auStackX_10,4);
      FUN_140015510(param_2,auStackX_10,4);
    }
    FUN_140015510(param_2,param_1 + 0xbc,4);
    FUN_140015510(param_2,param_1 + 0xc0,4);
    FUN_140015510(param_2,param_1 + 0xc4,4);
    FUN_140015510(param_2,param_1 + 200,4);
    FUN_140015510(param_2,param_1 + 0xcc,1);
    FUN_140015510(param_2,param_1 + 0xce,2);
    FUN_140015510(param_2,param_1 + 0xd0,2);
    FUN_140015510(param_2,param_1 + 0xd2,2);
    FUN_140015510(param_2,param_1 + 0xd4,2);
    FUN_140015510(param_2,param_1 + 0xd6,2);
    FUN_140015510(param_2,param_1 + 0xd8,2);
    FUN_140015510(param_2,param_1 + 0xda,2);
    FUN_140015510(param_2,param_1 + 0xdc,2);
    FUN_140015510(param_2,param_1 + 0xde,1);
    uVar8 = uVar7;
    do {
      FUN_140015510(param_2,param_1 + 0xdf + uVar8,1);
      uVar8 = uVar8 + 1;
    } while (uVar8 < 10);
    FUN_140015510(param_2,param_1 + 0xe9,1);
    uVar5 = auStackX_10[0] >> 0x10;
    auStackX_10[0] = auStackX_10[0] & 0xffff0000;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*(longlong *)(param_1 + 0xf0) != 0) {
        auStackX_10[0] = CONCAT22((short)uVar5,*(undefined2 *)(*(longlong *)(param_1 + 0xf0) + 8));
      }
      FUN_140015510(param_2,auStackX_10,2);
    }
    else {
      FUN_140015510(param_2,auStackX_10,2);
      if ((ushort)auStackX_10[0] == 0) {
        *(undefined8 *)(param_1 + 0xf0) = 0;
      }
      else if ((ushort)((ushort)auStackX_10[0] - 1) < 0x1450) {
        *(undefined8 *)(param_1 + 0xf0) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)(ushort)auStackX_10[0] * 8);
      }
      else {
        *(undefined8 *)(param_1 + 0xf0) = 0;
      }
    }
    if (*(int *)(param_2 + 0x88) < 0x1e) {
      auStackX_10[0] = auStackX_10[0] & 0xffffff00;
      FUN_140015510(param_2,auStackX_10,1);
      *(uint *)(param_1 + 0xf8) = auStackX_10[0] & 0xff;
    }
    else {
      FUN_140015510(param_2,param_1 + 0xf8,4);
    }
    if (*(int *)(param_2 + 0x88) < 0x9d) {
      *(undefined2 *)(param_1 + 0xfc) = 0;
      *(undefined1 *)(param_1 + 0xfe) = 0;
    }
    else {
      FUN_140015510(param_2,param_1 + 0xfc,2);
      FUN_140015510(param_2,param_1 + 0xfe,1);
    }
    FUN_140015510(param_2,param_1 + 0x100,4);
    FUN_140015510(param_2,param_1 + 0x120,2);
    plVar11 = (longlong *)(param_1 + 0x128);
    uVar8 = uVar7;
    do {
      uVar5 = auStackX_10[0] >> 0x10;
      auStackX_10[0] = auStackX_10[0] & 0xffff0000;
      if (*(int *)(param_2 + 0x20) == 0) {
        if (*plVar11 != 0) {
          auStackX_10[0] = CONCAT22((short)uVar5,*(undefined2 *)(*plVar11 + 8));
        }
        FUN_140015510(param_2,auStackX_10,2);
      }
      else {
        FUN_140015510(param_2,auStackX_10,2);
        if ((ushort)auStackX_10[0] == 0) {
          *plVar11 = 0;
        }
        else if ((ushort)((ushort)auStackX_10[0] - 1) < 0x32) {
          if (0x32 < (ulonglong)(ushort)auStackX_10[0]) {
            FUN_140584f70();
            pcVar2 = (code *)swi(3);
            uVar4 = (*pcVar2)();
            return (bool)uVar4;
          }
          *plVar11 = *(longlong *)
                      (_DAT_142e98bc8 + 0x572068 + (ulonglong)(ushort)auStackX_10[0] * 8);
        }
        else {
          *plVar11 = 0;
        }
      }
      FUN_140015510(param_2,plVar11 + 1,1);
      FUN_140015510(param_2,(longlong)plVar11 + 9,1);
      FUN_140015510(param_2,(longlong)plVar11 + 10,2);
      uVar8 = uVar8 + 1;
      plVar11 = plVar11 + 2;
    } while (uVar8 < 5);
    FUN_140015510(param_2,param_1 + 0x28c,1);
    iVar6 = *(int *)(param_2 + 0x88);
    if (0x15 < iVar6) {
      FUN_140015510(param_2,param_1 + 10,2);
      iVar6 = *(int *)(param_2 + 0x88);
    }
    if ((0x1e < iVar6) && ((ulonglong *)(param_1 + 0x240) != (ulonglong *)(param_1 + 0x288))) {
      puVar9 = (ulonglong *)(param_1 + 0x248);
      do {
        FUN_140015510(param_2,puVar9 + -1,1);
        if (*(int *)(param_2 + 0x88) < 0x21) {
          FUN_140015510(param_2,auStackX_10,1);
          uVar8 = uVar7;
          if ((byte)auStackX_10[0] != 0) {
            uVar8 = *(ulonglong *)(_DAT_142e98bc8 + 0x574290 + (ulonglong)(byte)auStackX_10[0] * 8);
          }
          *puVar9 = uVar8;
        }
        else {
          auStackX_18[0] = 0;
          if (*(int *)(param_2 + 0x20) == 0) {
            if (*puVar9 != 0) {
              auStackX_18[0] = *(ushort *)(*puVar9 + 8);
            }
            FUN_140015510(param_2,auStackX_18,2);
          }
          else {
            FUN_140015510(param_2,auStackX_18,2);
            if (auStackX_18[0] == 0) {
              *puVar9 = 0;
            }
            else if ((ushort)(auStackX_18[0] - 1) < 400) {
              if (400 < (ulonglong)auStackX_18[0]) {
                FUN_140584f70();
                pcVar2 = (code *)swi(3);
                uVar4 = (*pcVar2)();
                return (bool)uVar4;
              }
              *puVar9 = *(ulonglong *)(_DAT_142e98bc8 + 0x574290 + (ulonglong)auStackX_18[0] * 8);
            }
            else {
              *puVar9 = 0;
            }
          }
        }
        FUN_140015510(param_2,puVar9 + 1,1);
        puVar1 = puVar9 + 2;
        puVar9 = puVar9 + 3;
      } while (puVar1 != (ulonglong *)(param_1 + 0x288));
      iVar6 = *(int *)(param_2 + 0x88);
    }
    if (0x26 < iVar6) {
      puVar10 = (undefined8 *)(param_1 + 0x188);
      lVar13 = 5;
      lVar12 = param_1 + 0x178;
      do {
        FUN_140593870(lVar12,param_2);
        if (((longlong *)puVar10[-2] == (longlong *)0x0) ||
           (cVar3 = (**(code **)(*(longlong *)puVar10[-2] + 0x48))(), cVar3 == '\0')) {
          puVar10[-2] = 0;
          puVar10[-1] = 0;
          *puVar10 = 0;
          puVar10[1] = 0;
          *(undefined2 *)(puVar10 + 2) = 0;
          *(undefined1 *)((longlong)puVar10 + 0x12) = 0;
        }
        lVar12 = lVar12 + 0x28;
        puVar10 = puVar10 + 5;
        lVar13 = lVar13 + -1;
      } while (lVar13 != 0);
      iVar6 = *(int *)(param_2 + 0x88);
    }
    if (0x4d < iVar6) {
      FUN_140015510(param_2,param_1 + 0x105,1);
      FUN_140015510(param_2,param_1 + 0x106,1);
      iVar6 = *(int *)(param_2 + 0x88);
    }
    if (0x56 < iVar6) {
      FUN_140015510(param_2,param_1 + 0x108,1);
      FUN_140015510(param_2,param_1 + 0x109,1);
      FUN_140015510(param_2,param_1 + 0x10a,1);
      FUN_140015510(param_2,param_1 + 0x10b,1);
      iVar6 = *(int *)(param_2 + 0x88);
    }
    if (0x5a < iVar6) {
      uVar5 = auStackX_10[0] >> 8;
      auStackX_10[0] = auStackX_10[0] & 0xffffff00;
      if (*(int *)(param_2 + 0x20) == 0) {
        if (*(longlong *)(param_1 + 0x110) != 0) {
          auStackX_10[0] = CONCAT31((int3)uVar5,*(undefined1 *)(*(longlong *)(param_1 + 0x110) + 8))
          ;
        }
        FUN_140015510(param_2,auStackX_10,1);
      }
      else {
        FUN_140015510(param_2,auStackX_10,1);
        if ((byte)auStackX_10[0] == 0) {
          *(undefined8 *)(param_1 + 0x110) = 0;
        }
        else if ((byte)((byte)auStackX_10[0] - 1) < 0x33) {
          if (0x33 < (ulonglong)(byte)auStackX_10[0]) {
            FUN_140584f70();
            pcVar2 = (code *)swi(3);
            uVar4 = (*pcVar2)();
            return (bool)uVar4;
          }
          *(undefined8 *)(param_1 + 0x110) =
               *(undefined8 *)(_DAT_142e98bc8 + 0x546808 + (ulonglong)(byte)auStackX_10[0] * 8);
        }
        else {
          *(undefined8 *)(param_1 + 0x110) = 0;
        }
      }
      uVar5 = auStackX_10[0] >> 8;
      auStackX_10[0] = auStackX_10[0] & 0xffffff00;
      if (*(int *)(param_2 + 0x20) == 0) {
        if (*(longlong *)(param_1 + 0x118) != 0) {
          auStackX_10[0] = CONCAT31((int3)uVar5,*(undefined1 *)(*(longlong *)(param_1 + 0x118) + 8))
          ;
        }
        FUN_140015510(param_2,auStackX_10,1);
      }
      else {
        FUN_140015510(param_2,auStackX_10,1);
        if (((byte)auStackX_10[0] != 0) && ((byte)((byte)auStackX_10[0] - 1) < 0x33)) {
          if (0x33 < (ulonglong)(byte)auStackX_10[0]) {
            FUN_140584f70();
            pcVar2 = (code *)swi(3);
            uVar4 = (*pcVar2)();
            return (bool)uVar4;
          }
          uVar7 = *(ulonglong *)(_DAT_142e98bc8 + 0x546808 + (ulonglong)(byte)auStackX_10[0] * 8);
        }
        *(ulonglong *)(param_1 + 0x118) = uVar7;
      }
    }
    if (*(int *)(param_2 + 0x20) == 1) {
      *(undefined1 *)(param_1 + 0x107) = 0;
    }
  }
  return *(int *)(param_2 + 0x50) == 0;
}

