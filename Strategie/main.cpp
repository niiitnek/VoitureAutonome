#include <QCoreApplication>
#include <materielsimule.h>
#include <mastrategie.h>
#include <QDebug>

// Usage : Strategie [host] [port]
// Par défaut : 127.0.0.1 port 8880 (voiture n°0 du simulateur)
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QString host = (argc > 1) ? argv[1] : "127.0.0.1";
    int port     = (argc > 2) ? QString(argv[2]).toInt() : 8880;

    MaterielSimule materiel(host, port);
    MaStrategie strategie(materiel);

    qDebug() << "Strategie démarrée vers" << host << ":" << port;

    return QCoreApplication::exec();
}
