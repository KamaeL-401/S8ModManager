
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417b28c0(longlong *param_1,uint param_2,int param_3,char param_4,int param_5,
                  undefined8 param_6,char param_7,char param_8)

{
  byte bVar1;
  byte bVar2;
  longlong *plVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  int iVar9;
  undefined *puVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  undefined1 auStack_318 [32];
  undefined8 uStack_2f8;
  undefined4 uStack_2e8;
  undefined2 uStack_2e4;
  undefined1 auStack_2e2 [130];
  undefined4 uStack_260;
  undefined1 auStack_25c [520];
  undefined4 uStack_54;
  ulonglong uStack_48;
  
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_318;
  if ((((((((param_1 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*param_1 + 0x48))(), cVar4 != '\0')) && (param_2 < 0x1f)) &&
         ((((longlong *)param_1[2] == (longlong *)0x0 ||
           (cVar4 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar4 == '\0')) ||
          (*(char *)(param_1[2] + 8) != '\x01')))) &&
        ((((longlong *)param_1[2] == (longlong *)0x0 ||
          (cVar4 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar4 == '\0')) ||
         (*(char *)(param_1[2] + 8) != '\b')))) &&
       ((((longlong *)param_1[2] == (longlong *)0x0 ||
         (cVar4 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar4 == '\0')) ||
        (*(char *)(param_1[2] + 8) != '\n')))) &&
      ((((longlong *)param_1[2] == (longlong *)0x0 ||
        (cVar4 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar4 == '\0')) ||
       (*(char *)(param_1[2] + 8) != '\v')))) &&
     ((((longlong *)param_1[3] != (longlong *)0x0 &&
       (cVar4 = (**(code **)(*(longlong *)param_1[3] + 0x48))(), cVar4 != '\0')) &&
      ((cVar4 = (**(code **)(*param_1 + 0x48))(param_1), cVar4 == '\0' ||
       (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))))) {
    uVar8 = 0;
    iVar9 = 0;
    switch(param_2) {
    case 0:
      plVar3 = (longlong *)param_1[3];
      iVar5 = iVar9;
      if ((plVar3 != (longlong *)0x0) &&
         (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 != '\0')) {
        iVar5 = FUN_141772750(plVar3,0xc);
      }
      if (-1 < param_5 + 100) {
        iVar9 = param_5 + 100;
      }
      fVar13 = (float)iVar9 / _UNK_1427aace8;
      lVar6 = FUN_140685840();
      iVar9 = 0;
      if (-1 < iVar5 + 100) {
        iVar9 = iVar5 + 100;
      }
      fVar11 = (float)*(int *)(lVar6 + 0x2b8c);
      fVar12 = ((float)iVar9 / _UNK_1427aace8) * fVar11;
      if (fVar12 < _DAT_142756574) {
        fVar12 = _DAT_142756574;
      }
      fVar11 = fVar11 * fVar13;
      fVar13 = _DAT_142756574;
      if (_DAT_142756574 <= fVar11) {
        fVar13 = fVar11;
      }
      param_3 = (int)fVar12 + *(int *)(lVar6 + 0x2b8c) + (int)fVar13;
      break;
    case 1:
      lVar6 = FUN_140685840();
      param_3 = (*(byte *)((longlong)param_1 + 0x5e) & 0xf) + *(int *)(lVar6 + 0x2b90);
      break;
    case 2:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2b94);
      break;
    case 3:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2b98);
      break;
    case 4:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2b9c);
      break;
    case 5:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2ba0);
      break;
    case 6:
    case 10:
    case 0x16:
    case 0x18:
    case 0x19:
    case 0x1e:
      break;
    case 7:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2ba4);
      break;
    case 8:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2ba8);
      break;
    case 9:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bac);
      break;
    default:
      goto LAB_1417b2e66;
    case 0xc:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bb8);
      break;
    case 0xd:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bbc);
      break;
    case 0xe:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bc0);
      break;
    case 0xf:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bc4);
      break;
    case 0x10:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bc8);
      break;
    case 0x11:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bcc);
      break;
    case 0x12:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bd0);
      break;
    case 0x13:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bd4);
      break;
    case 0x14:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bd8);
      break;
    case 0x15:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bdc);
      break;
    case 0x17:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2be4);
      break;
    case 0x1a:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2be8);
      break;
    case 0x1b:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bec);
      break;
    case 0x1c:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bf0);
      break;
    case 0x1d:
      lVar6 = FUN_140685840();
      param_3 = *(int *)(lVar6 + 0x2bf4);
    }
    if ((param_3 != 0) &&
       ((cVar4 = FUN_1417b6aa0(*(undefined8 *)(param_1[3] + 0xc0),param_1,0), 1 < (byte)(cVar4 - 1U)
        || (0 < param_3)))) {
      bVar1 = *(byte *)((longlong)param_1 + 0xec);
      func_0x00014170fc10(param_1,param_3);
      bVar2 = *(byte *)((longlong)param_1 + 0xec);
      if (((longlong *)param_1[3] != (longlong *)0x0) &&
         (cVar4 = (**(code **)(*(longlong *)param_1[3] + 0x48))(), cVar4 != '\0')) {
        uVar8 = *(undefined8 *)(param_1[3] + 0xc0);
      }
      if ((param_4 != '\0') && ((cVar4 = FUN_1417b0580(uVar8), cVar4 != '\0' || (param_8 != '\0'))))
      {
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_1[1];
        if (param_3 < 1) {
          param_3 = -param_3;
          uVar8 = 0x3a99d;
        }
        else {
          uVar8 = 0x3a99c;
        }
        _DAT_142c65d70 = param_3;
        uVar8 = FUN_14171cec0(&DAT_142c64650,uVar8);
        FUN_14000fd60(uVar8,0,0);
      }
      if (param_7 != '\0') {
        if (param_2 == 0x18) {
          uStack_2f8 = CONCAT44(uStack_2f8._4_4_,1);
          FUN_141565f40(_DAT_142e99738 + 0x140,0x3d);
        }
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_1[1];
        _DAT_142c65d70 = (uint)bVar2 - (uint)bVar1;
        _DAT_142c6719a = 0;
        _DAT_142c65d74 = 0;
        _DAT_142c65d7c = 0;
        if (_DAT_142c65d70 < 1) {
          if (-1 < _DAT_142c65d70) goto code_r0x0001417b2e68;
          FUN_14124e4c0(auStack_2e2,0,0x80);
          uStack_260 = 0;
          FUN_14124e4c0(auStack_25c,0,0x208);
          uStack_2e4 = (undefined2)param_1[1];
          uStack_54 = 0xffffffff;
          uStack_2e8 = 1;
          uVar8 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3a9ee);
          uVar7 = FUN_140014c70();
          puVar10 = &UNK_142082c74;
        }
        else {
          FUN_14124e4c0(auStack_2e2,0,0x80);
          uStack_260 = 0;
          FUN_14124e4c0(auStack_25c,0,0x208);
          uStack_2e4 = (undefined2)param_1[1];
          uStack_54 = 0xffffffff;
          uStack_2e8 = 1;
          uVar8 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3a9ed);
          uVar7 = FUN_140014c70();
          puVar10 = &UNK_142082c5c;
        }
        uStack_2f8 = uVar8;
        FUN_140014c50(uVar7,auStack_25c,0x208,puVar10);
        FUN_141389590(0x142edbb60,&uStack_2e8,1);
      }
      goto code_r0x0001417b2e68;
    }
  }
LAB_1417b2e66:
code_r0x0001417b2e68:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_318);
  return;
}

