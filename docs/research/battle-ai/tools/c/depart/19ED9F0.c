
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419ed9f0(longlong param_1,longlong param_2)

{
  int iVar1;
  char cVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  longlong lVar5;
  longlong lVar6;
  longlong *plVar7;
  
  if (*(longlong *)(param_1 + 0x5a0) == 0) {
    return;
  }
  lVar6 = param_1 + 600;
  if (*(uint *)(param_1 + 0x250) < 10) {
    lVar6 = lVar6 + (ulonglong)*(uint *)(param_1 + 0x250) * 0x48;
  }
  iVar1 = *(int *)(param_2 + 0x88);
  uVar3 = 0;
  switch(iVar1) {
  case 7:
  case 0xe0:
    if (iVar1 == 7) {
      if ((*(longlong **)(lVar6 + 0x30) != (longlong *)0x0) &&
         (cVar2 = (**(code **)(**(longlong **)(lVar6 + 0x30) + 0x48))(), cVar2 != '\0')) {
        plVar7 = *(longlong **)(*(longlong *)(lVar6 + 0x30) + 0x88);
code_r0x0001419edb87:
        if ((plVar7 != (longlong *)0x0) && (cVar2 = (**(code **)(*plVar7 + 0x48))(), cVar2 != '\0'))
        {
          lVar6 = **(longlong **)(param_1 + 0x5a0);
          uVar3 = FUN_14170abb0(plVar7);
          (**(code **)(lVar6 + 0x240))(*(undefined8 *)(param_1 + 0x5a0),uVar3);
          uVar3 = 1;
        }
        goto code_r0x0001419edbbe;
      }
    }
    else {
      if (iVar1 != 0xe0) goto code_r0x0001419edbbe;
      if ((*(longlong **)(lVar6 + 0x30) != (longlong *)0x0) &&
         (cVar2 = (**(code **)(**(longlong **)(lVar6 + 0x30) + 0x48))(), cVar2 != '\0')) {
        plVar7 = *(longlong **)(*(longlong *)(lVar6 + 0x30) + 0x90);
        goto code_r0x0001419edb87;
      }
    }
    break;
  case 8:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x23:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
  case 0x3a:
  case 0x3b:
  case 0x3c:
  case 0x3d:
  case 0x3e:
  case 0x3f:
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x45:
  case 0x46:
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
  case 0x52:
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
  case 0x58:
  case 0x59:
  case 0x5a:
  case 0x5b:
  case 0x5c:
  case 0x5d:
  case 0x5e:
  case 0x5f:
  case 0x60:
  case 0x61:
  case 0x62:
  case 99:
  case 100:
  case 0x65:
  case 0x66:
  case 0x67:
  case 0x68:
  case 0x69:
  case 0x6a:
  case 0x6b:
  case 0x6c:
  case 0x6d:
  case 0x6e:
  case 0x70:
  case 0x71:
  case 0x72:
  case 0x74:
  case 0x75:
  case 0x76:
  case 0x77:
  case 0x78:
  case 0x79:
  case 0x7a:
  case 0x7b:
  case 0x7c:
  case 0x7d:
  case 0x7e:
  case 0x7f:
  case 0x80:
  case 0x81:
  case 0x82:
  case 0x83:
  case 0x84:
  case 0x85:
  case 0x86:
  case 0x87:
  case 0x88:
  case 0x89:
  case 0x8a:
  case 0x8b:
  case 0x8c:
  case 0x8d:
  case 0x8e:
  case 0x8f:
  case 0x90:
  case 0x91:
  case 0x92:
  case 0x93:
  case 0x94:
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
  case 0x9e:
  case 0x9f:
  case 0xa0:
  case 0xa1:
  case 0xa3:
  case 0xa4:
  case 0xa5:
  case 0xa6:
  case 0xa7:
  case 0xa8:
  case 0xa9:
  case 0xaa:
  case 0xab:
  case 0xac:
  case 0xad:
  case 0xde:
  case 0xdf:
    break;
  case 9:
  case 10:
  case 0xe1:
  case 0xe2:
code_r0x0001419edbbe:
    if (iVar1 == 9) {
      uVar4 = 0;
    }
    else if (iVar1 == 10) {
      uVar4 = 1;
    }
    else if (iVar1 == 0xe1) {
      uVar4 = 2;
    }
    else {
      if (iVar1 != 0xe2) break;
      uVar4 = 3;
    }
    if (((uVar4 <= (*(longlong *)(param_1 + 0x998) - *(longlong *)(param_1 + 0x990) >> 3) - 1U) &&
        (plVar7 = *(longlong **)(*(longlong *)(param_1 + 0x990) + uVar4 * 8),
        plVar7 != (longlong *)0x0)) &&
       (cVar2 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar2 != '\0')) {
      lVar6 = **(longlong **)(param_1 + 0x5a0);
      uVar3 = FUN_14170abb0(plVar7);
      (**(code **)(lVar6 + 0x240))(*(undefined8 *)(param_1 + 0x5a0),uVar3);
code_r0x0001419eddda:
      uVar3 = 1;
    }
    break;
  case 0x6f:
    if ((*(byte *)(param_2 + 0x40) & 4) == 0) {
      FUN_141720240(&DAT_142c64650);
      uVar3 = 0xeb0a;
code_r0x0001419edaea:
      uVar3 = FUN_14171cec0(&DAT_142c64650,uVar3);
      (**(code **)(**(longlong **)(param_1 + 0x5a0) + 0x240))(*(longlong **)(param_1 + 0x5a0),uVar3)
      ;
      goto code_r0x0001419eddda;
    }
    break;
  case 0x73:
    if ((*(byte *)(param_2 + 0x40) & 4) == 0) {
      FUN_141720240(&DAT_142c64650);
      uVar3 = 0xeb09;
      goto code_r0x0001419edaea;
    }
    break;
  case 0xa2:
    if ((*(byte *)(param_2 + 0x40) & 4) == 0) {
      FUN_141720240(&DAT_142c64650);
      lVar5 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar5 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xab7 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
code_r0x0001419eddca:
      (**(code **)(**(longlong **)(param_1 + 0x5a0) + 0x240))(*(longlong **)(param_1 + 0x5a0),lVar5)
      ;
      goto code_r0x0001419eddda;
    }
    break;
  case 0xae:
  case 0xaf:
  case 0xb0:
  case 0xb1:
  case 0xb2:
  case 0xb3:
  case 0xb4:
  case 0xb5:
  case 0xb6:
  case 0xb7:
  case 0xb8:
  case 0xb9:
  case 0xba:
  case 0xbb:
  case 0xbc:
  case 0xbd:
  case 0xbe:
  case 0xbf:
  case 0xc0:
  case 0xc1:
  case 0xc2:
  case 0xc3:
  case 0xc4:
  case 0xc5:
  case 0xc6:
  case 199:
  case 200:
  case 0xc9:
  case 0xca:
  case 0xcb:
  case 0xcc:
  case 0xcd:
  case 0xce:
  case 0xcf:
  case 0xd0:
    if (iVar1 < 0xb3) {
      uVar4 = (ulonglong)(iVar1 - 0xae);
      lVar6 = 0xec;
    }
    else if (iVar1 < 0xb8) {
      uVar4 = (ulonglong)(iVar1 - 0xb3);
      lVar6 = 0xf1;
    }
    else if (iVar1 < 0xbd) {
      uVar4 = (ulonglong)(iVar1 - 0xb8);
      lVar6 = 0xf6;
    }
    else if (iVar1 < 0xc2) {
      uVar4 = (ulonglong)(iVar1 - 0xbd);
      lVar6 = 0xfb;
    }
    else if (iVar1 < 199) {
      uVar4 = (ulonglong)(iVar1 - 0xc2);
      lVar6 = 0x100;
    }
    else if (iVar1 < 0xcc) {
      uVar4 = (ulonglong)(iVar1 - 199);
      lVar6 = 0x105;
    }
    else {
      uVar4 = (ulonglong)(iVar1 - 0xcc);
      lVar6 = 0x10a;
    }
    plVar7 = *(longlong **)(param_1 + (uVar4 + lVar6) * 8);
    if ((plVar7 != (longlong *)0x0) && (cVar2 = (**(code **)(*plVar7 + 0x48))(), cVar2 != '\0')) {
      lVar5 = _DAT_142c0a268;
      if ((*(char *)(_DAT_142c64390 + 0xc) == '\x01') &&
         ((_DAT_142c64390 != 0 && (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
        lVar5 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) *
                          ((ulonglong)*(byte *)(*(longlong *)(param_1 + (uVar4 + lVar6) * 8) + 8) +
                          0x2c06) + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
                (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
      }
      goto code_r0x0001419eddca;
    }
    break;
  case 0xd1:
  case 0xd2:
  case 0xd3:
  case 0xd4:
  case 0xd5:
  case 0xd6:
  case 0xd7:
  case 0xd8:
  case 0xd9:
  case 0xda:
  case 0xdb:
  case 0xdc:
  case 0xdd:
    lVar6 = param_1 + (ulonglong)(iVar1 - 0xd1) * 8;
    plVar7 = *(longlong **)(lVar6 + 0x878);
    if ((plVar7 != (longlong *)0x0) && (cVar2 = (**(code **)(*plVar7 + 0x48))(), cVar2 != '\0')) {
      lVar5 = _DAT_142c0a268;
      if ((*(char *)(_DAT_142c64390 + 0xc) == '\x01') &&
         ((_DAT_142c64390 != 0 && (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
        lVar5 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) *
                          ((ulonglong)*(byte *)(*(longlong *)(lVar6 + 0x878) + 8) + 0x3331) +
                          (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
                (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
      }
      goto code_r0x0001419eddca;
    }
    break;
  default:
    goto LAB_1419edde2;
  }
LAB_1419edde2:
  (**(code **)(**(longlong **)(param_1 + 0x5a0) + 0x108))(*(longlong **)(param_1 + 0x5a0),uVar3);
  return;
}

