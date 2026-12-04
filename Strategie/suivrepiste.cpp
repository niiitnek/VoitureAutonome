#include "suivrepiste.h"
#include <QtGlobal>

SuivrePiste::SuivrePiste(std::array<int, 360> &distances, QObject *parent)
    : Comportement{distances, parent}
{
}

void SuivrePiste::process()
{
    double dDroite = distancesLidar[INDICE_DROITE];
    double dGauche = distancesLidar[INDICE_GAUCHE];
    double dDiagDroite = distancesLidar[INDICE_DIAG_DROITE];
    double dDiagGauche = distancesLidar[INDICE_DIAG_GAUCHE];
    double devant = distancesLidar[INDICE_AVANT];

    // Ecart lateral au centre du couloir (>0 : la voiture est cote droit)
    double ecart = (dDroite - dGauche) / 2.0;
    if (ecart > ECART_MAX) ecart = ECART_MAX;
    if (ecart < -ECART_MAX) ecart = -ECART_MAX;

    // Recentrage + anticipation : une diagonale avant plus courte que l'autre
    // annonce un virage du cote de cette diagonale
    double angle = KC * (-ecart) + KDD * (dDiagGauche - dDiagDroite);
    if (angle > 1.0) angle = 1.0;
    if (angle < -1.0) angle = -1.0;

    double vitesse = VITESSE_NOMINALE;
    if (devant < SEUIL_RALENTI)
        vitesse = VITESSE_NOMINALE * devant / DISTANCE_REFERENCE;
    if (vitesse < VITESSE_MINI) vitesse = VITESSE_MINI;
    if (vitesse > VITESSE_NOMINALE) vitesse = VITESSE_NOMINALE;

    emit deplacer(vitesse, angle);
}
