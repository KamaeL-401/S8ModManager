
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141600700(longlong param_1,int param_2)

{
  uint uVar1;
  ulonglong uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *apuStackX_18 [2];
  
  if (param_2 == 0) {
    if (*(char *)(param_1 + 0x2a8) != '\0') {
      puVar5 = (undefined8 *)0x0;
      puVar4 = puVar5;
      if (_DAT_142ea6858 != 0) {
        if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
          iVar3 = FUN_14125eb40();
          puVar4 = (undefined8 *)(longlong)iVar3;
        }
        else {
          QueryPerformanceCounter(apuStackX_18);
          puVar4 = apuStackX_18[0];
        }
      }
      uVar2 = *(ulonglong *)(_DAT_142ea6858 + 0x18);
      *(undefined2 *)(param_1 + 0x2a8) = 0x100;
      *(ulonglong *)(param_1 + 0x2a0) = (ulonglong)((longlong)puVar4 * 1000) / uVar2;
      *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) & 0xfffeffff;
      if ((*(uint **)(param_1 + 0x68) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar1 = **(uint **)(param_1 + 0x68);
        if ((_DAT_1434c8630 != 0) && (puVar5 = (undefined8 *)0x0, uVar1 < _DAT_1434c8660)) {
          puVar5 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
        }
      }
      for (; puVar5 != (undefined8 *)0x0; puVar5 = (undefined8 *)puVar5[1]) {
        (**(code **)(*(longlong *)*puVar5 + 0x128))((longlong *)*puVar5,0,1);
      }
    }
  }
  else if (*(char *)(param_1 + 0x2a8) == '\0') {
    puVar5 = (undefined8 *)0x0;
    puVar4 = puVar5;
    if (_DAT_142ea6858 != 0) {
      if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
        iVar3 = FUN_14125eb40();
        puVar4 = (undefined8 *)(longlong)iVar3;
      }
      else {
        QueryPerformanceCounter(apuStackX_18);
        puVar4 = apuStackX_18[0];
      }
    }
    uVar2 = *(ulonglong *)(_DAT_142ea6858 + 0x18);
    *(undefined2 *)(param_1 + 0x2a8) = 0x101;
    *(ulonglong *)(param_1 + 0x2a0) = (ulonglong)((longlong)puVar4 * 1000) / uVar2;
    *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) & 0xfffeffff;
    if ((*(uint **)(param_1 + 0x68) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar1 = **(uint **)(param_1 + 0x68);
      if ((_DAT_1434c8630 != 0) && (puVar5 = (undefined8 *)0x0, uVar1 < _DAT_1434c8660)) {
        puVar5 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      }
    }
    if (puVar5 != (undefined8 *)0x0) {
      do {
        (**(code **)(*(longlong *)*puVar5 + 0x128))((longlong *)*puVar5,0,1);
        puVar5 = (undefined8 *)puVar5[1];
      } while (puVar5 != (undefined8 *)0x0);
      return;
    }
  }
  return;
}

