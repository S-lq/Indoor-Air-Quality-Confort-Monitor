#pragma once

enum class AirQuality { Good, Moderate, Bad };

// EPA PM2.5 AQI breakpoints (ug/m^3): Good 0-9.0, Moderate 9.1-35.4, Bad > 35.4.
// Hysteresis: once the level goes up, the reading has to drop a bit below the
// boundary before it goes back down, so the fan doesn't flicker on and off.
inline AirQuality classifyPM25(float pm25, AirQuality previous)
{
    if (pm25 > 35.4f) return AirQuality::Bad;
    if (previous == AirQuality::Bad && pm25 > 30.0f) return AirQuality::Bad;

    if (pm25 > 9.0f) return AirQuality::Moderate;
    if (previous != AirQuality::Good && pm25 > 8.0f) return AirQuality::Moderate;

    return AirQuality::Good;
}

inline int fanDutyPercent(AirQuality aq)
{
    switch (aq) {
        case AirQuality::Good:     return 0;
        case AirQuality::Moderate: return 50;
        case AirQuality::Bad:      return 100;
    }
    return 0;
}

inline const char* airQualityName(AirQuality aq)
{
    switch (aq) {
        case AirQuality::Good:     return "Good";
        case AirQuality::Moderate: return "Moderate";
        case AirQuality::Bad:      return "Bad";
    }
    return "Unknown";
}