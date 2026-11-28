
undefined8 FUN_1413a9640(longlong *param_1,char param_2)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  longlong lVar4;
  
  uVar1 = 0xffffffff;
  if (param_2 != '\0') {
    uVar1 = FUN_141d5f7c0(*(undefined8 *)(*param_1 + 8));
  }
  lVar4 = *param_1;
  uVar2 = 1;
  do {
    if ((param_2 == '\0') || (uVar2 + 1 < uVar1)) {
      cVar3 = '\0';
    }
    else {
      cVar3 = '\x01';
    }
    FUN_1413a0b30(lVar4,cVar3);
    lVar4 = *param_1;
    if ((byte)(*(char *)(*(longlong *)(lVar4 + 8) + 0x191) - 1U) < 4) {
      return 1;
    }
    if (cVar3 != '\0') {
      return 2;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x1f);
  return 0;
}

