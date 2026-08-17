#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi(this);
}

MainWindow::~MainWindow()
{
}


void MainWindow::on_pushButton_clicked()
{
    //double lat = 35.0;
    //double lon = 135.0;
    double min = 1/60.0;
    for(int i = 0; i < 100; i++){
		graphicsView->addGpsPoint(m_lat0, m_lon0);
		m_lat0 += min*0.001;
		m_lon0 += min*0.001;
    }
}

