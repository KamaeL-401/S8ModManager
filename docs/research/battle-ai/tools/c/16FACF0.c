
bool FUN_1416facf0(longlong param_1,longlong param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  FUN_140015510(param_2,param_1 + 8,1);
  FUN_140015510(param_2,param_1 + 10,2);
  FUN_140015510(param_2,param_1 + 0xc,2);
  FUN_140015510(param_2,param_1 + 0xe,1);
  FUN_140015510(param_2,param_1 + 0xf,1);
  FUN_140015510(param_2,param_1 + 0x11,1);
  FUN_140015510(param_2,param_1 + 0x12,1);
  FUN_140015510(param_2,param_1 + 0x13,1);
  uVar1 = 0;
  uVar2 = uVar1;
  do {
    FUN_140015510(param_2,param_1 + 0x14 + uVar2,1);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 3);
  do {
    FUN_140015510(param_2,param_1 + 0x17 + uVar1,1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 3);
  FUN_140015510(param_2,param_1 + 0x1a,1);
  FUN_140015510(param_2,param_1 + 0x1b,1);
  FUN_140015510(param_2,param_1 + 0x1c,1);
  FUN_140015510(param_2,param_1 + 0x10,1);
  return *(int *)(param_2 + 0x50) == 0;
}

