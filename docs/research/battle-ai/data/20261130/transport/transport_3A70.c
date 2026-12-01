
undefined8 f_transport_3A70(longlong param_1,longlong param_2,longlong *param_3,int param_4)

{
  int iVar1;
  longlong lVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar13;
  undefined1 *puVar12;
  undefined4 *in_stack_ffffffffffffff80;
  undefined4 uStack_48;
  undefined1 auStack_44 [4];
  longlong lStack_40;
  
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  if (param_3 == (longlong *)0x0) {
    return 0;
  }
  if (*param_3 != param_2 + 0x2688548) {
    return 0;
  }
  if (0x1450 < *(ushort *)(param_3 + 1)) {
    return 0;
  }
  lVar6 = (ulonglong)*(ushort *)(param_3 + 1) * 0x60;
  piVar11 = (int *)(param_1 + 0x140000 + lVar6);
  if (piVar11 == (int *)0x0) {
    return 0;
  }
  if (*piVar11 != 0x19e) {
    return 0;
  }
  if (*(int *)(param_1 + 0x140038 + lVar6) != 0) {
    return 0;
  }
  cVar3 = func_0x0001800f3dc0(param_1,param_2,piVar11,param_3);
  if (cVar3 == '\0') goto LAB_1800f3d95;
  lVar7 = *(longlong *)(param_2 + 0x2e98bc8);
  if (lVar7 == 0) {
    iVar10 = 0;
  }
  else {
    iVar10 = (uint)*(byte *)(lVar7 + 0x72d2) +
             ((uint)*(ushort *)(lVar7 + 0x72d0) + (uint)*(ushort *)(lVar7 + 0x72d0) * 2) * 4;
  }
  iVar1 = *(int *)(param_1 + 0x140004 + lVar6);
  if (param_3[2] == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = (uint)*(byte *)(param_3[2] + 8);
  }
  if (2 < iVar1 - 1U) goto LAB_1800f3d95;
  uVar4 = 0x4000000;
  if (iVar1 == 2) {
    uVar4 = 0x1000000;
  }
  if (iVar1 == 1) {
    uVar4 = 0x800000;
  }
  if (((*(uint *)(param_1 + 0x11b8) & uVar4) == 0) ||
     (iVar9 = iVar10 - *(int *)(param_1 + 0x140034 + lVar6), 3 < iVar9)) goto LAB_1800f3d95;
  lVar2 = param_3[4];
  iVar5 = iVar9;
  cVar3 = func_0x0001800f40d8(param_2,lVar2);
  if ((cVar3 != '\0') ||
     ((((*(char *)(lVar2 + 0x105) != '\0' || (*(char *)(lVar2 + 0xe9) != '\0')) ||
       (lVar2 == *(longlong *)(lVar7 + 0x1edf08))) || (lVar2 == *(longlong *)(lVar7 + 0x1edfb0)))))
  goto LAB_1800f3d95;
  if (iVar1 == 1) {
    if (uVar8 != *(uint *)(param_1 + 0x14003c + lVar6)) goto LAB_1800f3d95;
    if (uVar8 != 4) {
      if (uVar8 != 7) goto LAB_1800f3d95;
      goto LAB_1800f3c1d;
    }
  }
  else {
LAB_1800f3c1d:
    if ((iVar1 - 2U < 2) && (((uVar8 - 4 & 0xfffffffc) != 0 || (uVar8 == 5)))) goto LAB_1800f3d95;
    if (iVar1 != 1) {
      if (iVar1 != 3) {
        iVar9 = iVar5;
        if (1 < *(int *)(lVar2 + 0x290) - 1U) goto LAB_1800f3d95;
        goto LAB_1800f3c8e;
      }
      in_stack_ffffffffffffff80 = &uStack_48;
      puVar12 = auStack_44;
      lStack_40 = 0;
      uStack_48 = 0;
      cVar3 = func_0x0001800f5e44(param_1,param_2,lVar2,&lStack_40,puVar12,in_stack_ffffffffffffff80
                                  ,6);
      uVar13 = (undefined4)((ulonglong)puVar12 >> 0x20);
      if ((cVar3 != '\0') && (lStack_40 == *(longlong *)(param_1 + 0x140050 + lVar6)))
      goto LAB_1800f3c8e;
      goto LAB_1800f3d95;
    }
  }
  cVar3 = func_0x0001800f59c8(param_2);
  if ((cVar3 != '\0') &&
     ((iVar5 = f_transport_3E88(param_1,param_2,lVar2,0), iVar5 != 0 ||
      (iVar5 = func_0x0001800f509c(param_1,param_2,lVar2), iVar5 != 0)))) {
LAB_1800f3c8e:
    if ((*(int *)(param_1 + 0x140040 + lVar6) != iVar10) ||
       (*(int *)(param_1 + 0x140044 + lVar6) != param_4)) {
      *(int *)(param_1 + 0x140040 + lVar6) = iVar10;
      *(int *)(param_1 + 0x140044 + lVar6) = param_4;
      func_0x0001800f194c(param_1,param_2,lVar2,0,CONCAT44(uVar13,0x46),
                          (ulonglong)in_stack_ffffffffffffff80 & 0xffffffff00000000,1,
                          (short)param_3[1],iVar1,iVar9,param_4);
    }
    return 1;
  }
LAB_1800f3d95:
  func_0x0001800f459c(param_1,param_2);
  return 0;
}

