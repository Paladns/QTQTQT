#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStack>
#include <QDebug>
#include "math.h"
#include <QKeyEvent>        //添加键盘事件
#include <QMap>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    //操作数
    QString operand;
    QStack<QString> operands;       //操作数存储

    //操作符
    QString opcode;
    QStack<QString> opcodes;       //存储操作符

    //按键宏 到 按钮的映射
    QMap<int,QPushButton *> btnNums;

    QString calculation(bool *ok=NULL);     //计算函数

protected:
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
    void keyReleaseEvent(QKeyEvent *event); //键盘松开事件



private slots:
    void btnNumClicked();
    void btnDouOpeClicked();   //当操作符点击的时候
    void btnSigOpeClicked();

    void on_btnPoint_clicked();

    void on_btnBack_clicked();

    void on_btnClear_clicked();

    void on_btnEqual_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
