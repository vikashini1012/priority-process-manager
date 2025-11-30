#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <thread> // Include the thread header
#include <string>
#include <fstream>
#include <random>
#include <unordered_map>
#include <windows.h> // For Sleep function

using namespace std;

// Color codes for terminal output
namespace Color {
    string reset = "\033[0m";
    string red = "\033[31m";
    string green = "\033[32m";
    string yellow = "\033[33m";
    string blue = "\033[34m";
    string magenta = "\033[35m";
    string cyan = "\033[36m";
    string white = "\033[37m";
}

// Enhanced process structure with more attributes
struct Process {
    int pid;
    string process_name;
    int priority;
    int burst_time;
    int remaining_time;
    int arrival_time;
    int waiting_time;
    int turnaround_time;
    int response_time;
    int completion_time;
    float cpu_usage;
    int context_switches;
    int preemptions;
    bool started;
};

// Algorithm types supported by the scheduler
enum SchedulingAlgorithm {
    FCFS,
    SJF,
    PRIORITY,
    ROUND_ROBIN,
    MULTILEVEL_QUEUE,
    MULTILEVEL_FEEDBACK_QUEUE
};

// Resource utilization tracking
struct SystemMetrics {
    float cpu_utilization;
    float throughput;
    int total_context_switches;
    float avg_response_time;
};

// Generate random processes for simulation
void generate_random_processes(vector<Process> &processes, int count) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> priority_dist(0, 10);
    uniform_int_distribution<> burst_dist(1, 30);
    uniform_int_distribution<> arrival_dist(0, 20);

    static const vector<string> process_names = {
        "chrome", "firefox", "editor", "terminal", "file_mgr", "media_player",
        "compiler", "database", "backup", "update", "antivirus", "browser",
        "mail", "calendar", "calculator", "music", "photo_editor", "chat"
    };

    for (int i = 0; i < count; i++) {
        Process p;
        p.pid = i + 1;
        p.process_name = process_names[i % process_names.size()] + "_" + to_string(i + 1);
        p.priority = priority_dist(gen);
        p.burst_time = burst_dist(gen);
        p.remaining_time = p.burst_time;
        p.arrival_time = arrival_dist(gen);
        p.waiting_time = 0;
        p.turnaround_time = 0;
        p.response_time = -1;
        p.completion_time = 0;
        p.cpu_usage = 0.0f;
        p.context_switches = 0;
        p.preemptions = 0;
        p.started = false;
        processes.push_back(p);
    }
}

