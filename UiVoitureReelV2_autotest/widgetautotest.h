#ifndef WIDGETAUTOTEST_H
#define WIDGETAUTOTEST_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QList>

// AJOUT 15/12 : tests des composants envoyés par la voiture au démarrage (port 1236).
// Une ligne de texte par composant, avec un rond VERT si c'est bon, ORANGE si panne mineure, ROUGE sinon.
// Trames reçues : "NOM|ETAT|détail"   (ETAT = OK, ATTENTION ou ECHEC)
//   "DEBUT|11|15/12 15:40"  -> nouveaux tests : on efface les anciennes lignes
//   "Lidar|OK|512 points"   -> une ligne
//   "BILAN|OK|11 sur 11 OK" -> le résumé, en gras
class WidgetAutotest : public QWidget
{
    Q_OBJECT
public:
    explicit WidgetAutotest(QWidget *parent = nullptr);

public slots:
    void processTcpDatas(QString datas);

private:
    void ajouterLigne(QString texte, QString couleur, bool gras);
    void effacer();

    QVBoxLayout *layoutLignes;
    QList<QWidget *> lignes;
};

#endif // WIDGETAUTOTEST_H
