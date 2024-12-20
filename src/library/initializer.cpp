#pragma once

#include "bits/stdc++.h"
#include "nlohmann/json.hpp"
#include "library/config/config.cpp"
#include "library/logger/logger.cpp"
using json = nlohmann::json;

void initialize(std::string config_path)
{
    initialize_config(config_path);
    Config config = get_config();
    logger &log = logger::get_instance();
    std::ostream *log_stream = new std::ofstream(config.log_path);
    log.initialize(log_stream);
    log.info("Initialized config & logger.");
    log.info({"Config", config});
}

void finalize()
{
    logger &log = logger::get_instance();
    log.finalize();
}