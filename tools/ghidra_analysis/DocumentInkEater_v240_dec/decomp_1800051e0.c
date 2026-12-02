// address: 1800051e0
// name: FUN_1800051e0
// namespace: Global
// signature: undefined8 __fastcall FUN_1800051e0(uint param_1)
// body_size: 531
// --- callers ---
//   180004bb0 FUN_180004bb0
// --- callees ---
// --- strings referenced ---
//   180005448  "0x0"
//   1800053f4  "0x5234"
//   18000559c  "0x0"
//   180005520  "0x5363"
// --- decompiled ---

undefined8 FUN_1800051e0(uint param_1)

{
  if ((int)param_1 < 0) {
    if ((param_1 & 0x1fff0000) == 0x70000) {
      param_1 = param_1 & 0xffff;
      goto LAB_1800051f5;
    }
  }
  else {
LAB_1800051f5:
    if (0x102 < (int)param_1) {
      if ((int)param_1 < 0x2715) {
        if (param_1 == 0x2714) {
          return 4;
        }
        if (0x4d4 < (int)param_1) {
          if (param_1 == 0x4d5) {
            return 0xb;
          }
          if (param_1 == 0x5b4) {
            return 0x8a;
          }
          if (param_1 == 0x961) {
            return 0x10;
          }
          if (param_1 == 0x964) {
            return 0x10;
          }
          if (param_1 == 0x1129) {
            return 0x16;
          }
          return 0xffffffff;
        }
        if (param_1 == 0x4d4) {
          return 0x6a;
        }
        if (0x3f3 < (int)param_1) {
          if (param_1 == 0x3f4) {
            return 5;
          }
          if (param_1 == 0x3f5) {
            return 5;
          }
          return 0xffffffff;
        }
        if (param_1 == 0x3f3) {
          return 5;
        }
        if (param_1 == 0x10b) {
          return 0x16;
        }
        if (param_1 == 0x3e3) {
          return 0x69;
        }
        if (param_1 == 0x3e6) {
          return 0xd;
        }
        return 0xffffffff;
      }
      switch(param_1) {
      case 0x2719:
        return 9;
      default:
        return 0xffffffff;
      case 0x271d:
        goto switchD_180005232_caseD_5;
      case 0x271e:
        return 0xe;
      case 0x2726:
        goto switchD_180005232_caseD_6;
      case 0x2728:
switchD_180005232_caseD_4:
        return 0x18;
      case 0x2733:
        return 0x8c;
      case 0x2734:
        return 0x70;
      case 0x2735:
        return 0x67;
      case 0x2736:
        return 0x80;
      case 0x2737:
        return 0x6d;
      case 0x2738:
        return 0x73;
      case 0x2739:
        return 0x88;
      case 0x273a:
        return 0x7b;
      case 0x273b:
        return 0x87;
      case 0x273d:
        return 0x82;
      case 0x273f:
        return 0x66;
      case 0x2740:
        return 100;
      case 0x2741:
        return 0x65;
      case 0x2742:
        return 0x74;
      case 0x2743:
        return 0x76;
      case 0x2744:
        return 0x75;
      case 0x2745:
        return 0x6a;
      case 0x2746:
        return 0x6c;
      case 0x2747:
        return 0x77;
      case 0x2748:
        return 0x71;
      case 0x2749:
        return 0x7e;
      case 0x274c:
        goto switchD_180005232_caseD_79;
      case 0x274d:
        return 0x6b;
      case 0x274f:
        goto switchD_180005232_caseD_6f;
      case 0x2751:
        return 0x6e;
      }
    }
    if (param_1 == 0x102) {
      return 0x8a;
    }
  }
  switch(param_1) {
  case 0:
    return 0;
  case 1:
    return 0x28;
  case 2:
  case 3:
  case 0x35:
  case 0x43:
  case 0x7b:
    return 2;
  case 4:
    goto switchD_180005232_caseD_4;
  case 5:
  case 0xc:
  case 0x10:
  case 0x13:
  case 0x20:
  case 0x52:
switchD_180005232_caseD_5:
    return 0xd;
  case 6:
  case 0x57:
  case 0x83:
switchD_180005232_caseD_6:
    return 0x16;
  default:
    return 0xffffffff;
  case 8:
  case 0xe:
    return 0xc;
  case 0xf:
  case 0x14:
  case 0x37:
    return 0x13;
  case 0x11:
    return 0x12;
  case 0x15:
    return 0xb;
  case 0x19:
  case 0x1d:
  case 0x1e:
  case 0x6e:
    return 5;
  case 0x21:
  case 0xd4:
    return 0x27;
  case 0x27:
  case 0x70:
    return 0x1c;
  case 0x32:
    return 0x81;
  case 0x50:
  case 0xb7:
    return 0x11;
  case 0x6d:
    return 0x20;
  case 0x6f:
  case 0xce:
switchD_180005232_caseD_6f:
    return 0x26;
  case 0x79:
switchD_180005232_caseD_79:
    return 0x8a;
  case 0x8e:
  case 0xaa:
    return 0x10;
  case 0x91:
    return 0x29;
  }
}


