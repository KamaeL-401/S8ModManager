
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141790650(longlong *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  undefined4 *puVar3;
  char cVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  longlong *plStack_b8;
  longlong *plStack_b0;
  longlong *plStack_a8;
  undefined *puStack_98;
  undefined4 *puStack_90;
  undefined *puStack_88;
  undefined1 auStack_68 [8];
  longlong *plStack_60;
  longlong *plStack_58;
  longlong *plStack_40;
  undefined8 uStack_28;
  
  uStack_28 = 0xfffffffffffffffe;
  uVar8 = 0;
  if (((param_1 != (longlong *)0x0) && (cVar4 = (**(code **)(*param_1 + 0x48))(), cVar4 != '\0')) &&
     ((((((longlong *)param_1[2] != (longlong *)0x0 &&
         ((cVar4 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar4 != '\0' &&
          (*(char *)(param_1[2] + 8) == '\x01')))) ||
        (((longlong *)param_1[2] != (longlong *)0x0 &&
         ((cVar4 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar4 != '\0' &&
          (*(char *)(param_1[2] + 8) == '\x02')))))) ||
       (((longlong *)param_1[2] != (longlong *)0x0 &&
        ((cVar4 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar4 != '\0' &&
         (*(char *)(param_1[2] + 8) == '\x03')))))) ||
      (((longlong *)param_1[2] != (longlong *)0x0 &&
       ((cVar4 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar4 != '\0' &&
        (*(char *)(param_1[2] + 8) == '\b')))))))) {
    plVar1 = (longlong *)param_1[3];
    if (((longlong *)param_1[4] != (longlong *)0x0) &&
       (((cVar4 = (**(code **)(*(longlong *)param_1[4] + 0x48))(), cVar4 != '\0' &&
         (plVar1 != (longlong *)0x0)) &&
        (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')))) {
      puStack_98 = &UNK_142578a30;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_90 = (undefined4 *)0x0;
      }
      else {
        puStack_90 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      puVar3 = puStack_90;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      if ((byte)(*(char *)(param_1[2] + 8) - 8U) < 2) {
        FUN_14170ffd0(plVar1,auStack_68);
        plStack_b8 = (longlong *)&UNK_1425955f8;
        puStack_88 = &UNK_1425955f8;
        plStack_a8 = plStack_58;
        plStack_b0 = plStack_60;
joined_r0x000141790823:
        if (plStack_b0 != plStack_40) {
          plVar1 = (longlong *)*plStack_b0;
          if ((((plVar1 != (longlong *)0x0) &&
               (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) &&
              (plVar5 = (longlong *)plVar1[2], plVar5 != (longlong *)0x0)) &&
             ((cVar4 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar4 != '\0' &&
              (2 < (byte)((char)plVar5[1] - 0xcU))))) {
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (puVar3 == (undefined4 *)0x0) {
              uVar7 = 0x14000;
            }
            else {
              uVar7 = *puVar3;
            }
            plVar5 = (longlong *)FUN_140011050(0x1434c8620,uVar7,1);
            if (plVar5 != (longlong *)0x0) {
              *plVar5 = (longlong)plVar1;
            }
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
          }
          do {
            plStack_b0 = (longlong *)plStack_b0[1];
            if (plStack_b0 == plStack_a8) break;
            cVar4 = (*(code *)plStack_b8[1])(&plStack_b8);
          } while (cVar4 == '\0');
          goto joined_r0x000141790823;
        }
      }
      else {
        FUN_14170ffd0(plVar1,auStack_68);
        plStack_b8 = (longlong *)&UNK_1425955f8;
        puStack_88 = &UNK_1425955f8;
        plStack_a8 = plStack_58;
        plStack_b0 = plStack_60;
joined_r0x000141790944:
        if (plStack_b0 != plStack_40) {
          plVar1 = (longlong *)*plStack_b0;
          if (((plVar1 != (longlong *)0x0) &&
              (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) &&
             ((plVar5 = (longlong *)plVar1[2], plVar5 != (longlong *)0x0 &&
              ((cVar4 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar4 != '\0' &&
               (2 < (byte)((char)plVar5[1] - 0xcU))))))) {
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (puVar3 == (undefined4 *)0x0) {
              uVar7 = 0x14000;
            }
            else {
              uVar7 = *puVar3;
            }
            plVar5 = (longlong *)FUN_140011050(0x1434c8620,uVar7,1);
            if (plVar5 != (longlong *)0x0) {
              *plVar5 = (longlong)plVar1;
            }
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
          }
          do {
            plStack_b0 = (longlong *)plStack_b0[1];
            if (plStack_b0 == plStack_a8) break;
            cVar4 = (*(code *)plStack_b8[1])(&plStack_b8);
          } while (cVar4 == '\0');
          goto joined_r0x000141790944;
        }
      }
      plStack_b8 = (longlong *)0x0;
      plStack_b0 = (longlong *)0x0;
      plStack_b8 = (longlong *)FUN_14015d890();
      FUN_14175af40(&puStack_98,&plStack_b8,0x5c);
      plVar2 = plStack_b8;
      plVar1 = (longlong *)*plStack_b8;
      plVar5 = plVar1;
      do {
        if (plVar5 == plStack_b8) {
LAB_141790a59:
          *plStack_b8 = (longlong)plStack_b8;
          plStack_b8[1] = (longlong)plStack_b8;
          while (plVar1 != plVar2) {
            plVar5 = (longlong *)*plVar1;
            lVar6 = FUN_140014ed0();
            (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),plVar1)
            ;
            plVar1 = plVar5;
          }
          lVar6 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),plVar2);
          puVar3 = puStack_90;
          if (puStack_90 == (undefined4 *)0x0) {
            return uVar8;
          }
          if (_DAT_1434c8628 == 0) {
            return uVar8;
          }
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar3);
          FUN_140015180(0x1434c8668,puVar3);
          if (_DAT_142e9a6ec == 0) {
            return uVar8;
          }
          LeaveCriticalSection(0x142e9a720);
          return uVar8;
        }
        if ((int)plVar5[4] != 0) {
          uVar8 = 1;
          goto LAB_141790a59;
        }
        plVar5 = (longlong *)*plVar5;
      } while( true );
    }
  }
  return 0;
}

