#ifndef SUIVRECENTRE_H
#define SUIVRECENTRE_H

#include "comportement.h"

// Comportement unique pour tous les circuits : conduite réactive par lidar.
// - Champ de potentiel : chaque rayon avant (-90° à +90°) pousse la voiture
//   à l'opposé des obstacles -> recentrage naturel dans un couloir étroit.
// - Attraction du mur droit : la voiture rejoint et suit le mur droit à
//   distance constante -> direction de course constante même dans les
//   grandes zones ouvertes où le champ de potentiel seul hésite.
// - Vitesse réduite quand l'ouverture devant se referme.
// - Dégagement en marche arrière si un mur est trop près devant.
// - Arrêt de sécurité si plus aucun mur n'est visible (hors piste).
class SuivreCentre : public Comportement
{
    Q_OBJECT
public:
    explicit SuivreCentre(std::array<int, 360> &distancelidar,
                          double _vitesse, QObject *parent = nullptr);
public slots:
    void process() override;
protected:
    double vitesse;
    bool enDegagement = false;   // manoeuvre de marche arrière en cours

    static constexpr double GAIN_POTENTIEL = 0.001;   // braquage par mm de répulsion
    static constexpr double GAIN_MUR = 0.0005;        // braquage par mm d'écart au mur droit
    static constexpr int DISTANCE_CIBLE = 500;        // mm, distance visée au mur droit
    static constexpr int SEUIL_STOP = 200;            // mm, déclenchement du dégagement
    static constexpr int SEUIL_REPRISE = 500;         // mm, fin du dégagement
    static constexpr int SEUIL_PERDU = 2000;          // mm, plus aucun mur visible -> arrêt
};

#endif // SUIVRECENTRE_H
