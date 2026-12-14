
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1416fbde0(longlong param_1,longlong param_2)

{
  code *pcVar1;
  undefined1 uVar2;
  undefined8 uVar3;
  ushort auStackX_8 [4];
  
  uVar3 = 0;
  auStackX_8[0] = 0;
  if (*(int *)(param_2 + 0x20) == 0) {
    if (*(longlong *)(param_1 + 8) != 0) {
      auStackX_8[0] = *(ushort *)(*(longlong *)(param_1 + 8) + 8);
    }
    FUN_140015510(param_2,auStackX_8,2);
  }
  else {
    FUN_140015510(param_2,auStackX_8,2);
    if (auStackX_8[0] == 0) {
      *(undefined8 *)(param_1 + 8) = 0;
    }
    else if ((ushort)(auStackX_8[0] - 1) < 0x1450) {
      *(undefined8 *)(param_1 + 8) =
           *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)auStackX_8[0] * 8);
    }
    else {
      *(undefined8 *)(param_1 + 8) = 0;
    }
  }
  auStackX_8[0] = 0;
  if (*(int *)(param_2 + 0x20) == 0) {
    if (*(longlong *)(param_1 + 0x10) != 0) {
      auStackX_8[0] = *(ushort *)(*(longlong *)(param_1 + 0x10) + 8);
    }
    FUN_140015510(param_2,auStackX_8,2);
  }
  else {
    FUN_140015510(param_2,auStackX_8,2);
    if ((auStackX_8[0] != 0) && ((ushort)(auStackX_8[0] - 1) < 600)) {
      if (600 < (ulonglong)auStackX_8[0]) {
        FUN_140584f70();
        pcVar1 = (code *)swi(3);
        uVar2 = (*pcVar1)();
        return (bool)uVar2;
      }
      uVar3 = *(undefined8 *)(_DAT_142e98bc8 + 0x557758 + (ulonglong)auStackX_8[0] * 8);
    }
    *(undefined8 *)(param_1 + 0x10) = uVar3;
  }
  return *(int *)(param_2 + 0x50) == 0;
}

