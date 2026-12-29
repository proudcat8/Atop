#include <chrono>
#include <fstream>
#include <iostream>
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
	std::vector <long long> times;
	long long val;
	while(ss >> val) times.push_back(val);
	long long idle = times[3] + times[4];
	long long total = 0;
	for (auto t : times) total += t;
	return {idle, total};
}

double read_ram_percent(){
	std::ifstream file("/proc/meminfo");
	std::string key, unit;
	long long val, total = 0, available = 0;
	while (file >> key >> val >> unit) {
		if(key == "MemTotal:") total = val;
		if(key == "MemAvailable") available = val;
		if(total && available) break;
	}
	return 100.0*(total-available)/total;
}

std::string make_bar(double pct, int width =30) {
	int filled = static_cast<int>((pct/100.0) * width);
