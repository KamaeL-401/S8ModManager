
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ca0120(longlong param_1)

{
  short sVar1;
  longlong lVar2;
  code *pcVar3;
  undefined8 uVar4;
  char cVar5;
  undefined4 uVar6;
  int iVar7;
  longlong lVar8;
  longlong *plVar9;
  longlong lVar10;
  undefined8 uVar11;
  undefined4 uVar12;
  undefined8 uVar13;
  longlong *plVar14;
  undefined8 unaff_RBX;
  undefined8 *puVar15;
  uint uVar16;
  undefined4 auStackX_18 [2];
  undefined1 auStackX_20 [8];
  undefined *puStack_10;
  
  lVar10 = FUN_14000f0b0();
  if (*(longlong *)(lVar10 + 0x10) == 0) {
    return;
  }
  if (*(longlong *)(*(longlong *)(lVar10 + 0x20) + -8 + *(longlong *)(lVar10 + 0x10) * 8) != param_1
     ) {
    return;
  }
  switch(*(undefined4 *)(param_1 + 0x4d0)) {
  case 1:
    if (_DAT_142efd4e4 != 0) {
      iVar7 = _DAT_142efd4e0 + 199;
      if (-1 < _DAT_142efd4e0 + -1) {
        iVar7 = _DAT_142efd4e0 + -1;
      }
      if (*(int *)((longlong)iVar7 * 0x2b0 + 0x142edbdf8) != 0) {
        iVar7 = FUN_1417edad0();
        if (iVar7 != 0) {
          _DAT_142efd538 = 1;
        }
        lVar10 = FUN_1400cfca0();
        if (*(longlong *)(lVar10 + 0x90) == 0) {
          return;
        }
        if ((*(byte *)(*(longlong *)(lVar10 + 0x90) + 0x50) & 0x11) == 0) {
          return;
        }
        _DAT_142efd538 = 1;
        return;
      }
    }
    _DAT_142efd538 = 0;
    _DAT_142efd53c = 1;
    *(undefined1 *)(param_1 + 0x489) = 1;
    lVar10 = FUN_14000f410();
    *(undefined1 *)(lVar10 + 0x5fc) = 1;
    uVar11 = FUN_14000f410();
    FUN_141ed2d40(uVar11,0);
    uVar6 = 6;
    uVar12 = 3;
    goto code_r0x000141ca04d1;
  case 2:
    FUN_141660210(*(undefined8 *)(param_1 + 0x480));
    *(undefined4 *)(param_1 + 0x4d0) = 4;
  case 6:
    puStack_10 = &UNK_141c9fcac;
    lVar10 = FUN_141229490();
    lVar10 = -lVar10;
    *(undefined8 *)(&stack0x00000038 + lVar10) = 0xfffffffffffffffe;
    *(undefined8 *)(&stack0x00002340 + lVar10) = unaff_RBX;
    *(ulonglong *)(&stack0x00002318 + lVar10) =
         _DAT_142c03448 ^ (ulonglong)(&stack0xfffffffffffffff8 + lVar10);
    if ((*(short *)(param_1 + 0x4aa) != 0) && (*(short *)(param_1 + 0x4c8) != 0)) {
      *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fcee;
      FUN_141c9feb0();
    }
    if (*(longlong *)(param_1 + 0x4a0) == 0) {
      *(undefined4 *)(param_1 + 0x4d0) = 0xd;
    }
    else {
      lVar8 = **(longlong **)(param_1 + 0x498);
      *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fd22;
      FUN_1400aedc0(&stack0x00000088 + lVar10,lVar8 + 0x10);
      sVar1 = *(short *)(param_1 + 0x4aa);
      if (sVar1 != 0) {
        auStackX_20[lVar10] = 0;
        *(undefined4 *)((longlong)auStackX_18 + lVar10) = *(undefined4 *)(param_1 + 0x4c0);
        uVar11 = *(undefined8 *)(param_1 + 0x4b8);
        uVar13 = *(undefined8 *)(param_1 + 0x4b0);
        *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fd5a;
        uVar6 = FUN_1415689c0(_DAT_142e99738,sVar1,uVar13,uVar11);
        *(undefined4 *)(&stack0x00002204 + lVar10) = uVar6;
        *(undefined2 *)(param_1 + 0x4aa) = 0;
      }
      uVar11 = *(undefined8 *)(param_1 + 0x478);
      *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fd7c;
      FUN_1413fbb10(uVar11,&stack0x00000088 + lVar10);
      if ((*(longlong *)(&stack0x000020f8 + lVar10) == 0) && ((&stack0x00002200)[lVar10] == '\0')) {
        *(undefined8 *)(&stack0x00000028 + lVar10) = *(undefined8 *)(param_1 + 0x478);
        (&stack0x00000030)[lVar10] = 0;
        *(undefined **)(&stack0x00000048 + lVar10) = &UNK_1426dff78;
        *(longlong *)(&stack0x00000050 + lVar10) = param_1;
        *(undefined1 **)(&stack0x00000080 + lVar10) = &stack0x00000048 + lVar10;
        *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fdc8;
        uVar11 = FUN_14000f0b0();
        *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fde1;
        FUN_1400cded0(uVar11,&UNK_1420a3a18,&stack0x00000028 + lVar10,&stack0x00000048 + lVar10);
        *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fde9;
        FUN_141be4fd0(param_1);
        *(undefined4 *)((longlong)auStackX_18 + lVar10) = 1;
        *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fe0f;
        FUN_141565f40(_DAT_142e99738 + 0x140,0x87,0,0);
      }
      plVar14 = (longlong *)**(longlong **)(param_1 + 0x498);
      *(longlong *)plVar14[1] = *plVar14;
      *(longlong *)(*plVar14 + 8) = plVar14[1];
      *(longlong *)(param_1 + 0x4a0) = *(longlong *)(param_1 + 0x4a0) + -1;
      *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fe3a;
      FUN_1400b0010();
      if (*(longlong *)(param_1 + 0x4a0) == 0) {
        *(undefined4 *)(param_1 + 0x4d0) = 7;
      }
      plVar14 = *(longlong **)(&stack0x000021f0 + lVar10);
      if (plVar14 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plVar14 + 0x20);
        *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fe6e;
        (*pcVar3)(plVar14,CONCAT71((int7)((ulonglong)(&stack0x000021b8 + lVar10) >> 8),
                                   plVar14 != (longlong *)(&stack0x000021b8 + lVar10)));
        *(undefined8 *)(&stack0x000021f0 + lVar10) = 0;
      }
      *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fe83;
      FUN_1400aed20(&stack0x000020f8 + lVar10);
    }
    *(undefined **)((longlong)&puStack_10 + lVar10) = &UNK_141c9fe93;
    FUN_1412286e0(*(ulonglong *)(&stack0x00002318 + lVar10) ^
                  (ulonglong)(&stack0xfffffffffffffff8 + lVar10));
    return;
  case 3:
    iVar7 = FUN_141ed1040(*(longlong *)(param_1 + 0x480) + 0xa8,_UNK_142116f58);
    if (iVar7 == 0) {
      FUN_141660280(*(undefined8 *)(param_1 + 0x480));
    }
    *(undefined4 *)(param_1 + 0x4d0) = 5;
    return;
  case 4:
    iVar7 = FUN_141ed1040(*(longlong *)(param_1 + 0x480) + 0xa8,_UNK_142116f68);
    if (iVar7 == 0) {
      *(undefined4 *)(param_1 + 0x4d0) = 6;
      return;
    }
    break;
  case 5:
    iVar7 = FUN_141ed1040(*(longlong *)(param_1 + 0x480) + 0xa8,_UNK_142116f58);
    if (iVar7 == 0) {
      if (((*(char *)(param_1 + 0x4ca) != '\0') &&
          (lVar10 = *(longlong *)(*(longlong *)(param_1 + 0x478) + 0x2520), lVar10 != 0)) &&
         (iVar7 = FUN_141ed1040(lVar10 + 0xa8,_UNK_142116f48), iVar7 == 0)) {
        FUN_141ede800(lVar10);
        FUN_141ed4880(lVar10 + 0xa8,_UNK_142116f48,0,_DAT_142756574);
        *(undefined4 *)(lVar10 + 0x1a0) = 1;
      }
      *(undefined4 *)(param_1 + 0x4d0) = 2;
      return;
    }
    break;
  case 7:
    FUN_1413fd060(*(undefined8 *)(param_1 + 0x478));
    if ((*(char *)(param_1 + 0x4ca) != '\0') &&
       (*(longlong *)(*(longlong *)(param_1 + 0x478) + 0x2520) != 0)) {
      FUN_14168fb70();
    }
    *(undefined4 *)(param_1 + 0x4d0) = 8;
    return;
  case 8:
    lVar10 = *(longlong *)(param_1 + 0x478);
    iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1a0) + 0xa8,_UNK_1421151c0);
    if ((((iVar7 != 0) ||
         (iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1d8) + 0xa8,_UNK_142115110), iVar7 != 0))
        || ((*(longlong *)(lVar10 + 0x1e0) != 0 &&
            (iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1e0) + 0xa8,_UNK_142115de0), iVar7 != 0)
            ))) ||
       ((((iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1e8) + 0xa8,_UNK_142115eb8), iVar7 != 0 ||
          (cVar5 = (**(code **)(**(longlong **)(lVar10 + 0x1f0) + 600))(), cVar5 != '\0')) ||
         (cVar5 = FUN_1413f8e50(*(undefined8 *)(lVar10 + 0x2508)), cVar5 != '\0')) ||
        ((cVar5 = FUN_1413f8e50(*(undefined8 *)(lVar10 + 0x2510)), cVar5 != '\0' ||
         (cVar5 = FUN_1413f8e50(*(undefined8 *)(lVar10 + 0x2518)), cVar5 != '\0')))))) {
DAT_141ca04f1:
      iVar7 = FUN_1417edad0();
      if ((iVar7 == 0) && (*(char *)(param_1 + 0x4a9) == '\0')) {
        return;
      }
      lVar10 = *(longlong *)(param_1 + 0x478);
      if ((*(longlong *)(lVar10 + 0x1a0) != 0) &&
         ((iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1a0) + 0xa8,_UNK_1421151c0), iVar7 != 0 ||
          (iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1a0) + 0xa8,_UNK_1421151b0), iVar7 != 0)))
         ) {
        FUN_1413feac0(*(undefined8 *)(lVar10 + 0x1a0));
      }
      if ((*(longlong *)(lVar10 + 0x1a8) != 0) &&
         ((iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1a8) + 0xa8,_UNK_1421151c0), iVar7 != 0 ||
          (iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1a8) + 0xa8,_UNK_1421151b0), iVar7 != 0)))
         ) {
        FUN_1413feac0(*(undefined8 *)(lVar10 + 0x1a8));
      }
      uVar11 = _UNK_142115110;
      if ((*(longlong *)(lVar10 + 0x1d8) != 0) &&
         ((iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1d8) + 0xa8,_UNK_142115110),
          uVar13 = _UNK_142115100, iVar7 != 0 ||
          (iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1d8) + 0xa8,_UNK_142115100), iVar7 != 0)))
         ) {
        lVar2 = *(longlong *)(lVar10 + 0x1d8);
        lVar8 = lVar2 + 0xa8;
        iVar7 = FUN_141ed1040(lVar8,uVar13);
        if ((iVar7 != 0) ||
           ((((iVar7 = FUN_141ed1040(lVar8,uVar11), uVar4 = _UNK_142115118, uVar13 = uVar11,
              iVar7 != 0 ||
              (iVar7 = FUN_141ed1040(lVar8,_UNK_142115118), uVar11 = _UNK_142115128, uVar13 = uVar4,
              iVar7 != 0)) ||
             (iVar7 = FUN_141ed1040(lVar8,_UNK_142115128), uVar4 = _UNK_142115130, uVar13 = uVar11,
             iVar7 != 0)) ||
            ((iVar7 = FUN_141ed1040(lVar8,_UNK_142115130), uVar11 = _UNK_142115140, uVar13 = uVar4,
             iVar7 != 0 ||
             (iVar7 = FUN_141ed1040(lVar8,_UNK_142115140), uVar13 = uVar11, iVar7 != 0)))))) {
          FUN_141ed8320(lVar2,uVar13);
        }
      }
      uVar11 = _UNK_142115de0;
      if ((*(longlong *)(lVar10 + 0x1e0) != 0) &&
         ((iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1e0) + 0xa8,_UNK_142115de0),
          uVar13 = _UNK_142115dd0, iVar7 != 0 ||
          (iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1e0) + 0xa8,_UNK_142115dd0), iVar7 != 0)))
         ) {
        lVar8 = *(longlong *)(lVar10 + 0x1e0);
        iVar7 = FUN_141ed1040(lVar8 + 0xa8,uVar13);
        if ((iVar7 != 0) ||
           (iVar7 = FUN_141ed1040(lVar8 + 0xa8,uVar11), uVar13 = uVar11, iVar7 != 0)) {
          FUN_141ed8320(lVar8,uVar13);
        }
      }
      uVar11 = _UNK_142115eb8;
      if ((*(longlong *)(lVar10 + 0x1e8) != 0) &&
         ((iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1e8) + 0xa8,_UNK_142115eb8),
          uVar13 = _DAT_142115ea8, iVar7 != 0 ||
          (iVar7 = FUN_141ed1040(*(longlong *)(lVar10 + 0x1e8) + 0xa8,_DAT_142115ea8), iVar7 != 0)))
         ) {
        lVar8 = *(longlong *)(lVar10 + 0x1e8);
        iVar7 = FUN_141ed1040(lVar8 + 0xa8,uVar13);
        if ((iVar7 != 0) ||
           (iVar7 = FUN_141ed1040(lVar8 + 0xa8,uVar11), uVar13 = uVar11, iVar7 != 0)) {
          FUN_141ed8320(lVar8,uVar13);
        }
      }
      if ((*(longlong **)(lVar10 + 0x1f0) != (longlong *)0x0) &&
         ((cVar5 = (**(code **)(**(longlong **)(lVar10 + 0x1f0) + 600))(), cVar5 != '\0' ||
          (cVar5 = (**(code **)(**(longlong **)(lVar10 + 0x1f0) + 0x250))(), cVar5 != '\0')))) {
        (**(code **)(**(longlong **)(lVar10 + 0x1f0) + 0x260))();
      }
      uVar16 = 0;
      plVar14 = (longlong *)(lVar10 + 0x1b0);
      do {
        if (*plVar14 != 0) {
          lVar8 = *plVar14 + 0xa8;
          iVar7 = FUN_141ed1040(lVar8,_DAT_142115178);
          if ((((iVar7 != 0) || (iVar7 = FUN_141ed1040(lVar8,_DAT_142115160), iVar7 != 0)) ||
              (iVar7 = FUN_141ed1040(lVar8,_DAT_142115190), iVar7 != 0)) ||
             (cVar5 = FUN_1413fe290(*plVar14), cVar5 != '\0')) {
            FUN_1413fe100(*plVar14);
          }
        }
        uVar11 = _UNK_142116f40;
        uVar16 = uVar16 + 1;
        plVar14 = plVar14 + 1;
      } while (uVar16 < 5);
      plVar14 = *(longlong **)(lVar10 + 0x2520);
      if (plVar14 != (longlong *)0x0) {
        iVar7 = FUN_141ed1040(plVar14 + 0x15,_UNK_142116f40);
        uVar13 = _UNK_142116f58;
        if (iVar7 == 0) {
          iVar7 = FUN_141ed1040(plVar14 + 0x15,_UNK_142116f58);
          uVar11 = _UNK_142116f50;
          if (((iVar7 != 0) ||
              (iVar7 = FUN_141ed1040(plVar14 + 0x15,_UNK_142116f50), uVar4 = _UNK_142116f68,
              uVar13 = uVar11, iVar7 != 0)) ||
             (iVar7 = FUN_141ed1040(plVar14 + 0x15,_UNK_142116f68), uVar13 = uVar4, iVar7 != 0)) {
            FUN_141ed8320(plVar14,uVar13);
          }
        }
        else {
          lVar8 = (**(code **)(*plVar14 + 400))(plVar14);
          plVar9 = (longlong *)FUN_141edae10(*(undefined8 *)(lVar8 + 0x10),uVar11);
          if (plVar9 != (longlong *)0x0) {
            *(int *)((longlong)plVar9 + 0x34) = (int)plVar9[8];
            *(uint *)(plVar9 + 6) = *(uint *)(plVar9 + 6) & 0xffffffcf | 8;
            (**(code **)(*plVar9 + 0x20))(plVar9);
          }
          FUN_141ebfdd0(plVar14 + 0x1d,uVar11);
        }
      }
      if (*(longlong *)(lVar10 + 0x2508) != 0) {
        FUN_1413f8dc0();
      }
      if (*(longlong *)(lVar10 + 0x2510) != 0) {
        FUN_1413f8dc0();
      }
      plVar14 = *(longlong **)(lVar10 + 0x2518);
      if (plVar14 != (longlong *)0x0) {
        uVar11 = (**(code **)(*plVar14 + 0x240))();
        iVar7 = FUN_141ed1040(plVar14 + 0x15,uVar11);
        if (iVar7 != 0) {
          uVar11 = (**(code **)(*plVar14 + 0x240))(plVar14);
          FUN_141ed8320(plVar14,uVar11);
        }
        uVar11 = (**(code **)(*plVar14 + 0x248))(plVar14);
        iVar7 = FUN_141ed1040(plVar14 + 0x15,uVar11);
        if (iVar7 != 0) {
          uVar11 = (**(code **)(*plVar14 + 0x248))(plVar14);
          FUN_141ed8320(plVar14,uVar11);
        }
        return;
      }
      return;
    }
    uVar16 = 0;
    puVar15 = (undefined8 *)(lVar10 + 0x1b0);
    do {
      cVar5 = FUN_1413fe230(*puVar15);
      if (cVar5 != '\0') goto DAT_141ca04f1;
      uVar16 = uVar16 + 1;
      puVar15 = puVar15 + 1;
    } while (uVar16 < 5);
    uVar6 = 0xd;
    uVar12 = 9;
