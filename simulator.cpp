#include "simulator.h"
#include <functional>
#include <iomanip>
#include <queue>

namespace {

// when several events share a time, they are handled in this order
enum EventType { COMPLETION, ARRIVAL, SWITCH_DONE, TIMER };

struct Event {
	int time;
	EventType type;
	int job;
	bool operator>(const Event& o) const {
		if (time != o.time) return time > o.time;
		if (type != o.type) return type > o.type;
		return job > o.job;
	}
};

typedef std::priority_queue<Event, std::vector<Event>, std::greater<Event> > EventQueue;

// index of the READY process the rule puts first, or -1 if none
int pickReady(const std::vector<Process>& jobs, Rule goesFirst) {
	int best = -1;
	for (int i = 0; i < static_cast<int>(jobs.size()); ++i) {
		if (jobs[i].state != READY) continue;
		if (best < 0 || goesFirst(jobs[i], jobs[best])) best = i;
	}
	return best;
}

} // namespace

Result simulate(std::vector<Process> jobs, Rule goesFirst, bool preemptive) {
	EventQueue events; // future events, sorted by time
	for (int i = 0; i < static_cast<int>(jobs.size()); ++i) {
		jobs[i].remaining = jobs[i].cpuTime;
		jobs[i].completion = 0;
		jobs[i].state = NOT_ARRIVED;
		Event e = { jobs[i].arrival, ARRIVAL, i };
		events.push(e);
	}

	int clock = 0;
	int current = -1;   // process switching in or running (-1 = CPU free)
	int last = -1;      // last process that had the CPU
	int runStart = 0;   // when the current process started running
	int switches = 0;
	int finished = 0;
	bool timerPending = false;
	// the COMPLETION event that is still valid for each process (preemption cancels it)
	std::vector<int> due(jobs.size(), -1);

	auto startRunning = [&](int i) {
		jobs[i].state = RUNNING;
		runStart = clock;
		due[i] = clock + jobs[i].remaining;
		Event e = { due[i], COMPLETION, i };
		events.push(e);
	};

	while (finished < static_cast<int>(jobs.size())) {
		Event e = events.top();
		events.pop();
		if (e.type == COMPLETION && (jobs[e.job].state != RUNNING || due[e.job] != e.time)) continue;
		clock = e.time; // advance the clock to this event

		switch (e.type) {
		case ARRIVAL:
			jobs[e.job].state = READY;
			break;
		case SWITCH_DONE:
			startRunning(e.job);
			break;
		case COMPLETION:
			jobs[e.job].remaining = 0;
			jobs[e.job].completion = clock;
			jobs[e.job].state = TERMINATED;
			current = -1;
			++finished;
			break;
		case TIMER: // running -> ready
			timerPending = false;
			jobs[e.job].remaining -= clock - runStart;
			jobs[e.job].state = READY;
			current = -1;
			break;
		}

		// handle every event at this time before making a decision
		if (!events.empty() && events.top().time == clock) continue;

		if (current < 0) { // CPU is free: dispatch
			int next = pickReady(jobs, goesFirst);
			if (next < 0) continue;
			current = next;
			if (last >= 0 && last != next) { // context switch
				++switches;
				jobs[next].state = SWITCHING;
				Event done = { clock + SWITCH_TIME, SWITCH_DONE, next };
				events.push(done);
			} else {
				startRunning(next);
			}
			last = next;
		}

		// preemptive only. Hardwarwe interrupt if a ready process has less CPU time left
		if (preemptive && !timerPending && current >= 0 && jobs[current].state == RUNNING) {
			int other = pickReady(jobs, goesFirst);
			if (other >= 0) {
				Process now = jobs[current];
				now.remaining -= clock - runStart;
				if (jobs[other].remaining < now.remaining) {
					Event t = { clock, TIMER, current };
					events.push(t);
					timerPending = true;
				}
			}
		}
	}

	Result r; // end of simulate. builds the result
	r.jobs = jobs; // creates an empty result to fill in
	r.totalTime = clock; // copies the finished processes into the result
	r.switches = switches;
	double wait = 0, execution = 0; // the amount of context switches that happened
	for (const auto& j : jobs) { // all the waiting times and the CPU time used
		wait += j.completion - j.arrival - j.cpuTime;
		execution += j.cpuTime;
	}
	r.avgWait = wait / jobs.size();
	r.efficiency = 100.0 * execution / (execution + switches * SWITCH_TIME);
	return r;
}

// this whole block puts everything in order to be put into output.txt
void printResult(std::ostream& out, const std::string& title, const Result& r) {
	out << std::fixed << std::setprecision(2);
	out << title << ":\n";
	out << "  Total Time: " << r.totalTime << " time units\n";
	out << "  Average Waiting Time: " << r.avgWait << " time units\n";
	out << "  CPU Efficiency: " << r.efficiency << "%\n";
	for (const auto& j : r.jobs) {
		out << "  Process " << j.number << ":\n";
		out << "    Service time = " << j.cpuTime << '\n';
		out << "    Turnaround time = " << j.completion - j.arrival << '\n';
	}
	out << '\n';
}
