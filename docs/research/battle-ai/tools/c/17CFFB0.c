
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417cffb0(longlong param_1)

{
  undefined8 *puVar1;
  longlong *plVar2;
  char cVar3;
  short sVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  longlong lVar8;
  longlong lVar9;
  undefined1 uVar10;
  undefined1 *puVar11;
  longlong *plVar12;
  longlong unaff_GS_OFFSET;
  bool bVar13;
  undefined4 auStack_34 [3];
  
  lVar6 = FUN_14000f0b0();
  if ((((*(longlong *)(lVar6 + 0x10) != 0) &&
       (*(longlong *)(*(longlong *)(lVar6 + 0x20) + -8 + *(longlong *)(lVar6 + 0x10) * 8) == param_1
       )) && (lVar6 = FUN_14000f740(), 1 < *(uint *)(lVar6 + 8))) &&
     (cVar3 = FUN_141ef5420(param_1 + 0x4b0), cVar3 != '\0')) {
    cVar3 = *(char *)(param_1 + 0x4db);
    if (cVar3 == '\0') {
      FUN_1417c3570(param_1);
      if ((_DAT_142ea65b8 != -0xe0) &&
         (plVar12 = *(longlong **)(_DAT_142ea65b8 + 0x108), plVar12 != (longlong *)0x0)) {
        (**(code **)(*plVar12 + 0x108))(plVar12,0);
      }
      plVar12 = _DAT_1435100b8;
      if (*(char *)(param_1 + 0x4d8) == '\0') {
        plVar2 = (longlong *)*_DAT_1435100b8;
        *(longlong **)(param_1 + 0x4f8) = plVar2;
        if (*plVar12 == 0) {
          sVar4 = 0;
        }
        else {
          sVar4 = *(short *)(*plVar12 + 0x30);
        }
        *(short *)(param_1 + 0x500) = sVar4;
        if ((plVar2 != (longlong *)0x0) && (sVar4 != 0)) {
          (**(code **)(*plVar2 + 0x10))();
        }
        *(undefined1 *)(param_1 + 0x502) = 0;
        uVar10 = 1;
        *(longlong *)(param_1 + 0x650) = param_1;
      }
      else {
        *(longlong *)(param_1 + 0x650) = param_1;
        FUN_141b8a2b0(param_1 + 0x510);
        func_0x000141b8a5e0(param_1 + 0x510);
        uVar10 = 3;
      }
      *(undefined1 *)(param_1 + 0x4db) = uVar10;
      EnterCriticalSection(0x142c7c4a0);
      _DAT_142c7c488 = _DAT_142c7c488 + 1;
      _DAT_142c7c4c8 = 0;
      if (-1 < _DAT_142c7c488) {
        _DAT_142c7c4c8 = 10;
      }
                    /* WARNING: Could not recover jumptable at 0x0001417d053a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      LeaveCriticalSection(0x142c7c4a0);
      return;
    }
    if (cVar3 == '\x01') {
      cVar3 = *(char *)(param_1 + 0x502);
      if (cVar3 == '\0') {
        uVar10 = 1;
        if (*(short *)(param_1 + 0x4dc) == 0) {
          uVar10 = 3;
        }
        *(undefined1 *)(param_1 + 0x502) = uVar10;
      }
      else if (cVar3 == '\x01') {
        *(undefined1 *)(param_1 + 0x502) = 2;
      }
      else if (cVar3 == '\x02') {
        *(undefined1 *)(param_1 + 0x502) = 3;
        *(undefined1 *)(param_1 + 0x4da) = 1;
      }
      else {
        if (cVar3 == '\x03') {
          *(undefined1 *)(param_1 + 0x502) = 0xff;
          *(undefined2 *)(param_1 + 0x4dc) = 0;
        }
        else if (cVar3 != -1) {
          return;
        }
        *(undefined1 *)(param_1 + 0x4db) = 2;
      }
    }
    else if (cVar3 == '\x02') {
      cVar3 = FUN_1405b1d70();
      if (cVar3 != '\0') {
        if (*(byte *)(param_1 + 0x4d0) < 4) {
          *(byte *)(param_1 + 0x4d0) = *(byte *)(param_1 + 0x4d0) + 1;
          return;
        }
        *(undefined1 *)(param_1 + 0x4d0) = 0;
      }
      if (*(char *)(param_1 + 0x4d9) == '\0') {
        if ((((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) &&
            ((*(uint *)(_DAT_142ea65b8 + 300) >> 2 & 1) != 0)) &&
           ((lVar6 = FUN_14000f740(), *(int *)(lVar6 + 8) != 4 &&
            (lVar6 = FUN_14000f740(), 1 < *(uint *)(lVar6 + 8))))) {
          FUN_140127430(0,0);
        }
        if (*(int *)(param_1 + 0x5660) == 0) {
          *(undefined1 *)(param_1 + 0x5664) = 0;
          *(undefined4 *)(param_1 + 0x5680) = 0xffffffff;
          lVar6 = *(longlong *)(*(longlong *)(param_1 + 0x650) + 0x488);
          (**(code **)(**(longlong **)(lVar6 + 0x1e0) + 0x108))(*(longlong **)(lVar6 + 0x1e0),0);
          plVar12 = *(longlong **)(*(longlong *)(lVar6 + 0x1e0) + 0x1a0);
          (**(code **)(*plVar12 + 0x108))(plVar12,0);
          FUN_1417c5810(lVar6);
          FUN_1417d9bf0();
        }
        FUN_141b83b10(param_1 + 0x510);
        FUN_141b84b10(param_1 + 0x510);
        lVar6 = _DAT_142e99738;
        FUN_141544c80(_DAT_142e99738 + 0xa00);
        if (*(longlong *)(lVar6 + 0xa00) != 0) {
          puVar1 = *(undefined8 **)(*(longlong *)(lVar6 + 0xa00) + 0x38);
          if (puVar1 == (undefined8 *)0x0) {
            bVar13 = false;
          }
          else {
            iVar5 = (**(code **)*puVar1)();
            bVar13 = iVar5 == 0;
          }
          if ((bVar13) &&
             (plVar12 = *(longlong **)(*(longlong *)(lVar6 + 0xa00) + 0x38),
             plVar12 != (longlong *)0x0)) {
            (**(code **)(*plVar12 + 0x6d0))(plVar12,*(undefined4 *)(lVar6 + 0xa28),0,_DAT_142756574)
            ;
          }
        }
        if (*(char *)(param_1 + 0x59d4) != '\0') {
          DAT_142e99c87 = 0;
        }
        if (*(char *)(param_1 + 0x5664) != '\0') {
          *(undefined1 *)(param_1 + 0x4d9) = 1;
        }
      }
      else {
        lVar6 = FUN_14000f740();
        if (((*(int *)(lVar6 + 8) != 4) && (lVar6 = FUN_14000f740(), 1 < *(uint *)(lVar6 + 8))) &&
           ((*(ushort *)(param_1 + 0x504) < 0x209 || (0x20a < *(ushort *)(param_1 + 0x504))))) {
          uVar7 = FUN_14000f740();
          FUN_141d14e50(uVar7);
        }
        FUN_141b8a780(param_1 + 0x510);
        FUN_141565cc0(_DAT_142e99738 + 0x140,_DAT_142756574);
        auStack_34[0] = 0;
        FUN_140127300(1000,auStack_34,0,0);
        FUN_141565cc0(_DAT_142e99738 + 0x140,0);
        plVar12 = (longlong *)(param_1 + 0x5668);
        lVar6 = 3;
        do {
          if (*plVar12 != 0) {
            if ((*(int *)(**(longlong **)(unaff_GS_OFFSET + 0x58) + 4) < _DAT_14350a4c8) &&
               (FUN_141228924(&DAT_14350a4c8), _DAT_14350a4c8 == -1)) {
              _DAT_14350a4d0 = &UNK_14259c130;
              _DAT_14350a4d8 = 0;
              _DAT_14350fe50 = 0;
              _DAT_14350fe60 = 0;
              uRam000000014350fe68 = 0;
              _DAT_14350fe58 = 0;
              DAT_14350fe5c = 0;
              puVar11 = (undefined1 *)0x14350a4e0;
              for (lVar9 = 0x870; lVar9 != 0; lVar9 = lVar9 + -1) {
                *puVar11 = 0;
                puVar11 = puVar11 + 1;
              }
              puVar11 = (undefined1 *)0x14350ad50;
              for (lVar9 = 0x4100; lVar9 != 0; lVar9 = lVar9 + -1) {
                *puVar11 = 0;
                puVar11 = puVar11 + 1;
              }
              puVar11 = (undefined1 *)0x14350ee50;
              for (lVar9 = 0x1000; lVar9 != 0; lVar9 = lVar9 + -1) {
                *puVar11 = 0;
                puVar11 = puVar11 + 1;
              }
              FUN_141228cf0(&UNK_141fa7cd0);
              FUN_1412288c4(&DAT_14350a4c8);
            }
            lVar9 = *plVar12;
            if (lVar9 != 0) {
              lVar8 = *(longlong *)(lVar9 + 0x10);
              if (lVar8 != 0) {
                if (*(uint *)(lVar9 + 0x1c) < 0x10e) {
                  FUN_14012c590(lVar8,0,*(undefined8 *)(_DAT_142e99c98 + 400));
                  *(undefined8 *)(lVar9 + 0x10) = 0;
                  *(undefined4 *)(lVar9 + 0x18) = 0;
                  *(undefined4 *)(lVar9 + 0x74) = 0;
                  FUN_1416350e0(lVar9);
                  lVar8 = *(longlong *)(lVar9 + 0x10);
                }
                if (lVar8 != 0) goto LAB_1417d037f;
              }
              if ((*(uint *)(lVar9 + 0x1c) < 0x10e) &&
                 (*(uint *)(lVar9 + 0x70) = *(uint *)(lVar9 + 0x70) & 0xfffffffe,
                 (*(byte *)(lVar9 + 0x70) & 4) == 0)) {
                FUN_1416350e0(lVar9);
              }
            }
LAB_1417d037f:
            *plVar12 = 0;
          }
          plVar12 = plVar12 + 1;
          lVar6 = lVar6 + -1;
        } while (lVar6 != 0);
        func_0x000141b8a5e0(param_1 + 0x510);
        *(undefined1 *)(param_1 + 0x4db) = 3;
      }
      if (*(short *)(param_1 + 0x4dc) != 0) {
        *(undefined1 *)(param_1 + 0x4db) = 1;
        *(undefined1 *)(param_1 + 0x502) = 0;
      }
    }
    else if (cVar3 == '\x03') {
      lVar6 = FUN_14000f740();
      if (1 < *(uint *)(lVar6 + 8)) {
        FUN_1417c6de0(*(undefined8 *)(param_1 + 0x488));
        if ((_DAT_142ea65b8 != -0xe0) &&
           (plVar12 = *(longlong **)(_DAT_142ea65b8 + 0x108), plVar12 != (longlong *)0x0)) {
          (**(code **)(*plVar12 + 0x108))(plVar12,1);
        }
        *(undefined1 *)(param_1 + 0x4db) = 4;
        *(undefined1 *)(param_1 + 0x502) = 0;
      }
    }
    else if (cVar3 == '\x04') {
      uVar7 = FUN_14000f0b0();
      FUN_14000f150(uVar7);
    }
  }
  return;
}

