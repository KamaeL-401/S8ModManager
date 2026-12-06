
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1416fb650(longlong param_1,longlong param_2)

{
  code *pcVar1;
  char cVar2;
  ushort uVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  byte abStackX_8 [8];
  
  FUN_140015510(param_2,param_1 + 8,2);
  FUN_140015510(param_2,param_1 + 10,2);
  FUN_140015510(param_2,param_1 + 0xc,2);
  FUN_140015510(param_2,param_1 + 0xe,1);
  FUN_140015510(param_2,param_1 + 0x10,2);
  abStackX_8[0] = 0;
  if (*(int *)(param_2 + 0x20) == 0) {
    if (*(longlong *)(param_1 + 0x18) != 0) {
      abStackX_8[0] = *(byte *)(*(longlong *)(param_1 + 0x18) + 8);
    }
    FUN_140015510(param_2,abStackX_8,1);
  }
  else {
    FUN_140015510(param_2,abStackX_8,1);
    if ((abStackX_8[0] == 0) || (0x95 < (byte)(abStackX_8[0] - 1))) {
      uVar5 = 0;
    }
    else {
      if (0x96 < (ulonglong)abStackX_8[0]) {
        FUN_140584f70();
        pcVar1 = (code *)swi(3);
        uVar4 = (*pcVar1)();
        return uVar4;
      }
      uVar5 = *(undefined8 *)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)abStackX_8[0] * 8);
    }
    *(undefined8 *)(param_1 + 0x18) = uVar5;
  }
  FUN_140015510(param_2,param_1 + 0x20,1);
  FUN_140015510(param_2,param_1 + 0x21,1);
  FUN_140015510(param_2,param_1 + 0x22,1);
  FUN_140015510(param_2,param_1 + 0x23,1);
  FUN_140015510(param_2,param_1 + 0x24,1);
  FUN_140015510(param_2,param_1 + 0x25,1);
  FUN_140015510(param_2,param_1 + 0x26,1);
  FUN_140015510(param_2,param_1 + 0x27,1);
  FUN_140015510(param_2,param_1 + 0x28,1);
  FUN_140015510(param_2,param_1 + 0x29,1);
  FUN_140015510(param_2,param_1 + 0x2a,2);
  FUN_140015510(param_2,param_1 + 0x2c,2);
  if (*(longlong **)(param_1 + 0x18) != (longlong *)0x0) {
    cVar2 = (**(code **)(**(longlong **)(param_1 + 0x18) + 0x48))();
    if (cVar2 != '\0') {
      cVar2 = *(char *)(param_1 + 0x20);
      if (cVar2 == '\0') {
        cVar2 = '\x01';
      }
      *(char *)(param_1 + 0x20) = cVar2;
    }
  }
  uVar3 = *(short *)(param_1 + 8) - 0xdb;
  if (uVar3 < 3) {
    *(undefined1 *)(param_1 + 0x3a) = 0;
  }
  return (ulonglong)CONCAT11((char)(uVar3 >> 8),*(int *)(param_2 + 0x50) == 0);
}

