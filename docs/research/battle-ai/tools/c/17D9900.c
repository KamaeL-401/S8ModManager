
ulonglong FUN_1417d9900(longlong param_1,int param_2,undefined8 param_3)

{
  undefined1 auVar1 [16];
  undefined8 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  undefined4 auStack_30 [2];
  undefined8 uStack_28;
  
  uVar6 = (ulonglong)param_2;
  auVar1._8_8_ = 0;
  auVar1._0_8_ = uVar6;
  uVar2 = SUB168(ZEXT816(8) * auVar1,0);
  if (SUB168(ZEXT816(8) * auVar1,8) != 0) {
    uVar2 = 0xffffffffffffffff;
  }
  lVar3 = FUN_140014ed0();
  auStack_30[0] = 0x37;
  uStack_28 = 0;
  puVar4 = (undefined8 *)
           (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x28))
                     (*(longlong **)(lVar3 + 0x28),uVar2,auStack_30);
  if (0 < param_2) {
    puVar5 = puVar4;
    do {
      *puVar5 = *(undefined8 *)((param_1 - (longlong)puVar4) + (longlong)puVar5);
      puVar5 = puVar5 + 1;
      uVar6 = uVar6 - 1;
    } while (uVar6 != 0);
  }
  uVar6 = FUN_1417d8a00(puVar4,param_2,param_3,0,0);
  if (puVar4 != (undefined8 *)0x0) {
    lVar3 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),puVar4);
    uVar6 = uVar6 & 0xffffffff;
  }
  return uVar6;
}

