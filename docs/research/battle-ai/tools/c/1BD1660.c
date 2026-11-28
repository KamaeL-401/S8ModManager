
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd1660(longlong param_1)

{
  char cVar1;
  int iVar2;
  longlong lVar3;
  undefined8 uVar4;
  longlong *plVar5;
  undefined *puStack_48;
  longlong lStack_40;
  undefined **ppuStack_10;
  
  lVar3 = FUN_14000f0b0();
  if ((*(longlong *)(lVar3 + 0x10) != 0) &&
     (*(longlong *)(*(longlong *)(lVar3 + 0x20) + -8 + *(longlong *)(lVar3 + 0x10) * 8) == param_1))
  {
    iVar2 = *(int *)(param_1 + 0x488);
    if (iVar2 == 3) {
      plVar5 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      if ((plVar5 != (longlong *)0x0) &&
         (cVar1 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar1 != '\0')) {
        cVar1 = (**(code **)(*plVar5 + 0x48))(plVar5);
        if (cVar1 == '\0') {
          plVar5 = (longlong *)0x0;
        }
        else {
          plVar5 = (longlong *)plVar5[3];
        }
        if (((plVar5 != (longlong *)0x0) &&
            (cVar1 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar1 != '\0')) &&
           (((char)plVar5[0x3c] != '\0' || ((*(byte *)(plVar5 + 0x51) & 4) != 0)))) {
          cVar1 = (**(code **)(*plVar5 + 0x48))(plVar5);
          if (cVar1 == '\0') {
            plVar5 = (longlong *)0x0;
          }
          else {
            plVar5 = (longlong *)plVar5[0x18];
          }
          if ((plVar5 != (longlong *)0x0) &&
             (cVar1 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar1 != '\0')) {
            _DAT_142efd540 = 0;
            FUN_140160fc0((short)plVar5[1],0x2e,plVar5,0,0xffffffff);
          }
        }
      }
      uVar4 = FUN_14000f0b0();
      FUN_14000f150(uVar4);
      *(undefined4 *)(param_1 + 0x488) = 0;
    }
    else {
      lStack_40 = param_1;
      if (iVar2 == 1) {
        puStack_48 = &UNK_1426cef10;
        ppuStack_10 = &puStack_48;
        uVar4 = FUN_14000f0b0();
        FUN_1400e3730(uVar4,&UNK_14209ffa0);
        FUN_141be4fd0(param_1);
        *(undefined4 *)(param_1 + 0x488) = 2;
      }
      else if (iVar2 != 0) {
        if (((*(byte *)(_DAT_142e98bc8 + 0x1ed318) & 1) == 0) && (*(int *)(param_1 + 0x480) == 0)) {
          plVar5 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
          if (((plVar5 != (longlong *)0x0) &&
              (cVar1 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar1 != '\0')) &&
             (cVar1 = FUN_14009f020(plVar5), cVar1 == '\0')) {
            if (_DAT_142efd4e4 != 0) {
              iVar2 = _DAT_142efd4e0 + 199;
              if (-1 < _DAT_142efd4e0 + -1) {
                iVar2 = _DAT_142efd4e0 + -1;
              }
              if (*(int *)((longlong)iVar2 * 0x2b0 + 0x142edbdf8) != 0) {
                iVar2 = FUN_1417edad0();
                if (iVar2 != 0) {
                  _DAT_142efd538 = 1;
                }
                lVar3 = FUN_1400cfca0();
                if (*(longlong *)(lVar3 + 0x90) == 0) {
                  return;
                }
                if ((*(byte *)(*(longlong *)(lVar3 + 0x90) + 0x50) & 0x11) == 0) {
                  return;
                }
                _DAT_142efd538 = 1;
                return;
              }
            }
            _DAT_142efd538 = 0;
          }
          _DAT_142efd53c = 1;
          iVar2 = FUN_141bcfad0(param_1);
          if (iVar2 == 0) {
            return;
          }
        }
        else {
          *(uint *)(_DAT_142e98bc8 + 0x1ed318) = *(uint *)(_DAT_142e98bc8 + 0x1ed318) & 0xfffffffe;
        }
        _DAT_142efd53c = 0;
        puStack_48 = &UNK_1426cee68;
        ppuStack_10 = &puStack_48;
        uVar4 = FUN_14000f0b0();
        FUN_140683bd0(uVar4);
      }
    }
  }
  return;
}

