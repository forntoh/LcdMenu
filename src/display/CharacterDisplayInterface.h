#pragma once

#include "DisplayInterface.h"

/**
 * @class CharacterDisplayInterface
 * @brief An interface for character-based display devices.
 *
 * This interface extends the DisplayInterface and provides additional
 * methods specific to character-based displays, such as creating custom
 * characters and controlling a blinker.
 *
 * @note This is an abstract class and cannot be instantiated directly.
 */
class CharacterDisplayInterface : public DisplayInterface {
  public:
    /**
     * @brief Virtual destructor for the CharacterDisplayInterface.
     */
    virtual ~CharacterDisplayInterface() {}

    // Legacy displays use one byte per cell. Opt-in adapters can consume a
    // complete encoded text unit while still emitting exactly one LCD cell.
    virtual uint8_t textUnitSize(const char* text) const {
        return *text ? 1 : 0;
    }
    virtual void drawTextUnit(const char* text) {
        draw(static_cast<uint8_t>(*text));
    }

    /**
     * @brief Creates a custom character on the display.
     *
     * @param id The identifier for the custom character.
     * @param c A pointer to an array representing the custom character.
     */
    virtual void createChar(uint8_t id, uint8_t* c) = 0;

    /**
     * @brief Draws a blinker on the display.
     */
    virtual void drawBlinker() = 0;

    /**
     * @brief Clears the blinker from the display.
     */
    virtual void clearBlinker() = 0;
};
