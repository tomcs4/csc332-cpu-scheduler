// fcfs - first come first serve algorithm
#include "simulator.h"

// earlier arrival first; again, same arrival means lower num goes first
static bool fcfsRule(const Process& a, const Process& b) {
	if (a.arrival != b.arrival) return a.arrival < b.arrival;
	return a.number < b.number;
}

Result runFCFS(const std::vector<Process>& jobs) {
	return simulate(jobs, fcfsRule, false);
}