// User interface for process initialization
void initialize_processes(vector<Process> &processes, int &n, int &time_quantum) {
    cout << Color::cyan << "\n┌────────────────────────────────────────┐" << endl;
    cout << "│     PRIORITY PROCESS MANAGER v2.0      │" << endl;
    cout << "└────────────────────────────────────────┘" << Color::reset << endl;

    cout << "\nSelect data input method:" << endl;
    cout << "1. Manual entry" << endl;
    cout << "2. Generate random processes" << endl;
    cout << "3. Load from file" << endl;
    cout << "Selection: ";

    int choice;
    cin >> choice;

    switch (choice) {
        case 1: {
            cout << Color::green << "\n== Manual Process Entry ==" << Color::reset << endl;
            cout << "Enter the number of processes: ";
            cin >> n;
            cout << "Enter Time Quantum for Round Robin: ";
            cin >> time_quantum;

            for (int i = 0; i < n; i++) {
                Process p;
                p.pid = i + 1;
                cout << "\nProcess " << p.pid << ":" << endl;
                cout << "Process Name: ";
                cin >> p.process_name;
                cout << "Priority (0-10, lower is higher priority): ";
                cin >> p.priority;
                cout << "Burst Time: ";
                cin >> p.burst_time;
                cout << "Arrival Time: ";
                cin >> p.arrival_time;

                p.remaining_time = p.burst_time;
                p.waiting_time = 0;
                p.turnaround_time = 0;
                p.response_time = -1;
                p.completion_time = 0;
                p.cpu_usage = 0.0f;
                p.context_switches = 0;
                p.preemptions = 0;
                p.started = false;

                processes.push_back(p);
            }
            break;
        }
        case 2: {
            cout << Color::green << "\n== Random Process Generation ==" << Color::reset << endl;
            cout << "Enter the number of processes to generate: ";
            cin >> n;
            cout << "Enter Time Quantum for Round Robin: ";
            cin >> time_quantum;
            generate_random_processes(processes, n);
            break;
        }
        case 3: {
            cout << Color::green << "\n== Load from File ==" << Color::reset << endl;
            string filename;
            cout << "Enter filename: ";
            cin >> filename;
            ifstream file(filename);

            if (!file.is_open()) {
                cout << Color::red << "Error: Could not open file. Using random generation instead." << Color::reset << endl;
                cout << "Enter the number of processes to generate: ";
                cin >> n;
                generate_random_processes(processes, n);
            } else {
                file >> n >> time_quantum;
                for (int i = 0; i < n; i++) {
                    Process p;
                    file >> p.pid >> p.process_name >> p.priority >> p.burst_time >> p.arrival_time;
                    p.remaining_time = p.burst_time;
                    p.waiting_time = 0;
                    p.turnaround_time = 0;
                    p.response_time = -1;
                    p.completion_time = 0;
                    p.cpu_usage = 0.0f;
                    p.context_switches = 0;
                    p.preemptions = 0;
                    p.started = false;
                    processes.push_back(p);
                }
                file.close();
            }
            break;
        }
        default:
            cout << "Invalid choice. Using manual entry." << endl;
            cout << "Enter the number of processes: ";
            cin >> n;
            cout << "Enter Time Quantum for Round Robin: ";
            cin >> time_quantum;
            for (int i = 0; i < n; i++) {
                Process p;
                p.pid = i + 1;
                cout << "\nProcess " << p.pid << ":" << endl;
                cout << "Process Name: ";
                cin >> p.process_name;
                cout << "Priority (0-10, lower is higher priority): ";
                cin >> p.priority;
                cout << "Burst Time: ";
                cin >> p.burst_time;
                cout << "Arrival Time: ";
                cin >> p.arrival_time;

                p.remaining_time = p.burst_time;
                p.waiting_time = 0;
                p.turnaround_time = 0;
                p.response_time = -1;
                p.completion_time = 0;
                p.cpu_usage = 0.0f;
                p.context_switches = 0;
                p.preemptions = 0;
                p.started = false;

                processes.push_back(p);
            }
            break;
    }
    sort(processes.begin(), processes.end(), [](const Process &a, const Process &b) {
        return a.arrival_time < b.arrival_time;
    });
}

// Function to visualize the execution in real-time with animation
void animate_execution(int pid, string process_name, int remaining, int time_slice) {
    cout << Color::cyan << "\rExecuting: " << Color::yellow << "P" << pid << " (" << process_name << ")"
        << Color::cyan << " | Remaining: " << Color::yellow << remaining
        << Color::cyan << " | Time slice: " << Color::yellow;

    // Progress bar for time slice
    int progress = time_slice;
    cout << "[";
    for (int i = 0; i < progress; i++) {
        cout << "█";
        cout.flush();
        Sleep(50); // Slow down for visualization
    }
    cout << "] " << Color::reset;
}

