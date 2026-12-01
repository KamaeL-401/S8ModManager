
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_12CAC3E(longlong param_1)

{
  int iVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *unaff_RDI;
  
  lVar3 = _DAT_142e98bc8;
  lVar2 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
  *(undefined1 *)((longlong)unaff_RDI + 0x20e) = 1;
  iVar1 = *(int *)(param_1 + 0x18);
  if (iVar1 == 0) {
    (**(code **)(*unaff_RDI + 0x278))();
    lVar3 = *unaff_RDI;
    FUN_141d1c620(*(undefined4 *)(lVar2 + 0x300));
    (**(code **)(lVar3 + 0x240))();
  }
  else if (iVar1 == 1) {
    (**(code **)(*unaff_RDI + 0x278))();
    lVar2 = *unaff_RDI;
    FUN_141d1c620(*(undefined4 *)(lVar3 + 0x5bb8));
    (**(code **)(lVar2 + 0x240))();
  }
  else if (iVar1 == 2) {
    (**(code **)(*unaff_RDI + 0x278))();
    lVar2 = *unaff_RDI;
    FUN_141d1c620(*(undefined2 *)(lVar3 + 0xf8));
    (**(code **)(lVar2 + 0x240))();
  }
  else {
    if (iVar1 != 3) {
      return;
    }
    (**(code **)(*unaff_RDI + 0x278))();
    (**(code **)(*unaff_RDI + 0x240))();
  }
  (**(code **)(*unaff_RDI + 0x270))();
  return;
}

