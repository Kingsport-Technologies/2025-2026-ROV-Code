#include <QtTest>
#include <QTcpServer>
#include <QByteArray>
#include <QString>
#include "include/outgoingserver.hpp"

class TstOutgoingServer : public QObject
{
    Q_OBJECT
private slots:
    void basicTest();
    void sendMessageTest();
    void sendPwmValuesTest();
};

void TstOutgoingServer::basicTest()
{
    QCOMPARE(5, 5);
}
void TstOutgoingServer::sendMessageTest()
{
    QTcpServer server;
    QVERIFY(server.listen(QHostAddress::LocalHost, 0));
    QString msg;
    connect(&server, &QTcpServer::newConnection, &server, [&server, &msg]
            {
        QTcpSocket *sock = server.nextPendingConnection();
        connect(sock, &QTcpSocket::readyRead, sock, [sock, &msg] {
            QByteArray data = sock->readAll();
            sock->disconnectFromHost();
            msg = QString::fromUtf8(data);
        }); });
    outgoingserver *client = new outgoingserver();
    client->start("127.0.0.1", server.serverPort());
    client->sendMessage("ping");
    client->flush(1000);
    QTRY_COMPARE(msg, QString("ping"));
    delete client;
}
void TstOutgoingServer::sendPwmValuesTest()
{
    QTcpServer server;
    QVERIFY(server.listen(QHostAddress::LocalHost, 0));
    QString msg;
    connect(&server, &QTcpServer::newConnection, &server, [&server, &msg]
            {
        QTcpSocket *sock = server.nextPendingConnection();
        connect(sock, &QTcpSocket::readyRead, sock, [sock, &msg] {
            QByteArray data = sock->readAll();
            sock->disconnectFromHost();
            msg = QString::fromUtf8(data);
        }); });
    outgoingserver *client = new outgoingserver();
    client->start("127.0.0.1", server.serverPort());
    client->sendPwmInstructions(1200, 1300, 1400, 1500, 1600, 1700);
    client->flush(1000);
    // TODO use JSON comparison
    QTRY_COMPARE(msg, QString(R"({"thrusters":{"hbl":1300,"hbr":1500,"hfl":1200,"hfr":1400,"vl":1600,"vr":1700},"type":"pwm"})"));
    delete client;
}
QTEST_GUILESS_MAIN(TstOutgoingServer);
#include "tst_outgoing_server.moc"