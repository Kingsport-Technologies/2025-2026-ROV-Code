#include "outgoingserver.hpp"
#include <QCoreApplication>

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    outgoingserver server;
    if (!server.start("localhost", 12345))
        return 1;
    server.sendMessage("ping");
    server.flush();
    return 0;
}
