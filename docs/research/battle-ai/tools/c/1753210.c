
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141753210(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  longlong lVar1;
  undefined4 uVar2;
  undefined1 auStack_138 [32];
  undefined4 uStack_118;
  undefined8 uStack_108;
  undefined8 uStack_f8;
  longlong alStack_e8 [3];
  longlong lStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined1 auStack_b8 [24];
  undefined1 auStack_a0 [24];
  undefined1 auStack_88 [24];
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined *puStack_58;
  longlong *plStack_50;
  undefined **ppuStack_20;
  ulonglong uStack_18;
  
  uStack_f8 = 0xfffffffffffffffe;
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_138;
  FUN_140595dc0(alStack_e8);
  FUN_141c9d560(alStack_e8);
  puStack_58 = &UNK_142689f70;
  plStack_50 = alStack_e8;
  ppuStack_20 = &puStack_58;
  uStack_108 = 0;
  uStack_118 = 0x4ac;
  uStack_70 = param_2;
  uStack_68 = param_3;
  FUN_1400e6d70(param_1,alStack_e8,&puStack_58,0x4d0);
  if (ppuStack_20 != (undefined **)0x0) {
    (**(code **)(*ppuStack_20 + 0x20))(ppuStack_20,ppuStack_20 != &puStack_58);
  }
  FUN_14059c060(auStack_88);
  FUN_14059c120(auStack_a0);
  uVar2 = FUN_140595cf0(auStack_b8);
  if (lStack_d0 != 0) {
    FUN_14059cd30(uVar2,lStack_d0,uStack_c8);
    lVar1 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar1 + 0x28) + 0x58))(*(longlong **)(lVar1 + 0x28),lStack_d0);
    lStack_d0 = 0;
    uStack_c8 = 0;
    uStack_c0 = 0;
  }
  if (alStack_e8[0] != 0) {
    lVar1 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar1 + 0x28) + 0x58))(*(longlong **)(lVar1 + 0x28),alStack_e8[0]);
  }
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_138);
  return;
}

