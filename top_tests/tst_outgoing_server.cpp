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
QTEST_GUILESS_MAIN(TstOutgoingServer);
#include "tst_outgoing_server.moc"