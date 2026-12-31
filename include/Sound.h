#pragma once

#include <stdint.h>
#include <Arduino.h>

#include "config_sounds.h"
#include "Led.h"

class Sound
{
protected:
    uint8_t _pin;

    /// @brief  Функция, задающая число пиков баззера
    /// @param count количество пиков
    void beep(uint8_t count);

    /// @brief  Функция, задающая число пиков баззера, паузу и длительность в мс
    /// @param count количесво пиков
    /// @param intervalInterBeepsMs интервал между пиками
    /// @param durationBeepMs длительность одного пика
    /// @param baseFreqHz частота баззера в Гц
    void beep(uint8_t count,
              uint32_t intervalInterBeepsMs,
              uint32_t durationBeepMs,
              uint32_t baseFreqHz = 2000);

public:
    Sound(uint8_t pin);

    void begin();
    void off();         // принудительно выключить звук если использовалась функция tone() без длительности
    void playStart();   // звук включения насоса
    void playStop();    // звук выключения насоса
    void playStartup(); // звук включения (приветсвие) платы при подаче питания
};
