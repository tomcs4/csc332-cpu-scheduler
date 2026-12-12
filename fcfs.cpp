// first come first serve: NON-preemptive
#include "process.h"

Result runFCFS(std::vector<Process> jobs) {
	resetJobs(jobs);
	Result res;
	const int n = jobs.size();
	int done = 0;
	double now = 0;

	while (done < n) {
		//of the jobs that have arrived and havem't run, take the one that arrived first. same times --> input order
		int pick = -1;
		for (int i = 0; i < n; ++i) {
			if (jobs[i].isComplete || jobs[i].arrival > now) 
				continue;
			if (pick < 0 || jobs[i].arrival < jobs[pick].arrival) 
				pick = i;
		}
		if (pick < 0) { 
			now += 1; 
			continue;
		} //nothing's arrived yet
		Process& j = jobs[pick];
		j.start = now;
		now += j.burst;
		j.completion = now;
		j.tat = j.completion - j.arrival;
		j.remaining = 0;
		j.isComplete = true;
		addToOrder(res.order, j.name);
		++done;
	}
	res.jobs = jobs;
	finishResult(res);
	return res;
}
