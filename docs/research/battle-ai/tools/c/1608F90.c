
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141608f90(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  short sVar2;
  longlong *plVar3;
  longlong *plVar4;
  code *pcVar5;
  char cVar6;
  byte bVar7;
  ushort uVar8;
  int *piVar9;
  ulonglong uVar10;
  uint uVar11;
  undefined4 uVar13;
  longlong lVar14;
  undefined8 *puVar15;
  ulonglong uVar16;
  bool bVar17;
  undefined1 auStack_40 [8];
  ulonglong uVar12;
  
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((((plVar3 != (longlong *)0x0) &&
       (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 != '\0')) &&
      (param_2 != (longlong *)0x0)) &&
     (cVar6 = (**(code **)(*param_2 + 0x48))(param_2), cVar6 != '\0')) {
    uVar12 = 0;
    bVar7 = func_0x000141821050(0x4f);
    uVar10 = uVar12;
    if ((byte)(bVar7 - 1) < 100) {
      if (100 < (ulonglong)bVar7) {
        FUN_140584f70();
        pcVar5 = (code *)swi(3);
        (*pcVar5)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar7 * 8);
    }
    piVar9 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar3);
    bVar17 = *piVar9 != 1;
    if (bVar17) {
      (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x108))(*(longlong **)(param_1 + 0x1a0),1);
      FUN_14160b490(*(undefined8 *)(param_1 + 0x1a0));
    }
    uVar16 = (ulonglong)bVar17;
    bVar7 = func_0x000141821050(0x54);
    uVar10 = uVar12;
    if ((byte)(bVar7 - 1) < 100) {
      if (100 < (ulonglong)bVar7) {
        FUN_140584f70();
        pcVar5 = (code *)swi(3);
        (*pcVar5)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar7 * 8);
    }
    piVar9 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar3);
    if (*piVar9 != 1) {
      lVar1 = uVar16 * 8;
      plVar4 = *(longlong **)(lVar1 + 0x1a0 + param_1);
      (**(code **)(*plVar4 + 0x108))(plVar4,1);
      uVar16 = (ulonglong)(bVar17 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1));
    }
    bVar7 = func_0x000141821050(0x66);
    uVar10 = uVar12;
    if ((byte)(bVar7 - 1) < 100) {
      if (100 < (ulonglong)bVar7) {
        FUN_140584f70();
        pcVar5 = (code *)swi(3);
        (*pcVar5)();
        return;
      }
      uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar7 * 8);
    }
    piVar9 = (int *)FUN_1417a8660(auStack_40,uVar10,plVar3);
    if (*piVar9 != 1) {
      FUN_1418216d0(0x66);
      lVar1 = uVar16 * 8;
      plVar3 = *(longlong **)(lVar1 + 0x1a0 + param_1);
      (**(code **)(*plVar3 + 0x108))(plVar3,1);
      uVar16 = (ulonglong)((int)uVar16 + 1);
      FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1));
    }
    puVar15 = (undefined8 *)(_DAT_142e98bc8 + 0x5978);
    do {
      uVar13 = 0x82;
      plVar3 = (longlong *)puVar15[-3];
      if ((((plVar3 != (longlong *)0x0) &&
           (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 != '\0')) &&
          ((cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 != '\0' &&
           ((((char)plVar3[3] - 2U & 0xfd) == 0 && (*(char *)((longlong)plVar3 + 0x39) == '\x05'))))
          )) && ((plVar4 = (longlong *)*puVar15, plVar4 == param_2 ||
                 ((plVar4 == (longlong *)0x0 ||
                  (cVar6 = (**(code **)(*plVar4 + 0x48))(), cVar6 == '\0')))))) {
        sVar2 = *(short *)((longlong)plVar3 + 0x3a);
        if (sVar2 == 3) {
          uVar13 = 0x79;
        }
        else if (sVar2 == 4) {
          uVar13 = 0x81;
        }
        else if (sVar2 != 5) {
          if (sVar2 != 6) goto LAB_141609458;
          uVar13 = 0x83;
        }
        lVar1 = uVar16 * 8;
        (**(code **)(**(longlong **)(lVar1 + 0x1a0 + param_1) + 0x108))();
        uVar16 = (ulonglong)((int)uVar16 + 1);
        bVar7 = (byte)*(undefined2 *)((longlong)plVar3 + 0x3a);
        if ((byte)(bVar7 - 1) < 100) {
          if (100 < (ulonglong)bVar7) {
            FUN_140584f70();
            pcVar5 = (code *)swi(3);
            (*pcVar5)();
            return;
          }
          uVar10 = *(ulonglong *)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar7 * 8);
        }
        else {
          uVar10 = 0;
        }
        uVar8 = *(short *)(uVar10 + 10) + 0x49b7;
        lVar14 = _DAT_142c0a268;
        if (((uVar8 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
           (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
          uVar10 = (ulonglong)*(ushort *)(_DAT_142c64390 + 10);
          lVar14 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) +
                   (ulonglong)
                   *(uint *)((ulonglong)*(uint *)(_DAT_142c64390 + 0x10) +
                            uVar8 * uVar10 + _DAT_142c64390) + _DAT_142c64390;
        }
        FUN_14160b490(*(undefined8 *)(lVar1 + 0x1a0 + param_1),uVar10,uVar13,lVar14,bVar7);
      }
LAB_141609458:
      uVar11 = (int)uVar12 + 1;
      uVar12 = (ulonglong)uVar11;
      puVar15 = puVar15 + 6;
    } while (uVar11 < 10);
  }
  return;
}

