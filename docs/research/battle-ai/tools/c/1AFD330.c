
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_141afd330(undefined4 *param_1,longlong *param_2)

{
  char cVar1;
  ushort uVar2;
  undefined4 uVar3;
  uint uVar4;
  bool bVar5;
  
  if (param_2 == (longlong *)0x0) {
    bVar5 = false;
  }
  else {
    cVar1 = (**(code **)(*param_2 + 0x48))(param_2);
    bVar5 = cVar1 != '\0';
  }
  if (bVar5) {
    uVar2 = f_1702830(param_2);
    uVar4 = (uint)uVar2;
    *(undefined8 *)(param_1 + 2) = _DAT_142c0a268;
    uVar3 = 0;
  }
  else {
    uVar4 = 0x7fffffff;
    *(undefined8 *)(param_1 + 2) = _DAT_142c0a268;
    uVar3 = 4;
  }
  *param_1 = uVar3;
  param_1[1] = uVar4;
  param_1[4] = 0x7fffffff;
  *(undefined8 *)(param_1 + 6) = 0;
  param_1[8] = 0;
  return param_1;
}

