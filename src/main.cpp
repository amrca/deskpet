#include <QApplication>
#include "pet.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(true);

    PetWindow pet;
    pet.show();

    return app.exec();
}
