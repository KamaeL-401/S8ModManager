
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1418f2330(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  uint *puVar3;
  char cVar4;
  undefined1 uVar5;
  uint uVar6;
  ulonglong in_RAX;
  undefined *puStack_20;
  uint *puStack_18;
  
  if (param_1 != (longlong *)0x0) {
    in_RAX = (**(code **)(*param_1 + 0x48))();
    if ((char)in_RAX != '\0') {
      plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      if (plVar1 != (longlong *)0x0) {
        cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1);
        if ((cVar4 != '\0') && (param_2 != (longlong *)0x0)) {
          cVar4 = (**(code **)(*param_2 + 0x48))(param_2);
          if ((cVar4 != '\0') && (plVar1 != param_1)) {
            cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1);
            if (cVar4 != '\0') {
              cVar4 = (**(code **)(*param_1 + 0x48))(param_1);
              if (cVar4 != '\0') {
                uVar5 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)plVar1[1],(short)param_1[1]);
                cVar4 = FUN_1417b0ab0(uVar5);
                if (cVar4 == '\x02') {
                  in_RAX = FUN_1417ab380(param_2);
                  if ((char)in_RAX == '\0') goto LAB_1418f24f2;
                }
              }
            }
          }
        }
      }
      puStack_20 = &UNK_14258c038;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_18 = (uint *)0x0;
      }
      else {
        puStack_18 = (uint *)FUN_140011170(0x1434c8668);
      }
      puVar3 = puStack_18;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      FUN_1417b6b40(param_1,&puStack_20,1);
      if (puVar3 == (uint *)0x0) {
        uVar6 = 0x14000;
      }
      else {
        uVar6 = *puVar3;
      }
      lVar2 = *(longlong *)(_DAT_1434c8630 + (ulonglong)uVar6 * 8);
      if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar3);
        FUN_140015180(0x1434c8668,puVar3);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      return (ulonglong)(lVar2 != 0);
    }
  }
LAB_1418f24f2:
  return in_RAX & 0xffffffffffffff00;
}

