/*
  ex1372_ArduinoNanoEsp32_USB_Keyboard_simulation.ino

  Simule un clavier, permet d'envoyer des commandes clavier, comme si on les tapait sur un clavier
  C.f. fin de : https://docs.arduino.cc/tutorials/nano-esp32/cheat-sheet/

  C.f. : http://wiki.iad.zhdk.ch/EE/3420324043/Arduino+USB+HID+Human+Interface+Devices

  #include <Keyboard.h>  me donne : Error:  HID.h: No such file or directory
  J'ai installé la bibliothèque : USBHost, cela ne change rien.
  J'ai installé la bibliothèque : EspUsbHost, cela ne change rien.

  Pour les "Scancode" du clavier suisse allemand.
  C.f. : https://www.kbdlayout.info/KBDSG/scancodes+names
  C.f. : https://aeb.win.tue.nl/linux/kbd/scancodes.html   pour des explications sur les "Scancode"
  C.f. : https://aeb.win.tue.nl/linux/kbd/scancodes-1.html  pour les Scancode standards.

  Les "Scancode" sont les codes envoyés par le clavier lorsque l'on presse une touche.
  Ils dépendent de la position des touches, pas du caractère inscrit sur la touche.
  Donc des claviers en différentes langues peuvent avoir une disposition physique identique,
  mais des caractères inscrit sur les touches différents.
  C'est la raison pour laquelle le "Scancode" à envoyer pour obtenir 
  le caractère correspondant à celui dessiné sur le clavier diffèrent d'un clavier à l'autre.
  Pour un clavier Suisse romand, voici la correspondance entre le "Scancode" et la touche ayant le caractère indiqué :
  ScanCode : 00 01 02 03 04 05 06 .. 1b 1c 1d 1e 1f 20 21 22 23 24 25 26 27 28 29 2a 2b 2c 2d 2e 2f 30 31 32 33 34 35 36 37 38 39 3a 3b 3c 3d 3e 3f
  Caractère:    --        a  b  c ..  x  z  y  1  2  3  4  5  6  7  8  9  0 ?? ?? ?? ?? ~~  ' ^^  è ""  $  <  é  à  §  ,  .  - -- -- -- -- -- -- ??
  avec SHIFT              A  B  C ..  X  Z  Y  +  "  *  ç  %  &  /  (  )  =                 ? ``  ü  !  £  >  ö  ä  °  ;  :  _
  avec ALT-GR             æ  “  ¢     »  ←  «  |  @  #  ¼  ½  ¬  |  ¢  ]  }                '' ~~  [  ]  }  \     {  ¬        ̣̣ ̣
  avec ALT-GR + SHIFT                                                                            °° ¯¯                       ˙˙

  Les caractères doublés ci-dessus sont des touches spéciales expliquées ci-dessous
         01 => ESC
         02 => left shift
         2c => touche d'espace
  ALT-GR 2d => accent aigüe       comme á é í ó ú ý
         2e => accent circonflexe comme â ê î ô û ŷ
  SHIFT  2e => accent grave       comme à è ì ò ù ỳ
  ALT-GR 2e => accent tilde       comme ã ẽ ĩ õ ũ ỹ ñ
         30 => accent trëma       comme ä ë ï ö ü ÿ
  ALT-GR+SHIFT+2e => accent dessous comme  ą˛ ę  į  ǫ    Ne m'est pas très utile !
  ALT-GR+SHIFT+2f => accent un petit rond sur un caractère comme  Å å ẙ
         On peut l'obtenir par :
         -  ALRT_GR + SHIFT + è  A
         -  par copier - coller
         -  en tapant : Shift + CTRL + U suivit de 00c5 puis ENTER.   00c5 est le unicode de Å
            C.f. : https://www.utf8-chartable.de/unicode-utf8-table.pl?number=1024
  ALT-GR+SHIFT+30 => accent petit barre sur un caractère comme  ā ē ī ō ū ȳ
  ALT-GR 38 => accent comme ạ ḅ ḍ ẹ ḥ ị   Ne m'est pas utile.
  ALT-GR+SHIFT 38 => accent comme  ȧ ḃ ċ ḋ ė ḟ ġ   Ne m'est pas utile.  Obtenir l'alphabet grec me serait plus utile.

         39 => Caps Lock  idem avec SHIFT ou ALT-GR    Il y a un décalage de 1 par rapport à ce qui est indiqué comme Scancode standard !?!
         3a => F1
         3b => F2
         3c => F3
         3d => F4
         3e => F5
         3f => F6

  Les touches  Y et Z sont inversés par rapport à celles d'un clavier américain.

  Code ASCII :
  20 21 22 23 24 25 26 27 28 29 2a 2b 2c 2d 2e 2f 30 31 .. 39 3a 3b 3c 3d 3e 3f 40 41 .. 5a 5b 5c 5d 5e 5f 60 61 .. 7a 7b 7c 7d 7e 7f
      !  "  #  $  %  &  '  (  )  *  +  ,  -  .  /  0  1 ..  9  :  ;  <  =  >  ?  @  A ..  Z  [  \  ]  ^  _  `  a ..  z  {  |  }  ~  DEL

  20 == espace
  0c == ENTER == Ctrl+M,  c'est un caractère de contrôl

  Les caractères accentués et non-ascii, sont codés en UTF-8 sur deux, trois ou 4 octets !
  Je traite ici quelques caractères codés en utf-8 sur 2 octets, les accents usuels en français.

  // ALT_GR + o => œ
  // UTF-8 == C5 93
  // Javascript : \u0153   == Unicode   
  // C.f. : https://hapax.qc.ca/conversion.fr.html

  // ALT_GR + SHIFT + O => Œ  
  // UTF-8 == C5 92
  // Javascript : \u0152   == Unicode   

  // ALT_GR + SHIFT + Q => Ω


  Alphabet grec : α β γ δ
  Obtenu avec : SHIFT+CTRL+U  03b1  enter  pour  alpha  (03b2 pour beta  etc.)
  Mais cela ne fonctionne pas avec n'importe quel éditeur de textes.
  SHIFT+CTRL+U  est un raccourcis du menu pour Sketch > Upload Using Programmer  IL NE FONCTIONNE DONC PAS ICI.

  Selon une intelligence artificielle : (Comfirmé)
  #define KEY_LEFT_CTRL    0xE0
  #define KEY_LEFT_SHIFT   0xE1
  #define KEY_LEFT_ALT     0xE2
  #define KEY_LEFT_GUI     0xE3
  #define KEY_RIGHT_CTRL   0xE4
  #define KEY_RIGHT_SHIFT  0xE5
  #define KEY_RIGHT_ALT    0xE6   // Alt Gr
  #define KEY_RIGHT_GUI    0xE7


  | Caractère | Combinaison    |
  | --------- | -------------- |
  | `@`       | AltGr + Q      |
  | `€`       | AltGr + E      |
  | `\|`      | AltGr + 7      |

  Pour programmer :
  1) Connecter B1 au ground
  2) Presser sur Reset
  3) Déconnecter B1 du ground
  4) Sketch > Upload Using Programmer
  5) Une fois le programme chargé, presser sur Reset pour démarrer le programme
  */

