
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141713460(longlong *param_1,longlong *param_2)

{
  undefined1 uVar1;
  char cVar2;
  char cVar3;
  undefined1 auStack_138 [32];
  undefined8 uStack_118;
  undefined1 auStack_108 [16];
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined4 uStack_e8;
  undefined8 uStack_e4;
  undefined1 *puStack_d8;
  ulonglong *puStack_d0;
  undefined1 *puStack_c8;
  undefined8 uStack_c0;
  int iStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined1 auStack_78 [64];
  ulonglong auStack_38 [2];
  
  uStack_118 = 0xfffffffffffffffe;
  auStack_38[0] = _DAT_142c03448 ^ (ulonglong)auStack_138;
  uVar1 = *(undefined1 *)((longlong)param_1 + 0xe);
  cVar2 = *(char *)((longlong)param_1 + 0x3a);
  uStack_f8 = _DAT_1427b1d80;
  uStack_f0 = _UNK_1427b1d88;
  auStack_108[0] = 0;
  iStack_b8 = 0;
  uStack_b0 = 0;
  uStack_a8 = 0;
  uStack_a0 = 0;
  uStack_98 = 0;
  uStack_90 = 0;
  uStack_88 = 0;
  uStack_80 = 0xbb;
  uStack_7c = 0x100;
  uStack_e8 = 0;
  uStack_c0 = 0;
  uStack_e4 = 0x40;
  puStack_c8 = auStack_78;
  puStack_d8 = auStack_78;
  puStack_d0 = auStack_38;
  FUN_1400e74e0(&uStack_98,0,(longlong)&uStack_e4 + 4);
  cVar3 = (**(code **)(*param_1 + 0x18))(param_1,auStack_108);
  if (cVar3 != '\0') {
    (**(code **)(*param_1 + 0x10))(param_1,auStack_108);
  }
  cVar3 = FUN_1417f27f0(auStack_108);
  if (cVar3 == '\0') {
    iStack_b8 = iStack_b8 + 1;
  }
  uStack_c0 = 0;
  FUN_1417f3c50(auStack_108);
  uStack_f8 = _DAT_1427b1d80;
  uStack_f0 = _UNK_1427b1d88;
  auStack_108[0] = 0;
  iStack_b8 = 0;
  uStack_b0 = 0;
  uStack_a8 = 0;
  uStack_a0 = 0;
  uStack_98 = 0;
  uStack_90 = 0;
  uStack_88 = 0;
  uStack_80 = 0xbb;
  uStack_7c = 0x100;
  uStack_e8 = 1;
  uStack_c0 = 0;
  uStack_e4 = 0x4000000040;
  puStack_c8 = auStack_78;
  puStack_d8 = auStack_78;
  puStack_d0 = auStack_38;
  FUN_1400e74e0(&uStack_98,0,(longlong)&uStack_e4 + 4);
  cVar3 = (**(code **)(*param_2 + 0x18))(param_2,auStack_108);
  if (cVar3 != '\0') {
    (**(code **)(*param_2 + 0x10))(param_2,auStack_108);
  }
  cVar3 = FUN_1417f27f0(auStack_108);
  if (cVar3 == '\0') {
    iStack_b8 = iStack_b8 + 1;
  }
  uStack_c0 = 0;
  FUN_1417f3c50(auStack_108);
  cVar3 = (**(code **)(*param_1 + 0x48))(param_1);
  if ((cVar3 != '\0') && ((ushort)((short)param_1[1] - 0xdbU) < 3)) {
    *(undefined1 *)((longlong)param_1 + 0xe) = uVar1;
    *(bool *)((longlong)param_1 + 0x3a) = cVar2 != '\0';
    *(undefined1 *)((longlong)param_2 + 0xe) = uVar1;
    *(bool *)((longlong)param_2 + 0x3a) = cVar2 != '\0';
  }
  FUN_1412286e0(auStack_38[0] ^ (ulonglong)auStack_138);
  return;
}

