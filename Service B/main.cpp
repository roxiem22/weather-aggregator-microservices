#include "httplib.h"
#include "controller.h"
#include "cache.h"
#include <iostream>
#include <cstdlib>

int main(int argc, char** argv) {
    
    const char* host_env = std::getenv("SERVICE_A_HOST");
    std::string serviceAHost = host_env ? host_env : "service_a";

    SimpleCache cache;
    httplib::Server svr;

    setupRoutes(svr, serviceAHost, cache);

    std::cout << "Service B running on port 8090\n";
    std::cout << "Connected to Service A: " << serviceAHost << "\n";

    svr.listen("0.0.0.0", 8090);
}
