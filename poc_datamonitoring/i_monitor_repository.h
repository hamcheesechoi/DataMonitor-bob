#pragma once
#include "monitor_record.h"
#include <vector>
#include <optional>

class IMonitorRepository {
public:
    virtual ~IMonitorRepository() = default;

    virtual MonitorRecord add(const std::string& data_type,
                              double value,
                              const std::string& unit,
                              const std::string& description) = 0;

    virtual std::vector<MonitorRecord> find_all() const = 0;
    virtual std::vector<MonitorRecord> find_by_type(const std::string& data_type) const = 0;
    virtual std::vector<MonitorRecord> find_alerts() const = 0;
    virtual bool remove(int id) = 0;

    virtual bool set_threshold(const std::string& data_type,
                               double warning_min, double warning_max,
                               double critical_min, double critical_max,
                               const std::string& unit) = 0;
    virtual std::vector<Threshold> get_thresholds() const = 0;
    virtual std::optional<Threshold> find_threshold(const std::string& data_type) const = 0;
};
