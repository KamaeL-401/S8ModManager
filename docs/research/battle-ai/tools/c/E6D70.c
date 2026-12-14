
/* WARNING: Removing unreachable block (ram,0x0001400e6fdc) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1400e6d70(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
                  undefined4 param_5,undefined8 param_6,undefined8 param_7)

{
  int iVar1;
  undefined8 *puVar2;
  longlong lVar3;
  undefined8 *puVar4;
  char cVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  undefined8 uStack_e0;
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
  
  uStack_78 = 0xfffffffffffffffe;
  cVar5 = FUN_141c67f90();
  if (cVar5 == '\0') {
    _DAT_143508d44 = (_DAT_143508d44 + 1) % 10;
    lStack_88 = (longlong)(int)_DAT_143508d44 * 0x7d2 + 0x143503f10;
    FUN_141720190(lStack_88,param_1);
    lVar6 = FUN_14000f0b0();
    lVar6 = *(longlong *)(lVar6 + 0x48);
    if (lVar6 != 0) {
      *(undefined4 *)(lVar6 + 0x58) = 0;
      puVar7 = (undefined8 *)FUN_140010f60();
      puVar2 = (undefined8 *)puVar7[1];
      uVar8 = FUN_140013450();
      puVar7[1] = uVar8;
      *puVar2 = uVar8;
      uStack_f8 = 0;
      uStack_f0 = 0;
      uStack_f8 = FUN_140010f60(0xaaaaaaaaaaaaaa9,0,0);
      uStack_80 = *puVar7;
      FUN_1400128b0(&uStack_f8,uStack_80,puVar7);
      uStack_e4 = param_5;
      uStack_e0 = 0;
      uStack_d8 = 1;
      uStack_d4 = 1;
      uStack_d0 = 0x1010001;
      uStack_cc = 0x101;
      uStack_c8 = 0;
      uStack_c0 = 0x100;
      uStack_a8 = param_7;
      uStack_a0 = 0x7fffffff;
      uStack_98 = 0;
      puStack_68 = &UNK_1425b21a0;
      ppuStack_30 = &puStack_68;
      uStack_e8 = param_4;
      uStack_b8 = param_2;
      uStack_b0 = param_3;
      lStack_60 = lVar6;
      uVar8 = FUN_14000f0b0();
      FUN_1400e7340(uVar8);
      lVar3 = *(longlong *)(lVar6 + 0x50);
      if (lVar3 != 0) {
        LOCK();
        *(undefined4 *)(lVar3 + 0x70) = 1;
        UNLOCK();
        SetEvent(*(undefined8 *)(lVar3 + 0x60));
        WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar3 + 8) + 0x20),0xffffffff);
      }
      iVar1 = *(int *)(lVar6 + 0x58);
      FUN_140010c50(&uStack_f8);
      lVar6 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),uStack_f8);
      puVar2 = (undefined8 *)*puVar7;
      *puVar7 = puVar7;
      puVar7[1] = puVar7;
      while (puVar2 != puVar7) {
        puVar4 = (undefined8 *)*puVar2;
        lVar6 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar2);
        puVar2 = puVar4;
      }
      lVar6 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar7);
      return iVar1 != 0;
    }
  }
  return false;
}

