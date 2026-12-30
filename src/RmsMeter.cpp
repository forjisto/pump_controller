#include "RmsMeter.h"

RmsMeter::RmsMeter(uint8_t pin,
                   float k_transform,
                   uint16_t step_us,
                   ReadPinFn readFn,
                   DelaysUsFn delayFn) : _pin(pin),
                                         _k_transform(k_transform),
                                         _step_us(step_us),
                                         _readFn(readFn),
                                         _delayFn(delayFn) {}

void RmsMeter::begin()
{
    pinMode(_pin, INPUT);
}

uint16_t RmsMeter::readRaw()
{
    int raw = _readFn(_pin);
    if (raw < 0)
    {
        return 0;
    }

    if (static_cast<uint16_t>(raw) > _adc_resolution_max)
    {
        return _adc_resolution_max;
    }

    return static_cast<uint16_t>(raw);
}

void RmsMeter::writeRaw()
{
    for (uint32_t i = 0; i < _count_points; i++)
    {
        _values[i] = readRaw();
        _delayFn(_step_us);
    }
}

uint32_t RmsMeter::getCenterValue() const
{
    uint32_t sumValues = 0;
    for (uint32_t i = 0; i < _count_points; i++)
    {
        sumValues += _values[i];
    }

    return sumValues / _count_points;
}

uint32_t RmsMeter::normalizeValues(uint32_t mean) const
{
    uint32_t sumSquares = 0;

    for (uint32_t i = 0; i < _count_points; i++)
    {
        int32_t diff = static_cast<int32_t>(_values[i]) - static_cast<int32_t>(mean);
        sumSquares += static_cast<int64_t>(diff) * static_cast<int64_t>(diff);
    }

    return sumSquares;
}

float RmsMeter::getTrueRMS(uint64_t sumSquares)
{
    float meanSquares = static_cast<float>(sumSquares) / _count_points;
    float rawRms = sqrt(meanSquares);

    float amper = (rawRms / _adc_resolution_max) * VREF * _k_transform;
    _state = true;

    return amper;
}

float RmsMeter::getAmper()
{
    writeRaw();

    uint32_t mean = getCenterValue();
    uint64_t sumSq = normalizeValues(mean);
    return getTrueRMS(sumSq);
}

bool RmsMeter::hasOvercurrent()
{
    _overcurrent = (getAmper() > _current_limit);
    return _overcurrent;
}