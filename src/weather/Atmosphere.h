#pragma once

#include "sensors/SensorProvider.h"

#include <QStringList>

class Atmosphere final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QStringList conditions READ conditions CONSTANT)
    Q_PROPERTY(int condition READ condition NOTIFY conditionChanged)
    Q_PROPERTY(QString weatherSummary READ weatherSummary NOTIFY conditionChanged)
    Q_PROPERTY(QString outdoor READ outdoor NOTIFY conditionChanged)
    Q_PROPERTY(QString feelsLike READ feelsLike NOTIFY conditionChanged)
    Q_PROPERTY(QString wind READ wind NOTIFY conditionChanged)
    Q_PROPERTY(QString indoor READ indoor NOTIFY indoorChanged)
    Q_PROPERTY(QString humidity READ humidity NOTIFY indoorChanged)
    Q_PROPERTY(QString indoorStatus READ indoorStatus NOTIFY indoorChanged)

public:
    explicit Atmosphere(SensorProvider &sensor, QObject *parent = nullptr);

    QStringList conditions() const;
    int condition() const { return condition_; }
    Q_INVOKABLE void selectCondition(int index);
    QString weatherSummary() const;
    QString outdoor() const;
    QString feelsLike() const;
    QString wind() const;
    QString indoor() const;
    QString humidity() const;
    QString indoorStatus() const;

signals:
    void conditionChanged();
    void indoorChanged();

private:
    IndoorReading reading_;
    int condition_ = 1;
};
