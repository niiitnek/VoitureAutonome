#ifndef MATERIELSIMULE_H
#define MATERIELSIMULE_H

#include "materiel.h"
#include "tcpclient.h"

class MaterielSimule : public Materiel
{
    Q_OBJECT
public:
    explicit MaterielSimule(const QString &_host, int _port, QObject *parent = nullptr);

    virtual void deplacer(double vitesse, double angle) override;

public slots:
    void processTcpDatas(QString data);

private:
    TCPclient tcp;
};

#endif // MATERIELSIMULE_H