// Multilevel Queue Scheduling with visualization
void multilevel_queue_scheduling(vector<Process> &processes, int time_quantum, vector<pair<int, string>> &gantt_chart, SystemMetrics &metrics, bool visualize = false) {
    // Create 3 queues for different priority levels
    vector<queue<Process*>> queues(3); // 0: high, 1: medium, 2: low

    int current_time = 0;
    int completed = 0;
    int total_bursts = 0;
    int idle_time = 0;

    // Map to track which queue each process is in
    unordered_map<int, int> process_queue;

    // Initial assignment of processes to queues based on priority
    for (auto &p : processes) {
        int q = min(p.priority / 4, 2); // Map priority 0-3 to queue 0, 4-7 to queue 1, 8+ to queue 2
        process_queue[p.pid] = q;
        total_bursts += p.burst_time;
    }

    // Vector to track arrived processes
    vector<Process*> arrived;

    cout << Color::green << "\n== Starting Execution ==" << Color::reset << endl;

    // Main scheduling loop
    while (completed < processes.size()) {
        // Check for newly arrived processes
        for (auto &p : processes) {
            if (p.arrival_time <= current_time && p.remaining_time > 0 &&
                find_if(arrived.begin(), arrived.end(), [&p](Process* ap) { return ap->pid == p.pid; }) == arrived.end()) {
                arrived.push_back(&p);
                queues[process_queue[p.pid]].push(&p);
            }
        }

        // Execute processes from highest to lowest priority queue
        bool executed = false;

        for (int i = 0; i < 3 && !executed; i++) {
            if (!queues[i].empty()) {
                Process *p = queues[i].front();
                queues[i].pop();

                // Record response time if this is the first time the process is being executed
                if (!p->started) {
                    p->response_time = current_time - p->arrival_time;
                    p->started = true;
                    p->context_switches++;
                } else if (gantt_chart.empty() || gantt_chart.back().first != p->pid) {
                    // Count context switch if this is not the first process or
                    // if this process is different from the last one executed
                    p->context_switches++;
                }

                int exec_time = min(time_quantum, p->remaining_time);

                // Visualize execution
                if (visualize) {
                    animate_execution(p->pid, p->process_name, p->remaining_time, exec_time);
                }

                p->remaining_time -= exec_time;
                current_time += exec_time;

                // Update Gantt chart
                for (int k = 0; k < exec_time; k++) {
                    gantt_chart.push_back({p->pid, p->process_name});
                }

                if (p->remaining_time > 0) {
                    // If process still has remaining time, it may be demoted to a lower priority queue
                    if (i < 2 && rand() % 10 == 0) { // 10% chance of demotion
                        process_queue[p->pid] = i + 1;
                        queues[i + 1].push(p);
                        p->preemptions++;
                    } else {
                        queues[i].push(p);
                    }
                } else {
                    // Process completed
                    p->completion_time = current_time;
                    p->turnaround_time = p->completion_time - p->arrival_time;
                    p->waiting_time = p->turnaround_time - p->burst_time;
                    p->cpu_usage = (float)p->burst_time / p->turnaround_time * 100;
                    completed++;
                }

                executed = true;
            }
        }

        // If no process was executed, increment time
        if (!executed) {
            current_time++;
            gantt_chart.push_back({0, "idle"}); // Idle time
            idle_time++;
        }
    }

    // Calculate system metrics - Fixed calculation
    metrics.cpu_utilization = (float)(current_time - idle_time) / current_time * 100;
    metrics.throughput = (float)processes.size() / current_time;
    metrics.total_context_switches = 0;
    for (const auto &p : processes) {
        metrics.total_context_switches += p.context_switches;
    }
    metrics.avg_response_time = 0.0f;
    for (const auto &p : processes) {
        metrics.avg_response_time += p.response_time;
    }
    metrics.avg_response_time /= processes.size();
}

