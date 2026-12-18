# UTF-8 labels and fixed text on ROM-based character LCDs

This experimental opt-in adapter works with LCDI2C_Multilingual 2.1.0
(tested against commit f2eed95c2c6a7b76e1029e23fbf828a1afc2d8c7).
Existing LiquidCrystal_I2C and other adapters keep their original byte semantics.

Use the table for the actual controller ROM, not merely the language of the menu.
The example below assumes a European/Latin ROM, not a generic HD44780 A00.
Check the controller datasheet. In particular, the Latin table does not contain
every Latin-1 character (for instance, ß is absent).

```cpp
#include <display/LCDI2C_ROMAdapter.h>
#include <renderer/CharacterDisplayRenderer.h>
#include <LcdMenu.h>
#include <MenuScreen.h>
#include <input/KeyboardAdapter.h>

LCDI2C lcd(0x27, 16, 2);
LCDI2C_ROMAdapter display(&lcd, LatinROMLetters, LatinROMLetterNum);
// Latin ROM arrow glyphs differ from the generic Japanese ROM defaults.
CharacterDisplayRenderer renderer(&display, 16, 2, 0xC7, 0xC8);
LcdMenu menu(renderer);

KeyboardAdapter keyboard(&menu, &Serial);
MENU_SCREEN(mainScreen, mainItems,
    ITEM_BASIC("Kühlung"),
    ITEM_BASIC("Temperatur"),  // codespell:ignore temperatur
    ITEM_BASIC("Menü"));

void setup() {
    Serial.begin(9600);
    renderer.begin();
    menu.setScreen(mainScreen);
}
void loop() {
    keyboard.observe();
}
```

Other single-cell ROM tables include GenericROMLetters, RussianROMLetters and
RussianLatinROMLetters, with corresponding counts. Text that has no ROM mapping,
malformed bytes, and supplementary-plane code points render as '?'. Printable
ASCII characters 0x20 through 0x7D retain raw bytes, as in the upstream driver.
Use the Unicode arrow characters for ROM arrow mappings when needed.

The renderer measures, scrolls and truncates fixed text in LCD cells. It does
not allocate extra CGRAM (slots 0/1 remain available to menu scroll arrows).
The adapter uses raw LCDI2C writes and the upstream ROM table lookup, not
LCDI2C_UTF8's automatic wrapping/printing, which maintains its own cursor.
Avoid mixing automatic printing with the menu-owned display.

Scope: one Unicode scalar per cell, no combining normalization, no multi-cell
Katakana composition, no CGRAM synthesis, and no UTF-8 text-input editing
(the input widgets remain byte oriented). This is not general Unicode support.
Label and read-only value display are supported; ASCII widget values remain
the supported editing path.

## Host regression test

Clone the required multilingual revision and set MULTILINGUAL_SRC to its src
directory. From this checkout run:

```sh
MULTILINGUAL_SRC=/path/to/LCDI2C_Multilingual/src bash .scripts/utf8_host/test_utf8.sh
```

The host test compiles the actual renderer and the upstream ROM table
implementation with a mock LCD driver and Arduino headers, and runs address
and undefined-behavior sanitizers. Hardware I2C timing, real controller ROM,
and the complete Arduino/Wokwi suite are not covered.
