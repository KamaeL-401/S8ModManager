
void FUN_1419ee0f0(longlong *param_1,longlong param_2)

{
  longlong *plVar1;
  code *pcVar2;
  longlong lVar3;
  undefined1 uVar4;
  undefined1 auStackX_10 [8];
  undefined4 auStackX_18 [4];
  
  if (param_2 == 0) {
    return;
  }
  if (param_1[0x131] != 0) {
    lVar3 = FUN_14000f410();
    if (*(int *)(lVar3 + 0x578) == 0) {
      lVar3 = *(longlong *)(lVar3 + 0x558);
    }
    else {
      lVar3 = 0;
    }
    param_1[0x129] = lVar3;
    switch(*(undefined4 *)(param_2 + 0x88)) {
    case 0x6f:
      uVar4 = 5;
      break;
    default:
      goto LAB_1419ee1cb;
    case 0x73:
      uVar4 = 4;
      break;
    case 0x77:
      uVar4 = 3;
      break;
    case 0x84:
      uVar4 = 2;
      param_1[0x129] = *(longlong *)(param_1[0xb2] + 0x1e0);
      break;
    case 0x95:
      uVar4 = 1;
      break;
    case 0xa2:
      uVar4 = 0;
    }
    (**(code **)(*param_1 + 0x240))(param_1);
    plVar1 = (longlong *)param_1[0x131];
    auStackX_18[0] = 0;
    auStackX_10[0] = uVar4;
    if (plVar1 == (longlong *)0x0) {
      FUN_141227b58();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    (**(code **)(*plVar1 + 0x10))(plVar1,auStackX_10,auStackX_18);
  }
LAB_1419ee1cb:
  return;
}

