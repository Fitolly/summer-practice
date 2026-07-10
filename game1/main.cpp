#include <QApplication>
#include <QtTest/QTest>
#include "mainwindow.h"
#include "car.h"

// Класс тест-кейса внутри main.cpp для простоты сборки
class GameTests : public QObject {
    Q_OBJECT

private slots:
    void test_default_car_constructor() {
        Car test_car;
        QCOMPARE(test_car.get_speed(), 50);
        QCOMPARE(test_car.get_lane(), 1);
    }

    void test_negative_speed_exception() {
        Car test_car;
        QVERIFY_EXCEPTION_THROWN(test_car.set_speed(-10), std::logic_error);
    }
};

int main(int argc, char* argv[]) {
    // 1. Запуск юнит-тестов перед стартом GUI
    GameTests test_obj;
    QTest::qExec(&test_obj, argc, argv);

    // 2. Старт основного игрового приложения
    QApplication app(argc, argv);
    MainWindow window;
    window.setWindowTitle("Super Racing Manager v2");
    window.resize(900, 600);
    window.show();
    return app.exec();
}

#include "main.moc"