#include <QTcpServer>
#include <QTcpSocket>
#include <QByteArray>
#include <QDebug>
#include <string>
#include <QCoreApplication>

class Server : public QObject
{
    Q_OBJECT
public:
    explicit Server(QObject *parent = nullptr) : QObject(parent)
    {
        connect(&m_server, &QTcpServer::newConnection, this, &Server::onNewConnection);
        m_server.listen(QHostAddress::Any, 0);
        qDebug() << "Server listening on port" << m_server.serverPort();
    }
private slots:
    void onNewConnection()
    {
        while (m_server.hasPendingConnections())
        {
            QTcpSocket *client = m_server.nextPendingConnection();
            connect(client, &QTcpSocket::readyRead, this, [client]()
                    {
                QByteArray data = client->readAll();
                qDebug() << "Received from "<< client->peerAddress().toString()  <<" : " << data; });
            connect(client, &QTcpSocket::disconnected, client, &QObject::deleteLater);
            connect(client, &QTcpSocket::disconnected, this, [client]()
                    { qDebug() << client->peerAddress().toString() << " Disconnected"; });
        }
    }

private:
    int m_port;
    QTcpServer m_server;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    Server server();
    return app.exec();
}

#include "dummy_load.moc"
