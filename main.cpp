#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setOrganizationName("Weszta-T");
    a.setApplicationName("ecalc");
    QLocale c(QLocale::C);
    c.setNumberOptions(QLocale::RejectGroupSeparator | QLocale::OmitGroupSeparator);
    QLocale::setDefault(c);
    MainWindow w;
    w.show();
    
    return a.exec();
}
