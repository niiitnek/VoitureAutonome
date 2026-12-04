#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QTimer>

class TCPclient : public QObject
{
    Q_OBJECT
public:
    explicit TCPclient(const QString &_host, int _port, QObject *parent = nullptr);

    void sendDatas(const QString &datas);
    bool estConnecte() const;

signals:
    void newDatas(const QString &datas);

private slots:
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onError();

private:
    void connectTCP();

    QString host;
    QTcpSocket clientSocket;
    QTimer timerReconnexion;
    int port;
};

#endif // TCPCLIENT_H
