
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417ab740(longlong *param_1)

{
  longlong lVar1;
  longlong *plVar2;
  uint *puVar3;
  char cVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined *puStack_b8;
  undefined8 *puStack_b0;
  undefined8 *puStack_a8;
  undefined *puStack_98;
  uint *puStack_90;
  undefined8 uStack_88;
  undefined *puStack_80;
  undefined1 auStack_58 [8];
  undefined8 *puStack_50;
  undefined8 *puStack_48;
  undefined8 *puStack_30;
  
  if (param_1 != (longlong *)0x0) {
    uStack_88 = 0xfffffffffffffffe;
    cVar4 = (**(code **)(*param_1 + 0x48))();
    if ((cVar4 != '\0') && ((*(byte *)(param_1 + 0x51) & 4) != 0)) {
      lVar1 = param_1[0x18];
      cVar4 = (**(code **)(*param_1 + 0x48))(param_1);
      if ((cVar4 != '\0') &&
         ((((plVar5 = *(longlong **)(lVar1 + 0x20), plVar5 != (longlong *)0x0 &&
            (cVar4 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar4 != '\0')) &&
           (cVar4 = *(char *)((longlong)plVar5 + 0xe9), cVar4 != '\0')) && ((byte)(cVar4 - 1U) < 6))
         )) {
        puStack_98 = &UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        plVar5 = (longlong *)0x0;
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_90 = (uint *)0x0;
        }
        else {
          puStack_90 = (uint *)FUN_140011170(0x1434c8668);
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        FUN_1417a4600(cVar4,&puStack_98,0);
        puVar3 = puStack_90;
        plVar2 = plVar5;
        if ((puStack_90 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puStack_90 < _DAT_1434c8660)) {
            plVar2 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_90 * 8);
          }
        }
        for (; plVar2 != (longlong *)0x0; plVar2 = (longlong *)plVar2[1]) {
          plVar6 = (longlong *)*plVar2;
          if ((plVar6 != (longlong *)0x0) &&
             (cVar4 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar4 != '\0')) {
            plVar6[3] = 0;
            plVar6[4] = 0;
          }
        }
        FUN_14170c990(param_1,auStack_58);
        puStack_b8 = &UNK_1425c0088;
        puStack_80 = &UNK_1425c0088;
        puStack_a8 = puStack_48;
        puStack_b0 = puStack_50;
joined_r0x0001417ab8f8:
        if (puStack_b0 != puStack_30) {
          plVar2 = (longlong *)*puStack_b0;
          plVar6 = plVar5;
          if (((plVar2 != (longlong *)0x0) &&
              (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) &&
             (plVar6 = plVar2, (char)plVar2[3] != '\x01')) {
            FUN_1417b46d0(plVar2);
            plVar6 = plVar5;
          }
          do {
            puStack_b0 = (undefined8 *)puStack_b0[1];
            plVar5 = plVar6;
            if (puStack_b0 == puStack_a8) break;
            cVar4 = (**(code **)(puStack_b8 + 8))(&puStack_b8);
          } while (cVar4 == '\0');
          goto joined_r0x0001417ab8f8;
        }
        puStack_b8 = &UNK_1425c00a0;
        if ((plVar5 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar4 != '\0')) {
          FUN_1417b46d0(plVar5);
        }
        (**(code **)(*param_1 + 0x50))(param_1);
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
      }
    }
  }
  return;
}

