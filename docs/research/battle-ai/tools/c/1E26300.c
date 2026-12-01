
void FUN_141e26300(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  longlong lVar2;
  undefined8 *puVar3;
  longlong alStack_20 [3];
  
  *(undefined8 *)(param_1 + 0x140) = *param_2;
  puVar1 = (undefined8 *)FUN_141e24410(param_1,alStack_20,param_2,param_4,0xfffffffffffffffe);
  puVar3 = (undefined8 *)(param_1 + 0x148);
  if (puVar3 != puVar1) {
    FUN_14001d6f0(puVar3);
    *puVar3 = *puVar1;
    *(undefined8 *)(param_1 + 0x150) = puVar1[1];
    *(undefined8 *)(param_1 + 0x158) = puVar1[2];
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
  }
  if (alStack_20[0] != 0) {
    lVar2 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar2 + 0x28) + 0x58))(*(longlong **)(lVar2 + 0x28),alStack_20[0]);
  }
  return;
}

