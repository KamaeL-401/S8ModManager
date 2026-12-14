
bool FUN_1416faf60(longlong param_1,longlong param_2)

{
  FUN_140015510(param_2,param_1 + 8,1);
  FUN_140015510(param_2,param_1 + 9,1);
  return *(int *)(param_2 + 0x50) == 0;
}

