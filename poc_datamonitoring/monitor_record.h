#pragma once
#include <string>
#include "include/nlohmann/json.hpp"

struct MonitorRecord {
    int         id;
    std::string timestamp;    // "YYYY-MM-DD HH:MM:SS"
    std::string data_type;    // "temperature", "cpu_usage", "memory", ...
    double      value;
    std::string unit;
    std::string status;       // "normal", "warning", "critical"
    std::string description;
};

struct Threshold {
    std::string data_type;
    double      warning_min;
    double      warning_max;
    double      critical_min;
    double      critical_max;
    std::string unit;
};

inline MonitorRecord record_from_json(const nlohmann::json& j) {
    MonitorRecord r;
    r.id          = j.at("id").get<int>();
    r.timestamp   = j.at("timestamp").get<std::string>();
    r.data_type   = j.at("data_type").get<std::string>();
    r.value       = j.at("value").get<double>();
    r.unit        = j.at("unit").get<std::string>();
    r.status      = j.at("status").get<std::string>();
    r.description = j.at("description").get<std::string>();
    return r;
}

inline nlohmann::json record_to_json(const MonitorRecord& r) {
    nlohmann::json j;
    j["id"]          = r.id;
    j["timestamp"]   = r.timestamp;
    j["data_type"]   = r.data_type;
    j["value"]       = r.value;
    j["unit"]        = r.unit;
    j["status"]      = r.status;
    j["description"] = r.description;
    return j;
}

inline Threshold threshold_from_json(const nlohmann::json& j) {
    Threshold t;
    t.data_type     = j.at("data_type").get<std::string>();
    t.warning_min   = j.at("warning_min").get<double>();
    t.warning_max   = j.at("warning_max").get<double>();
    t.critical_min  = j.at("critical_min").get<double>();
    t.critical_max  = j.at("critical_max").get<double>();
    t.unit          = j.at("unit").get<std::string>();
    return t;
}

inline nlohmann::json threshold_to_json(const Threshold& t) {
    nlohmann::json j;
    j["data_type"]    = t.data_type;
    j["warning_min"]  = t.warning_min;
    j["warning_max"]  = t.warning_max;
    j["critical_min"] = t.critical_min;
    j["critical_max"] = t.critical_max;
    j["unit"]         = t.unit;
    return j;
}
