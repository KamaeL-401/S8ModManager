
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1416094b0(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  short sVar2;
  longlong *plVar3;
  code *pcVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  undefined8 uVar11;
  ulonglong uVar12;
  uint uVar13;
  undefined2 uVar14;
  ulonglong uVar15;
  longlong *plVar16;
  longlong lVar17;
  ulonglong uVar18;
  undefined8 *puVar19;
  bool bVar20;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined1 auStack_68 [8];
  undefined1 auStack_60 [8];
  undefined1 auStack_58 [24];
  
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((((plVar3 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) &&
      (param_2 != (longlong *)0x0)) &&
     (cVar5 = (**(code **)(*param_2 + 0x48))(param_2), cVar5 != '\0')) {
    uVar15 = 0;
    bVar6 = func_0x000141821050(0x4d);
    uVar12 = uVar15;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar12 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar10 = (int *)FUN_1417a8660(&uStack_70,uVar12,plVar3);
    bVar20 = *piVar10 != 1;
    if (bVar20) {
      (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x108))(*(longlong **)(param_1 + 0x1a0),1);
      FUN_14160b490(*(undefined8 *)(param_1 + 0x1a0));
    }
    uVar18 = (ulonglong)bVar20;
    bVar6 = func_0x000141821050(0x4e);
    uVar12 = uVar15;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar12 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar10 = (int *)FUN_1417a8660(&uStack_70,uVar12,plVar3);
    if (*piVar10 != 1) {
      lVar1 = param_1 + uVar18 * 8;
      plVar16 = *(longlong **)(lVar1 + 0x1a0);
      (**(code **)(*plVar16 + 0x108))(plVar16,1);
      uVar18 = (ulonglong)(bVar20 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0));
    }
    bVar6 = func_0x000141821050(0x4c);
    uVar12 = uVar15;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar12 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar10 = (int *)FUN_1417a8660(auStack_68,uVar12,plVar3);
    if (*piVar10 != 1) {
      lVar1 = param_1 + uVar18 * 8;
      plVar16 = *(longlong **)(lVar1 + 0x1a0);
      (**(code **)(*plVar16 + 0x108))(plVar16,1);
      uVar18 = (ulonglong)((int)uVar18 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0));
    }
    uStack_70 = 1;
    uVar13 = 1;
    uStack_6c = 0x1f5;
    uVar12 = 1;
    do {
      iVar8 = FUN_1417abbf0(uVar12 & 0xffff);
      if (iVar8 != 0) {
        if ((ushort)((short)uVar12 - 1U) < 500) {
          if (500 < (uVar12 & 0xffff)) {
            FUN_140584f70();
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
          plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar12 & 0xffff) * 8);
        }
        else {
          plVar16 = (longlong *)0x0;
        }
        cVar5 = (**(code **)(*plVar16 + 0x48))(plVar16);
        if (cVar5 != '\0') {
          if (*(char *)((longlong)plVar16 + 0xe) == '\x1a') {
            uVar15 = (ulonglong)((int)uVar15 + (uint)*(ushort *)((longlong)plVar16 + 0x12));
          }
          if (*(char *)((longlong)plVar16 + 0x14) == '\x1a') {
            uVar15 = (ulonglong)((int)uVar15 + (uint)*(ushort *)(plVar16 + 3));
          }
          if (*(char *)((longlong)plVar16 + 0x1a) == '\x1a') {
            uVar15 = (ulonglong)((int)uVar15 + (uint)*(ushort *)((longlong)plVar16 + 0x1e));
          }
        }
      }
      uVar13 = uVar13 + 1;
      uVar12 = (ulonglong)uVar13;
    } while (uVar13 != 0x1f5);
    uStack_6c = 0x1f5;
    uVar13 = 1;
    uStack_70 = 1;
    iVar8 = 0;
    uVar12 = 1;
    do {
      iVar9 = FUN_1417abbf0(uVar12 & 0xffff);
      if (iVar9 != 0) {
        if ((ushort)((short)uVar12 - 1U) < 500) {
          if (500 < (uVar12 & 0xffff)) {
            FUN_140584f70();
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
          plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar12 & 0xffff) * 8);
        }
        else {
          plVar16 = (longlong *)0x0;
        }
        cVar5 = (**(code **)(*plVar16 + 0x48))(plVar16);
        if (cVar5 != '\0') {
          if (*(char *)((longlong)plVar16 + 0xe) == '$') {
            iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar16 + 0x12);
          }
          if (*(char *)((longlong)plVar16 + 0x14) == '$') {
            iVar8 = iVar8 + (uint)*(ushort *)(plVar16 + 3);
          }
          if (*(char *)((longlong)plVar16 + 0x1a) == '$') {
            iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar16 + 0x1e);
          }
        }
      }
      uVar13 = uVar13 + 1;
      uVar12 = (ulonglong)uVar13;
    } while (uVar13 != 0x1f5);
    if (0 < iVar8 + (int)uVar15) {
      uVar11 = FUN_1418216d0(0x6f);
      piVar10 = (int *)FUN_1417a8660(auStack_60,uVar11,plVar3);
      if (*piVar10 != 1) {
        FUN_1418216d0(0x6f);
        lVar1 = param_1 + uVar18 * 8;
        plVar16 = *(longlong **)(lVar1 + 0x1a0);
        (**(code **)(*plVar16 + 0x108))(plVar16,1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0));
      }
    }
    uStack_6c = 0x1f5;
    uVar13 = 1;
    uStack_70 = 1;
    iVar8 = 0;
    uVar12 = 1;
    do {
      iVar9 = FUN_1417abbf0(uVar12 & 0xffff);
      if (iVar9 != 0) {
        if ((ushort)((short)uVar12 - 1U) < 500) {
          if (500 < (uVar12 & 0xffff)) {
            FUN_140584f70();
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
          plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar12 & 0xffff) * 8);
        }
        else {
          plVar16 = (longlong *)0x0;
        }
        cVar5 = (**(code **)(*plVar16 + 0x48))(plVar16);
        if (cVar5 != '\0') {
          if (*(char *)((longlong)plVar16 + 0xe) == '\x19') {
            iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar16 + 0x12);
          }
          if (*(char *)((longlong)plVar16 + 0x14) == '\x19') {
            iVar8 = iVar8 + (uint)*(ushort *)(plVar16 + 3);
          }
          if (*(char *)((longlong)plVar16 + 0x1a) == '\x19') {
            iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar16 + 0x1e);
          }
        }
      }
      uVar13 = uVar13 + 1;
      uVar12 = (ulonglong)uVar13;
    } while (uVar13 != 0x1f5);
    if (0 < iVar8) {
      uVar11 = FUN_1418216d0(0x70);
      piVar10 = (int *)FUN_1417a8660(auStack_58,uVar11,plVar3);
      if (*piVar10 != 1) {
        FUN_1418216d0(0x70);
        lVar1 = param_1 + uVar18 * 8;
        plVar16 = *(longlong **)(lVar1 + 0x1a0);
        (**(code **)(*plVar16 + 0x108))(plVar16,1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0));
      }
    }
    uStack_70 = 1;
    iVar8 = 0;
    uStack_6c = 0x1f5;
    uVar13 = 1;
    do {
      iVar9 = FUN_1417abbf0(uVar13 & 0xffff);
      if (iVar9 != 0) {
        if ((ushort)((short)uVar13 - 1U) < 500) {
          if (500 < (ulonglong)(uVar13 & 0xffff)) {
            FUN_140584f70();
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
          plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (ulonglong)(uVar13 & 0xffff) * 8);
        }
        else {
          plVar16 = (longlong *)0x0;
        }
        cVar5 = (**(code **)(*plVar16 + 0x48))(plVar16);
        if (cVar5 != '\0') {
          if (*(char *)((longlong)plVar16 + 0xe) == '#') {
            iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar16 + 0x12);
          }
          if (*(char *)((longlong)plVar16 + 0x14) == '#') {
            iVar8 = iVar8 + (uint)*(ushort *)(plVar16 + 3);
          }
          if (*(char *)((longlong)plVar16 + 0x1a) == '#') {
            iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar16 + 0x1e);
          }
        }
      }
      uVar13 = uVar13 + 1;
    } while (uVar13 != 0x1f5);
    if (((0 < iVar8) && (plVar16 = (longlong *)plVar3[2], plVar16 != (longlong *)0x0)) &&
       ((cVar5 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar5 != '\0' &&
        ((char)plVar16[1] == '\b')))) {
      uVar11 = FUN_1418216d0(0x71);
      piVar10 = (int *)FUN_1417a8660(&uStack_70,uVar11,plVar3);
      if (*piVar10 != 1) {
        FUN_1418216d0(0x71);
        lVar1 = param_1 + uVar18 * 8;
        plVar3 = *(longlong **)(lVar1 + 0x1a0);
        (**(code **)(*plVar3 + 0x108))(plVar3,1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0));
      }
    }
    uVar13 = 0;
    puVar19 = (undefined8 *)(_DAT_142e98bc8 + 0x5978);
    do {
      uVar14 = 0x80;
      plVar3 = (longlong *)puVar19[-3];
      if ((((plVar3 != (longlong *)0x0) &&
           (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) &&
          ((cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0' &&
           ((((char)plVar3[3] - 2U & 0xfd) == 0 && (*(char *)((longlong)plVar3 + 0x39) == '\x05'))))
          )) && ((plVar16 = (longlong *)*puVar19, plVar16 == param_2 ||
                 ((plVar16 == (longlong *)0x0 ||
                  (cVar5 = (**(code **)(*plVar16 + 0x48))(), cVar5 == '\0')))))) {
        sVar2 = *(short *)((longlong)plVar3 + 0x3a);
        if (sVar2 == 0x37) {
          uVar14 = 0x7e;
        }
        else if (sVar2 == 0x38) {
          uVar14 = 0x7f;
        }
        else if (sVar2 != 0x39) goto LAB_141609e5e;
        lVar1 = param_1 + uVar18 * 8;
        (**(code **)(**(longlong **)(lVar1 + 0x1a0) + 0x108))();
        uVar18 = (ulonglong)((int)uVar18 + 1);
        bVar6 = (byte)*(undefined2 *)((longlong)plVar3 + 0x3a);
        if ((byte)(bVar6 - 1) < 100) {
          if (100 < (ulonglong)bVar6) {
            FUN_140584f70();
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
          uVar12 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
        }
        else {
          uVar12 = 0;
        }
        uVar7 = *(short *)(uVar12 + 10) + 0x49b7;
        lVar17 = _DAT_142c0a268;
        if (((uVar7 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
           (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
          uVar12 = (ulonglong)*(ushort *)(_DAT_142c64390 + 10);
          lVar17 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) +
                   (ulonglong)
                   *(uint *)((ulonglong)*(uint *)(_DAT_142c64390 + 0x10) +
                            uVar7 * uVar12 + _DAT_142c64390) + _DAT_142c64390;
        }
        FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0),uVar12,uVar14,lVar17,bVar6);
      }
LAB_141609e5e:
      uVar13 = uVar13 + 1;
      puVar19 = puVar19 + 6;
    } while (uVar13 < 10);
  }
  return;
}

