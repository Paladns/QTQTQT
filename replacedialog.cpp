#include "replacedialog.h"
#include "ui_replacedialog.h"
#include <QMessageBox>

replaceDialog::replaceDialog(QWidget *parent,QPlainTextEdit *textEdit)
    : QDialog(parent)
    , ui(new Ui::replaceDialog)
{
    ui->setupUi(this);

    pTextEdit = textEdit;
    //默认开始时向下查找的
    ui->btnDown->setChecked(true);
}

replaceDialog::~replaceDialog()
{
    delete ui;
}

void replaceDialog::on_btnFind_clicked()
{
    QString target = ui->findEdit->text();      //文本内容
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

void replaceDialog::on_btnReplace_clicked()
{
    QString target = ui->findEdit->text();
    QString to = ui->replaceEdit->text();
    if ((pTextEdit != nullptr) && (target != "") && (to != "")) {
        QString selText = pTextEdit->textCursor().selectedText();
        if (selText == target) {
            pTextEdit->insertPlainText(to);
        }
        on_btnFind_clicked();
    }
}


void replaceDialog::on_btnReplaceAll_clicked()
{
    QString target = ui->findEdit->text();
    QString to = ui->replaceEdit->text();
    if ((pTextEdit != nullptr) && (target != "") && (to != "")) {
        QString text = pTextEdit->toPlainText();
        text.replace(target, to, ui->cbFont->isChecked() ? Qt::CaseSensitive : Qt::CaseInsensitive);
        pTextEdit->clear();
        pTextEdit->insertPlainText(text);
    }
}


void replaceDialog::on_btnCancel_clicked()
{
    accept();     //退出
}

