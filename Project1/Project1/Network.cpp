#include "Network.h"
#include <iostream>

void Network::Init(bool leader)
{
    isLeader = leader;

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(54000);

    if (leader)
    {
        bind(sock, (sockaddr*)&addr, sizeof(addr));
        listen(sock, 1);

        std::cout << "Waiting for client...\n";
        peer = accept(sock, nullptr, nullptr);
        std::cout << "Client connected!\n";
    }
    else
    {
        connect(sock, (sockaddr*)&addr, sizeof(addr));
        peer = sock;
        std::cout << "Connected to host!\n";
    }
}

void Network::SendBossState(const BossState& state)
{
    send(peer, (const char*)&state, sizeof(BossState), 0);
}

bool Network::ReceiveBossState(BossState& outState)
{
    fd_set set;
    timeval timeout{};
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;

    FD_ZERO(&set);
    FD_SET(peer, &set);

    int ready = select(0, &set, nullptr, nullptr, &timeout);

    if (ready > 0)
    {
        int bytes = recv(peer, (char*)&outState, sizeof(BossState), 0);
        return bytes == sizeof(BossState);
    }

    return false;
}
