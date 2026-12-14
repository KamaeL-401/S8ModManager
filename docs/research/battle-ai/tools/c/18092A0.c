
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418092a0(longlong param_1,longlong *param_2,byte param_3)

{
  code *pcVar1;
  uint *puVar2;
  char cVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  uint uVar10;
  ulonglong uVar12;
  int iVar13;
  undefined8 *puVar14;
  undefined *puStack_30;
  uint *puStack_28;
  undefined8 *puVar11;
  
  if ((param_2 != (longlong *)0x0) &&
     (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 != '\0')) {
    puStack_30 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    puVar14 = (undefined8 *)0x0;
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_28 = (uint *)0x0;
    }
    else {
      puStack_28 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar2 = puStack_28;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_141766cd0(&puStack_30,param_2);
    puVar9 = puVar14;
    puVar11 = puVar14;
    iVar13 = _DAT_142e9a6ec;
    do {
      if (puVar2 == (uint *)0x0) {
        uVar12 = 0x14000;
      }
      else {
        uVar12 = (ulonglong)*puVar2;
      }
      if (*(longlong *)(_DAT_1434c8630 + uVar12 * 8) == 0) {
        puVar8 = *(undefined8 **)(param_1 + 0x118);
        puVar6 = (undefined8 *)puVar8[1];
        puVar4 = puVar8;
        if (*(char *)((longlong)puVar8[1] + 0x19) != '\0') {
LAB_14180956b:
          FUN_141227b9c(&UNK_1425d9ca8);
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
        do {
          if (*(byte *)(puVar6 + 4) < param_3) {
            puVar7 = (undefined8 *)puVar6[2];
          }
          else {
            puVar7 = (undefined8 *)*puVar6;
            puVar4 = puVar6;
          }
          puVar6 = puVar7;
        } while (*(char *)((longlong)puVar7 + 0x19) == '\0');
        if ((puVar4 == puVar8) || (param_3 < *(byte *)(puVar4 + 4))) goto LAB_14180956b;
        *(undefined8 *)((longlong)puVar9 + puVar4[5]) = 0;
      }
      else {
        puVar8 = puVar14;
        if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar2 < _DAT_1434c8660)) {
            puVar8 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar2 * 8);
          }
        }
        puVar6 = *(undefined8 **)(param_1 + 0x118);
        puVar4 = (undefined8 *)puVar6[1];
        puVar7 = puVar6;
        if (*(char *)((longlong)puVar6[1] + 0x19) != '\0') {
LAB_14180955e:
          FUN_141227b9c(&UNK_1425d9ca8);
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
        do {
          if (*(byte *)(puVar4 + 4) < param_3) {
            puVar5 = (undefined8 *)puVar4[2];
          }
          else {
            puVar5 = (undefined8 *)*puVar4;
            puVar7 = puVar4;
          }
          puVar4 = puVar5;
        } while (*(char *)((longlong)puVar5 + 0x19) == '\0');
        if ((puVar7 == puVar6) || (param_3 < *(byte *)(puVar7 + 4))) goto LAB_14180955e;
        *(undefined8 *)((longlong)puVar9 + puVar7[5]) = *puVar8;
        if (puVar2 == (uint *)0x0) {
          uVar12 = 0x14000;
        }
        else {
          uVar12 = (ulonglong)*puVar2;
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar12 * 8) != 0) {
          if (iVar13 != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar2 == (uint *)0x0) {
            uVar12 = 0x14000;
          }
          else {
            uVar12 = (ulonglong)*puVar2;
          }
          puVar8 = puVar14;
          if ((_DAT_1434c8630 != 0) && ((uint)uVar12 < _DAT_1434c8660)) {
            puVar8 = *(undefined8 **)(_DAT_1434c8630 + uVar12 * 8);
          }
          FUN_140010dd0(0x1434c8620,puVar8);
          iVar13 = _DAT_142e9a6ec;
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
            iVar13 = _DAT_142e9a6ec;
          }
        }
      }
      uVar10 = (int)puVar11 + 1;
      puVar11 = (undefined8 *)(ulonglong)uVar10;
      puVar9 = puVar9 + 1;
    } while (uVar10 < 3);
    if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (iVar13 != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar2);
      FUN_140015180(0x1434c8668,puVar2);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  return;
}

