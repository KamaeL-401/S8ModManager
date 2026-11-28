
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd1d30(longlong param_1)

{
  uint uVar1;
  longlong lVar2;
  char cVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  longlong lVar7;
  undefined8 uVar8;
  longlong lVar9;
  longlong *plVar10;
  undefined8 *puVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  longlong *plVar15;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined4 uStack_64;
  undefined *puStack_60;
  longlong lStack_58;
  undefined1 *puStack_30;
  undefined **ppuStack_28;
  
  puStack_30 = (undefined1 *)0x141bd1d3e;
  lVar7 = FUN_14000f0b0();
  if ((*(longlong *)(lVar7 + 0x10) == 0) ||
     (*(longlong *)(*(longlong *)(lVar7 + 0x20) + -8 + *(longlong *)(lVar7 + 0x10) * 8) != param_1))
  {
    return;
  }
  lVar7 = *(longlong *)(*(longlong *)(param_1 + 0x478) + 0x138);
  if (*(longlong *)(lVar7 + 0x40) != 0) {
    *(undefined1 *)(lVar7 + 0x49) = 1;
    puStack_30 = (undefined1 *)0x141bd1d87;
    (**(code **)(**(longlong **)(lVar7 + 0x40) + 0x10))();
    *(undefined1 *)(lVar7 + 0x49) = 0;
    puStack_30 = &LAB_141bd1d96;
    (**(code **)(*(longlong *)(lVar7 + 0x10) + 0x20))(lVar7 + 0x10);
  }
  lVar9 = _DAT_142e99460;
  if (_DAT_142e99460 != 0) {
    lVar7 = *(longlong *)(*(longlong *)(*(longlong *)(lVar7 + 0x60) + 8) + 0x130);
    lVar2 = *(longlong *)(lVar7 + 0x40);
    if (lVar2 == 0) {
      puStack_30 = &LAB_141bd1dc9;
      iVar5 = (**(code **)(*(longlong *)(lVar7 + 0x10) + 8))();
    }
    else {
      iVar5 = *(int *)(lVar2 + 8);
    }
    if (*(longlong *)(lVar9 + 0x28) != 0) {
      puStack_30 = &LAB_141bd1de0;
      FUN_14163ab50(*(longlong *)(lVar9 + 0x28),0,iVar5 == 3);
    }
  }
  lVar7 = *(longlong *)(*(longlong *)(param_1 + 0x478) + 0x138);
  lVar9 = *(longlong *)(lVar7 + 0x40);
  if (lVar9 == 0) {
    puStack_30 = &LAB_141bd1e10;
    iVar5 = (**(code **)(*(longlong *)(lVar7 + 0x10) + 8))();
  }
  else {
    iVar5 = *(int *)(lVar9 + 8);
  }
  if (iVar5 == 0x2d) {
    *(undefined4 *)(param_1 + 8) = 0x7ffffffd;
    puStack_30 = (undefined1 *)0x141bd1e21;
    uVar8 = FUN_14000f0b0();
    puStack_30 = &LAB_141bd1e29;
    FUN_14000f150(uVar8);
  }
  lVar7 = _DAT_142e99460;
  if (_DAT_142e99460 == 0) {
    return;
  }
  cVar3 = FUN_141d0ba60();
  if (cVar3 == '\0') {
    return;
  }
  cVar3 = FUN_141d07be0(lVar7);
  if (cVar3 != '\0') {
    return;
  }
  if (*(longlong *)(lVar7 + 0x28) == 0) {
    return;
  }
  iVar5 = FUN_141ed1040(*(longlong *)(lVar7 + 0x28) + 0xa8,_UNK_142116c50);
  if (iVar5 == 0) {
    return;
  }
  lVar9 = FUN_14000f410();
  if (*(char *)(lVar9 + 0x5fc) != '\0') {
    return;
  }
  lVar9 = FUN_14000f0b0();
  plVar15 = *(longlong **)(lVar9 + 0x20);
  plVar10 = plVar15 + *(longlong *)(lVar9 + 0x10);
  for (; plVar15 != plVar10; plVar15 = plVar15 + 1) {
    lVar9 = *plVar15;
    iVar5 = FUN_141f3ae00(lVar9 + 0x71,&UNK_1420a6188);
    if (iVar5 == 0) {
      if (lVar9 != 0) {
        if (*(char *)(*(longlong *)(lVar9 + 0x478) + 0x10b) == '\0') {
          return;
        }
        iVar5 = func_0x000141568e80(*(longlong *)(*(longlong *)(lVar9 + 0x478) + 0x138) + 0x60);
        if (1 < iVar5 - 3U) {
          return;
        }
      }
      break;
    }
  }
  lVar9 = FUN_14000f0b0();
  if (*(longlong *)(lVar9 + 0x30) != 0) {
DAT_141d093d4:
    *(undefined4 *)(lVar7 + 0x4c) = 0;
    return;
  }
  lVar9 = FUN_14000f0b0();
  if ((*(longlong *)(lVar9 + 0x10) == 0) ||
     (iVar5 = FUN_141f3ae00(*(longlong *)
                             (*(longlong *)(lVar9 + 0x20) + -8 + *(longlong *)(lVar9 + 0x10) * 8) +
                            0x71,&UNK_1420a6168), iVar5 != 0)) {
    lVar9 = FUN_14000f0b0();
    if (*(char *)(lVar9 + 0x50) != '\0') {
      plVar15 = *(longlong **)(lVar9 + 0x20);
      plVar10 = plVar15 + *(longlong *)(lVar9 + 0x10);
      for (; plVar15 != plVar10; plVar15 = plVar15 + 1) {
        iVar5 = FUN_141f3ae00(*plVar15 + 0x71,&UNK_1420a6148);
        if (iVar5 == 0) {
          lVar9 = FUN_14000f0b0();
          if ((*(longlong *)(lVar9 + 0x10) != 0) &&
             (iVar5 = FUN_141f3ae00(*(longlong *)
                                     (*(longlong *)(lVar9 + 0x20) + -8 +
                                     *(longlong *)(lVar9 + 0x10) * 8) + 0x71,&UNK_1420a6130),
             iVar5 == 0)) goto code_r0x000141d08b38;
          break;
        }
      }
    }
    lVar9 = FUN_14000f0b0();
    if ((*(longlong *)(lVar9 + 0x10) == 0) ||
       (iVar5 = FUN_141f3ae00(*(longlong *)
                               (*(longlong *)(lVar9 + 0x20) + -8 + *(longlong *)(lVar9 + 0x10) * 8)
                              + 0x71,&UNK_1420a6298), iVar5 != 0)) {
      lVar9 = FUN_14000f0b0();
      if ((*(longlong *)(lVar9 + 0x10) == 0) ||
         (iVar5 = FUN_141f3ae00(*(longlong *)
                                 (*(longlong *)(lVar9 + 0x20) + -8 + *(longlong *)(lVar9 + 0x10) * 8
                                 ) + 0x71,&UNK_1420a6288), iVar5 != 0)) {
        lVar9 = FUN_14000f0b0();
        if ((*(longlong *)(lVar9 + 0x10) == 0) ||
           (iVar5 = FUN_141f3ae00(*(longlong *)
                                   (*(longlong *)(lVar9 + 0x20) + -8 +
                                   *(longlong *)(lVar9 + 0x10) * 8) + 0x71,&UNK_1420a6270),
           iVar5 != 0)) {
          lVar9 = FUN_14000f0b0();
          if ((*(longlong *)(lVar9 + 0x10) == 0) ||
             (iVar5 = FUN_141f3ae00(*(longlong *)
                                     (*(longlong *)(lVar9 + 0x20) + -8 +
                                     *(longlong *)(lVar9 + 0x10) * 8) + 0x71,&UNK_1420a6250),
             iVar5 != 0)) {
            lVar9 = FUN_14000f0b0();
            if ((*(longlong *)(lVar9 + 0x10) == 0) ||
               (iVar5 = FUN_141f3ae00(*(longlong *)
                                       (*(longlong *)(lVar9 + 0x20) + -8 +
                                       *(longlong *)(lVar9 + 0x10) * 8) + 0x71,&UNK_1420a6238),
               iVar5 != 0)) goto DAT_141d093d4;
          }
        }
      }
    }
  }
code_r0x000141d08b38:
  iVar5 = FUN_1417ead50(9);
  uVar6 = 0;
  if (iVar5 == 0) {
    iVar5 = FUN_1417ead50(10);
    if (iVar5 != 0) {
      lVar9 = *(longlong *)(lVar7 + 0x28);
      if ((lVar9 != 0) && (*(longlong *)(lVar9 + 0x1f8) != 0)) {
        plVar15 = (longlong *)(lVar9 + 0x1d0);
        plVar10 = plVar15;
        uVar12 = uVar6;
        do {
          if (((*plVar10 != 0) && (uVar13 = *(uint *)(*plVar10 + 0x88), uVar13 < 7)) &&
             (uVar13 == 5)) goto code_r0x000141d08c00;
          uVar12 = uVar12 + 1;
          plVar10 = plVar10 + 1;
        } while (uVar12 < 7);
      }
      goto code_r0x000141d0927c;
    }
    iVar5 = FUN_1417ead50(0xb);
    if (iVar5 != 0) {
      lVar9 = *(longlong *)(lVar7 + 0x28);
      if ((lVar9 != 0) && (*(longlong *)(lVar9 + 0x1e8) != 0)) {
        plVar15 = (longlong *)(lVar9 + 0x1d0);
        plVar10 = plVar15;
        uVar12 = uVar6;
        do {
          if (((*plVar10 != 0) && (uVar13 = *(uint *)(*plVar10 + 0x88), uVar13 < 7)) &&
             (uVar13 == 3)) goto code_r0x000141d08cd3;
          uVar12 = uVar12 + 1;
          plVar10 = plVar10 + 1;
        } while (uVar12 < 7);
      }
      goto code_r0x000141d0927c;
    }
    iVar5 = FUN_1417ead50(0xd);
    if (iVar5 != 0) {
      lVar9 = *(longlong *)(lVar7 + 0x28);
      if ((lVar9 != 0) && (*(longlong *)(lVar9 + 0x1e0) != 0)) {
        plVar15 = (longlong *)(lVar9 + 0x1d0);
        plVar10 = plVar15;
        uVar12 = uVar6;
        do {
          if (((*plVar10 != 0) && (uVar13 = *(uint *)(*plVar10 + 0x88), uVar13 < 7)) &&
             (uVar13 == 2)) goto code_r0x000141d08db0;
          uVar12 = uVar12 + 1;
          plVar10 = plVar10 + 1;
        } while (uVar12 < 7);
      }
      goto code_r0x000141d0927c;
    }
    iVar5 = FUN_1417ead50(0xc);
    if (iVar5 != 0) {
      lVar9 = *(longlong *)(lVar7 + 0x28);
      if ((lVar9 != 0) && (*(longlong *)(lVar9 + 0x1f0) != 0)) {
        plVar15 = (longlong *)(lVar9 + 0x1d0);
        plVar10 = plVar15;
        uVar12 = uVar6;
        do {
          if (((*plVar10 != 0) && (uVar13 = *(uint *)(*plVar10 + 0x88), uVar13 < 7)) &&
             (uVar13 == 4)) goto code_r0x000141d08e83;
          uVar12 = uVar12 + 1;
          plVar10 = plVar10 + 1;
        } while (uVar12 < 7);
      }
      goto code_r0x000141d0927c;
    }
    iVar5 = FUN_1417ead50(0xe);
    if (iVar5 != 0) {
      if ((*(longlong *)(lVar7 + 0x28) != 0) &&
         (plVar15 = (longlong *)(*(longlong *)(lVar7 + 0x28) + 0x1d0), plVar10 = plVar15,
         uVar12 = uVar6, *plVar15 != 0)) {
        do {
          if ((*plVar10 != 0) &&
             ((uVar13 = *(uint *)(*plVar10 + 0x88), uVar13 < 7 && (uVar13 == 0))))
          goto code_r0x000141d08f50;
          uVar12 = uVar12 + 1;
          plVar10 = plVar10 + 1;
        } while (uVar12 < 7);
      }
      goto code_r0x000141d0927c;
    }
    iVar5 = FUN_1417ead50(0xf);
    if (iVar5 != 0) {
      lVar9 = *(longlong *)(lVar7 + 0x28);
      if ((lVar9 != 0) && (*(longlong *)(lVar9 + 0x200) != 0)) {
        plVar15 = (longlong *)(lVar9 + 0x1d0);
        plVar10 = plVar15;
        uVar12 = uVar6;
        do {
          if (((*plVar10 != 0) && (uVar13 = *(uint *)(*plVar10 + 0x88), uVar13 < 7)) &&
             (uVar13 == 6)) goto code_r0x000141d09020;
          uVar12 = uVar12 + 1;
          plVar10 = plVar10 + 1;
        } while (uVar12 < 7);
      }
      goto code_r0x000141d0927c;
    }
    iVar5 = FUN_1417ead50(0x11);
    if (iVar5 == 0) {
      iVar5 = FUN_1417ead50(0x12);
      if (iVar5 != 0) {
        puVar11 = (undefined8 *)FUN_1400b1bc0();
        iVar5 = FUN_141528630(*puVar11);
        if (((iVar5 == 0) && (*(longlong *)(lVar7 + 0x28) != 0)) &&
           (plVar15 = (longlong *)(*(longlong *)(lVar7 + 0x28) + 0x1d0), plVar10 = plVar15,
           uVar12 = uVar6, *plVar15 != 0)) {
          do {
            if (((*plVar10 != 0) && (uVar13 = *(uint *)(*plVar10 + 0x88), uVar13 < 7)) &&
               (uVar13 == 0)) goto code_r0x000141d09240;
            uVar12 = uVar12 + 1;
            plVar10 = plVar10 + 1;
          } while (uVar12 < 7);
        }
      }
      goto code_r0x000141d0927c;
    }
    uVar12 = 1;
    plVar10 = *(longlong **)(_DAT_142e98bc8 + 0x1ee2b8);
    if (plVar10 != (longlong *)0x0) {
      FUN_1417ed7d0();
      cVar3 = FUN_141dfaea0(*(longlong *)(*plVar10 + 0x6ff8) + 0xf58);
      if (cVar3 != '\0') {
        lVar9 = *(longlong *)(*plVar10 + 0x88);
        if (lVar9 == 0) {
          cVar3 = (**(code **)(*(longlong *)(*plVar10 + 0x58) + 8))();
        }
        else {
          cVar3 = *(char *)(lVar9 + 8);
        }
        if (cVar3 != '\x12') goto code_r0x000141d090f1;
      }
      uVar12 = 0;
    }
code_r0x000141d090f1:
    if (*(char *)(_DAT_142e98bc8 + 0x1ee2a0) == '\0') {
      puVar11 = (undefined8 *)FUN_1400b1bc0();
      iVar5 = FUN_141528630(*puVar11);
      if (((iVar5 == 0) && (*(longlong *)(lVar7 + 0x28) != 0)) &&
         (plVar15 = (longlong *)(*(longlong *)(lVar7 + 0x28) + 0x1d0), plVar10 = plVar15,
         uVar13 = uVar6, *plVar15 != 0)) {
        do {
          if (((*plVar10 != 0) && (uVar1 = *(uint *)(*plVar10 + 0x88), uVar1 < 7)) &&
             (uVar14 = uVar6, uVar1 == 0)) goto code_r0x000141d09170;
          uVar13 = uVar13 + 1;
          plVar10 = plVar10 + 1;
        } while (uVar13 < 7);
      }
      goto code_r0x000141d091a2;
    }
    bVar4 = FUN_141e88860();
    uVar12 = (uint)bVar4;
    goto code_r0x000141d091a5;
  }
  cVar3 = FUN_141d0bb60(lVar7);
  if (cVar3 == '\0') goto code_r0x000141d0927c;
  FUN_1417ed7d0();
  FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
  uVar6 = *(uint *)(lVar7 + 0x4c) | 0x10;
  goto code_r0x000141d09279;
  while( true ) {
    uVar14 = uVar14 + 1;
    plVar15 = plVar15 + 1;
    if (6 < uVar14) break;
code_r0x000141d09170:
    lVar9 = *plVar15;
    if (((lVar9 != 0) && (*(uint *)(lVar9 + 0x88) < 7)) && (*(uint *)(lVar9 + 0x88) == 0)) {
      if ((*(uint *)(lVar9 + 0x40) >> 2 & 1) != 0) goto code_r0x000141d091a5;
      break;
    }
  }
code_r0x000141d091a2:
  uVar12 = 0;
code_r0x000141d091a5:
  if (*(int *)(_DAT_142e98bc8 + 0x1ed4ac) == 0) {
    uVar6 = uVar12;
  }
  if ((char)uVar6 == '\0') goto code_r0x000141d0927c;
  uVar6 = *(uint *)(lVar7 + 0x4c) | 0x80;
code_r0x000141d09279:
  *(uint *)(lVar7 + 0x4c) = uVar6;
  goto code_r0x000141d0927c;
  while( true ) {
    uVar6 = uVar6 + 1;
    plVar15 = plVar15 + 1;
    if (6 < uVar6) break;
code_r0x000141d09240:
    lVar9 = *plVar15;
    if (((lVar9 != 0) && (*(uint *)(lVar9 + 0x88) < 7)) && (*(uint *)(lVar9 + 0x88) == 0)) {
      if ((*(uint *)(lVar9 + 0x40) >> 2 & 1) != 0) {
        uVar6 = *(uint *)(lVar7 + 0x4c) | 0x100;
        goto code_r0x000141d09279;
      }
      break;
    }
  }
  goto code_r0x000141d0927c;
  while( true ) {
    uVar6 = uVar6 + 1;
    plVar15 = plVar15 + 1;
    if (6 < uVar6) break;
code_r0x000141d09020:
    lVar9 = *plVar15;
    if (((lVar9 != 0) && (*(uint *)(lVar9 + 0x88) < 7)) && (*(uint *)(lVar9 + 0x88) == 6)) {
      if ((*(uint *)(lVar9 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
        uVar6 = *(uint *)(lVar7 + 0x4c) | 0x40;
        goto code_r0x000141d09279;
      }
      break;
    }
  }
  goto code_r0x000141d0927c;
  while( true ) {
    uVar6 = uVar6 + 1;
    plVar15 = plVar15 + 1;
    if (6 < uVar6) break;
code_r0x000141d08f50:
    lVar9 = *plVar15;
    if ((lVar9 != 0) && ((*(uint *)(lVar9 + 0x88) < 7 && (*(uint *)(lVar9 + 0x88) == 0)))) {
      if ((*(uint *)(lVar9 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
        uVar6 = *(uint *)(lVar7 + 0x4c) | 2;
        goto code_r0x000141d09279;
      }
      break;
    }
  }
  goto code_r0x000141d0927c;
  while( true ) {
    uVar6 = uVar6 + 1;
    plVar15 = plVar15 + 1;
    if (6 < uVar6) break;
code_r0x000141d08e83:
    lVar9 = *plVar15;
    if (((lVar9 != 0) && (*(uint *)(lVar9 + 0x88) < 7)) && (*(uint *)(lVar9 + 0x88) == 4)) {
      if ((*(uint *)(lVar9 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
        uVar6 = *(uint *)(lVar7 + 0x4c) | 8;
        goto code_r0x000141d09279;
      }
      break;
    }
  }
  goto code_r0x000141d0927c;
  while( true ) {
    uVar6 = uVar6 + 1;
    plVar15 = plVar15 + 1;
    if (6 < uVar6) break;
code_r0x000141d08db0:
    lVar9 = *plVar15;
    if (((lVar9 != 0) && (*(uint *)(lVar9 + 0x88) < 7)) && (*(uint *)(lVar9 + 0x88) == 2)) {
      if ((*(uint *)(lVar9 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
        uVar6 = *(uint *)(lVar7 + 0x4c) | 1;
        goto code_r0x000141d09279;
      }
      break;
    }
  }
  goto code_r0x000141d0927c;
  while( true ) {
    uVar6 = uVar6 + 1;
    plVar15 = plVar15 + 1;
    if (6 < uVar6) break;
code_r0x000141d08cd3:
    lVar9 = *plVar15;
    if (((lVar9 != 0) && (*(uint *)(lVar9 + 0x88) < 7)) && (*(uint *)(lVar9 + 0x88) == 3)) {
      if ((*(uint *)(lVar9 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
        uVar6 = *(uint *)(lVar7 + 0x4c) | 0x20;
        goto code_r0x000141d09279;
      }
      break;
    }
  }
  goto code_r0x000141d0927c;
  while( true ) {
    uVar6 = uVar6 + 1;
    plVar15 = plVar15 + 1;
    if (6 < uVar6) break;
code_r0x000141d08c00:
    lVar9 = *plVar15;
    if (((lVar9 != 0) && (*(uint *)(lVar9 + 0x88) < 7)) && (*(uint *)(lVar9 + 0x88) == 5)) {
      if ((*(uint *)(lVar9 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
        uVar6 = *(uint *)(lVar7 + 0x4c) | 4;
        goto code_r0x000141d09279;
      }
      break;
    }
  }
code_r0x000141d0927c:
  lVar7 = _DAT_142e99460;
  if (_DAT_142e99460 != 0) {
    lVar9 = FUN_14000f0b0();
    *(undefined1 *)(*(longlong *)(lVar9 + 0x48) + 0x70) = 1;
    if ((char)*(uint *)(lVar7 + 0x4c) < '\0') {
      FUN_141526160(uRam0000000143510118,0);
      FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
      uStack_78 = 1;
      uStack_70 = 2;
      uStack_64 = 1;
      lVar9 = FUN_14000f0b0();
      lVar9 = *(longlong *)(lVar9 + 0x48);
      puStack_60 = &UNK_14268ba40;
      ppuStack_28 = &puStack_60;
      lStack_58 = lVar9;
      uVar8 = FUN_14000f0b0();
      FUN_1405a0080(uVar8,&UNK_142082db8,&uStack_78,&puStack_60);
      lVar9 = *(longlong *)(lVar9 + 0x50);
      if (lVar9 != 0) {
        LOCK();
        *(undefined4 *)(lVar9 + 0x70) = 1;
        UNLOCK();
        SetEvent(*(undefined8 *)(lVar9 + 0x60));
        WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar9 + 8) + 0x20),0xffffffff);
      }
      uVar6 = *(uint *)(lVar7 + 0x4c) & 0xffffff7f;
    }
    else {
      if ((*(uint *)(lVar7 + 0x4c) >> 8 & 1) == 0) {
        return;
      }
      FUN_141526160(uRam0000000143510118,0);
      FUN_141565f40(lRam0000000142e99738 + 0x140,0x3a,0,0,1);
      FUN_14173eab0();
      uVar6 = *(uint *)(lVar7 + 0x4c) & 0xfffffeff;
    }
    *(uint *)(lVar7 + 0x4c) = uVar6;
    FUN_1417ed7d0();
  }
  return;
}

