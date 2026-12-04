#ifndef MASTRATEGIE_H
#define MASTRATEGIE_H

#include "strategie.h"
#include "comportement.h"
#include "stop.h"
#include "suivrepiste.h"

class MaStrategie : public Strategie
{
    Q_OBJECT
public:
    explicit MaStrategie(Materiel &_materiel);
    static constexpr int SEUIL_STOP = 200;     // mm, devant plus court -> Stop
    static constexpr int SEUIL_REPRISE = 400;  // mm, devant plus long -> SuivrePiste
public slots:
    void process() override;
private slots:
    void appliquerEtat(EtatVoiture etat);
private:
    EtatVoiture etatCourant;
    Comportement *comportementStop;
    Comportement *comportementSuivrePiste;
    Comportement *comportementCourant;
};

#endif // MASTRATEGIE_H
