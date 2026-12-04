#include "materielsimule.h"
#include <QDebug>

MaterielSimule::MaterielSimule(const QString &_host, int _port, QObject *parent)
    : Materiel{parent}
    , tcp(_host, _port, this)
{
    connect(&tcp, &TCPclient::newDatas, this, &MaterielSimule::processTcpDatas);
}

void MaterielSimule::deplacer(double vitesse, double angle)
{
    QString message = QString::number(vitesse) + ";" + QString::number(angle);
    tcp.sendDatas(message);
}

void MaterielSimule::processTcpDatas(QString data)
{
    QStringList liste = data.split(';');
    if (liste.size() == 360)
    {
        for (int i = 0; i < 360; i++)
            distanceLidar[i] = liste[i].toInt();
        emit newDistances();
    }
}
