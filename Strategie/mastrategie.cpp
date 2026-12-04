#include "mastrategie.h"
#include <QDebug>

MaStrategie::MaStrategie(Materiel &_materiel)
    : Strategie(_materiel)
    , etatCourant(EtatVoiture::Stop)
    , comportementStop(new Stop(distanceLidar, this))
    , comportementSuivrePiste(new SuivrePiste(distanceLidar, this))
    , comportementCourant(comportementStop)
{
    // Les ordres de deplacement des comportements vont vers le materiel
    connect(comportementStop, &Comportement::deplacer, &materiel, &Materiel::deplacer);
    connect(comportementSuivrePiste, &Comportement::deplacer, &materiel, &Materiel::deplacer);

    // Quand l'etat change, on change de comportement
    connect(this, &Strategie::changeState, this, &MaStrategie::appliquerEtat);
}

void MaStrategie::process()
{
    // Obstacle le plus proche dans un cone devant la voiture
    int devant = materiel.distanceMinSecteur(170, 190);

    // Hysteresis : Stop sous SEUIL_STOP, reprise au-dela de SEUIL_REPRISE
    EtatVoiture nouvelEtat = etatCourant;
    if (etatCourant == EtatVoiture::Stop)
        nouvelEtat = (devant > SEUIL_REPRISE) ? EtatVoiture::SuivrePiste : EtatVoiture::Stop;
    else
        nouvelEtat = (devant < SEUIL_STOP) ? EtatVoiture::Stop : EtatVoiture::SuivrePiste;

    if (nouvelEtat != etatCourant)
    {
        etatCourant = nouvelEtat;
        emit changeState(etatCourant);
    }

    comportementCourant->process();
}

void MaStrategie::appliquerEtat(EtatVoiture etat)
{
    switch (etat)
    {
    case EtatVoiture::Stop:
        comportementCourant = comportementStop;
        break;
    case EtatVoiture::SuivrePiste:
        comportementCourant = comportementSuivrePiste;
        break;
    }
    qDebug() << "Nouvel etat :" << (etat == EtatVoiture::Stop ? "Stop" : "SuivrePiste");
}
