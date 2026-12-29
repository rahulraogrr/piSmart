#pragma once

#include <QObject>

enum class ReadingState { Unavailable, Simulated, Live, Stale };

struct IndoorReading {
    ReadingState state = ReadingState::Unavailable;
    double temperatureC = 0;
    int humidityPercent = 0;
};

// Providers publish complete snapshots on the UI thread. Hardware acquisition
// must finish asynchronously before reporting a change.
class SensorProvider : public QObject {
    Q_OBJECT

public:
    using QObject::QObject;
    virtual IndoorReading reading() const = 0;

signals:
    void readingChanged();
};

class MockSensorProvider final : public SensorProvider {
public:
    IndoorReading reading() const override { return {ReadingState::Simulated, 21.4, 47}; }
};
