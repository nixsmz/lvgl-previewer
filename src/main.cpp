#include <QApplication>
#include <QMainWindow>
#include <QIcon>

#include "./driver/driver.hpp"
#include "./ui/ui.h"

int main(int argc, char* argv[]) {
    lv_init();

    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("LVGL Preview");
    window.setWindowIcon(QIcon(":/icon.png"));
    window.setFixedSize(DISP_HOR_RES, DISP_VER_RES);

    QLVGLWidget driver(QSize(DISP_HOR_RES, DISP_VER_RES), &window);

    ui_init();

    window.setCentralWidget(&driver);
    window.show();

    return app.exec();
}
