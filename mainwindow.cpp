#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "aboutdialog.h"
#include "searchdialog.h"
#include "replacedialog.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QColorDialog>
#include <QFontDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    textChanged = false;        //开始默认为false
    on_actionNew_triggered();

    //设置两个 状态栏的label
    statusLable.setMaximumWidth(200);
    statusLable.setText("length: "+QString::number(0)+"        lines: "+QString::number(1));
    ui->statusbar->addPermanentWidget(&statusLable);

    statusCursorLable.setMaximumWidth(200);
    statusCursorLable.setText("ln: "+QString::number(0)+"        col: "+QString::number(1));
    ui->statusbar->addPermanentWidget(&statusCursorLable);

    QLabel *author = new QLabel(ui->statusbar);
    author->setText("CBH");
    ui->statusbar->addPermanentWidget(author);



    ui->actionCopy->setEnabled(false);
    ui->actionCut->setEnabled(false);
    ui->actionPaste->setEnabled(false);
    ui->actionUndo->setEnabled(false);
    ui->actionRedo->setEnabled(false);



    //这个自动换行原来是什么状态就什么状态
    QPlainTextEdit::LineWrapMode mode = ui->textEdit->lineWrapMode();
    if (mode == QTextEdit::NoWrap) {
        ui->textEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
        ui->actionAutoNewLine->setChecked(true);
    } else {
        ui->textEdit->setLineWrapMode(QPlainTextEdit::NoWrap);
        ui->actionAutoNewLine->setChecked(false);
    }

    //状态栏和工具栏 开始的时候显示高亮

    ui->actionTools->setChecked(true);
    ui->actionStatus->setChecked(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_action_About_triggered()
{
    aboutDialog dial;
    dial.exec();
}


void MainWindow::on_actionFind_triggered()
{
    searchDialog dial(this,ui->textEdit);
    dial.exec();
}


void MainWindow::on_actionReplace_triggered()
{
    replaceDialog dial(this,ui->textEdit);;
    dial.exec();
}


void MainWindow::on_actionNew_triggered()
{
    if(!userEditConfirmed())
        return;

    ui->textEdit->clear();
    this->setWindowTitle(tr("新建文本文件 -编辑器"));

    //新建的时候 filePath要刷新一下
    filePath = "";      //设置为空 这样的话 保存操作就不会冲突

    textChanged = false;        //避免会变为true
}


void MainWindow::on_actionOpen_triggered()
{
    if(!userEditConfirmed())
        return;

    QString filename = QFileDialog::getOpenFileName(this, "打开文件", ".",
                                                    tr("Text files (*.txt) ;; All (*.*)"));
    QFile file(filename);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, "...", "打开文件失败");
        return;
    }

    filePath = filename;        //能够打开就保存当前操作的名字


    QTextStream in(&file);
    QString text = in.readAll();
    ui->textEdit->insertPlainText(text);
    file.close();

    this->setWindowTitle(QFileInfo(filename).absoluteFilePath());

    textChanged = false;        //避免会变为true
}


void MainWindow::on_actionSave_triggered()
{
    QFile file;
    if (filePath.isEmpty()) { // 如果还没有打开过文件（filePath为空），则弹出保存对话框
        QString filename = QFileDialog::getSaveFileName(this, "保存文件", ".",
                                                        tr("Text files (*.txt)"));
        if (filename.isEmpty()) { // 用户取消了保存对话框
            return;
        }
        filePath = filename;
        file.setFileName(filePath);
    } else { // 如果已经有打开的文件（filePath不为空），直接用该路径
        file.setFileName(filePath);
    }

    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, "...", "打开保存文件失败");
        return;
    }

    QTextStream out(&file);
    QString text = ui->textEdit->toPlainText();
    out << text;
    file.flush();
    file.close();

    this->setWindowTitle(QFileInfo(filePath).absoluteFilePath());
}


void MainWindow::on_actionSaveAs_triggered()
{
    QString filename = QFileDialog::getSaveFileName(this, "保存文件", ".",
                                                    tr("Text files (*.txt)"));
    QFile file(filename);
    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, "...", "打开保存文件失败");
        return;
    }

    filePath = filename;
    QTextStream out(&file);
    QString text = ui->textEdit->toPlainText();
    out << text;
    file.flush();
    file.close();

    this->setWindowTitle(QFileInfo(filePath).absoluteFilePath());
}


//当有文本发生变化的时候
void MainWindow::on_textEdit_textChanged()
{
    if (!textChanged) {
        this->setWindowTitle("*" + this->windowTitle());
        textChanged = true;
    }


    statusLable.setText("length: " + QString::number(ui->textEdit->toPlainText().length()) +
                        " lines: " +
                        QString::number(ui->textEdit->document()->lineCount()));
}