// Enhanced process statistics display with colorful formatting
void display_process_stats(const vector<Process> &processes, const SystemMetrics &metrics) {
    cout << Color::cyan << "\n┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐" << endl;
    cout << "│                                                                 PROCESS STATISTICS                                                                  │" << endl;
    cout << "└─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘" << Color::reset << endl;

    cout << endl << setfill('-') << setw(108) << "-" << setfill(' ') << endl;
    cout << "| " << Color::green << left << setw(5) << "PID" << setw(15) << "Process Name" << setw(10) << "Priority"
        << setw(12) << "Burst Time" << setw(10) << "Wait Time" << setw(12) << "Turnaround"
        << setw(10) << "Response" << setw(12) << "CPU Usage" << setw(10) << "Switches" << Color::reset << " |" << endl;
    cout << setfill('-') << setw(108) << "-" << setfill(' ') << endl;

    float total_waiting_time = 0, total_turnaround_time = 0, total_response_time = 0;

    for (const auto &p : processes) {
        string color;
        if (p.priority <= 3) color = Color::red; // High priority
        else if (p.priority <= 7) color = Color::yellow; // Medium priority
        else color = Color::green; // Low priority

        cout << "| " << color << left << setw(5) << p.pid << setw(15) << p.process_name
            << setw(10) << p.priority << setw(12) << p.burst_time << setw(10) << p.waiting_time
            << setw(12) << p.turnaround_time << setw(10) << p.response_time
            << setw(12) << fixed << setprecision(1) << p.cpu_usage << "%" << setw(10) << p.context_switches
            << Color::reset << " |" << endl;

        total_waiting_time += p.waiting_time;
        total_turnaround_time += p.turnaround_time;
        total_response_time += p.response_time;
    }

    cout << setfill('-') << setw(108) << "-" << setfill(' ') << endl;
    cout << "| " << Color::blue << "Average" << setw(20) << " " << setw(10) << " " << setw(12) << " "
        << setw(10) << fixed << setprecision(2) << total_waiting_time / processes.size()
        << setw(12) << total_turnaround_time / processes.size()
        << setw(10) << total_response_time / processes.size() << setw(22) << " " << Color::reset << " |" << endl;
    cout << setfill('-') << setw(108) << "-" << setfill(' ') << endl;

    // System metrics
    cout << Color::cyan << "\n┌─────────────────────────────────────────┐" << endl;
    cout << "│                 SYSTEM METRICS                  │" << endl;
    cout << "└─────────────────────────────────────────┘" << Color::reset << endl;

    cout << Color::magenta << "• CPU Utilization: " << fixed << setprecision(2) << metrics.cpu_utilization << "%" << endl;
    cout << "• Throughput: " << metrics.throughput << " processes/time unit" << endl;
    cout << "• Total Context Switches: " << metrics.total_context_switches << endl;
    cout << "• Average Response Time: " << fixed << setprecision(2)<< metrics.avg_response_time << Color::reset << endl;
}

// Enhanced Gantt chart with visual timeline and process identification
void display_gantt_chart(const vector<pair<int, string>> &gantt_chart) {
    cout << Color::cyan << "\n┌─────────────────────────────────────────┐" << endl;
    cout << "│                 GANTT CHART                   │" << endl;
    cout << "└─────────────────────────────────────────┘" << Color::reset << endl;

    // Create a compressed Gantt chart by combining consecutive same processes
    vector<pair<pair<int, string>, int>> compressed_chart;
    if (!gantt_chart.empty()) {
        int current_pid = gantt_chart[0].first;
        string current_name = gantt_chart[0].second;
        int duration = 1;

        for (size_t i = 1; i < gantt_chart.size(); i++) {
            if (gantt_chart[i].first == current_pid) {
                duration++;
            } else {
                compressed_chart.push_back({{current_pid, current_name}, duration});
                current_pid = gantt_chart[i].first;
                current_name = gantt_chart[i].second;
                duration = 1;
            }
        }
        compressed_chart.push_back({{current_pid, current_name}, duration});
    }

    // Handle empty gantt chart case
    if (compressed_chart.empty()) {
        cout << "No processes executed." << endl;
        return;
    }

    // Display top border
    cout << "┌";
    for (const auto &segment : compressed_chart) {
        int width = max(1, segment.second) * 4;
        cout << string(width, '-');
        cout << "┬";
    }
    cout << "\b┐" << endl;

    // Display process IDs
    cout << "│";
    for (const auto &segment : compressed_chart) {
        string process_label;
        if (segment.first.first == 0) {
            process_label = "IDLE";
        } else {
            process_label = "P" + to_string(segment.first.first);
        }

        string color;
        if (segment.first.first == 0) {
            color = Color::white; // Idle
        } else if (segment.first.first % 3 == 0) {
            color = Color::red; // High priority visualization
        } else if (segment.first.first % 3 == 1) {
            color = Color::yellow; // Medium priority
        } else {
            color = Color::green; // Low priority
        }

        int width = max(1, segment.second) * 4;
        int spaces = width - process_label.length();
        int left_spaces = spaces / 2;
        int right_spaces = spaces - left_spaces;

        cout << string(left_spaces, ' ') << color << process_label << Color::reset << string(right_spaces, ' ') << "│";
    }
    cout << endl;

    // Display process names
    cout << "│";
    for (const auto &segment : compressed_chart) {
        string name_label = segment.first.second;
        int width = max(1, segment.second) * 4;

        if (name_label.length() > width - 2) {
            name_label = name_label.substr(0, width - 2);
        }

        int spaces = width - name_label.length();
        int left_spaces = spaces / 2;
        int right_spaces = spaces - left_spaces;

        cout << string(left_spaces, ' ') << Color::blue << name_label << Color::reset << string(right_spaces, ' ') << "│";
    }
    cout << endl;

    // Display bottom border
    cout << "└";
    for (const auto &segment : compressed_chart) {
        int width = max(1, segment.second) * 4;
        cout << string(width, '-');
        cout << "┴";
    }
    cout << "\b┘" << endl;

    // Display timeline
    cout << "0";
    int current_time = 0;
    for (const auto &segment : compressed_chart) {
        current_time += segment.second;
        int width = max(1, segment.second) * 4 - 1;
        cout << string(width, ' ') << current_time;
    }
    cout << endl;
}