code_r0x000141ca04d1:
    if (*(char *)(param_1 + 0x4a8) == '\0') {
      uVar6 = uVar12;
    }
    *(undefined4 *)(param_1 + 0x4d0) = uVar6;
    return;
  case 9:
    FUN_141660280(*(undefined8 *)(param_1 + 0x480));
    *(undefined4 *)(param_1 + 0x4d0) = 10;
    return;
  case 10:
    iVar7 = FUN_141ed1040(*(longlong *)(param_1 + 0x480) + 0xa8,_UNK_142116f58);
    if (iVar7 == 0) {
      (**(code **)(**(longlong **)(param_1 + 0x478) + 0x108))(*(longlong **)(param_1 + 0x478),0);
      *(undefined4 *)(param_1 + 0x4d0) = 0xb;
      return;
    }
    break;
  case 0xb:
    FUN_141660210(*(undefined8 *)(param_1 + 0x480));
    *(undefined4 *)(param_1 + 0x4d0) = 0xc;
    return;
  case 0xc:
    iVar7 = FUN_141ed1040(*(longlong *)(param_1 + 0x480) + 0xa8,_UNK_142116f68);
    if (iVar7 == 0) {
      *(undefined4 *)(param_1 + 0x4d0) = 0xd;
      return;
    }
    break;
  case 0xd:
    uVar11 = FUN_14000f0b0();
    FUN_14000f150(uVar11);
  }
  return;
}

