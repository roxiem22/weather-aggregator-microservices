#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "httplib.h"
#include "cache.h"
#include <string>

void setupRoutes(httplib::Server &svr, const std::string &serviceAHost, SimpleCache &cache);

#endif // CONTROLLER_H