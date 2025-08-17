#include "thread_pool.h"
#include <crow.h>
#include <nlohmann/json.hpp>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>

using json = nlohmann::json;

std::string get_current_time_iso(){
    auto now = std::chrono::system_clock.now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);

    char buf[100];
    std::strftime(buf, sizeof(buf), "%FT%TZ", std::gmtime(&now_c));
    return std::string(buf);
}

void run_server(int thread_count) {
    crow::App<> app;
    ThreadPool pool(thread_count);

    // API Route
    CROW_ROUTE(app, "/api/time")
    ([&pool]() {
        crow::response res;
        pool.enqueue([&res]() {
            json j;
            j["time"] = get_current_time_iso();
            res.code = 200;
            res.set_header("Content-Type", "application/json");
            res.body = j.dump();
        });
        return res;
    });

    // Static file handler
    app.route_dynamic("/<path>")
    ([](const crow::request& req, crow::response& res, std::string path) {
        std::string base = "./static/";
        std::string full_path = base + path;

        if (!std::filesystem::exists(full_path)) {
            res.code = 404;
            res.end("File Not Found");
            return;
        }

        std::ifstream in(full_path, std::ios::binary);
        if (!in) {
            res.code = 500;
            res.end("Failed to open file");
            return;
        }

        std::ostringstream contents;
        contents << in.rdbuf();
        res.code = 200;
        res.set_header("Content-Type", "text/html");
        res.body = contents.str();
        res.end();
    });

    // Default route -> index.html
    CROW_ROUTE(app, "/")
    ([](const crow::request&, crow::response& res) {
        std::ifstream in("./static/index.html");
        if (!in) {
            res.code = 500;
            res.end("index.html not found");
            return;
        }

        std::ostringstream contents;
        contents << in.rdbuf();
        res.set_header("Content-Type", "text/html");
        res.body = contents.str();
        res.end();
    });

    app.port(8080).multithreaded().run();
}