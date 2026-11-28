
void FUN_14000fd60(undefined8 param_1,undefined4 param_2,undefined1 param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  code *pcVar3;
  undefined8 *puVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined8 *puStack_20;
  longlong lStack_18;
  
  puStack_20 = (undefined8 *)0x0;
  lStack_18 = 0;
  puVar4 = (undefined8 *)FUN_140010f60(param_1,0,0);
  puVar1 = (undefined8 *)puVar4[1];
  puStack_20 = puVar4;
  uVar5 = FUN_140013450();
  if (lStack_18 == 0xaaaaaaaaaaaaaa9) {
    FUN_141227b78(&UNK_142575aa0);
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  lStack_18 = lStack_18 + 1;
  puVar4[1] = uVar5;
  *puVar1 = uVar5;
  FUN_14000f990(&puStack_20,param_2,param_3);
  puVar4 = puStack_20;
  puVar1 = (undefined8 *)*puStack_20;
  *puStack_20 = puStack_20;
  puStack_20[1] = puStack_20;
  while (puVar1 != puVar4) {
    puVar2 = (undefined8 *)*puVar1;
    lVar6 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar1);
    puVar1 = puVar2;
  }
  lVar6 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar4);
  return;
}

