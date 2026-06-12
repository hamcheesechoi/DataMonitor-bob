#pragma once
#include "i_monitor_repository.h"
#include <string>

class MonitorRepository : public IMonitorRepository {
public:
    explicit MonitorRepository(const std::string& file_path);

    MonitorRecord add(const std::string& data_type,
                      double value,
                      const std::string& unit,
                      const std::string& description) override;

    std::vector<MonitorRecord> find_all() const override;
    std::vector<MonitorRecord> find_by_type(const std::string& data_type) const override;
    std::vector<MonitorRecord> find_alerts() const override;
    bool remove(int id) override;

    bool set_threshold(const std::string& data_type,
                       double warning_min, double warning_max,
                       double critical_min, double critical_max,
                       const std::string& unit) override;
    std::vector<Threshold> get_thresholds() const override;
    std::optional<Threshold> find_threshold(const std::string& data_type) const override;

private:
    std::string file_path_;

    nlohmann::json load() const;
    void save(const nlohmann::json& doc) const;
    std::string evaluate_status(const std::string& data_type, double value,
                                const nlohmann::json& thresholds_arr) const;
};
