
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14145ba10(ulonglong param_1,longlong param_2)

{
  longlong *plVar1;
  short sVar2;
  uint *puVar3;
  char cVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  undefined8 uVar9;
  longlong lVar10;
  longlong *plVar11;
  undefined8 uStackX_8;
  undefined *puStack_60;
  uint *puStack_58;
  undefined *apuStack_50 [4];
  undefined *puStack_30;
  
  if ((((*(longlong **)(param_2 + 0x90) != (longlong *)0x0) &&
       (uStackX_8 = param_1, cVar4 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(),
       cVar4 != '\0')) &&
      (plVar1 = *(longlong **)(*(longlong *)(param_2 + 0x90) + 0x10), plVar1 != (longlong *)0x0)) &&
     (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) {
    uVar9 = FUN_14170fb20(param_2,apuStack_50,0);
    iVar6 = FUN_140123a00(uVar9);
    puStack_30 = &UNK_142595628;
    apuStack_50[0] = &UNK_142595628;
    if (3 < iVar6) {
      plVar11 = (longlong *)0x0;
      uStackX_8 = uStackX_8 & 0xffffffffff000000;
      func_0x00014170bf80(_DAT_142e98bc8 + 0x72c8,&uStackX_8);
      sVar2 = (short)uStackX_8 * 0xc;
      uVar5 = (ushort)uStackX_8._2_1_;
      lVar10 = FUN_140685840();
      if ((*(int *)(lVar10 + 0x3a64) <= (int)(uint)(ushort)(sVar2 + (uVar5 - 1))) &&
         (iVar6 = func_0x00014145bd60(*(undefined2 *)(plVar1[0x18] + 8)), iVar6 == 0)) {
        puStack_60 = &UNK_14258bfe8;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_58 = (uint *)0x0;
        }
        else {
          puStack_58 = (uint *)FUN_140011170(0x1434c8668);
        }
        puVar3 = puStack_58;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        FUN_1417b6070(&puStack_60,0,0,param_2,0);
        if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (plVar11 = (longlong *)0x0, *puVar3 < _DAT_1434c8660)) {
            plVar11 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar3 * 8);
          }
        }
        for (; plVar11 != (longlong *)0x0; plVar11 = (longlong *)plVar11[1]) {
          plVar1 = (longlong *)*plVar11;
          if (((plVar1 != (longlong *)0x0) &&
              (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) &&
             (((longlong *)plVar1[0x12] == (longlong *)0x0 ||
              ((cVar4 = (**(code **)(*(longlong *)plVar1[0x12] + 0x48))(), cVar4 == '\0' ||
               (*(longlong *)(plVar1[0x12] + 0x10) == 0)))))) {
            cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1);
            if (cVar4 != '\0') {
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
              uVar7 = FUN_1417a5750(*(undefined8 *)(param_2 + 0x98));
              lVar10 = FUN_140685840();
              if (uVar7 < *(uint *)(lVar10 + 0x3a58)) {
                return 0;
              }
              lVar10 = FUN_140685840();
              iVar6 = *(int *)(lVar10 + 0x3a5c);
              iVar8 = FUN_140125aa0(100,0,0);
              if ((int)(iVar6 * uVar7) <= iVar8) {
                return 0;
              }
              uVar9 = FUN_14145a6b0();
              return uVar9;
            }
            break;
          }
        }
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
  return 0;
}

