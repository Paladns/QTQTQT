#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
// 按钮设置有个styleSheet可以修改样式，假如我想添加其他样式比如，当我鼠标移动到按钮上面的时候、点击的时候，显示的是其他的颜色，这样我需要在哪修改
//
