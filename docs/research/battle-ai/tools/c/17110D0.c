
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_1417110d0(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined1 uVar1;
  uint uVar2;
  char cVar3;
  longlong lVar4;
  undefined8 uVar5;
  
  uVar5 = 0xfffffffffffffffe;
  uVar1 = *(undefined1 *)(param_1 + 8);
  if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar2 = **(uint **)(_DAT_142e98bc8 + 0x10);
    if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
      lVar4 = *(longlong *)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
      goto LAB_141711122;
    }
  }
  lVar4 = 0;
LAB_141711122:
  param_2[1] = lVar4;
  param_2[2] = 0;
  *param_2 = (longlong)&UNK_1425955c8;
  *(undefined1 *)(param_2 + 3) = uVar1;
  if (lVar4 != param_2[2]) {
    do {
      cVar3 = (**(code **)(*param_2 + 8))(param_2,lVar4,param_3,param_4,uVar5);
      if (cVar3 != '\0') {
        return param_2;
      }
      lVar4 = *(longlong *)(param_2[1] + 8);
      param_2[1] = lVar4;
    } while (lVar4 != param_2[2]);
  }
  return param_2;
}

