#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLayout>
#include <QVBoxLayout>

const QString IP_VOITURE = "192.168.1.15";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    //vers pc dirigeant la voiture
    , clientLidar(IP_VOITURE, 4321)            //lidar
    , clientVoiture(IP_VOITURE, 1234)          //vitesse & angle des roues
    , clientStartStop(IP_VOITURE, 1234)        //Boutons
    , clientBatterie(IP_VOITURE, 1235)         //Batterie
    , clientAutotest(IP_VOITURE, 1236)         //Tests des composants (AJOUT 15/12)
{
    ui->setupUi(this);

    // ajout de layout() pour ne plus renvoyer nullptr / plantage sinon
    new QVBoxLayout(ui->widgetLidar);
    new QVBoxLayout(ui->widgetVoiture);
    new QVBoxLayout(ui->widgetBatterie);
    new QVBoxLayout(ui->widgetAutotest);       // AJOUT 15/12

    //connecter les classes à l'UI
    ui->widgetLidar->layout()->addWidget(&lidar);
    ui->widgetVoiture->layout()->addWidget(&voiture);
    ui->widgetBatterie->layout()->addWidget(&batterie);
    ui->widgetAutotest->layout()->addWidget(&autotest);   // AJOUT 15/12

    //connect pour recevoir les valeurs récupérées et les afficher dans les widgets
    connect(&clientLidar, &TCPclient::newDatas,
            &lidar, &WidgetLidar::processTcpDatas);
    connect(&clientVoiture, &TCPclient::newDatas,
            &voiture, &WidgetVoiture::processTcpDatas);
    connect(&clientBatterie, &TCPclient::newDatas,
            &batterie, &::WidgetBatterie::processTcpDatas);
    connect(&clientAutotest, &TCPclient::newDatas,          // AJOUT 15/12
            &autotest, &WidgetAutotest::processTcpDatas);
    //                  --- BOUTONS ---
    connect(ui->bpOn, &QPushButton::clicked, this, &MainWindow::bpStart_clicked);
    connect(ui->bpOff, &QPushButton::clicked, this, &MainWindow::bpStop_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::bpStart_clicked()
{
    clientStartStop.sendDatas("START");
}

void MainWindow::bpStop_clicked()
{
    clientStartStop.sendDatas("STOP");
}