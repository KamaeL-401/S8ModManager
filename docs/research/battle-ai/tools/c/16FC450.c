
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1416fc450(longlong param_1,longlong param_2)

{
  code *pcVar1;
  undefined1 uVar2;
  undefined8 uVar3;
  byte abStackX_10 [8];
  
  if (*(char *)(param_2 + 0x8c) != '\0') {
    uVar3 = 0;
    abStackX_10[0] = 0;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*(longlong *)(param_1 + 8) != 0) {
        abStackX_10[0] = *(byte *)(*(longlong *)(param_1 + 8) + 8);
      }
      FUN_140015510(param_2,abStackX_10,1);
    }
    else {
      FUN_140015510(param_2,abStackX_10,1);
      if (abStackX_10[0] == 0) {
        *(undefined8 *)(param_1 + 8) = 0;
      }
      else if ((byte)(abStackX_10[0] - 1) < 0x78) {
        if (0x78 < (ulonglong)abStackX_10[0]) {
          FUN_140584f70();
          pcVar1 = (code *)swi(3);
          uVar2 = (*pcVar1)();
          return (bool)uVar2;
        }
        *(undefined8 *)(param_1 + 8) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x557390 + (ulonglong)abStackX_10[0] * 8);
      }
      else {
        *(undefined8 *)(param_1 + 8) = 0;
      }
    }
    FUN_140015510(param_2,param_1 + 0x10,2);
    FUN_140015510(param_2,param_1 + 0x12,1);
    abStackX_10[0] = 0;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*(longlong *)(param_1 + 0x18) != 0) {
        abStackX_10[0] = *(byte *)(*(longlong *)(param_1 + 0x18) + 8);
      }
      FUN_140015510(param_2,abStackX_10,1);
    }
    else {
      FUN_140015510(param_2,abStackX_10,1);
      if (abStackX_10[0] == 0) {
        *(undefined8 *)(param_1 + 0x18) = 0;
      }
      else if ((byte)(abStackX_10[0] - 1) < 0x32) {
        if (0x32 < (ulonglong)abStackX_10[0]) {
          FUN_140584f70();
          pcVar1 = (code *)swi(3);
          uVar2 = (*pcVar1)();
          return (bool)uVar2;
        }
        *(undefined8 *)(param_1 + 0x18) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x580ca0 + (ulonglong)abStackX_10[0] * 8);
      }
      else {
        *(undefined8 *)(param_1 + 0x18) = 0;
      }
    }
    abStackX_10[0] = 0;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*(longlong *)(param_1 + 0x20) != 0) {
        abStackX_10[0] = *(byte *)(*(longlong *)(param_1 + 0x20) + 8);
      }
      FUN_140015510(param_2,abStackX_10,1);
    }
    else {
      FUN_140015510(param_2,abStackX_10,1);
      if ((abStackX_10[0] != 0) && ((byte)(abStackX_10[0] - 1) < 200)) {
        if (200 < (ulonglong)abStackX_10[0]) {
          FUN_140584f70();
          pcVar1 = (code *)swi(3);
          uVar2 = (*pcVar1)();
          return (bool)uVar2;
        }
        uVar3 = *(undefined8 *)(_DAT_142e98bc8 + 0x574f18 + (ulonglong)abStackX_10[0] * 8);
      }
      *(undefined8 *)(param_1 + 0x20) = uVar3;
    }
  }
  return *(int *)(param_2 + 0x50) == 0;
}

