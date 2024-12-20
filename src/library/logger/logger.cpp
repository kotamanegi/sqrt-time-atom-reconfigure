#pragma once

#include <iostream>
#include <fstream>
#include <ctime>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

class logger
{
public:
    static logger &get_instance()
    {
        static logger instance;
        return instance;
    }

    void initialize(std::ostream *out_stream)
    {
        this->out = out_stream;
    }

    void finalize()
    {
        if (this->out != &std::cout)
        {
            delete this->out;
        }
        this->out = &std::cout;
    }

    void info(json j)
    {
        json new_j = {
            {"type", "info"},
            {"message", j}};
        output(new_j);
    }

    void warn(json j)
    {
        json new_j = {
            {"type", "warn"},
            {"message", j}};
        output(new_j);
    }

    void error(json j)
    {
        json new_j = {
            {"type", "error"},
            {"message", j}};
        output(new_j);
    }

    void fatal(json j)
    {
        json new_j = {
            {"type", "fatal"},
            {"message", j}};
        output(new_j);
    }

private:
    std::ostream *out = &std::cout;

    logger() = default;
    ~logger() = default;
    logger(const logger &) = delete;
    logger &operator=(const logger &) = delete;

    void output(json j)
    {
        std::time_t t = std::time(nullptr);
        char timestamp[30];
        std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", std::localtime(&t));
        j["timestamp"] = timestamp;
        (*this->out) << j.dump() << std::endl;
    }
};

logger &logging = logger::get_instance();
