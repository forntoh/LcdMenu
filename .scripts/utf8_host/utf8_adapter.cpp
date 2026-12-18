#include <cassert>
#include <cctype>
#include <vector>
#include <display/LCDI2C_ROMAdapter.h>
#include <renderer/CharacterDisplayRenderer.h>
#include <MenuItem.h>
#include <ItemInput.h>

static std::vector<uint8_t> bytes;
static uint8_t row, col;
LCDI2C::LCDI2C(uint8_t, uint8_t, uint8_t) {}
size_t LCDI2C::write(uint8_t value) { bytes.push_back(value); ++col; return 1; }
void LCDI2C::setCursor(uint8_t x, uint8_t y) { col = x; row = y; }
void LCDI2C::init() {}
void LCDI2C::clear() {}
void LCDI2C::display() {}
void LCDI2C::noDisplay() {}
void LCDI2C::blink() {}
void LCDI2C::noBlink() {}
void LCDI2C::backlight() {}
void LCDI2C::noBacklight() {}
void LCDI2C::setBacklight(uint8_t) {}
void LCDI2C::createChar(uint8_t, uint8_t[]) {}

class FocusedRenderer : public CharacterDisplayRenderer {
public:
  FocusedRenderer(CharacterDisplayInterface* d) : CharacterDisplayRenderer(d, 6, 2, '>', '<', nullptr, nullptr) {}
  void focus(uint8_t shift) { hasFocus = true; viewShift = shift; moveCursor(0,0); }
  void unfocus() { hasFocus = false; viewShift = 0; moveCursor(0,0); }
};

class TestInput : public ItemInput {
public:
    TestInput(const char* text, char* value) : ItemInput(text, value, nullptr) {}
    using ItemInput::draw;
};

class PlainDisplay : public CharacterDisplayInterface {
public:
    void begin() override {}
    void clear() override {}
    void show() override {}
    void hide() override {}
    void draw(uint8_t b) override { bytes.push_back(b); }
    void draw(const char*) override {}
    void setCursor(uint8_t, uint8_t) override {}
    void setBacklight(bool) override {}
    void createChar(uint8_t, uint8_t*) override {}
    void drawBlinker() override {}
    void clearBlinker() override {}
};

int main() {
    LCDI2C lcd(0x27,6,2);
    LCDI2C_ROMAdapter adapter(&lcd, LatinROMLetters, LatinROMLetterNum);
    FocusedRenderer renderer(&adapter);
    assert(renderer.textLength(u8"äöü") == 3);
    assert(renderer.textLength(u8"A🌍B") == 3);
    assert(renderer.textLength("\xE2") == 1);
    assert(renderer.textLength("\xC0\xAF") == 2);
    assert(renderer.textLength("\xED\xA0\x80") == 3);
    assert(renderer.textLength("\xF4\x90\x80\x80") == 4);

    renderer.focus(0);
    renderer.drawItem(u8"äö", "X", true);
    assert((bytes == std::vector<uint8_t>{'>',0x84,0x94,':','X',' '}));
    bytes.clear();
    renderer.focus(1);
    renderer.drawItem(u8"äö", "XY", true);
    assert((bytes == std::vector<uint8_t>{'>',0x94,':','X','Y',' '}));
    bytes.clear();
    renderer.focus(3);
    renderer.drawItem(u8"äö", "XY", true);
    assert((bytes == std::vector<uint8_t>{'>','X','Y',' ',' ',' '}));
    bytes.clear();
    renderer.focus(0);
    renderer.drawItem(u8"äöüÄÖÜ", nullptr, true);
    assert((bytes == std::vector<uint8_t>{'>',0x84,0x94,0x81,0x8E,0x99}));
    bytes.clear();
    adapter.draw(u8"A🌍B");
    adapter.draw(static_cast<uint8_t>(0));
    adapter.draw(static_cast<uint8_t>(1));
    assert((bytes == std::vector<uint8_t>{'A','?','B',0,1}));
    bytes.clear();
    adapter.draw("\xE2");
    assert((bytes == std::vector<uint8_t>{'?'}));
    bytes.clear();

    assert(renderer.textLength(nullptr) == 0);
    renderer.focus(0);
    renderer.drawItem(nullptr, "X", true);
    assert((bytes == std::vector<uint8_t>{'>',':','X',' ',' ',' '}));
    bytes.clear();
    renderer.unfocus();
    renderer.drawItem(nullptr, nullptr, true);
    assert((bytes == std::vector<uint8_t>{' ',' ',' ',' ',' ',' '}));
    bytes.clear();
    renderer.drawItem(nullptr, "X", true);
    assert((bytes == std::vector<uint8_t>{' ',':','X',' ',' ',' '}));
    bytes.clear();

    // Six columns minus cursor, label and colon leave three value cells.
    char utf8Value[] = u8"äöüÄ";
    TestInput input("A", utf8Value);
    renderer.focus(0);
    input.draw(&renderer);
    assert((bytes == std::vector<uint8_t>{'>','A',':',0x84,0x94,0x81}));
    bytes.clear();
    char asciiValue[] = "ABCD";
    TestInput asciiInput("A", asciiValue);
    asciiInput.draw(&renderer);
    assert((bytes == std::vector<uint8_t>{'>','A',':','A','B','C'}));
    bytes.clear();

    // Another row may be edited while this input is drawn. It must still
    // display its full UTF-8 value without clipping at a byte boundary.
    MenuItem::beginEdit();
    renderer.unfocus();
    input.draw(&renderer);
    assert((bytes == std::vector<uint8_t>{' ','A',':',0x84,0x94,0x81}));
    bytes.clear();
    renderer.focus(0);
    asciiInput.draw(&renderer);
    assert((bytes == std::vector<uint8_t>{'<','A',':','A','B','C'}));
    bytes.clear();
    MenuItem::endEdit();

    PlainDisplay plain;
    FocusedRenderer legacy(&plain);
    legacy.focus(0);
    legacy.drawItem("ABCDEF", nullptr, true);
    assert((bytes == std::vector<uint8_t>{'>','A','B','C','D','E'}));
    assert(legacy.textLength(u8"ä") == 2);
    bytes.clear();
    asciiInput.draw(&legacy);
    assert((bytes == std::vector<uint8_t>{'>','A',':','A','B','C'}));
}
