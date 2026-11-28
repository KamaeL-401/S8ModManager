
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419f3300(longlong param_1,longlong param_2)

{
  int iVar1;
  char cVar2;
  undefined8 uVar3;
  longlong lVar4;
  
  iVar1 = *(int *)(param_2 + 0x88);
  uVar3 = 0;
  if (iVar1 < 1) goto LAB_1419f3462;
  if (iVar1 < 3) {
    cVar2 = FUN_141339a40(7);
    uVar3 = 0;
    if (cVar2 == '\0') goto LAB_1419f3462;
    lVar4 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar4 = (ulonglong)
              *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xcf9 + _DAT_142c643a0 +
                       (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
    goto LAB_1419f344a;
  }
  if (iVar1 != 4) goto LAB_1419f3462;
  if (*(char *)(param_1 + 0x259) == '\0') {
    cVar2 = FUN_141339a40(7);
    if (cVar2 != '\0') {
      lVar4 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar4 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xcf9 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
      goto LAB_1419f344a;
    }
    if (*(char *)(param_1 + 600) != '\0') goto LAB_1419f3462;
    uVar3 = FUN_14171cec0(&DAT_142c64650,0xeb99);
    (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x240))(*(longlong **)(param_1 + 0x1a0),uVar3);
  }
  else {
    lVar4 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar4 = (ulonglong)
              *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xb98 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
LAB_1419f344a:
    (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x240))(*(longlong **)(param_1 + 0x1a0),lVar4);
  }
  uVar3 = 1;
LAB_1419f3462:
                    /* WARNING: Could not recover jumptable at 0x0001419f3478. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x108))(*(longlong **)(param_1 + 0x1a0),uVar3);
  return;
}

