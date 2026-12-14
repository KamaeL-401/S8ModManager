
bool FUN_1416fbc40(longlong param_1,longlong param_2)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  
  FUN_140015510(param_2,param_1 + 8,2);
  FUN_140015510(param_2,param_1 + 10,1);
  FUN_140015510(param_2,param_1 + 0xb,1);
  FUN_140015510(param_2,param_1 + 0xc,2);
  FUN_140015510(param_2,param_1 + 0xe,1);
  FUN_140015510(param_2,param_1 + 0xf,1);
  lVar3 = 10;
  lVar1 = param_1 + 0x10;
  lVar2 = 10;
  do {
    FUN_140015510(param_2,lVar1,2);
    lVar1 = lVar1 + 2;
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  param_1 = param_1 + 0x24;
  do {
    FUN_140015510(param_2,param_1,4);
    param_1 = param_1 + 4;
    lVar3 = lVar3 + -1;
  } while (lVar3 != 0);
  return *(int *)(param_2 + 0x50) == 0;
}

