#pragma once

// Optional integration with locple/LCDI2C_Multilingual. No new dependency for
// users of existing display adapters.
#include <base/LCDI2C.h>
#include <base/LCDI2C_Table.h>
#include <ROM/Generic.h>
#include <ROM/Latin.h>
#include <ROM/Russian.h>
#include <ROM/RussianLatin.h>
#include "CharacterDisplayInterface.h"

namespace lcdmenu {
struct Utf8Unit {
    uint32_t code;
    uint8_t bytes;
};

// Validate before decoding; truncated or invalid bytes consume one cell.
// Supplementary-plane scalars consume one cell and map to the fallback glyph.
inline Utf8Unit decodeUtf8(const char* text) {
    const auto lead = static_cast<uint8_t>(*text);
    if (lead < 0x80) return {lead, static_cast<uint8_t>(lead ? 1 : 0)};
    uint8_t n = lead >= 0xC2 && lead <= 0xDF ? 2 :
                lead >= 0xE0 && lead <= 0xEF ? 3 :
                lead >= 0xF0 && lead <= 0xF4 ? 4 : 0;
    if (!n) return {0xFFFD, 1};
    uint32_t code = lead & (0x7F >> n);
    for (uint8_t i = 1; i < n; ++i) {
        uint8_t byte = static_cast<uint8_t>(text[i]);
        if ((byte & 0xC0) != 0x80) return {0xFFFD, 1};
        code = (code << 6) | (byte & 0x3F);
    }
    if ((n == 2 && code < 0x80) || (n == 3 && code < 0x800) ||
        (n == 4 && code < 0x10000) || (code >= 0xD800 && code <= 0xDFFF) ||
        code > 0x10FFFF) return {0xFFFD, 1};
    return {code, n};
}
}

// A one-cell ROM-only adapter: call the underlying raw LCDI2C driver after
// encoding Unicode. Never allocate CGRAM slots (reserved for menu icons).
// Use NFC text and the table matching the actual display's character ROM.
// Do not mix the multilingual driver's automatic print/wrapping API with
// this adapter's positioning while the menu owns the display.
class LCDI2C_ROMAdapter : public CharacterDisplayInterface {
  private:
    LCDI2C* lcd;
    const ROMCharacterType* table;
    uint8_t count;

  public:
    LCDI2C_ROMAdapter(LCDI2C* lcd, const ROMCharacterType* table, uint8_t count)
        : lcd(lcd), table(table), count(count) {}

    void begin() override { lcd->init(); lcd->clear(); lcd->backlight(); }
    void clear() override { lcd->clear(); }
    void show() override { lcd->display(); lcd->backlight(); }
    void hide() override { lcd->noDisplay(); lcd->noBacklight(); }
    void setBacklight(bool enabled) override { lcd->setBacklight(enabled); }
    void setCursor(uint8_t col, uint8_t row) override { lcd->setCursor(col, row); }
    void createChar(uint8_t id, uint8_t* c) override { lcd->createChar(id, c); }
    void drawBlinker() override { lcd->blink(); }
    void clearBlinker() override { lcd->noBlink(); }

    void draw(uint8_t byte) override { lcd->write(byte); }

    uint8_t textUnitSize(const char* text) const override {
        return lcdmenu::decodeUtf8(text).bytes;
    }
    void drawTextUnit(const char* text) override {
        const uint32_t code = lcdmenu::decodeUtf8(text).code;
        if (code >= 0x20 && code <= 0x7D) {
            draw(static_cast<uint8_t>(code));
            return;
        }
        uint8_t glyph = code <= 0xFFFF && code != 0xFFFD ?
            getROMCharacter(static_cast<uint16_t>(code), table, count) : NOTFOUND;
        // Never emit CGRAM indices for text or the reserved not-found value.
        draw(glyph < 0x10 || glyph == NOTFOUND ? static_cast<uint8_t>('?') : glyph);
    }
    void draw(const char* text) override {
        while (*text) {
            drawTextUnit(text);
            text += textUnitSize(text);
        }
    }
};
