#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <circuitwidget.h>
#include <controleur.h>
#include <QList>
#include <QLCDNumber>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(int _nbVoitures,QWidget *parent = nullptr);
    ~MainWindow();

    // Mode tests automatisés : charge un circuit, démarre les voitures,
    // et ferme le simulateur après dureeMs (0 = ne ferme jamais)
    void modeAutomatique(int circuit, bool autoStart, int dureeMs,
                         bool collisions = true);

private:
    Ui::MainWindow *ui;
    CircuitWidget circuit;
    int nbVoitures;

    QList<QLCDNumber *> listeWidgetNbTours;
    QList<QLCDNumber *> listeWidgetBestTime;
    QList<QLCDNumber *> listeWidgetTime;
    QList<QColor> listeCouleurs;

    void createWidgetsNbTours();
    void createBpCollisions();
    void createInitBp();
    void createEnableBox();
    void createTimeZone();

private slots:
    void newTimeVoiture(int voiture,int time);
    void newBestTimeVoiture(int voiture,int time);
    void newNbTours(int voiture,int nb);
    void start();
    void stop();


};
#endif // MAINWINDOW_H
