/*
 * Swiss french keyboard layout.
 */

#include "KeyboardLayout.h"

// Repris de :  fr_FR keys
//#define KEY_SUPERSCRIPT_TWO (0x88 + 0x35)
//#define KEY_E_ACUTE         (0x88 + 0x1f)
//#define KEY_E_GRAVE         (0x88 + 0x24)
//#define KEY_C_CEDILLA       (0x88 + 0x26)
//#define KEY_A_GRAVE         (0x88 + 0x27)
//#define KEY_CIRCUMFLEX      (0x88 + 0x2f)
//#define KEY_U_GRAVE         (0x88 + 0x34)

//extern const uint8_t KeyboardLayout_fr_CH[128] PROGMEM = {
const uint8_t KeyboardLayout_fr_CH[128] PROGMEM = {
  0x00,  // NUL
  0x00,  // SOH     a
  0x00,  // STX      b
  0x00,  // ETX       c
  0x00,  // EOT        d
  0x00,  // ENQ         e
  0x00,  // ACK          f
  0x00,  // BEL           g
  0x2a,  // BS  Backspace  h
  0x2b,  // TAB Tab       i
  0x28,  // LF  Enter    j
  0x00,  // VT          k
  0x00,  // FF         l
  0x00,  // CR        m
  0x00,  // SO       n
  0x00,  // SI      o
  0x00,  // DEL    p
  0x00,  // DC1   q
  0x00,  // DC2   r
  0x00,  // DC3   s
  0x00,  // DC4   t
  0x00,  // NAK   u
  0x00,  // SYN   v
  0x00,  // ETB   w
  0x00,  // CAN   w
  0x00,  // EM    y
  0x00,  // SUB   z
  0x00,  // ESC
  0x00,  // FS
  0x00,  // GS
  0x00,  // RS
  0x00,  // US
  // SHIFT  == 0x80
  // ALT_GR == 0x40
   0x2c,           // ' '  0x20 == 32
   0x30 | SHIFT,   // !
   0x1f | SHIFT,   // "
   0x20 | SHIFT,   // #
   0x31,           // $
   0x22 | SHIFT,   // %
   0x23 | SHIFT,   // &
   0x2d,           // '
   0x25 | SHIFT,   // (
   0x26 | SHIFT,   // )
   0x20 | SHIFT,   // *
   0x1e | SHIFT,   // +
   0x36,           // ,
   0x38,           // -
   0x37,           // .
   0x24 | SHIFT,   // /
   0x27,           // 0  0x30 == 48
   0x1e,           // 1
   0x1f,           // 2
   0x20,           // 3
   0x21,           // 4
   0x22,           // 5
   0x23,           // 6
   0x24,           // 7
   0x25,           // 8
   0x26,           // 9
   0x37 | SHIFT,   // :
   0x36 | SHIFT,   // ;
   0x32,           // <
   0x27 | SHIFT,   // =
   0x32 | SHIFT,   // >
   0x2d | SHIFT,   // ?
   0x1f | ALT_GR,  // @  0x40 == 64
   0x04 | SHIFT,   // A
   0x05 | SHIFT,   // B
   0x06 | SHIFT,   // C
   0x07 | SHIFT,   // D
   0x08 | SHIFT,   // E
   0x09 | SHIFT,   // F
   0x0a | SHIFT,   // G
   0x0b | SHIFT,   // H
   0x0c | SHIFT,   // I
   0x0d | SHIFT,   // J
   0x0e | SHIFT,   // K
   0x0f | SHIFT,   // L
   0x10 | SHIFT,   // M
   0x11 | SHIFT,   // N
   0x12 | SHIFT,   // O
   0x13 | SHIFT,   // P  0x50 == 80
   0x14 | SHIFT,   // Q
   0x15 | SHIFT,   // R
   0x16 | SHIFT,   // S
   0x17 | SHIFT,   // T
   0x18 | SHIFT,   // U
   0x19 | SHIFT,   // V
   0x1a | SHIFT,   // W
   0x1b | SHIFT,   // X
   0x1d | SHIFT,   // Y
   0x1c | SHIFT,   // Z
   0x2f | ALT_GR,  // [
   0x32 | ALT_GR,  // \  bslash
   0x30 | ALT_GR,  // ]
   0x2e | SHIFT,   // ^
   0x38 | SHIFT,   // _
   0x2e | SHIFT,   // `  accent grave like è
   0x04,           // a   0x61 == 97
   0x05,           // b
   0x06,           // c
   0x07,           // d
   0x08,           // e
   0x09,           // f
   0x0a,           // g
   0x0b,           // h
   0x0c,           // i
   0x0d,           // j
   0x0e,           // k
   0x0f,           // l
   0x10,           // m
   0x11,           // n
   0x12,           // o
   0x13,           // p  0x70 == 112
   0x14,           // q
   0x15,           // r
   0x16,           // s
   0x17,           // t
   0x18,           // u
   0x19,           // v
   0x1a,           // w
   0x1b,           // x
   0x1d,           // y
   0x1c,           // z
   0x34 | ALT_GR,  // {
   0x1e | ALT_GR,  // |
   0x31 | ALT_GR,  // }
   0x2e | ALT_GR,  // ~  accent tilde like ñ
  0x00            //  DEL  0x7f == 127
};
// The complete ASCII code is generated here.
// For more characters, UTF-8 has to be used.
// 0c2f => è
// 0x2f | 0xc0  => ° à mettre au-dessus d'un caractère, comme :
//                 å  ů  ẙ  
// 0x30 | 0xc0  => ~ à mettre au-dessus d'un caractère :
//                 ā  ē  ī  ō  ū  ȳ,  mais pas  ñ !?!
// 0x03 => rien
// 0x30 => " du trëma  de ä ë ï ö ü 
// 0x31 => $
// 0x32 => <
// 0x33 => é
// 0x34 => à
// 0x35 => §
// 0x35 | SHIFT => °
// 0x36 => 
// 0x37 => .
// 0x38 => -
// 0x39 => Caps-Look
// 0x3a => Un caractère de contrôle qui ouvre un menu
//         Voir File > Keyboard shortcut
// 0x3b =>  rien
// 0x3c =>  rien
// 0x3d =>  
// 0x3e =>  Ouvre un menu
// 0x3f =>  rien

