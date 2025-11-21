#include "searchdialog.h"
#include "ui_searchdialog.h"
#include <QMessageBox>

searchDialog::searchDialog(QWidget *parent,QPlainTextEdit *textEdit)
    : QDialog(parent)
    , ui(new Ui::searchDialog)
{
    ui->setupUi(this);

    pTextEdit = textEdit;

    //默认开始时向下查找的
    ui->btnDown->setChecked(true);
}

searchDialog::~searchDialog()
{
    delete ui;
}

void searchDialog::on_btFindNext_clicked()
{
    QString target = ui->lineEdit->text();      //文本内容
    QString text = pTextEdit->toPlainText();
    QTextCursor c = pTextEdit->textCursor();


    //啥也没有的时候
    if (target == "" || pTextEdit == nullptr)
        return;


    int index = -1;
    if (ui->btnDown->isChecked()) {
        index = text.indexOf(target, c.position(),ui->cbFont->isChecked()? Qt::CaseSensitive : Qt::CaseInsensitive);
        if (index >= 0) {
            c.setPosition(index);
            c.setPosition(index + target.length(), QTextCursor::KeepAnchor);
            pTextEdit->setTextCursor(c);
        }
    } else if (ui->btnUp->isChecked()) {
        index = text.lastIndexOf(target, c.position() - text.length() - 1,ui->cbFont->isChecked()? Qt::CaseSensitive : Qt::CaseInsensitive);
        if (index >= 0) {
            c.setPosition(index + target.length());
            c.setPosition(index, QTextCursor::KeepAnchor);
            pTextEdit->setTextCursor(c);
        }
    }

    if(index < 0){
        QMessageBox msg(this);
        msg.setWindowTitle("提示");
        msg.setText(QString("找不到 ")+target);
        msg.setWindowFlag(Qt::Drawer);
        msg.setIcon(QMessageBox::Question);
        msg.setStandardButtons(QMessageBox::Ok);
        msg.exec();
    }
}


void searchDialog::on_btCancel_clicked()
{
    accept();       //退出了
}

