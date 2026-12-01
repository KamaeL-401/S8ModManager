
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1412cac10(longlong *param_1)

{
  int iVar1;
  longlong lVar2;
  undefined8 uVar3;
  longlong lVar4;
  
  (**(code **)(*param_1 + 0x108))(param_1,param_1[0x43] != 0);
  lVar4 = _DAT_142e98bc8;
  if (param_1[0x43] != 0) {
    lVar2 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
    *(undefined1 *)((longlong)param_1 + 0x20e) = 1;
    iVar1 = *(int *)(param_1[0x43] + 0x18);
    if (iVar1 == 0) {
      (**(code **)(*param_1 + 0x278))(param_1,1);
      lVar4 = *param_1;
      uVar3 = FUN_141d1c620(*(undefined4 *)(lVar2 + 0x300));
      (**(code **)(lVar4 + 0x240))(param_1,uVar3);
      lVar4 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar4 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x7e1 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    else if (iVar1 == 1) {
      (**(code **)(*param_1 + 0x278))(param_1,1);
      lVar2 = *param_1;
      uVar3 = FUN_141d1c620(*(undefined4 *)(lVar4 + 0x5bb8));
      (**(code **)(lVar2 + 0x240))(param_1,uVar3);
      lVar4 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar4 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x8dc +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    else if (iVar1 == 2) {
      (**(code **)(*param_1 + 0x278))(param_1,1);
      lVar2 = *param_1;
      uVar3 = FUN_141d1c620(*(undefined2 *)(lVar4 + 0xf8));
      (**(code **)(lVar2 + 0x240))(param_1,uVar3);
      lVar4 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar4 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x801 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    else {
      if (iVar1 != 3) {
        return;
      }
      (**(code **)(*param_1 + 0x278))(param_1,1);
      lVar4 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar4 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
      }
      (**(code **)(*param_1 + 0x240))(param_1,lVar4);
      lVar4 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar4 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x7f1 + _DAT_142c643a0 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
      }
    }
    (**(code **)(*param_1 + 0x270))(param_1,lVar4);
  }
  return;
}

