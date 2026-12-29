#include "Atmosphere.h"

#include <array>
#include <cmath>

namespace {
struct SimulatedWeather {
    const char *label;
    const char *description;
    int temperatureC;
    int feelsLikeC;
    int windKmh;
};

constexpr std::array<SimulatedWeather, 7> weather {{
    {"Clear", "Clear skies", 16, 16, 4},
    {"Clouds", "Cloud cover", 12, 10, 12},
    {"Rain", "Steady rain", 9, 6, 18},
    {"Snow", "Light snow", -1, -4, 10},
    {"Wind", "Gusty winds", 11, 7, 32},
    {"Fog", "Low fog", 8, 8, 2},
    {"Thunderstorm", "Thunderstorm", 14, 12, 26}
}};

IndoorReading validated(IndoorReading reading)
{
    if (!std::isfinite(reading.temperatureC) || reading.humidityPercent < 0 ||
        reading.humidityPercent > 100)
        return {};
    return reading;
}

QString temperature(int degrees)
{
    return QString::number(degrees) + QStringLiteral("°C");
}
}

Atmosphere::Atmosphere(SensorProvider &sensor, QObject *parent)
    : QObject(parent), reading_(validated(sensor.reading()))
{
    connect(&sensor, &SensorProvider::readingChanged, this, [this, &sensor] {
        reading_ = validated(sensor.reading());
        emit indoorChanged();
    });
}

QStringList Atmosphere::conditions() const
{
    QStringList names;
    names.reserve(weather.size());
    for (const auto &entry : weather)
        names.append(QString::fromLatin1(entry.label));
    return names;
}

void Atmosphere::selectCondition(int index)
{
    if (index < 0 || index >= static_cast<int>(weather.size()) || index == condition_)
        return;
    condition_ = index;
    emit conditionChanged();
}

QString Atmosphere::weatherSummary() const { return QString::fromLatin1(weather[condition_].description); }
QString Atmosphere::outdoor() const { return temperature(weather[condition_].temperatureC); }
QString Atmosphere::feelsLike() const { return temperature(weather[condition_].feelsLikeC); }
QString Atmosphere::wind() const { return QString::number(weather[condition_].windKmh) + QStringLiteral(" km/h"); }

QString Atmosphere::indoor() const
{
    if (reading_.state == ReadingState::Unavailable)
        return QStringLiteral("—");
    return QString::number(reading_.temperatureC, 'f', 1) + QStringLiteral("°C");
}

QString Atmosphere::humidity() const
{
    if (reading_.state == ReadingState::Unavailable)
        return QStringLiteral("—");
    return QString::number(reading_.humidityPercent) + QStringLiteral("%");
}

QString Atmosphere::indoorStatus() const
{
    switch (reading_.state) {
    case ReadingState::Simulated: return QStringLiteral("Simulated");
    case ReadingState::Live: return QStringLiteral("Live");
    case ReadingState::Stale: return QStringLiteral("Stale");
    case ReadingState::Unavailable: return QStringLiteral("Unavailable");
    }
    return QStringLiteral("Unavailable");
}
