#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <ostream>
#include <string>
#include <vector>

const int SWITCH_TIME = 2; // cost of every context switch. We needed to add this since it wasn't present for the 305 lab

enum State { NOT_ARRIVED, READY, SWITCHING, RUNNING, TERMINATED }; // no ready queue, but there is a state applied to each process that an algorithm uses to decide what runs next

struct Process {
	int number;
	int arrival;
	int cpuTime;    // service time from the input
	int remaining;  // CPU time still needed
	int completion;
	State state;
};

struct Result {
	std::vector<Process> jobs;
	int totalTime;
	int switches;
	double avgWait;
	double efficiency; // execution / (execution + switching), as a percent
};

// a scheduling rule: true if process a should run before process b
typedef bool (*Rule)(const Process& a, const Process& b);

// event-driven engine shared by all three algorithms
Result simulate(std::vector<Process> jobs, Rule goesFirst, bool preemptive);
void printResult(std::ostream& out, const std::string& title, const Result& r);

// one algorithm per file
Result runSJF(const std::vector<Process>& jobs);
Result runSRTN(const std::vector<Process>& jobs);
Result runFCFS(const std::vector<Process>& jobs);

#endif
