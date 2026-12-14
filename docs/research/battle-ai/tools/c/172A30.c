
undefined8 *
FUN_140172a30(undefined8 *param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  longlong *plVar2;
  longlong lVar3;
  undefined8 uVar4;
  
  uVar4 = 0xfffffffffffffffe;
  *param_1 = &UNK_1425edce8;
  param_1[0x93] = &UNK_14271e4b8;
  if (*(char *)(param_1 + 0x96) == '\0') {
    FUN_141ef56f0(param_1 + 0x93);
  }
  FUN_140010c50(param_1 + 0x94);
  uVar1 = param_1[0x94];
  lVar3 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))
            (*(longlong **)(lVar3 + 0x28),uVar1,param_3,param_4,uVar4);
  *param_1 = &UNK_142578988;
  plVar2 = (longlong *)param_1[9];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_1 + 2);
    param_1[9] = 0;
  }
  if ((param_2 & 1) != 0) {
    func_0x000141228704(param_1,0x4b8);
  }
  return param_1;
}

