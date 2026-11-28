
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141611040(longlong param_1,undefined1 param_2)

{
  longlong *plVar1;
  longlong lVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  
  plVar5 = (longlong *)(param_1 + 0x210);
  lVar4 = 10;
  do {
    plVar1 = (longlong *)*plVar5;
    if ((plVar1 != (longlong *)0x0) && (*(uint *)(plVar1 + 0x52) < 10)) {
      if (*(char *)((longlong)plVar1 + 0x29c) == '\0') {
LAB_1416110dc:
        if (plVar1[0x3c] != 0) {
          FUN_141603560(plVar1[0x3c],param_2);
          lVar2 = plVar1[0x3c];
          if ((lVar2 == 0) ||
             (((*(int *)(lVar2 + 0x1a0) != 3 && (*(char *)(lVar2 + 0x2b0) == '\0')) &&
              (*(int *)(lVar2 + 0x1a0) != 1)))) {
            FUN_1415ff430(plVar1);
          }
        }
      }
      else {
        lVar2 = plVar1[0x3b];
        iVar3 = FUN_141ed1040(lVar2 + 0xa8,_DAT_142115b10);
        if (iVar3 == 0) {
          iVar3 = FUN_141ed1040(lVar2 + 0xa8,_DAT_142115b08);
          if (iVar3 == 0) {
            (**(code **)(*plVar1 + 0x238))(plVar1,1);
            *(undefined1 *)((longlong)plVar1 + 0x29c) = 0;
            goto LAB_1416110dc;
          }
        }
      }
    }
    plVar5 = plVar5 + 1;
    lVar4 = lVar4 + -1;
    if (lVar4 == 0) {
      return;
    }
  } while( true );
}

