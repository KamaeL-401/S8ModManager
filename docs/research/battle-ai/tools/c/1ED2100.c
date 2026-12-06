
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
FUN_141ed2100(longlong param_1,int param_2,char *param_3,longlong param_4,undefined1 param_5)

{
  char cVar1;
  char cVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  char *pcVar5;
  int *piVar6;
  int *piVar7;
  longlong lVar8;
  undefined8 *puVar9;
  int *piStackX_8;
  undefined4 auStack_28 [2];
  undefined8 uStack_20;
  
  piVar7 = (int *)0x0;
  puVar9 = *(undefined8 **)(param_1 + 0xf8);
  do {
    if (puVar9 == *(undefined8 **)(param_1 + 0x100)) {
      lVar8 = FUN_140014ed0();
      auStack_28[0] = 0x37;
      uStack_20 = 0;
      piVar6 = (int *)(**(code **)(**(longlong **)(lVar8 + 0x28) + 0x28))
                                (*(longlong **)(lVar8 + 0x28),0x18,auStack_28);
      if (piVar6 != (int *)0x0) {
        piVar6[1] = 0;
        piVar7 = piVar6;
      }
      uVar3 = _DAT_142ea6838;
      *piVar7 = param_2;
      *(char **)(piVar7 + 2) = param_3;
      *(longlong *)(piVar7 + 4) = param_4;
      piStackX_8 = piVar7;
      uVar4 = FUN_141ef4d40(uVar3,param_2,param_5);
      puVar9 = *(undefined8 **)(param_1 + 0x100);
      if (*(undefined8 **)(param_1 + 0x108) == puVar9) {
        FUN_1400978b0((undefined8 *)(param_1 + 0xf8),puVar9,&piStackX_8);
      }
      else {
        *puVar9 = piVar7;
        *(longlong *)(param_1 + 0x100) = *(longlong *)(param_1 + 0x100) + 8;
      }
      return uVar4;
    }
    piVar6 = (int *)*puVar9;
    if ((*piVar6 == param_2) &&
       (pcVar5 = *(char **)(piVar6 + 2), (pcVar5 == (char *)0x0) == (param_3 == (char *)0x0))) {
      if (pcVar5 != param_3) {
        lVar8 = (longlong)param_3 - (longlong)pcVar5;
        do {
          cVar1 = *pcVar5;
          cVar2 = pcVar5[lVar8];
          if (cVar1 != cVar2) break;
          pcVar5 = pcVar5 + 1;
        } while (cVar2 != '\0');
        if (cVar1 != cVar2) goto LAB_141ed217d;
      }
      if (*(longlong *)(piVar6 + 4) == param_4) {
        return 0;
      }
    }
LAB_141ed217d:
    puVar9 = puVar9 + 1;
  } while( true );
}

