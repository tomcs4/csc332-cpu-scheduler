#include "simulator.h"

// this one is pre emptive (meaning that hardware interrupts are enabled) <- jus for me cuz I forgor
// least CPU time left first. if it was a tie, then the first process number is chosen
static bool srtnRule(const Process& a, const Process& b) {      // 
	if (a.remaining != b.remaining) return a.remaining < b.remaining; // the 'less time left' rule used to compare processes
	if (a.arrival != b.arrival) return a.arrival < b.arrival;
	return a.number < b.number;
}

Result runSRTN(const std::vector<Process>& jobs) {
	return simulate(jobs, srtnRule, true); // turns on preemption
}
