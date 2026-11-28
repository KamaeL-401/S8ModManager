
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141728f50(longlong *param_1,uint param_2,uint param_3,undefined8 *param_4)

{
  longlong *plVar1;
  undefined8 *puVar2;
  uint uVar3;
  char cVar4;
  char cVar5;
  short sVar6;
  longlong lVar7;
  undefined8 uVar8;
  uint uVar9;
  undefined8 uStackX_8;
  undefined8 uVar10;
  longlong lStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  longlong alStack_68 [3];
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined4 uStack_40;
  undefined2 uStack_3c;
  undefined1 uStack_3a;
  undefined4 uStack_38;
  undefined1 uStack_34;
  
  if (param_1 != (longlong *)0x0) {
    uVar10 = 0xfffffffffffffffe;
    cVar4 = (**(code **)(*param_1 + 0x48))();
    if (cVar4 != '\0') {
      if (param_2 < 3) {
        if (param_3 < 3) {
          cVar4 = *(char *)((longlong)param_1 +
                           ((ulonglong)param_2 + 1) * 0x14 + (ulonglong)param_3 * 6);
        }
        else {
          cVar4 = '\0';
        }
      }
      else {
        cVar4 = '\0';
      }
      plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      sVar6 = 0;
      if ((param_2 < 3) && (param_3 < 3)) {
        sVar6 = *(short *)((longlong)param_1 +
                          (ulonglong)param_2 * 0x14 + (ulonglong)param_3 * 6 + 0x16);
      }
      uVar9 = (uint)sVar6;
      switch(cVar4) {
      case '\x01':
        if ((plVar1 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) {
          func_0x0001417103a0(plVar1,uVar9);
        }
        break;
      case '\x02':
        if ((plVar1 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) {
          FUN_14175bac0(plVar1,0,0,uVar9);
        }
        break;
      case '\x03':
        if ((plVar1 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) {
          func_0x0001416f64a0(plVar1,uVar9);
        }
        break;
      case '\x04':
      case '\x05':
      case '\x06':
      case '\a':
      case '\b':
      case '\t':
      case '\n':
      case '\v':
      case '\f':
      case '\r':
        if ((plVar1 != (longlong *)0x0) &&
           (cVar5 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar5 != '\0')) {
          if (cVar4 == '\x04') {
            uVar8 = 1;
          }
          else if (cVar4 == '\x05') {
            uVar8 = 2;
          }
          else if (cVar4 == '\x06') {
            uVar8 = 3;
          }
          else if (cVar4 == '\a') {
            uVar8 = 4;
          }
          else if (cVar4 == '\b') {
            uVar8 = 5;
          }
          else {
            uVar8 = 0;
          }
          FUN_14179e1b0(plVar1,uVar8,uVar9,0,0,1,0,0,uVar10);
        }
        break;
      case '\x0e':
        if (param_4 != (undefined8 *)0x0) {
          uVar3 = -uVar9;
          if (-1 < sVar6) {
            uVar3 = uVar9;
          }
          if (uVar3 - 1 < 5) {
            puVar2 = (undefined8 *)param_4[1];
            for (param_4 = (undefined8 *)*param_4; param_4 != puVar2; param_4 = param_4 + 1) {
              uStackX_8 = *param_4;
              alStack_68[0] = 0;
              alStack_68[2] = 0;
              uStack_40 = 0x10000;
              uStack_3c = 0;
              uStack_3a = 0;
              uStack_38 = 0;
              uStack_34 = 0;
              alStack_68[1] = 0;
              uStack_50 = _DAT_1427b2810;
              uStack_48 = _UNK_1427b2818;
              FUN_140033f50(alStack_68,0,&uStackX_8);
              uStack_50 = CONCAT44(uVar3,uVar9 >> 0x1f);
              uStack_48 = 0x100000003;
              uStack_40 = CONCAT22(uStack_40._2_2_,1);
              uStack_3c = CONCAT11(1,(undefined1)uStack_3c);
              lStack_80 = 0;
              uStack_78 = 0;
              uStack_70 = 0;
              FUN_1417ace20(alStack_68,plVar1,&lStack_80,0,0);
              if (lStack_80 != 0) {
                lVar7 = FUN_140014ed0();
                (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))();
                lStack_80 = 0;
                uStack_78 = 0;
                uStack_70 = 0;
              }
              if (alStack_68[0] != 0) {
                lVar7 = FUN_140014ed0();
                (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))();
              }
            }
          }
        }
      }
    }
  }
  return;
}