// Save results to file
void save_results(const vector<Process> &processes, const vector<pair<int, string>> &gantt_chart, const SystemMetrics &metrics) {
    ofstream outfile("process_manager_results.txt");
    if (!outfile.is_open()) {
        cout << Color::red << "Error: Could not open output file." << Color::reset << endl;
        return;
    }

    outfile << "PRIORITY PROCESS MANAGER - SIMULATION RESULTS" << endl;
    outfile << "==============================================" << endl << endl;

    outfile << "PROCESS STATISTICS" << endl;
    outfile << "-----------------" << endl;
    outfile << left << setw(5) << "PID" << setw(15) << "Process Name" << setw(10) << "Priority"
        << setw(12) << "Burst Time" << setw(10) << "Wait Time" << setw(12) << "Turnaround"
        << setw(10) << "Response" << setw(12) << "CPU Usage" << setw(10) << "Switches" << endl;

    for (const auto &p : processes) {
        outfile << left << setw(5) << p.pid << setw(15) << p.process_name
            << setw(10) << p.priority << setw(12) << p.burst_time << setw(10) << p.waiting_time
            << setw(12) << p.turnaround_time << setw(10) << p.response_time
            << setw(12) << fixed << setprecision(1) << p.cpu_usage << "%" << setw(10) << p.context_switches << endl;
    }

    outfile << endl << "SYSTEM METRICS" << endl;
    outfile << "--------------" << endl;
    outfile << "CPU Utilization: " << fixed << setprecision(2) << metrics.cpu_utilization << "%" << endl;
    outfile << "Throughput: " << metrics.throughput << " processes/time unit" << endl;
    outfile << "Total Context Switches: " << metrics.total_context_switches << endl;
    outfile << "Average Response Time: " << fixed << setprecision(2)<< metrics.avg_response_time << endl;

    outfile << endl << "GANTT CHART SEQUENCE" << endl;
    outfile << "-------------------" << endl;
    int current_time = 0;
    for (size_t i = 0; i < gantt_chart.size(); i++) {
        outfile  << current_time << "-" << current_time + 1 << ": " << (gantt_chart[i].first == 0 ? "Idle" : "P" + to_string(gantt_chart[i].first)) << " | ";
        current_time++;
    }
    outfile << endl;
    outfile.close();
    cout << Color::green << "Results saved to process_manager_results.txt" << Color::reset << endl;
}

int main() {
    vector<Process> processes;
    int n, time_quantum;
    SystemMetrics metrics;
    vector<pair<int, string>> gantt_chart;
    int scheduling_algorithm;
    char visualize_option;

    // Seed for random number generation.  Crucial for reproducible results
    srand(time(0));

    initialize_processes(processes, n, time_quantum);

    cout << "\nSelect Scheduling Algorithm:\n";
    cout << "1. Multilevel Queue Scheduling\n";
    cout << "Choice: ";
    cin >> scheduling_algorithm;

    cout << "\nVisualize execution? (y/n): ";
    cin >> visualize_option;
    bool visualize = (visualize_option == 'y' || visualize_option == 'Y');

    switch (scheduling_algorithm) {
        case 1:
            multilevel_queue_scheduling(processes, time_quantum, gantt_chart, metrics, visualize);
            break;
        default:
            cout << Color::red << "Invalid algorithm choice. Exiting." << Color::reset << endl;
            return 1;
    }

    display_process_stats(processes, metrics);
    display_gantt_chart(gantt_chart);
    save_results(processes, gantt_chart, metrics);

    return 0;
}