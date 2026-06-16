#pragma once

#include "crow.h"
#include "crow/middlewares/cors.h"
#include "load_balancer.h"

void registerRoutes(crow::App<crow::CORSHandler> &app, LoadBalancer &lb);
