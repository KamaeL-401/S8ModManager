
undefined8 * FUN_141b13010(undefined8 param_1,undefined8 param_2,int param_3,int param_4)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  undefined4 auStack_30 [2];
  undefined8 uStack_28;
  
  uVar4 = 0xfffffffffffffffe;
  lVar1 = FUN_140014ed0();
  auStack_30[0] = 0x37;
  puVar3 = (undefined8 *)0x0;
  uStack_28 = 0;
  puVar2 = (undefined8 *)
           (**(code **)(**(longlong **)(lVar1 + 0x28) + 0x28))
                     (*(longlong **)(lVar1 + 0x28),0xb0,auStack_30);
  if (puVar2 != (undefined8 *)0x0) {
    *puVar2 = &UNK_1426c91a0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    FUN_140648a10(puVar2 + 3);
    FUN_140648a50(puVar2 + 6);
    puVar2[9] = 0;
    *(undefined4 *)(puVar2 + 10) = 0;
    *(undefined4 *)((longlong)puVar2 + 0x54) = 0xffffffff;
    *puVar2 = &UNK_1426c9188;
    puVar2[0xb] = 0;
    *(undefined4 *)(puVar2 + 0xc) = 0;
    *(undefined4 *)((longlong)puVar2 + 0x94) = 0;
    puVar3 = puVar2 + 0xd;
    lVar1 = 3;
    do {
      *(undefined8 *)((longlong)puVar3 + -4) = 0;
      *(undefined8 *)((longlong)puVar3 + 4) = 0;
      puVar3 = puVar3 + 2;
      lVar1 = lVar1 + -1;
    } while (lVar1 != 0);
    puVar2[0x13] = 0;
    puVar2[0x14] = 0;
    puVar2[0x15] = 0;
    puVar3 = puVar2;
  }
  FUN_141b147e0(puVar3,param_2,param_3 != 0,0,uVar4);
  *(uint *)(puVar3 + 0xb) = (uint)(param_4 == 0);
  FUN_141b14560(puVar3);
  return puVar3;
}

