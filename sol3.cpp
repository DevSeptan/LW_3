#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <random>
using namespace std;

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int priority;
    int remainingTime;
    int startTime;
    int finishTime;
    int waitingTime;
    int turnaroundTime;
};

// --- Генерація випадкових процесів ---
vector<Process> generateProcesses(int n) {
    vector<Process> processes;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> arrival(0, 10);
    uniform_int_distribution<> burst(1, 10);
    uniform_int_distribution<> prio(1, 5);

    for (int i = 0; i < n; i++) {
        Process p;
        p.id = i + 1;
        p.arrivalTime = arrival(gen);
        p.burstTime = burst(gen);
        p.priority = prio(gen);
        p.remainingTime = p.burstTime;
        processes.push_back(p);
    }
    return processes;
}

// --- Shortest Job First (SJF) ---
void sjf(vector<Process> processes) {
    sort(processes.begin(), processes.end(), [](Process a, Process b){
        if (a.arrivalTime == b.arrivalTime) return a.burstTime < b.burstTime;
        return a.arrivalTime < b.arrivalTime;
    });

    cout << "\n=== Shortest Job First (SJF) ===\n";
    int currentTime = 0;
    vector<Process> completed;

    while (!processes.empty()) {
        // вибираємо процес з найменшим burstTime серед тих, що вже прибули
        auto it = min_element(processes.begin(), processes.end(), [&](Process &a, Process &b){
            if (a.arrivalTime <= currentTime && b.arrivalTime <= currentTime)
                return a.burstTime < b.burstTime;
            if (a.arrivalTime <= currentTime) return true;
            if (b.arrivalTime <= currentTime) return false;
            return a.arrivalTime < b.arrivalTime;
        });

        if (it->arrivalTime > currentTime) currentTime = it->arrivalTime;

        it->startTime = currentTime;
        it->finishTime = currentTime + it->burstTime;
        it->waitingTime = it->startTime - it->arrivalTime;
        it->turnaroundTime = it->finishTime - it->arrivalTime;

        cout << "Process " << it->id 
             << " start: " << it->startTime 
             << " finish: " << it->finishTime 
             << " waiting: " << it->waitingTime << endl;

        currentTime = it->finishTime;
        completed.push_back(*it);
        processes.erase(it);
    }
}

// --- Пріоритетне планування зі старінням ---
void prioritySchedulingAging(vector<Process> processes) {
    cout << "\n=== Priority Scheduling with Aging ===\n";
    int currentTime = 0;
    vector<Process> completed;

    while (!processes.empty()) {
        // підвищуємо пріоритет тим, хто довго чекає
        for (auto &p : processes) {
            if (p.arrivalTime <= currentTime) {
                p.priority++;
            }
        }

        // вибираємо процес з найбільшим пріоритетом серед доступних
        auto it = max_element(processes.begin(), processes.end(), [&](Process &a, Process &b){
            if (a.arrivalTime <= currentTime && b.arrivalTime <= currentTime)
                return a.priority < b.priority;
            if (a.arrivalTime <= currentTime) return false;
            if (b.arrivalTime <= currentTime) return true;
            return a.arrivalTime < b.arrivalTime;
        });

        if (it->arrivalTime > currentTime) currentTime = it->arrivalTime;

        it->startTime = currentTime;
        it->finishTime = currentTime + it->burstTime;
        it->waitingTime = it->startTime - it->arrivalTime;
        it->turnaroundTime = it->finishTime - it->arrivalTime;

        cout << "Process " << it->id 
             << " burst: " << it->burstTime 
             << " priority(final): " << it->priority 
             << " waiting: " << it->waitingTime << endl;

        currentTime = it->finishTime;
        completed.push_back(*it);
        processes.erase(it);
    }
}

// --- Аналіз ефективності ---
void analyze(vector<Process> processes, string algoName) {
    double totalWT = 0, totalTAT = 0;
    for (auto &p : processes) {
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
    }
    cout << "\n=== Analysis for " << algoName << " ===\n";
    cout << "Average Waiting Time: " << totalWT / processes.size() << endl;
    cout << "Average Turnaround Time: " << totalTAT / processes.size() << endl;
}

int main() {
    int n = 6;
    auto processes = generateProcesses(n);

    cout << "Generated processes:\n";
    for (auto &p : processes) {
        cout << "ID=" << p.id 
             << " Arrival=" << p.arrivalTime 
             << " Burst=" << p.burstTime 
             << " Priority=" << p.priority << endl;
    }

    sjf(processes);
    prioritySchedulingAging(processes);

    // Для аналізу можна викликати analyze() після кожного алгоритму,
    // якщо зберігати результати у векторі completed.
    // Тут показано базову структуру.
    return 0;
}
