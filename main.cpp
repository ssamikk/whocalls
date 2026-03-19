#include "model/callmodel.h"
#include "MySortFilterProxyModel.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QSortFilterProxyModel>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qmlRegisterType<QSortFilterProxyModel>("whocalls", 1, 0, "SortProxyModel");

    qmlRegisterType<CallModel>("whocalls", 1, 0, "CallModel");

    qmlRegisterType<MySortFilterProxyModel>("whocalls", 1, 0, "MySortFilterProxyModel");

    QQmlApplicationEngine engine;
    const QUrl url(QStringLiteral("qrc:/Main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl){
            QCoreApplication::exit(-1);
        }
    }, Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}
