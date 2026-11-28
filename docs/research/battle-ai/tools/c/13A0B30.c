
void FUN_1413a0b30(undefined8 *param_1,char param_2)

{
  longlong *plVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  char cVar5;
  undefined1 uVar6;
  uint uVar7;
  undefined8 uVar8;
  undefined8 *puVar9;
  longlong lVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  uint uVar13;
  longlong *plVar14;
  ulonglong uVar15;
  longlong lVar16;
  char *pcVar17;
  undefined7 uStack_8f;
  longlong *plStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  longlong *plStack_60;
  undefined1 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  
  iVar2 = *(int *)(param_1 + 0xc);
  FUN_1413a1a00(*param_1);
  if (3 < (byte)(*(char *)(*(longlong *)(*(longlong *)*param_1 + 8) + 0x191) - 1U)) {
    lVar16 = 0;
    if (*(char *)(param_1 + 0xd) == '\0') {
      plVar14 = *(longlong **)(param_1[0x4c] + 0x10);
      uVar13 = *(uint *)(param_1[0x4c] + 0x18);
      if (plVar14 != plVar14 + (ulonglong)uVar13 * 2) {
        plVar11 = plVar14 + 1;
        do {
          *(uint *)(*plVar11 + 0xc30) = *(uint *)(*plVar11 + 0xc30) & 0xfffffffb;
          *(uint *)(*plVar11 + 0xc30) = *(uint *)(*plVar11 + 0xc30) & 0xfffffffe;
          *(uint *)(*plVar11 + 0xc30) = *(uint *)(*plVar11 + 0xc30) & 0xfffffff7;
          plVar1 = plVar11 + 1;
          plVar11 = plVar11 + 2;
        } while (plVar1 != plVar14 + (ulonglong)uVar13 * 2);
      }
      puVar9 = param_1 + 0xf;
      puVar12 = puVar9 + (ulonglong)*(uint *)(param_1 + 0x4b) * 6;
      for (; puVar9 != puVar12; puVar9 = puVar9 + 6) {
        *(undefined1 *)((longlong)puVar9 + 0x21) = 0;
      }
      puVar9 = param_1 + 9;
      if (puVar9 <= param_1 + 0xb) {
        do {
          FUN_1413a5dd0(*puVar9);
          puVar9 = puVar9 + 1;
          lVar16 = lVar16 + 1;
        } while (lVar16 != 2);
      }
      plVar14 = *(longlong **)(param_1[0x4c] + 0x10);
      plVar11 = plVar14 + (ulonglong)*(uint *)(param_1[0x4c] + 0x18) * 2;
      while ((plVar14 != plVar11 &&
             (3 < (byte)(*(char *)(*(longlong *)(**(longlong **)(param_1[0x4c] + 8) + 8) + 0x191) -
                        1U)))) {
        cVar5 = (**(code **)(*plVar14 + 0x70))(plVar14);
        if (cVar5 != '\0') {
          uVar8 = (**(code **)(*plVar14 + 0xc0))(plVar14);
          FUN_141e42430(uVar8,0);
        }
        plVar14 = plVar14 + 2;
      }
    }
    uVar13 = *(uint *)(**(longlong **)(param_1[0x4c] + 8) + 0x60);
    lVar16 = FUN_140685840();
    uVar3 = *(uint *)(lVar16 + 0x1614);
    plVar14 = *(longlong **)(param_1[0x4c] + 0x10);
    plVar11 = plVar14 + (ulonglong)*(uint *)(param_1[0x4c] + 0x18) * 2;
    for (; plVar14 != plVar11; plVar14 = plVar14 + 2) {
      cVar5 = (**(code **)(*plVar14 + 0x88))(plVar14);
      if ((cVar5 == '\x03') &&
         (lVar16 = (**(code **)(*plVar14 + 0x10))(plVar14), *(uint *)(lVar16 + 0x58) <= uVar13)) {
        *(undefined1 *)(plVar14[1] + 0x39) = 1;
        *(uint *)(plVar14[1] + 0xc30) = *(uint *)(plVar14[1] + 0xc30) | 1;
        *(uint *)(plVar14[1] + 0xc30) = *(uint *)(plVar14[1] + 0xc30) | 8;
        puVar9 = (undefined8 *)(**(code **)(*plVar14 + 0xc0))(plVar14);
        if (uVar3 != *(byte *)(puVar9 + 1)) {
          lVar16 = FUN_140685840();
          if (uVar3 < *(uint *)(lVar16 + 0x1ac8)) {
            uVar7 = FUN_141e40520(*puVar9);
            if (uVar7 < uVar3) {
              uVar6 = (undefined1)uVar3;
            }
            else {
              uVar6 = FUN_141e40520(*puVar9);
            }
          }
          else {
            lVar16 = FUN_140685840();
            uVar6 = (undefined1)*(undefined4 *)(lVar16 + 0x1ac8);
          }
          *(undefined1 *)(puVar9 + 1) = uVar6;
          lVar16 = FUN_140685840();
          if ((uint)*(byte *)(puVar9 + 1) == *(uint *)(lVar16 + 0x1ac8)) {
            *(undefined1 *)((longlong)puVar9 + 9) = 0;
          }
        }
      }
    }
    lVar16 = FUN_140685840();
    if ((*(int *)(lVar16 + 0x18e4) <= iVar2) || (param_2 != '\0')) {
      if ((*(char *)((longlong)param_1 + 0x44) == '\0') &&
         (lVar16 = *(longlong *)(*(longlong *)param_1[2] + 8), *(int *)(lVar16 + 0x28b34) != 2)) {
        *(undefined1 *)((longlong)param_1 + 0x44) = 1;
        uVar13 = 0;
        uVar15 = 0;
        lVar16 = lVar16 + 800;
        do {
          lVar10 = (uVar15 & 0xff) * 0xb0;
          pcVar4 = *(char **)(lVar10 + 8 + lVar16);
          for (pcVar17 = *(char **)(lVar10 + lVar16); pcVar17 != pcVar4; pcVar17 = pcVar17 + 2) {
            if ((((byte)(*pcVar17 - 1U) < 10) && ((byte)pcVar17[1] < 10)) &&
               (FUN_1413a8410(param_1 + 2,uVar15 & 0xff),
               (byte)(*(char *)(*(longlong *)(*(longlong *)param_1[2] + 8) + 0x191) - 1U) < 4))
            goto LAB_1413a0ec8;
          }
          uVar13 = uVar13 + 1;
          uVar15 = (ulonglong)uVar13;
        } while (uVar13 != 2);
      }
LAB_1413a0ec8:
      if ((byte)(*(char *)(*(longlong *)(*(longlong *)*param_1 + 8) + 0x191) - 1U) < 4) {
        return;
      }
    }
    FUN_14139da60(param_1[0x4c]);
    if (3 < (byte)(*(char *)(*(longlong *)(*(longlong *)*param_1 + 8) + 0x191) - 1U)) {
      plVar14 = param_1 + 0xf;
      plVar11 = plVar14 + (ulonglong)*(uint *)(param_1 + 0x4b) * 6;
      for (; plVar14 != plVar11; plVar14 = plVar14 + 6) {
        if (((((char)plVar14[1] != '\0') && (*plVar14 != 0)) &&
            (((longlong *)plVar14[2] != (longlong *)0x0 &&
             (((int)plVar14[3] != 0 &&
              (cVar5 = (**(code **)(*(longlong *)plVar14[2] + 0x48))(), cVar5 != '\0')))))) &&
           ((*(char *)(plVar14[2] + 0xc) != '\x01' ||
            ((iVar2 = *(int *)(*(longlong *)*plVar14 + 0x60), lVar16 = FUN_140685840(),
             *(int *)(lVar16 + 0x18e8) <= iVar2 ||
             (*(uint *)(plVar14 + 3) < *(uint *)((longlong)plVar14 + 0x1c))))))) {
          for (pcVar17 = (char *)(plVar14[2] + 0x10); pcVar17 != (char *)(plVar14[2] + 0x1c);
              pcVar17 = pcVar17 + 6) {
            if (*pcVar17 == '\x01') {
              if ((byte)(*(char *)(*(longlong *)(*(longlong *)param_1[0xe] + 8) + 0x191) - 1U) < 4)
              goto LAB_1413a1017;
              uStack_70 = CONCAT71(uStack_8f,2);
              uStack_68 = 0;
              uStack_58 = 0;
              uStack_50 = 0;
              uStack_48 = 0;
              plStack_78 = (longlong *)param_1[0xe];
              plStack_60 = plVar14;
              FUN_1413a93d0(&plStack_78);
              break;
            }
          }
        }
      }
LAB_1413a1017:
      if (3 < (byte)(*(char *)(*(longlong *)(*(longlong *)*param_1 + 8) + 0x191) - 1U)) {
        if ((param_2 == '\0') && (*(uint *)(param_1 + 0xc) <= *(uint *)((longlong)param_1 + 100))) {
          *(uint *)(param_1 + 0xc) = *(uint *)(param_1 + 0xc) + 1;
          *(undefined1 *)(param_1 + 0xd) = 0;
        }
        FUN_1413a1a00((longlong *)*param_1);
      }
    }
  }
  return;
}

