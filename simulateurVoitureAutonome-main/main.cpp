#include "mainwindow.h"

#include <QApplication>
#include <QCommandLineParser>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QCommandLineParser parser;
    parser.addHelpOption();
    // Options pour les tests automatisés sans écran :
    // --circuit N      : charge directement le circuit N (1 à 4)
    // --auto-start     : démarre les voitures tout seul
    // --duree-ms N     : ferme le simulateur après N millisecondes
    // --sans-collisions : désactive les collisions (piste et véhicules)
    QCommandLineOption optCircuit("circuit", "circuit à charger (1-4)", "n");
    QCommandLineOption optStart("auto-start", "démarre les voitures automatiquement");
    QCommandLineOption optDuree("duree-ms", "durée avant fermeture (ms)", "n");
    QCommandLineOption optSansCol("sans-collisions", "désactive les collisions");
    parser.addOptions({optCircuit, optStart, optDuree, optSansCol});
    parser.process(a);

    MainWindow w(7);
    w.show();

    int circuit = parser.value(optCircuit).toInt();
    int dureeMs = parser.value(optDuree).toInt();
    if (circuit >= 1 && circuit <= 4)
        w.modeAutomatique(circuit, parser.isSet(optStart), dureeMs,
                          !parser.isSet(optSansCol));

    return a.exec();
}
