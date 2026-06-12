#pragma once
#include "monitor_record.h"
#include <vector>

void print_menu();
void print_record(const MonitorRecord& r);
void print_records(const std::vector<MonitorRecord>& records);
void print_threshold(const Threshold& t);
void print_thresholds(const std::vector<Threshold>& thresholds);
