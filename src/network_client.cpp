#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "../include/AI.h"
#include "../include/Utils.h"

int main() {
    const char* server_ip = "127.0.0.1"; // im echten Match-Server ersetzt Docker "gameserver"
    const int server_port = 5555;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "Socket konnte nicht erstellt werden\n";
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    server_addr.sin_addr.s_addr = inet_addr(server_ip);

    if (connect(sock, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Verbindung zum Server fehlgeschlagen\n";
        return 1;
    }

    std::cout << "Verbunden mit Server " << server_ip << ":" << server_port << std::endl;

    char buffer[2048] = {0};
    ssize_t bytes_received = read(sock, buffer, sizeof(buffer) - 1);
    if (bytes_received <= 0) {
        std::cerr << "Fehler beim Empfangen\n";
        close(sock);
        return 1;
    }

    std::string input_board(buffer);
    std::cout << "Empfangenes Brett: " << input_board << std::endl;

    AI ki{input_board};
    int move_count = 0;
    std::tuple<uint64_t, uint64_t, int> best_move = ki.alphaBeta(6, move_count);

    std::string move_str = Utils::convert::moveToString(best_move);
    send(sock, move_str.c_str(), move_str.size(), 0);
    std::cout << "Gesendeter Zug: " << move_str << std::endl;

    close(sock);
    return 0;
}