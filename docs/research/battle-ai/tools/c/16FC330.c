
bool FUN_1416fc330(longlong param_1,longlong param_2)

{
  FUN_140015510(param_2,param_1 + 8,2);
  FUN_140015510(param_2,param_1 + 10,1);
  FUN_140015510(param_2,param_1 + 0xb,1);
  FUN_140015510(param_2,param_1 + 0xc,1);
  FUN_140015510(param_2,param_1 + 0xd,1);
  FUN_140015510(param_2,param_1 + 0xe,1);
  FUN_140015510(param_2,param_1 + 0xf,1);
  return *(int *)(param_2 + 0x50) == 0;
}

