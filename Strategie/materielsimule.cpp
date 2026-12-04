#include "materielsimule.h"
#include <qdebug.h>

MaterielSimule::MaterielSimule(const QString &_host, int _port)
    : Materiel{}
    , tcp(_host, _port)
{
    // Chaque trame reçue du simulateur est envoyée à processTcpDatas
    connect(&tcp, &TcpClient::newDatas, this, &MaterielSimule::processTcpDatas);
}

void MaterielSimule::deplacer(double vitesse, double angle)
{
    // Fabrique le message "vitesse;angle", par exemple "0.35;0"
    QString message = QString::number(vitesse) + ";" + QString::number(angle);
    tcp.sendDatas(message);   // l'envoie au simulateur
    emit newState(vitesse, angle);
}

void MaterielSimule::processTcpDatas(QString data)
{
    // Découpe la trame "120;130;..." (360 distances du lidar, en mm)
    QStringList liste = data.split(';');
    if (liste.size() != 360)
        qDebug() << "Trame invalide, taille :" << liste.size() << data.left(60);
    if (liste.size() == 360)
    {
        for (int i = 0; i < 360; i++)
            distanceLidar[i] = liste[i].toInt();
        emit newDistances();
    }
}
