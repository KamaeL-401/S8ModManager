
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ede560(longlong param_1,int param_2)

{
  uint uVar1;
  longlong lVar2;
  longlong *plVar3;
  uint uVar4;
  
  uVar1 = *(uint *)(param_1 + 0x40);
  plVar3 = (longlong *)0x0;
  uVar4 = (uint)(param_2 != 0) | uVar1 & 0xfffffffe;
  *(uint *)(param_1 + 0x40) = uVar4;
  if ((((byte)uVar1 & 3) == 3) != (((byte)uVar4 & 3) == 3)) {
    *(undefined4 *)(param_1 + 0x10) = 0xffffffff;
    if ((*(uint **)(param_1 + 0x68) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar1 = **(uint **)(param_1 + 0x68);
      if ((_DAT_1434c8630 != 0) && (plVar3 = (longlong *)0x0, uVar1 < _DAT_1434c8660)) {
        plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      }
    }
    for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
      lVar2 = *plVar3;
      *(undefined4 *)(lVar2 + 0x10) = 0xffffffff;
      FUN_141ed47f0(lVar2,1);
    }
  }
  if (((*(uint *)(param_1 + 0x40) & 0x2000) != 0) &&
     (lVar2 = *(longlong *)(param_1 + 0xa0), lVar2 != 0)) {
    if ((char)param_2 == '\0') {
      *(uint *)(lVar2 + 0x104) = *(uint *)(lVar2 + 0x104) | 0x40;
      return;
    }
    *(uint *)(lVar2 + 0x104) = *(uint *)(lVar2 + 0x104) & 0xffffffbf;
  }
  return;
}

