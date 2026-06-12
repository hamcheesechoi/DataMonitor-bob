#include "monitor_view.h"
#include <iostream>
#include <iomanip>

void print_menu() {
    std::cout << "\n========================================\n";
    std::cout << "      데이터 모니터링 PoC\n";
    std::cout << "========================================\n";
    std::cout << " 1. 데이터 기록 추가\n";
    std::cout << " 2. 전체 기록 조회\n";
    std::cout << " 3. 타입별 기록 조회\n";
    std::cout << " 4. 알림(경고/위험) 조회\n";
    std::cout << " 5. 임계값 설정\n";
    std::cout << " 6. 임계값 목록 조회\n";
    std::cout << " 7. 기록 삭제\n";
    std::cout << " 0. 종료\n";
    std::cout << "----------------------------------------\n";
}

static std::string status_label(const std::string& status) {
    if (status == "critical") return "[위험]";
    if (status == "warning")  return "[경고]";
    return "[정상]";
}

void print_record(const MonitorRecord& r) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  ID        : " << r.id << "\n";
    std::cout << "  시각      : " << r.timestamp << "\n";
    std::cout << "  타입      : " << r.data_type << "\n";
    std::cout << "  값        : " << r.value << " " << r.unit << "\n";
    std::cout << "  상태      : " << status_label(r.status) << "\n";
    std::cout << "  설명      : " << r.description << "\n";
    std::cout << "  ----------------------------------------\n";
}

void print_records(const std::vector<MonitorRecord>& records) {
    if (records.empty()) {
        std::cout << "  기록이 없습니다.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n  " << std::left
              << std::setw(5)  << "ID"
              << std::setw(22) << "시각"
              << std::setw(14) << "타입"
              << std::setw(14) << "값"
              << std::setw(10) << "상태"
              << "설명\n";
    std::cout << "  " << std::string(80, '-') << "\n";
    for (const auto& r : records) {
        std::string val_str = std::to_string(r.value).substr(0, 6) + " " + r.unit;
        std::cout << "  " << std::left
                  << std::setw(5)  << r.id
                  << std::setw(22) << r.timestamp
                  << std::setw(14) << r.data_type
                  << std::setw(14) << val_str
                  << std::setw(10) << status_label(r.status)
                  << r.description << "\n";
    }
}

void print_threshold(const Threshold& t) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  타입      : " << t.data_type << " (" << t.unit << ")\n";
    std::cout << "  경고 범위 : " << t.warning_min  << " ~ " << t.warning_max  << "\n";
    std::cout << "  위험 범위 : " << t.critical_min << " ~ " << t.critical_max << "\n";
    std::cout << "  ----------------------------------------\n";
}

void print_thresholds(const std::vector<Threshold>& thresholds) {
    if (thresholds.empty()) {
        std::cout << "  설정된 임계값이 없습니다.\n";
        return;
    }
    for (const auto& t : thresholds)
        print_threshold(t);
}
