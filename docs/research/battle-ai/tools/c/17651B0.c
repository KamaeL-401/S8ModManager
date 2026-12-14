
int FUN_1417651b0(longlong *param_1,longlong *param_2,char param_3)

{
  byte bVar1;
  int iVar2;
  longlong *plVar3;
  char cVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  longlong *plVar8;
  float fVar9;
  float fVar10;
  
  if (param_1 != (longlong *)0x0) {
    cVar4 = (**(code **)(*param_1 + 0x48))();
    if ((cVar4 != '\0') && (param_2 != (longlong *)0x0)) {
      cVar4 = (**(code **)(*param_2 + 0x48))(param_2);
      if (cVar4 != '\0') {
        bVar1 = *(byte *)((longlong)param_2 + 0x5e);
        fVar10 = (float)*(byte *)((longlong)param_1 + 0x26);
        lVar5 = FUN_140685840();
        lVar6 = FUN_140685840();
        plVar3 = (longlong *)param_2[3];
        plVar8 = (longlong *)0x0;
        fVar9 = ((float)(int)(0xf - (uint)(bVar1 & 0xf)) * (float)*(int *)(lVar5 + 0x37e0)) /
                (float)*(int *)(lVar6 + 0x37e4);
        if (plVar3 != (longlong *)0x0) {
          cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3);
          if (cVar4 != '\0') {
            plVar8 = (longlong *)plVar3[0x18];
          }
        }
        if (param_3 == '\0') {
          if (plVar8 != (longlong *)0x0) {
            cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8);
            if (cVar4 != '\0') {
              cVar4 = FUN_14179b1e0(plVar8,param_2);
              if (cVar4 != '\0') {
                fVar9 = 0.0;
                goto LAB_1417653b0;
              }
            }
          }
          lVar5 = param_2[0xc];
          lVar6 = FUN_140685840();
          lVar7 = FUN_140685840();
          if ((char)lVar5 == '\x05') {
            lVar5 = FUN_140685840();
            fVar9 = (((float)*(int *)(lVar6 + 0x37d4) + fVar10) * (float)*(int *)(lVar7 + 0x37d8)) /
                    (float)*(int *)(lVar5 + 0x37dc);
          }
          else {
            fVar9 = ((float)*(int *)(lVar6 + 0x37d8) * (fVar9 + fVar10)) /
                    (float)*(int *)(lVar7 + 0x37dc);
          }
          lVar5 = FUN_140685840();
          lVar6 = FUN_140685840();
          fVar9 = ((float)*(int *)(lVar5 + 0x37e8) * fVar9) / (float)*(int *)(lVar6 + 0x37ec);
        }
        else {
          lVar5 = param_2[0xc];
          lVar7 = FUN_140685840();
          lVar6 = FUN_140685840();
          if ((char)lVar5 == '\x05') {
            lVar5 = FUN_140685840();
            iVar2 = *(int *)(lVar6 + 0x37d8);
            fVar9 = (float)*(int *)(lVar7 + 0x37d4);
            lVar6 = lVar5;
          }
          else {
            iVar2 = *(int *)(lVar7 + 0x37d8);
          }
          fVar9 = ((fVar9 + fVar10) * (float)iVar2) / (float)*(int *)(lVar6 + 0x37dc);
        }
LAB_1417653b0:
        return (int)fVar9;
      }
    }
  }
  return 0;
}

