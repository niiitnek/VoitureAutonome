#include "comportement.h"

Comportement::Comportement(std::array<int, 360> &distances, QObject *parent)
    : QObject{parent}
    , distancesLidar(distances)
{

}

void Comportement::process()
{

}
