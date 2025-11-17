#include <QApplication>
#include "final_app.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    FinalApp window;
    window.show();
    
    return app.exec();
}

