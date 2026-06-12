#include "monitor_controller.h"
#include "monitor_view.h"
#include "console_io.h"
#include <iostream>

MonitorController::MonitorController(IMonitorRepository& repo)
    : repo_(repo) {}

void MonitorController::add_record() {
    std::string data_type   = read_line("데이터 타입 (예: temperature, cpu_usage): ");
    double      value       = read_double("값                                     : ");
    std::string unit        = read_line("단위 (예: C, %, MB)                    : ");
    std::string description = read_line("설명                                   : ");

    MonitorRecord r = repo_.add(data_type, value, unit, description);
    std::cout << "\n기록이 추가되었습니다.\n";
    print_record(r);

    if (r.status == "critical")
        std::cout << "  !! 위험 수치가 감지되었습니다 !!\n";
    else if (r.status == "warning")
        std::cout << "  ! 경고 수치가 감지되었습니다 !\n";
}

void MonitorController::find_all() const {
    std::cout << "\n=== 전체 기록 ===\n";
    print_records(repo_.find_all());
}

void MonitorController::find_by_type() const {
    std::string data_type = read_line("조회할 타입: ");
    std::cout << "\n=== [" << data_type << "] 기록 ===\n";
    print_records(repo_.find_by_type(data_type));
}

void MonitorController::find_alerts() const {
    std::cout << "\n=== 알림 기록 (경고/위험) ===\n";
    auto alerts = repo_.find_alerts();
    if (alerts.empty()) {
        std::cout << "  알림 기록이 없습니다.\n";
        return;
    }
    print_records(alerts);
}

void MonitorController::set_threshold() {
    std::string data_type    = read_line("데이터 타입  : ");
    std::string unit         = read_line("단위         : ");
    double      warn_min     = read_double("경고 최솟값  : ");
    double      warn_max     = read_double("경고 최댓값  : ");
    double      crit_min     = read_double("위험 최솟값  : ");
    double      crit_max     = read_double("위험 최댓값  : ");

    repo_.set_threshold(data_type, warn_min, warn_max, crit_min, crit_max, unit);
    std::cout << "\n임계값이 설정되었습니다.\n";

    auto th = repo_.find_threshold(data_type);
    if (th) print_threshold(*th);
}

void MonitorController::list_thresholds() const {
    std::cout << "\n=== 임계값 목록 ===\n";
    print_thresholds(repo_.get_thresholds());
}

void MonitorController::remove_record() {
    int id = read_int("삭제할 ID: ");
    if (repo_.remove(id))
        std::cout << "삭제되었습니다.\n";
    else
        std::cout << "해당 ID의 기록이 없습니다.\n";
}
