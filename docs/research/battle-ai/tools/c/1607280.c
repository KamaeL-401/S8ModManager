
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141607280(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  code *pcVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  int *piVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  undefined2 uVar11;
  uint uVar12;
  longlong lVar14;
  ulonglong uVar15;
  undefined8 *puVar16;
  bool bVar17;
  undefined1 auStack_40 [8];
  ulonglong uVar13;
  
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((((plVar2 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0')) &&
      (param_2 != (longlong *)0x0)) &&
     (cVar5 = (**(code **)(*param_2 + 0x48))(param_2), cVar5 != '\0')) {
    uVar13 = 0;
    bVar6 = func_0x000141821050(0x51);
    uVar10 = uVar13;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar8 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar2);
    bVar17 = *piVar8 != 1;
    if (bVar17) {
      (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x108))(*(longlong **)(param_1 + 0x1a0),1);
      FUN_14160b490(*(undefined8 *)(param_1 + 0x1a0));
    }
    uVar15 = (ulonglong)bVar17;
    bVar6 = func_0x000141821050(0x56);
    uVar10 = uVar13;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar8 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar2);
    if (*piVar8 != 1) {
      lVar1 = uVar15 * 8;
      plVar3 = *(longlong **)(lVar1 + 0x1a0 + param_1);
      (**(code **)(*plVar3 + 0x108))(plVar3,1);
      uVar15 = (ulonglong)(bVar17 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1));
    }
    bVar6 = func_0x000141821050(0x68);
    uVar10 = uVar13;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar8 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar2);
    if (*piVar8 != 1) {
      FUN_1418216d0(0x68);
      lVar1 = uVar15 * 8;
      plVar3 = *(longlong **)(lVar1 + 0x1a0 + param_1);
      (**(code **)(*plVar3 + 0x108))(plVar3,1);
      uVar15 = (ulonglong)((int)uVar15 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1));
    }
    bVar6 = func_0x000141821050(0x59);
    uVar10 = uVar13;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar8 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar2);
    if (*piVar8 != 1) {
      lVar1 = uVar15 * 8;
      plVar3 = *(longlong **)(lVar1 + 0x1a0 + param_1);
      (**(code **)(*plVar3 + 0x108))(plVar3,1);
      uVar15 = (ulonglong)((int)uVar15 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1));
    }
    bVar6 = func_0x000141821050(0x5c);
    uVar10 = uVar13;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar8 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar2);
    if (*piVar8 != 1) {
      lVar1 = uVar15 * 8;
      plVar3 = *(longlong **)(lVar1 + 0x1a0 + param_1);
      (**(code **)(*plVar3 + 0x108))(plVar3,1);
      uVar15 = (ulonglong)((int)uVar15 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1));
    }
    bVar6 = func_0x000141821050(0x5a);
    uVar10 = uVar13;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar8 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar2);
    if (*piVar8 != 1) {
      lVar1 = uVar15 * 8;
      plVar3 = *(longlong **)(lVar1 + 0x1a0 + param_1);
      (**(code **)(*plVar3 + 0x108))(plVar3,1);
      uVar15 = (ulonglong)((int)uVar15 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1));
    }
    bVar6 = func_0x000141821050(0x5b);
    uVar10 = uVar13;
    if ((byte)(bVar6 - 1) < 100) {
      if (100 < (ulonglong)bVar6) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
    }
    piVar8 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar2);
    if (((*piVar8 != 1) &&
        (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar2 != (longlong *)0x0)) &&
       (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0')) {
      uVar10 = plVar2[4];
      cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2);
      uVar9 = uVar13;
      if (((cVar5 != '\0') && (plVar3 = (longlong *)plVar2[2], plVar3 != (longlong *)0x0)) &&
         ((cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0' &&
          (2 < (byte)((char)plVar3[1] - 0xcU))))) {
        cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2);
        if ((cVar5 == '\0') || (plVar2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
          uVar9 = plVar2[4];
        }
        else {
          uVar9 = FUN_14179b430();
        }
      }
      if (uVar10 != uVar9) {
        lVar1 = uVar15 * 8;
        plVar2 = *(longlong **)(lVar1 + 0x1a0 + param_1);
        (**(code **)(*plVar2 + 0x108))(plVar2,1);
        uVar15 = (ulonglong)((int)uVar15 + 1);
        FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1));
      }
    }
    puVar16 = (undefined8 *)(_DAT_142e98bc8 + 0x5978);
    do {
      plVar2 = (longlong *)puVar16[-3];
      if ((((plVar2 != (longlong *)0x0) &&
           (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0')) &&
          (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0')) &&
         (((((char)plVar2[3] - 2U & 0xfd) == 0 && (*(char *)((longlong)plVar2 + 0x39) == '\x05')) &&
          ((plVar3 = (longlong *)*puVar16, plVar3 == param_2 ||
           ((plVar3 == (longlong *)0x0 || (cVar5 = (**(code **)(*plVar3 + 0x48))(), cVar5 == '\0')))
           ))))) {
        if (*(short *)((longlong)plVar2 + 0x3a) == 0x1c) {
          uVar11 = 0x7b;
        }
        else {
          if (*(short *)((longlong)plVar2 + 0x3a) != 0x1d) goto LAB_141607b2b;
          uVar11 = 0x7c;
        }
        lVar1 = uVar15 * 8;
        (**(code **)(**(longlong **)(lVar1 + 0x1a0 + param_1) + 0x108))();
        uVar15 = (ulonglong)((int)uVar15 + 1);
        bVar6 = (byte)*(undefined2 *)((longlong)plVar2 + 0x3a);
        if ((byte)(bVar6 - 1) < 100) {
          if (100 < (ulonglong)bVar6) {
            FUN_140584f70();
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
          uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar6 * 8);
        }
        else {
          uVar10 = 0;
        }
        uVar7 = *(short *)(uVar10 + 10) + 0x49b7;
        lVar14 = _DAT_142c0a268;
        if (((uVar7 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
           (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
          uVar10 = (ulonglong)*(ushort *)(_DAT_142c64390 + 10);
          lVar14 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) +
                   (ulonglong)
                   *(uint *)((ulonglong)*(uint *)(_DAT_142c64390 + 0x10) +
                            uVar7 * uVar10 + _DAT_142c64390) + _DAT_142c64390;
        }
        FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1),uVar10,uVar11,lVar14,bVar6);
      }
LAB_141607b2b:
      uVar12 = (int)uVar13 + 1;
      uVar13 = (ulonglong)uVar12;
      puVar16 = puVar16 + 6;
    } while (uVar12 < 10);
  }
  return;
}

