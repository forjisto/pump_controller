#include <unity.h>
#include "RmsMeter.h"
#include "config_current_sensor.h"

static uint32_t callIndex = 0;
constexpr int MOCK_AMPLITUDE = 100;
constexpr int MOCK_CENTER = 512;

int mockSquareWavwRead(uint8_t pin)
{
    return (callIndex++ % 2 == 0)
               ? (MOCK_CENTER - MOCK_AMPLITUDE)
               : (MOCK_CENTER + MOCK_AMPLITUDE);
}

void mockDelayUs(uint32_t us) {}

void setUp(void) { callIndex = 0; }

void tearDown(void) {}

void test_getAmper_calculates_rms_for_square_wave(void)
{

    RmsMeter meter(0,
                   sensor::property::K_TRANSFORM,
                   set_measurement::STEP_US,
                   mockSquareWavwRead,
                   mockDelayUs);

    float current = meter.getAmper();

    float expected = (static_cast<float>(MOCK_AMPLITUDE) / ADC_RESOLUTION_MAX) *
                     VREF *
                     sensor::property::K_TRANSFORM;

    TEST_ASSERT_TRUE(meter.isCalculate());
    TEST_ASSERT_FLOAT_WITHIN(0.01f, expected, current);
}

// 4. Точка входа для платы — ИМЕННО ЗДЕСЬ запускаются тесты
void setup()
{
    delay(2000); // Пауза, чтобы USB-порт (/dev/ttyACM0) успел определиться системой

    UNITY_BEGIN();                                          // Старт тестового движка
    RUN_TEST(test_getAmper_calculates_rms_for_square_wave); // Запуск теста
    UNITY_END();                                            // Завершение и отправка отчёта в PlatformIO
}

void loop()
{
    // Оставляем пустым
}