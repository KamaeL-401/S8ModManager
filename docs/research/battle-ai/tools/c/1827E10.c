
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141827e10(longlong param_1)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  longlong *plVar6;
  uint uVar7;
  longlong lVar8;
  undefined8 *puVar9;
  undefined *puStack_30;
  uint *puStack_28;
  undefined1 auStack_20 [24];
  
  lVar8 = *(longlong *)(param_1 + 0x20);
  if (lVar8 != 0) {
    if ((byte)(*(char *)(lVar8 + 0x270) - 1U) < 5) {
      FUN_141720240(&DAT_142c64650);
      uVar4 = FUN_14171cec0(&DAT_142c64650,0x445d7);
      iVar3 = FUN_140016710(uVar4,0x4d0,0x4ac,0,0x7fffffff,0);
      plVar6 = *(longlong **)(param_1 + 0x20);
      if (iVar3 == 0) {
        if (((byte)(*(byte *)(plVar6 + 0x4e) - 1) < 5) &&
           (plVar6[(ulonglong)*(byte *)(plVar6 + 0x4e) + 0x3e] != 0)) {
          puStack_30 = &UNK_141569303;
          FUN_14156c1a0(plVar6[(ulonglong)*(byte *)(plVar6 + 0x4e) + 0x3e],plVar6[0x4d]);
        }
        *(undefined1 *)(plVar6 + 0x4e) = 0;
        return;
      }
      lVar8 = plVar6[0x3b];
      if ((lVar8 != 0) && (*(int *)(lVar8 + 0x1c8) != 0)) {
        FUN_141697d10(lVar8,0);
        plVar6 = *(longlong **)(param_1 + 0x20);
      }
      (**(code **)(*plVar6 + 0x240))();
      *(undefined4 *)(param_1 + 0x28) = 8;
      lVar8 = *(longlong *)(param_1 + 0x20);
    }
    if (lVar8 != 0) {
      if (*(char *)(lVar8 + 0x278) != '\0') {
        *(undefined1 *)(lVar8 + 0x278) = 0;
        lVar8 = *(longlong *)(*(longlong *)(param_1 + 0x20) + 0x1d8);
        if ((lVar8 != 0) && (*(int *)(lVar8 + 0x1c8) != 0)) {
          FUN_141697d10(lVar8,0);
        }
        *(undefined4 *)(param_1 + 0x28) = 9;
        return;
      }
      if (*(char *)(lVar8 + 0x279) != '\0') {
        *(undefined1 *)(lVar8 + 0x279) = 0;
        plVar6 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
        puStack_30 = &UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        puVar9 = (undefined8 *)0x0;
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_28 = (uint *)0x0;
        }
        else {
          puStack_28 = (uint *)FUN_140011170(0x1434c8668);
        }
        puVar1 = puStack_28;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        if (plVar6 != (longlong *)0x0) {
          cVar2 = (**(code **)(*plVar6 + 0x48))(plVar6);
          if (cVar2 != '\0') {
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (puVar1 == (uint *)0x0) {
              uVar7 = 0x14000;
            }
            else {
              uVar7 = *puVar1;
            }
            plVar5 = (longlong *)FUN_140011050(0x1434c8620,uVar7,1);
            if (plVar5 != (longlong *)0x0) {
              *plVar5 = (longlong)plVar6;
            }
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
          }
        }
        uVar4 = FUN_1400d9100(auStack_20,&puStack_30);
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (puVar9 = (undefined8 *)0x0, *puVar1 < _DAT_1434c8660)) {
            puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar1 * 8);
          }
        }
        FUN_14016b6d0(uVar4,*puVar9);
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar1);
          FUN_140015180(0x1434c8668,puVar1);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
    }
  }
  return;
}

