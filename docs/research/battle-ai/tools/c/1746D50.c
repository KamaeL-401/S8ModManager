
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_141746d50(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  longlong lVar3;
  
  if (*(char *)(param_1 + 0x30) == '\x01') {
    lVar3 = FUN_140685840();
    if (((ushort)(*(ushort *)(lVar3 + 0x20bc) - 1) < 0x1450) &&
       (plVar1 = *(longlong **)
                  (_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)*(ushort *)(lVar3 + 0x20bc) * 8),
       plVar1 != (longlong *)0x0)) {
      cVar2 = (**(code **)(*plVar1 + 0x48))();
      if (cVar2 != '\0') {
        lVar3 = FUN_140685840();
        return *(undefined2 *)(lVar3 + 0x20bc);
      }
    }
  }
  if (*(longlong **)(param_1 + 0x10) != (longlong *)0x0) {
    cVar2 = (**(code **)(**(longlong **)(param_1 + 0x10) + 0x48))();
    if ((cVar2 != '\0') && (*(char *)(*(longlong *)(param_1 + 0x10) + 8) == '\x0e'))
    goto LAB_141746e67;
  }
  if (*(longlong **)(param_1 + 0x10) != (longlong *)0x0) {
    cVar2 = (**(code **)(**(longlong **)(param_1 + 0x10) + 0x48))();
    if ((cVar2 != '\0') && (*(char *)(*(longlong *)(param_1 + 0x10) + 8) == '\n'))
    goto LAB_141746e67;
  }
  if (1 < (byte)(*(char *)(*(longlong *)(param_1 + 0x10) + 8) - 8U)) {
    if (3 < *(byte *)(*(longlong *)(param_1 + 0xf0) + 8)) {
      cVar2 = FUN_1417116d0(param_1);
      if (cVar2 != '\x01') goto LAB_141746e67;
    }
    lVar3 = FUN_140685840();
    if (((ushort)(*(ushort *)(lVar3 + 0x20c0) - 1) < 0x1450) &&
       (plVar1 = *(longlong **)
                  (_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)*(ushort *)(lVar3 + 0x20c0) * 8),
       plVar1 != (longlong *)0x0)) {
      cVar2 = (**(code **)(*plVar1 + 0x48))();
      if (cVar2 != '\0') {
        lVar3 = FUN_140685840();
        return *(undefined2 *)(lVar3 + 0x20c0);
      }
    }
  }
LAB_141746e67:
  lVar3 = FUN_140685840();
  return *(undefined2 *)(lVar3 + 0x20c4);
}

