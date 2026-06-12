#include "monitor_repository.h"
#include <fstream>
#include <stdexcept>
#include <ctime>

MonitorRepository::MonitorRepository(const std::string& file_path)
    : file_path_(file_path) {}

static std::string now_timestamp() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
    localtime_s(&tm, &t);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
    return buf;
}

nlohmann::json MonitorRepository::load() const {
    std::ifstream file(file_path_);
    if (!file.is_open()) {
        return nlohmann::json{
            {"records",    nlohmann::json::array()},
            {"thresholds", nlohmann::json::array()},
            {"next_id",    1}
        };
    }
    try {
        nlohmann::json doc;
        file >> doc;
        return doc;
    } catch (const nlohmann::json::parse_error& e) {
        throw std::runtime_error(std::string("JSON 파싱 오류: ") + e.what());
    }
}

void MonitorRepository::save(const nlohmann::json& doc) const {
    std::ofstream file(file_path_);
    if (!file.is_open())
        throw std::runtime_error("파일을 저장할 수 없습니다: " + file_path_);
    file << doc.dump(2);
}

std::string MonitorRepository::evaluate_status(const std::string& data_type, double value,
                                                const nlohmann::json& thresholds_arr) const {
    for (const auto& item : thresholds_arr) {
        if (item.at("data_type").get<std::string>() != data_type)
            continue;
        double crit_min = item.at("critical_min").get<double>();
        double crit_max = item.at("critical_max").get<double>();
        double warn_min = item.at("warning_min").get<double>();
        double warn_max = item.at("warning_max").get<double>();

        if (value <= crit_min || value >= crit_max) return "critical";
        if (value <= warn_min || value >= warn_max) return "warning";
        return "normal";
    }
    return "normal";
}

MonitorRecord MonitorRepository::add(const std::string& data_type,
                                      double value,
                                      const std::string& unit,
                                      const std::string& description) {
    auto doc = load();

    MonitorRecord r;
    r.id          = doc["next_id"].get<int>();
    r.timestamp   = now_timestamp();
    r.data_type   = data_type;
    r.value       = value;
    r.unit        = unit;
    r.status      = evaluate_status(data_type, value, doc["thresholds"]);
    r.description = description;

    doc["next_id"] = r.id + 1;
    doc["records"].push_back(record_to_json(r));
    save(doc);
    return r;
}

std::vector<MonitorRecord> MonitorRepository::find_all() const {
    auto doc = load();
    std::vector<MonitorRecord> result;
    for (const auto& item : doc["records"])
        result.push_back(record_from_json(item));
    return result;
}

std::vector<MonitorRecord> MonitorRepository::find_by_type(const std::string& data_type) const {
    std::vector<MonitorRecord> result;
    for (const auto& r : find_all()) {
        if (r.data_type == data_type)
            result.push_back(r);
    }
    return result;
}

std::vector<MonitorRecord> MonitorRepository::find_alerts() const {
    std::vector<MonitorRecord> result;
    for (const auto& r : find_all()) {
        if (r.status == "warning" || r.status == "critical")
            result.push_back(r);
    }
    return result;
}

bool MonitorRepository::remove(int id) {
    auto doc = load();
    auto& records = doc["records"];
    for (auto it = records.begin(); it != records.end(); ++it) {
        if ((*it)["id"].get<int>() == id) {
            records.erase(it);
            save(doc);
            return true;
        }
    }
    return false;
}

bool MonitorRepository::set_threshold(const std::string& data_type,
                                       double warning_min, double warning_max,
                                       double critical_min, double critical_max,
                                       const std::string& unit) {
    auto doc = load();
    auto& arr = doc["thresholds"];

    for (auto& item : arr) {
        if (item.at("data_type").get<std::string>() == data_type) {
            item["warning_min"]  = warning_min;
            item["warning_max"]  = warning_max;
            item["critical_min"] = critical_min;
            item["critical_max"] = critical_max;
            item["unit"]         = unit;
            save(doc);
            return true;
        }
    }

    Threshold t{ data_type, warning_min, warning_max, critical_min, critical_max, unit };
    arr.push_back(threshold_to_json(t));
    save(doc);
    return true;
}

std::vector<Threshold> MonitorRepository::get_thresholds() const {
    auto doc = load();
    std::vector<Threshold> result;
    for (const auto& item : doc["thresholds"])
        result.push_back(threshold_from_json(item));
    return result;
}

std::optional<Threshold> MonitorRepository::find_threshold(const std::string& data_type) const {
    for (const auto& t : get_thresholds()) {
        if (t.data_type == data_type)
            return t;
    }
    return std::nullopt;
}
