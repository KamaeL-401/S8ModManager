
longlong * FUN_141711050(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined1 uVar1;
  char cVar2;
  longlong lVar3;
  undefined8 uVar4;
  
  uVar4 = 0xfffffffffffffffe;
  uVar1 = *(undefined1 *)(param_1 + 8);
  param_2[1] = 0;
  param_2[2] = 0;
  *param_2 = (longlong)&UNK_1425955c8;
  *(undefined1 *)(param_2 + 3) = uVar1;
  lVar3 = param_2[1];
  if (lVar3 != param_2[2]) {
    do {
      cVar2 = (**(code **)(*param_2 + 8))(param_2,lVar3,*param_2,param_4,uVar4);
      if (cVar2 != '\0') {
        return param_2;
      }
      lVar3 = *(longlong *)(param_2[1] + 8);
      param_2[1] = lVar3;
    } while (lVar3 != param_2[2]);
  }
  return param_2;
}

