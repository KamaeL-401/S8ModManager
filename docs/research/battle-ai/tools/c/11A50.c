
void FUN_140011a50(longlong param_1,undefined8 param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  char cVar4;
  int iVar5;
  undefined8 uVar6;
  longlong lStackX_8;
  
  lVar1 = *(longlong *)(param_1 + 0x478);
  *(undefined4 *)(param_1 + 8) = *(undefined4 *)(lVar1 + 0x1d0);
  uVar6 = FUN_14000f410();
  iVar5 = FUN_141ec1f90(uVar6,lVar1);
  if (iVar5 != 0) {
    cVar4 = (**(code **)(**(longlong **)(param_1 + 0x478) + 0x2d0))();
    if (cVar4 == '\0') {
      (**(code **)(**(longlong **)(param_1 + 0x478) + 0x2b8))();
    }
    else {
      (**(code **)(**(longlong **)(param_1 + 0x478) + 0x2e0))();
    }
  }
  (**(code **)(**(longlong **)(param_1 + 0x478) + 0x38))(*(longlong **)(param_1 + 0x478),param_2);
  puVar2 = *(undefined8 **)(param_1 + 0x478);
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
    *(undefined8 *)(param_1 + 0x478) = 0;
  }
  plVar3 = *(longlong **)(param_1 + 0x48);
  if (plVar3 != (longlong *)0x0) {
    lStackX_8 = param_1;
    (**(code **)(*plVar3 + 0x10))(plVar3,&lStackX_8);
  }
  return;
}

