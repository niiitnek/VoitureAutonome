#include "tcpclient.h"
#include <QDataStream>
#include <QDebug>

TCPclient::TCPclient(const QString &_host, int _port, QObject *parent)
    : QObject{parent}
    , host(_host)
    , port(_port)
{
    connect(&clientSocket, &QTcpSocket::connected, this, &TCPclient::onConnected);
    connect(&clientSocket, &QTcpSocket::disconnected, this, &TCPclient::onDisconnected);
    connect(&clientSocket, &QTcpSocket::readyRead, this, &TCPclient::onReadyRead);
    connect(&clientSocket, &QTcpSocket::errorOccurred, this, &TCPclient::onError);

    timerReconnexion.setInterval(2000);
    connect(&timerReconnexion, &QTimer::timeout, this, &TCPclient::connectTCP);

    connectTCP();
}

void TCPclient::connectTCP()
{
    if (clientSocket.state() == QAbstractSocket::ConnectedState) return;
    clientSocket.connectToHost(host, port);
}

void TCPclient::onConnected()
{
    timerReconnexion.stop();
    qDebug() << "TCPclient connecte a" << host << ":" << port;
}

void TCPclient::onDisconnected()
{
    qDebug() << "TCPclient deconnecte, reconnexion dans" << timerReconnexion.interval() << "ms";
    timerReconnexion.start();
}

void TCPclient::onError()
{
    if (clientSocket.state() != QAbstractSocket::ConnectedState)
        timerReconnexion.start();
}

bool TCPclient::estConnecte() const
{
    return clientSocket.state() == QAbstractSocket::ConnectedState;
}

void TCPclient::sendDatas(const QString &datas)
{
    if (!estConnecte())
    {
        qDebug() << "TCPclient : envoi impossible, non connecte";
        return;
    }

    QByteArray block;
    QDataStream out(&block, QIODevice::WriteOnly);
    out << datas;
    clientSocket.write(block);
}

void TCPclient::onReadyRead()
{
    QDataStream in(&clientSocket);

    while (true)
    {
        in.startTransaction();
        QString message;
        in >> message;

        if (in.commitTransaction())
            emit newDatas(message);
        else
            break;
    }
}
