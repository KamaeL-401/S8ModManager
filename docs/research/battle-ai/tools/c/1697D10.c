
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141697d10(longlong param_1,undefined4 param_2)

{
  uint uVar1;
  longlong *plVar2;
  char cVar3;
  uint uVar4;
  longlong lVar5;
  int aiStackX_18 [4];
  
  cVar3 = FUN_1416989b0();
  if (cVar3 == '\0') {
    lVar5 = 0;
    aiStackX_18[0] = 0;
    while (*(int *)(param_1 + 0x1c0 + lVar5 * 4) == aiStackX_18[lVar5]) {
      lVar5 = lVar5 + -1;
      if (lVar5 < 0) {
        return;
      }
    }
    FUN_14000efd0(param_1,0xbbb);
    FUN_14000efd0(param_1,0xbbd);
    FUN_141678b80(param_1,1);
    if ((_DAT_14350a4c0 != 0) && ((*(byte *)(param_1 + 0x1c0) & 2) != 0)) {
      FUN_1416913e0(_DAT_14350a4c0,param_2);
    }
    if ((*(longlong *)(param_1 + 0x1a8) != 0) && ((*(byte *)(param_1 + 0x1c0) & 0x10) != 0)) {
      FUN_14162c6f0();
    }
    lVar5 = *(longlong *)(param_1 + 0x1a0);
    if (((lVar5 != 0) && ((*(byte *)(param_1 + 0x1c0) & 0x80) != 0)) &&
       (*(longlong *)(lVar5 + 0x1a0) != 0)) {
      FUN_14165d3d0(*(longlong *)(lVar5 + 0x1a0));
      lVar5 = *(longlong *)(param_1 + 0x1a0);
    }
    if (lVar5 != 0) {
      if (((*(uint *)(param_1 + 0x1c0) & 0x400) != 0) && (*(longlong *)(lVar5 + 0x1b0) != 0)) {
        FUN_14168ae60(*(longlong *)(lVar5 + 0x1b0));
        lVar5 = *(longlong *)(param_1 + 0x1a0);
      }
      if ((lVar5 != 0) && ((*(uint *)(param_1 + 0x1c0) & 0x2000) != 0)) {
        FUN_14165cd00();
      }
    }
    if ((*(longlong *)(param_1 + 0x1b0) != 0) && (*(longlong *)(param_1 + 0x1b8) != 0)) {
      FUN_141663f90();
      if ((*(uint *)(param_1 + 0x1c0) & 0x100000) != 0) {
        FUN_1416640b0(*(undefined8 *)(param_1 + 0x1b0),6);
      }
    }
    *(undefined4 *)(param_1 + 0x1c8) = 3;
    plVar2 = _DAT_143510578;
    if (*(char *)(param_1 + 0x1cc) != '\0') {
      cVar3 = *(char *)(param_1 + 0x1cd);
      lVar5 = _DAT_143510578[1];
      if ((*_DAT_143510578 != lVar5) && ((char)_DAT_143510578[3] == '\0')) {
        *(undefined1 *)((longlong)_DAT_143510578 + 0x19) = 1;
        plVar2[1] = lVar5 + -0x10;
        if (*plVar2 != lVar5 + -0x10) {
          if (cVar3 != '\0') {
            FUN_141697f90(*(longlong *)(lVar5 + -0x20),
                          *(undefined4 *)(*(longlong *)(lVar5 + -0x20) + 0x1c4));
            *(undefined1 *)((longlong)plVar2 + 0x19) = 0;
            return;
          }
          uVar1 = *(uint *)(lVar5 + -0x18);
          *(uint *)(*(longlong *)(lVar5 + -0x20) + 0x1c0) =
               *(uint *)(*(longlong *)(lVar5 + -0x20) + 0x1c0) & 0xfffffffe;
          *(uint *)(*(longlong *)(plVar2[1] + -0x10) + 0x1c0) =
               *(uint *)(*(longlong *)(plVar2[1] + -0x10) + 0x1c0) & 0xfffffffb;
          FUN_141697f90(*(longlong *)(plVar2[1] + -0x10),
                        *(undefined4 *)(*(longlong *)(plVar2[1] + -0x10) + 0x1c4),0);
          uVar4 = *(uint *)(*(longlong *)(plVar2[1] + -0x10) + 0x1c0);
          if ((uVar1 & 1) == 0) {
            uVar4 = uVar4 & 0xfffffffe;
          }
          else {
            uVar4 = uVar4 | 1;
          }
          *(uint *)(*(longlong *)(plVar2[1] + -0x10) + 0x1c0) = uVar4;
          uVar4 = *(uint *)(*(longlong *)(plVar2[1] + -0x10) + 0x1c0);
          if ((uVar1 & 4) == 0) {
            uVar4 = uVar4 & 0xfffffffb;
          }
          else {
            uVar4 = uVar4 | 4;
          }
          *(uint *)(*(longlong *)(plVar2[1] + -0x10) + 0x1c0) = uVar4;
        }
        *(undefined1 *)((longlong)plVar2 + 0x19) = 0;
      }
    }
  }
  return;
}

