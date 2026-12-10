
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ee42b0(undefined4 *param_1)

{
  undefined8 uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  longlong lVar5;
  longlong lVar6;
  longlong *plVar7;
  bool bVar8;
  
  uVar1 = *(undefined8 *)(_DAT_142e99c98 + 400);
  lVar5 = FUN_14076bdd0(param_1,uVar1,0xe17f5c21);
  if (lVar5 != 0) {
    lVar6 = *(longlong *)(lVar5 + 0x20);
    if (lVar6 != 0) {
      if (*(longlong *)(lVar6 + 0x6ab8) != 0) {
        FUN_14012c590(*(longlong *)(lVar6 + 0x6ab8),0,uVar1);
      }
      *(undefined8 *)(lVar6 + 0x6ab8) = 0;
    }
    FUN_14012c590(lVar5,0,uVar1);
  }
  lVar5 = _DAT_142e99c98;
  plVar7 = (longlong *)0x142ea6828;
  *param_1 = 0;
  lVar6 = 2;
  *(undefined8 *)(param_1 + 4) = 0;
  *(undefined4 *)(lVar5 + 0x198) = 0;
  do {
    lVar5 = *plVar7;
    if (lVar5 != 0) {
      puVar2 = *(uint **)(lVar5 + 0x40);
      if (puVar2 == (uint *)0x0) {
LAB_141ee43a9:
        FUN_14012c4b0(lVar5,0,uVar1);
      }
      else if ((*(int **)(puVar2 + 8) == (int *)0x0) || (-1 < **(int **)(puVar2 + 8))) {
        lVar5 = *(longlong *)(puVar2 + 2);
        if (lVar5 != 0) goto LAB_141ee43a9;
      }
      else {
        FUN_1401742a0(puVar2);
        if (*(longlong *)(puVar2 + 2) != 0) {
          FUN_14012c4b0(*(longlong *)(puVar2 + 2),0,uVar1);
        }
        LOCK();
        uVar3 = *puVar2;
        if (uVar3 == 0) {
          *puVar2 = 0;
          uVar3 = 0;
        }
        UNLOCK();
        do {
          LOCK();
          uVar4 = *puVar2;
          bVar8 = uVar3 == uVar4;
          if (bVar8) {
            *puVar2 = uVar3 & 0x7fffffff;
            uVar4 = uVar3;
          }
          UNLOCK();
          uVar3 = uVar4;
        } while (!bVar8);
      }
      *plVar7 = 0;
    }
    plVar7 = plVar7 + 1;
    lVar6 = lVar6 + -1;
    if (lVar6 == 0) {
      return;
    }
  } while( true );
}

