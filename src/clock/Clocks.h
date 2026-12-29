#pragma once

#include <QDateTime>
#include <QObject>
#include <QString>
#include <QTimer>

struct ClockMinute {
    QString primary;
    QString date;
    QString newYork;
    QString hyderabad;

    static ClockMinute at(const QDateTime &instant);
};

class Clocks final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString primary READ primary NOTIFY minuteChanged)
    Q_PROPERTY(QString seconds READ seconds NOTIFY secondChanged)
    Q_PROPERTY(QString date READ date NOTIFY minuteChanged)
    Q_PROPERTY(QString newYork READ newYork NOTIFY minuteChanged)
    Q_PROPERTY(QString hyderabad READ hyderabad NOTIFY minuteChanged)

public:
    explicit Clocks(QObject *parent = nullptr);

    QString primary() const { return minute_.primary; }
    QString seconds() const { return seconds_; }
    QString date() const { return minute_.date; }
    QString newYork() const { return minute_.newYork; }
    QString hyderabad() const { return minute_.hyderabad; }

signals:
    void secondChanged();
    void minuteChanged();

private:
    void tick();

    QTimer timer_;
    ClockMinute minute_;
    QString seconds_;
    qint64 minuteStartMs_ = -1;
};
