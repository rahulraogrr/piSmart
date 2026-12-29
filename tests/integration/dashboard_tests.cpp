#include "clock/Clocks.h"
#include "weather/Atmosphere.h"

#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>

namespace {
// Repeater delegates are visual children of their layout, which can differ
// from QObject ownership. Traverse the same tree used for hit testing.
QList<QQuickItem *> visibleDescendants(QQuickItem *root)
{
    QList<QQuickItem *> items;
    for (auto *child : root->childItems()) {
        if (child->isVisible()) {
            items.append(child);
            items.append(visibleDescendants(child));
        }
    }
    return items;
}

QRectF sceneBounds(QQuickItem *item)
{
    return item->mapRectToScene(item->boundingRect());
}

QQuickItem *button(QQuickItem *root, const QString &text)
{
    for (auto *item : visibleDescendants(root)) {
        if (item->property("selected").isValid() && item->property("text").toString() == text)
            return item;
    }
    return nullptr;
}

void verifyReadouts(QQuickItem *root)
{
    QList<QPair<QString, QRectF>> boxes;
    for (auto *item : visibleDescendants(root)) {
        if (!item->property("paintedWidth").isValid())
            continue;
        const auto label = item->property("text").toString();
        QVERIFY2(!label.isEmpty(), "Empty visible text element");
        const QRectF box = sceneBounds(item);
        QVERIFY2(!box.isEmpty(), qPrintable(label));
        QVERIFY2(sceneBounds(root).contains(box), qPrintable(label + " outside viewport"));
        QVERIFY2(item->property("paintedWidth").toReal() <= item->width() + 1,
                 qPrintable(label + " overflows its text box"));
        for (const auto &[other, existing] : boxes)
            QVERIFY2(!existing.intersects(box), qPrintable(label + " overlaps " + other));
        boxes.append({label, box});
    }
    QVERIFY(boxes.size() >= 12);
}

void clickButton(QQuickWindow *window, const QString &text)
{
    auto *item = button(window->contentItem(), text);
    QVERIFY2(item, qPrintable("Missing button: " + text));
    QVERIFY(item->isEnabled());
    const auto center = sceneBounds(item).center().toPoint();
    QVERIFY(QRect(QPoint(0, 0), window->size()).contains(center));
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, center);
}
}

class DashboardTests final : public QObject {
    Q_OBJECT
private slots:
    void operateDashboard_data()
    {
        QTest::addColumn<QSize>("size");
        QTest::newRow("development") << QSize(1920, 1080);
        QTest::newRow("embedded") << QSize(1280, 800);
        QTest::newRow("touchscreen") << QSize(1024, 600);
    }

    void operateDashboard()
    {
        QFETCH(QSize, size);
        MockSensorProvider sensor;
        Atmosphere atmosphere(sensor);
        Clocks clocks;
        QQmlApplicationEngine engine;
        auto *context = engine.rootContext();
        context->setContextProperty("atmosphere", &atmosphere);
        context->setContextProperty("clocks", &clocks);
        context->setContextProperty("startFullscreen", false);
        context->setContextProperty("startReducedMotion", false);
        engine.load(QUrl("qrc:/ui/Main.qml"));
        QCOMPARE(engine.rootObjects().size(), 1);
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        QVERIFY(window);
        window->resize(size);
        QVERIFY(QTest::qWaitForWindowExposed(window));
        auto *root = window->contentItem();
        QCOMPARE(window->visibility(), QWindow::Windowed);
        QTRY_COMPARE(root->size(), QSizeF(size));
        verifyReadouts(root);

        clickButton(window, "Display");
        QTRY_VERIFY(window->property("panelOpen").toBool());
        auto *panel = window->findChild<QQuickItem *>("displayPanel");
        QVERIFY(panel);
        // Wait for the layout pass following the first display of the panel.
        QTRY_VERIFY(panel->height() > 0);
        QVERIFY(sceneBounds(root).contains(sceneBounds(panel)));
        for (auto *item : visibleDescendants(panel)) {
            if (item->property("selected").isValid()) {
                QVERIFY2(sceneBounds(panel).contains(sceneBounds(item)), qPrintable(item->property("text").toString()));
                QVERIFY(item->width() >= 44 && item->height() >= 44);
            }
        }
        const QStringList choices = atmosphere.conditions();
        auto *sky = window->findChild<QQuickItem *>("weatherSky");
        QVERIFY(sky);
        for (int index = 0; index < choices.size(); ++index) {
            clickButton(window, choices[index]);
            QCOMPARE(atmosphere.condition(), index);
            QCOMPARE(sky->property("mode").toInt(), index);
            QVERIFY(button(root, choices[index])->property("selected").toBool());
        }
        clickButton(window, "Night");
        QVERIFY(window->property("night").toBool());
        clickButton(window, "Day");
        QVERIFY(!window->property("night").toBool());
        clickButton(window, "Reduced");
        QVERIFY(window->property("reduced").toBool());
        clickButton(window, "Animated");
        QVERIFY(!window->property("reduced").toBool());
        clickButton(window, "Enter fullscreen");
        QTRY_COMPARE(window->visibility(), QWindow::FullScreen);
        clickButton(window, "Leave fullscreen");
        QTRY_COMPARE(window->visibility(), QWindow::Windowed);
        clickButton(window, "Done");
        QTRY_VERIFY(!window->property("panelOpen").toBool());
        verifyReadouts(root);
    }
};

QTEST_MAIN(DashboardTests)
#include "dashboard_tests.moc"
