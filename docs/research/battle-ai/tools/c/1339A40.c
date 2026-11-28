
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141339a40(char param_1)

{
  longlong *plVar1;
  ulonglong uVar2;
  char cVar3;
  longlong *plVar4;
  
  plVar1 = (longlong *)0x0;
  plVar4 = (longlong *)(_DAT_142e98bc8 + 0x1ebde8);
  if (*(char *)(_DAT_142e98bc8 + 0x1ebdf8) == '\0') {
    plVar4 = plVar1;
  }
  if (plVar4 == (longlong *)0x0) goto LAB_141339aa1;
  if ((longlong *)plVar4[1] == (longlong *)0x0) {
LAB_141339a86:
    cVar3 = '\0';
  }
  else {
    plVar1 = (longlong *)(**(code **)(*(longlong *)plVar4[1] + 0x48))();
    if ((char)plVar1 == '\0') goto LAB_141339a86;
    plVar1 = (longlong *)plVar4[1];
    cVar3 = (char)plVar1[1];
  }
  if (cVar3 == param_1) {
                    /* WARNING: Could not recover jumptable at 0x000141339a9d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (**(code **)(*plVar4 + 0x18))(plVar4);
    return uVar2;
  }
LAB_141339aa1:
  return (ulonglong)plVar1 & 0xffffffffffffff00;
}

