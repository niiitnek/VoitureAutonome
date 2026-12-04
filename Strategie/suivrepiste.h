#ifndef SUIVREPISTE_H
#define SUIVREPISTE_H

#include "comportement.h"

class SuivrePiste : public Comportement
{
public:
    explicit SuivrePiste(std::array<int, 360> &distances, QObject *parent = nullptr);
public slots:
    void process() override;

private:
    // Indices du lidar : 180 = avant, 90 = cote droit, 270 = cote gauche,
    // 135 = diagonale avant droit, 225 = diagonale avant gauche (distances en mm)
    static const int INDICE_AVANT = 180;
    static const int INDICE_DROITE = 90;
    static const int INDICE_GAUCHE = 270;
    static const int INDICE_DIAG_DROITE = 135;
    static const int INDICE_DIAG_GAUCHE = 225;

    static constexpr double KC = 0.002;              // gain de recentrage dans le couloir
    static constexpr double KDD = 0.002;             // gain d'anticipation des virages
    static constexpr double VITESSE_NOMINALE = 0.4;  // commande vitesse [-1 ; 1]
    static constexpr double VITESSE_MINI = 0.35;
    static constexpr double ECART_MAX = 250.0;       // butee de l'ecart lateral (mm)
    static const int SEUIL_RALENTI = 800;            // mm, devant plus court -> on ralentit
    static const int DISTANCE_REFERENCE = 1600;      // mm
};

#endif // SUIVREPISTE_H
