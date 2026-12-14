
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short * FUN_141b42bd0(longlong *param_1)

{
  short sVar1;
  char cVar2;
  undefined8 uVar3;
  short *psVar4;
  short *psVar5;
  short *psVar6;
  undefined8 uVar7;
  ulonglong uVar8;
  uint uVar9;
  ulonglong uVar10;
  short asStack_28 [8];
  
  if ((param_1 != (longlong *)0x0) && (cVar2 = (**(code **)(*param_1 + 0x48))(), cVar2 != '\0')) {
    uVar3 = FUN_1417f4470();
    psVar4 = (short *)FUN_140014490(uVar3);
    uVar3 = FUN_1417f4470();
    psVar5 = (short *)FUN_140014490(uVar3);
    FUN_140014c70();
    if (psVar5 != (short *)0x0) {
      uVar8 = 0;
      sVar1 = *psVar5;
      psVar6 = psVar5;
      while (sVar1 != 0) {
        psVar6 = psVar6 + 1;
        uVar8 = (ulonglong)((int)uVar8 + 1);
        sVar1 = *psVar6;
      }
      uVar10 = 0;
      psVar6 = (short *)&UNK_14209e290;
      do {
        psVar6 = psVar6 + 1;
        uVar9 = (int)uVar10 + 1;
        uVar10 = (ulonglong)uVar9;
      } while (*psVar6 != 0);
      uVar9 = uVar9 + (int)uVar8;
      if ((ulonglong)(uVar9 + 1) * 2 < 0x2001) {
        FUN_14124e060(psVar5 + uVar8,&UNK_14209e290,uVar10 * 2);
        psVar5[uVar9] = 0;
      }
    }
    asStack_28[0] = 0x7e;
    asStack_28[1] = 0;
    FUN_140014c70();
    if (psVar5 != (short *)0x0) {
      uVar8 = 0;
      sVar1 = *psVar5;
      psVar6 = psVar5;
      while (sVar1 != 0) {
        psVar6 = psVar6 + 1;
        uVar8 = (ulonglong)((int)uVar8 + 1);
        sVar1 = *psVar6;
      }
      uVar10 = 0;
      psVar6 = asStack_28;
      do {
        psVar6 = psVar6 + 1;
        uVar9 = (int)uVar10 + 1;
        uVar10 = (ulonglong)uVar9;
      } while (*psVar6 != 0);
      uVar9 = uVar9 + (int)uVar8;
      if ((ulonglong)(uVar9 + 1) * 2 < 0x2001) {
        FUN_14124e060(psVar5 + uVar8,asStack_28,uVar10 * 2);
        psVar5[uVar9] = 0;
      }
    }
    uVar3 = FUN_1417f4470();
    uVar3 = FUN_140014490(uVar3);
    uVar7 = FUN_140014c70();
    FUN_140014c50(uVar7,uVar3,0x2000,&UNK_14209e29c,0x5b);
    FUN_140014c70();
    FUN_140014510();
    FUN_140014c70();
    if (psVar5 != (short *)0x0) {
      uVar8 = 0;
      sVar1 = *psVar5;
      psVar6 = psVar5;
      while (sVar1 != 0) {
        psVar6 = psVar6 + 1;
        uVar8 = (ulonglong)((int)uVar8 + 1);
        sVar1 = *psVar6;
      }
      uVar10 = 0;
      psVar6 = asStack_28;
      do {
        psVar6 = psVar6 + 1;
        uVar9 = (int)uVar10 + 1;
        uVar10 = (ulonglong)uVar9;
      } while (*psVar6 != 0);
      uVar9 = uVar9 + (int)uVar8;
      if ((ulonglong)(uVar9 + 1) * 2 < 0x2001) {
        FUN_14124e060(psVar5 + uVar8,asStack_28,uVar10 * 2);
        psVar5[uVar9] = 0;
      }
    }
    FUN_140014c70();
    FUN_140014510();
    FUN_140014c70();
    func_0x000141712500(param_1);
    FUN_140014510();
    FUN_140014c70();
    if (psVar4 != (short *)0x0) {
      uVar8 = 0;
      sVar1 = *psVar4;
      psVar5 = psVar4;
      while (sVar1 != 0) {
        psVar5 = psVar5 + 1;
        uVar8 = (ulonglong)((int)uVar8 + 1);
        sVar1 = *psVar5;
      }
      uVar10 = 0;
      psVar5 = (short *)&UNK_14209e270;
      do {
        psVar5 = psVar5 + 1;
        uVar9 = (int)uVar10 + 1;
        uVar10 = (ulonglong)uVar9;
      } while (*psVar5 != 0);
      uVar9 = uVar9 + (int)uVar8;
      if ((ulonglong)(uVar9 + 1) * 2 < 0x201) {
        FUN_14124e060(psVar4 + uVar8,&UNK_14209e270,uVar10 * 2);
        psVar4[uVar9] = 0;
      }
    }
    return psVar4;
  }
  return _DAT_142c0a268;
}

