
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1416fa670(longlong param_1,longlong param_2)

{
  code *pcVar1;
  undefined1 uVar2;
  longlong *plVar3;
  uint uVar4;
  byte abStackX_10 [8];
  
  if (*(char *)(param_2 + 0x8c) != '\0') {
    FUN_140015510(param_2,param_1 + 8,2);
    FUN_140015510(param_2,param_1 + 10,1);
    FUN_140015510(param_2,param_1 + 0xc,2);
    FUN_140015510(param_2,param_1 + 0xe,1);
    uVar4 = 0;
    abStackX_10[0] = 0;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*(longlong *)(param_1 + 0x10) != 0) {
        abStackX_10[0] = *(byte *)(*(longlong *)(param_1 + 0x10) + 8);
      }
      FUN_140015510(param_2,abStackX_10,1);
    }
    else {
      FUN_140015510(param_2,abStackX_10,1);
      if (abStackX_10[0] == 0) {
        *(undefined8 *)(param_1 + 0x10) = 0;
      }
      else if ((byte)(abStackX_10[0] - 1) < 0x78) {
        if (0x78 < (ulonglong)abStackX_10[0]) {
          FUN_140584f70();
          pcVar1 = (code *)swi(3);
          uVar2 = (*pcVar1)();
          return (bool)uVar2;
        }
        *(undefined8 *)(param_1 + 0x10) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x557390 + (ulonglong)abStackX_10[0] * 8);
      }
      else {
        *(undefined8 *)(param_1 + 0x10) = 0;
      }
    }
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
      else if ((byte)(abStackX_10[0] - 1) < 0x78) {
        if (0x78 < (ulonglong)abStackX_10[0]) {
          FUN_140584f70();
          pcVar1 = (code *)swi(3);
          uVar2 = (*pcVar1)();
          return (bool)uVar2;
        }
        *(undefined8 *)(param_1 + 0x18) =
             *(undefined8 *)(_DAT_142e98bc8 + 0x557390 + (ulonglong)abStackX_10[0] * 8);
      }
      else {
        *(undefined8 *)(param_1 + 0x18) = 0;
      }
    }
    plVar3 = (longlong *)(param_1 + 0x20);
    do {
      abStackX_10[0] = 0;
      if (*(int *)(param_2 + 0x20) == 0) {
        if (*plVar3 != 0) {
          abStackX_10[0] = *(byte *)(*plVar3 + 8);
        }
        FUN_140015510(param_2,abStackX_10,1);
      }
      else {
        FUN_140015510(param_2,abStackX_10,1);
        if (abStackX_10[0] == 0) {
          *plVar3 = 0;
        }
        else if ((byte)(abStackX_10[0] - 1) < 0x78) {
          if (0x78 < (ulonglong)abStackX_10[0]) {
            FUN_140584f70();
            pcVar1 = (code *)swi(3);
            uVar2 = (*pcVar1)();
            return (bool)uVar2;
          }
          *plVar3 = *(longlong *)(_DAT_142e98bc8 + 0x557390 + (ulonglong)abStackX_10[0] * 8);
        }
        else {
          *plVar3 = 0;
        }
      }
      uVar4 = uVar4 + 1;
      plVar3 = plVar3 + 1;
    } while (uVar4 < 0xe);
  }
  return *(int *)(param_2 + 0x50) == 0;
}

