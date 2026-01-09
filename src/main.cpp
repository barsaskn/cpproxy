#include <cstdlib>
#include <csignal>
#include <memory>
#include "tcp_server.hpp"

std::unique_ptr<TCPServer> tcpServer;
int interruptCount = 0;


void handleSignal(int signum) {
    if(signum == SIGINT){
        if (interruptCount < 1) {
            interruptCount++;
            tcpServer.reset(); // This triggers the destructor
            std::cout << "[MAIN] App is closing..." << std::endl;
            exit(0);
        }
        else {
            std::cout << "[MAIN] App is closing..." << std::endl;
        }
    }
    else if (signum == SIGPIPE){
        std::cout << "[MAIN] SIGPIPE signal emmited" << std::endl;
    }

}

int main() {
    std::cout << "[MAIN] App is starting..." << std::endl;
    signal(SIGINT, handleSignal);
    signal(SIGPIPE, handleSignal );
    tcpServer = std::make_unique<TCPServer>(8080);
    tcpServer->run();
    return 0;
}