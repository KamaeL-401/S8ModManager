
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141bd19b0(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  undefined8 uVar3;
  
  if (*(longlong **)(param_1 + 0x478) != (longlong *)0x0) {
    cVar2 = (**(code **)(**(longlong **)(param_1 + 0x478) + 0x48))();
    if ((cVar2 != '\0') && (plVar1 = *(longlong **)(param_1 + 0x478), plVar1 != (longlong *)0x0)) {
      cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1);
      if ((cVar2 != '\0') &&
         ((plVar1 == *(longlong **)(_DAT_142e98bc8 + 0xe0) &&
          (plVar1 = *(longlong **)(*(longlong *)(param_1 + 0x478) + 0x20), plVar1 != (longlong *)0x0
          )))) {
        cVar2 = (**(code **)(*plVar1 + 0x48))();
        if (cVar2 != '\0') {
          _DAT_142efd53c = 0;
          *(undefined4 *)(param_1 + 0x488) = 1;
          return 1;
        }
      }
    }
  }
  uVar3 = FUN_14000f0b0();
  FUN_14000f150(uVar3);
  return 0;
}

