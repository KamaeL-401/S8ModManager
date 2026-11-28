
undefined8 FUN_141bd1ea0(longlong param_1)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = "UserPersonalPhaseGameState";
  do {
    cVar1 = *pcVar2;
    pcVar2[param_1 + -0x14209fe8f] = cVar1;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  FUN_140168a00(*(longlong *)(*(longlong *)(param_1 + 0x478) + 0x138) + 0x10,0);
  return 1;
}

