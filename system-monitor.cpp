

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <algorithm>
#include <unistd.h>     
#include <stdlib.h>     
#include <dirent.h>     
#include <iomanip>      
#include <cctype>       

struct SystemInfo {
    long total_mem_kb = 0;
    long free_mem_kb = 0;
    std::string load_avg = "0.0 0.0 0.0";
};

struct ProcessInfo {
    int pid = 0;
    std::string name = "N/A";
    char state = '?';
    long vmrss_kb = 0; 
    std::string cmdline = "[kernel]";
};

long getMemValue(const std::string& line) {
    std::stringstream ss(line);
    std::string key;
    long value = 0;
    ss >> key >> value;
    return value;
}

SystemInfo getSystemInfo() {
    SystemInfo sys;
    std::string line;

    std::ifstream meminfo("/proc/meminfo");
    if (meminfo.is_open()) {
        while (std::getline(meminfo, line)) {
            if (line.rfind("MemTotal:", 0) == 0) {
                sys.total_mem_kb = getMemValue(line);
            } else if (line.rfind("MemFree:", 0) == 0) {
                sys.free_mem_kb = getMemValue(line);
            }
        }
        meminfo.close();
    }

    std::ifstream loadavg("/proc/loadavg");
    if (loadavg.is_open()) {
        std::getline(loadavg, line);
        std::stringstream ss(line);
        std::string load1, load5, load15;
        ss >> load1 >> load5 >> load15;
        sys.load_avg = load1 + " " + load5 + " " + load15;
        loadavg.close();
    }

    return sys;
}

ProcessInfo getProcessInfo(const std::string& pid) {
    ProcessInfo proc;
    proc.pid = std::stoi(pid);
    std::string line;

    std::ifstream status_file("/proc/" + pid + "/status");
    if (status_file.is_open()) {
        while (std::getline(status_file, line)) {
            if (line.rfind("Name:", 0) == 0) {
                proc.name = line.substr(6);
                proc.name.erase(0, proc.name.find_first_not_of(" \t"));
            } else if (line.rfind("State:", 0) == 0) {
                std::stringstream ss(line);
                std::string key;
                char state_char;
                ss >> key >> state_char;
                proc.state = state_char;
            } else if (line.rfind("VmRSS:", 0) == 0) {
                proc.vmrss_kb = getMemValue(line);
            }
        }
        status_file.close();
    }

    std::ifstream cmdline_file("/proc/" + pid + "/cmdline");
    if (cmdline_file.is_open()) {
        std::getline(cmdline_file, line);
        std::replace(line.begin(), line.end(), '\0', ' ');
        if (!line.empty()) {
            proc.cmdline = line;
        }
        cmdline_file.close();
    }

    return proc;
}

bool compareByMem(const ProcessInfo& a, const ProcessInfo& b) {
    return a.vmrss_kb > b.vmrss_kb;
}

void display(const SystemInfo& sys, std::vector<ProcessInfo>& processes) {
 
    system("clear");

    std::cout << "--- System Monitor (Linux) ---" << std::endl;
    std::cout << "Memory: " << std::fixed << std::setprecision(2)
              << (sys.total_mem_kb - sys.free_mem_kb) / 1024.0 / 1024.0 << "G / "
              << sys.total_mem_kb / 1024.0 / 1024.0 << "G Used"
              << " (" << sys.free_mem_kb / 1024 / 1024.0 << "G Free)" << std::endl;
    std::cout << "Load Avg (1, 5, 15 min): " << sys.load_avg << std::endl;
    std::cout << "Total Processes: " << processes.size() << std::endl;
    std::cout << std::endl;

    std::cout << std::setw(8) << std::left << "PID"
              << std::setw(20) << std::left << "NAME"
              << std::setw(4) << std::left << "S"
              << std::setw(12) << std::right << "MEM (MB)"
              << "  " << std::left << "COMMAND" << std::endl;
    std::cout << std::string(80, '-') << std::endl;

    std::sort(processes.begin(), processes.end(), compareByMem);

    int count = 0;
    for (const auto& proc : processes) {
        if (count++ >= 25) break;

        std::string name_short = proc.name;
        if (name_short.length() > 18) name_short = name_short.substr(0, 18) + "..";

        std::string cmd_short = proc.cmdline;
        if (cmd_short.length() > 40) cmd_short = cmd_short.substr(0, 40) + "...";
        
        std::cout << std::setw(8) << std::left << proc.pid
                  << std::setw(20) << std::left << name_short
                  << std::setw(4) << std::left << proc.state
                  << std::setw(11) << std::right << std::fixed << std::setprecision(1) << (proc.vmrss_kb / 1024.0)
                  << "M"
                  << "  " << std::left << cmd_short << std::endl;
    }
}

bool isNumeric(const std::string& s) {
    return !s.empty() && std::all_of(s.begin(), s.end(), ::isdigit);
}

int main() {
    while (true) {
        SystemInfo sys = getSystemInfo();
        std::vector<ProcessInfo> processes;

        DIR* proc_dir = opendir("/proc");
        if (proc_dir == NULL) {
            std::cerr << "Error: Could not open /proc" << std::endl;
            return 1;
        }

        struct dirent* entry;
        while ((entry = readdir(proc_dir)) != NULL) {
            if (entry->d_type == DT_DIR && isNumeric(entry->d_name)) {
                processes.push_back(getProcessInfo(entry->d_name));
            }
        }
        closedir(proc_dir);

        display(sys, processes);

        sleep(2);
    }

    return 0;
}
