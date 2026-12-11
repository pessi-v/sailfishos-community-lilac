// owly-ask TITLE DESCRIPTION [SECONDS]
//
// Shows a system dialog with Decline and Accept, for `owly agent`'s AirDrop requests, and exits
// with the answer: 0 accept, 1 decline (button, or the dialog dismissed), 2 no answer within
// SECONDS (default 15: an iPhone gives up on its request after about that, ASK-2), 64 bad usage,
// 70 the QML didn't load. The agent kills it when the request is withdrawn first.

#include <QGuiApplication>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QScopedPointer>
#include <QDebug>
#include <sailfishapp.h>

int main(int argc, char *argv[])
{
    QScopedPointer<QGuiApplication> app(SailfishApp::application(argc, argv));
    const QStringList args = app->arguments();
    if (args.size() < 3) {
        qWarning("usage: owly-ask TITLE DESCRIPTION [SECONDS]");
        return 64;
    }
    bool ok = false;
    int seconds = args.size() > 3 ? args.at(3).toInt(&ok) : 15;
    if (!ok || seconds <= 0)
        seconds = 15;

    QQmlEngine engine;
    QObject::connect(&engine, &QQmlEngine::quit, app.data(), &QGuiApplication::quit);
    engine.rootContext()->setContextProperty("askTitle", args.at(1));
    engine.rootContext()->setContextProperty("askDescription", args.at(2));
    engine.rootContext()->setContextProperty("askSeconds", seconds);
    QQmlComponent component(&engine, SailfishApp::pathTo("qml/owly-ask.qml"));
    QScopedPointer<QObject> dialog(component.create());
    if (!dialog) {
        qWarning() << component.errors();
        return 70;
    }
    app->exec();
    // Qt 5.6 has no QQmlEngine::exit(int): the dialog leaves its answer in `result`.
    return dialog->property("result").toInt();
}
