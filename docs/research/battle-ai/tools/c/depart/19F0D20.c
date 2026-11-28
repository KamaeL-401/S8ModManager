
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419f0d20(longlong param_1,longlong param_2)

{
  char cVar1;
  undefined8 uVar2;
  longlong lVar3;
  
  uVar2 = 0;
  if (*(int *)(param_2 + 0x88) != 2) goto LAB_1419f0e70;
  lVar3 = _DAT_142c0a268;
  if (*(char *)(param_1 + 0x205) == '\0') {
    if ((*(int *)(param_1 + 0x200) - 2U & 0xfffffffd) == 0) {
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar3 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xb99 + _DAT_142c643a0 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
      }
      goto LAB_1419f0e58;
    }
    cVar1 = FUN_141339a40(7);
    if (cVar1 != '\0') {
      lVar3 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar3 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xcf9 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
      goto LAB_1419f0e58;
    }
    if (*(char *)(param_1 + 0x204) != '\0') goto LAB_1419f0e70;
    uVar2 = FUN_14171cec0(&DAT_142c64650,0xeb99);
    (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x240))(*(longlong **)(param_1 + 0x1a0),uVar2);
  }
  else {
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar3 = (ulonglong)
              *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xb98 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
LAB_1419f0e58:
    (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x240))(*(longlong **)(param_1 + 0x1a0),lVar3);
  }
  uVar2 = 1;
LAB_1419f0e70:
                    /* WARNING: Could not recover jumptable at 0x0001419f0e86. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x108))(*(longlong **)(param_1 + 0x1a0),uVar2);
  return;
}

