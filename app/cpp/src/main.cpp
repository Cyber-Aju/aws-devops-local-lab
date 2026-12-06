#include <httplib.h>

#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    const char* server_env = std::getenv("APP_SERVER_NAME");

    const std::string server_name =
        server_env ? server_env : "app-server-local";

    const char* port_env = std::getenv("APP_PORT");

    int port = 8080;

    if (port_env != nullptr) {
        try {
            port = std::stoi(port_env);
        } catch (const std::exception&) {
            std::cerr << "Invalid APP_PORT value\n";
            return 1;
        }
    }

    httplib::Server server;

    // Main endpoint
    server.Get("/", [server_name](const httplib::Request&,
                                  httplib::Response& res) {
        const std::string response =
            "{\"message\":\"Hello from DevOps Lab\","
            "\"language\":\"C++\","
            "\"server\":\"" + server_name + "\","
            "\"status\":\"running\"}";

        res.set_content(response, "application/json");
    });

    // Health-check endpoint
    server.Get("/health", [](const httplib::Request&,
                             httplib::Response& res) {
        res.set_content(
            "{\"status\":\"healthy\"}",
            "application/json"
        );
    });

    // Application information
    server.Get("/api/info", [server_name](const httplib::Request&,
                                          httplib::Response& res) {
        const std::string response =
            "{\"application\":\"DevOps Lab\","
            "\"language\":\"C++\","
            "\"server\":\"" + server_name + "\","
            "\"port\":8080}";

        res.set_content(response, "application/json");
    });

    std::cout << "Starting " << server_name
              << " on port " << port << std::endl;

    // Listen on all network interfaces.
    if (!server.listen("0.0.0.0", port)) {
        std::cerr << "Failed to start HTTP server\n";
        return 1;
    }

    return 0;
}
