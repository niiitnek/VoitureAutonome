#include "suivrecentre.h"
#include <algorithm>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

SuivreCentre::SuivreCentre(std::array<int, 360> &distancelidar,
                           double _vitesse, QObject *parent)
    : Comportement(distancelidar, parent)
    , vitesse(_vitesse)
{
}

void SuivreCentre::process()
{
    // Filet de sécurité : si aucun des 360 rayons ne voit de mur à moins
    // de SEUIL_PERDU, la voiture n'est plus sur la piste (situation
    // inconnue) -> on s'arrête.
    int mini = *std::min_element(distancesLidar.begin(), distancesLidar.end());
    if (mini >= SEUIL_PERDU)
    {
        emit deplacer(0, 0);
        return;
    }

    // Ouverture frontale : distance mini dans le cône avant (±30°)
    int devant = *std::min_element(distancesLidar.begin() + 150,
                                   distancesLidar.begin() + 211);

    // Dégagement : mur trop près devant -> marche arrière en braquant vers
    // le côté le plus libre, jusqu'à avoir repris de la distance
    if (enDegagement || devant < SEUIL_STOP)
    {
        enDegagement = (devant < SEUIL_REPRISE);
        double cote = (distancesLidar[270] > distancesLidar[90]) ? 1.0 : -1.0;
        emit deplacer(-0.2, 0.6 * cote);
        return;
    }

    // Champ de potentiel : chaque rayon i (angle i-180 degrés) exerce une
    // répulsion proportionnelle à sa distance, projetée latéralement par
    // sin(i°). Un mur à droite (index > 180, sin négatif) pousse vers la
    // gauche et inversement ; les murs frontaux (sin ~ 0) ne braquent pas.
    double potentiel = 0.0;
    for (int i = -90; i <= 90; i++)
        potentiel += distancesLidar[i + 180] * std::sin(i * M_PI / 180.0);

    // Attraction du mur droit : si le mur droit est plus loin que la
    // distance visée, on braque à droite pour aller le chercher (et
    // inversement). Terme dominant dans les grandes zones ouvertes.
    int distanceDroite = *std::min_element(distancesLidar.begin() + 60,
                                           distancesLidar.begin() + 121);

    double angle = GAIN_POTENTIEL * potentiel
                 + GAIN_MUR * (distanceDroite - DISTANCE_CIBLE);
    angle = std::max(-1.0, std::min(1.0, angle));

    // Vitesse réduite quand l'ouverture devant se referme (minimum 25 %)
    double v = vitesse * std::max(0.25, std::min(1.0, devant / 2000.0));

    emit deplacer(v, angle);
}
