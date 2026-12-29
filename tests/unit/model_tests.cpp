#include "clock/Clocks.h"
#include "weather/Atmosphere.h"

#include <QSignalSpy>
#include <QTest>
#include <limits>

class TestSensor final : public SensorProvider {
public:
    IndoorReading reading() const override { return current; }
    void publish(IndoorReading next)
    {
        current = next;
        emit readingChanged();
    }
    IndoorReading current;
};

class ModelTests final : public QObject {
    Q_OBJECT

private slots:
    void zoneConversion_data()
    {
        QTest::addColumn<QString>("instant");
        QTest::addColumn<QString>("glasgow");
        QTest::addColumn<QString>("ny");
        QTest::addColumn<QString>("india");
        QTest::addColumn<QString>("date");

        QTest::newRow("UK spring before") << QStringLiteral("2026-03-29T00:59:59Z") << QStringLiteral("00:59") << QStringLiteral("20:59") << QStringLiteral("06:29") << QStringLiteral("Sunday, 29 March 2026");
        QTest::newRow("UK spring after") << QStringLiteral("2026-03-29T01:00:00Z") << QStringLiteral("02:00") << QStringLiteral("21:00") << QStringLiteral("06:30") << QStringLiteral("Sunday, 29 March 2026");
        QTest::newRow("US spring before") << QStringLiteral("2026-03-08T06:59:59Z") << QStringLiteral("06:59") << QStringLiteral("01:59") << QStringLiteral("12:29") << QStringLiteral("Sunday, 8 March 2026");
        QTest::newRow("US spring after") << QStringLiteral("2026-03-08T07:00:00Z") << QStringLiteral("07:00") << QStringLiteral("03:00") << QStringLiteral("12:30") << QStringLiteral("Sunday, 8 March 2026");
        QTest::newRow("UK autumn before") << QStringLiteral("2026-10-25T00:59:59Z") << QStringLiteral("01:59") << QStringLiteral("20:59") << QStringLiteral("06:29") << QStringLiteral("Sunday, 25 October 2026");
        QTest::newRow("UK autumn after") << QStringLiteral("2026-10-25T01:00:00Z") << QStringLiteral("01:00") << QStringLiteral("21:00") << QStringLiteral("06:30") << QStringLiteral("Sunday, 25 October 2026");
        QTest::newRow("local day rollover") << QStringLiteral("2026-06-30T23:10:00Z") << QStringLiteral("00:10") << QStringLiteral("19:10") << QStringLiteral("04:40") << QStringLiteral("Wednesday, 1 July 2026");
    }

    void zoneConversion()
    {
        QFETCH(QString, instant);
        QFETCH(QString, glasgow);
        QFETCH(QString, ny);
        QFETCH(QString, india);
        QFETCH(QString, date);
        const auto face = ClockMinute::at(QDateTime::fromString(instant, Qt::ISODate));
        QCOMPARE(face.primary, glasgow);
        QCOMPARE(face.newYork, ny);
        QCOMPARE(face.hyderabad, india);
        QCOMPARE(face.date, date);
    }

    void invalidInstant()
    {
        const auto face = ClockMinute::at({});
        QCOMPARE(face.primary, "--:--");
        QCOMPARE(face.date, "Date unavailable");
    }

    void ticking()
    {
        Clocks clocks;
        QSignalSpy seconds(&clocks, &Clocks::secondChanged);
        QVERIFY(seconds.wait(2500));
        QCOMPARE(clocks.seconds().size(), 2);
    }

    void weatherSelection()
    {
        MockSensorProvider sensor;
        Atmosphere model(sensor);
        QCOMPARE(model.conditions().size(), 7);
        QCOMPARE(model.indoorStatus(), "Simulated");
        QCOMPARE(model.indoor(), QStringLiteral("21.4°C"));
        QCOMPARE(model.humidity(), "47%");
        QSignalSpy changes(&model, &Atmosphere::conditionChanged);
        model.selectCondition(-1);
        model.selectCondition(7);
        model.selectCondition(model.condition());
        QCOMPARE(changes.count(), 0);
        for (int index = 0; index < model.conditions().size(); ++index) {
            model.selectCondition(index);
            QCOMPARE(model.condition(), index);
            QVERIFY(!model.weatherSummary().isEmpty());
            QVERIFY(model.outdoor().endsWith(QStringLiteral("°C")));
            QVERIFY(model.feelsLike().endsWith(QStringLiteral("°C")));
            QVERIFY(model.wind().endsWith(" km/h"));
        }
        QCOMPARE(changes.count(), 7);
    }

    void sensorStates()
    {
        TestSensor sensor;
        Atmosphere model(sensor);
        QSignalSpy changes(&model, &Atmosphere::indoorChanged);
        QCOMPARE(model.indoorStatus(), "Unavailable");
        QCOMPARE(model.indoor(), QStringLiteral("—"));
        sensor.publish({ReadingState::Live, 24.0, 0});
        QCOMPARE(model.indoorStatus(), "Live");
        QCOMPARE(model.humidity(), "0%");
        sensor.publish({ReadingState::Stale, 24.0, 100});
        QCOMPARE(model.indoorStatus(), "Stale");
        QCOMPARE(model.humidity(), "100%");
        sensor.publish({ReadingState::Live, 24.0, 101});
        QCOMPARE(model.indoorStatus(), "Unavailable");
        sensor.publish({ReadingState::Live, std::numeric_limits<double>::quiet_NaN(), 44});
        QCOMPARE(model.indoorStatus(), "Unavailable");
        sensor.publish({ReadingState::Live, 23.0, 44});
        QCOMPARE(model.indoorStatus(), "Live");
        QCOMPARE(changes.count(), 5);
    }
};

QTEST_GUILESS_MAIN(ModelTests)
#include "model_tests.moc"
