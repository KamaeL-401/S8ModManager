
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140848a40(longlong param_1,longlong param_2)

{
  uint uVar1;
  ulonglong *puVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  undefined1 auStack_58 [32];
  undefined8 *puStack_38;
  undefined8 uStack_28;
  undefined8 uStack_20;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_58;
  FUN_140868230();
  puVar2 = *(ulonglong **)(param_2 + 0x30);
  uStack_28 = 0;
  uStack_20 = 0;
  puStack_38 = &uStack_28;
  FUN_140518b70(puVar2,*(undefined4 *)(param_1 + 0x2e8));
  if (*(char *)(param_1 + 0x30a) != '\0') {
    uStack_28 = 0;
    uStack_20 = 0;
    puStack_38 = &uStack_28;
    FUN_140518b70(puVar2,*(int *)(param_1 + 0x2e8) + 10);
  }
  if (1 < *(int *)(param_1 + 0x30c)) {
    uStack_28 = 0;
    uStack_20 = 0;
    puStack_38 = &uStack_28;
    FUN_140518b70(puVar2,*(int *)(param_1 + 0x2e8) + 0xb);
  }
  iVar5 = *(int *)(param_1 + 0x2e8);
  uVar1 = iVar5 + 4;
  if (((int)puVar2[(ulonglong)uVar1 * 0x10 + 0x1a] != 0) ||
     (*(short *)((longlong)puVar2 + (ulonglong)uVar1 * 0x80 + 0x82) != 1)) {
    *puVar2 = *puVar2 | 1L << ((ulonglong)uVar1 & 0x3f);
    *(undefined4 *)(puVar2 + (ulonglong)uVar1 * 0x10 + 0x1a) = 0;
    *(undefined2 *)((longlong)puVar2 + (ulonglong)uVar1 * 0x80 + 0x82) = 1;
    iVar5 = *(int *)(param_1 + 0x2e8);
  }
  uVar1 = iVar5 + 5;
  if (((int)puVar2[(ulonglong)uVar1 * 0x10 + 0x1a] != 1) ||
     (*(short *)((longlong)puVar2 + (ulonglong)uVar1 * 0x80 + 0x82) != 1)) {
    *puVar2 = *puVar2 | 1L << ((ulonglong)uVar1 & 0x3f);
    *(undefined4 *)(puVar2 + (ulonglong)uVar1 * 0x10 + 0x1a) = 1;
    *(undefined2 *)((longlong)puVar2 + (ulonglong)uVar1 * 0x80 + 0x82) = 1;
    iVar5 = *(int *)(param_1 + 0x2e8);
  }
  cVar4 = FUN_1407b3200(puVar2,iVar5 + 1,param_1 + 0x120,0x40);
  if (((cVar4 == '\0') ||
      (cVar4 = FUN_1407b3200(puVar2,*(int *)(param_1 + 0x2e8) + 2,param_1 + 0x110,0x10),
      cVar4 == '\0')) ||
     (cVar4 = FUN_1407b3200(puVar2,*(int *)(param_1 + 0x2e8) + 3,param_1 + 0x160,0x80),
     cVar4 == '\0')) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  if (*(char *)(param_1 + 0x308) != '\0') {
    if ((bVar3) &&
       (cVar4 = FUN_1407b3200(puVar2,*(int *)(param_1 + 0x2e8) + 6,param_1 + 0x1e0,0x40),
       cVar4 != '\0')) {
      bVar3 = true;
    }
    else {
      bVar3 = false;
    }
  }
  if (((*(char *)(param_1 + 0x309) != '\0') && (bVar3)) &&
     ((cVar4 = FUN_1407b3200(puVar2,*(int *)(param_1 + 0x2e8) + 7,param_1 + 0x220,0x40),
      cVar4 != '\0' &&
      (cVar4 = FUN_1407b3200(puVar2,*(int *)(param_1 + 0x2e8) + 8,param_1 + 0x260), cVar4 != '\0')))
     ) {
    FUN_1407b3200(puVar2,*(int *)(param_1 + 0x2e8) + 9,param_1 + 0x2a0);
  }
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_58);
  return;
}

