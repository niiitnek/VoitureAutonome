#include "widgetautotest.h"
#include <QHBoxLayout>

const QString VERT  = "#2e9e3e";
const QString ROUGE = "#d32f2f";
const QString ORANGE = "#f57c00";   // AJOUT 16/12 : panne mineure (TFmini), la voiture démarre
const QString GRIS  = "#9e9e9e";

WidgetAutotest::WidgetAutotest(QWidget *parent) : QWidget(parent)
{
    layoutLignes = new QVBoxLayout(this);
    layoutLignes->setContentsMargins(0, 0, 0, 0);
    layoutLignes->setSpacing(2);
    ajouterLigne("Tests des composants : en attente de la voiture...", GRIS, false);
}

void WidgetAutotest::processTcpDatas(QString datas)
{
    QStringList morceaux = datas.split('|');
    if (morceaux.size() < 3) return;                  // trame incomplète : on l'ignore
    QString nom    = morceaux[0];
    QString etat   = morceaux[1];
    QString detail = morceaux.mid(2).join('|');

    // Vert si OK, orange si ATTENTION (panne mineure), rouge si ECHEC
    QString couleur = ROUGE;
    if (etat == "OK") couleur = VERT;
    if (etat == "ATTENTION") couleur = ORANGE;

    if (nom == "DEBUT") {                             // nouveaux tests : on repart de zéro
        effacer();
        ajouterLigne("Tests du " + detail + " :", GRIS, true);
    }
    else if (nom == "BILAN")
        ajouterLigne(detail, couleur, true);
    else
        ajouterLigne(nom + " : " + detail, couleur, false);
}

// Une ligne = un rond de couleur + le texte
void WidgetAutotest::ajouterLigne(QString texte, QString couleur, bool gras)
{
    QWidget *ligne = new QWidget(this);
    QHBoxLayout *h = new QHBoxLayout(ligne);
    h->setContentsMargins(0, 0, 0, 0);

    QLabel *voyant = new QLabel(ligne);
    voyant->setFixedSize(12, 12);
    voyant->setStyleSheet("background-color: " + couleur + "; border-radius: 6px;");

    QLabel *label = new QLabel(texte, ligne);
    label->setWordWrap(true);
    if (gras) label->setStyleSheet("font-weight: bold;");

    h->addWidget(voyant, 0, Qt::AlignTop);
    h->addWidget(label, 1);
    layoutLignes->addWidget(ligne);
    lignes << ligne;
}

void WidgetAutotest::effacer()
{
    for (QWidget *l : lignes) l->deleteLater();
    lignes.clear();
}
