
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141619960(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  longlong lVar5;
  undefined8 uVar6;
  
  if (((*(int *)(param_1 + 0x478) - 6U & 0xfffffff7) != 0) ||
     (cVar2 = FUN_141ef5420(param_1 + 0x498), cVar2 != '\0')) {
    if (*(int *)(param_1 + 0x490) == 0) {
      if (*(int *)(param_1 + 0x494) == 1) {
        iVar3 = *(int *)(*(longlong *)(param_1 + 0x488) + 0x200);
        if ((iVar3 - 6U & 0xfffffff7) == 0) {
          FUN_141685f20(*(undefined8 *)(*(longlong *)(param_1 + 0x488) + 0x240),iVar3 == 0xe);
        }
        plVar1 = _DAT_142e9a748;
        lVar5 = _DAT_142e99c98;
        piVar4 = *(int **)(_DAT_1435100b8 + 0x80);
        uVar6 = *(undefined8 *)(_DAT_142e99c98 + 400);
        do {
          if (piVar4 == *(int **)(_DAT_1435100b8 + 0x88)) {
LAB_141619a62:
            (**(code **)(**(longlong **)(param_1 + 0x488) + 0x290))
                      (*(longlong **)(param_1 + 0x488),1);
            *(undefined4 *)(param_1 + 0x490) = 1;
            EnterCriticalSection(0x142c7c4a0);
            _DAT_142c7c488 = _DAT_142c7c488 + 1;
            _DAT_142c7c4c8 = 0;
            if (-1 < _DAT_142c7c488) {
              _DAT_142c7c4c8 = 10;
            }
            LeaveCriticalSection(0x142c7c4a0);
            _DAT_142c7c4d4 = 1;
            _DAT_142c7c4d8 = 1;
            return;
          }
          if (*piVar4 == 0x1a42ef8) {
            if (piVar4 != *(int **)(_DAT_1435100b8 + 0x88)) {
              iVar3 = piVar4[1];
              *(int *)(_DAT_1435100b8 + 0x98) = iVar3;
              *(int *)(*(longlong *)(lVar5 + 400) + 0x2f8) = iVar3;
              lVar5 = *plVar1;
              if (((lVar5 != 0) && (lVar5 = *(longlong *)(lVar5 + 0x20), lVar5 != 0)) &&
                 (plVar1[1] != 0)) {
                FUN_140b80410(lVar5,0,uVar6);
              }
            }
            goto LAB_141619a62;
          }
          piVar4 = piVar4 + 2;
        } while( true );
      }
    }
    else if (*(int *)(param_1 + 0x490) == 1) {
      if (((*(int *)(*(longlong *)(param_1 + 0x488) + 0x250) != 0) &&
          (lVar5 = FUN_140172990(), *(int *)(lVar5 + 0x24) != 0)) &&
         (lVar5 = FUN_140172990(), *(int *)(lVar5 + 0x10) == 3)) {
        lVar5 = FUN_140172990();
        *(undefined4 *)(lVar5 + 0x28) = 1;
        uVar6 = FUN_14171cec0(&DAT_142c64650,0x3aa43);
        iVar3 = FUN_140016710(uVar6,0x4d0,0x4ac,0,0x7fffffff,0);
        lVar5 = FUN_140172990();
        *(undefined4 *)(lVar5 + 0x28) = 0;
        *(uint *)(*(longlong *)(param_1 + 0x488) + 0x254) = (uint)(iVar3 != 0);
      }
      lVar5 = FUN_140172990();
      if ((*(int *)(lVar5 + 0x10) == 3) &&
         ((lVar5 = FUN_14000f740(), *(int *)(lVar5 + 8) == 4 ||
          (lVar5 = FUN_14000f740(), *(uint *)(lVar5 + 8) < 2)))) {
        uVar6 = FUN_14000f740();
        FUN_141d16d20(uVar6);
      }
    }
  }
  return;
}

