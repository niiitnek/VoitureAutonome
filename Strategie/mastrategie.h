#ifndef MASTRATEGIE_H
#define MASTRATEGIE_H

#include "strategie.h"
#include "comportement.h"

class MaStrategie : public Strategie
{
    Q_OBJECT
public:
    explicit MaStrategie(Materiel &_materiel);
    // Filet de sécurité : la reprise dynamique (marche arrière de dégagement)
    // est gérée dans SuivreCentre ; ce seuil n'arrête la voiture qu'en dernier
    // recours, si un obstacle est vraiment collé au pare-chocs.
    static constexpr int SEUIL_STOP = 100; // mm, distance frontale mini
    static int distanceMinSecteur(const std::array<int, 360> &distances,
                                  int centreDegres, int demiLargeurDegres);
public slots:
    void process() override;
private slots:
    // Active le comportement correspondant à l'état annoncé par changeState
    void appliquerEtat(EtatVoiture etat);
private:
    EtatVoiture  etatCourant;
    Comportement *comportementStop;
    Comportement *comportementSuivreBord;
    Comportement *comportementCourant;
};

#endif // MASTRATEGIE_H
