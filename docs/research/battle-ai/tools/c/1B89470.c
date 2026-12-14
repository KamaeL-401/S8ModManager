
undefined8 * FUN_141b89470(undefined8 *param_1)

{
  undefined4 *puVar1;
  undefined8 *puVar2;
  uint uVar3;
  undefined4 *puVar4;
  uint uVar5;
  longlong lVar6;
  
  FUN_141edf460();
  *param_1 = &UNK_1426ce430;
  uVar5 = 0;
  param_1[0x28] = 0;
  *(undefined4 *)(param_1 + 0x29) = 0x10001;
  *(undefined1 *)((longlong)param_1 + 0x14c) = 0;
  *(undefined4 *)(param_1 + 0xa2a) = 0;
  *(undefined1 *)((longlong)param_1 + 0x5154) = 0;
  *(undefined4 *)(param_1 + 0xa2e) = 0xffffffff;
  FUN_141ed6c70(param_1 + 0xa2f);
  param_1[0xa2f] = &UNK_1425c1988;
  FUN_141ed6c70(param_1 + 0xa41);
  param_1[0xa41] = &UNK_1425c1988;
  FUN_141ed6c70(param_1 + 0xa53);
  param_1[0xa53] = &UNK_1425c1988;
  *(undefined2 *)((longlong)param_1 + 0x54c4) = 0;
  *(undefined1 *)((longlong)param_1 + 0x54c6) = 0;
  *(undefined4 *)(param_1 + 0xa99) = 0;
  *(undefined1 *)(param_1 + 0xa9b) = 0;
  puVar4 = (undefined4 *)((longlong)param_1 + 0x19c);
  lVar6 = 0x100;
  do {
    puVar4[-0x13] = 0xffffffff;
    *(undefined2 *)((longlong)puVar4 + -0x46) = 0xffff;
    *(undefined2 *)((longlong)puVar4 + -0x42) = 0xffff;
    *(undefined8 *)((longlong)puVar4 + -0x3e) = 0xffffffffffffffff;
    *(undefined8 *)((longlong)puVar4 + -0x36) = 0xffffffffffffffff;
    *(undefined8 *)(puVar4 + -0xb) = 0xffffffffffffffff;
    *(undefined2 *)((longlong)puVar4 + -0x2e) = 0xffff;
    *(undefined2 *)(puVar4 + -9) = 0xffff;
    puVar1 = puVar4 + -8;
    uVar3 = uVar5;
    do {
      *(undefined8 *)((longlong)puVar1 + -2) = 0xffffffffffffffff;
      uVar3 = uVar3 + 4;
      puVar1 = puVar1 + 2;
    } while (uVar3 < 4);
    puVar2 = (undefined8 *)((longlong)puVar4 + -0xe);
    uVar3 = uVar5;
    do {
      *(undefined8 *)((longlong)puVar2 + -0xc) = 0xffffffffffffffff;
      *puVar2 = 0xffffffffffffffff;
      *(undefined4 *)((longlong)puVar2 + -4) = 0xffffffff;
      *(undefined4 *)(puVar2 + 1) = 0xffffffff;
      uVar3 = uVar3 + 6;
      puVar2 = (undefined8 *)((longlong)puVar2 + 0xc);
    } while (uVar3 < 6);
    *puVar4 = 0;
    puVar4 = puVar4 + 0x14;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  param_1[0xa2b] = 0;
  param_1[0xa2c] = 0;
  param_1[0xa2d] = 0;
  lVar6 = (longlong)param_1 + 0x54d4;
  do {
    *(undefined8 *)(lVar6 + -4) = 0xffffffffffffffff;
    uVar5 = uVar5 + 2;
    lVar6 = lVar6 + 8;
  } while (uVar5 < 2);
  return param_1;
}

