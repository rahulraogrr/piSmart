#include "Clocks.h"

#include <QLocale>
#include <QTimeZone>

ClockMinute ClockMinute::at(const QDateTime &instant)
{
    static const QTimeZone london("Europe/London");
    static const QTimeZone newYorkZone("America/New_York");
    static const QTimeZone kolkata("Asia/Kolkata");
    static const QLocale english(QLocale::English, QLocale::UnitedKingdom);

    const auto timeIn = [&instant](const QTimeZone &zone) {
        if (!zone.isValid() || !instant.isValid())
            return QStringLiteral("--:--");
        return instant.toTimeZone(zone).time().toString(QStringLiteral("HH:mm"));
    };
    const QString date = london.isValid() && instant.isValid()
        ? english.toString(instant.toTimeZone(london).date(), QStringLiteral("dddd, d MMMM yyyy"))
        : QStringLiteral("Date unavailable");
    return {timeIn(london), date, timeIn(newYorkZone), timeIn(kolkata)};
}

Clocks::Clocks(QObject *parent) : QObject(parent)
{
    timer_.setTimerType(Qt::PreciseTimer);
    timer_.setSingleShot(true);
    connect(&timer_, &QTimer::timeout, this, &Clocks::tick);
    tick();
}

void Clocks::tick()
{
    const QDateTime now = QDateTime::currentDateTimeUtc();
    const QTime time = now.time();
    timer_.start(1000 - time.msec());

    const qint64 minuteStartMs = now.toMSecsSinceEpoch() - time.second() * 1000 - time.msec();
    if (minuteStartMs != minuteStartMs_) {
        minute_ = ClockMinute::at(now);
        minuteStartMs_ = minuteStartMs;
        emit minuteChanged();
    }
    const QString seconds = time.toString(QStringLiteral("ss"));
    if (seconds != seconds_) {
        seconds_ = seconds;
        emit secondChanged();
    }
}
