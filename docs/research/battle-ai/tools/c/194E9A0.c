
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14194e9a0(longlong *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  uint *puVar3;
  char cVar4;
  int iVar5;
  longlong *plVar6;
  undefined8 uVar7;
  uint uVar8;
  longlong *plVar9;
  bool bVar10;
  short *psStackX_8;
  undefined8 in_stack_ffffffffffffff00;
  short **ppsVar11;
  undefined4 uVar12;
  undefined8 in_stack_ffffffffffffff10;
  undefined *puStack_c8;
  longlong *plStack_c0;
  longlong *plStack_b8;
  undefined *puStack_a8;
  uint *puStack_a0;
  undefined *puStack_98;
  undefined1 auStack_78 [8];
  longlong *plStack_70;
  longlong *plStack_68;
  longlong *plStack_50;
  undefined8 uStack_38;
  
  if (param_1 != (longlong *)0x0) {
    uStack_38 = 0xfffffffffffffffe;
    cVar4 = (**(code **)(*param_1 + 0x48))();
    if (cVar4 != '\0') {
      plVar1 = (longlong *)param_1[3];
      plVar2 = (longlong *)plVar1[0x18];
      cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1);
      if (((cVar4 != '\0') && (plVar2 != (longlong *)0x0)) &&
         (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) {
        iVar5 = FUN_14176ede0(plVar1,param_1[4],param_1,0);
        if (iVar5 == 0) {
          FUN_14192a140(param_1,0,0,0);
        }
        else {
          puStack_a8 = &UNK_142578a30;
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          plVar9 = (longlong *)0x0;
          if (_DAT_1434c86a0 == _DAT_1434c8698) {
            puStack_a0 = (uint *)0x0;
          }
          else {
            puStack_a0 = (uint *)FUN_140011170(0x1434c8668);
          }
          puVar3 = puStack_a0;
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
          FUN_14170ffd0(plVar1,auStack_78);
          uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff00 >> 0x20);
          uVar8 = (uint)((ulonglong)in_stack_ffffffffffffff10 >> 0x20);
          puStack_c8 = &UNK_1425955f8;
          puStack_98 = &UNK_1425955f8;
          plStack_b8 = plStack_68;
          plStack_c0 = plStack_70;
          while (plStack_c0 != plStack_50) {
            plVar1 = (longlong *)*plStack_c0;
            if ((plVar1 != (longlong *)0x0) &&
               (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              if (puVar3 == (uint *)0x0) {
                uVar8 = 0x14000;
              }
              else {
                uVar8 = *puVar3;
              }
              plVar6 = (longlong *)FUN_140011050(0x1434c8620,uVar8,1);
              if (plVar6 != (longlong *)0x0) {
                *plVar6 = (longlong)plVar1;
              }
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
            do {
              plStack_c0 = (longlong *)plStack_c0[1];
              if (plStack_c0 == plStack_b8) break;
              cVar4 = (**(code **)(puStack_c8 + 8))(&puStack_c8);
            } while (cVar4 == '\0');
            uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffff00 >> 0x20);
            uVar8 = (uint)((ulonglong)in_stack_ffffffffffffff10 >> 0x20);
          }
          FUN_14192a140(param_1,0,0,&puStack_a8);
          uVar7 = FUN_1417f4470();
          psStackX_8 = (short *)FUN_140014490(uVar7);
          *psStackX_8 = 0;
          plVar1 = (longlong *)param_1[2];
          if (((plVar1 == (longlong *)0x0) ||
              (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 == '\0')) ||
             ((char)plVar1[1] != '\x01')) {
            cVar4 = (**(code **)(*param_1 + 0x48))(param_1);
            bVar10 = false;
            if (cVar4 != '\0') {
              bVar10 = param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
            }
            ppsVar11 = &psStackX_8;
            FUN_141759ca0(param_1,0x50,0,1,0,ppsVar11,bVar10,(ulonglong)uVar8 << 0x20);
            uVar12 = (undefined4)((ulonglong)ppsVar11 >> 0x20);
          }
          plVar1 = (longlong *)param_1[2];
          if (((plVar1 == (longlong *)0x0) ||
              (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 == '\0')) ||
             ((char)plVar1[1] != '\x01')) {
            cVar4 = (**(code **)(*param_1 + 0x48))(param_1);
            bVar10 = false;
            if (cVar4 != '\0') {
              bVar10 = param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
            }
            uVar7 = CONCAT44(uVar12,1);
            FUN_1417b2f20(param_1,1,99,0,0,uVar7,0,0,&psStackX_8,bVar10);
            uVar12 = (undefined4)((ulonglong)uVar7 >> 0x20);
            cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2);
            bVar10 = false;
            if (cVar4 != '\0') {
              bVar10 = plVar2 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
            }
            uVar7 = 100;
          }
          else {
            cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2);
            if (cVar4 == '\0') {
              uVar7 = 0x62;
              bVar10 = false;
            }
            else {
              bVar10 = plVar2 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
              uVar7 = 0x62;
            }
          }
          FUN_1417b2f20(plVar2,1,uVar7,0,0,CONCAT44(uVar12,1),0,0,&psStackX_8,bVar10);
          if ((psStackX_8 != (short *)0x0) && (*psStackX_8 != 0)) {
            FUN_14000fd60(psStackX_8,0,1);
          }
          if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            if ((_DAT_1434c8630 != 0) && (plVar9 = (longlong *)0x0, *puVar3 < _DAT_1434c8660)) {
              plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar3 * 8);
            }
          }
          for (; plVar9 != (longlong *)0x0; plVar9 = (longlong *)plVar9[1]) {
            plVar1 = (longlong *)*plVar9;
            if ((plVar1 != (longlong *)0x0) &&
               (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) {
              *(uint *)(plVar1 + 100) = *(uint *)(plVar1 + 100) | 2;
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
  }
  return;
}

