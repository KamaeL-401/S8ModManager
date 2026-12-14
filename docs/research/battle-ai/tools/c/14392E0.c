
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1414392e0(longlong param_1)

{
  short sVar1;
  code *pcVar2;
  short *psVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  short *psVar7;
  uint uVar8;
  longlong lVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  undefined8 uVar12;
  undefined1 *puVar13;
  int *piVar14;
  longlong *plVar15;
  undefined1 *puVar16;
  undefined1 auStack_8a8 [32];
  undefined8 uStack_888;
  undefined8 uStack_878;
  undefined4 uStack_868;
  undefined4 uStack_864;
  int aiStack_860 [4];
  undefined8 auStack_850 [3];
  short asStack_838 [256];
  undefined1 auStack_638 [1536];
  ulonglong uStack_38;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_8a8;
  if (((*(longlong **)(param_1 + 0x538) == (longlong *)0x0) ||
      (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x538) + 0x48))(), cVar4 == '\0')) ||
     (lVar6 = FUN_1400eca10(param_1 + 0x540), lVar6 != 2)) goto LAB_1414396a7;
  FUN_14124e4c0(asStack_838,0,0x200);
  FUN_141720240(&DAT_142c64650);
  psVar7 = (short *)(**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0xebe5);
  FUN_140014c70();
  uVar10 = 0;
  if (psVar7 != (short *)0x0) {
    sVar1 = *psVar7;
    psVar3 = psVar7;
    while (sVar1 != 0) {
      psVar3 = psVar3 + 1;
      uVar10 = (ulonglong)((int)uVar10 + 1);
      sVar1 = *psVar3;
    }
  }
  uVar10 = uVar10 + 1;
  if (uVar10 < 0x101) {
    if (uVar10 != 0) goto LAB_1414393b6;
  }
  else {
    uVar10 = 0x100;
LAB_1414393b6:
    lVar6 = (longlong)asStack_838 - (longlong)psVar7;
    uVar11 = 0;
    do {
      uVar11 = (ulonglong)((int)uVar11 + 1);
      *(short *)(lVar6 + (longlong)psVar7) = *psVar7;
      psVar7 = psVar7 + 1;
    } while (uVar11 < uVar10);
  }
  uStack_864 = 4;
  aiStack_860[0] = 0;
  aiStack_860[1] = 0;
  aiStack_860[2] = 0;
  iVar5 = 1;
  uStack_868 = 1;
  piVar14 = aiStack_860;
  do {
    uVar10 = (longlong)iVar5 - 1;
    if (2 < uVar10) {
      FUN_140010f40();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    if ((*(uint *)(param_1 + 0x540 + (uVar10 >> 5) * 4) >> ((byte)uVar10 & 0x1f) & 1) != 0) {
      *piVar14 = iVar5;
      piVar14 = piVar14 + 1;
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 != 4);
  FUN_14124e4c0(auStack_638,0,0x600);
  lVar6 = *(longlong *)(param_1 + 0x538);
  auStack_850[0] = 0;
  auStack_850[1] = 0;
  auStack_850[2] = 0;
  plVar15 = *(longlong **)(lVar6 + 0x90);
  if ((plVar15 == (longlong *)0x0) || (cVar4 = (**(code **)(*plVar15 + 0x48))(), cVar4 == '\0')) {
    plVar15 = (longlong *)0x0;
  }
  else {
    plVar15 = *(longlong **)(*(longlong *)(lVar6 + 0x90) + 0x10);
  }
  uVar10 = 0;
  puVar16 = auStack_638;
  do {
    iVar5 = aiStack_860[uVar10];
    auStack_850[uVar10] = puVar16;
    FUN_141720240();
    if (iVar5 == 0) {
      psVar7 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        psVar7 = (short *)((ulonglong)
                           *(uint *)(_DAT_142c643a0 +
                                     (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 10 +
                                    (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10));
      }
    }
    else {
      if (iVar5 == 1) {
        if ((plVar15 == (longlong *)0x0) ||
           (cVar4 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar4 == '\0')) {
          uVar12 = 0xebf7;
        }
        else {
          DAT_142c671ac = (undefined1)plVar15[1];
          uVar12 = 0xebe9;
        }
      }
      else if (iVar5 == 2) {
        uVar12 = 0xebe6;
      }
      else {
        if (iVar5 != 3) goto LAB_1414396a7;
        uVar12 = 0xebe7;
        lVar6 = func_0x0001417af800(*(undefined1 *)(*(longlong *)(param_1 + 0x538) + 0xe9));
        puVar13 = (undefined1 *)0x142c65d98;
        for (lVar9 = 0x200; lVar9 != 0; lVar9 = lVar9 + -1) {
          *puVar13 = 0;
          puVar13 = puVar13 + 1;
        }
        if (lVar6 != 0) {
          FUN_140014c70();
          FUN_140014c70();
          FUN_140014510();
        }
      }
      psVar7 = (short *)(**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar12);
    }
    FUN_140014c70();
    uVar8 = 0;
    if (psVar7 != (short *)0x0) {
      sVar1 = *psVar7;
      psVar3 = psVar7;
      uVar8 = 0;
      while (sVar1 != 0) {
        psVar3 = psVar3 + 1;
        uVar8 = uVar8 + 1;
        sVar1 = *psVar3;
      }
    }
    uVar11 = (ulonglong)uVar8 + 1;
    if (uVar11 < 0x101) {
      if (uVar11 != 0) goto LAB_1414395f6;
    }
    else {
      uVar11 = 0x100;
LAB_1414395f6:
      lVar6 = (longlong)puVar16 - (longlong)psVar7;
      uVar8 = 0;
      do {
        uVar8 = uVar8 + 1;
        *(short *)(lVar6 + (longlong)psVar7) = *psVar7;
        psVar7 = psVar7 + 1;
      } while (uVar8 < uVar11);
    }
    uVar10 = uVar10 + 1;
    puVar16 = puVar16 + 0x200;
  } while (uVar10 < 3);
  lVar6 = *(longlong *)(param_1 + 0x480);
  FUN_14164a560(lVar6,0);
  lVar6 = *(longlong *)(lVar6 + 0x1e0);
  if (lVar6 != 0) {
    FUN_1416909e0(lVar6,0,0);
  }
  uStack_878 = 0;
  uStack_888 = 0;
  FUN_1417d8a00(auStack_850,3,asStack_838);
  lVar6 = *(longlong *)(param_1 + 0x480);
  FUN_14164a600(lVar6);
  lVar6 = *(longlong *)(lVar6 + 0x1e0);
  if (lVar6 != 0) {
    FUN_1416909e0(lVar6,1,0);
  }
LAB_1414396a7:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_8a8);
  return;
}

