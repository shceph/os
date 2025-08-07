#include <drivers/input/keyboard/keyboard.h>

char dkb_scan_code_to_ascii(char code) {
    switch (code) {
    case KEY_1_PRESSED:
        return '1';
    case KEY_2_PRESSED:
        return '2';
    case KEY_3_PRESSED:
        return '3';
    case KEY_4_PRESSED:
        return '4';
    case KEY_5_PRESSED:
        return '5';
    case KEY_6_PRESSED:
        return '6';
    case KEY_7_PRESSED:
        return '7';
    case KEY_8_PRESSED:
        return '8';
    case KEY_9_PRESSED:
        return '9';
    case KEY_0_PRESSED:
        return '0';
    case MINUS_PRESSED:
        return '-';
    case EQUAL_PRESSED:
        return '=';
    case BACKSPACE_PRESSED:
        return 0x08;
    case TAB_PRESSED:
        return 0x09;
    case Q_PRESSED:
        return 'q';
    case W_PRESSED:
        return 'w';
    case E_PRESSED:
        return 'e';
    case R_PRESSED:
        return 'r';
    case T_PRESSED:
        return 't';
    case Y_PRESSED:
        return 'y';
    case U_PRESSED:
        return 'u';
    case I_PRESSED:
        return 'i';
    case O_PRESSED:
        return 'o';
    case P_PRESSED:
        return 'p';
    case LBRACKET_PRESSED:
        return '[';
    case RBRACKET_PRESSED:
        return ']';
    case ENTER_PRESSED:
        return 0x0A;
    case LEFT_CONTROL_PRESSED:
        return 0x1D;
    case A_PRESSED:
        return 'a';
    case S_PRESSED:
        return 's';
    case D_PRESSED:
        return 'd';
    case F_PRESSED:
        return 'f';
    case G_PRESSED:
        return 'g';
    case H_PRESSED:
        return 'h';
    case J_PRESSED:
        return 'j';
    case K_PRESSED:
        return 'k';
    case L_PRESSED:
        return 'l';
    case SEMICOLON_PRESSED:
        return ';';
    case APOSTROPHE_PRESSED:
        return '\'';
    case BACKTICK_PRESSED:
        return '`';
    case LEFT_SHIFT_PRESSED:
        return 0x2A;
    case BACKSLASH_PRESSED:
        return '\\';
    case Z_PRESSED:
        return 'z';
    case X_PRESSED:
        return 'x';
    case C_PRESSED:
        return 'c';
    case V_PRESSED:
        return 'v';
    case B_PRESSED:
        return 'b';
    case N_PRESSED:
        return 'n';
    case M_PRESSED:
        return 'm';
    case COMMA_PRESSED:
        return ';';
    case PERIOD_PRESSED:
        return '.';
    case SLASH_PRESSED:
        return '/';
    case RIGHT_SHIFT_PRESSED:
        return 0x36;
    case KEYPAD_ASTERISK_PRESSED:
        return '*';
    case LEFT_ALT_PRESSED:
        return 0x38;
    case SPACE_PRESSED:
        return ' ';
    case CAPSLOCK_PRESSED:
        return 0x3A;
    case F1_PRESSED:
        return 0x3B;
    case F2_PRESSED:
        return 0x3C;
    case F3_PRESSED:
        return 0x3D;
    case F4_PRESSED:
        return 0x3E;
    case F5_PRESSED:
        return 0x3F;
    case F6_PRESSED:
        return 0x40;
    case F7_PRESSED:
        return 0x41;
    case F8_PRESSED:
        return 0x42;
    case F9_PRESSED:
        return 0x43;
    case F10_PRESSED:
        return 0x44;
    case NUMLOCK_PRESSED:
        return 0x45;
    case SCROLLLOCK_PRESSED:
        return 0x46;
    case KEYPAD_7_PRESSED:
        return '7';
    case KEYPAD_8_PRESSED:
        return '8';
    case KEYPAD_9_PRESSED:
        return '9';
    case KEYPAD_MINUS_PRESSED:
        return '-';
    case KEYPAD_4_PRESSED:
        return '4';
    case KEYPAD_5_PRESSED:
        return '5';
    case KEYPAD_6_PRESSED:
        return '6';
    case KEYPAD_PLUS_PRESSED:
        return '+';
    case KEYPAD_1_PRESSED:
        return '1';
    case KEYPAD_2_PRESSED:
        return '2';
    case KEYPAD_3_PRESSED:
        return '3';
    case KEYPAD_0_PRESSED:
        return '0';
    case KEYPAD_PERIOD_PRESSED:
        return '.';
    case F11_PRESSED:
        return 0x57;
    case F12_PRESSED:
        return 0x58;

    default:
        return 0;
    };
}

char last_scan_code = 0;

void dkb_handle_interrupt(char scan_code) {
    last_scan_code = scan_code;
    VGA_TEXT_BUFFER[0].code = dkb_scan_code_to_ascii(scan_code);
    VGA_TEXT_BUFFER[0].attr = 0x07;
}

char dkb_get_last_scan_code() { return last_scan_code; }

char dkb_last_scan_code_to_ascii() {
    return dkb_scan_code_to_ascii(last_scan_code);
}
