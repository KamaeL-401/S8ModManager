
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1416fc120(longlong param_1,longlong param_2)

{
  code *pcVar1;
  undefined1 uVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  longlong lVar6;
  longlong *plVar7;
  byte abStackX_8 [8];
  
  FUN_140015510(param_2,param_1 + 8,2);
  FUN_140015510(param_2,param_1 + 10,1);
  FUN_140015510(param_2,param_1 + 0xc,2);
  FUN_140015510(param_2,param_1 + 0xe,1);
  FUN_140015510(param_2,param_1 + 0xf,1);
  lVar3 = param_1 + 0x10;
  lVar6 = 5;
  do {
    FUN_140015510(param_2,lVar3,2);
    lVar3 = lVar3 + 2;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  uVar4 = 0;
  plVar7 = (longlong *)(param_1 + 0x20);
  uVar5 = uVar4;
  do {
    abStackX_8[0] = 0;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*plVar7 != 0) {
        abStackX_8[0] = *(byte *)(*plVar7 + 8);
      }
      FUN_140015510(param_2,abStackX_8,1);
    }
    else {
      FUN_140015510(param_2,abStackX_8,1);
      if (abStackX_8[0] == 0) {
        *plVar7 = 0;
      }
      else if ((byte)(abStackX_8[0] - 1) < 0x28) {
        if (0x28 < (ulonglong)abStackX_8[0]) {
          FUN_140584f70();
          pcVar1 = (code *)swi(3);
          uVar2 = (*pcVar1)();
          return (bool)uVar2;
        }
        *plVar7 = *(longlong *)(_DAT_142e98bc8 + 0x574148 + (ulonglong)abStackX_8[0] * 8);
      }
      else {
        *plVar7 = 0;
      }
    }
    uVar5 = uVar5 + 1;
    plVar7 = plVar7 + 1;
  } while (uVar5 < 3);
  do {
    FUN_140015510(param_2,param_1 + 0x38 + uVar4,1);
    uVar4 = uVar4 + 1;
  } while (uVar4 < 3);
  FUN_140015510(param_2,param_1 + 0x3b,1);
  return *(int *)(param_2 + 0x50) == 0;
}

