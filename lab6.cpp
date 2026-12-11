#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <queue>
#include <cstdio>
struct process {
    char process_name;
    int arrival_time;
    int service_time;
    int remaining_time;
    int finish_time;
    int waiting_time;
    int turnaround_time;
    int priority;
};
std::vector<process> processes;
int number_of_processes = 0;
int last_time_instant = 0;
std::vector<std::string> timeline; //timeline[i][t]='*' running,'.' waiting,' ' nothing
void reset_all(){
    for (std::size_t i = 0; i < processes.size(); ++i) {
        processes[i].remaining_time = processes[i].service_time;
        processes[i].finish_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
    timeline.assign(processes.size(), std::string(last_time_instant, ' '));
}
void finish_process (int index,int finish ){
    process &p = processes[index];
    p.remaining_time = 0;
    p.finish_time = finish;
    p.turnaround_time = p.finish_time - p.arrival_time;
    p.waiting_time = p.turnaround_time - p.service_time;
}

void FCFS(){
    std::vector<int> order;
    std::queue<int> ready_queue;
    for (std::size_t i = 0; i < processes.size(); ++i) {
        order.push_back(i);
    }
    std::sort(order.begin(), order.end(), [](int a, int b) {
        return processes[a].arrival_time < processes[b].arrival_time;
    });
    int current_time = 0;
    std::size_t next_process = 0;

}
int main() {
    std::string mode; // "trace" or "stats"
    int output_mode;
    std::getline(std::cin, mode);
    if (mode == "trace") {
        output_mode = 1;
    } else if (mode == "stats") {
        output_mode = 2;
    }
    else {
        std::cout << "Invalid mode. Please enter 'trace' or 'stats'\n" ;
        return 1;
    }
    std::string policies_line;
    std::getline(std::cin, policies_line);
    std::vector<std::string> policies;
    std::stringstream policies_input(policies_line);
    std::string policy;
    while (std::getline(policies_input, policy, ',')) {
        policies.push_back(policy);
    }
    std::vector<int> policy_numbers;
    std::vector<int> time_quantums;
    for (std::size_t i = 0; i < policies.size(); ++i) {
        std::string current_policy = policies[i];
        std::string::size_type dash_position = current_policy.find('-');
        int policy_number ;
        int q = 0;
        if (dash_position != std::string::npos) {
            policy_number = std::stoi(current_policy.substr(0, dash_position));
            q = std::stoi(current_policy.substr(dash_position + 1));
        } else {
            policy_number = std::stoi(current_policy);
        }
        policy_numbers.push_back(policy_number);
        time_quantums.push_back(q);
    }
    std::cin >> last_time_instant;
    std::cin >> number_of_processes;
    std::cin.ignore(); // Ignore the newline character after reading number_of_processes
    for (int i = 0; i < number_of_processes; ++i) {
        std::string line;
        std::getline(std::cin, line);
        std::stringstream process_input(line);
        process newprocess;
        char comma; // To read the comma separator
        int third_value; // service_time or priority(priority)
        process_input >> newprocess.process_name >> comma >> newprocess.arrival_time >> comma >> third_value;
        newprocess.service_time =newprocess.remaining_time=newprocess.priority= third_value;
        newprocess.finish_time =newprocess.waiting_time =newprocess.turnaround_time = 0;
        processes.push_back(newprocess);
    }


}