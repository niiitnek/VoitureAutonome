#include "materiel.h"

Materiel::Materiel(QObject *parent)
    : QObject{parent}
{
    distanceLidar.fill(12000);
}

array<int, 360> &Materiel::getDistancesLidar()
{
    return distanceLidar;
}

int Materiel::distanceMinSecteur(int debut, int fin) const
{
    int mini = 12000;
    for (int i = debut; i <= fin; i++)
    {
        if (distanceLidar[i] < mini) mini = distanceLidar[i];
    }
    return mini;
}
