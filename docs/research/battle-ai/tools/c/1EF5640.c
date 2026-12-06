
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ef5640(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  int *piVar3;
  longlong lVar4;
  longlong lVar5;
  
  puVar1 = *(undefined8 **)(param_1 + 8);
  puVar2 = (undefined8 *)*puVar1;
  lVar5 = _DAT_142ea6838;
  do {
    if (puVar2 == puVar1) {
      return;
    }
    lVar4 = 0;
    if (0 < (longlong)*(int *)(lVar5 + 0x30)) {
      piVar3 = (int *)0x1434f7330;
      do {
        if (*piVar3 == *(int *)(puVar2 + 2)) {
          if ((piVar3[0x5e] == 0) && ((piVar3[10] != 0 || (piVar3[0x62] != 0)))) goto LAB_141ef56c4;
          break;
        }
        lVar4 = lVar4 + 1;
        piVar3 = piVar3 + 100;
      } while (lVar4 < *(int *)(lVar5 + 0x30));
    }
    FUN_141ef4d40(lVar5,*(int *)(puVar2 + 2),0);
    lVar5 = _DAT_142ea6838;
LAB_141ef56c4:
    puVar2 = (undefined8 *)*puVar2;
  } while( true );
}

