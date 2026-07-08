#pragma once
#include <httplib.h>
#include "connection_pool.h"

void setup_routes(httplib::Server& svr, ConnectionPool& pool);