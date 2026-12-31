#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

struct CpuTimes {
 long long idle, total;
};

CpuTimes read_cpu() {
 std::ifstream file("/proc/stat");
 std::string line, cpu;
 std::getline(file, line);
 std::istringstream ss(line);
 ss >> cpu;

 std::vector<long long> times;
 long long val;
 while (ss >> val) times.push_back(val);

 long long idle = times[3] + times[4]; // idle + iowait
 long long total = 0;
 for (auto t : times) total += t;
 return {idle, total};
}

double read_ram_percent() {
 std::ifstream file("/proc/meminfo");
 std::string key, unit;
 long long val, total = 0, available = 0;
 while (file >> key >> val >> unit) {
 if (key == "MemTotal:") total = val;
 if (key == "MemAvailable:") available = val;
 if (total && available) break;
 }
 return 100.0 * (total - available) / total;
}

std::string make_bar(double pct, int width = 30) {
 int filled = static_cast<int>((pct / 100.0) * width);
 std::string bar = "[";
 for (int i = 0; i < width; ++i) bar += (i < filled ? "█" : "░");
 return bar + "]";
}

int main() {
 std::cout << "\033[?1049h\033[?25l"; // Alt screen + hide cursor
 CpuTimes prev = read_cpu();

 while (true) {
 std::this_thread::sleep_for(std::chrono::milliseconds(500));
 CpuTimes curr = read_cpu();

 long long total_diff = curr.total - prev.total;
 long long idle_diff = curr.idle - prev.idle;
 double cpu_pct = 100.0 * (total_diff - idle_diff) / total_diff;
 double ram_pct = read_ram_percent();
 prev = curr;

 std::cout << "\033[H" // Move cursor to top-left
 << "\033[1;36m=== Mini-Top (Ctrl+C to quit) ===\033[0m\n\n"
 << "CPU: " << make_bar(cpu_pct) << " " << static_cast<int>(cpu_pct) << "% \n"
 << "RAM: " << make_bar(ram_pct) << " " << static_cast<int>(ram_pct) << "% \n"
 << std::flush;
 }

 std::cout << "\033[?25h\033[?1049l"; // Restore cursor + screen
 return 0;
}
