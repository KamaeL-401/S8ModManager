
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141866720(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  char cVar3;
  undefined4 uVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  
  lVar1 = **(longlong **)(param_1 + 0x18);
  FUN_14186a3c0(*(undefined8 *)(lVar1 + 0x58));
  uVar5 = **(ulonglong **)(param_1 + 0x18);
  plVar2 = *(longlong **)(uVar5 + 0x60);
  if (plVar2 != (longlong *)0x0) {
    cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2);
    if (cVar3 != '\0') {
      uVar5 = (ulonglong)(*(uint *)(plVar2 + 100) >> 0xb) & 0xffffffffffffff01;
      goto LAB_14186676f;
    }
  }
  uVar5 = uVar5 & 0xffffffffffffff00;
LAB_14186676f:
  lVar1 = *(longlong *)(lVar1 + 0x58);
  cVar3 = *(char *)(**(longlong **)(param_1 + 0x18) + 0x70);
  if (((char)uVar5 == '\0') && (cVar3 == '\0')) {
    uVar6 = CONCAT71((int7)(uVar5 >> 8),1);
  }
  else {
    uVar6 = 0;
  }
  uVar4 = FUN_14185e6c0(plVar2,uVar6);
  FUN_141875450(lVar1 + 0x58,uVar4);
  if (cVar3 != '\0') {
    FUN_1413feac0(*(undefined8 *)(*(longlong *)(lVar1 + 0x60) + 0x1a0));
  }
  if ((_DAT_142e99460 != 0) && (*(longlong *)(_DAT_142e99460 + 0x28) != 0)) {
    FUN_14163a170();
  }
  return;
}

