
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc5f60(longlong param_1)

{
  uint *puVar1;
  longlong *plVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  uint uVar6;
  longlong lVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  longlong *plVar10;
  longlong *plVar11;
  int iVar12;
  byte bVar13;
  undefined1 auStack_348 [32];
  undefined8 uStack_328;
  undefined8 uStack_320;
  undefined1 uStack_318;
  undefined1 uStack_310;
  undefined1 uStack_308;
  uint uStack_2f8;
  undefined4 uStack_2e8;
  undefined2 uStack_2e4;
  undefined1 auStack_2e2 [130];
  undefined4 uStack_260;
  undefined1 auStack_25c [520];
  undefined4 uStack_54;
  undefined4 auStack_48 [4];
  ulonglong uStack_38;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_348;
  plVar10 = (longlong *)0x0;
  auStack_48[0] = 0;
  lVar7 = FUN_140685840();
  auStack_48[1] = *(undefined4 *)(lVar7 + 9000);
  lVar7 = FUN_140685840();
  auStack_48[2] = *(undefined4 *)(lVar7 + 0x232c);
  lVar7 = FUN_140685840();
  auStack_48[3] = *(undefined4 *)(lVar7 + 0x2330);
  if (*(uint *)(param_1 + 0xc) < 4) {
    bVar13 = *(byte *)(param_1 + 8);
    if (bVar13 == 0) {
      bVar13 = *(byte *)(_DAT_142ea65b8 + 0x1638);
    }
    if (*(int *)(param_1 + 0x14) == 0) {
      plVar10 = (longlong *)FUN_141b45af0(*(undefined4 *)(param_1 + 4));
      if ((((plVar10 != (longlong *)0x0) &&
           (cVar3 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar3 != '\0')) &&
          (plVar11 = (longlong *)plVar10[2], plVar11 != (longlong *)0x0)) &&
         ((cVar3 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar3 != '\0' &&
          (2 < (byte)((char)plVar11[1] - 0xcU))))) {
        if (*(char *)(param_1 + 8) == '\0') {
          cVar3 = (**(code **)(*plVar10 + 0x48))(plVar10);
          if ((cVar3 != '\0') && (plVar10 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
            *(undefined4 *)(_DAT_142ea65b8 + 0x163c) = auStack_48[*(uint *)(param_1 + 0xc)];
            goto LAB_141bc64d9;
          }
          if (*(int *)(param_1 + 4) == 0x2329) {
            *(undefined4 *)(_DAT_142ea65b8 + 0x1640) = auStack_48[*(uint *)(param_1 + 0xc)];
            goto LAB_141bc64d9;
          }
        }
        if ((byte)(bVar13 - 1) < 5) {
          bVar4 = *(byte *)((ulonglong)bVar13 + 0xa9 + (longlong)plVar10);
        }
        else {
          bVar4 = 0;
        }
        uStack_308 = 0;
        uStack_310 = 0;
        uStack_318 = 0;
        uStack_320 = 0;
        uStack_328 = CONCAT71(uStack_328._1_7_,*(int *)(param_1 + 0x10) == 0);
        FUN_14175cbd0(plVar10,bVar13,auStack_48[*(uint *)(param_1 + 0xc)],0);
        if ((byte)(bVar13 - 1) < 5) {
          bVar5 = *(byte *)((ulonglong)bVar13 + 0xa9 + (longlong)plVar10);
        }
        else {
          bVar5 = 0;
        }
        if (*(int *)(param_1 + 0x10) != 0) {
          if ((uint)bVar4 != (uint)bVar5) {
            FUN_14124e4c0(auStack_2e2,0,0x80);
            uStack_260 = 0;
            FUN_14124e4c0(auStack_25c,0,0x208);
            uStack_2e4 = (undefined2)plVar10[1];
            uStack_54 = 0xffffffff;
            uStack_2e8 = 1;
            FUN_141720240(&DAT_142c64650);
            _DAT_142c67198 = (undefined2)plVar10[1];
            uVar8 = FUN_1417987d0(bVar13);
            FUN_14171fea0(&DAT_142c64650,uVar8,0);
            _DAT_142c65d74 = (uint)bVar4;
            _DAT_142c65d78 = (uint)bVar5;
            _DAT_142c65d7c = 0;
            _DAT_142c65d70 = (uint)bVar5 - (uint)bVar4;
            uVar8 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aa68);
            uVar9 = FUN_140014c70();
            uStack_328 = uVar8;
            FUN_140014c50(uVar9,auStack_25c,0x208,&UNK_14209f328);
            FUN_141389590(0x142edbb60,&uStack_2e8,1);
          }
        }
      }
    }
    else {
      plVar11 = plVar10;
      if (_DAT_142ea65b8 != 0) {
        plVar11 = (longlong *)(_DAT_142ea65b8 + 0x110);
      }
      puVar1 = (uint *)plVar11[0x29c];
      if (puVar1 == (uint *)0x0) {
        uVar6 = 0x14000;
      }
      else {
        uVar6 = *puVar1;
      }
      if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar6 * 8) != 0) {
        if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar1 < _DAT_1434c8660)) {
            plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar1 * 8);
          }
        }
        while (plVar10 != (longlong *)0x0) {
          plVar11 = (longlong *)*plVar10;
          plVar10 = (longlong *)plVar10[1];
          if ((((plVar11 != (longlong *)0x0) &&
               (cVar3 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar3 != '\0')) &&
              (plVar2 = (longlong *)plVar11[2], plVar2 != (longlong *)0x0)) &&
             ((cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar3 != '\0' &&
              (2 < (byte)((char)plVar2[1] - 0xcU))))) {
            if ((byte)(bVar13 - 1) < 5) {
              bVar4 = *(byte *)((ulonglong)bVar13 + 0xa9 + (longlong)plVar11);
            }
            else {
              bVar4 = 0;
            }
            uStack_2f8 = (uint)bVar4;
            if (((*(int *)(param_1 + 0x10) == 0) &&
                (cVar3 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar3 != '\0')) &&
               (plVar11 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
              cVar3 = '\x01';
            }
            else {
              cVar3 = '\0';
            }
            uStack_308 = 0;
            uStack_310 = 0;
            uStack_318 = 0;
            uStack_320 = 0;
            uStack_328 = CONCAT71(uStack_328._1_7_,cVar3);
            FUN_14175cbd0(plVar11,bVar13,auStack_48[*(uint *)(param_1 + 0xc)],0);
            uVar6 = uStack_2f8;
            if ((byte)(bVar13 - 1) < 5) {
              bVar4 = *(byte *)((ulonglong)bVar13 + 0xa9 + (longlong)plVar11);
            }
            else {
              bVar4 = 0;
            }
            if ((cVar3 == '\0') && (uStack_2f8 != bVar4)) {
              iVar12 = bVar4 - uStack_2f8;
              FUN_14124e4c0(auStack_2e2,0,0x80);
              uStack_260 = 0;
              FUN_14124e4c0(auStack_25c,0,0x208);
              uStack_2e4 = (undefined2)plVar11[1];
              uStack_54 = 0xffffffff;
              uStack_2e8 = 1;
              FUN_141720240(&DAT_142c64650);
              _DAT_142c67198 = (undefined2)plVar11[1];
              uVar8 = FUN_1417987d0(bVar13);
              FUN_14171fea0(&DAT_142c64650,uVar8,0);
              _DAT_142c65d74 = uVar6;
              _DAT_142c65d7c = 0;
              _DAT_142c65d70 = iVar12;
              _DAT_142c65d78 = (uint)bVar4;
              uVar8 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aa68);
              uVar9 = FUN_140014c70();
              uStack_328 = uVar8;
              FUN_140014c50(uVar9,auStack_25c,0x208);
              FUN_141389590(0x142edbb60,&uStack_2e8,1);
            }
          }
        }
      }
    }
  }
LAB_141bc64d9:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_348);
  return;
}

