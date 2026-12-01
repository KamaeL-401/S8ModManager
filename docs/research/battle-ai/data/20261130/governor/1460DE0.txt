
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141460de0(longlong param_1,int *param_2,longlong param_3,undefined4 param_4,
                  undefined8 param_5,undefined1 param_6)

{
  longlong lVar1;
  longlong lVar2;
  uint *puVar3;
  char cVar4;
  char *pcVar5;
  longlong *plVar6;
  undefined4 uVar7;
  longlong *plVar8;
  undefined1 auStackX_10 [8];
  undefined *puStack_40;
  uint *puStack_38;
  
  lVar1 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
  puStack_40 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  plVar8 = (longlong *)0x0;
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_38 = (uint *)0x0;
  }
  else {
    puStack_38 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  plVar6 = *(longlong **)(param_3 + 0x10);
  if ((plVar6 == (longlong *)0x0) || (cVar4 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar4 == '\0'))
  {
    cVar4 = '\0';
  }
  else {
    cVar4 = (char)plVar6[1];
    if ((byte)((char)plVar6[1] - 1U) < 2) {
      cVar4 = '\x03';
    }
  }
  FUN_14175b800(&puStack_40,param_3,1,cVar4);
  puVar3 = puStack_38;
  *param_2 = 0;
  if ((puStack_38 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_38 < _DAT_1434c8660)) {
      plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_38 * 8);
    }
  }
  for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
    lVar2 = *plVar8;
    if ((*(byte *)(lVar2 + 800) & 1) != 0) {
      *param_2 = *param_2 + 1;
    }
    cVar4 = FUN_141933340(lVar2,&param_5,0xffff,0);
    if ((cVar4 != '\0') &&
       ((lVar1 == param_3 ||
        (pcVar5 = (char *)FUN_1419336c0(auStackX_10,lVar2,param_4,0,0,0,0,0), *pcVar5 == '\x02'))))
    {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (*(undefined4 **)(param_1 + 8) == (undefined4 *)0x0) {
        uVar7 = 0x14000;
      }
      else {
        uVar7 = **(undefined4 **)(param_1 + 8);
      }
      plVar6 = (longlong *)FUN_140011050(0x1434c8620,uVar7,1);
      if (plVar6 != (longlong *)0x0) {
        *plVar6 = lVar2;
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  FUN_1414618c0(param_1,param_6);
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
  return;
}

