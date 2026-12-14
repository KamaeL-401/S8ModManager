
undefined8 FUN_141565cc0(longlong param_1,float param_2)

{
  int iVar1;
  longlong lVar2;
  longlong *plVar3;
  int *piVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined8 uVar7;
  float fVar8;
  byte abStack_88 [128];
  
  piVar4 = (int *)(param_1 + 0xec);
  uVar5 = 0;
  puVar6 = (undefined4 *)(param_1 + 0x448);
  do {
    if (((*(int *)(param_1 + 0x78) != 0) && (uVar5 < 0x17)) && (piVar4[0x47] != 0)) {
      if ((*(longlong *)(param_1 + 0x70) != 0) && (*piVar4 != 0)) {
        plVar3 = *(longlong **)(*(longlong *)(param_1 + 0x70) + 0x38);
        if (plVar3 == (longlong *)0x0) {
LAB_141565d8a:
          lVar2 = *(longlong *)(param_1 + 0x70);
          plVar3 = *(longlong **)(lVar2 + 0x38);
          if (0.0 < param_2) {
            if (plVar3 != (longlong *)0x0) {
              uVar7 = 2;
              fVar8 = param_2;
              goto LAB_141565db2;
            }
            goto LAB_141565dbd;
          }
          if (plVar3 != (longlong *)0x0) {
            uVar7 = 0;
            goto LAB_141565daf;
          }
        }
        else {
          iVar1 = (**(code **)(*plVar3 + 0x3d8))(plVar3,*piVar4,abStack_88);
          if ((iVar1 != 0) || ((abStack_88[0] & 0x18) == 0)) goto LAB_141565d8a;
          lVar2 = *(longlong *)(param_1 + 0x70);
          plVar3 = *(longlong **)(lVar2 + 0x38);
          if (plVar3 != (longlong *)0x0) {
            (**(code **)(*plVar3 + 0x4e0))(plVar3,*piVar4,0);
            lVar2 = *(longlong *)(param_1 + 0x70);
          }
          plVar3 = *(longlong **)(lVar2 + 0x38);
          if (plVar3 != (longlong *)0x0) {
            uVar7 = 1;
LAB_141565daf:
            fVar8 = 0.0;
LAB_141565db2:
            (**(code **)(*plVar3 + 0x4b8))(plVar3,*piVar4,uVar7,fVar8);
          }
LAB_141565dbd:
          lVar2 = *(longlong *)(param_1 + 0x70);
        }
        plVar3 = *(longlong **)(lVar2 + 0x38);
        if (plVar3 != (longlong *)0x0) {
          (**(code **)(*plVar3 + 0x4a8))(plVar3,*piVar4);
        }
        *piVar4 = 0;
      }
      puVar6[-2] = 0xffffffff;
      puVar6[-1] = 0;
      *puVar6 = 0xffffffff;
      *(undefined8 *)(puVar6 + 1) = 0;
      puVar6[3] = 0;
    }
    uVar5 = uVar5 + 1;
    piVar4 = piVar4 + 1;
    puVar6 = puVar6 + 6;
    if (0x16 < (int)uVar5) {
      return 1;
    }
  } while( true );
}

