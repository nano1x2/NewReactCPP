#include <iostream>

void run_server(int thread_count);

int main(int argc, char* argv[]) {
    int thread_count = 4; // default
    if (argc == 3 && std::string(argv[1]) == "--threads") {
        thread_count = std::stoi(argv[2]);
    }

    std::cout << "[INFO] Starting server with " << thread_count << " threads...\n";
    run_server(thread_count);

    return 0;
}
