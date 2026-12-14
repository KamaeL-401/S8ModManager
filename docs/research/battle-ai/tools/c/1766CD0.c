
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_141766cd0(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  char cVar3;
  undefined8 *puVar4;
  uint *puVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined8 uVar8;
  longlong lStack_50;
  undefined8 *puStack_48;
  undefined8 *puStack_40;
  
  uVar8 = 0xfffffffffffffffe;
  FUN_140010a20();
  if ((param_2 == (longlong *)0x0) ||
     (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 == '\0')) {
    puVar5 = *(uint **)(param_1 + 8);
    if (puVar5 == (uint *)0x0) {
      uVar7 = 0x14000;
      goto LAB_141766e1a;
    }
  }
  else {
    plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    FUN_141710900(param_2[4],&lStack_50,1,param_4,uVar8);
    uVar7 = 0x14000;
LAB_141766d40:
    if (puStack_48 != (undefined8 *)0x0) {
      plVar2 = (longlong *)*puStack_48;
      cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2);
      if ((((cVar3 != '\0') && (cVar3 = FUN_141707430(plVar2,3,0), cVar3 == '\0')) &&
          (plVar2 != plVar1)) && (plVar2 != param_2)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (*(undefined4 **)(param_1 + 8) == (undefined4 *)0x0) {
          uVar6 = 0x14000;
        }
        else {
          uVar6 = **(undefined4 **)(param_1 + 8);
        }
        puVar4 = (undefined8 *)FUN_140011050(0x1434c8620,uVar6);
        if (puVar4 != (undefined8 *)0x0) {
          *puVar4 = plVar2;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      do {
        puStack_48 = (undefined8 *)puStack_48[1];
        if (puStack_48 == puStack_40) break;
        cVar3 = (**(code **)(lStack_50 + 8))(&lStack_50);
      } while (cVar3 == '\0');
      goto LAB_141766d40;
    }
    puVar5 = *(uint **)(param_1 + 8);
    if (puVar5 == (uint *)0x0) goto LAB_141766e1a;
  }
  uVar7 = *puVar5;
LAB_141766e1a:
  return *(undefined4 *)(_DAT_1434c8648 + (ulonglong)uVar7 * 8);
}