// To treat some UTF-8 coded characters
// C.f. : https://www.utf8-chartable.de/unicode-utf8-table.pl?number=1024 
const uint8_t KeyboardLayout_fr_CH_utf8_c3[2*64] PROGMEM = {  
  0x2e | SHIFT  ,'A'          ,  // À grave
  0x2d | ALT_GR ,'A'          ,  // Á aigüe
  0x2e          ,'A'          ,  // Â circonflex
  0x2e | ALT_GR ,'A'          ,  // Ã tilde
  0x30          ,'A'          ,  // Ä trëma
  ALT_GR | SHIFT ,'A'          ,  // Å rond, accessible sur un clavier suisse romand, aussi avec Ctrl+Shift+U 00c5  => Å
  ALT_GR | SHIFT ,'A'         ,  // Æ
  0x00          ,'4'          ,  // Ç, non accessible sur un clavier suisse romand, sauf avec  Caps-Lock + ç
  0x2e | SHIFT  ,'E'          ,  // È grave
  0x2d | ALT_GR ,'E'          ,  // É aigüe
  0x2e          ,'E'          ,  // Ê circonflex
  0x2e | ALT_GR ,'E'          ,  // Ẽ tilde
  0x2e | SHIFT  ,'I'          ,  // Ì grave
  0x2d | ALT_GR ,'I'          ,  // Í aigüe
  0x2e          ,'I'          ,  // Î circonflex
  0x30          ,'I'          ,  // Ï trëma
  0X00          ,'D'          ,  // Ð          // 0x90 = 0x80 + 16
  0x2e | ALT_GR ,'N'          ,  // Ñ tilde
  0x2e | SHIFT  ,'O'          ,  // Ò grave
  0x2d | ALT_GR ,'O'          ,  // Ó aigüe
  0x2e          ,'O'          ,  // Ô circonflex
  0x2e | ALT_GR ,'O'          ,  // Õ tilde
  0x30          ,'O'          ,  // Ö trëma
  ALT_GR | SHIFT ,','         ,  // ×   Multiplication sign
  0X00          ,' '          ,  // Ø
  0x2e | SHIFT  ,'U'          ,  // Ù grave
  0x2d | ALT_GR ,'U'          ,  // Ú aigüe
  0x2e          ,'U'          ,  // Û circonflex
  0x30          ,'U'          ,  // Ü trëma
  0x2d | ALT_GR ,'Y'          ,  // Ý aigüe
  ALT_GR | SHIFT ,'P'         ,  // þ
  ALT_GR         ,'s'         ,  // ß
  0x2e | SHIFT  ,'a'          ,  // à grave   // 0xa0 = 0x80 + 32
  0x2d | ALT_GR ,'a'          ,  // á aigüe
  0x2e          ,'a'          ,  // â circonflex
  0x2e | ALT_GR ,'a'          ,  // ã tilde
  0x30          ,'a'          ,  // ä trëma
  ALT_GR | SHIFT ,'a'          ,  // å rond, accessible sur un clavier suisse romand, aussi avec Ctrl+Shift+U 00c5  => Å
  ALT_GR        ,'a'          ,  // æ
  SHIFT         ,'4'          ,  // ç
  0x2e | SHIFT  ,'e'          ,  // è grave
  0x2d | ALT_GR ,'e'          ,  // é aigüe
  0x2e          ,'e'          ,  // ê circonflex
  0x2e | ALT_GR ,'e'          ,  // ẽ tilde
  0x2e | SHIFT  ,'i'          ,  // ì grave
  0x2d | ALT_GR ,'i'          ,  // í aigüe
  0x2e          ,'i'          ,  // î circonflex
  0x30          ,'i'          ,  // ï trëma
  0X00          ,' '          ,  // ð        // 0xb0 = 0x80 + 48
  0x2e | ALT_GR ,'n'          ,  // ñ tilde
  0x2e | SHIFT  ,'o'          ,  // ò grave
  0x2d | ALT_GR ,'o'          ,  // ó aigüe
  0x2e          ,'o'          ,  // ô circonflex
  0x2e | ALT_GR ,'o'          ,  // õ tilde
  0x30          ,'o'          ,  // ö trëma  
  ALT_GR | SHIFT ,'.'         ,  // ÷   Divisin sign
  0X00          ,' '          ,  // ø
  0x2e | SHIFT  ,'u'          ,  // ù grave
  0x2d | ALT_GR ,'u'          ,  // ú aigüe
  0x2e          ,'u'          ,  // û circonflex
  0x30          ,'u'          ,  // ü trëma
  0x2d | ALT_GR ,'y'          ,  // ý aigüe
  ALT_GR | SHIFT ,'p'         ,  // þ	c3 be	LATIN SMALL LETTER THORN
  0x30          ,'y'             // ÿ trëma  // 0xbf = 0x80 + 63  Last code
};
// ¢
// ALT_GR + o => œ  ;  ALT_GR + SHIFT + O => Œ  ;  ALT_GR + SHIFT + Q => Ω
// UTF-8 == C5 93 0A
// Javascript : \u0153
// C.f. : https://hapax.qc.ca/conversion.fr.html

