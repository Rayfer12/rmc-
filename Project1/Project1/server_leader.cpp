#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include "Entity.h"

int main()
{
    Player player({ 1000, 500 });
    Boss boss({ 600, 300 });

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 1);

    std::cout << "Leader server running on port 9000...\n";
    int client_fd = accept(server_fd, nullptr, nullptr);

    InputState input;

    while (true)
    {
        recv(client_fd, &input, sizeof(InputState), 0);

        player.Update(0.016f, boss.pos, input);
        boss.Update(0.016f, player);

        send(client_fd, &player.pos, sizeof(Vector2), 0);
        send(client_fd, &boss.pos, sizeof(Vector2), 0);
    }
}
