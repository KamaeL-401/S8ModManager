
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_141710900(longlong param_1,longlong *param_2,undefined1 param_3)

{
  undefined1 uVar1;
  uint uVar2;
  char cVar3;
  longlong lVar4;
  
  uVar1 = *(undefined1 *)(param_1 + 8);
  if ((*(uint **)(_DAT_142e98bc8 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar2 = **(uint **)(_DAT_142e98bc8 + 0x40);
    if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
      lVar4 = *(longlong *)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
      goto LAB_141710952;
    }
  }
  lVar4 = 0;
LAB_141710952:
  param_2[1] = lVar4;
  param_2[2] = 0;
  *param_2 = (longlong)&UNK_142595610;
  *(undefined1 *)(param_2 + 3) = uVar1;
  *(undefined1 *)((longlong)param_2 + 0x19) = param_3;
  if (lVar4 != param_2[2]) {
    do {
      cVar3 = (**(code **)(*param_2 + 8))(param_2,lVar4);
      if (cVar3 != '\0') {
        return param_2;
      }
      lVar4 = *(longlong *)(param_2[1] + 8);
      param_2[1] = lVar4;
    } while (lVar4 != param_2[2]);
  }
  return param_2;
}

