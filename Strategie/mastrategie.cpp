#include "mastrategie.h"
#include "stop.h"
#include "suivrecentre.h"
#include <QDebug>
#include <climits>

MaStrategie::MaStrategie(Materiel &_materiel)
        : Strategie(_materiel)
        , etatCourant(EtatVoiture::Stop)
{
    // Les comportements lisent le même tableau lidar que la stratégie
    comportementStop       = new Stop(distanceLidar, this);

    // Évitement par champ de potentiel : la somme des répulsions lidar
    // braque vers l'ouverture, vitesse réduite si l'ouverture se referme
    comportementSuivreBord = new SuivreCentre(distanceLidar, 0.3, this);
    comportementCourant    = comportementStop;      // on démarre à l'arrêt

    // Les ordres de déplacement des comportements vont vers le matériel
    connect(comportementStop,       &Comportement::deplacer, &materiel, &Materiel::deplacer);
    connect(comportementSuivreBord, &Comportement::deplacer, &materiel, &Materiel::deplacer);

    // Quand l'état change, on change de comportement
    connect(this, &Strategie::changeState, this, &MaStrategie::appliquerEtat);
}

int MaStrategie::distanceMinSecteur(const std::array<int, 360> &distances,
                                    int centreDegres, int demiLargeurDegres)
{
    // Distance mini dans un secteur autour d'un angle, index 180 = avant
    int mini = INT_MAX;
    for (int a = centreDegres - demiLargeurDegres; a <= centreDegres + demiLargeurDegres; a++)
    {
        int idx = ((a + 180) % 360 + 360) % 360;
        int d = distances[idx];
        if (d > 0 and d < mini) mini = d;
    }
    if (mini == INT_MAX) mini = 0;
    return mini;
}

void MaStrategie::process()
{
    // Obstacle le plus proche dans un cône de 60° devant la voiture
    int devant = distanceMinSecteur(distanceLidar, 0, 30);

    // Si distance vraiment trop faible -> Comportement Stop (filet de sécurité)
    // Sinon                            -> Comportement SuivreCentre
    EtatVoiture nouvelEtat = (devant < SEUIL_STOP) ? EtatVoiture::Stop
                                                   : EtatVoiture::SuivreBord;

    // On n'émet que lors d'un vrai changement (pas à chaque trame)
    if (nouvelEtat != etatCourant) {
        etatCourant = nouvelEtat;
        emit changeState(etatCourant);
    }

    // Le comportement actif calcule et envoie son ordre au matériel
    comportementCourant->process();
}

void MaStrategie::appliquerEtat(EtatVoiture etat)
{
    switch (etat) {
    case EtatVoiture::Stop:
        comportementCourant = comportementStop;
    break;
    case EtatVoiture::SuivreBord:
        comportementCourant = comportementSuivreBord;
    break;
    }
    qDebug() << "Nouvel état :" << (etat == EtatVoiture::Stop ? "Stop" : "SuivreBord");
}
