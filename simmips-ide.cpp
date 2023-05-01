#include "VirtualMachineGUI.hpp"
#include "VirtualMachine.hpp"
#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

int main(int argc, char* argv[]) 
{
    QApplication app(argc, argv);

    QString filename;
    if (argc > 1) {
        filename = QString(argv[1]);
    }
    if (argc > 2) {
        QMessageBox::critical(nullptr, "Error", "Only one file can be opened at a time.");
        return 1;
    }
    VirtualMachineGUI vmGUI;
    if (!filename.isEmpty()) {
        vmGUI.load(filename);
    }
    vmGUI.show();

    return app.exec();
}