// C.f: : https://www.utf8-chartable.de/unicode-utf8-table.pl?number=1024
const uint8_t KeyboardLayout_fr_CH_utf8_c2[2*32] PROGMEM = {  
  0x00          ,'x'          ,  //   // 0xa0 = 0xa0 + 0
  ALT_GR | SHIFT ,'1'         ,  // ¡  Point d'exclamation inversé
  ALT_GR        ,'c'          ,  // ¢	c2 a2	CENT SIGN
  SHIFT         ,'$'          ,  // £
  0x00          ,' '          ,  // 
  0x00          ,' '          ,  // 
  ALT_GR | SHIFT ,'<'         ,  // ¦  c2 a6  BROKEN BAR
  0x35          ,0x01         ,  // §
  0x30          ,' '          ,  // "
  ALT_GR | SHIFT ,'c'         ,  // ©	c2 a9	COPYRIGHT SIGN
  0x00          ,' '          ,  // 
  ALT_GR        ,'y'          ,  // «
  0x35 | ALT_GR ,0x01         ,  // ¬  == ALT_GR + §  ;  UTF-8 == c2 ac  ;  UNICODE == 00ac   ;  keyboard == SHIFT + CTRL + U  00ac
  0x00          ,'x'          ,  // 
  ALT_GR | SHIFT ,'r'         ,  // ®	c2 ae	REGISTERED SIGN
  0x00          ,' '          ,  // 
  0x35 | SHIFT  ,0x01         ,  // °  DEGREE SIGN   // 0xb0 = 0xa0 + 16
  ALT_GR | SHIFT ,'9'         ,  // ±
  0x00          ,' '          ,  // 
  0x00          ,' '          ,  // 
  0x00          ,' '          ,  // 
  ALT_GR        ,'m'          ,  // µ
  ALT_GR        ,'r'          ,  // ¶
  ALT_GR        ,'.'          ,  // ·  MIDDLE DOT
  0x00          ,' '          ,  // 
  0x00          ,' '          ,  // 
  0x00          ,' '          ,  // º	c2 ba	MASCULINE ORDINAL INDICATOR
  ALT_GR        ,'x'          ,  // »	c2 bb	RIGHT-POINTING DOUBLE ANGLE QUOTATION MARK
  ALT_GR        ,'4'          ,  // ¼
  ALT_GR        ,'5'          ,  // ½
  0x00          ,' '          ,  // ¾
  ALT_GR | SHIFT, '?'            // ¿  // 0xbf = 0xa0 + 31  Last code
};

