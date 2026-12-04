#ifndef MATERIELSIMULE_H
#define MATERIELSIMULE_H
#include "materiel.h"
#include "tcpclient.h"

// Classe FILLE : matériel qui communique avec le simulateur
class MaterielSimule : public Materiel
{
public:
    explicit MaterielSimule(const QString &_host, int _port);
    virtual void deplacer(double vitesse, double angle) override;
public slots:
    void processTcpDatas(QString data);
private:
    TcpClient tcp;
};

#endif // MATERIELSIMULE_H
