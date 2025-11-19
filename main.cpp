#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    // ===== 1. Socket erstellen =====
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "Fehler: Socket konnte nicht erstellt werden\n";
        return 1;
    }

    // ===== 2. Server-Adresse vorbereiten =====
    const char* SERVER_IP = "141.100.51.201";   // hier IP eintragen
    int SERVER_PORT = 5454;                  // hier Port eintragen

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);

    // ===== 3. Verbinden =====
    if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "Fehler: Verbindung fehlgeschlagen\n";
        return 1;
    }

    std::cout << "Verbunden mit dem Server.\n";

    // ===== 4. Token senden =====
    const char* token = "7DOxY4NIs1Xtzevv/x3aAeKhY7Cwmuv2lMcfBGUkS9cl9jLoAUV9c72gQwYWrWTDGr4\n"; // <-- hier deinen Token eintragen
    send(sock, token, strlen(token), 0);

    // ===== 5. Antwort empfangen =====
    char buffer[1024];
    int len = recv(sock, buffer, sizeof(buffer)-1, 0);

    if (len > 0) {
        buffer[len] = '\0'; // C-String Abschluss
        std::cout << "Server-Antwort: " << buffer << "\n";
    }

    // ===== 6. Verbindung schließen =====
    close(sock);
    std::cout << "Verbindung geschlossen.\n";

    return 0;
}
