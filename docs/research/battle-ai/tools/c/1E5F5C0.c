
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141e5f5c0(void)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 in_R9;
  ulonglong in_stack_ffffffffffffffe8;
  
  lVar3 = _DAT_142e98bc8;
  if (*(longlong *)(_DAT_142e98bc8 + 0x1ee120) != 0) {
    FUN_1400b3e80(_DAT_142e98bc8 + 0x1ee118,0,1,in_R9,in_stack_ffffffffffffffe8 & 0xffffffffffffff00
                 );
    plVar1 = (longlong *)(lVar3 + 0x1ee118);
    plVar2 = (longlong *)*plVar1;
    plVar4 = (longlong *)*plVar2;
    *plVar2 = (longlong)plVar2;
    *(longlong *)(*plVar1 + 8) = *plVar1;
    *(undefined8 *)(lVar3 + 0x1ee120) = 0;
    if (plVar4 != (longlong *)*plVar1) {
      do {
        plVar2 = (longlong *)*plVar4;
        FUN_1400b3de0(plVar4 + 0x40e);
        lVar3 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),plVar4);
        plVar4 = plVar2;
      } while (plVar2 != (longlong *)*plVar1);
    }
    return;
  }
  return;
}

