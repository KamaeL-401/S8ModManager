
longlong FUN_141ee4fd0(undefined8 param_1,int param_2)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  undefined4 auStack_198 [2];
  undefined *puStack_190;
  undefined *puStack_188;
  undefined *puStack_180;
  undefined8 uStack_178;
  undefined4 uStack_170;
  undefined4 uStack_164;
  undefined8 uStack_128;
  undefined8 uStack_e8;
  undefined8 uStack_a8;
  undefined8 uStack_68;
  undefined8 uStack_28;
  undefined4 uStack_20;
  int iStack_1c;
  undefined4 uStack_10;
  
  auStack_198[0] = 0;
  lVar3 = 0x1434f7330;
  uStack_178 = 0;
  uStack_170 = 0;
  uStack_164 = 0;
  puStack_190 = &UNK_1420019b7;
  puStack_188 = &UNK_1420019b7;
  puStack_180 = &UNK_1420019b7;
  uStack_128 = 0;
  uStack_e8 = 0;
  uStack_a8 = 0;
  uStack_68 = 0;
  uStack_28 = 0;
  uStack_20 = 0;
  uStack_10 = 0;
  lVar1 = 0x7d;
  do {
    lVar2 = lVar1 >> 1;
    if (*(int *)(lVar2 * 400 + 0x17c + lVar3) <= param_2) {
      lVar3 = lVar3 + lVar2 * 400 + 400;
      lVar2 = lVar1 + (-1 - lVar2);
    }
    lVar1 = lVar2;
  } while (0 < lVar2);
  iStack_1c = param_2;
  FUN_14076bb10(auStack_198);
  return lVar3 + -400;
}

