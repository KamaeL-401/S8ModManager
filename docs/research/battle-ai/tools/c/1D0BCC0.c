
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141d0bcc0(longlong param_1,char param_2)

{
  uint *puVar1;
  char *pcVar2;
  longlong lVar3;
  char cVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong *plVar7;
  longlong lVar8;
  longlong lVar9;
  bool bVar10;
  
  if (param_2 != '\0') {
    plVar7 = *(longlong **)(param_1 + 0x10);
    if (plVar7 != (longlong *)0x0) {
      (**(code **)(*plVar7 + 0x108))(plVar7,1);
      lVar8 = _DAT_142e98bc8;
      if ((*(char *)(_DAT_142e98bc8 + 0x7281) == '\0') ||
         (pcVar2 = (char *)(_DAT_142e98bc8 + 0x7280), *(undefined1 *)(_DAT_142e98bc8 + 0x7281) = 1,
         *pcVar2 == '\0')) {
        plVar7 = *(longlong **)(param_1 + 0x10);
        (**(code **)(*plVar7 + 0x108))(plVar7,1);
        FUN_141ed4880(plVar7 + 0x15,_DAT_142117370,0,_DAT_142756574);
        *(undefined2 *)((longlong)plVar7 + 0x224) = 0x101;
        lVar8 = 2;
        *(undefined1 *)((longlong)plVar7 + 0x227) = 0;
        plVar7 = plVar7 + 0x34;
        do {
          plVar5 = (longlong *)(*plVar7 + 0x1d8);
          lVar9 = 0;
          if (plVar5 <= (longlong *)(*plVar7 + 0x210U)) {
            do {
              lVar6 = *plVar5;
              plVar5 = plVar5 + 1;
              lVar9 = lVar9 + 1;
              *(uint *)(lVar6 + 0x40) = *(uint *)(lVar6 + 0x40) | 8;
            } while (lVar9 != 7);
          }
          plVar7 = plVar7 + 1;
          lVar8 = lVar8 + -1;
        } while (lVar8 != 0);
      }
      else {
        *(undefined1 *)(lVar8 + 0x7280) = 0;
        lVar8 = *(longlong *)(param_1 + 0x10);
        if (lVar8 != 0) {
          if ((((*(int *)(lVar8 + 0x218) == 1) && (*(char *)(lVar8 + 0x225) == '\0')) &&
              (*(char *)(lVar8 + 0x227) == '\0')) && (*(int *)(lVar8 + 0x220) == 0)) {
            plVar7 = *(longlong **)(lVar8 + 0x1a0 + (longlong)*(int *)(lVar8 + 0x21c) * 8);
            if (plVar7 != (longlong *)0x0) {
              FUN_14167dff0(plVar7);
              cVar4 = (**(code **)(*plVar7 + 0x270))(plVar7);
              if (cVar4 != '\0') {
                (**(code **)(*plVar7 + 0x240))(plVar7);
              }
            }
            plVar7 = *(longlong **)(lVar8 + 0x208);
            if (plVar7 != (longlong *)0x0) {
              (**(code **)(*plVar7 + 0x240))(plVar7,_DAT_142c0a268);
              (**(code **)(**(longlong **)(lVar8 + 0x208) + 0x108))(*(longlong **)(lVar8 + 0x208),0)
              ;
            }
            plVar7 = (longlong *)(lVar8 + 0x1a0);
            lVar9 = 2;
            do {
              plVar5 = (longlong *)(*plVar7 + 0x1d8);
              lVar6 = 0;
              if (plVar5 <= (longlong *)(*plVar7 + 0x210U)) {
                do {
                  lVar3 = *plVar5;
                  plVar5 = plVar5 + 1;
                  lVar6 = lVar6 + 1;
                  *(uint *)(lVar3 + 0x40) = *(uint *)(lVar3 + 0x40) | 8;
                } while (lVar6 != 7);
              }
              plVar7 = plVar7 + 1;
              lVar9 = lVar9 + -1;
            } while (lVar9 != 0);
            if (*(longlong *)(lVar8 + 0x1b0) != 0) {
              FUN_141ede800();
              FUN_141ed4880(*(longlong *)(lVar8 + 0x1b0) + 0xa8,_UNK_142117368,0,_DAT_142756574);
            }
            lVar9 = *(longlong *)(lVar8 + 0x1c0);
            plVar7 = *(longlong **)(lVar9 + 0x1a0);
            bVar10 = *(char *)(_DAT_142e98bc8 + 0x7280) == '\0';
            if (bVar10) {
              (**(code **)(*plVar7 + 0x2e8))(plVar7,0);
            }
            else {
              (**(code **)(*plVar7 + 0x2e8))(plVar7,1);
            }
            plVar7 = *(longlong **)(lVar9 + 0x1a8);
            (**(code **)(*plVar7 + 0x2e8))(plVar7,bVar10);
            lVar9 = *(longlong *)(lVar8 + 0x1c0);
            puVar1 = (uint *)(*(longlong *)(lVar9 + 0x1a0) + 0x40);
            *puVar1 = *puVar1 | 8;
            puVar1 = (uint *)(*(longlong *)(lVar9 + 0x1a8) + 0x40);
            *puVar1 = *puVar1 | 8;
            *(undefined4 *)(lVar8 + 0x220) = 1;
          }
          return;
        }
      }
    }
    return;
  }
  lVar8 = *(longlong *)(param_1 + 0x10);
  if (lVar8 != 0) {
    FUN_141ed4880(lVar8 + 0xa8,_DAT_142117380,0,_DAT_142756574);
    *(undefined2 *)(lVar8 + 0x226) = 0x100;
    plVar7 = *(longlong **)(lVar8 + 0x1a0 + (longlong)*(int *)(lVar8 + 0x21c) * 8);
    if (plVar7 != (longlong *)0x0) {
      FUN_14167dff0(plVar7);
      cVar4 = (**(code **)(*plVar7 + 0x270))(plVar7);
      if (cVar4 != '\0') {
        (**(code **)(*plVar7 + 0x240))(plVar7);
      }
    }
    if (*(longlong *)(lVar8 + 0x1c0) != 0) {
      FUN_1416366f0(*(longlong *)(lVar8 + 0x1c0),0);
    }
    plVar7 = *(longlong **)(lVar8 + 0x208);
    if (plVar7 != (longlong *)0x0) {
      (**(code **)(*plVar7 + 0x240))(plVar7,_DAT_142c0a268);
                    /* WARNING: Could not recover jumptable at 0x000141d0bd90. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(**(longlong **)(lVar8 + 0x208) + 0x108))(*(longlong **)(lVar8 + 0x208),0);
      return;
    }
  }
  return;
}

