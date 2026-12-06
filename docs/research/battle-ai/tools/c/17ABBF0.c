
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1417abbf0(ushort param_1)

{
  char cVar1;
  longlong lVar2;
  longlong *plVar3;
  code *pcVar4;
  longlong lVar5;
  char cVar6;
  ulonglong uVar7;
  undefined8 uVar8;
  
  lVar5 = _DAT_142e98bc8;
  if (499 < (ushort)(param_1 - 1)) {
    return 0;
  }
  if ((*(byte *)((ulonglong)(param_1 >> 3) + _DAT_142e98bc8 + 0x71e8) &
      '\x01' << ((byte)param_1 & 7)) == 0) {
    return 0;
  }
  if (500 < (ulonglong)param_1) {
    FUN_140584f70();
    pcVar4 = (code *)swi(3);
    uVar8 = (*pcVar4)();
    return uVar8;
  }
  lVar2 = *(longlong *)(_DAT_142e98bc8 + 0x588ef0 + (ulonglong)param_1 * 8);
  cVar1 = *(char *)(lVar2 + 0xc);
  if (cVar1 == '\x01') {
    return 1;
  }
  if (*(longlong *)(_DAT_142e98bc8 + 0xe0) == 0) {
    return 0;
  }
  plVar3 = *(longlong **)(*(longlong *)(_DAT_142e98bc8 + 0xe0) + 0x10);
  if ((plVar3 == (longlong *)0x0) || (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 == '\0'))
  {
    uVar7 = 0;
  }
  else {
    uVar7 = (ulonglong)*(byte *)(plVar3 + 1);
    if (8 < *(byte *)(plVar3 + 1)) {
      cVar6 = '\x02';
      goto LAB_1417abca6;
    }
  }
  cVar6 = (&UNK_14268d438)[uVar7];
LAB_1417abca6:
  if ((cVar1 != cVar6) &&
     ((*(char *)(lVar2 + 0xc) != *(char *)(lVar5 + 0x5c48) ||
      ((*(char *)(lVar2 + 0xd) - 1U & 0xfd) != 0)))) {
    return 0;
  }
  return 1;
}

