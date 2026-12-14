
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc6a00(longlong param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  char cVar3;
  ushort uVar4;
  longlong lVar5;
  undefined8 uVar6;
  longlong lVar7;
  undefined1 *puVar8;
  
  uVar4 = FUN_141b45c10(*(undefined4 *)(param_1 + 4),0);
  if (((((ushort)(uVar4 - 1) < 0x1450) &&
       (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar4 * 8),
       plVar1 != (longlong *)0x0)) && (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')
      ) && (((plVar2 = (longlong *)plVar1[2], plVar2 != (longlong *)0x0 &&
             (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar3 != '\0')) &&
            (2 < (byte)((char)plVar2[1] - 0xcU))))) {
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)plVar1[1];
    _DAT_142c6719a = 0;
    lVar5 = FUN_141b45160(plVar1);
    puVar8 = (undefined1 *)0x142c65d98;
    for (lVar7 = 0x200; lVar7 != 0; lVar7 = lVar7 + -1) {
      *puVar8 = 0;
      puVar8 = puVar8 + 1;
    }
    if (lVar5 != 0) {
      FUN_140014c70();
      FUN_140014c70();
      FUN_140014510();
    }
    uVar6 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x35c42);
    FUN_14064dd30(uVar6,0,0);
  }
  return;
}

