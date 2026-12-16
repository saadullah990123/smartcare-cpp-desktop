#include "gui/MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("SmartCare"));
    QCoreApplication::setApplicationName(QStringLiteral("SmartCare"));
    QCoreApplication::setApplicationVersion(QStringLiteral("0.1.0"));

    MainWindow window;
    window.resize(960, 640);
    window.show();

    return application.exec();
}
