#include "tcpclient.h"
#include <QDebug>
#include <QDataStream>

TcpClient::TcpClient(const QString &_host, int _port, QObject *parent)
    : QObject{parent}
    , host(_host)
    , port(_port)
{
    connect(&socket, &QTcpSocket::connected, this, &TcpClient::onConnected);
    connect(&socket, &QTcpSocket::readyRead, this, &TcpClient::onReadyRead);
    connect(&socket, &QTcpSocket::errorOccurred, this, &TcpClient::onErreur);

    // Reconnexion automatique toutes les 2 s tant que ce n'est pas connecté
    timerReconnexion.setInterval(2000);
    connect(&timerReconnexion, &QTimer::timeout, this, &TcpClient::retenterConnexion);
    timerReconnexion.start();

    retenterConnexion();
}

void TcpClient::retenterConnexion()
{
    if (socket.state() == QAbstractSocket::ConnectedState
        or socket.state() == QAbstractSocket::ConnectingState)
        return;
    qDebug() << "Connexion vers" << host << ":" << port << "...";
    socket.connectToHost(host, port);
}

void TcpClient::onConnected()
{
    qDebug() << "Connecté au simulateur" << host << ":" << port;
    emit etatConnexion(true);
}

void TcpClient::onErreur(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error)
    if (socket.state() != QAbstractSocket::ConnectedState)
        qDebug() << "Connexion impossible :" << socket.errorString()
                 << "(nouvelle tentative dans 2 s)";
}

bool TcpClient::estConnecte() const
{
    return socket.state() == QAbstractSocket::ConnectedState;
}

void TcpClient::sendDatas(const QString &datas)
{
    if (!estConnecte())
        return;

    QByteArray block;
    QDataStream out(&block, QIODevice::WriteOnly);
    out << datas;   // même encodage que CommunicationTCP du simulateur
    socket.write(block);
}

void TcpClient::onReadyRead()
{
    // TCP est un flux : on utilise les transactions pour extraire
    // chaque message complet, même s'ils arrivent collés ou coupés
    QDataStream in(&socket);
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
