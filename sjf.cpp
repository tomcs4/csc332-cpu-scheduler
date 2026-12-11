#include "simulator.h"

// non-preemptive
// shortest total CPU time first
// if it's a tie, the earlier arrival goes first, then the lower process number
static bool sjfRule(const Process &a, const Process &b)
{
  if (a.cpuTime != b.cpuTime)
    return a.cpuTime < b.cpuTime;
  if (a.arrival != b.arrival)
    return a.arrival < b.arrival;
  return a.number < b.number;
}

Result runSJF(const std::vector<Process> &jobs)
{
  return simulate(jobs, sjfRule, false);
}