#include "USB.h"
#include "USBHIDKeyboard.h"
//#include <Keyboard.h>  // Error:  HID.h: No such file or directory
//#include "KeyboardLayout.h"  // C.f. : https://github.com/arduino-libraries/Keyboard/blob/master/src/KeyboardLayout_en_US.cpp

#include <keyboardLayout/KeyboardLayout_fr_CH.cpp>

USBHIDKeyboard Keyboard;

void setup() {
  //==========
  // put your setup code here, to run once:

  //Serial.begin(9600);  // Initialise la communication série à une haute vitesse.
  Serial.begin(115200);  // Initialise la communication série à une haute vitesse.
                       // La vitesse de 9600 bauds est souvent utilisée par défaut.
  Serial.println("======================");

  delay(200);

  Keyboard.begin(KeyboardLayout_fr_CH);
  //Keyboard.begin();
  USB.begin();
  } // setup

void loop() {
  //=========
  // put your main code here, to run repeatedly:
  uint8_t cIn = 0;
  uint8_t cIn2 = 0;
  int  nn = 0;

  cIn = Serial.read(); // Lecture d'un caractère disponible sur le port série

  if ( (cIn >= 32) && (cIn < 255) ) {    
    // Juste pour voir le code ASCII ou UTF-8 du caractère
    delay(300);
    Serial.println("");
    Serial.print(cIn, HEX);
    } // if

/*
  if (cIn == '|') {
    Keyboard.press(KEY_RIGHT_ALT);  // C.f. : ~/.arduino15/packages/esp32/hardware/esp32/3.3.5/libraries/USB/src/USBHIDKeyboard.h
    Keyboard.press('1');
    Keyboard.releaseAll();
    cIn = 0;
    }
  if (cIn == '¼') { // Ne fonctionne pas, car le caractère '¼' n'est pas ASCII et est codé sur deux octets en UTF-8
  if (cIn == '£') {  // Ne fonctionne pas, car  '£'  n'est pas ASCII et codé sur deux octets en UFT-8
  Mais fonctionnent avec le traitement des caractères UTF-8 ci-dessous
*/
  // Traitement des caractères UTF-8
  if (cIn == 0xc2) {
    // == UTF8 en deux octets
    while (!Serial.available()) delay(1);
    cIn = Serial.read(); // Lecture du 2eme octet
    Serial.print(" ");
    Serial.print(cIn, HEX);  // 2e octet du code UTF-8 du caractère

    if (cIn == 0xac) {
      // Le caractère  ¬  obtenu de manières suivantes :
      // ALT-GR §  ou
      // SHIFT + CTRL + U  00ac
      // C'est l'unicode 0x00ac
      // C'est codé en UTF8 par  0xc2 0xac
      // Juste pour avoir des actions spéciales.
      // Exemples à tester :
      // ¬2abcde¬msuitez¬h     après le lancement, placer le curseur dans un traitement de textes
      // ¬2¬qça alors¬q étrange ça alors !
      // ¬2¬qç¬qa alors avec des retours arrières !¬y¬y¬y¬y¬y¬y¬y¬y¬y¬y¬y en
      while (!Serial.available()) delay(1);
      cIn = Serial.read(); // Lecture de l'octet suivant
      Serial.print(" ");
      Serial.print(cIn, HEX); // Commande spéciale.

      if (cIn == '0') {
        // Affiche simplement le caractère  ¬
        cIn = 0xac;
        }
      else {
        // Différent cas, de codage que j'ai décié arbitrairement.
        if ( (cIn >= '1') && (cIn <= '9') ) {
          // Attente d'un certain nombre de secondes, pour laisser du temps à l'opérateur de changer de fenêtre.
          delay(1000 * (cIn - '0'));
          return;
          }

        // C.f. le fichier ~/.arduino/packages/esp32/ardware/esp32/3.3.5/libraries/USB/src/USBHIDKeyboard.h
        if      (cIn == 'm') cIn = KEY_RETURN;
        else if (cIn == 'h') cIn = KEY_BACKSPACE;
        else if (cIn == 'i') cIn = KEY_TAB;
        else if (cIn == 'p') cIn = KEY_DELETE;
        else if (cIn == 'q') cIn = KEY_CAPS_LOCK;
        else if (cIn == 'r') cIn = KEY_NUM_LOCK;
        else if (cIn == 's') cIn = KEY_PAGE_UP;
        else if (cIn == 't') cIn = KEY_PAGE_DOWN;
        else if (cIn == 'u') cIn = KEY_HOME;
        else if (cIn == 'v') cIn = KEY_END;
        else if (cIn == 'w') cIn = KEY_UP_ARROW;
        else if (cIn == 'x') cIn = KEY_DOWN_ARROW;
        else if (cIn == 'y') cIn = KEY_LEFT_ARROW;
        else if (cIn == 'z') cIn = KEY_RIGHT_ARROW;
        else cIn = 0;
        // On pourrait encore en ajouter beaucoup, à voir selon les besoin...

        if (cIn != 0) { Keyboard.press(cIn);  Keyboard.releaseAll(); }
        return;
        }
      } // Cas spécial du caractère  ¬

    if ( (cIn >= 0xa1 ) && (cIn < 0xa0+32 ) ) {
      nn = 2 * (cIn - 0xa0); // défini les touches à presser correspondant au caractère utf-8 : (0xc3 ; cIn)
      cIn = KeyboardLayout_fr_CH_utf8_c2[nn];
      if (cIn == 0) return; // Caractère non accessible sur un clavier suisse romand
      if (cIn & SHIFT)  Keyboard.press(KEY_LEFT_SHIFT); // equivalent à : Keyboard.pressRaw(0xe1);  SHIFT  == 0x80
      if (cIn & ALT_GR) Keyboard.press(KEY_RIGHT_ALT);  // equivalent à : Keyboard.pressRaw(0xe6);  ALT_GR == 0x40

      if ( (cIn == SHIFT) || (cIn == ALT_GR) || (cIn == SHIFT + ALT_GR) ) {
        // Caractère que l'on obtient directement au clavier, sans touche muette. Exemple ALT_GR + a == æ  ALT_GR + SHIFT + a = Æ
        cIn2 = KeyboardLayout_fr_CH_utf8_c2[nn+1]; // Caractère qui sera accentué
        Keyboard.press(cIn2);
        Keyboard.releaseAll();
        return;
        }

      cIn2 = cIn & 0x3f; // Enlève le modifier  SHIFT  ou  ALT-GR
      Keyboard.pressRaw(cIn2); // Touche muette qui donnera l'accent au caractère
      Keyboard.releaseAll();
      cIn2 = KeyboardLayout_fr_CH_utf8_c2[nn+1]; // Caractère qui sera accentué
      if (cIn2 > 1) Keyboard.press(cIn2);
      Keyboard.releaseAll();
      return;
      }
    } // if (cIn == 0xc2)
  else if (cIn == 0xc3) {
    // == UTF8 en deux octets
    while (!Serial.available()) delay(1);
    cIn = Serial.read(); // Lecture du 2eme octet
    Serial.print(" ");
    Serial.print(cIn, HEX);  // 2e octet du code UTF-8 du caractère

      if ( (cIn >= 0x80 ) && (cIn < 0x80+64 ) ) {
        nn = 2 * (cIn - 0x80); // défini les touches à presser correspondant au caractère utf-8 : (0xc3 ; cIn)
        cIn = KeyboardLayout_fr_CH_utf8_c3[nn];
        if (cIn == 0) return; // Caractère non accessible sur un clavier suisse romand
        if (cIn & SHIFT)  Keyboard.press(KEY_LEFT_SHIFT); // equivalent à : Keyboard.pressRaw(0xe1);  SHIFT  == 0x80
        if (cIn & ALT_GR) Keyboard.press(KEY_RIGHT_ALT);  // equivalent à : Keyboard.pressRaw(0xe6);  ALT_GR == 0x40

        if ( (cIn == SHIFT) || (cIn == ALT_GR) || (cIn == SHIFT + ALT_GR) ) {
          // Caractère que l'on obtient directement au clavier, sans touche muette. Exemple ALT_GR + a == æ  ALT_GR + SHIFT + a = Æ
          cIn2 = KeyboardLayout_fr_CH_utf8_c3[nn+1]; // Caractère qui sera accentué
          Keyboard.press(cIn2);
          Keyboard.releaseAll();
          return;
          }

        cIn2 = cIn & 0x3f; // Enlève le modifier  SHIFT  ou  ALT-GR
        Keyboard.pressRaw(cIn2); // Touche muette qui donnera l'accent au caractère
        Keyboard.releaseAll();
        cIn2 = KeyboardLayout_fr_CH_utf8_c3[nn+1]; // Caractère qui sera accentué
        Keyboard.press(cIn2);
        Keyboard.releaseAll();
        cIn = 0;
        return;
        }
    } // if (cIn == 0xc3)
  else if (cIn == 0xc5) {
    // == UTF8 en deux octets
    // Juste pour traiter les deux caractères :
    // Œ  obtenu par ALT_GR + Shift + O
    // œ  obtenu par ALT_GR + o
    while (!Serial.available()) delay(1);
    cIn = Serial.read(); // Lecture du 2eme octet
    Serial.print(" ");
    Serial.print(cIn, HEX);  // 2e octet du code UTF-8 du caractère

    if (cIn == 0x92) {
      // == Œ
      cIn = 'O';
      Keyboard.press(KEY_RIGHT_ALT);  // C.f. : USBHIDKeyboard.h
      Keyboard.press(KEY_LEFT_SHIFT);  // C.f. : USBHIDKeyboard.h
      Keyboard.press(cIn);
      Keyboard.releaseAll();
      return;
      }

    if (cIn == 0x93) {
      // == œ
      cIn = 'o';
      Keyboard.press(KEY_RIGHT_ALT);  // C.f. : USBHIDKeyboard.h
      Keyboard.press(cIn);
      Keyboard.releaseAll();
      return;
      }

    } // if (cIn == 0xc5)

/*
  // Aciens essais, gardé pour information.
  if (cIn == 0xc2) {
    // == UTF8 en deux octets
    cIn = Serial.read(); // Lecture du 2eme octet
    Serial.print(" ");
    Serial.print(cIn, HEX);

    if (cIn == 0xa7) {
      // == §
      cIn = 0x35;
      Keyboard.pressRaw(cIn);
      Keyboard.releaseRaw(cIn);
      cIn = 0;
      }
    if (cIn == 0xb0) {
      // == °
      cIn = 0x35;
      Keyboard.press(KEY_LEFT_SHIFT);  // C.f. : USBHIDKeyboard.h
      Keyboard.pressRaw(cIn);
      Keyboard.releaseRaw(cIn);
      Keyboard.releaseAll();
      cIn = 0;
      }
    } // if (cIn == 0xc2)

  if (cIn == 0xc3) {
    if (cIn == 0xa7) {
      // == ç
      Keyboard.press(KEY_LEFT_SHIFT);  // C.f. : USBHIDKeyboard.h
      Keyboard.press('4');
      Keyboard.releaseAll();
      cIn = 0;
      }
    if (cIn == 0xa9) {
      // == é
      cIn = 0x33;
      Keyboard.pressRaw(cIn);
      Keyboard.releaseRaw(cIn);
      cIn = 0;
      }
    if (cIn == 0xa0) {
      // == à
      cIn = 0x34;
      Keyboard.pressRaw(cIn);
      Keyboard.releaseRaw(cIn);
      cIn = 0;
      }
    } // if (cIn == 0xc3)
*/
  if ( (cIn >= 32) && (cIn < 128) ) Keyboard.print((char)cIn);
  } // loop
