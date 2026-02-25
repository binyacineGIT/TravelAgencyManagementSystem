#include <QWebEngineView>
//#include <QtWebEngineWidgets/QWebEngineView>
#include <QWebEngineSettings>

#include <QApplication>
#include <QTimer>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Erstelle eine Webansicht
    QWebEngineView *view = new QWebEngineView();
    // R" bewirkt, dass Sie mehrere " in dem String verwenden koennen
    QString geoJsonString = R"({
        "type": "Feature",
        "geometry": {
            "type": "Point",
            "coordinates": [8.64135, 49.86623]
        },
        "properties": {
            "name": "Infotreff Fachbereich Informatik"
        }
    })";

    QString baseUrl = "https://geojson.io/#data=data:application/json,";
    QByteArray jsonData = geoJsonString.toUtf8();
    QString encodedJson = QString::fromUtf8(jsonData.toPercentEncoding());
    QString finalUrl = baseUrl + QString::fromUtf8(jsonData);
    view->settings()->setAttribute(QWebEngineSettings::JavascriptEnabled, true);

    view->setUrl(QUrl(finalUrl));
    view->resize(800, 600);
    view->show();
    return a.exec();
}
