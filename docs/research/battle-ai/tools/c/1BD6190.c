
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd6190(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  char cVar3;
  longlong lVar4;
  undefined8 uVar5;
  uint *puVar6;
  longlong *plVar7;
  uint uVar8;
  ulonglong uVar9;
  uint *puVar10;
  uint *puVar11;
  uint uVar12;
  undefined *puStack_60;
  longlong lStack_58;
  undefined **ppuStack_28;
  
  lVar4 = FUN_14000f0b0();
  lVar2 = _DAT_142e98bc8;
  if (*(longlong *)(lVar4 + 0x10) == 0) {
    return;
  }
  if (*(longlong *)(*(longlong *)(lVar4 + 0x20) + -8 + *(longlong *)(lVar4 + 0x10) * 8) != param_1)
  {
    return;
  }
  if (*(int *)(param_1 + 0x488) == 1) {
    cVar3 = FUN_141ef5420(param_1 + 0x490);
    if (cVar3 == '\0') {
      return;
    }
    *(undefined4 *)(param_1 + 0x488) = 2;
    return;
  }
  if (*(int *)(param_1 + 0x488) == 2) {
    FUN_141bd5f80(param_1);
    return;
  }
  if ((ulonglong)
      (*(longlong *)(_DAT_142e98bc8 + 0x7398) - *(longlong *)(_DAT_142e98bc8 + 0x7390) >> 3) <=
      (ulonglong)(longlong)*(int *)(param_1 + 0x478)) {
    if (*(int *)(_DAT_142e98bc8 + 0xd0) != 9) {
      *(undefined4 *)(_DAT_142e98bc8 + 0xd0) = 8;
    }
    uVar5 = FUN_14000f0b0();
    FUN_14000f150(uVar5);
    return;
  }
  plVar1 = *(longlong **)
            (*(longlong *)(_DAT_142e98bc8 + 0x7390) + (longlong)*(int *)(param_1 + 0x478) * 8);
  if ((plVar1 == (longlong *)0x0) || (cVar3 = (**(code **)(*plVar1 + 0x48))(), cVar3 == '\0')) {
    *(int *)(param_1 + 0x478) = *(int *)(param_1 + 0x478) + 1;
    return;
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  puVar10 = (uint *)0x0;
  puVar6 = puVar10;
  if (_DAT_1434c86a0 != _DAT_1434c8698) {
    puVar6 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  lVar4 = *(longlong *)(lVar2 + 0x7390);
  uVar9 = (ulonglong)*(int *)(param_1 + 0x478);
  if (uVar9 < (ulonglong)(*(longlong *)(lVar2 + 0x7398) - lVar4 >> 3)) {
    uVar12 = 0x14000;
    do {
      plVar1 = *(longlong **)(lVar4 + (longlong)(int)uVar9 * 8);
      if (((plVar1 != (longlong *)0x0) &&
          (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) &&
         (cVar3 = FUN_1400b5a50(plVar1), cVar3 == '\0')) {
        cVar3 = FUN_1417b0580(plVar1);
        if (cVar3 != '\0') {
          if (puVar6 == (uint *)0x0) {
            uVar9 = 0x14000;
          }
          else {
            uVar9 = (ulonglong)*puVar6;
          }
          if (*(longlong *)(_DAT_1434c8630 + uVar9 * 8) == 0) {
            *(int *)(param_1 + 0x478) = *(int *)(param_1 + 0x478) + 1;
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (puVar6 != (uint *)0x0) {
              uVar12 = *puVar6;
            }
            plVar7 = (longlong *)FUN_140011050(0x1434c8620,uVar12,1);
            if (plVar7 != (longlong *)0x0) {
              *plVar7 = (longlong)plVar1;
            }
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
          }
          break;
        }
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar6 == (uint *)0x0) {
          uVar8 = 0x14000;
        }
        else {
          uVar8 = *puVar6;
        }
        plVar7 = (longlong *)FUN_140011050(0x1434c8620,uVar8,1);
        if (plVar7 != (longlong *)0x0) {
          *plVar7 = (longlong)plVar1;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      uVar8 = *(int *)(param_1 + 0x478) + 1;
      uVar9 = (ulonglong)uVar8;
      *(uint *)(param_1 + 0x478) = uVar8;
      lVar4 = *(longlong *)(lVar2 + 0x7390);
    } while ((ulonglong)(longlong)(int)uVar8 <
             (ulonglong)(*(longlong *)(lVar2 + 0x7398) - lVar4 >> 3));
  }
  puVar11 = puVar10;
  if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar6 < _DAT_1434c8660)) {
      puVar11 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar6 * 8);
    }
  }
  for (; puVar11 != (uint *)0x0; puVar11 = *(uint **)(puVar11 + 2)) {
    *(uint *)(*(longlong *)puVar11 + 800) = *(uint *)(*(longlong *)puVar11 + 800) & 0xfffffffd;
  }
  puVar11 = puVar10;
  if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar6 < _DAT_1434c8660)) {
      puVar11 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar6 * 8);
    }
  }
  plVar1 = *(longlong **)puVar11;
  if (((plVar1 == (longlong *)0x0) ||
      (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), lVar2 = _DAT_142e98bc8, cVar3 == '\0')) ||
     (plVar1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    if ((*(byte *)(_DAT_142e98bc8 + 0x1ed318) & 1) == 0) {
      if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (puVar10 = (uint *)0x0, *puVar6 < _DAT_1434c8660)) {
          puVar10 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar6 * 8);
        }
      }
      for (; puVar10 != (uint *)0x0; puVar10 = *(uint **)(puVar10 + 2)) {
        lVar2 = *(longlong *)puVar10;
        if ((((*(longlong **)(lVar2 + 0x10) == (longlong *)0x0) ||
             (cVar3 = (**(code **)(**(longlong **)(lVar2 + 0x10) + 0x48))(), cVar3 == '\0')) ||
            (*(char *)(*(longlong *)(lVar2 + 0x10) + 8) != '\v')) &&
           (((*(longlong **)(lVar2 + 0x10) == (longlong *)0x0 ||
             (cVar3 = (**(code **)(**(longlong **)(lVar2 + 0x10) + 0x48))(), cVar3 == '\0')) ||
            (*(char *)(*(longlong *)(lVar2 + 0x10) + 8) != '\n')))) {
          _DAT_142e99700 = (uint)*(ushort *)(lVar2 + 8) * 0x4439d5;
          FUN_141443ff0(_DAT_142e99700,lVar2);
          FUN_141443bb0();
          FUN_1414437e0();
          FUN_141443300();
          FUN_141443120();
        }
      }
    }
  }
  else {
    if ((*(byte *)(_DAT_142e98bc8 + 0x1ed318) & 1) == 0) {
      if ((*(byte *)(_DAT_142e98bc8 + 0x71e4) & 0x20) != 0) {
        *(uint *)(plVar1 + 100) = *(uint *)(plVar1 + 100) | 2;
        *(uint *)(lVar2 + 0x71e4) = *(uint *)(lVar2 + 0x71e4) & 0xffffffdf;
        goto LAB_141bd65e1;
      }
    }
    else {
      *(uint *)(_DAT_142e98bc8 + 0x1ed318) = *(uint *)(_DAT_142e98bc8 + 0x1ed318) & 0xfffffffe;
    }
    puStack_60 = &UNK_1426cef48;
    ppuStack_28 = &puStack_60;
    lStack_58 = param_1;
    uVar5 = FUN_14000f0b0();
    FUN_1406836a0(uVar5);
  }
LAB_141bd65e1:
  if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar6);
    FUN_140015180(0x1434c8668,puVar6);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

