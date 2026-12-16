#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "tcpclient.h"
#include "widgetlidar.h"
#include "widgetvoiture.h"
#include "widgetbatterie.h"
#include "widgetautotest.h"     // AJOUT 15/12 : tests des composants

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void bpStart_clicked();
    void bpStop_clicked();

private:
    Ui::MainWindow *ui;

    WidgetLidar lidar;
    WidgetVoiture voiture;
    WidgetBatterie batterie;
    WidgetAutotest autotest;          // AJOUT 15/12

    TCPclient clientLidar;
    TCPclient clientVoiture;
    TCPclient clientStartStop;
    TCPclient clientBatterie;
    TCPclient clientAutotest;         // AJOUT 15/12 : port 1236
};
#endif // MAINWINDOW_H
