
undefined8
FUN_141568ce0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  undefined4 auStack_20 [2];
  undefined8 uStack_18;
  
  uVar4 = 0xfffffffffffffffe;
  lVar1 = FUN_140014ed0();
  auStack_20[0] = 0x35;
  puVar3 = (undefined8 *)0x0;
  uStack_18 = 0;
  puVar2 = (undefined8 *)
           (**(code **)(**(longlong **)(lVar1 + 0x118) + 0x28))
                     (*(longlong **)(lVar1 + 0x118),0x250,auStack_20,param_4,uVar4);
  if (puVar2 != (undefined8 *)0x0) {
    uVar4 = *param_1;
    FUN_141ede250(puVar2);
    *(undefined1 *)(puVar2 + 0x34) = 0;
    puVar2[0x35] = 0;
    puVar2[0x36] = 0;
    puVar2[0x37] = 0;
    puVar2[0x38] = 0;
    *(undefined2 *)(puVar2 + 0x39) = 0;
    *puVar2 = &UNK_1425deb90;
    puVar2[0x3b] = uVar4;
    puVar2[0x3c] = 0;
    puVar2[0x3d] = 0;
    puVar2[0x3e] = 0;
    puVar2[0x3f] = 0;
    puVar2[0x40] = 0;
    puVar2[0x41] = 0;
    puVar2[0x42] = 0;
    puVar2[0x43] = 0;
    puVar2[0x44] = 0;
    puVar2[0x46] = 0;
    *(undefined1 *)(puVar2 + 0x47) = 0;
    *(undefined8 *)((longlong)puVar2 + 0x23e) = 0;
    *(undefined4 *)(puVar2 + 0x49) = 0;
    *(undefined1 *)((longlong)puVar2 + 0x24c) = 0;
    puVar3 = puVar2;
  }
  param_1[2] = puVar3;
  FUN_141579e10(puVar3);
  (**(code **)(*(longlong *)param_1[2] + 0x48))();
  return 1;
}

