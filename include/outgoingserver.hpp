#include <string>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <signal.h>
#include <cstring>
#include <iostream>
#include <arpa/inet.h>
#pragma once
#include <QObject>
#include "json.hpp"
#include <QSettings>
#include <netinet/tcp.h>
#include <QTcpSocket>

using json = nlohmann::json;

using namespace std;
class outgoingserver : public QObject
{
    Q_OBJECT
public:
    outgoingserver();
    ~outgoingserver();
    void sendMessage(QString message);
    bool flush(int timeoutMs = 1000);
    bool start(const char *ip, int port);
    double getPing();
    static outgoingserver *getoutgoingserver();
public slots:
    void sendPwmInstructions(int hfl, int hbl, int hfr, int hbr, int vl, int vf);
    // void sendClawInstructions()
    void startServer();
signals:
    void changedPing(double ping);
    void changedConnectionStatus(bool status);

private:
    int clientSocket;
    sockaddr_in serverAddress;
    bool connected;
    double rtt_ms = 0.0;
    QTcpSocket *m_socket = nullptr;
    static inline outgoingserver *m_server;
};