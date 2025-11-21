#ifndef REPLACEDIALOG_H
#define REPLACEDIALOG_H

#include <QDialog>
#include <QPlainTextEdit>

namespace Ui {
class replaceDialog;
}

class replaceDialog : public QDialog
{
    Q_OBJECT

public:
    explicit replaceDialog(QWidget *parent = nullptr, QPlainTextEdit *textEdit=nullptr);
    ~replaceDialog();

private slots:
    void on_btnFind_clicked();

    void on_btnReplace_clicked();

    void on_btnReplaceAll_clicked();

    void on_btnCancel_clicked();

private:
    Ui::replaceDialog *ui;

    QPlainTextEdit *pTextEdit;
};

#endif // REPLACEDIALOG_H
