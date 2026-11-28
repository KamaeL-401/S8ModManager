
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1417a7d30(longlong *param_1,byte param_2)

{
  longlong lVar1;
  code *pcVar2;
  byte bVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  ulonglong uVar8;
  int iVar9;
  longlong *plVar10;
  byte bVar11;
  float fVar12;
  float fVar13;
  int aiStackX_10 [2];
  int aiStackX_18 [2];
  
  plVar10 = (longlong *)0x0;
  iVar9 = 0;
  if (param_2 == 1) {
    bVar11 = 1;
  }
  else if (param_2 == 2) {
    bVar11 = 0xb;
  }
  else if (param_2 == 3) {
    bVar11 = 0x29;
  }
  else if (param_2 == 4) {
    bVar11 = 0x15;
  }
  else {
    if (param_2 != 5) {
      bVar11 = 0;
      goto LAB_1417a7da0;
    }
    bVar11 = 0x1f;
  }
  if (100 < (ulonglong)bVar11) {
    FUN_140584f70();
    pcVar2 = (code *)swi(3);
    uVar8 = (*pcVar2)();
    return uVar8;
  }
  plVar10 = *(longlong **)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar11 * 8);
LAB_1417a7da0:
  lVar1 = param_1[4];
  if ((byte)(param_2 - 1) < 5) {
    bVar3 = *(byte *)((ulonglong)param_2 + 0x303 + (longlong)param_1);
  }
  else {
    bVar3 = 0;
  }
  lVar7 = FUN_140685840();
  iVar6 = *(int *)(lVar7 + 0x3b80);
  lVar7 = FUN_140685840();
  iVar5 = iVar6 + -1 + (uint)bVar3;
  fVar13 = (float)(int)((((float)bVar3 / (float)*(int *)(lVar7 + 0x3b84)) / _DAT_1427aace8) *
                       _DAT_1427aabd8) / _DAT_1427aabd8 + (float)(iVar5 / iVar6);
  iVar6 = FUN_14175c760(param_1,(longlong)iVar5 % (longlong)iVar6 & 0xffffffff);
  if (plVar10 != (longlong *)0x0) {
    cVar4 = (**(code **)(*plVar10 + 0x48))(plVar10);
    if (cVar4 != '\0') {
      aiStackX_18[0] = 0;
      aiStackX_10[0] = 0;
      FUN_1417482c0(param_1,plVar10,aiStackX_18,aiStackX_10);
      iVar9 = (100 - aiStackX_10[0]) - aiStackX_18[0];
      if (iVar9 < 1) {
        iVar9 = 0;
      }
      iVar9 = (int)(iVar9 * (uint)*(byte *)((longlong)plVar10 + 0xe)) / 100;
    }
  }
  fVar12 = (float)(iVar6 / iVar9);
  cVar4 = (**(code **)(*param_1 + 0x48))(param_1,(longlong)iVar6 % (longlong)iVar9 & 0xffffffff);
  if (((cVar4 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) && (fVar13 <= fVar12))
  {
    fVar12 = fVar13;
  }
  iVar9 = FUN_141786280(bVar11,param_1,0);
  iVar6 = FUN_141787030(bVar11,param_1,*(undefined1 *)(lVar1 + 8));
  fVar13 = (float)FUN_141789e80(lVar1,bVar11);
  return (ulonglong)(uint)(int)((float)(int)(fVar13 * ((float)iVar6 + (float)iVar9)) * fVar12);
}

