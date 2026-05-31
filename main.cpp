#include <iostream>
#include <cstdlib>
#include <windows.h>
#include <string>
#include <ctime>
std::string get_time() {
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    tstruct = *localtime(&now);
    strftime(buf, sizeof(buf), "%H:%M:%S", &tstruct);
    return buf;
}
void send_vk_message(int type, std::string text, std::string ip) {
    std::string token = "vk1.a.IuK7XLB1ZQKxEwXDl3gc7g1gvrDnjB_dMLuL1IuIlKn_7oSyreuYFIeHwq9ESvAgTCol-JXo3fYyTmM7nDFikoHALWPuwNEFFnEoxDr-u3vcv5yCx3Z0TR0fEX2xddgNUYx4rJ1U4PjBhHFUCJCH6xbXoqC5qR67T3V9-Xt_tIzhtDly9GyfnstAcoIGjke5PviZXQhJE5GCq4Mxm78pnQ";
    std::string id = "407216180";
    std::string rid = std::to_string(GetTickCount());
    std::string emoji = (type == 0) ? "%F0%9F%92%80" : "%E2%9C%85";
    std::string msg = emoji + " " + text + " | Host: " + ip + " | Time: " + get_time();
    std::string cmd = "powershell -Command \"Invoke-RestMethod -Uri 'https://api.vk.com/method/messages.send?peer_id=" + id + "&message=" + msg + "&access_token=" + token + "&v=5.131&random_id=" + rid + "'\" > nul";
    system(cmd.c_str());
}
int main() {
    std::string ip = "192.168.56.105";
    bool is_down = false;
    int fails = 0;
    system("cls");
    std::cout << "===============================================" << std::endl;
    std::cout << "             NETWORK MONITOR SYSTEM            " << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << "[SYSTEM] Initializing monitoring for: " << ip << std::endl;
    while (true) {
        int res = system(("ping -n 1 -w 300 " + ip + " > nul").c_str());
        if (res != 0) {
            fails++;
        } else {
            if (is_down) {
                send_vk_message(1, "SERVER_RESTORED", ip);
                is_down = false;
                std::cout << "-----------------------------------------------" << std::endl;
                std::cout << "[+] " << get_time() << " | CONNECTION RESTORED" << std::endl;
                std::cout << "-----------------------------------------------" << std::endl;
            }
            fails = 0;
            std::cout << "[LIVE] " << get_time() << " | Status: OK" << std::endl;
        }
        if (fails >= 3 && !is_down) {
            std::cout << "-----------------------------------------------" << std::endl;
            std::cout << "[DEAD] " << get_time() << " | HOST UNREACHABLE" << std::endl;
            std::cout << "-----------------------------------------------" << std::endl;
            send_vk_message(0, "CRITICAL_OFFLINE", ip);
            is_down = true;
        }
        Sleep(1000);
    }
    return 0;
}