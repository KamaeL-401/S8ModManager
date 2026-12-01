
undefined8 f_transport_48BC(longlong param_1,longlong param_2,longlong *param_3,longlong *param_4)

{
  ushort uVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  ulonglong uVar5;
  int iVar6;
  uint uVar7;
  
  if ((((((*(uint *)(param_1 + 0x11b8) & 0x1000000) != 0) && (param_3 != (longlong *)0x0)) &&
       (*param_3 == param_2 + 0x2689638)) &&
      (((byte)((char)param_3[1] - 1U) < 0x33 && (param_4 != (longlong *)0x0)))) &&
     ((*param_4 == param_2 + 0x2688548 && (*(ushort *)(param_4 + 1) < 0x1451)))) {
    uVar1 = *(ushort *)(param_4 + 1);
    lVar2 = *(longlong *)(param_2 + 0x2e98bc8);
    uVar5 = (ulonglong)(((uint)uVar1 + (uint)uVar1 * 2) * 0x20);
    if (lVar2 == 0) {
      iVar6 = 0;
    }
    else {
      iVar6 = (uint)*(byte *)(lVar2 + 0x72d2) +
              ((uint)*(ushort *)(lVar2 + 0x72d0) + (uint)*(ushort *)(lVar2 + 0x72d0) * 2) * 4;
    }
    if (((*(int *)(uVar5 + 0x140000 + param_1) == 0x19e) &&
        (*(int *)(uVar5 + 0x140004 + param_1) == 2)) &&
       ((*(longlong **)(uVar5 + 0x140008 + param_1) == param_4 &&
        (*(longlong **)(uVar5 + 0x140010 + param_1) == param_3)))) {
      lVar3 = param_3[0x12];
      if (lVar3 == 0) {
        lVar4 = 0;
      }
      else {
        lVar4 = *(longlong *)(lVar3 + 0x10);
      }
      if (*(longlong *)(uVar5 + 0x140018 + param_1) == lVar4) {
        if (lVar3 == 0) {
          lVar4 = 0;
        }
        else {
          lVar4 = *(longlong *)(lVar3 + 0x10);
        }
        if (((((param_4[3] == lVar4) && (*(longlong *)(uVar5 + 0x140020 + param_1) == lVar3)) &&
             (*(longlong *)(uVar5 + 0x140028 + param_1) == lVar2)) &&
            ((*(int *)(uVar5 + 0x140030 + param_1) == *(int *)(param_1 + 0x1450) &&
             (uVar7 = iVar6 - *(int *)(uVar5 + 0x140034 + param_1), uVar7 < 7)))) &&
           ((longlong *)param_4[4] != param_3)) {
          iVar6 = *(int *)(uVar5 + 0x140038 + param_1);
          if (((iVar6 - 4U & 0xfffffffc) == 0) && (iVar6 != 5)) {
            func_0x0001800f194c(param_1,param_2,param_3,(longlong *)param_4[4],0x45,0xb,0,uVar1,2,
                                uVar7,6 - uVar7);
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

