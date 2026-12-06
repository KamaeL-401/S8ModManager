
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bb2d80(longlong param_1)

{
  byte bVar1;
  longlong *plVar2;
  char cVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  longlong *plVar10;
  undefined1 auStack_2f8 [32];
  undefined8 uStack_2d8;
  undefined4 uStack_2c8;
  undefined2 uStack_2c4;
  undefined1 auStack_2c2 [130];
  undefined4 uStack_240;
  undefined1 auStack_23c [520];
  undefined4 uStack_34;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_2f8;
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  uVar4 = FUN_141b45c10(*(undefined4 *)(param_1 + 4),0);
  if ((ushort)(uVar4 - 1) < 0x1450) {
    plVar10 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar4 * 8);
  }
  else {
    plVar10 = (longlong *)0x0;
  }
  if ((((plVar2 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar3 != '\0')) &&
      (plVar10 != (longlong *)0x0)) &&
     (cVar3 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar3 != '\0')) {
    cVar3 = FUN_141707990(_DAT_142e98bc8 + 0x72c8,plVar2,plVar10);
    cVar3 = FUN_1417b0ab0((int)cVar3);
    if (cVar3 == '\x02') {
      FUN_1417b5eb0(plVar2,plVar10);
      FUN_141707990(_DAT_142e98bc8 + 0x72c8,plVar2,plVar10);
      bVar1 = *(byte *)(param_1 + 8);
      if (bVar1 == 0) {
        uVar7 = 0xffffffe2;
      }
      else {
        uVar7 = 0;
        if ('\0' < (char)bVar1) {
          if ((char)bVar1 < '\x06') {
            iVar5 = FUN_1417b82d0(bVar1 - 1);
            iVar6 = FUN_1417b82d0(bVar1);
            uVar7 = (iVar6 + iVar5) / 2;
          }
          else {
            uVar7 = 0;
            if (bVar1 == 6) {
              uVar7 = 100;
            }
          }
        }
      }
      FUN_141706f60(_DAT_142e98bc8 + 0x72c8,plVar2,plVar10,uVar7 & 0xff);
      if (*(int *)(param_1 + 0xc) == 0) {
        FUN_14124e4c0(auStack_2c2,0,0x80);
        uStack_240 = 0;
        FUN_14124e4c0(auStack_23c,0,0x208);
        uStack_2c4 = (undefined2)plVar10[1];
        uStack_34 = 0xffffffff;
        uStack_2c8 = 1;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)plVar10[1];
        uVar8 = FUN_1417ba150(bVar1);
        uStack_2d8 = 0;
        FUN_14171ff10(&DAT_142c64650,uVar8,0,0);
        uVar8 = FUN_14171cec0(&DAT_142c64650,0x3a9e7);
        uVar9 = FUN_140014c70();
        uStack_2d8 = uVar8;
        FUN_140014c50(uVar9,auStack_23c,0x208,&UNK_14209f36c);
        FUN_141389590(0x142edbb60,&uStack_2c8,1);
      }
    }
  }
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_2f8);
  return;
}

