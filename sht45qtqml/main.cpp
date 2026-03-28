#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "sht45sensor.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    SHT45Sensor sensor;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("sensor", &sensor);
    engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
