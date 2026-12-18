#include "CharacterDisplayRenderer.h"
#include "MenuItem.h"

CharacterDisplayRenderer::CharacterDisplayRenderer(
    CharacterDisplayInterface* display,
    const uint8_t maxCols,
    const uint8_t maxRows,
    const uint8_t cursorIcon,
    const uint8_t editCursorIcon,
    uint8_t* upArrow,
    uint8_t* downArrow)
    : MenuRenderer(display, maxCols, maxRows),
      upArrow(upArrow),
      downArrow(downArrow),
      cursorIcon(cursorIcon),
      editCursorIcon(editCursorIcon),
      availableColumns(maxCols - (upArrow != NULL || downArrow != NULL ? 1 : 0)) {}

CharacterDisplayRenderer::~CharacterDisplayRenderer() {
    delete[] upArrow;
    delete[] downArrow;
}

void CharacterDisplayRenderer::begin() {
    MenuRenderer::begin();
    if (upArrow != NULL && downArrow != NULL) {
        static_cast<CharacterDisplayInterface*>(display)->createChar(0, upArrow);
        static_cast<CharacterDisplayInterface*>(display)->createChar(1, downArrow);
    }
}

void CharacterDisplayRenderer::drawItem(const char* text, const char* value, bool padWithBlanks) {
    uint8_t cursorCol = 0;
    display->setCursor(cursorCol, cursorRow);

    // Draw cursor or empty space based on focus and edit mode
    if (cursorIcon != 0 || editCursorIcon != 0) {
        display->draw(hasFocus ? (MenuItem::isEditing() ? editCursorIcon : cursorIcon) : ' ');
        cursorCol++;
    }

    // Draw text
    drawText(text, cursorCol, viewShift);

    // Draw colon separator if value is present and within bounds
    if (value && cursorCol < availableColumns && (!hasFocus || viewShift < textLength(text) + 1)) {
        display->draw(':');
        cursorCol++;
    }

    // Draw value if present
    if (value) {
        size_t textLen = textLength(text);
        uint8_t valueViewShift = (viewShift > textLen) ? viewShift - textLen - 1 : 0;
        drawText(value, cursorCol, valueViewShift);
    }

    uint8_t cursorColEnd = cursorCol;

    // Fill remaining space with whitespace only when padWithBlanks is true
    if (padWithBlanks) {
        for (; cursorCol < availableColumns; cursorCol++) {
            display->draw(' ');
        }
    }

    // Draw up and down arrows if present
    if (upArrow && downArrow) {
        uint8_t indicator = hasHiddenItemsAbove ? 0 : (hasHiddenItemsBelow ? 1 : ' ');
        display->setCursor(maxCols - 1, cursorRow);
        display->draw(indicator);
    }

    // Move cursor to the end position if focused
    if (hasFocus) moveCursor(cursorColEnd, cursorRow);
}

uint8_t CharacterDisplayRenderer::textUnitSize(const char* text) const {
    return text && *text ? static_cast<const CharacterDisplayInterface*>(display)->textUnitSize(text) : 0;
}

size_t CharacterDisplayRenderer::textLength(const char* text) const {
    size_t cells = 0;
    while (text && *text) {
        text += textUnitSize(text);
        ++cells;
    }
    return cells;
}

void CharacterDisplayRenderer::drawText(const char* text, uint8_t& col, uint8_t shift) {
    if (!text) return;
    auto* characterDisplay = static_cast<CharacterDisplayInterface*>(display);
    if (hasFocus) {
        while (shift && *text) {
            text += characterDisplay->textUnitSize(text);
            --shift;
        }
    }
    while (col < availableColumns && *text) {
        characterDisplay->drawTextUnit(text);
        text += characterDisplay->textUnitSize(text);
        ++col;
    }
}

void CharacterDisplayRenderer::draw(uint8_t byte) {
    display->draw(byte);
}

void CharacterDisplayRenderer::drawBlinker() {
    static_cast<CharacterDisplayInterface*>(display)->drawBlinker();
}

void CharacterDisplayRenderer::clearBlinker() {
    static_cast<CharacterDisplayInterface*>(display)->clearBlinker();
}

void CharacterDisplayRenderer::moveCursor(uint8_t cursorCol, uint8_t cursorRow) {
    MenuRenderer::moveCursor(cursorCol, cursorRow);
    display->setCursor(cursorCol, cursorRow);
}

uint8_t CharacterDisplayRenderer::getEffectiveCols() const {
    return availableColumns - (cursorIcon != 0 || editCursorIcon != 0 ? 1 : 0);
}
