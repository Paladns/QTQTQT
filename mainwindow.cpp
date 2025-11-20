#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //设置两个 label
    statusLable.setMaximumWidth(150);
    statusLable.setText("length: "+QString::number(0)+"        lines: "+QString::number(1));
    ui->statusbar->addPermanentWidget(&statusLable);

    statusCursorLable.setMaximumWidth(150);
    statusCursorLable.setText("ln: "+QString::number(0)+"        col: "+QString::number(1));
    ui->statusbar->addPermanentWidget(&statusCursorLable);

    QLabel *author = new QLabel(ui->statusbar);
    author->setText("CBH");
    ui->statusbar->addPermanentWidget(author);

}

MainWindow::~MainWindow()
{
    delete ui;
}
