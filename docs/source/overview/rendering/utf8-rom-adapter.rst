UTF-8 on character LCDs
=======================

Use ``LCDI2C_ROMAdapter`` to display UTF-8 menu labels and read-only values
on an I2C character LCD. It maps characters to glyphs already in your
display's character ROM. Existing display adapters are unchanged.

Before you start
----------------

#. Install LcdMenu and
   `LiquidCrystal I2C Multilingual <https://github.com/locple/LCDI2C_Multilingual>`_.
   The multilingual library provides the ``LCDI2C`` driver and ROM tables.
#. Check the LCD controller's datasheet for its character ROM. Choose a
   table that matches the hardware, not just the language of your menu.
#. Save your sketch as UTF-8. Use precomposed characters such as ``ü``
   rather than a base letter followed by a separate accent.

Example: German menu labels
---------------------------

This sketch uses a 16-column, two-row I2C LCD with a compatible Latin ROM.
Change the I2C address, dimensions, and cursor character codes to match
your display. The example uses serial keyboard input at 9600 baud.

.. code-block:: cpp

    #include <LcdMenu.h>
    #include <MenuScreen.h>
    #include <display/LCDI2C_ROMAdapter.h>
    #include <input/KeyboardAdapter.h>
    #include <renderer/CharacterDisplayRenderer.h>

    LCDI2C lcd(0x27, 16, 2);
    LCDI2C_ROMAdapter display(&lcd, LatinROMLetters, LatinROMLetterNum);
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

Choosing a different ROM
------------------------

Pass the table and its corresponding letter count to ``LCDI2C_ROMAdapter``.
Besides ``LatinROMLetters``, the multilingual library provides tables such as
``GenericROMLetters``, ``RussianROMLetters``, and ``RussianLatinROMLetters``.

If letters appear as the wrong symbols, check that your table matches the
display. Characters without a supported glyph appear as ``?``. For example,
the Latin table does not include ``ß``.

What this adapter supports
--------------------------

- Menu labels and read-only values are clipped and scrolled by display
  cells rather than UTF-8 bytes.
- Each character must fit in a single ROM cell. The adapter does not
  create custom glyphs, combine accents, or compose multi-cell characters.
- Use ASCII for editable input and widget values. UTF-8 text editing is
  not supported.
- Formatted values produced by ``ITEM_VALUE`` use the existing 63-byte text
  buffer limit (excluding the terminator). Keep formatted UTF-8 values within
  this limit to avoid truncating a multibyte character.
- Let LcdMenu manage the display while the menu is active. The driver's
  automatic printing can move the cursor out of position.
