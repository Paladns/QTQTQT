#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    btnNums = {{Qt::Key_0,ui->btnNum0},
               {Qt::Key_1,ui->btnNum1},
               {Qt::Key_2,ui->btnNum2},
               {Qt::Key_3,ui->btnNum3},
               {Qt::Key_4,ui->btnNum4},
               {Qt::Key_5,ui->btnNum5},
               {Qt::Key_6,ui->btnNum6},
               {Qt::Key_7,ui->btnNum7},
               {Qt::Key_8,ui->btnNum8},
               {Qt::Key_9,ui->btnNum9}
    };

    connect(ui->btnNum0,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum1,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum2,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum3,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum4,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum5,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum6,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum7,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum8,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum9,SIGNAL(clicked()),this,SLOT(btnNumClicked()));

    connect(ui->btnPluss,SIGNAL(clicked()),this,SLOT(btnDouOpeClicked()));
    connect(ui->btnSub,SIGNAL(clicked()),this,SLOT(btnDouOpeClicked()));
    connect(ui->btnMult,SIGNAL(clicked()),this,SLOT(btnDouOpeClicked()));
    connect(ui->btnDiv,SIGNAL(clicked()),this,SLOT(btnDouOpeClicked()));

    connect(ui->btnRoot,SIGNAL(clicked()),this,SLOT(btnSigOpeClicked()));       //开根
    connect(ui->btnSquare,SIGNAL(clicked()),this,SLOT(btnSigOpeClicked()));     //平方
    connect(ui->btnInverse,SIGNAL(clicked()),this,SLOT(btnSigOpeClicked()));    //正负逆转
    connect(ui->btnPercent,SIGNAL(clicked()),this,SLOT(btnSigOpeClicked()));    //百分号
    connect(ui->btnDown,SIGNAL(clicked()),this,SLOT(btnSigOpeClicked()));    //倒数
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::btnNumClicked()
{
    // QString str = ui->display->text();
    // QString digit = qobject_cast<QPushButton *>(sender())->text();
    // operand += digit;
    // // QDebug()<<
    // ui->statusbar->showMessage(qobject_cast<QPushButton *>(sender())->text());
    // ui->display->setText(str);

    QString digit = qobject_cast<QPushButton *>(sender())->text();
    //加个 如果开头为0的判断
    if(operand == "0")
        operand = digit;
    else
        operand += digit;
    ui->statusbar->showMessage(operand);
    ui->display->setText(operand);
}


void MainWindow::on_btnPoint_clicked()
{
    if(!operand.contains('.')&&operand=="")     //单纯按个点
        operand += "0.";
    else if(!operand.contains('.'))
        operand += '.';
    ui->display->setText(operand);
}

// 删除功能
void MainWindow::on_btnBack_clicked()
{
    // QString str = ui->display->text();
    // str = str.left(str.length()-1);     //截少一个
    // ui->display->setText(str);
    operand = operand.left(operand.length()-1);
    ui->display->setText(operand);
}


void MainWindow::on_btnClear_clicked()
{
    operand.clear();
    ui->display->setText(operand);
}


QString MainWindow::calculation(bool *ok)
{
    double result=0;
    if(operands.size() == 2 && opcodes.size()>0){       //有操作数 也有操作码
        // 开始计算取操作数 和操作符
        double operand1 = operands.front().toDouble();
        operands.pop_front();
        double operand2 = operands.front().toDouble();
        operands.pop_front();

        // 操作符
        QString op = opcodes.front();
        opcodes.pop_front();
        qDebug() << op;
        if(op == "+"){
            result = operand1+operand2;
            operands.push_back(QString::number(result));
        }else if(op == "-"){
            result = operand1-operand2;
            operands.push_back(QString::number(result));
        }else if(op == "×"){
            result = operand1*operand2;
            operands.push_back(QString::number(result));
        }else if(op == "÷"){
            result = operand1/operand2;
            operands.push_back(QString::number(result));
        }


        ui->statusbar->showMessage("calcalcal"+QString("operands:%1,opcodes:%2").arg(operands.size()).arg(opcodes.size()));
    }else{
        ui->statusbar->showMessage(QString("operands:%1,opcodes:%2").arg(operands.size()).arg(opcodes.size()));
    }

    return QString::number(result);
}

//键盘按钮事件
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    qDebug() << event->key();

    // if(event->key() == Qt::Key_division){
    //     qDebug() << "按下了/";
    // }else if(event->key() == Qt::Key_Multi_key){
    //     qDebug() << "按下了*";
    // }
    if(event->key() >= Qt::Key_0 && event->key() <= Qt::Key_9){
        qDebug() << "num_kick";
        btnNums[event->key()]->click();         //为什么这个可以使
    }else if (event->key() == Qt::Key_Plus) {
        qDebug() << "+ pressed";
    }
    else if (event->key() == Qt::Key_Minus) {
        qDebug() << "- pressed";
    }
    else if (event->key() == Qt::Key_Asterisk) {
        qDebug() << "* pressed";
    }
    else if (event->key() == Qt::Key_Slash) {
        qDebug() << "/ pressed";
    }
    else {
        QWidget::keyPressEvent(event);
    }
}


void MainWindow::keyReleaseEvent(QKeyEvent *event)
{

}


void MainWindow::btnSigOpeClicked()
{
    if(operand != ""){            //操作数非空
        double result = operand.toDouble();        //记录操作前的数
        operand = "";


        QString op = qobject_cast<QPushButton *>(sender())->text();
        qDebug() << op;
        if(op=="%"){                //百分号
            result /= 100.0;
        }else if(op == "1/x"){      //倒数
            if(result==0){
                ui->display->setText("0不能作为除数");
                return;
            }
            result = 1.0/result;
        }else if(op == "x²"){       //平方
            result *= result;
        }else if(op == "√"){        //开方
            result = sqrt(result);
        }else if(op == "±"){        //正负逆转
            result *= -1;
        }
        operand = QString::number(result);
        ui->display->setText(QString::number(result));
    }
}


void MainWindow::btnDouOpeClicked()
{
    // QString opcode = qobject_cast<QPushButton *>(sender())->text();
    opcode = qobject_cast<QPushButton *>(sender())->text();

    if(operand!=""){            //操作数非空就推进去
        operands.push_back(operand);
        operand.clear();        //清空

        opcodes.push_back(opcode);
    }

    QString result = calculation();
    ui->display->setText(result);
    //也要有个计算
}


void MainWindow::on_btnEqual_clicked()
{
    if(operand != ""){
        operands.push_back(operand);
        operand.clear();

    }

    QString result = calculation();
    ui->display->setText(result);
    //这里要有个计算
}

