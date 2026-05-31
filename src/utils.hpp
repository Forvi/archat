#include <chrono>
#include <ctime>
#include <string>

namespace archat::utils {

namespace time {

std::string time_now(const std::string& format) {
    auto now = std::chrono::system_clock::now();
    std::time_t time_now = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&time_now);

    char buffer[64];
    std::strftime(buffer, sizeof(buffer), format.c_str(), local_time);
    return std::string(buffer);
}

std::string get_formated_now_time() { return time_now("%Y-%m-%d %H:%M:%S"); }

}  // namespace time

}  // namespace archat::utils
