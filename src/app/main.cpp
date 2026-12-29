#include "clock/Clocks.h"
#include "sensors/SensorProvider.h"
#include "weather/Atmosphere.h"
#include <QCommandLineParser>
#include <QElapsedTimer>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QScreen>
#include <QTimer>
#include <QDebug>
#include <array>
#include <algorithm>
#include <mutex>
#include <memory>

int main(int argc, char **argv)
{
    QElapsedTimer startup;
    startup.start();
    QGuiApplication app(argc, argv);
    app.setApplicationName("Atmos");
    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addOptions({
        {"fullscreen", "Use the full display."},
        {"reduced-motion", "Start with a static weather scene."},
        {"provider", "Indoor and outdoor data source.", "source", "mock"},
        {"condition", "Initial simulated weather condition.", "name"},
        {"smoke-test", "Load the home screen and exit after processing events."},
        {"benchmark", "Report frame intervals during a ten-second sample after warmup."},
        {"snapshot", "Save the rendered window as a PNG after warmup.", "file"},
        {"size", "Window size in logical pixels.", "WIDTHxHEIGHT"}
    });
    parser.process(app);
    if (parser.value("provider") != "mock") {
        qCritical() << "Available provider: mock";
        return 2;
    }
    MockSensorProvider sensors;
    Atmosphere atmosphere(sensors);
    Clocks clocks;
    if (parser.isSet("condition")) {
        const auto index = atmosphere.conditions().indexOf(parser.value("condition"));
        if (index < 0) {
            qCritical() << "Available conditions:" << atmosphere.conditions();
            return 2;
        }
        atmosphere.selectCondition(index);
    }
    bool qmlWarning = false;
    QQmlApplicationEngine engine;
    QObject::connect(&engine, &QQmlEngine::warnings, &app,
                     [&](const QList<QQmlError> &) { qmlWarning = true; });
    auto *context = engine.rootContext();
    context->setContextProperty("atmosphere", &atmosphere);
    context->setContextProperty("clocks", &clocks);
    context->setContextProperty("startFullscreen", parser.isSet("fullscreen"));
    context->setContextProperty("startReducedMotion", parser.isSet("reduced-motion"));
    engine.load(QUrl("qrc:/ui/Main.qml"));
    if (engine.rootObjects().isEmpty())
        return 1;
    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
    if (!window)
        return 1;
    if (parser.isSet("size")) {
        const auto parts = parser.value("size").split('x');
        if (parts.size() != 2 || parts[0].toInt() < 1 || parts[1].toInt() < 1)
            return 2;
        window->resize(parts[0].toInt(), parts[1].toInt());
    }
    if (parser.isSet("smoke-test"))
        QTimer::singleShot(350, &app, [&] { app.exit(qmlWarning ? 1 : 0); });
    if (parser.isSet("snapshot"))
        QTimer::singleShot(1200, &app, [&] {
            const bool saved = window->grabWindow().save(parser.value("snapshot"));
            app.exit(saved && !qmlWarning ? 0 : 1);
        });

    // Allocate timing storage only for the diagnostic run. frameSwapped can
    // arrive on the render thread, including during engine destruction.
    struct Sample {
        QElapsedTimer timer;
        std::mutex mutex;
        std::array<double, 8192> intervals{};
        size_t count = 0;
        qint64 previous = 0;
        qint64 first = 0;
    };
    if (!parser.isSet("benchmark"))
        return app.exec();
    auto sample = std::make_shared<Sample>();
    const auto initialCondition = atmosphere.condition();
    bool workloadChanged = false;
    QObject::connect(&atmosphere, &Atmosphere::conditionChanged, &app, [&] { workloadChanged = true; });
    sample->timer.start();
    const qint64 loadMs = startup.elapsed();
    QObject::connect(window, &QQuickWindow::frameSwapped, window, [sample] {
        const auto now = sample->timer.nsecsElapsed();
        std::lock_guard lock(sample->mutex);
        if (!sample->first)
            sample->first = now;
        if (sample->previous >= 2000000000LL && sample->count < sample->intervals.size())
            sample->intervals[sample->count++] = (now - sample->previous) / 1.e6;
        sample->previous = now;
    }, Qt::DirectConnection);
    QTimer::singleShot(12000, &app, [&] {
        std::lock_guard lock(sample->mutex);
        auto &times = sample->intervals;
        const auto n = sample->count;
        if (!n || n == times.size()) {
            qCritical() << "Frame sample missing or saturated";
            app.exit(1);
            return;
        }
        std::sort(times.begin(), times.begin() + n);
        qInfo() << "Qt" << qVersion() << "graphics API" << window->rendererInterface()->graphicsApi()
                << "size" << window->size() << "DPR" << window->devicePixelRatio()
                << "condition" << atmosphere.weatherSummary() << "reducedMotion" << parser.isSet("reduced-motion")
                << "firstSwapMs" << loadMs + sample->first / 1.e6 << "intervals" << n
                << "medianMs" << times[n / 2] << "p95Ms" << times[(n - 1) * 95 / 100]
                << "maxMs" << times[n - 1] << "over16.67ms"
                << std::distance(std::upper_bound(times.begin(), times.begin() + n, 16.67), times.begin() + n)
                << "activeAtEnd" << window->isActive();
        if (workloadChanged || initialCondition != atmosphere.condition()
            || window->property("panelOpen").toBool()
            || window->property("reduced").toBool() != parser.isSet("reduced-motion")) {
            qCritical() << "Display settings changed during measurement";
            app.exit(1);
            return;
        }
        app.exit(qmlWarning ? 1 : 0);
    });
    return app.exec();
}
