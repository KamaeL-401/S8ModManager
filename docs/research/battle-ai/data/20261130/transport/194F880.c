
void FUN_14194f880(longlong *param_1,longlong *param_2,longlong *param_3,undefined4 param_4,
                  undefined4 param_5,undefined4 param_6,undefined1 param_7)

{
  longlong *plVar1;
  char cVar2;
  longlong lVar3;
  longlong *plVar4;
  char acStackX_8 [8];
  longlong **pplVar5;
  undefined8 uVar6;
  uint in_stack_fffffffffffffe80;
  char acStack_118 [8];
  longlong *plStack_110;
  longlong lStack_108;
  undefined8 uStack_100;
  longlong *aplStack_f8 [7];
  longlong *plStack_c0;
  longlong *plStack_b8;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined1 uStack_8f;
  undefined1 uStack_8e;
  undefined1 auStack_78 [80];
  undefined4 uVar7;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_100 = 0xfffffffffffffffe;
  cVar2 = (**(code **)(*param_1 + 0x48))();
  if (cVar2 == '\0') {
    return;
  }
  if (param_2 == (longlong *)0x0) {
    return;
  }
  cVar2 = (**(code **)(*param_2 + 0x48))(param_2);
  if (cVar2 == '\0') {
    return;
  }
  if (param_3 == (longlong *)0x0) {
    return;
  }
  cVar2 = (**(code **)(*param_3 + 0x48))(param_3);
  if (cVar2 == '\0') {
    return;
  }
  plStack_110 = (longlong *)0x0;
  lStack_108 = 0;
  plStack_110 = (longlong *)FUN_1400b4a00();
  FUN_1405dfd30(aplStack_f8);
  uStack_8f = param_7;
  uStack_8e = 0x1a;
  uStack_a8 = param_5;
  uStack_a4 = param_6;
  pplVar5 = &plStack_110;
  aplStack_f8[0] = param_1;
  plStack_c0 = param_2;
  plStack_b8 = param_3;
  uStack_ac = param_4;
  FUN_141921420(aplStack_f8,acStack_118,auStack_78,acStackX_8,pplVar5);
  uVar7 = (undefined4)((ulonglong)pplVar5 >> 0x20);
  if (acStackX_8[0] == '\x01') {
    if (lStack_108 != 0) {
      FUN_1400b3e80(&plStack_110,0,1);
      FUN_1400b4980(&plStack_110);
    }
  }
  else {
    if (acStackX_8[0] == '\x02') {
      if (lStack_108 != 0) {
        FUN_1400b3e80(&plStack_110,0,1);
        FUN_1400b4980(&plStack_110);
      }
    }
    else {
      if (acStack_118[0] == '\0') {
        uVar6 = CONCAT44(uVar7,5);
        acStack_118[0] =
             FUN_141929990(param_1,0,param_7,&plStack_110,uVar6,
                           in_stack_fffffffffffffe80 & 0xffffff00,0,0,0,0,param_2,0,0,0,0,0);
        uVar7 = (undefined4)((ulonglong)uVar6 >> 0x20);
        if (lStack_108 != 0) {
          FUN_1400b3e80(&plStack_110,0,1);
          FUN_1400b4980(&plStack_110);
        }
      }
      if (acStack_118[0] == '\x01') {
        FUN_14192a140(param_1,0,0,0);
        goto LAB_14194f9fd;
      }
    }
    FUN_1418a56d0(param_1,param_2,param_3,param_4,CONCAT44(uVar7,param_5),param_6,param_7);
  }
LAB_14194f9fd:
  FUN_1405e8df0(aplStack_f8);
  plVar4 = (longlong *)*plStack_110;
  *plStack_110 = (longlong)plStack_110;
  plStack_110[1] = (longlong)plStack_110;
  lStack_108 = 0;
  if (plVar4 != plStack_110) {
    do {
      plVar1 = (longlong *)*plVar4;
      FUN_1400b3de0(plVar4 + 0x40e);
      lVar3 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),plVar4);
      plVar4 = plVar1;
    } while (plVar1 != plStack_110);
  }
  plVar4 = plStack_110;
  lVar3 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),plVar4);
  return;
}

