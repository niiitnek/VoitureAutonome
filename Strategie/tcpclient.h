#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QTimer>

// Client TCP non bloquant : connexion asynchrone, reconnexion
// automatique toutes les 2 s, découpage des messages par transactions
// QDataStream (même encodage que le simulateur).
class TcpClient : public QObject
{
    Q_OBJECT
public:
    explicit TcpClient(const QString &_host, int _port, QObject *parent = nullptr);
    void sendDatas(const QString &datas);
    bool estConnecte() const;
public slots:
    void retenterConnexion();
private slots:
    void onConnected();
    void onReadyRead();
    void onErreur(QAbstractSocket::SocketError error);
signals:
    void newDatas(const QString &datas);
    void etatConnexion(bool connecte);
private:
    QTcpSocket socket;
    QTimer timerReconnexion;
    QString host;
    int port;
};

#endif // TCPCLIENT_H
