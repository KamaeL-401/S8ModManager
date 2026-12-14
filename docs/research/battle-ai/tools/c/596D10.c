
longlong FUN_140596d10(longlong param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x25a0);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))
              (plVar1,plVar1 != (longlong *)(param_1 + 0x2568),param_3,param_4,0xfffffffffffffffe);
    *(undefined8 *)(param_1 + 0x25a0) = 0;
  }
  plVar1 = *(longlong **)(param_1 + 0x2560);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != (longlong *)(param_1 + 0x2528));
    *(undefined8 *)(param_1 + 0x2560) = 0;
  }
  FUN_14059bea0(param_1);
  if ((param_2 & 1) != 0) {
    func_0x000141228704(param_1,0x25a8);
  }
  return param_1;
}

