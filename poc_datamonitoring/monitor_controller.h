#pragma once
#include "i_monitor_repository.h"

class MonitorController {
public:
    explicit MonitorController(IMonitorRepository& repo);

    void add_record();
    void find_all() const;
    void find_by_type() const;
    void find_alerts() const;
    void set_threshold();
    void list_thresholds() const;
    void remove_record();

private:
    IMonitorRepository& repo_;
};
