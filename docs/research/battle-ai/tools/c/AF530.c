
/* WARNING: Removing unreachable block (ram,0x0001400af6bf) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400af530(undefined2 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  char cVar3;
  undefined8 *puVar4;
  undefined8 uVar5;
  longlong lVar6;
  
  cVar3 = FUN_141c67f90();
  if (cVar3 == '\0') {
    _DAT_143508d44 = (_DAT_143508d44 + 1) % 10;
    FUN_141720190((longlong)(int)_DAT_143508d44 * 0x7d2 + 0x143503f10,param_3);
    puVar4 = (undefined8 *)FUN_140010f60();
    puVar1 = (undefined8 *)puVar4[1];
    uVar5 = FUN_140013450();
    puVar4[1] = uVar5;
    *puVar1 = uVar5;
    FUN_1400af0b0(param_1,1,0);
    puVar1 = (undefined8 *)*puVar4;
    *puVar4 = puVar4;
    puVar4[1] = puVar4;
    while (puVar1 != puVar4) {
      puVar2 = (undefined8 *)*puVar1;
      lVar6 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar1);
      puVar1 = puVar2;
    }
    lVar6 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar4);
  }
  return;
}

