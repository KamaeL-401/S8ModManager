
int FUN_141695760(longlong param_1)

{
  int iVar1;
  float fVar2;
  
  iVar1 = *(int *)(param_1 + 0x1a4);
  if (*(int *)(param_1 + 0x1ac) != iVar1) {
    fVar2 = (float)FUN_141254810((float)*(int *)(param_1 + 0x1ac) / (float)*(int *)(param_1 + 0x1b0)
                                );
    iVar1 = (int)((float)*(int *)(param_1 + 0x1b0) * fVar2);
  }
  return iVar1;
}