bool MainWindow::userEditConfirmed()
{
    if(textChanged){
        QString path = (filePath != "") ? filePath : "无标题.txt";

        QMessageBox msg(this);
        msg.setIcon(QMessageBox::Question);
        msg.setWindowTitle("...");
        msg.setWindowFlag(Qt::Drawer);
        msg.setText(QString("是否将更改保存到\n") + "\"" + path + "\" ?");
        msg.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        int r = msg.exec();
        switch ( r ) {
        case QMessageBox::Yes:
            on_actionSave_triggered();
            break;
        case QMessageBox::No:
            textChanged = false;
            break;
        case QMessageBox::Cancel:
            return false;
        }
    }
    return true;
}


void MainWindow::on_actionCopy_triggered()
{
    ui->textEdit->copy();
    ui->actionPaste->setEnabled(true);
}


void MainWindow::on_actionPaste_triggered()
{
    ui->textEdit->paste();
}


void MainWindow::on_actionCut_triggered()
{
    ui->textEdit->cut();
    ui->actionPaste->setEnabled(true);
}


void MainWindow::on_actionUndo_triggered()
{
    ui->textEdit->undo();
}


void MainWindow::on_actionRedo_triggered()
{
    ui->textEdit->redo();
}


void MainWindow::on_textEdit_copyAvailable(bool b)
{
    ui->actionCopy->setEnabled(b);
    ui->actionCut->setEnabled(b);
    ui->actionPaste->setEnabled(b);
}


void MainWindow::on_textEdit_undoAvailable(bool b)
{
    ui->actionUndo->setEnabled(b);
}


void MainWindow::on_textEdit_redoAvailable(bool b)
{
    ui->actionRedo->setEnabled(b);
}

//调整字体颜色
void MainWindow::on_actionFontColor_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "选择颜色");
    if (color.isValid()) {
        ui->textEdit->setStyleSheet(QString("QPlainTextEdit {color: %1}").arg(color.name()));
    }
}


void MainWindow::on_actionFontBackground_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "选择颜色");
    if (color.isValid()) {
        ui->textEdit->setStyleSheet(QString("QPlainTextEdit {background-color: %1}").arg(color.name()));
    }
}


//调整编辑器背景颜色
void MainWindow::on_actionIDEBackgroundColor_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "选择颜色");
    if (color.isValid()) {
        ui->textEdit->setStyleSheet(QString("QPlainTextEdit {background-color: %1}").arg(color.name()));
    }
}

//自动换行
void MainWindow::on_actionAutoNewLine_triggered()
{
    QPlainTextEdit::LineWrapMode mode = ui->textEdit->lineWrapMode();
    if (mode == QTextEdit::NoWrap) {
        ui->textEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
        ui->actionAutoNewLine->setChecked(true);
    } else {
        ui->textEdit->setLineWrapMode(QPlainTextEdit::NoWrap);
        ui->actionAutoNewLine->setChecked(false);
    }
}

//调整 字体大小
void MainWindow::on_actionFont_triggered()
{
    bool ok = false;
    QFont font = QFontDialog::getFont(&ok,this);    //获取当前的字体
    if(ok)
        ui->textEdit->setFont(font);
}

// 是否显示工具栏
void MainWindow::on_actionTools_triggered()
{
    bool visiable = ui->toolBar->isVisible();
    ui->toolBar->setVisible(!visiable);
    ui->actionTools->setChecked(!visiable);
}

// 状态栏
void MainWindow::on_actionStatus_triggered()
{
    bool visiable = ui->statusbar->isVisible();
    ui->statusbar->setVisible(!visiable);
    ui->actionStatus->setChecked(!visiable);
}


void MainWindow::on_action_A_triggered()
{
    ui->textEdit->selectAll();
}


void MainWindow::on_actionExit_triggered()
{
    if(userEditConfirmed())
        exit(0);
    else
        ;       //这个userEdit包含就有操作了

}

//内置槽函数 表示有位置的变化
void MainWindow::on_textEdit_cursorPositionChanged()
{
    int col = 0;
    int ln = 0;
    int flg = -1;
    int pos = ui->textEdit->textCursor().position();
    QString text = ui->textEdit->toPlainText();

    for (int i = 0; i < pos; i++) {
        if (text[i] == '\n') {
            ln ++;
            flg = i;
        }
    }

    flg ++;
    col = pos - flg;
    statusCursorLable.setText("Ln: " + QString::number(ln + 1) + "  Col: " + QString::number(col + 1));
}




void MainWindow::on_actionShowLine_triggered(bool checked)
{
    ui->textEdit->hideLineNumberArea(checked);
}

