#include <deque>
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
void mark_running (int index , int time){
    if (time < last_time_instant)  timeline[index][time] = '*';
}
void fill_waiting(){
    for (std::size_t i = 0; i < processes.size(); ++i) {
        for (int time=processes[i].arrival_time; time < processes[i].finish_time && time < last_time_instant; ++time){
            if (timeline[i][time] == ' ') timeline[i][time] = '.';
        }
    }
        
}
void FCFS(){
    std::vector<int> order;
    for (std::size_t i = 0; i < processes.size(); ++i) {
        order.push_back(i);
    }
    std::stable_sort(order.begin(), order.end(), [](int a, int b) {
        return processes[a].arrival_time < processes[b].arrival_time;
    });
    int current_time = 0;
    for (std::size_t i = 0; i < order.size(); ++i) {
        int index = order[i];
        //if the cpu is idle , move the current time to the arrival time of the next process
        if (current_time < processes[index].arrival_time) current_time = processes[index].arrival_time;
        for (int t = 0; t < processes[index].service_time; ++t) {
            mark_running(index, current_time + t);
        }
        current_time = current_time + processes[index].service_time;
        finish_process(index, current_time);
    }
}
void Round_Robin (int q){
    std::queue<int> ready_queue;
    int current_time = 0;
    int finished = 0;
    int running_process = -1;
    int used_quantum_time = 0;
    bool quantum_ended = false;
    while (finished < number_of_processes) {
        for (int i = 0; i < number_of_processes; ++i){ //new arrivals enter the queue first
            if (processes[i].arrival_time == current_time) ready_queue.push(i);
        }
        if (quantum_ended){ //if the process has finished its quantum,goes to the back of the queue
            ready_queue.push(running_process);
            running_process = -1;
            quantum_ended = false;
        }
        if (running_process == -1 && !ready_queue.empty()) { //cpu is idle and there are processes in the ready queue , take the first process from the queue
            running_process = ready_queue.front();
            ready_queue.pop();
            used_quantum_time = 0;
        }
        if (running_process != -1){
            mark_running(running_process, current_time);
            processes[running_process].remaining_time--;
            used_quantum_time++;
            if (processes[running_process].remaining_time == 0) { //process finished
                finish_process(running_process, current_time + 1);
                running_process = -1;
                finished++;
            } else if (used_quantum_time == q) quantum_ended = true; //quantum ended
        }
        current_time++;
    }
}
void shortest_process_next(){
    int current_time = 0;
    int finished = 0;
    std::vector<bool> finished_processes(number_of_processes, false);
    while (finished < number_of_processes) {
        int shortest = -1;
        for (int i = 0; i < number_of_processes; ++i){
            if (finished_processes[i] || processes[i].arrival_time > current_time) continue;
            if (shortest == -1 || processes[i].service_time < processes[shortest].service_time ||
                (processes[i].service_time == processes[shortest].service_time && processes[i].arrival_time < processes[shortest].arrival_time)) {
                     shortest = i;  
            }
        }
        if (shortest == -1) { //no process arrived till now 
            current_time ++;
            continue;
        }
        for (int t = 0; t < processes[shortest].service_time; ++t) {
            mark_running(shortest, current_time + t);
        }
        current_time = current_time + processes[shortest].service_time;
        finish_process(shortest, current_time);
        finished_processes[shortest] = true;
        finished++;
    }
}
void shortest_remaining_time(){
    int current_time = 0;
    int finished = 0;
    int running_process = -1;
    while (finished < number_of_processes) {
        //choose the arrived process with the smallest remaining time (checked at every time unit)
        int shortest = -1;
        for (int i = 0; i < number_of_processes; ++i){
            if (processes[i].remaining_time == 0 || processes[i].arrival_time > current_time) continue;
            if (shortest == -1 || processes[i].remaining_time < processes[shortest].remaining_time) {
                shortest = i;
            } else if (processes[i].remaining_time == processes[shortest].remaining_time && shortest != running_process) {
                //tie: the running process continues otherwise the one that arrived first
                if (i == running_process || processes[i].arrival_time < processes[shortest].arrival_time) shortest = i;
            }
        }
        running_process = shortest;
        if (running_process != -1) {
            mark_running(running_process, current_time);
            processes[running_process].remaining_time--;
            if (processes[running_process].remaining_time == 0) {
                finish_process(running_process, current_time + 1);
                finished++;
            }
        }
        current_time++;
    }
}
void highest_response_ratio_next(){
    int current_time = 0;
    int finished = 0;
    std::vector<bool> finished_processes(number_of_processes, false);
    while (finished < number_of_processes) {
        int highest = -1;
        double highest_ratio = 0;
        for (int i = 0; i < number_of_processes; ++i){
            if (finished_processes[i] || processes[i].arrival_time > current_time) continue;
            //response ratio = (waiting time + service time) / service time
            double ratio = (double)(current_time - processes[i].arrival_time + processes[i].service_time) / processes[i].service_time;
            if (highest == -1 || ratio > highest_ratio ||
                (ratio == highest_ratio && processes[i].arrival_time < processes[highest].arrival_time)) {
                highest = i;
                highest_ratio = ratio;
            }
        }
        if (highest == -1) { // no process arrived yet
            current_time ++;
            continue;
        }
        for (int t = 0; t < processes[highest].service_time; ++t) {
            mark_running(highest, current_time + t);
        }
        current_time = current_time + processes[highest].service_time;
        finish_process(highest, current_time);
        finished_processes[highest] = true;
        finished++;
    }
}
//feedback: quantum_is_power_of_two = false -> FB-1 (q=1 at every level) , true -> FB-2i (q = 2^level)
void feedback(bool quantum_is_power_of_two){
    std::vector<std::queue<int> > levels(1); //levels[0] is the highest priority queue
    std::vector<int> process_level(number_of_processes, 0);
    int current_time = 0;
    int finished = 0;
    int running_process = -1;
    int used_quantum_time = 0;
    int quantum = 1;
    bool quantum_ended = false;
    while (finished < number_of_processes) {
        for (int i = 0; i < number_of_processes; ++i){ //new processes enter the first level
            if (processes[i].arrival_time == current_time) levels[0].push(i);
        }
        if (quantum_ended){
            bool someone_waiting = false;
            for (std::size_t l = 0; l < levels.size(); ++l){
                if (!levels[l].empty()) someone_waiting = true;
            }
            //the process goes one level down only if other processes are waiting
            if (someone_waiting) process_level[running_process]++;
            if (levels.size() <= (std::size_t)process_level[running_process]) levels.resize(process_level[running_process] + 1);
            levels[process_level[running_process]].push(running_process);
            running_process = -1;
            quantum_ended = false;
        }
        if (running_process == -1) { //take the first process of the highest non-empty level
            for (std::size_t l = 0; l < levels.size(); ++l){
                if (!levels[l].empty()) {
                    running_process = levels[l].front();
                    levels[l].pop();
                    break;
                }
            }
            if (running_process != -1) {
                used_quantum_time = 0;
                if (quantum_is_power_of_two) quantum = 1 << process_level[running_process];
                else quantum = 1;
            }
        }
        if (running_process != -1){
            mark_running(running_process, current_time);
            processes[running_process].remaining_time--;
            used_quantum_time++;
            if (processes[running_process].remaining_time == 0) {
                finish_process(running_process, current_time + 1);
                running_process = -1;
                finished++;
            } else if (used_quantum_time == quantum) quantum_ended = true;
        }
        current_time++;
    }
}
//aging: the third value of the input is the priority , processes never finish so we simulate last_time_instant units
void aging(int q){
    std::deque<int> ready_list;
    std::vector<int> current_priority(number_of_processes);
    for (int i = 0; i < number_of_processes; ++i) current_priority[i] = processes[i].priority;
    int running_process = -1;
    int used_quantum_time = 0;
    for (int current_time = 0; current_time < last_time_instant; ++current_time) {
        for (int i = 0; i < number_of_processes; ++i){
            if (processes[i].arrival_time == current_time) ready_list.push_back(i);
        }
        if (running_process == -1 || used_quantum_time == q) { //the scheduler runs
            for (std::size_t k = 0; k < ready_list.size(); ++k) current_priority[ready_list[k]]++; //ready processes get +1
            if (running_process != -1) { //the current process gets its initial priority back and goes to the end of the list
                current_priority[running_process] = processes[running_process].priority;
                ready_list.push_back(running_process);
                running_process = -1;
            }
            int best = -1; //highest priority , if equal the one that waited the longest (first in the list)
            for (int k = 0; k < (int)ready_list.size(); ++k) {
                if (best == -1 || current_priority[ready_list[k]] > current_priority[ready_list[best]]) best = k;
            }
            if (best != -1) {
                running_process = ready_list[best];
                ready_list.erase(ready_list.begin() + best);
                used_quantum_time = 0;
            }
        }
        if (running_process != -1) {
            mark_running(running_process, current_time);
            used_quantum_time++;
        }
    }
    //it never finishes so we set the finish time to last_time_instant for all processes
    for (int i = 0; i < number_of_processes; ++i) processes[i].finish_time = last_time_instant;
}
void print_trace(const std::string &label) {
    std::printf("%-6s", label.c_str());
    for (int t = 0; t <= last_time_instant; ++t) std::printf("%d ", t % 10);
    std::printf("\n");
    std::string dashes(6 + 2 * last_time_instant + 2, '-');
    std::printf("%s\n", dashes.c_str());
    for (int i = 0; i < number_of_processes; ++i) {
        std::printf("%-6c|", processes[i].process_name);
        for (int t = 0; t < last_time_instant; ++t) {
            std::printf("%c|", timeline[i][t]);
        }
        std::printf(" \n");
    }
    std::printf("%s\n\n", dashes.c_str());
}
void print_stats(const std::string &label) {
    std::printf("%s\n", label.c_str());
    std::printf("Process    |");
    for (int i = 0; i < number_of_processes; ++i)
        std::printf("  %c  |", processes[i].process_name);
    std::printf("\nArrival    |");
    for (int i = 0; i < number_of_processes; ++i)
        std::printf("%3d  |", processes[i].arrival_time);
    std::printf("\nService    |");
    for (int i = 0; i < number_of_processes; ++i)
        std::printf("%3d  |", processes[i].service_time);
    std::printf(" Mean|");
    std::printf("\nFinish     |");
    for (int i = 0; i < number_of_processes; ++i)
        std::printf("%3d  |", processes[i].finish_time);
    std::printf("-----|");
    double sum_turnaround = 0, sum_norm = 0;
    std::printf("\nTurnaround |");
    for (int i = 0; i < number_of_processes; ++i) {
        std::printf("%3d  |", processes[i].turnaround_time);
        sum_turnaround += processes[i].turnaround_time;
        sum_norm += (double)processes[i].turnaround_time / processes[i].service_time;
    }
    std::printf("%5.2f|", sum_turnaround / number_of_processes);
    std::printf("\nNormTurn   |");
    for (int i = 0; i < number_of_processes; ++i)
        std::printf("%5.2f|", (double)processes[i].turnaround_time / processes[i].service_time);
    std::printf("%5.2f|\n\n", sum_norm / number_of_processes);
}
int main() {
    std::string mode; // "trace" or "stats"
    int output_mode =0; // 1 for trace, 2 for stats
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
    for (std::size_t i = 0; i < policy_numbers.size(); ++i) {
        reset_all();
        std::string policy_label;
        if (policy_numbers[i] == 1) {
            policy_label = "FCFS";
            FCFS();
        } else if (policy_numbers[i] == 2) {
            Round_Robin(time_quantums[i]);
            policy_label = "RR-" + std::to_string(time_quantums[i]);
        } else if (policy_numbers[i] == 3) {
            policy_label = "SPN";
            shortest_process_next();
                } else if (policy_numbers[i] == 4) {
            policy_label = "SRT";
            shortest_remaining_time();
        } else if (policy_numbers[i] == 5) {
            policy_label = "HRRN";
            highest_response_ratio_next();
        } else if (policy_numbers[i] == 6) {
            policy_label = "FB-1";
            feedback(false);
        } else if (policy_numbers[i] == 7) {
            policy_label = "FB-2i";
            feedback(true);
        } else if (policy_numbers[i] == 8) {
            policy_label = "Aging";
            aging(time_quantums[i]);
        } else {
            std::cerr << "Invalid policy number: " << policy_numbers[i] << std::endl;
            continue;
        }
        fill_waiting();
        if (output_mode == 1) print_trace(policy_label);
        else if (output_mode == 2 && policy_numbers[i] != 8) print_stats(policy_label); //aging has no service time , so no stats
    }
    return 0;
}