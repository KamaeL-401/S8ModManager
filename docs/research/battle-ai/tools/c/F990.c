
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14000f990(longlong *param_1,undefined4 param_2,undefined1 param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  code *pcVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong lVar10;
  longlong unaff_GS_OFFSET;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined4 uVar11;
  undefined8 in_stack_fffffffffffffee8;
  longlong lVar12;
  undefined4 uVar13;
  longlong lStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined1 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined2 uStack_cc;
  undefined8 uStack_c8;
  undefined2 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined1 uStack_98;
  longlong lStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined *puStack_68;
  longlong lStack_60;
  undefined **ppuStack_30;
  
  uVar13 = (undefined4)((ulonglong)in_stack_fffffffffffffee8 >> 0x20);
  uStack_78 = 0xfffffffffffffffe;
  cVar4 = FUN_141c67f90();
  if ((cVar4 == '\0') && (param_1[1] != 0)) {
    uVar11 = extraout_XMM0_Da;
    if ((*(short *)(_DAT_142e9c960 + 0x3b0) != 0) &&
       ((lVar6 = FUN_14000f740(), *(int *)(lVar6 + 8) == 4 ||
        (lVar6 = FUN_14000f740(), uVar11 = extraout_XMM0_Da_00, *(uint *)(lVar6 + 8) < 2)))) {
      uVar7 = FUN_14000f740();
      uVar11 = FUN_141d16d20(uVar7);
    }
    lStack_100 = 0;
    puVar8 = (undefined8 *)FUN_140010f60(uVar11,0,0);
    param_1 = (longlong *)*param_1;
    plVar9 = (longlong *)*param_1;
    if (plVar9 != param_1) {
      lVar6 = **(longlong **)(unaff_GS_OFFSET + 0x58);
      do {
        lVar12 = plVar9[2];
        _DAT_143508d44 = (_DAT_143508d44 + 1) % 10;
        lVar10 = (longlong)(int)_DAT_143508d44 * 0x7d2 + 0x143503f10;
        lStack_88 = lVar10;
        if ((*(int *)(lVar6 + 4) < _DAT_142e99204) &&
           (FUN_141228924(&DAT_142e99204), _DAT_142e99204 == -1)) {
          FUN_141228cf0(&UNK_141fa7bf0);
          FUN_1412288c4(&DAT_142e99204);
        }
        uVar11 = FUN_140014c50(0x142e99208,lVar10,0x7d2,&UNK_142575a58,lVar12);
        uVar13 = (undefined4)((ulonglong)lVar12 >> 0x20);
        puVar1 = (undefined8 *)puVar8[1];
        uVar7 = FUN_140013450(uVar11,puVar8,puVar1,&lStack_88);
        if (lStack_100 == 0xaaaaaaaaaaaaaa9) {
          FUN_141227b78(&UNK_142575aa0);
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        lStack_100 = lStack_100 + 1;
        puVar8[1] = uVar7;
        *puVar1 = uVar7;
        plVar9 = (longlong *)*plVar9;
      } while (plVar9 != param_1);
    }
    lVar6 = FUN_14000f0b0();
    lVar6 = *(longlong *)(lVar6 + 0x48);
    if (lVar6 != 0) {
      uVar11 = FUN_1417d9bf0();
      uStack_f8 = 0;
      uStack_f0 = 0;
      uStack_f8 = FUN_140010f60(uVar11,0,0);
      uStack_80 = *puVar8;
      FUN_1400128b0(&uStack_f8,uStack_80,puVar8);
      uStack_e8 = 0;
      uStack_e0 = 0;
      uStack_d4 = 0;
      uStack_d0 = 0x1010001;
      uStack_cc = 0x101;
      uStack_c8 = 0;
      uStack_c0 = 0x100;
      uStack_b8 = 0;
      uStack_b0 = 0;
      uStack_a8 = 0;
      uStack_a0 = 0;
      uStack_98 = 0;
      puStack_68 = &UNK_142575ad8;
      ppuStack_30 = &puStack_68;
      uStack_dc = param_2;
      uStack_d8 = param_3;
      lStack_60 = lVar6;
      uVar7 = FUN_14000f0b0();
      FUN_140011b30(uVar7,&UNK_142575a60,&uStack_f8,&puStack_68);
      iVar5 = FUN_141568a40(_DAT_142e99738 + 0x140);
      if (iVar5 == 0) {
        FUN_141565f40(_DAT_142e99738 + 0x140,0xf6,0,0,CONCAT44(uVar13,1));
      }
      lVar6 = *(longlong *)(lVar6 + 0x50);
      if (lVar6 != 0) {
        LOCK();
        *(undefined4 *)(lVar6 + 0x70) = 1;
        UNLOCK();
        SetEvent(*(undefined8 *)(lVar6 + 0x60));
        WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar6 + 8) + 0x20),0xffffffff);
      }
      FUN_140010c50(&uStack_f8);
      lVar6 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),uStack_f8);
    }
    puVar1 = (undefined8 *)*puVar8;
    *puVar8 = puVar8;
    puVar8[1] = puVar8;
    while (puVar1 != puVar8) {
      puVar2 = (undefined8 *)*puVar1;
      lVar6 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar1);
      puVar1 = puVar2;
    }
    lVar6 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar8);
  }
  return;
}

