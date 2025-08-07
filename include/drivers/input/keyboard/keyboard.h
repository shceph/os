#define ESCAPE_PRESSED          0x01
#define KEY_1_PRESSED           0x02
#define KEY_2_PRESSED           0x03
#define KEY_3_PRESSED           0x04
#define KEY_4_PRESSED           0x05
#define KEY_5_PRESSED           0x06
#define KEY_6_PRESSED           0x07
#define KEY_7_PRESSED           0x08
#define KEY_8_PRESSED           0x09
#define KEY_9_PRESSED           0x0A
#define KEY_0_PRESSED           0x0B
#define MINUS_PRESSED           0x0C
#define EQUAL_PRESSED           0x0D
#define BACKSPACE_PRESSED       0x0E
#define TAB_PRESSED             0x0F
#define Q_PRESSED               0x10
#define W_PRESSED               0x11
#define E_PRESSED               0x12
#define R_PRESSED               0x13
#define T_PRESSED               0x14
#define Y_PRESSED               0x15
#define U_PRESSED               0x16
#define I_PRESSED               0x17
#define O_PRESSED               0x18
#define P_PRESSED               0x19
#define LBRACKET_PRESSED        0x1A
#define RBRACKET_PRESSED        0x1B
#define ENTER_PRESSED           0x1C
#define LEFT_CONTROL_PRESSED    0x1D
#define A_PRESSED               0x1E
#define S_PRESSED               0x1F
#define D_PRESSED               0x20
#define F_PRESSED               0x21
#define G_PRESSED               0x22
#define H_PRESSED               0x23
#define J_PRESSED               0x24
#define K_PRESSED               0x25
#define L_PRESSED               0x26
#define SEMICOLON_PRESSED       0x27
#define APOSTROPHE_PRESSED      0x28
#define BACKTICK_PRESSED        0x29
#define LEFT_SHIFT_PRESSED      0x2A
#define BACKSLASH_PRESSED       0x2B
#define Z_PRESSED               0x2C
#define X_PRESSED               0x2D
#define C_PRESSED               0x2E
#define V_PRESSED               0x2F
#define B_PRESSED               0x30
#define N_PRESSED               0x31
#define M_PRESSED               0x32
#define COMMA_PRESSED           0x33
#define PERIOD_PRESSED          0x34
#define SLASH_PRESSED           0x35
#define RIGHT_SHIFT_PRESSED     0x36
#define KEYPAD_ASTERISK_PRESSED 0x37
#define LEFT_ALT_PRESSED        0x38
#define SPACE_PRESSED           0x39
#define CAPSLOCK_PRESSED        0x3A
#define F1_PRESSED              0x3B
#define F2_PRESSED              0x3C
#define F3_PRESSED              0x3D
#define F4_PRESSED              0x3E
#define F5_PRESSED              0x3F
#define F6_PRESSED              0x40
#define F7_PRESSED              0x41
#define F8_PRESSED              0x42
#define F9_PRESSED              0x43
#define F10_PRESSED             0x44
#define NUMLOCK_PRESSED         0x45
#define SCROLLLOCK_PRESSED      0x46
#define KEYPAD_7_PRESSED        0x47
#define KEYPAD_8_PRESSED        0x48
#define KEYPAD_9_PRESSED        0x49
#define KEYPAD_MINUS_PRESSED    0x4A
#define KEYPAD_4_PRESSED        0x4B
#define KEYPAD_5_PRESSED        0x4C
#define KEYPAD_6_PRESSED        0x4D
#define KEYPAD_PLUS_PRESSED     0x4E
#define KEYPAD_1_PRESSED        0x4F
#define KEYPAD_2_PRESSED        0x50
#define KEYPAD_3_PRESSED        0x51
#define KEYPAD_0_PRESSED        0x52
#define KEYPAD_PERIOD_PRESSED   0x53
#define F11_PRESSED             0x57
#define F12_PRESSED             0x58

typedef struct vga_entry {
    char code;
    char attr;
} vga_entry_t;

#define VGA_TEXT_BUFFER ((vga_entry_t volatile *)0xB8000)

char dkb_scan_code_to_ascii(char code);
char dkb_get_last_scan_code();
char dkb_last_scan_code_to_ascii();
