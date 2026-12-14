
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141796590(longlong param_1,char param_2,longlong *param_3)

{
  undefined4 uVar1;
  longlong *plVar2;
  uint *puVar3;
  char cVar4;
  char cVar5;
  undefined1 uVar6;
  uint uVar7;
  longlong lVar8;
  longlong *plVar9;
  ulonglong uVar10;
  undefined8 *puVar11;
  longlong *plStackX_18;
  longlong *plStackX_20;
  undefined *puStack_50;
  uint *puStack_48;
  
  if ((((param_3 == (longlong *)0x0) ||
       (plStackX_18 = param_3, cVar4 = (**(code **)(*param_3 + 0x48))(param_3), cVar4 == '\0')) ||
      (99 < (byte)(param_2 - 1U))) ||
     ((plVar2 = (longlong *)param_3[4], plVar2 == (longlong *)0x0 ||
      (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 == '\0')))) {
    if (*(uint **)(param_1 + 8) == (uint *)0x0) {
      uVar7 = 0x14000;
    }
    else {
      uVar7 = **(uint **)(param_1 + 8);
    }
    return (ulonglong)*(uint *)(_DAT_1434c8648 + (ulonglong)uVar7 * 8);
  }
  plVar2 = (longlong *)plVar2[0x13];
  if ((plVar2 == (longlong *)0x0) || (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 == '\0'))
  {
    uVar10 = func_0x00014001c520(param_1);
    return uVar10;
  }
  puStack_50 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_48 = (uint *)0x0;
  }
  else {
    puStack_48 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  plVar9 = (longlong *)plVar2[2];
  if ((plVar9 == (longlong *)0x0) || (cVar4 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar4 == '\0'))
  {
    cVar4 = '\0';
  }
  else {
    cVar4 = (char)plVar9[1];
    if ((byte)((char)plVar9[1] - 1U) < 2) {
      cVar4 = '\x03';
    }
  }
  FUN_14175b800(&puStack_50,plVar2,0,cVar4);
  plStackX_20 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plStackX_20 != (longlong *)0x0) &&
     (cVar4 = (**(code **)(*plStackX_20 + 0x48))(), cVar4 != '\0')) {
    FUN_14001c5a0(&puStack_50,&plStackX_20);
  }
  FUN_14001c5a0(&puStack_50,&plStackX_18);
  cVar4 = func_0x0001418217e0();
  lVar8 = FUN_140685840();
  puVar3 = puStack_48;
  uVar1 = *(undefined4 *)(lVar8 + 0xdc0);
  plStackX_18 = (longlong *)0x0;
  if ((puStack_48 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141796768:
    plStackX_20 = (longlong *)0x0;
  }
  else {
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puStack_48)) goto LAB_141796768;
    plStackX_20 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_48 * 8);
  }
  FUN_140030340(param_1,&plStackX_20,&plStackX_18);
  if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar3 < _DAT_1434c8660)) {
      puVar11 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar3 * 8);
      goto joined_r0x0001417967bd;
    }
  }
  puVar11 = (undefined8 *)0x0;
joined_r0x0001417967bd:
  do {
    if (puVar11 == (undefined8 *)0x0) {
      if (*(uint **)(param_1 + 8) == (uint *)0x0) {
        uVar7 = 0x14000;
      }
      else {
        uVar7 = **(uint **)(param_1 + 8);
      }
      uVar10 = *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar7 * 8);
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
      return uVar10 & 0xffffffff;
    }
    plVar2 = (longlong *)*puVar11;
    plStackX_18 = plVar2;
    cVar5 = (**(code **)(*param_3 + 0x48))(param_3);
    if ((((((cVar5 == '\0') || (plVar2 == (longlong *)0x0)) ||
          (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 == '\0')) ||
         ((plVar9 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,param_3,plVar2),
          plVar9 == (longlong *)0x0 ||
          (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 == '\0')))) ||
        (((char)plVar9[3] != '\x02' || ((*(byte *)((longlong)plVar9 + 0x19) & 1) != 0)))) &&
       (cVar5 = FUN_1417b6aa0(param_3,plVar2,0), 1 < (byte)(cVar5 - 1U))) {
      if ((plVar2 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 == '\0')) {
        plVar9 = (longlong *)0x0;
      }
      else {
        plVar9 = (longlong *)plVar2[0x65];
      }
      if ((plVar9 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 == '\0')) {
        cVar5 = '\0';
      }
      else {
        cVar5 = (char)plVar9[1];
      }
      if (cVar5 == cVar4) {
        if ((((param_3 == plVar2) ||
             (cVar5 = (**(code **)(*param_3 + 0x48))(param_3), cVar5 == '\0')) ||
            (plVar2 == (longlong *)0x0)) ||
           (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 == '\0')) {
          cVar5 = -100;
        }
        else {
          uVar6 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)param_3[1]);
          cVar5 = FUN_1417b0ab0(uVar6);
        }
        if ((char)uVar1 <= cVar5) goto LAB_1417968e7;
      }
      FUN_14001c5a0(param_1,&plStackX_18);
    }
LAB_1417968e7:
    puVar11 = (undefined8 *)puVar11[1];
  } while( true );
}

