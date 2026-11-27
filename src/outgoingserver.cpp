#include "outgoingserver.hpp"

outgoingserver::outgoingserver()
{
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    serverAddress.sin_family = AF_INET;
    connected = false;
    m_socket = new QTcpSocket(this);
    m_server = this;
}

outgoingserver::~outgoingserver()
{
    if (connected)
    {
        close(clientSocket);
    }
}

bool outgoingserver::start(const char *ip, int port)
{
    m_socket->abort();
    m_socket->connectToHost(ip, port);
    // connectToHost is asynchronous; block until connected or timeout.
    if (!m_socket->waitForConnected(3000))
    {
        qWarning() << "connect to" << ip << port << "failed:" << m_socket->errorString();
        emit changedConnectionStatus(false);
        return false;
    }
    m_socket->setSocketOption(QAbstractSocket::LowDelayOption, 1);
    connected = true;
    std::cout << "connected" << std::endl;
    emit changedConnectionStatus(true);
    return true;
}
void outgoingserver::sendMessage(QString content)
{
    if (!(m_socket->state() == QAbstractSocket::ConnectedState))
        return;
    QByteArray data = content.toUtf8();
    qint64 bytesWritten = m_socket->write(data);

    if (bytesWritten == -1)
    {
        qWarning() << "Failed to write to socket:" << m_socket->errorString();
    }
}
bool outgoingserver::flush(int timeoutMs)
{
    if (m_socket->bytesToWrite() == 0)
        return true;
    return m_socket->waitForBytesWritten(timeoutMs);
}
void outgoingserver::sendPwmInstructions(int hfl, int hbl, int hfr, int hbr, int vl, int vr)
{
    json j;
    j["type"] = "pwm";
    j["thrusters"]["hfl"] = hfl;
    j["thrusters"]["hbl"] = hbl;
    j["thrusters"]["hfr"] = hfr;
    j["thrusters"]["hbr"] = hbr;
    j["thrusters"]["vl"] = vl;
    j["thrusters"]["vr"] = vr;

    sendMessage(QString::fromStdString(j.dump()));
}
void outgoingserver::startServer()
{
    if (!connected)
    {
        QSettings *settings = new QSettings("KTech", "2526Dreamer");
        start(settings->value("robot/ip").toString().toLocal8Bit().data(), settings->value("robot/port").toInt());
    }
}
double outgoingserver::getPing()
{
    return rtt_ms;
}

outgoingserver *outgoingserver::getoutgoingserver()
{
    return m_server;
}