
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140652c30(int *param_1,uint *param_2,undefined4 *param_3,int param_4)

{
  int iVar1;
  longlong *plVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  char cVar14;
  ushort uVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  undefined8 *puVar21;
  undefined1 *puVar22;
  undefined4 uVar23;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  *param_3 = 0;
  if (*param_1 == 0x5de) {
    if (param_4 != 0) {
      uStack_278 = 100000;
      auStack_274[0] = 0;
      uStack_44 = 0;
      uStack_40 = 0;
      uStack_3c = 0;
      uVar15 = FUN_141b45c10(param_1[2],0);
      if ((((ushort)(uVar15 - 1) < 0x1450) &&
          (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8),
          plVar2 != (longlong *)0x0)) && (cVar14 = (**(code **)(*plVar2 + 0x48))(), cVar14 != '\0'))
      {
        uStack_44 = FUN_140663b80(param_1);
      }
      FUN_141720240(&DAT_142c64650);
      lVar16 = FUN_141b44e40(param_1[2]);
      puVar22 = (undefined1 *)0x142c65d98;
      for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
        *puVar22 = 0;
        puVar22 = puVar22 + 1;
      }
      if (lVar16 != 0) {
        FUN_140014c70();
        uVar23 = FUN_140014c70();
        FUN_140014510(uVar23,0x142c65d98,0x1fe,lVar16);
      }
      uVar17 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30da3);
      uVar18 = FUN_140014c70();
      FUN_140014c50(uVar18,auStack_274,0x2000,uVar17);
      lVar16 = 4;
      puVar12 = auStack_4b8;
      puVar13 = (undefined8 *)&uStack_278;
      do {
        puVar21 = puVar13;
        puVar19 = puVar12;
        uVar17 = puVar21[1];
        uVar18 = puVar21[2];
        uVar10 = puVar21[3];
        *puVar19 = *puVar21;
        puVar19[1] = uVar17;
        uVar17 = puVar21[4];
        uVar11 = puVar21[5];
        puVar19[2] = uVar18;
        puVar19[3] = uVar10;
        uVar18 = puVar21[6];
        uVar10 = puVar21[7];
        puVar19[4] = uVar17;
        puVar19[5] = uVar11;
        uVar17 = puVar21[8];
        uVar11 = puVar21[9];
        puVar19[6] = uVar18;
        puVar19[7] = uVar10;
        uVar18 = puVar21[10];
        uVar10 = puVar21[0xb];
        puVar19[8] = uVar17;
        puVar19[9] = uVar11;
        uVar17 = puVar21[0xc];
        uVar11 = puVar21[0xd];
        puVar19[10] = uVar18;
        puVar19[0xb] = uVar10;
        uVar18 = puVar21[0xe];
        uVar10 = puVar21[0xf];
        puVar19[0xc] = uVar17;
        puVar19[0xd] = uVar11;
        puVar19[0xe] = uVar18;
        puVar19[0xf] = uVar10;
        lVar16 = lVar16 + -1;
        puVar12 = puVar19 + 0x10;
        puVar13 = puVar21 + 0x10;
      } while (lVar16 != 0);
      uVar17 = puVar21[0x11];
      iVar1 = param_1[1];
      uVar18 = puVar21[0x12];
      uVar10 = puVar21[0x13];
      puVar19[0x10] = puVar21[0x10];
      puVar19[0x11] = uVar17;
      uVar23 = *(undefined4 *)(puVar21 + 0x14);
      uVar3 = *(undefined4 *)((longlong)puVar21 + 0xa4);
      uVar4 = *(undefined4 *)(puVar21 + 0x15);
      uVar5 = *(undefined4 *)((longlong)puVar21 + 0xac);
      puVar19[0x12] = uVar18;
      puVar19[0x13] = uVar10;
      uVar6 = *(undefined4 *)(puVar21 + 0x16);
      uVar7 = *(undefined4 *)((longlong)puVar21 + 0xb4);
      uVar8 = *(undefined4 *)(puVar21 + 0x17);
      uVar9 = *(undefined4 *)((longlong)puVar21 + 0xbc);
      *(undefined4 *)(puVar19 + 0x14) = uVar23;
      *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar3;
      *(undefined4 *)(puVar19 + 0x15) = uVar4;
      *(undefined4 *)((longlong)puVar19 + 0xac) = uVar5;
      *(undefined4 *)(puVar19 + 0x16) = uVar6;
      *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar7;
      *(undefined4 *)(puVar19 + 0x17) = uVar8;
      *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar9;
      FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar1 != 0);
      *param_2 = uStack_44;
    }
    if (param_1[1] == 0) {
      *param_2 = *param_2;
      *param_3 = 1;
    }
    else {
      *param_2 = (uint)(*param_2 == 0);
      *param_3 = 1;
    }
  }
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_4e8);
  return;
}

