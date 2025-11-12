#include <string>
#include <chrono>
#include <iomanip>
inline std::string format_time(const std::chrono::system_clock::time_point& tp) {
    std::time_t now_time_t = std::chrono::system_clock::to_time_t(tp);
    
    // 转换为本地时间
    std::tm local_tm = *std::localtime(&now_time_t);
    
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << (local_tm.tm_year) << "_"       // YYYY
        << std::setw(2) << (local_tm.tm_mon + 1) << "_"    // mm
        << std::setw(2) << local_tm.tm_mday << "_"         // dd
        << std::setw(2) << local_tm.tm_hour << "_"         // hh（24h）
        << std::setw(2) << local_tm.tm_min << "_"          // MM
        << std::setw(2) << local_tm.tm_sec;                // ss
    return oss.str();
}
