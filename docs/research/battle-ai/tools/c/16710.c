
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_140016710(undefined8 param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4,
                       undefined4 param_5,char param_6)

{
  int iVar1;
  code *pcVar2;
  char cVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  longlong lVar8;
  undefined *puVar9;
  undefined8 *puVar10;
  undefined **ppuVar11;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined8 *puVar12;
  longlong lVar13;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined8 uStack_120;
  undefined1 uStack_118;
  undefined4 uStack_114;
  undefined1 uStack_110;
  undefined1 uStack_10f;
  undefined4 uStack_10e;
  undefined8 uStack_108;
  undefined2 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined1 uStack_d8;
  longlong lStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  longlong lStack_a0;
  undefined **ppuStack_70;
  undefined *puStack_68;
  longlong lStack_60;
  undefined **ppuStack_30;
  
  ppuVar11 = &puStack_68;
  uStack_b0 = 0xfffffffffffffffe;
  cVar3 = FUN_141c67f90();
  if (cVar3 == '\0') {
    _DAT_143508d44 = (_DAT_143508d44 + 1) % 10;
    lStack_c8 = (longlong)(int)_DAT_143508d44 * 0x7d2 + 0x143503f10;
    FUN_141720190(lStack_c8,param_1);
    lVar4 = FUN_14000f0b0();
    lVar4 = *(longlong *)(lVar4 + 0x48);
    if (lVar4 != 0) {
      *(undefined4 *)(lVar4 + 0x58) = 0;
      lVar13 = 0;
      puVar5 = (undefined8 *)FUN_140010f60(extraout_XMM0_Da,0,0);
      puVar12 = (undefined8 *)puVar5[1];
      puVar10 = puVar5;
      uVar6 = FUN_140013450(extraout_XMM0_Da_00,puVar5,puVar12,&lStack_c8);
      if (0xaaaaaaaaaaaaaa9 - lVar13 != 0) {
        lVar8 = lVar13 + 1;
        puVar5[1] = uVar6;
        *puVar12 = uVar6;
        uStack_138 = 0;
        uStack_130 = 0;
        uStack_138 = FUN_140010f60(0xaaaaaaaaaaaaaa9 - lVar13,0,0);
        uStack_c0 = *puVar10;
        puVar12 = puVar10;
        FUN_1400128b0(&uStack_138,uStack_c0,puVar10);
        uStack_120 = 0;
        uStack_118 = 1;
        uStack_114 = 1;
        uStack_110 = 1;
        uStack_10e = 0x1010101;
        uStack_108 = 0;
        uStack_100 = 0x100;
        uStack_f8 = 0;
        uStack_f0 = 0;
        uStack_e8 = 0;
        uStack_e0 = param_5;
        uStack_dc = 0;
        uStack_d8 = 0;
        uStack_128 = param_2;
        uStack_124 = param_3;
        uStack_10f = param_4;
        if (param_6 == '\0') {
          puStack_68 = &UNK_14257bd18;
          lStack_60 = lVar4;
          ppuStack_30 = ppuVar11;
          uVar6 = FUN_14000f0b0();
          puVar9 = &UNK_142591b08;
        }
        else {
          puStack_a8 = &UNK_14257bce0;
          ppuStack_70 = &puStack_a8;
          lStack_a0 = lVar4;
          uVar6 = FUN_14000f0b0();
          ppuVar11 = &puStack_a8;
          puVar9 = &UNK_142591ae8;
        }
        FUN_140011b30(uVar6,puVar9,&uStack_138,ppuVar11,puVar12,lVar8);
        lVar13 = *(longlong *)(lVar4 + 0x50);
        if (lVar13 != 0) {
          LOCK();
          *(undefined4 *)(lVar13 + 0x70) = 1;
          UNLOCK();
          SetEvent(*(undefined8 *)(lVar13 + 0x60));
          puVar10 = puVar12;
          WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar13 + 8) + 0x20),0xffffffff);
        }
        iVar1 = *(int *)(lVar4 + 0x58);
        FUN_140010c50(&uStack_138);
        lVar4 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),uStack_138)
        ;
        puVar12 = (undefined8 *)*puVar10;
        *puVar10 = puVar10;
        puVar10[1] = puVar10;
        while (puVar12 != puVar10) {
          puVar5 = (undefined8 *)*puVar12;
          lVar4 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),puVar12);
          puVar12 = puVar5;
        }
        lVar4 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),puVar10);
        return (ulonglong)(iVar1 != 0);
      }
      FUN_141227b78(&UNK_142575aa0);
      pcVar2 = (code *)swi(3);
      uVar7 = (*pcVar2)();
      return uVar7;
    }
  }
  return 0;
}

