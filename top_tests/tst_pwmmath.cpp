#include <QtTest>
#include "include/pwmmath.hpp"
#include <vector>
class TstPwmMath : public QObject
{
    Q_OBJECT
private slots:
    void testTest();
    void testInit();
    void testVertical();
};

void TstPwmMath::testTest()
{
    QCOMPARE(1, 1);
}
void TstPwmMath::testInit()
{
    using namespace std::chrono_literals;
    PwmMath *math = new PwmMath();
    QSignalSpy *spy = new QSignalSpy(math, &PwmMath::outgoingPWMData);
    math->init();
    QCOMPARE(spy->count(), 1);
    QList<QVariant> args = spy->takeFirst();
    QCOMPARE(args[0].toInt(), 1500);
    QCOMPARE(args[1].toInt(), 1500);
    QCOMPARE(args[2].toInt(), 1500);
    QCOMPARE(args[3].toInt(), 1500);
    QCOMPARE(args[4].toInt(), 1500);
    QCOMPARE(args[5].toInt(), 1500);
}
void TstPwmMath::testVertical()
{
    using namespace std::chrono_literals;
    PwmMath *math = new PwmMath();
    QSignalSpy *spy = new QSignalSpy(math, &PwmMath::outgoingPWMData);
    math->incomingControllerData({0, 0, 0, 1});
    QCOMPARE(spy->count(), 1);
    QList<QVariant> args = spy->takeFirst();
    QCOMPARE(args[0].toInt(), 1500);
    QCOMPARE(args[1].toInt(), 1500);
    QCOMPARE(args[2].toInt(), 1500);
    QCOMPARE(args[3].toInt(), 1500);
    QCOMPARE(args[4].toInt(), 1700);
    QCOMPARE(args[5].toInt(), 1700);
}
QTEST_GUILESS_MAIN(TstPwmMath);
#include "tst_pwmmath.moc"