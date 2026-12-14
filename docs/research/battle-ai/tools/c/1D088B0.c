
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141d088b0(longlong param_1)

{
  uint uVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong lVar9;
  undefined8 uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  longlong *plVar14;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined4 uStack_64;
  undefined *puStack_60;
  longlong lStack_58;
  undefined **ppuStack_28;
  
  cVar2 = FUN_141d0ba60();
  if (cVar2 == '\0') {
    return;
  }
  cVar2 = FUN_141d07be0(param_1);
  if (cVar2 != '\0') {
    return;
  }
  if (*(longlong *)(param_1 + 0x28) == 0) {
    return;
  }
  iVar4 = FUN_141ed1040(*(longlong *)(param_1 + 0x28) + 0xa8,_DAT_142116c50);
  if (iVar4 == 0) {
    return;
  }
  lVar6 = FUN_14000f410();
  if (*(char *)(lVar6 + 0x5fc) != '\0') {
    return;
  }
  lVar6 = FUN_14000f0b0();
  plVar14 = *(longlong **)(lVar6 + 0x20);
  plVar7 = plVar14 + *(longlong *)(lVar6 + 0x10);
  for (; plVar14 != plVar7; plVar14 = plVar14 + 1) {
    lVar6 = *plVar14;
    iVar4 = FUN_141f3ae00(lVar6 + 0x71,&UNK_1420a6188);
    if (iVar4 == 0) {
      if (lVar6 != 0) {
        if (*(char *)(*(longlong *)(lVar6 + 0x478) + 0x10b) == '\0') {
          return;
        }
        iVar4 = func_0x000141568e80(*(longlong *)(*(longlong *)(lVar6 + 0x478) + 0x138) + 0x60);
        if (1 < iVar4 - 3U) {
          return;
        }
      }
      break;
    }
  }
  lVar6 = FUN_14000f0b0();
  if (*(longlong *)(lVar6 + 0x30) != 0) {
LAB_141d093d4:
    *(undefined4 *)(param_1 + 0x4c) = 0;
    return;
  }
  lVar6 = FUN_14000f0b0();
  if ((*(longlong *)(lVar6 + 0x10) == 0) ||
     (iVar4 = FUN_141f3ae00(*(longlong *)
                             (*(longlong *)(lVar6 + 0x20) + -8 + *(longlong *)(lVar6 + 0x10) * 8) +
                            0x71,&UNK_1420a6168), iVar4 != 0)) {
    lVar6 = FUN_14000f0b0();
    if (*(char *)(lVar6 + 0x50) != '\0') {
      plVar14 = *(longlong **)(lVar6 + 0x20);
      plVar7 = plVar14 + *(longlong *)(lVar6 + 0x10);
      for (; plVar14 != plVar7; plVar14 = plVar14 + 1) {
        iVar4 = FUN_141f3ae00(*plVar14 + 0x71,&UNK_1420a6148);
        if (iVar4 == 0) {
          lVar6 = FUN_14000f0b0();
          if ((*(longlong *)(lVar6 + 0x10) != 0) &&
             (iVar4 = FUN_141f3ae00(*(longlong *)
                                     (*(longlong *)(lVar6 + 0x20) + -8 +
                                     *(longlong *)(lVar6 + 0x10) * 8) + 0x71,&UNK_1420a6130),
             iVar4 == 0)) goto LAB_141d08b38;
          break;
        }
      }
    }
    lVar6 = FUN_14000f0b0();
    if ((*(longlong *)(lVar6 + 0x10) == 0) ||
       (iVar4 = FUN_141f3ae00(*(longlong *)
                               (*(longlong *)(lVar6 + 0x20) + -8 + *(longlong *)(lVar6 + 0x10) * 8)
                              + 0x71,&UNK_1420a6298), iVar4 != 0)) {
      lVar6 = FUN_14000f0b0();
      if ((*(longlong *)(lVar6 + 0x10) == 0) ||
         (iVar4 = FUN_141f3ae00(*(longlong *)
                                 (*(longlong *)(lVar6 + 0x20) + -8 + *(longlong *)(lVar6 + 0x10) * 8
                                 ) + 0x71,&UNK_1420a6288), iVar4 != 0)) {
        lVar6 = FUN_14000f0b0();
        if ((*(longlong *)(lVar6 + 0x10) == 0) ||
           (iVar4 = FUN_141f3ae00(*(longlong *)
                                   (*(longlong *)(lVar6 + 0x20) + -8 +
                                   *(longlong *)(lVar6 + 0x10) * 8) + 0x71,&UNK_1420a6270),
           iVar4 != 0)) {
          lVar6 = FUN_14000f0b0();
          if ((*(longlong *)(lVar6 + 0x10) == 0) ||
             (iVar4 = FUN_141f3ae00(*(longlong *)
                                     (*(longlong *)(lVar6 + 0x20) + -8 +
                                     *(longlong *)(lVar6 + 0x10) * 8) + 0x71,&UNK_1420a6250),
             iVar4 != 0)) {
            lVar6 = FUN_14000f0b0();
            if ((*(longlong *)(lVar6 + 0x10) == 0) ||
               (iVar4 = FUN_141f3ae00(*(longlong *)
                                       (*(longlong *)(lVar6 + 0x20) + -8 +
                                       *(longlong *)(lVar6 + 0x10) * 8) + 0x71,&UNK_1420a6238),
               iVar4 != 0)) goto LAB_141d093d4;
          }
        }
      }
    }
  }
LAB_141d08b38:
  iVar4 = FUN_1417ead50(9);
  uVar5 = 0;
  if (iVar4 == 0) {
    iVar4 = FUN_1417ead50(10);
    if (iVar4 != 0) {
      lVar6 = *(longlong *)(param_1 + 0x28);
      if ((lVar6 != 0) && (*(longlong *)(lVar6 + 0x1f8) != 0)) {
        plVar14 = (longlong *)(lVar6 + 0x1d0);
        plVar7 = plVar14;
        uVar11 = uVar5;
        do {
          if (((*plVar7 != 0) && (uVar12 = *(uint *)(*plVar7 + 0x88), uVar12 < 7)) && (uVar12 == 5))
          goto LAB_141d08c00;
          uVar11 = uVar11 + 1;
          plVar7 = plVar7 + 1;
        } while (uVar11 < 7);
      }
      goto LAB_141d0927c;
    }
    iVar4 = FUN_1417ead50(0xb);
    if (iVar4 != 0) {
      lVar6 = *(longlong *)(param_1 + 0x28);
      if ((lVar6 != 0) && (*(longlong *)(lVar6 + 0x1e8) != 0)) {
        plVar14 = (longlong *)(lVar6 + 0x1d0);
        plVar7 = plVar14;
        uVar11 = uVar5;
        do {
          if (((*plVar7 != 0) && (uVar12 = *(uint *)(*plVar7 + 0x88), uVar12 < 7)) && (uVar12 == 3))
          goto LAB_141d08cd3;
          uVar11 = uVar11 + 1;
          plVar7 = plVar7 + 1;
        } while (uVar11 < 7);
      }
      goto LAB_141d0927c;
    }
    iVar4 = FUN_1417ead50(0xd);
    if (iVar4 != 0) {
      lVar6 = *(longlong *)(param_1 + 0x28);
      if ((lVar6 != 0) && (*(longlong *)(lVar6 + 0x1e0) != 0)) {
        plVar14 = (longlong *)(lVar6 + 0x1d0);
        plVar7 = plVar14;
        uVar11 = uVar5;
        do {
          if (((*plVar7 != 0) && (uVar12 = *(uint *)(*plVar7 + 0x88), uVar12 < 7)) && (uVar12 == 2))
          goto LAB_141d08db0;
          uVar11 = uVar11 + 1;
          plVar7 = plVar7 + 1;
        } while (uVar11 < 7);
      }
      goto LAB_141d0927c;
    }
    iVar4 = FUN_1417ead50(0xc);
    if (iVar4 != 0) {
      lVar6 = *(longlong *)(param_1 + 0x28);
      if ((lVar6 != 0) && (*(longlong *)(lVar6 + 0x1f0) != 0)) {
        plVar14 = (longlong *)(lVar6 + 0x1d0);
        plVar7 = plVar14;
        uVar11 = uVar5;
        do {
          if (((*plVar7 != 0) && (uVar12 = *(uint *)(*plVar7 + 0x88), uVar12 < 7)) && (uVar12 == 4))
          goto LAB_141d08e83;
          uVar11 = uVar11 + 1;
          plVar7 = plVar7 + 1;
        } while (uVar11 < 7);
      }
      goto LAB_141d0927c;
    }
    iVar4 = FUN_1417ead50(0xe);
    if (iVar4 != 0) {
      if ((*(longlong *)(param_1 + 0x28) != 0) &&
         (plVar14 = (longlong *)(*(longlong *)(param_1 + 0x28) + 0x1d0), plVar7 = plVar14,
         uVar11 = uVar5, *plVar14 != 0)) {
        do {
          if ((*plVar7 != 0) && ((uVar12 = *(uint *)(*plVar7 + 0x88), uVar12 < 7 && (uVar12 == 0))))
          goto LAB_141d08f50;
          uVar11 = uVar11 + 1;
          plVar7 = plVar7 + 1;
        } while (uVar11 < 7);
      }
      goto LAB_141d0927c;
    }
    iVar4 = FUN_1417ead50(0xf);
    if (iVar4 != 0) {
      lVar6 = *(longlong *)(param_1 + 0x28);
      if ((lVar6 != 0) && (*(longlong *)(lVar6 + 0x200) != 0)) {
        plVar14 = (longlong *)(lVar6 + 0x1d0);
        plVar7 = plVar14;
        uVar11 = uVar5;
        do {
          if (((*plVar7 != 0) && (uVar12 = *(uint *)(*plVar7 + 0x88), uVar12 < 7)) && (uVar12 == 6))
          goto LAB_141d09020;
          uVar11 = uVar11 + 1;
          plVar7 = plVar7 + 1;
        } while (uVar11 < 7);
      }
      goto LAB_141d0927c;
    }
    iVar4 = FUN_1417ead50(0x11);
    if (iVar4 == 0) {
      iVar4 = FUN_1417ead50(0x12);
      if (iVar4 != 0) {
        puVar8 = (undefined8 *)FUN_1400b1bc0();
        iVar4 = FUN_141528630(*puVar8);
        if (((iVar4 == 0) && (*(longlong *)(param_1 + 0x28) != 0)) &&
           (plVar14 = (longlong *)(*(longlong *)(param_1 + 0x28) + 0x1d0), plVar7 = plVar14,
           uVar11 = uVar5, *plVar14 != 0)) {
          do {
            if (((*plVar7 != 0) && (uVar12 = *(uint *)(*plVar7 + 0x88), uVar12 < 7)) &&
               (uVar12 == 0)) goto LAB_141d09240;
            uVar11 = uVar11 + 1;
            plVar7 = plVar7 + 1;
          } while (uVar11 < 7);
        }
      }
      goto LAB_141d0927c;
    }
    uVar11 = 1;
    plVar7 = *(longlong **)(_DAT_142e98bc8 + 0x1ee2b8);
    if (plVar7 != (longlong *)0x0) {
      FUN_1417ed7d0();
      cVar2 = FUN_141dfaea0(*(longlong *)(*plVar7 + 0x6ff8) + 0xf58);
      if (cVar2 != '\0') {
        lVar6 = *(longlong *)(*plVar7 + 0x88);
        if (lVar6 == 0) {
          cVar2 = (**(code **)(*(longlong *)(*plVar7 + 0x58) + 8))();
        }
        else {
          cVar2 = *(char *)(lVar6 + 8);
        }
        if (cVar2 != '\x12') goto LAB_141d090f1;
      }
      uVar11 = 0;
    }
LAB_141d090f1:
    if (*(char *)(_DAT_142e98bc8 + 0x1ee2a0) == '\0') {
      puVar8 = (undefined8 *)FUN_1400b1bc0();
      iVar4 = FUN_141528630(*puVar8);
      if (((iVar4 == 0) && (*(longlong *)(param_1 + 0x28) != 0)) &&
         (plVar14 = (longlong *)(*(longlong *)(param_1 + 0x28) + 0x1d0), plVar7 = plVar14,
         uVar12 = uVar5, *plVar14 != 0)) {
        do {
          if (((*plVar7 != 0) && (uVar1 = *(uint *)(*plVar7 + 0x88), uVar1 < 7)) &&
             (uVar13 = uVar5, uVar1 == 0)) goto LAB_141d09170;
          uVar12 = uVar12 + 1;
          plVar7 = plVar7 + 1;
        } while (uVar12 < 7);
      }
      goto LAB_141d091a2;
    }
    bVar3 = FUN_141e88860();
    uVar11 = (uint)bVar3;
    goto LAB_141d091a5;
  }
  cVar2 = FUN_141d0bb60(param_1);
  if (cVar2 == '\0') goto LAB_141d0927c;
  FUN_1417ed7d0();
  FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
  uVar5 = *(uint *)(param_1 + 0x4c) | 0x10;
  goto LAB_141d09279;
  while( true ) {
    uVar13 = uVar13 + 1;
    plVar14 = plVar14 + 1;
    if (6 < uVar13) break;
LAB_141d09170:
    lVar6 = *plVar14;
    if (((lVar6 != 0) && (*(uint *)(lVar6 + 0x88) < 7)) && (*(uint *)(lVar6 + 0x88) == 0)) {
      if ((*(uint *)(lVar6 + 0x40) >> 2 & 1) != 0) goto LAB_141d091a5;
      break;
    }
  }
LAB_141d091a2:
  uVar11 = 0;
LAB_141d091a5:
  if (*(int *)(_DAT_142e98bc8 + 0x1ed4ac) == 0) {
    uVar5 = uVar11;
  }
  if ((char)uVar5 == '\0') goto LAB_141d0927c;
  uVar5 = *(uint *)(param_1 + 0x4c) | 0x80;
LAB_141d09279:
  *(uint *)(param_1 + 0x4c) = uVar5;
  goto LAB_141d0927c;
  while( true ) {
    uVar5 = uVar5 + 1;
    plVar14 = plVar14 + 1;
    if (6 < uVar5) break;
LAB_141d09240:
    lVar6 = *plVar14;
    if (((lVar6 != 0) && (*(uint *)(lVar6 + 0x88) < 7)) && (*(uint *)(lVar6 + 0x88) == 0)) {
      if ((*(uint *)(lVar6 + 0x40) >> 2 & 1) != 0) {
        uVar5 = *(uint *)(param_1 + 0x4c) | 0x100;
        goto LAB_141d09279;
      }
      break;
    }
  }
  goto LAB_141d0927c;
  while( true ) {
    uVar5 = uVar5 + 1;
    plVar14 = plVar14 + 1;
    if (6 < uVar5) break;
LAB_141d09020:
    lVar6 = *plVar14;
    if (((lVar6 != 0) && (*(uint *)(lVar6 + 0x88) < 7)) && (*(uint *)(lVar6 + 0x88) == 6)) {
      if ((*(uint *)(lVar6 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
        uVar5 = *(uint *)(param_1 + 0x4c) | 0x40;
        goto LAB_141d09279;
      }
      break;
    }
  }
  goto LAB_141d0927c;
  while( true ) {
    uVar5 = uVar5 + 1;
    plVar14 = plVar14 + 1;
    if (6 < uVar5) break;
LAB_141d08f50:
    lVar6 = *plVar14;
    if ((lVar6 != 0) && ((*(uint *)(lVar6 + 0x88) < 7 && (*(uint *)(lVar6 + 0x88) == 0)))) {
      if ((*(uint *)(lVar6 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
        uVar5 = *(uint *)(param_1 + 0x4c) | 2;
        goto LAB_141d09279;
      }
      break;
    }
  }
  goto LAB_141d0927c;
  while( true ) {
    uVar5 = uVar5 + 1;
    plVar14 = plVar14 + 1;
    if (6 < uVar5) break;
LAB_141d08e83:
    lVar6 = *plVar14;
    if (((lVar6 != 0) && (*(uint *)(lVar6 + 0x88) < 7)) && (*(uint *)(lVar6 + 0x88) == 4)) {
      if ((*(uint *)(lVar6 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
        uVar5 = *(uint *)(param_1 + 0x4c) | 8;
        goto LAB_141d09279;
      }
      break;
    }
  }
  goto LAB_141d0927c;
  while( true ) {
    uVar5 = uVar5 + 1;
    plVar14 = plVar14 + 1;
    if (6 < uVar5) break;
LAB_141d08db0:
    lVar6 = *plVar14;
    if (((lVar6 != 0) && (*(uint *)(lVar6 + 0x88) < 7)) && (*(uint *)(lVar6 + 0x88) == 2)) {
      if ((*(uint *)(lVar6 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
        uVar5 = *(uint *)(param_1 + 0x4c) | 1;
        goto LAB_141d09279;
      }
      break;
    }
  }
  goto LAB_141d0927c;
  while( true ) {
    uVar5 = uVar5 + 1;
    plVar14 = plVar14 + 1;
    if (6 < uVar5) break;
LAB_141d08cd3:
    lVar6 = *plVar14;
    if (((lVar6 != 0) && (*(uint *)(lVar6 + 0x88) < 7)) && (*(uint *)(lVar6 + 0x88) == 3)) {
      if ((*(uint *)(lVar6 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
        uVar5 = *(uint *)(param_1 + 0x4c) | 0x20;
        goto LAB_141d09279;
      }
      break;
    }
  }
  goto LAB_141d0927c;
  while( true ) {
    uVar5 = uVar5 + 1;
    plVar14 = plVar14 + 1;
    if (6 < uVar5) break;
LAB_141d08c00:
    lVar6 = *plVar14;
    if (((lVar6 != 0) && (*(uint *)(lVar6 + 0x88) < 7)) && (*(uint *)(lVar6 + 0x88) == 5)) {
      if ((*(uint *)(lVar6 + 0x40) >> 2 & 1) != 0) {
        FUN_1417ed7d0();
        FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
        uVar5 = *(uint *)(param_1 + 0x4c) | 4;
        goto LAB_141d09279;
      }
      break;
    }
  }
LAB_141d0927c:
  lVar6 = _DAT_142e99460;
  if (_DAT_142e99460 != 0) {
    lVar9 = FUN_14000f0b0();
    *(undefined1 *)(*(longlong *)(lVar9 + 0x48) + 0x70) = 1;
    if ((char)*(uint *)(lVar6 + 0x4c) < '\0') {
      FUN_141526160(_DAT_143510118,0);
      FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
      uStack_78 = 1;
      uStack_70 = 2;
      uStack_64 = 1;
      lVar9 = FUN_14000f0b0();
      lVar9 = *(longlong *)(lVar9 + 0x48);
      puStack_60 = &UNK_14268ba40;
      ppuStack_28 = &puStack_60;
      lStack_58 = lVar9;
      uVar10 = FUN_14000f0b0();
      FUN_1405a0080(uVar10,&UNK_142082db8,&uStack_78,&puStack_60);
      lVar9 = *(longlong *)(lVar9 + 0x50);
      if (lVar9 != 0) {
        LOCK();
        *(undefined4 *)(lVar9 + 0x70) = 1;
        UNLOCK();
        SetEvent(*(undefined8 *)(lVar9 + 0x60));
        WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar9 + 8) + 0x20),0xffffffff);
      }
      uVar5 = *(uint *)(lVar6 + 0x4c) & 0xffffff7f;
    }
    else {
      if ((*(uint *)(lVar6 + 0x4c) >> 8 & 1) == 0) {
        return;
      }
      FUN_141526160(_DAT_143510118,0);
      FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
      FUN_14173eab0();
      uVar5 = *(uint *)(lVar6 + 0x4c) & 0xfffffeff;
    }
    *(uint *)(lVar6 + 0x4c) = uVar5;
    FUN_1417ed7d0();
  }
  return;
}

