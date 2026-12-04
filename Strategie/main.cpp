#include <QCoreApplication>
#include <QDebug>
#include "materielsimule.h"
#include "mastrategie.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QString host = "127.0.0.1";
    int port = 8880;
    if (a.arguments().size() > 1) host = a.arguments().at(1);
    if (a.arguments().size() > 2) port = a.arguments().at(2).toInt();

    qDebug() << "Voiture simulee -> simulateur" << host << "port" << port;

    MaterielSimule materiel(host, port);
    MaStrategie strategie(materiel);

    return QCoreApplication::exec();
}
