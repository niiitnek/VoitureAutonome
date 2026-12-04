#ifndef MATERIEL_H
#define MATERIEL_H

#include <QObject>
#include <array>
using namespace std;

class Materiel : public QObject
{
    Q_OBJECT
public:
    explicit Materiel(QObject *parent = nullptr);

    array<int, 360> & getDistancesLidar();
    int distanceMinSecteur(int debut, int fin) const;

public slots:
    virtual void deplacer(double vitesse, double angle) = 0;

signals:
    void newDistances();
    void newState(double vitesse, double angle);

protected :
    array<int, 360> distanceLidar;
};

#endif // MATERIEL_H
