
void f_150EFF0(undefined8 param_1,uint param_2,longlong *param_3)

{
  int iVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  longlong lVar5;
  byte bVar6;
  longlong unaff_RBP;
  uint unaff_ESI;
  undefined8 *puVar7;
  uint uVar8;
  longlong *unaff_R15;
  
  do {
    param_3[-1] = unaff_RBP + -0x39 + (longlong)(int)param_2 * 8;
    *param_3 = unaff_RBP + -0x39 + (longlong)(int)(param_2 + 1) * 8;
    param_3[1] = unaff_RBP + -0x39 + (longlong)(int)(param_2 + 2) * 8;
    param_3[2] = unaff_RBP + -0x39 + (longlong)(int)(param_2 + 3) * 8;
    iVar1 = param_2 + 4;
    param_2 = param_2 + 5;
    param_3[3] = unaff_RBP + -0x39 + (longlong)iVar1 * 8;
    param_3 = param_3 + 5;
    uVar8 = unaff_ESI;
  } while (param_2 < 5);
  do {
    lVar5 = 4;
    if ((longlong)(int)uVar8 < 4) {
      do {
        lVar2 = *(longlong *)(unaff_RBP + -0x19 + lVar5 * 8);
        lVar3 = *(longlong *)(unaff_RBP + -0x11 + lVar5 * 8);
        if (*(int *)(lVar2 + 4) < *(int *)(lVar3 + 4)) {
          *(longlong *)(unaff_RBP + -0x11 + lVar5 * 8) = lVar2;
          *(longlong *)(unaff_RBP + -0x19 + lVar5 * 8) = lVar3;
        }
        lVar5 = lVar5 + -1;
      } while ((int)uVar8 < lVar5);
    }
    uVar8 = uVar8 + 1;
  } while (uVar8 < 4);
  puVar7 = (undefined8 *)(unaff_RBP + -0x11);
  while( true ) {
    bVar6 = 0;
    cVar4 = *(char *)*puVar7;
    if (cVar4 == '\x01') {
      bVar6 = 1;
    }
    else if (cVar4 == '\x02') {
      bVar6 = 2;
    }
    else if (cVar4 == '\x03') {
      bVar6 = 3;
    }
    else if (cVar4 == '\x04') {
      bVar6 = 4;
    }
    else if (cVar4 == '\x05') {
      bVar6 = 5;
    }
    cVar4 = (**(code **)(*unaff_R15 + 0x48))();
    if (cVar4 == '\0') break;
    if (bVar6 == 0) {
      bVar6 = 0;
    }
    else {
      bVar6 = *(byte *)((ulonglong)bVar6 + 0xa9 + (longlong)unaff_R15);
    }
    lVar5 = FUN_140685840();
    uVar8 = *(uint *)(lVar5 + 0x2c9c);
    lVar5 = FUN_140685840();
    if (((int)(uint)bVar6 < (int)uVar8) ||
       ((bVar6 != uVar8 && ((int)(uint)bVar6 < *(int *)(lVar5 + 0x2c98))))) break;
    unaff_ESI = unaff_ESI + 1;
    puVar7 = puVar7 + 1;
    if (4 < unaff_ESI) break;
  }
  FUN_1412286e0(*(ulonglong *)(unaff_RBP + 0x17) ^ (ulonglong)&stack0x00000000);
  return;
}

