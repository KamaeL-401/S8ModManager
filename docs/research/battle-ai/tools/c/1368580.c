
void FUN_141368580(undefined8 param_1,longlong param_2)

{
  undefined8 uVar1;
  int aiStack_58 [4];
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined **ppuStack_10;
  
  if (param_2 != 0) {
    aiStack_58[0] = *(int *)(param_2 + 4);
    if ((aiStack_58[0] - 1U < 5) || (aiStack_58[0] - 0xcU < 3)) {
      aiStack_58[1] = 1;
      puStack_48 = &UNK_1425a5208;
      ppuStack_10 = &puStack_48;
      aiStack_58[2] = 1;
      aiStack_58[3] = 0;
      uStack_40 = param_1;
      uVar1 = FUN_14000f0b0();
      FUN_1400d5b00(uVar1,&UNK_141ff1c28,aiStack_58,&puStack_48);
    }
  }
  return;
}

