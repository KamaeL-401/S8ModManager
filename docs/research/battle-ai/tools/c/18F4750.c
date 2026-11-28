
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418f4750(undefined8 param_1,undefined8 param_2,longlong param_3,longlong param_4,
                  longlong *param_5)

{
  bool bVar1;
  char cVar2;
  undefined8 uVar3;
  
  FUN_141720240(&DAT_142c64650);
  _DAT_142c67198 = *(undefined2 *)(param_3 + 8);
  DAT_142c671c0 = *(undefined1 *)(param_4 + 8);
  if (((param_5 == (longlong *)0x0) ||
      (cVar2 = (**(code **)(*param_5 + 0x48))(param_5), cVar2 == '\0')) ||
     (((char)param_5[0x3c] == '\0' && ((*(byte *)(param_5 + 0x51) & 4) == 0)))) {
    bVar1 = false;
  }
  else {
    DAT_142c671ac = (undefined1)param_5[1];
    bVar1 = true;
  }
  cVar2 = FUN_1417b9540(param_2);
  if ((cVar2 == '\0') && (cVar2 = FUN_1417abb60(param_1), cVar2 == '\0')) {
    uVar3 = 0xeaea;
    if (bVar1) {
      uVar3 = 0xebce;
    }
    uVar3 = FUN_14171cec0(&DAT_142c64650,uVar3);
    FUN_14000fd60(uVar3,0,0);
  }
  cVar2 = FUN_1417abb60(param_1);
  if ((cVar2 == '\0') && (cVar2 = FUN_1417b9540(param_2), cVar2 == '\0')) {
    return;
  }
  uVar3 = 0xeaeb;
  if (bVar1) {
    uVar3 = 0xebcf;
  }
  uVar3 = FUN_14171cec0(&DAT_142c64650,uVar3);
  FUN_14000fd60(uVar3,0,0);
  return;
}

