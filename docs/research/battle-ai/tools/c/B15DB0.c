
ulonglong FUN_140b15db0(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  ulonglong in_RAX;
  ulonglong uVar3;
  undefined8 uStackX_10;
  undefined4 auStackX_18 [2];
  undefined8 uStackX_20;
  
  plVar1 = *(longlong **)(param_1 + 0xf0);
  if (plVar1 != (longlong *)0x0) {
    uStackX_20 = 0;
    auStackX_18[0] = 0;
    uStackX_10 = 0;
    cVar2 = FUN_140b1be00(param_1,&uStackX_20,auStackX_18,&uStackX_10);
    if (cVar2 == '\0') {
      in_RAX = (**(code **)(*plVar1 + 0x20))(plVar1);
      if ((char)in_RAX != '\0') goto LAB_140b15e75;
    }
    cVar2 = (**(code **)(*plVar1 + 0xc0))(plVar1);
    if (cVar2 != '\0') {
      FUN_140b7f6f0(uStackX_20,param_1,0);
    }
    (**(code **)(*plVar1 + 8))(plVar1,cVar2);
    (**(code **)(*plVar1 + 0xd0))(plVar1);
    uVar3 = FUN_140b7f860(plVar1,param_1,uStackX_20,auStackX_18[0],uStackX_10);
    return uVar3;
  }
LAB_140b15e75:
  return in_RAX & 0xffffffffffffff00;
}

