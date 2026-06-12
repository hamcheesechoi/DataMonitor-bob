#include "console_io.h"
#include "monitor_view.h"
#include "monitor_controller.h"
#include "monitor_repository.h"
#include <functional>
#include <iostream>
#include <map>

int main() {
    setup_console();

    try {
        MonitorRepository repo("monitor_data.json");
        MonitorController ctrl(repo);

        const std::map<int, std::function<void()>> commands = {
            {1, [&]{ ctrl.add_record();      }},
            {2, [&]{ ctrl.find_all();        }},
            {3, [&]{ ctrl.find_by_type();    }},
            {4, [&]{ ctrl.find_alerts();     }},
            {5, [&]{ ctrl.set_threshold();   }},
            {6, [&]{ ctrl.list_thresholds(); }},
            {7, [&]{ ctrl.remove_record();   }},
        };

        while (true) {
            print_menu();
            int choice = read_int("선택: ");

            if (choice == 0) {
                std::cout << "종료합니다.\n";
                break;
            }

            auto it = commands.find(choice);
            if (it != commands.end())
                it->second();
            else
                std::cout << "잘못된 선택입니다. 다시 입력해주세요.\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "[오류] " << e.what() << "\n";
        return 1;
    }
}
